#include <stdio.h>
#include <stdlib.h>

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
        int *tempRow = g->adjMatrix[i];

        tempRow = realloc(g->adjMatrix[i], (g->V + 1) * sizeof(int));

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

Graph *insertEdge(Graph *g, int V1, int V2)
{
    int V1i = -1, V2i = -1, i;

    if (V1 == V2)
    {
        printf("\nSelf Looping isn't allowed!!\n\n");
        return g;
    }

    for (i = 0; i < (g->V); i++)
    {
        if (g->vertices[i] == V1)
        {
            V1i = i;
            break;
        }
    }

    for (i = 0; i < (g->V); i++)
    {
        if (g->vertices[i] == V2)
        {
            V2i = i;
            break;
        }
    }

    if ((V1i == -1 || V2i == -1) || (V1i > g->V || V2i > g->V))
    {
        printf("\nVertex not found!!\n\n");
        return g;
    }

    g->adjMatrix[V1i][V2i] = 1;
    g->adjMatrix[V2i][V1i] = 1;

    return g;
}

Graph *deleteEdge(Graph *g, int V1, int V2)
{
    int i, V1i = -1, V2i = -1;

    for (i = 0; i < (g->V); i++)
    {
        if (g->vertices[i] == V1)
        {
            V1i = i;
        }
    }

    for (i = 0; i < (g->V); i++)
    {
        if (g->vertices[i] == V2)
        {
            V2i = i;
        }
    }

    if (V1i == -1 || V2i == -1)
    {
        printf("\nVertex not found!!\n\n");
        return g;
    }

    g->adjMatrix[V1i][V2i] = 0;
    g->adjMatrix[V2i][V1i] = 0;

    return g;
}

Graph *deleteVertex(Graph *G, int V)
{
    int i, j, Vi = -1;

    if (G == NULL)
    {
        printf("\nGraph doesn't exist!!\n\n");
        return NULL;
    }

    for (i = 0; i < G->V; i++)
    {
        if (G->vertices[i] == V)
        {
            Vi = i;
            break;
        }
    }

    if (Vi == -1)
    {
        printf("\nVertex not found.\n\n");
        return G;
    }

    for (i = Vi; i < G->V - 1; i++)
    {
        G->vertices[i] = G->vertices[i + 1];
    }

    for (i = 0; i < G->V; i++)
    {
        for (j = Vi; j < G->V - 1; j++)
        {
            G->adjMatrix[i][j] = G->adjMatrix[i][j + 1];
        }
    }

    free(G->adjMatrix[Vi]);

    for (i = Vi; i < G->V - 1; i++)
    {
        G->adjMatrix[i] = G->adjMatrix[i + 1];
    }

    G->V--;

    int *tempVertices = realloc(G->vertices, G->V * sizeof(int));

    if (G->V > 0 && tempVertices == NULL)
    {
        printf("\nMemory reallocation failed!!\n\n");
        return G;
    }

    G->vertices = tempVertices;

    int **tempMatrix = realloc(G->adjMatrix, G->V * sizeof(int *));

    if (G->V > 0 && tempMatrix == NULL)
    {
        printf("\nMemory reallocation failed!!\n\n");
        return G;
    }

    G->adjMatrix = tempMatrix;

    for (i = 0; i < G->V; i++)
    {
        int *tempRow = realloc(G->adjMatrix[i], G->V * sizeof(int));

        if (G->V > 0 && tempRow == NULL)
        {
            printf("\nMemory reallocation failed!!\n\n");
            return G;
        }

        G->adjMatrix[i] = tempRow;
    }

    return G;
}

void destroyGraph(Graph *G)
{
    int i;

    if (G == NULL)
    {
        printf("\nGraph doesn't exist!!\n\n");
        return;
    }

    free(G->vertices);

    for (i = 0; i < G->V; i++)
    {
        if (G->adjMatrix[i] != NULL)
        {
            free(G->adjMatrix[i]);
        }
    }

    free(G->adjMatrix);
    free(G);
}

void printGraph(Graph *g)
{
    int i, j;
    if (g->V <= 0)
    {
        printf("\nGraph is empty!!\n\n");
        return;
    }
    printf("\n\nGraph - Adjacency Representation");
    printf("\n======================================\n\n  ");

    for (i = 0; i < g->V; i++)
    {
        printf("%d  ", g->vertices[i]);
    }
    printf("\n");
    for (i = 0; i < g->V; i++)
    {
        printf("%d ", g->vertices[i]);
        for (j = 0; j < g->V; j++)
        {
            printf("%d  ", g->adjMatrix[i][j]);
        }
        printf("\n");
    }
    printf("\n======================================\n\n");
}

void GraphMain()
{
    char ch;
    int v, v1, choice;

    Graph *G = malloc(sizeof(Graph));
    G->V = 0;
    G->vertices = NULL;
    G->adjMatrix = NULL;

    do
    {
        printf("\n ===== Graph Implementation: Using Adjacency Matrix\n\n");
        printf("\n1. Insert a vertex,\n2. Insert an edge,\n3. Delete an Edge,\n4. Delete a Vertex,\n5. Show Adjacency List,\n6. Exit.\n\n");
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

                G = insertEdge(G, v, v1);
                printGraph(G);
                break;

            case 3:
                printf("\nEnter the pair between which the edge should be deleted: ");
                scanf("%d%d", &v, &v1);

                G = deleteEdge(G, v, v1);
                printGraph(G);
                break;

            case 4:
                printf("\nEnter the vertex that is to be deleted: ");
                scanf("%d", &v);

                G = deleteVertex(G, v);
                printGraph(G);
                break;
            case 5:
                printGraph(G);
                break;
            case 6:
                printf("\n ....... Exit .......\n\n");
                destroyGraph(G);
                return;
            default:
                printf("\nInvalid option!!\n\n");
        }

        printf("\nDo you want to continue(Y/n)?");
        scanf(" %c", &ch);
    } while (ch == 'Y' || ch == 'y');

    destroyGraph(G);
}

int main()
{
    GraphMain();

    return 0;
}
