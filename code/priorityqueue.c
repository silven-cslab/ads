#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>

#define INFINITY INT_MAX
#define SIZE 30

typedef struct {
    int N;
    int A[SIZE + 1];
} Heap;

void reheapUp(Heap *H, int i)
{
    int p, temp;

    if(i != 0)
    {
        p = i / 2;

        if(p > 0 && H -> A[i] < H -> A[p])
        {
            temp = H -> A[i];
            H -> A[i] = H -> A[p];
            H -> A[p] = temp;

            reheapUp(H, p);
        }
    }
}

Heap *buildHeap(Heap *H)
{
    int i = 2;

    while(i <= H -> N)
    {
        reheapUp(H, i);
        i = i + 1;
    }

    return H;
}

Heap *insertHeap(Heap *H, int item)
{
    int i, p, temp;

    if(H -> N >= SIZE)
    {
        printf("\nHeap is saturated, Insertion is not possible!!\n\n");
        return H;
    }

    H -> N++;
    H -> A[H -> N] = item;

    i = H -> N;
    p = i / 2;

    while(p > 0 && H -> A[p] > H -> A[i])
    {
        temp = H -> A[p];
        H -> A[p] = H -> A[i];
        H -> A[i] = temp;

        i = p;
        p = i / 2;
    }

    return H;
}

Heap *deleteMin(Heap *H)
{
    int i, lchild, rchild, x, y, temp, item;
    bool flag;

    if(H -> N == 0)
    {
        printf("\nHeap tree is empty: Deletion not possible!!\n\n");
        return H;
    }

    item = H -> A[1];
    H -> A[1] = H -> A[H -> N];
    H -> N--;

    flag = false;
    i = 1;

    while(flag == false && i < H -> N)
    {
        lchild = 2 * i;
        rchild = 2 * i + 1;

        if(lchild <= H -> N)
        {
            x = H -> A[lchild];
        }
        else
        {
            x = INFINITY;
        }

        if(rchild <= H -> N)
        {
            y = H -> A[rchild];
        }
        else
        {
            y = INFINITY;
        }

        if(H -> A[i] <= x && H -> A[i] <= y)
        {
            flag = true;
        }
        else if(x <= y)
        {
            temp = H -> A[i];
            H -> A[i] = H -> A[lchild];
            H -> A[lchild] = temp;

            i = lchild;
        }
        else
        {
            temp = H -> A[i];
            H -> A[i] = H -> A[rchild];
            H -> A[rchild] = temp;

            i = rchild;
        }
    }

    printf("\nDeleted element: %d\n", item);

    return H;
}

void showHeap(Heap *H)
{
    int i;

    if(H -> N == 0)
    {
        printf("\nHeap is empty!!\n\n");
        return;
    }

    printf("\nHeap: Array Representation\n");
    printf("========================================\n");

    printf("Index:  ");
    for(i = 1; i <= H -> N; i++)
    {
        printf("%d\t", i);
    }

    printf("\nValue:  ");
    for(i = 1; i <= H -> N; i++)
    {
        printf("%d\t", H -> A[i]);
    }

    printf("\n========================================\n\n");
}

int main()
{
    int choice, item;
    Heap *H = malloc(sizeof(Heap));

    H -> N = 0;

    while(1)
    {
        printf("\n ===== Priority Queue: Using Binary Heap\n\n");
        printf("1. Insert an element,\n2. Insert elements continuously & build the heap,\n3. Delete the minimum element,\n4. Show the heap,\n5. Exit.\n\n");
        printf("Choose: ");

        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                printf("\nEnter the element to insert: ");
                scanf("%d", &item);

                H = insertHeap(H, item);
                showHeap(H);
                break;

            case 2:
                printf("\nEnter the elements to insert(-1 to stop): ");

                while(1)
                {
                    scanf("%d", &item);

                    if(item == -1)
                    {
                        break;
                    }

                    if(H -> N >= SIZE)
                    {
                        printf("\nHeap is saturated, Insertion is not possible!!\n\n");
                        break;
                    }

                    H -> N++;
                    H -> A[H -> N] = item;
                }

                H = buildHeap(H);
                showHeap(H);
                break;

            case 3:
                H = deleteMin(H);
                showHeap(H);
                break;

            case 4:
                showHeap(H);
                break;

            case 5:
                printf("\n ....... Exit .......\n\n");
                free(H);
                return 0;

            default:
                printf("\nInvalid option!!\n\n");
        }
    }

    return 0;
}
