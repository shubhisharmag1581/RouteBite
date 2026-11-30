#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/graph.h"

#define API_INF 999999
#define MAX_API_RIDERS 50
#define MAX_API_NAME 50


typedef struct
{
    int id;
    char name[MAX_API_NAME];
    int node;
    int capacity;
    int currentOrders;
    int available;

} APIRider;


/* =========================================
   INITIALIZE ROUTEBITE CITY
   ========================================= */

void initializeAPICity(Graph *graph)
{
    initializeGraph(graph);

    addRoad(graph, 0, 1, 4);
    addRoad(graph, 0, 2, 3);
    addRoad(graph, 1, 2, 2);
    addRoad(graph, 1, 3, 5);
    addRoad(graph, 2, 3, 3);
    addRoad(graph, 2, 4, 6);
    addRoad(graph, 3, 4, 1);
    addRoad(graph, 3, 5, 4);
    addRoad(graph, 4, 6, 5);
    addRoad(graph, 5, 6, 2);
    addRoad(graph, 5, 7, 6);
    addRoad(graph, 6, 7, 3);
}


/* =========================================
   DIJKSTRA HELPER
   ========================================= */

int apiMinimumDistance(
    int distance[],
    int visited[])
{
    int minimum = API_INF;
    int index = -1;

    for (int i = 0; i < MAX_NODES; i++)
    {
        if (!visited[i] &&
            distance[i] < minimum)
        {
            minimum = distance[i];
            index = i;
        }
    }

    return index;
}


/* =========================================
   DIJKSTRA
   ========================================= */

int apiDijkstra(
    Graph *graph,
    int source,
    int destination,
    int path[],
    int *pathLength)
{
    int distance[MAX_NODES];
    int visited[MAX_NODES];
    int parent[MAX_NODES];

    for (int i = 0; i < MAX_NODES; i++)
    {
        distance[i] = API_INF;
        visited[i] = 0;
        parent[i] = -1;
    }

    distance[source] = 0;


    for (int count = 0;
         count < MAX_NODES - 1;
         count++)
    {
        int current =
            apiMinimumDistance(
                distance,
                visited
            );

        if (current == -1)
            break;

        visited[current] = 1;


        for (int neighbour = 0;
             neighbour < MAX_NODES;
             neighbour++)
        {
            int weight =
                graph->
                adjacencyMatrix
                [current]
                [neighbour];


            if (!visited[neighbour] &&
                weight != API_INF &&
                distance[current] != API_INF &&
                distance[current] + weight <
                distance[neighbour])
            {
                distance[neighbour] =
                    distance[current] +
                    weight;

                parent[neighbour] =
                    current;
            }
        }
    }


    if (distance[destination] ==
        API_INF)
    {
        *pathLength = 0;

        return API_INF;
    }


    int reversePath[MAX_NODES];

    int count = 0;

    int current = destination;


    while (current != -1)
    {
        reversePath[count++] =
            current;

        current =
            parent[current];
    }


    *pathLength = count;


    for (int i = 0;
         i < count;
         i++)
    {
        path[i] =
            reversePath[
                count - i - 1
            ];
    }


    return distance[destination];
}


/* =========================================
   PRINT PATH ARRAY
   ========================================= */

void printPathArray(
    int path[],
    int pathLength)
{
    printf("[");

    for (int i = 0;
         i < pathLength;
         i++)
    {
        printf(
            "%d",
            path[i]
        );

        if (i <
            pathLength - 1)
        {
            printf(",");
        }
    }

    printf("]");
}


/* =========================================
   ROUTE JSON
   ========================================= */

void printRouteJSON(
    int source,
    int destination,
    int distance,
    int path[],
    int pathLength)
{
    if (distance == API_INF)
    {
        printf(
            "{"
            "\"success\":false,"
            "\"error\":\"No route available\""
            "}"
        );

        return;
    }


    printf("{");

    printf(
        "\"success\":true,"
    );

    printf(
        "\"algorithm\":\"Dijkstra\","
    );

    printf(
        "\"backend\":\"C17\","
    );

    printf(
        "\"source\":%d,",
        source
    );

    printf(
        "\"destination\":%d,",
        destination
    );

    printf(
        "\"distance\":%d,",
        distance
    );

    printf(
        "\"path\":"
    );

    printPathArray(
        path,
        pathLength
    );

    printf("}");
}


