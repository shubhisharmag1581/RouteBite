#include <stdio.h>
#include "../../include/graph.h"

void floydWarshall(Graph *graph)
{
    int distance[MAX_NODES][MAX_NODES];

    for (int i = 0; i < MAX_NODES; i++)
        for (int j = 0; j < MAX_NODES; j++)
            distance[i][j] = graph->adjacencyMatrix[i][j];

    for (int k = 0; k < MAX_NODES; k++)
        for (int i = 0; i < MAX_NODES; i++)
            for (int j = 0; j < MAX_NODES; j++)
            {
                if (distance[i][k] != INF &&
                    distance[k][j] != INF &&
                    distance[i][k] + distance[k][j] < distance[i][j])
                {
                    distance[i][j] =
                        distance[i][k] + distance[k][j];
                }
            }

    printf("\nALL-PAIRS SHORTEST DISTANCES\n\n");

    for (int i = 0; i < MAX_NODES; i++)
    {
        for (int j = 0; j < MAX_NODES; j++)
        {
            if (distance[i][j] == INF)
                printf("INF ");
            else
                printf("%3d ", distance[i][j]);
        }

        printf("\n");
    }
}