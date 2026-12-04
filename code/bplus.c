#include <stdio.h>
#include <stdlib.h>
#define M 4
#define ceil_half(x) (((x) + 1) / 2)
typedef struct node {
  int key[M + 2]; struct node *ptr[M + 2]; struct node *next; int n;
  int isleaf;
} node;
node *root = NULL;
node *create_newnode(void) {
  node *p = (node *)calloc(1, sizeof(node));
  return p;
}
node *findleaf(node *root, int item) {
  node *ptr1 = root;
  while (ptr1->isleaf == 0) {
    int i = 1;
    while (i <= ptr1->n && item >= ptr1->key[i])
      i = i + 1;
    ptr1 = ptr1->ptr[i - 1];
  }
  return ptr1;
}
node *findparent(node *cur, node *child) {
  if (cur == NULL || cur->isleaf)
    return NULL;
  for (int j = 0; j <= cur->n; j++) {
    if (cur->ptr[j] == child)
      return cur;
    node *r = findparent(cur->ptr[j], child);
    if (r)
      return r;
  }
  return NULL;
}
int childIndex(node *parent, node *child) {
  for (int j = 0; j <= parent->n; j++) {
    if (parent->ptr[j] == child)
      return j;
  }
  return -1;
}
void B_search(int item) {
  node *ptr1 = root;
  if (ptr1 == NULL) {
    printf("\nTree is empty");
    return;
  }
  ptr1 = findleaf(root, item);
  for (int i = 1; i <= ptr1->n; i++) {
    if (ptr1->key[i] == item) {
      printf("%d found in leaf node\n", item);
      return;
    }
  }
  printf("\n%d not found\n", item);
}
void insertintoleaf(node *leaf, int item) {
  int i = leaf->n;
  while (i >= 1 && item < leaf->key[i]) {
    leaf->key[i + 1] = leaf->key[i]; i--;
  }
  leaf->key[i + 1] = item; leaf->n++;
}
void insertintonode(node *parent, int key, node *right) {
  int i = parent->n;
  while (i >= 1 && key < parent->key[i]) {
    parent->key[i + 1] = parent->key[i]; parent->ptr[i + 1] = parent->ptr[i];
    i--;
  }
  parent->key[i + 1] = key; parent->ptr[i + 1] = right; parent->n++;
}
void split_internal(node *nd);
void insertinparent(node *left, int key, node *right) {
  if (left == root) {
    node *new_root = create_newnode(); new_root->key[1] = key;
    new_root->ptr[0] = left; new_root->ptr[1] = right; new_root->n = 1;
    new_root->isleaf = 0; root = new_root;
    return;
  }
  node *parent = findparent(root, left); insertintonode(parent, key, right);
  if (parent->n == M)
    split_internal(parent);
}
void split_leaf(node *leaf) {
  node *new_leaf = create_newnode(); new_leaf->isleaf = 1;
  int mid = ceil_half(M);
  for (int i = mid + 1; i <= M; i++)
    new_leaf->key[i - mid] = leaf->key[i];
  new_leaf->n = M - mid; leaf->n = mid; new_leaf->next = leaf->next;
  leaf->next = new_leaf; int promote = new_leaf->key[1];
  insertinparent(leaf, promote, new_leaf);
}
void split_internal(node *nd) {
  node *new_node = create_newnode(); int mid = ceil_half(M);
  int promote_key = nd->key[mid];
  for (int i = mid + 1; i <= M; i++)
    new_node->key[i - mid] = nd->key[i];
  for (int j = mid; j <= M; j++)
    new_node->ptr[j - mid] = nd->ptr[j];
  new_node->n = M - mid; new_node->isleaf = 0; nd->n = mid - 1;
  insertinparent(nd, promote_key, new_node);
}
void B_insert(int item) {
  if (root == NULL) {
    root = create_newnode(); root->key[1] = item; root->n = 1;
    root->isleaf = 1;
    return;
  }
  node *leaf = findleaf(root, item); insertintoleaf(leaf, item);
  if (leaf->n == M)
    split_leaf(leaf);
}
int deletefromleaf(node *leaf, int item) {
  int found = 0, i;
  for (i = 1; i <= leaf->n; i++) {
    if (leaf->key[i] == item) {
      found = 1; break;
    }
  }
  if (!found) {
    printf("\nkey not found");
    return 0;
  }
  for (int j = i; j <= leaf->n - 1; j++)
    leaf->key[j] = leaf->key[j + 1];
  leaf->n--;
  return 1;
}
static void update_parent_key(node *parent, node *rightnode) {
  int idx = childIndex(parent, rightnode);
  if (idx >= 1)
    parent->key[idx] = rightnode->key[1];
}
void Borrowfromleft(node *leaf, node *left, node *parent) {
  for (int i = leaf->n; i >= 1; i--)
    leaf->key[i + 1] = leaf->key[i];
  leaf->key[1] = left->key[left->n]; leaf->n++; left->n--;
  update_parent_key(parent, leaf);
}
void Borrowfromright(node *leaf, node *right, node *parent) {
  leaf->key[leaf->n + 1] = right->key[1];
  for (int i = 1; i < right->n; i++)
    right->key[i] = right->key[i + 1];
  right->n--; leaf->n++; update_parent_key(parent, right);
}
void fixInternalunderflow(node *nd);
void deleteEntry(node *parent, node *child) {
  int r = childIndex(parent, child);
  for (int j = r; j < parent->n; j++) {
    parent->key[j] = parent->key[j + 1]; parent->ptr[j] = parent->ptr[j + 1];
  }
  parent->n--; free(child);
  if (parent == root) {
    if (parent->n == 0) {
      root = parent->ptr[0]; free(parent);
    }
  } else if (parent->n < ceil_half(M) - 1) {
    fixInternalunderflow(parent);
  }
}
void fixInternalunderflow(node *nd) {
  node *parent = findparent(root, nd); int idx = childIndex(parent, nd);
  node *left = (idx > 0) ? parent->ptr[idx - 1] : NULL;
  node *right = (idx < parent->n) ? parent->ptr[idx + 1] : NULL;
  int minkeys = ceil_half(M) - 1;
  if (left != NULL && left->n > minkeys) {
    for (int j = nd->n; j >= 1; j--)
      nd->key[j + 1] = nd->key[j];
    for (int j = nd->n; j >= 0; j--)
      nd->ptr[j + 1] = nd->ptr[j];
    nd->ptr[0] = left->ptr[left->n]; nd->key[1] = parent->key[idx];
    parent->key[idx] = left->key[left->n]; left->n--; nd->n++;
  } else if (right != NULL && right->n > minkeys) {
    nd->key[nd->n + 1] = parent->key[idx + 1];
    nd->ptr[nd->n + 1] = right->ptr[0]; parent->key[idx + 1] = right->key[1];
    for (int j = 1; j < right->n; j++)
      right->key[j] = right->key[j + 1];
    for (int j = 0; j < right->n; j++)
      right->ptr[j] = right->ptr[j + 1];
    right->n--; nd->n++;
  } else if (left != NULL) {
    left->key[left->n + 1] = parent->key[idx];
    left->ptr[left->n + 1] = nd->ptr[0];
    for (int j = 1; j <= nd->n; j++) {
      left->key[left->n + 1 + j] = nd->key[j];
      left->ptr[left->n + 1 + j] = nd->ptr[j];
    }
    left->n = left->n + nd->n + 1; deleteEntry(parent, nd);
  } else {
    nd->key[nd->n + 1] = parent->key[idx + 1];
    nd->ptr[nd->n + 1] = right->ptr[0];
    for (int j = 1; j <= right->n; j++) {
      nd->key[nd->n + 1 + j] = right->key[j];
      nd->ptr[nd->n + 1 + j] = right->ptr[j];
    }
    nd->n = nd->n + right->n + 1; deleteEntry(parent, right);
  }
}
void merge_leaves(node *leaf, node *left, node *right, node *parent) {
  if (left != NULL) {
    for (int i = 1; i <= leaf->n; i++)
      left->key[left->n + i] = leaf->key[i];
    left->n += leaf->n; left->next = leaf->next; deleteEntry(parent, leaf);
  } else if (right != NULL) {
    for (int i = 1; i <= right->n; i++)
      leaf->key[leaf->n + i] = right->key[i];
    leaf->n += right->n; leaf->next = right->next; deleteEntry(parent, right);
  }
}
void fix_leaf_underflow(node *leaf) {
  node *parent = findparent(root, leaf); int idx = childIndex(parent, leaf);
  node *left = (idx > 0) ? parent->ptr[idx - 1] : NULL;
  node *right = (idx < parent->n) ? parent->ptr[idx + 1] : NULL;
  int minkeys = ceil_half(M - 1);
  if (left != NULL && left->n > minkeys)
    Borrowfromleft(leaf, left, parent);
  else if (right != NULL && right->n > minkeys)
    Borrowfromright(leaf, right, parent);
  else
    merge_leaves(leaf, left, right, parent);
}
void B_delete(int item) {
  if (root == NULL) {
    printf("\nTree is empty");
    return;
  }
  node *leaf = findleaf(root, item);
  if (!deletefromleaf(leaf, item))
    return;
  printf("%d deleted\n", item);
  if (leaf == root) {
    if (leaf->n == 0) {
      free(leaf); root = NULL;
    }
    return;
  }
  if (leaf->n < ceil_half(M - 1))
    fix_leaf_underflow(leaf);
}
void Rangesearch(int x, int y) {
  if (root == NULL) {
    printf("\nTree is empty");
    return;
  }
  node *leaf = findleaf(root, x);
  printf("Keys in range:");
  while (leaf != NULL) {
    for (int i = 1; i <= leaf->n; i++) {
      if (leaf->key[i] >= x && leaf->key[i] <= y)
        printf(" %d", leaf->key[i]);
      else if (leaf->key[i] > y) {
        printf("\n");
        return;
      }
    }
    leaf = leaf->next;
  }
  printf("\n");
}
void printTree(node *nd, int level) {
  if (nd == NULL)
    return;
  for (int i = 0; i < level; i++)
    printf("    ");
  printf(nd->isleaf ? "leaf [" : "index [");
  for (int i = 1; i <= nd->n; i++)
    printf(i < nd->n ? "%d|" : "%d", nd->key[i]);
  printf("]\n");
  if (!nd->isleaf)
    for (int j = 0; j <= nd->n; j++)
      printTree(nd->ptr[j], level + 1);
}
void display(void) {
  if (root == NULL) {
    printf("\nTree is empty");
    return;
  }
  printf("\nTree structure:\n");
  printTree(root, 0); node *p = root;
  while (!p->isleaf)
    p = p->ptr[0];
  printf("leaf chain: ");
  while (p) {
    for (int i = 1; i <= p->n; i++)
      printf("%d ", p->key[i]);
    if (p->next)
      printf("-> ");
    p = p->next;
  }
  printf("\n");
}
int main(void) {
  int choice, item, x, y;
  printf("\nB+ tree (order M=%d, max keys per node=%d)", M, M - 1);
  while (1) {
    printf("\n---- B+ tree Menu ----");
    printf("\n1.Insert\n2.Search\n3.Delete\n4.Range Search\n5.Display\n6.Exit");
    printf("\nEnter your choice:");
    if (scanf("%d", &choice) != 1)
      break;
    switch (choice) {
    case 1:
      printf("\nEnter key to insert:");
      scanf("%d", &item); B_insert(item); break;
    case 2:
      printf("\nEnter key to search:");
      scanf("%d", &item); B_search(item); break;
    case 3:
      printf("\nEnter key to delete:");
      scanf("%d", &item); B_delete(item); break;
    case 4:
      printf("\nEnter range (x y):");
      scanf("%d %d", &x, &y); Rangesearch(x, y); break;
    case 5:
      display(); break;
    case 6:
      printf("\nExiting...");
      exit(0);
    default:
      printf("\nInvalid choice! Try again.");
    }
  }
  return 0;
}
