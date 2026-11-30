#include <stdio.h>
#include "../../include/graph.h"


/* =========================================
   PRIM'S ALGORITHM
   ========================================= */

void runPrim(Graph *graph)
{
    int parent[MAX_NODES];

    int key[MAX_NODES];

    int selected[MAX_NODES];


    for (int i = 0; i < MAX_NODES; i++)
    {
        key[i] = INF;

        selected[i] = 0;

        parent[i] = -1;
    }


    key[0] = 0;


    for (int count = 0;
         count < MAX_NODES - 1;
         count++)
    {
        int minimum = INF;

        int u = -1;


        for (int i = 0;
             i < MAX_NODES;
             i++)
        {
            if (!selected[i] &&
                key[i] < minimum)
            {
                minimum = key[i];

                u = i;
            }
        }


        if (u == -1)
            break;


        selected[u] = 1;


        for (int v = 0;
             v < MAX_NODES;
             v++)
        {
            int weight =
                graph->adjacencyMatrix[u][v];


            if (weight != INF &&
                weight != 0 &&
                !selected[v] &&
                weight < key[v])
            {
                parent[v] = u;

                key[v] = weight;
            }
        }
    }


    int total = 0;


    printf("\n========================================\n");
    printf("          PRIM MST RESULT\n");
    printf("========================================\n");


    for (int i = 1;
         i < MAX_NODES;
         i++)
    {
        if (parent[i] != -1)
        {
            int weight =
                graph->adjacencyMatrix
                [i][parent[i]];


            printf(
                "%d -- %d   Cost: %d\n",
                parent[i],
                i,
                weight
            );


            total += weight;
        }
    }


    printf("\nTotal MST Cost: %d\n",
           total);
}


/* =========================================
   KRUSKAL'S ALGORITHM
   ========================================= */

typedef struct
{
    int source;

    int destination;

    int weight;

} Edge;


int findParent(
    int parent[],
    int node)
{
    if (parent[node] == node)
        return node;


    return parent[node] =
        findParent(
            parent,
            parent[node]
        );
}


void unionSets(
    int parent[],
    int rank[],
    int x,
    int y)
{
    int rootX =
        findParent(parent, x);

    int rootY =
        findParent(parent, y);


    if (rootX == rootY)
        return;


    if (rank[rootX] < rank[rootY])
    {
        parent[rootX] = rootY;
    }
    else if (rank[rootX] > rank[rootY])
    {
        parent[rootY] = rootX;
    }
    else
    {
        parent[rootY] = rootX;

        rank[rootX]++;
    }
}


void runKruskal(Graph *graph)
{
    Edge edges[100];

    int edgeCount = 0;


    for (int i = 0;
         i < MAX_NODES;
         i++)
    {
        for (int j = i + 1;
             j < MAX_NODES;
             j++)
        {
            int weight =
                graph->adjacencyMatrix[i][j];


            if (weight != INF &&
                weight != 0)
            {
                edges[edgeCount].source = i;

                edges[edgeCount].destination = j;

                edges[edgeCount].weight = weight;

                edgeCount++;
            }
        }
    }


    /* Sort edges according to weight */

    for (int i = 0;
         i < edgeCount - 1;
         i++)
    {
        for (int j = i + 1;
             j < edgeCount;
             j++)
        {
            if (edges[i].weight >
                edges[j].weight)
            {
                Edge temp = edges[i];

                edges[i] = edges[j];

                edges[j] = temp;
            }
        }
    }


    int parent[MAX_NODES];

    int rank[MAX_NODES] = {0};


    for (int i = 0;
         i < MAX_NODES;
         i++)
    {
        parent[i] = i;
    }


    int total = 0;

    int selectedEdges = 0;


    printf("\n========================================\n");
    printf("        KRUSKAL MST RESULT\n");
    printf("========================================\n");


    for (int i = 0;
         i < edgeCount &&
         selectedEdges < MAX_NODES - 1;
         i++)
    {
        int x =
            findParent(
                parent,
                edges[i].source
            );


        int y =
            findParent(
                parent,
                edges[i].destination
            );


        if (x != y)
        {
            printf(
                "%d -- %d   Cost: %d\n",
                edges[i].source,
                edges[i].destination,
                edges[i].weight
            );


            total += edges[i].weight;

            selectedEdges++;


            unionSets(
                parent,
                rank,
                x,
                y
            );
        }
    }


    printf("\nTotal MST Cost: %d\n",
           total);
}