/* =========================================
   SMART RIDER SELECTION
   ========================================= */

int selectBestRider(
    Graph *graph,
    APIRider riders[],
    int riderCount,
    int restaurantNode)
{
    int selected = -1;

    int bestDistance =
        API_INF;


    for (int i = 0;
         i < riderCount;
         i++)
    {
        if (!riders[i].available)
            continue;


        if (riders[i].currentOrders >=
            riders[i].capacity)
        {
            continue;
        }


        int path[MAX_NODES];

        int pathLength = 0;


        int distance =
            apiDijkstra(
                graph,
                riders[i].node,
                restaurantNode,
                path,
                &pathLength
            );


        if (distance <
            bestDistance)
        {
            bestDistance =
                distance;

            selected = i;
        }
    }


    return selected;
}


/* =========================================
   SMART DISPATCH
   ========================================= */

void runAPIDispatch(
    Graph *graph,
    int orderId,
    int restaurantNode,
    int destination,
    APIRider riders[],
    int riderCount)
{
    if (restaurantNode < 0 ||
        restaurantNode >= MAX_NODES ||
        destination < 0 ||
        destination >= MAX_NODES)
    {
        printf(
            "{"
            "\"success\":false,"
            "\"error\":\"Invalid restaurant or destination node\""
            "}"
        );

        return;
    }


    int selected =
        selectBestRider(
            graph,
            riders,
            riderCount,
            restaurantNode
        );


    if (selected == -1)
    {
        printf(
            "{"
            "\"success\":false,"
            "\"error\":\"No available rider\""
            "}"
        );

        return;
    }


    int pickupPath[MAX_NODES];

    int pickupLength = 0;


    int pickupDistance =
        apiDijkstra(
            graph,
            riders[selected].node,
            restaurantNode,
            pickupPath,
            &pickupLength
        );


    int deliveryPath[MAX_NODES];

    int deliveryLength = 0;


    int deliveryDistance =
        apiDijkstra(
            graph,
            restaurantNode,
            destination,
            deliveryPath,
            &deliveryLength
        );


    if (pickupDistance ==
            API_INF ||
        deliveryDistance ==
            API_INF)
    {
        printf(
            "{"
            "\"success\":false,"
            "\"error\":\"Delivery route unavailable\""
            "}"
        );

        return;
    }


    printf("{");


    printf(
        "\"success\":true,"
    );


    printf(
        "\"backend\":\"C17\","
    );


    printf(
        "\"algorithm\":\"Dijkstra\","
    );


    printf(
        "\"selection\":\"Nearest Available Rider\","
    );


    printf(
        "\"orderId\":%d,",
        orderId
    );


    printf(
        "\"riderId\":%d,",
        riders[selected].id
    );


    printf(
        "\"riderName\":\"%s\",",
        riders[selected].name
    );


    printf(
        "\"riderNode\":%d,",
        riders[selected].node
    );


    printf(
        "\"restaurantNode\":%d,",
        restaurantNode
    );


    printf(
        "\"destination\":%d,",
        destination
    );


    printf(
        "\"pickupDistance\":%d,",
        pickupDistance
    );


    printf(
        "\"pickupPath\":"
    );


    printPathArray(
        pickupPath,
        pickupLength
    );


    printf(",");


    printf(
        "\"deliveryDistance\":%d,",
        deliveryDistance
    );


    printf(
        "\"deliveryPath\":"
    );


    printPathArray(
        deliveryPath,
        deliveryLength
    );


    printf(",");


    printf(
        "\"totalDistance\":%d",
        pickupDistance +
        deliveryDistance
    );


    printf("}");
}


/* =========================================
   MAIN API
   ========================================= */

