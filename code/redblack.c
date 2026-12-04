#include <stdio.h>
#include <stdlib.h>
typedef enum { RED, BLACK } Color;
typedef struct node {
  int key; Color color; struct node *lchild, *rchild, *parent;
} node;
node *NIL;
node *new_node(int key) {
  node *n = (node *)malloc(sizeof(node)); n->key = key; n->color = RED;
  n->lchild = n->rchild = n->parent = NIL;
  return n;
}
void left_rotate(node **root, node *x) {
  node *y = x->rchild; x->rchild = y->lchild;
  if (y->lchild != NIL)
    y->lchild->parent = x;
  y->parent = x->parent;
  if (x->parent == NIL)
    *root = y;
  else if (x == x->parent->lchild)
    x->parent->lchild = y;
  else
    x->parent->rchild = y;
  y->lchild = x; x->parent = y;
}
void right_rotate(node **root, node *x) {
  node *y = x->lchild; x->lchild = y->rchild;
  if (y->rchild != NIL)
    y->rchild->parent = x;
  y->parent = x->parent;
  if (x->parent == NIL)
    *root = y;
  else if (x == x->parent->rchild)
    x->parent->rchild = y;
  else
    x->parent->lchild = y;
  y->rchild = x; x->parent = y;
}
void RB_insert_fixup(node **root, node *z) {
  node *y;
  while (z->parent->color == RED) {
    if (z->parent == z->parent->parent->lchild) {
      y = z->parent->parent->rchild;
      if (y->color == RED) {
        z->parent->color = BLACK; y->color = BLACK;
        z->parent->parent->color = RED; z = z->parent->parent;
      } else {
        if (z == z->parent->rchild) {
          z = z->parent; left_rotate(root, z);
        }
        z->parent->color = BLACK; z->parent->parent->color = RED;
        right_rotate(root, z->parent->parent);
      }
    } else {
      y = z->parent->parent->lchild;
      if (y->color == RED) {
        z->parent->color = BLACK; y->color = BLACK;
        z->parent->parent->color = RED; z = z->parent->parent;
      } else {
        if (z == z->parent->lchild) {
          z = z->parent; right_rotate(root, z);
        }
        z->parent->color = BLACK; z->parent->parent->color = RED;
        left_rotate(root, z->parent->parent);
      }
    }
  }
  (*root)->color = BLACK;
}
int RB_insert(node **root, int key) {
  node *parent = NIL, *ptr = *root, *newnode;
  while (ptr != NIL) {
    parent = ptr;
    if (key == ptr->key)
      return 0;
    if (key < ptr->key)
      ptr = ptr->lchild;
    else
      ptr = ptr->rchild;
  }
  newnode = new_node(key); newnode->parent = parent;
  if (parent == NIL)
    *root = newnode;
  else if (newnode->key < parent->key)
    parent->lchild = newnode;
  else
    parent->rchild = newnode;
  newnode->lchild = newnode->rchild = NIL; newnode->color = RED;
  RB_insert_fixup(root, newnode);
  return 1;
}
void transplant(node **root, node *u, node *v) {
  if (u->parent == NIL)
    *root = v;
  else if (u == u->parent->lchild)
    u->parent->lchild = v;
  else
    u->parent->rchild = v;
  v->parent = u->parent;
}
node *tree_minimum(node *x) {
  while (x->lchild != NIL)
    x = x->lchild;
  return x;
}
void RB_delete_fixup(node **root, node *x) {
  node *w;
  while (x != *root && x->color == BLACK) {
    if (x == x->parent->lchild) {
      w = x->parent->rchild;
      if (w->color == RED) {
        w->color = BLACK; x->parent->color = RED;
        left_rotate(root, x->parent); w = x->parent->rchild;
      }
      if (w->lchild->color == BLACK && w->rchild->color == BLACK) {
        w->color = RED; x = x->parent;
      } else {
        if (w->rchild->color == BLACK) {
          w->lchild->color = BLACK; w->color = RED; right_rotate(root, w);
          w = x->parent->rchild;
        }
        w->color = x->parent->color; x->parent->color = BLACK;
        w->rchild->color = BLACK; left_rotate(root, x->parent); x = *root;
      }
    } else {
      w = x->parent->lchild;
      if (w->color == RED) {
        w->color = BLACK; x->parent->color = RED;
        right_rotate(root, x->parent); w = x->parent->lchild;
      }
      if (w->rchild->color == BLACK && w->lchild->color == BLACK) {
        w->color = RED; x = x->parent;
      } else {
        if (w->lchild->color == BLACK) {
          w->rchild->color = BLACK; w->color = RED; left_rotate(root, w);
          w = x->parent->lchild;
        }
        w->color = x->parent->color; x->parent->color = BLACK;
        w->lchild->color = BLACK; right_rotate(root, x->parent); x = *root;
      }
    }
  }
  x->color = BLACK;
}
void RB_Delete(node **root, node *node_del) {
  node *ptr = node_del, *ptr1; Color ptr_original_color = ptr->color;
  if (node_del->lchild == NIL) {
    ptr1 = node_del->rchild; transplant(root, node_del, node_del->rchild);
  } else if (node_del->rchild == NIL) {
    ptr1 = node_del->lchild; transplant(root, node_del, node_del->lchild);
  } else {
    ptr = tree_minimum(node_del->rchild); ptr_original_color = ptr->color;
    ptr1 = ptr->rchild;
    if (ptr->parent == node_del) ptr1->parent = ptr;
    else {
      transplant(root, ptr, ptr->rchild); ptr->rchild = node_del->rchild;
      ptr->rchild->parent = ptr;
    }
    transplant(root, node_del, ptr); ptr->lchild = node_del->lchild;
    ptr->lchild->parent = ptr; ptr->color = node_del->color;
  }
  if (ptr_original_color == BLACK)
    RB_delete_fixup(root, ptr1);
  free(node_del); NIL->parent = NIL;
}
node *search(node *x, int key) {
  while (x != NIL && x->key != key) {
    if (key < x->key)
      x = x->lchild;
    else
      x = x->rchild;
  }
  return x;
}
void inorder(node *x) {
  if (x == NIL)
    return;
  inorder(x->lchild);
  printf("%d(%c) ", x->key, x->color == RED ? 'R' : 'B');
  inorder(x->rchild);
}
void print_tree(node *x, int space) {
  int i;
  if (x == NIL)
    return;
  space += 5; print_tree(x->rchild, space);
  printf("\n");
  for (i = 5; i < space; i++)
    printf(" ");
  printf("%d(%c)\n", x->key, x->color == RED ? 'R' : 'B');
  print_tree(x->lchild, space);
}
void free_tree(node *x) {
  if (x == NIL)
    return;
  free_tree(x->lchild); free_tree(x->rchild); free(x);
}
int read_int(const char *prompt) {
  int v, c;
  printf("%s", prompt);
  while (scanf("%d", &v) != 1) {
    if (feof(stdin)) {
      printf("\nEnd of input.");
      exit(0);
    }
    while ((c = getchar()) != '\n' && c != EOF)
      ;
    printf("\nInvalid input. Enter an integer:");
  }
  return v;
}
int main(void) {
  node *root, *n; int choice, key; NIL = (node *)malloc(sizeof(node));
  NIL->key = 0; NIL->color = BLACK;
  NIL->lchild = NIL->rchild = NIL->parent = NIL; root = NIL;
  do {
    printf("\n---- Red Black tree Menu ----");
    printf("\n1.Insert\n2.Delete\n3.Search\n4.Display inorder\n5.Display tree structure\n6.Exit");
    choice = read_int("\nEnter your choice:");
    switch (choice) {
    case 1:
      key = read_int("\nEnter key to insert:");
      if (RB_insert(&root, key))
        printf("%d inserted.", key);
      else
        printf("\n%d already exists. Duplicates not allowed", key);
      break;
    case 2:
      if (root == NIL) {
        printf("\nTree is empty");
        break;
      }
      key = read_int("\nEnter key to delete:"); n = search(root, key);
      if (n == NIL) printf("\n%d not found in tree", key);
      else {
        RB_Delete(&root, n);
        printf("\n%d deleted.", key);
      }
      break;
    case 3:
      key = read_int("\nEnter key to search:");
      if (search(root, key) != NIL)
        printf("\n%d is present in the tree", key);
      else
        printf("\n%d is not present in the tree", key);
      break;
    case 4:
      if (root == NIL) printf("\nTree is empty");
      else {
        printf("\nInorder: ");
        inorder(root);
        printf("\n");
      }
      break;
    case 5:
      if (root == NIL) printf("\nTree is empty");
      else {
        printf("\n(root at left, right subtree on top)\n");
        print_tree(root, 0);
      }
      break;
    case 6:
      printf("\nExiting...");
      break;
    default:
      printf("\nInvalid choice. Please enter 1-6");
    }
  } while (choice != 6);
  free_tree(root); free(NIL);
  return 0;
}
