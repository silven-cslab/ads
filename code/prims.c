#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define INFINITY 9999

typedef struct
{
    int V;
    int *vertices;
    int **adjMatrix;
} Graph;

Graph *insertVertex(Graph *g, int val)
{
    int i;

    int *tempVertices = realloc(g->vertices, (g->V + 1) * sizeof(int));

    if (tempVertices == NULL)
    {
        printf("\nMemory allocation failed!!\n\n");
        return g;
    }

    g->vertices = tempVertices;
    g->vertices[g->V] = val;

    int **tempMatrix = realloc(g->adjMatrix, (g->V + 1) * sizeof(int *));

    if (tempMatrix == NULL)
    {
        printf("\nMemory allocation failed!!\n\n");
        return g;
    }

    g->adjMatrix = tempMatrix;

    for (i = 0; i < (g->V); i++)
    {
        int *tempRow = realloc(g->adjMatrix[i], (g->V + 1) * sizeof(int));

        if (tempRow == NULL)
        {
            printf("\nMemory allocation failed!!\n\n");
            return g;
        }

        g->adjMatrix[i] = tempRow;
        g->adjMatrix[i][g->V] = 0;
    }

    g->adjMatrix[g->V] = calloc(g->V + 1, sizeof(int));

    if (g->adjMatrix[g->V] == NULL)
    {
        printf("\nMemory allocation failed!!\n\n");
        return g;
    }

    g->V++;
    return g;
}

int indexV(Graph *G, int src)
{
    int i;

    for (i = 0; i < (G->V); i++)
    {
        if (G->vertices[i] == src)
        {
            return i;
        }
    }

    return -1;
}

Graph *insertEdge(Graph *g, int V1, int V2, int weight)
{
    int V1i, V2i;

    if (V1 == V2)
    {
        printf("\nSelf Looping isn't allowed!!\n\n");
        return g;
    }

    V1i = indexV(g, V1);
    V2i = indexV(g, V2);

    if (V1i == -1 || V2i == -1)
    {
        printf("\nVertex not found!!\n\n");
        return g;
    }

    g->adjMatrix[V1i][V2i] = weight;
    g->adjMatrix[V2i][V1i] = weight;

    return g;
}

void printGraph(Graph *g)
{
    int i, j;

    if (g->V <= 0)
    {
        printf("\nGraph is empty!!\n\n");
        return;
    }

    printf("\nGraph: Adjacency Matrix Representation\n");
    printf("========================================\n");

    printf("  ");
    for (i = 0; i < g->V; i++)
    {
        printf("%d ", g->vertices[i]);
    }
    printf("\n");

    for (i = 0; i < g->V; i++)
    {
        printf("%d ", g->vertices[i]);
        for (j = 0; j < g->V; j++)
        {
            printf("%d ", g->adjMatrix[i][j]);
        }
        printf("\n");
    }
    printf("========================================\n\n");
}

void destroyGraph(Graph *G)
{
    int i;

    if (G == NULL)
    {
        return;
    }

    free(G->vertices);

    for (i = 0; i < G->V; i++)
    {
        free(G->adjMatrix[i]);
    }

    free(G->adjMatrix);
    free(G);
}

void Prims(Graph *G)
{
    int i, j, ne = 0, min, x, y, totalCost = 0;

    if(G == NULL || G -> V == 0)
    {
        printf("\nGraph is empty!!\n\n");
        return;
    }

    bool known[G->V];
    int TREE[G -> V][G -> V], d[G -> V];

    for(i = 0;i < (G -> V); i++)
    {
        known[i] = false;
        d[i] = INFINITY;
    }

    for(i =0;i<(G -> V);i++)
    {
        for(j=0;j<(G -> V);j++)
        {
            TREE[i][j] = 0;
            TREE[j][i] = 0;
        }
    }

    known[0] = true;
    d[0] = 0;

    printf("\n\n ===== Minimum Spanning Tree =====\n");

    while(ne < (G -> V - 1))
    {
        min = INFINITY;
        x = -1;
        y = -1;

        for(i=0;i<(G -> V);i++)
        {
            if(known[i])
            {
                for(j = 0;j<(G -> V);j++)
                {
                    if(!known[j])
                    {
                        if(G -> adjMatrix[i][j] != 0 && G -> adjMatrix[i][j] < min)
                        {
                            min = G -> adjMatrix[i][j];
                            x = i;
                            y = j;
                        }
                    }
                }
            }
        }

        if(x == -1 || y == -1)
        {
            printf("\nGraph is disconnected. Can't construct MST!!\n\n");
            return;
        }

        TREE[x][y] = 1;
        TREE[y][x] = 1;
        known[y] = true;
        d[y] = min;
        ne += 1;
        totalCost += min;

        printf("%d ------- %d >>> Cost = %d\n", G -> vertices[x], G -> vertices[y], min);
    }

    printf(" ==================================\n");
    printf("Total Cost of the MST: %d", totalCost);
}

void GraphMain()
{
    char ch;
    int v, v1, w, choice;

    Graph *G = malloc(sizeof(Graph));
    G->V = 0;
    G->vertices = NULL;
    G->adjMatrix = NULL;

    do
    {
        printf("\n ===== Graph Implementation: Using Adjacency Matrix\n\n");
        printf("1. Insert a vertex,\n2. Insert an edge,\n3. Show Adjacency Matrix,\n4. Construct MST & print it's cost,\n5. Exit.\n\n");
        printf("Choose: ");

        scanf("%d", &choice);
        switch (choice)
        {
            case 1:
                printf("\nEnter the value of the vertex: ");
                scanf("%d", &v);

                G = insertVertex(G, v);
                printGraph(G);
                break;

            case 2:
                printf("\nEnter the pair between which the edge should be associated: ");
                scanf("%d%d", &v, &v1);

                printf("\nEnter the weight of the edge: ");
                scanf("%d", &w);

                G = insertEdge(G, v, v1, w);
                printGraph(G);
                break;

            case 3:
                printGraph(G);
                break;

            case 4:
                Prims(G);
                break;

            case 5:
                printf("\n ....... Exit .......\n\n");
                destroyGraph(G);
                return;

            default:
                printf("\nInvalid option!!\n\n");
        }

        printf("\n\nDo you want to continue(Y/n)?");
        scanf(" %c", &ch);
    } while (ch == 'Y' || ch == 'y');

    destroyGraph(G);
}

int main()
{
    GraphMain();

    return 0;
}
