#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int key;
    int degree;
    struct Node *parent, *child, *sibling;
} Node;

Node *createNode(int key)
{
    Node *newNode = malloc(sizeof(Node));

    newNode -> key = key;
    newNode -> degree = 0;
    newNode -> parent = NULL;
    newNode -> child = NULL;
    newNode -> sibling = NULL;

    return newNode;
}

Node *mergeRootLists(Node *H1, Node *H2)
{
    Node *head = NULL, *tail = NULL, *temp;

    if(H1 == NULL)
    {
        return H2;
    }

    if(H2 == NULL)
    {
        return H1;
    }

    while(H1 != NULL && H2 != NULL)
    {
        if(H1 -> degree <= H2 -> degree)
        {
            temp = H1;
            H1 = H1 -> sibling;
        }
        else
        {
            temp = H2;
            H2 = H2 -> sibling;
        }

        if(head == NULL)
        {
            head = temp;
            tail = temp;
        }
        else
        {
            tail -> sibling = temp;
            tail = temp;
        }
    }

    if(H1 != NULL)
    {
        tail -> sibling = H1;
    }
    else
    {
        tail -> sibling = H2;
    }

    return head;
}

Node *mergeQueues(Node *H1, Node *H2)
{
    Node *head, *prev, *curr, *next;

    head = mergeRootLists(H1, H2);

    if(head == NULL)
    {
        return NULL;
    }

    prev = NULL;
    curr = head;
    next = curr -> sibling;

    while(next != NULL)
    {
        if(curr -> degree != next -> degree)
        {
            prev = curr;
            curr = next;
        }
        else if(next -> sibling != NULL && next -> sibling -> degree == curr -> degree)
        {
            prev = curr;
            curr = next;
        }
        else if(curr -> key <= next -> key)
        {
            curr -> sibling = next -> sibling;
            next -> parent = curr;
            next -> sibling = curr -> child;
            curr -> child = next;
            curr -> degree = curr -> degree + 1;
        }
        else
        {
            if(prev == NULL)
            {
                head = next;
            }
            else
            {
                prev -> sibling = next;
            }

            curr -> parent = next;
            curr -> sibling = next -> child;
            next -> child = curr;
            next -> degree = next -> degree + 1;

            curr = next;
        }

        next = curr -> sibling;
    }

    return head;
}

Node *insertKey(Node *H, int key)
{
    Node *newNode = createNode(key);

    H = mergeQueues(H, newNode);

    return H;
}

Node *findMin(Node *H)
{
    Node *minNode, *curr;

    if(H == NULL)
    {
        return NULL;
    }

    minNode = H;
    curr = H;

    while(curr != NULL)
    {
        if(curr -> key < minNode -> key)
        {
            minNode = curr;
        }

        curr = curr -> sibling;
    }

    return minNode;
}

Node *deleteMin(Node *H)
{
    Node *minNode, *prev, *rev, *curr, *child, *next;

    if(H == NULL)
    {
        return NULL;
    }

    minNode = findMin(H);

    prev = NULL;
    curr = H;

    while(curr != minNode)
    {
        prev = curr;
        curr = curr -> sibling;
    }

    if(prev == NULL)
    {
        H = minNode -> sibling;
    }
    else
    {
        prev -> sibling = minNode -> sibling;
    }

    child = minNode -> child;
    rev = NULL;

    while(child != NULL)
    {
        next = child -> sibling;
        child -> parent = NULL;
        child -> sibling = rev;
        rev = child;
        child = next;
    }

    H = mergeQueues(H, rev);

    free(minNode);

    return H;
}

void printTree(Node *t)
{
    Node *c;

    if(t == NULL)
    {
        return;
    }

    printf("%d ", t -> key);

    c = t -> child;
    while(c != NULL)
    {
        printTree(c);
        c = c -> sibling;
    }
}

void showQueue(Node *H)
{
    Node *t;

    if(H == NULL)
    {
        printf("\nQueue is empty!!\n\n");
        return;
    }

    printf("\nBinomial Queue: Binomial Trees in Preorder\n");
    printf("========================================\n");

    for(t = H; t != NULL; t = t -> sibling)
    {
        printf("B%d: ", t -> degree);
        printTree(t);
        printf("\n");
    }

    printf("========================================\n\n");
}

int main()
{
    int choice, item;
    Node *H = NULL, *H2, *m;

    while(1)
    {
        printf("\n ===== Priority Queue: Using Binomial Queues\n\n");
        printf("1. Insert an element,\n2. Merge with another queue,\n3. Find the minimum element,\n4. Delete the minimum element,\n5. Show the queue,\n6. Exit.\n\n");
        printf("Choose: ");

        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                printf("\nEnter the element to insert: ");
                scanf("%d", &item);

                H = insertKey(H, item);
                showQueue(H);
                break;

            case 2:
                H2 = NULL;

                printf("\nEnter the elements of the second queue(-1 to stop): ");

                while(1)
                {
                    scanf("%d", &item);

                    if(item == -1)
                    {
                        break;
                    }

                    H2 = insertKey(H2, item);
                }

                H = mergeQueues(H, H2);

                printf("\nQueues merged successfully!!\n");
                showQueue(H);
                break;

            case 3:
                m = findMin(H);

                if(m == NULL)
                {
                    printf("\nQueue is empty!!\n\n");
                }
                else
                {
                    printf("\nMinimum element = %d\n", m -> key);
                }
                break;

            case 4:
                m = findMin(H);

                if(m == NULL)
                {
                    printf("\nQueue is empty: Deletion not possible!!\n\n");
                    break;
                }

                printf("\nDeleted minimum element = %d\n", m -> key);

                H = deleteMin(H);
                showQueue(H);
                break;

            case 5:
                showQueue(H);
                break;

            case 6:
                printf("\n ....... Exit .......\n\n");
                return 0;

            default:
                printf("\nInvalid option!!\n\n");
        }
    }

    return 0;
}
