#include <stdio.h>
#include "../../include/graph.h"

int findMinimumDistance(int distance[], int visited[])
{
    int minimum = INF;
    int minimumIndex = -1;

    for (int i = 0; i < MAX_NODES; i++)
    {
        if (!visited[i] && distance[i] < minimum)
        {
            minimum = distance[i];
            minimumIndex = i;
        }
    }

    return minimumIndex;
}


void printPath(int parent[], int node)
{
    if (parent[node] == -1)
    {
        printf("%d", node);
        return;
    }

    printPath(parent, parent[node]);

    printf(" -> %d", node);
}


void dijkstra(Graph *graph, int source, int destination)
{
    int distance[MAX_NODES];
    int visited[MAX_NODES];
    int parent[MAX_NODES];

    for (int i = 0; i < MAX_NODES; i++)
    {
        distance[i] = INF;
        visited[i] = 0;
        parent[i] = -1;
    }

    distance[source] = 0;


    for (int count = 0; count < MAX_NODES - 1; count++)
    {
        int current =
            findMinimumDistance(distance, visited);

        if (current == -1)
            break;

        visited[current] = 1;


        for (int neighbour = 0;
             neighbour < MAX_NODES;
             neighbour++)
        {
            int road =
                graph->adjacencyMatrix[current][neighbour];

            if (!visited[neighbour] &&
                road != INF &&
                distance[current] != INF &&
                distance[current] + road < distance[neighbour])
            {
                distance[neighbour] =
                    distance[current] + road;

                parent[neighbour] = current;
            }
        }
    }


    printf("\n========================================\n");
    printf("          ROUTE OPTIMIZATION\n");
    printf("========================================\n");


    if (distance[destination] == INF)
    {
        printf("No route available!\n");
        return;
    }


    printf("Source Node      : %d\n", source);

    printf("Destination Node : %d\n", destination);

    printf("Shortest Distance: %d km\n",
           distance[destination]);

    printf("Optimal Route    : ");

    printPath(parent, destination);

    printf("\n");

    printf("Algorithm        : Dijkstra\n");

    printf("========================================\n");
}