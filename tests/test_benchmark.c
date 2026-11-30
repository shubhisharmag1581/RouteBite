#include <stdio.h>

#include "../include/graph.h"
#include "../include/benchmark.h"


int main(void)
{
    Graph graph;

    initializeGraph(&graph);


    addRoad(&graph, 0, 1, 4);
    addRoad(&graph, 0, 2, 3);
    addRoad(&graph, 1, 2, 2);
    addRoad(&graph, 1, 3, 5);
    addRoad(&graph, 2, 3, 3);
    addRoad(&graph, 2, 4, 6);
    addRoad(&graph, 3, 4, 1);
    addRoad(&graph, 3, 5, 4);
    addRoad(&graph, 4, 6, 5);
    addRoad(&graph, 5, 6, 2);
    addRoad(&graph, 5, 7, 6);
    addRoad(&graph, 6, 7, 3);


    runPerformanceBenchmark(
        &graph
    );


    return 0;
}