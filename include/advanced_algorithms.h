#ifndef ADVANCED_ALGORITHMS_H
#define ADVANCED_ALGORITHMS_H

#include "graph.h"

/* =========================================
   GREEDY ALGORITHMS
   ========================================= */

void runGreedyDemo(void);

void runHuffmanDemo(void);

void runPrim(Graph *graph);

void runKruskal(Graph *graph);


/* =========================================
   DYNAMIC PROGRAMMING
   ========================================= */

void runKnapsackDemo(void);

void runAdvancedDPDemo(void);

void runTSP(Graph *graph, int start);


/* =========================================
   DIVIDE AND CONQUER
   ========================================= */

void runDivideConquerDemo(void);

void runCelebrityDemo(void);

void runMatrixDemo(void);


/* =========================================
   BACKTRACKING
   ========================================= */

void runNQueens(void);

void runSumOfSubsets(void);

void runBacktrackingKnapsack(void);


/* =========================================
   BRANCH AND BOUND
   ========================================= */

void runBranchBoundDemo(void);


/* =========================================
   NETWORK FLOW
   ========================================= */

void runFordFulkerson(void);


/* =========================================
   NUMBER THEORY
   ========================================= */

void runCRTDemo(void);


/* =========================================
   STRING MATCHING
   ========================================= */

void runStringDemo(void);

#endif