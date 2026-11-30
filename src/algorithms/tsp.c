#include <stdio.h>
#include "../../include/graph.h"

static int minimumCost = INF;

static void tspRecursive(
    Graph *graph,
    int current,
    int visited[],
    int visitedCount,
    int cost,
    int start)
{
    if (visitedCount == MAX_NODES)
    {
        int returnCost =
            graph->adjacencyMatrix[current][start];

        if (returnCost != INF &&
            cost + returnCost < minimumCost)
        {
            minimumCost = cost + returnCost;
        }

        return;
    }

    for (int next = 0; next < MAX_NODES; next++)
    {
        if (!visited[next] &&
            graph->adjacencyMatrix[current][next] != INF)
        {
            visited[next] = 1;

            tspRecursive(
                graph,
                next,
                visited,
                visitedCount + 1,
                cost + graph->adjacencyMatrix[current][next],
                start
            );

            visited[next] = 0;
        }
    }
}

void runTSP(Graph *graph, int start)
{
    int visited[MAX_NODES] = {0};

    minimumCost = INF;

    visited[start] = 1;

    tspRecursive(graph, start, visited, 1, 0, start);

    if (minimumCost == INF)
        printf("\nNo complete TSP tour exists.\n");
    else
        printf("\nMinimum TSP cost: %d km\n", minimumCost);
}