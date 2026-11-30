#ifndef GRAPH_H
#define GRAPH_H

#define MAX_NODES 8
#define INF 999999

typedef struct
{
    int adjacencyMatrix[MAX_NODES][MAX_NODES];
    int nodeCount;

} Graph;

void initializeGraph(Graph *graph);

void addRoad(Graph *graph, int source, int destination, int distance);

void displayRoadNetwork(Graph *graph);
void blockRoad(Graph *graph, int source, int destination);
void restoreRoad(Graph *graph, int source, int destination, int distance);

#endif