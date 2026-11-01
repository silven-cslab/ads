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

typedef struct
{
    int vi, vj;
    int weight;
    bool known;
} Edge;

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

void sortedEdges(Edge *X, int n)
{
    int i, j;
    Edge key;

    for(i = 1;i<n;i++)
    {
        key = X[i];
        j = i - 1;

        while(j >= 0 && X[j].weight > key.weight)
        {
            X[j + 1] = X[j];
            j--;
        }

        X[j + 1] = key;
    }
}

void warshalls(int N, int temp[N][N])
{
    int i, j, k;

    for(k = 0;k<N;k++)
    {
        for(i = 0;i<N;i++)
        {
            for(j = 0;j<N;j++)
            {
                if(temp[i][j] == 1 || (temp[i][k] == 1 && temp[k][j] == 1))
                {
                    temp[i][j] = 1;
                }
            }
        }
    }
}

void Kruskals(Graph *G)
{
    int i, j, k, l, ne, totalCost = 0;
    bool flag;

    if(G == NULL || G -> V == 0)
    {
        printf("\nGraph is empty!!\n\n");
        return;
    }

    int N = G -> V;
    Edge X[N * N];
    int TREE[N][N], temp[N][N];

    k = 0;

    for(i = 0;i<(N - 1);i++)
    {
        for(j = i + 1;j<N;j++)
        {
            if(G -> adjMatrix[i][j] > 0)
            {
                X[k].vi = i;
                X[k].vj = j;
                X[k].weight = G -> adjMatrix[i][j];
                X[k].known = false;
                k++;
            }
        }
    }

    ne = k;

    if(ne < N - 1)
    {
        printf("\nSpanning tree is not possible!!\n\n");
        return;
    }

    for(i = 0;i<N;i++)
    {
        for(j = 0;j<N;j++)
        {
            TREE[i][j] = 0;
        }
    }

    sortedEdges(X, ne);

    printf("\n\n ===== Minimum Spanning Tree =====\n");

    l = 0;
    k = 0;

    while(k < (N - 1) && l < ne)
    {
        for(i = 0;i<N;i++)
        {
            for(j = 0;j<N;j++)
            {
                temp[i][j] = TREE[i][j];
            }
        }

        i = X[l].vi;
        j = X[l].vj;

        warshalls(N, temp);

        flag = (temp[i][j] == 1);

        if(!flag)
        {
            k++;

            TREE[i][j] = 1;
            TREE[j][i] = 1;
            X[l].known = true;
            totalCost += X[l].weight;

            printf("%d ------- %d >>> Cost = %d\n", G -> vertices[i], G -> vertices[j], X[l].weight);
        }

        l++;
    }

    if(k < N - 1)
    {
        printf("\nGraph is disconnected. Can't construct MST!!\n\n");
        return;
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
                Kruskals(G);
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
