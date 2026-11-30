#include <stdio.h>
#include "../../include/graph.h"

void initializeGraph(Graph *graph)
{
    graph->nodeCount = MAX_NODES;

    for (int i = 0; i < MAX_NODES; i++)
    {
        for (int j = 0; j < MAX_NODES; j++)
        {
            if (i == j)
                graph->adjacencyMatrix[i][j] = 0;
            else
                graph->adjacencyMatrix[i][j] = INF;
        }
    }
}


void addRoad(Graph *graph, int source, int destination, int distance)
{
    if (source < 0 || source >= MAX_NODES ||
        destination < 0 || destination >= MAX_NODES)
    {
        printf("\nInvalid node!\n");
        return;
    }

    graph->adjacencyMatrix[source][destination] = distance;
    graph->adjacencyMatrix[destination][source] = distance;
}


void displayRoadNetwork(Graph *graph)
{
    printf("\n========================================\n");
    printf("          CITY ROAD NETWORK\n");
    printf("========================================\n");

    printf("\n     ");

    for (int i = 0; i < MAX_NODES; i++)
        printf("%5d", i);

    printf("\n");

    for (int i = 0; i < MAX_NODES; i++)
    {
        printf("%3d  ", i);

        for (int j = 0; j < MAX_NODES; j++)
        {
            if (graph->adjacencyMatrix[i][j] == INF)
                printf("%5s", "-");
            else
                printf("%5d", graph->adjacencyMatrix[i][j]);
        }

        printf("\n");
    }
}
void blockRoad(Graph *graph, int source, int destination)
{
    if (source < 0 || source >= MAX_NODES ||
        destination < 0 || destination >= MAX_NODES)
    {
        printf("\nInvalid nodes!\n");
        return;
    }

    graph->adjacencyMatrix[source][destination] = INF;
    graph->adjacencyMatrix[destination][source] = INF;

    printf("\nROAD BLOCKED: %d <-> %d\n", source, destination);
}

void restoreRoad(Graph *graph, int source, int destination, int distance)
{
    addRoad(graph, source, destination, distance);

    printf("\nROAD RESTORED: %d <-> %d\n", source, destination);
}