int main(
    int argc,
    char *argv[])
{
    if (argc < 2)
    {
        printf(
            "{"
            "\"success\":false,"
            "\"error\":\"Missing command\""
            "}"
        );

        return 1;
    }


    Graph cityGraph;

    initializeAPICity(
        &cityGraph
    );


    /* =====================================
       STATUS
       ===================================== */

    if (strcmp(
            argv[1],
            "status"
        ) == 0)
    {
        printf(
            "{"
            "\"success\":true,"
            "\"system\":\"RouteBite\","
            "\"backend\":\"C17\","
            "\"nodes\":8,"
            "\"status\":\"online\""
            "}"
        );

        return 0;
    }


    /* =====================================
       ROUTE
       ===================================== */

    if (strcmp(
            argv[1],
            "route"
        ) == 0)
    {
        if (argc != 4)
        {
            printf(
                "{"
                "\"success\":false,"
                "\"error\":\"Usage: route source destination\""
                "}"
            );

            return 1;
        }


        int source =
            atoi(argv[2]);

        int destination =
            atoi(argv[3]);


        if (source < 0 ||
            source >= MAX_NODES ||
            destination < 0 ||
            destination >= MAX_NODES)
        {
            printf(
                "{"
                "\"success\":false,"
                "\"error\":\"Nodes must be between 0 and 7\""
                "}"
            );

            return 1;
        }


        int path[MAX_NODES];

        int pathLength = 0;


        int distance =
            apiDijkstra(
                &cityGraph,
                source,
                destination,
                path,
                &pathLength
            );


        printRouteJSON(
            source,
            destination,
            distance,
            path,
            pathLength
        );


        return 0;
    }


    /* =====================================
       DISPATCH

       Command format:

       dispatch
       orderId
       restaurantNode
       destination
       riderCount
       riderID name node capacity load available
       ...
       ===================================== */

    if (strcmp(
            argv[1],
            "dispatch"
        ) == 0)
    {
        if (argc < 7)
        {
            printf(
                "{"
                "\"success\":false,"
                "\"error\":\"Invalid dispatch arguments\""
                "}"
            );

            return 1;
        }


        int orderId =
            atoi(argv[2]);


        int restaurantNode =
            atoi(argv[3]);


        int destination =
            atoi(argv[4]);


        int riderCount =
            atoi(argv[5]);


        if (riderCount <= 0 ||
            riderCount >
            MAX_API_RIDERS)
        {
            printf(
                "{"
                "\"success\":false,"
                "\"error\":\"Invalid rider count\""
                "}"
            );

            return 1;
        }


        int expectedArguments =
            6 +
            riderCount * 6;


        if (argc !=
            expectedArguments)
        {
            printf(
                "{"
                "\"success\":false,"
                "\"error\":\"Rider data incomplete\""
                "}"
            );

            return 1;
        }


        APIRider riders
            [MAX_API_RIDERS];


        int argumentIndex = 6;


        for (int i = 0;
             i < riderCount;
             i++)
        {
            riders[i].id =
                atoi(
                    argv[
                        argumentIndex++
                    ]
                );


            strncpy(
                riders[i].name,
                argv[
                    argumentIndex++
                ],
                MAX_API_NAME - 1
            );


            riders[i]
                .name[
                    MAX_API_NAME - 1
                ] = '\0';


            riders[i].node =
                atoi(
                    argv[
                        argumentIndex++
                    ]
                );


            riders[i].capacity =
                atoi(
                    argv[
                        argumentIndex++
                    ]
                );


            riders[i].currentOrders =
                atoi(
                    argv[
                        argumentIndex++
                    ]
                );


            riders[i].available =
                atoi(
                    argv[
                        argumentIndex++
                    ]
                );
        }


        runAPIDispatch(
            &cityGraph,
            orderId,
            restaurantNode,
            destination,
            riders,
            riderCount
        );


        return 0;
    }


    /* =====================================
       UNKNOWN COMMAND
       ===================================== */

    printf(
        "{"
        "\"success\":false,"
        "\"error\":\"Unknown command\""
        "}"
    );


    return 1;
}