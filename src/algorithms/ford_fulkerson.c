#include <stdio.h>

#define FLOW_NODES 6


int bfsFlow(
    int residual[FLOW_NODES][FLOW_NODES],
    int source,
    int sink,
    int parent[])
{
    int visited[FLOW_NODES] = {0};

    int queue[FLOW_NODES];

    int front = 0;

    int rear = 0;


    queue[rear++] = source;

    visited[source] = 1;

    parent[source] = -1;


    while (front < rear)
    {
        int u =
            queue[front++];


        for (int v = 0;
             v < FLOW_NODES;
             v++)
        {
            if (!visited[v] &&
                residual[u][v] > 0)
            {
                queue[rear++] = v;

                parent[v] = u;

                visited[v] = 1;
            }
        }
    }


    return visited[sink];
}


void runFordFulkerson(void)
{
    int capacity[FLOW_NODES][FLOW_NODES] =
    {
        {0, 16, 13, 0, 0, 0},
        {0, 0, 10, 12, 0, 0},
        {0, 4, 0, 0, 14, 0},
        {0, 0, 9, 0, 0, 20},
        {0, 0, 0, 7, 0, 4},
        {0, 0, 0, 0, 0, 0}
    };


    int residual[FLOW_NODES][FLOW_NODES];


    for (int i = 0;
         i < FLOW_NODES;
         i++)
    {
        for (int j = 0;
             j < FLOW_NODES;
             j++)
        {
            residual[i][j] =
                capacity[i][j];
        }
    }


    int source = 0;

    int sink = 5;

    int parent[FLOW_NODES];

    int maxFlow = 0;


    while (
        bfsFlow(
            residual,
            source,
            sink,
            parent
        )
    )
    {
        int pathFlow =
            999999;


        for (int v = sink;
             v != source;
             v = parent[v])
        {
            int u =
                parent[v];


            if (residual[u][v] <
                pathFlow)
            {
                pathFlow =
                    residual[u][v];
            }
        }


        for (int v = sink;
             v != source;
             v = parent[v])
        {
            int u =
                parent[v];


            residual[u][v] -=
                pathFlow;


            residual[v][u] +=
                pathFlow;
        }


        maxFlow +=
            pathFlow;
    }


    printf("\n========================================\n");
    printf("          FORD-FULKERSON\n");
    printf("========================================\n");

    printf(
        "Maximum Delivery Network Flow: %d\n",
        maxFlow
    );
}