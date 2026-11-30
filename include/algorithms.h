#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include "order.h"
#include "graph.h"


/* =========================================
   SORTING
   ========================================= */

void mergeSortOrders(
    Order orders[],
    int left,
    int right
);

void quickSortOrders(
    Order orders[],
    int low,
    int high
);


/* =========================================
   SEARCHING
   ========================================= */

int binarySearchOrder(
    Order orders[],
    int count,
    int orderId
);

int recursiveBinarySearchOrder(
    Order orders[],
    int low,
    int high,
    int orderId
);


/* =========================================
   GRAPH ALGORITHMS
   ========================================= */

void dijkstra(
    Graph *graph,
    int source,
    int destination
);

void bellmanFord(
    Graph *graph,
    int source
);

void floydWarshall(
    Graph *graph
);

#endif