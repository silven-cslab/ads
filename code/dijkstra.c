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

int searchMin(int *d, bool *known, int size)
{
    int min = INFINITY, i, minIndex = -1;

    for(i = 0;i<size;i++)
    {
        if(!known[i] && d[i] < min)
        {
            min = d[i];
            minIndex = i;
        }
    }

    return minIndex;
}

int Dijkstra(Graph *G, int src)
{
    int i, j, k, path[G -> V], d[G -> V];
    bool known[G -> V], complete;

    int srci = indexV(G, src);

    if(srci == -1)
    {
        printf("\nSource vertex doesn't exist in the graph!!\n\n");
        return 1;
    }

    for(i = 0;i < (G -> V);i++)
    {
        known[i] = false;

        if(G -> adjMatrix[srci][i] != 0)
        {
            d[i] = G -> adjMatrix[srci][i];
            path[i] = src;
        }
        else
        {
            d[i] = INFINITY;
            path[i] = -1;
        }
    }

    known[srci] = true;
    d[srci] = 0;
    path[srci] = src;

    complete = false;

    printf("\nChose vertex: %d", src);
    printf("\n+===============+=======+=======+=======+\n");
    printf("| Vertex\t| Known\t| Path\t| d[i]\t|\n");

    for(i = 0;i<(G -> V);i++)
    {
        printf("|    %d\t\t| %s\t| %d\t| %d\t|\n", G -> vertices[i], known[i] ? "True" : "False", path[i], d[i]);
    }

    printf("+===============+=======+=======+=======+\n");

    while(!complete)
    {
        j = searchMin(&d[0], &known[0], G -> V);

        if(j == -1)
        {
            break;
        }

        known[j] = true;

        for(i = 0;i < (G -> V);i++)
        {
            if((known[i] == false) && (G -> adjMatrix[j][i] != 0))
            {
                if(d[j] + G -> adjMatrix[j][i] < d[i])
                {
                    d[i] = d[j] + G -> adjMatrix[j][i];
                    path[i] = G -> vertices[j];
                }
            }
        }

        printf("\nChose vertex: %d", G -> vertices[j]);
        printf("\n+===============+=======+=======+=======+\n");
        printf("| Vertex\t| Known\t| Path\t| d[i]\t|\n");

        for(k = 0;k<(G -> V);k++)
        {
            printf("|    %d\t\t| %s\t| %d\t| %d\t|\n", G -> vertices[k], known[k] ? "True" : "False", path[k], d[k]);
        }

        printf("+===============+=======+=======+=======+\n");

        complete = true;

        for(i = 0;i< (G -> V);i++)
        {
            if(known[i] == false)
            {
                complete = false;
                break;
            }
        }
    }

    return 0;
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
        printf("1. Insert a vertex,\n2. Insert an edge,\n3. Show Adjacency Matrix,\n4. Shortest Paths,\n5. Exit.\n\n");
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
                printf("\nEnter the source vertex: ");
                scanf("%d", &v);

                Dijkstra(G, v);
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
