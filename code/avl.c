#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    int height;
    struct Node *lchild, *rchild;
} Node;

Node *createNode(int data)
{
    Node *newNode = malloc(sizeof(Node));

    newNode -> data = data;
    newNode -> height = 1;
    newNode -> lchild = NULL;
    newNode -> rchild = NULL;

    return newNode;
}

int computeHeight(Node *ptr)
{
    int hl, hr, height;
    Node *lptr, *rptr;

    if(ptr == NULL)
    {
        height = 0;
        return height;
    }
    else
    {
        lptr = ptr -> lchild;
        rptr = ptr -> rchild;

        hl = computeHeight(lptr);
        hr = computeHeight(rptr);

        if(hl <= hr)
        {
            height = 1 + hr;
        }
        else
        {
            height = 1 + hl;
        }

        return height;
    }
}

Node *leftOfLeft(Node *ptr)
{
    Node *aptr;

    aptr = ptr -> lchild;
    ptr -> lchild = aptr -> rchild;
    aptr -> rchild = ptr;

    ptr -> height = computeHeight(ptr);
    aptr -> height = computeHeight(aptr);

    ptr = aptr;

    return ptr;
}

Node *rightOfRight(Node *ptr)
{
    Node *bptr;

    bptr = ptr -> rchild;
    ptr -> rchild = bptr -> lchild;
    bptr -> lchild = ptr;

    ptr -> height = computeHeight(ptr);
    bptr -> height = computeHeight(bptr);

    ptr = bptr;

    return ptr;
}

Node *leftOfRight(Node *ptr)
{
    Node *aptr;

    aptr = ptr -> lchild;
    ptr -> lchild = rightOfRight(aptr);
    ptr = leftOfLeft(ptr);

    return ptr;
}

Node *rightOfLeft(Node *ptr)
{
    Node *bptr;

    bptr = ptr -> rchild;
    ptr -> rchild = leftOfLeft(bptr);
    ptr = rightOfRight(ptr);

    return ptr;
}

Node *avlInsert(Node *root, Node *nptr)
{
    Node *lptr, *rptr, *ptr;
    int hl, hr, bf;

    ptr = root;

    if(ptr == NULL)
    {
        ptr = nptr;
        ptr -> height = 1;
        return ptr;
    }
    else if(nptr -> data < ptr -> data)
    {
        ptr -> lchild = avlInsert(ptr -> lchild, nptr);

        lptr = ptr -> lchild;
        rptr = ptr -> rchild;

        if(rptr == NULL)
        {
            hr = 0;
        }
        else
        {
            hr = rptr -> height;
        }

        hl = lptr -> height;
        bf = hl - hr;

        if(bf == 2)
        {
            if(nptr -> data < lptr -> data)
            {
                ptr = leftOfLeft(ptr);
            }
            else
            {
                ptr = leftOfRight(ptr);
            }
        }

        ptr -> height = computeHeight(ptr);
    }
    else if(nptr -> data > ptr -> data)
    {
        ptr -> rchild = avlInsert(ptr -> rchild, nptr);

        rptr = ptr -> rchild;
        lptr = ptr -> lchild;

        if(lptr == NULL)
        {
            hl = 0;
        }
        else
        {
            hl = lptr -> height;
        }

        hr = rptr -> height;
        bf = hl - hr;

        if(bf == -2)
        {
            if(nptr -> data > rptr -> data)
            {
                ptr = rightOfRight(ptr);
            }
            else
            {
                ptr = rightOfLeft(ptr);
            }
        }

        ptr -> height = computeHeight(ptr);
    }
    else
    {
        printf("\nElement already exists!!\n\n");
        free(nptr);
    }

    return ptr;
}

Node *avlDelete(Node *root, int data)
{
    Node *ptr, *lptr, *rptr, *temp;
    int hl, hr, bf;

    ptr = root;

    if(ptr == NULL)
    {
        printf("\nElement not found!!\n\n");
        return ptr;
    }
    else if(ptr -> data > data)
    {
        ptr -> lchild = avlDelete(ptr -> lchild, data);
    }
    else if(ptr -> data < data)
    {
        ptr -> rchild = avlDelete(ptr -> rchild, data);
    }
    else
    {
        if(ptr -> lchild == NULL && ptr -> rchild == NULL)
        {
            free(ptr);
            return NULL;
        }
        else if(ptr -> rchild == NULL)
        {
            temp = ptr -> lchild;
            free(ptr);
            return temp;
        }
        else if(ptr -> lchild == NULL)
        {
            temp = ptr -> rchild;
            free(ptr);
            return temp;
        }
        else
        {
            temp = ptr -> rchild;

            while(temp -> lchild != NULL)
            {
                temp = temp -> lchild;
            }

            ptr -> data = temp -> data;
            ptr -> rchild = avlDelete(ptr -> rchild, temp -> data);
        }
    }

    ptr -> height = computeHeight(ptr);

    lptr = ptr -> lchild;
    rptr = ptr -> rchild;

    if(rptr == NULL)
    {
        hr = 0;
    }
    else
    {
        hr = rptr -> height;
    }

    if(lptr == NULL)
    {
        hl = 0;
    }
    else
    {
        hl = lptr -> height;
    }

    bf = hl - hr;

    if(bf > 1)
    {
        if(computeHeight(lptr -> lchild) >= computeHeight(lptr -> rchild))
        {
            ptr = leftOfLeft(ptr);
        }
        else
        {
            ptr = leftOfRight(ptr);
        }
    }

    if(bf < -1)
    {
        if(computeHeight(rptr -> rchild) >= computeHeight(rptr -> lchild))
        {
            ptr = rightOfRight(ptr);
        }
        else
        {
            ptr = rightOfLeft(ptr);
        }
    }

    ptr -> height = computeHeight(ptr);

    return ptr;
}

void preorder(Node *ptr)
{
    if(ptr == NULL)
    {
        return;
    }

    printf("%d(h%d) ", ptr -> data, ptr -> height);
    preorder(ptr -> lchild);
    preorder(ptr -> rchild);
}

void showTree(Node *root)
{
    if(root == NULL)
    {
        printf("\nTree is empty!!\n\n");
        return;
    }

    printf("\nAVL Tree: Preorder Traversal  data(height)\n");
    printf("========================================\n");

    preorder(root);

    printf("\n========================================\n\n");
}

int main()
{
    int choice, item;
    Node *root = NULL;

    while(1)
    {
        printf("\n ===== Self Balancing Tree: Using AVL Tree\n\n");
        printf("1. Insert an element,\n2. Delete an element,\n3. Show the tree(Preorder),\n4. Exit.\n\n");
        printf("Choose: ");

        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                printf("\nEnter the element to insert: ");
                scanf("%d", &item);

                root = avlInsert(root, createNode(item));
                showTree(root);
                break;

            case 2:
                printf("\nEnter the element to delete: ");
                scanf("%d", &item);

                root = avlDelete(root, item);
                showTree(root);
                break;

            case 3:
                showTree(root);
                break;

            case 4:
                printf("\n ....... Exit .......\n\n");
                return 0;

            default:
                printf("\nInvalid option!!\n\n");
        }
    }

    return 0;
}
