#include <stdio.h>
#include "../../include/graph.h"

void bellmanFord(Graph *graph, int source)
{
    int distance[MAX_NODES];

    for (int i = 0; i < MAX_NODES; i++)
        distance[i] = INF;

    distance[source] = 0;

    for (int k = 0; k < MAX_NODES - 1; k++)
    {
        for (int u = 0; u < MAX_NODES; u++)
        {
            for (int v = 0; v < MAX_NODES; v++)
            {
                int weight = graph->adjacencyMatrix[u][v];

                if (weight != INF &&
                    distance[u] != INF &&
                    distance[u] + weight < distance[v])
                {
                    distance[v] = distance[u] + weight;
                }
            }
        }
    }

    printf("\nBELLMAN-FORD RESULTS\n");

    for (int i = 0; i < MAX_NODES; i++)
        printf("Node %d : %d\n", i, distance[i]);
}