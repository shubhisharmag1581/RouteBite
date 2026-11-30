#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "../../include/order.h"
#include "../../include/graph.h"
#include "../../include/algorithms.h"
#include "../../include/benchmark.h"


/* =========================================
   CREATE TEST DATA
   ========================================= */

void generateTestOrders(
    Order orders[],
    int size)
{
    for (int i = 0; i < size; i++)
    {
        orders[i].orderId =
            rand() % 10000;

        orders[i].preparationTime =
            rand() % 30 + 1;

        orders[i].priority =
            rand() % 2;

        orders[i].restaurantId = 1;

        orders[i].destination =
            rand() % MAX_NODES;

        orders[i].assignedRiderId = -1;

        orders[i].status = 0;
    }
}


/* =========================================
   COPY ORDERS
   ========================================= */

void copyOrders(
    Order source[],
    Order destination[],
    int size)
{
    for (int i = 0; i < size; i++)
    {
        destination[i] =
            source[i];
    }
}


/* =========================================
   SORTING BENCHMARK
   ========================================= */

void benchmarkSorting(void)
{
    /*
        MAX_ORDERS is currently 100,
        so benchmark using that limit.
    */

    Order original[MAX_ORDERS];

    Order mergeOrders[MAX_ORDERS];

    Order quickOrders[MAX_ORDERS];


    generateTestOrders(
        original,
        MAX_ORDERS
    );


    copyOrders(
        original,
        mergeOrders,
        MAX_ORDERS
    );


    copyOrders(
        original,
        quickOrders,
        MAX_ORDERS
    );


    clock_t start;
    clock_t end;


    /* MERGE SORT */

    start = clock();

    mergeSortOrders(
        mergeOrders,
        0,
        MAX_ORDERS - 1
    );

    end = clock();


    double mergeTime =
        ((double)(end - start) /
        CLOCKS_PER_SEC) * 1000.0;


    /* QUICK SORT */

    start = clock();

    quickSortOrders(
        quickOrders,
        0,
        MAX_ORDERS - 1
    );

    end = clock();


    double quickTime =
        ((double)(end - start) /
        CLOCKS_PER_SEC) * 1000.0;


    printf("\nSORTING PERFORMANCE\n");

    printf(
        "Dataset Size             : %d orders\n",
        MAX_ORDERS
    );

    printf(
        "Merge Sort               : %.6f ms\n",
        mergeTime
    );

    printf(
        "Quick Sort               : %.6f ms\n",
        quickTime
    );


    if (mergeTime < quickTime)
    {
        printf(
            "Faster on this run       : Merge Sort\n"
        );
    }
    else if (quickTime < mergeTime)
    {
        printf(
            "Faster on this run       : Quick Sort\n"
        );
    }
    else
    {
        printf(
            "Faster on this run       : Tie\n"
        );
    }
}


/* =========================================
   SEARCH BENCHMARK
   ========================================= */

void benchmarkSearching(void)
{
    Order orders[MAX_ORDERS];


    generateTestOrders(
        orders,
        MAX_ORDERS
    );


    /*
        Give unique predictable IDs
        for binary-search testing.
    */

    for (int i = 0; i < MAX_ORDERS; i++)
    {
        orders[i].orderId =
            1000 + i;
    }


    int target =
        1000 + MAX_ORDERS / 2;


    clock_t start;
    clock_t end;


    start = clock();


    int iterative =
        binarySearchOrder(
            orders,
            MAX_ORDERS,
            target
        );


    end = clock();


    double iterativeTime =
        ((double)(end - start) /
        CLOCKS_PER_SEC) * 1000.0;


    start = clock();


    int recursive =
        recursiveBinarySearchOrder(
            orders,
            0,
            MAX_ORDERS - 1,
            target
        );


    end = clock();


    double recursiveTime =
        ((double)(end - start) /
        CLOCKS_PER_SEC) * 1000.0;


    printf("\nSEARCHING PERFORMANCE\n");

    printf(
        "Target Order             : %d\n",
        target
    );

    printf(
        "Iterative Binary Search  : %.6f ms\n",
        iterativeTime
    );

    printf(
        "Recursive Binary Search  : %.6f ms\n",
        recursiveTime
    );

    printf(
        "Iterative Result Index   : %d\n",
        iterative
    );

    printf(
        "Recursive Result Index   : %d\n",
        recursive
    );
}


/* =========================================
   COMPLEXITY TABLE
   ========================================= */

void displayComplexityTable(void)
{
    printf("\n");
    printf(
        "============================================================\n"
    );

    printf(
        "                 ALGORITHM COMPLEXITY GUIDE\n"
    );

    printf(
        "============================================================\n"
    );

    printf(
        "%-24s %-18s %-18s\n",
        "Algorithm",
        "Time Complexity",
        "Main RouteBite Use"
    );

    printf(
        "------------------------------------------------------------\n"
    );


    printf(
        "%-24s %-18s %-18s\n",
        "Merge Sort",
        "O(n log n)",
        "Order sorting"
    );

    printf(
        "%-24s %-18s %-18s\n",
        "Quick Sort",
        "O(n log n)*",
        "Order sorting"
    );

    printf(
        "%-24s %-18s %-18s\n",
        "Binary Search",
        "O(log n)",
        "Order search"
    );

    printf(
        "%-24s %-18s %-18s\n",
        "Dijkstra",
        "O(V^2)",
        "Delivery route"
    );

    printf(
        "%-24s %-18s %-18s\n",
        "Bellman-Ford",
        "O(VE)",
        "Route comparison"
    );

    printf(
        "%-24s %-18s %-18s\n",
        "Floyd-Warshall",
        "O(V^3)",
        "All-pairs routes"
    );

    printf(
        "%-24s %-18s %-18s\n",
        "Prim",
        "O(V^2)",
        "Network MST"
    );

    printf(
        "%-24s %-18s %-18s\n",
        "Kruskal",
        "O(E log E)**",
        "Network MST"
    );

    printf(
        "%-24s %-18s %-18s\n",
        "0/1 Knapsack",
        "O(nW)",
        "Capacity allocation"
    );

    printf(
        "%-24s %-18s %-18s\n",
        "TSP",
        "Exponential",
        "Multi-delivery"
    );

    printf(
        "%-24s %-18s %-18s\n",
        "KMP",
        "O(n + m)",
        "Log matching"
    );


    printf(
        "\n* Average-case Quick Sort; worst case O(n^2).\n"
    );

    printf(
        "** With efficient edge sorting; this project's simple "
        "educational edge sort adds extra sorting cost.\n"
    );
}


/* =========================================
   EXPORT BENCHMARK
   ========================================= */

void exportBenchmarkSummary(void)
{
    FILE *file =
        fopen(
            "results/benchmark_summary.csv",
            "w"
        );


    if (file == NULL)
    {
        printf(
            "\nCould not create benchmark CSV.\n"
        );

        return;
    }


    fprintf(
        file,
        "Algorithm,Typical_Time_Complexity,RouteBite_Use\n"
    );

    fprintf(
        file,
        "Merge Sort,O(n log n),Order Sorting\n"
    );

    fprintf(
        file,
        "Quick Sort,O(n log n) average,Order Sorting\n"
    );

    fprintf(
        file,
        "Binary Search,O(log n),Order Search\n"
    );

    fprintf(
        file,
        "Dijkstra,O(V^2),Shortest Route\n"
    );

    fprintf(
        file,
        "Bellman-Ford,O(VE),Route Comparison\n"
    );

    fprintf(
        file,
        "Floyd-Warshall,O(V^3),All Pairs Routes\n"
    );

    fprintf(
        file,
        "Prim,O(V^2),Minimum Spanning Tree\n"
    );

    fprintf(
        file,
        "Kruskal,Depends on edge sort,MST Comparison\n"
    );

    fprintf(
        file,
        "0/1 Knapsack,O(nW),Capacity Allocation\n"
    );

    fprintf(
        file,
        "KMP,O(n+m),Log Search\n"
    );


    fclose(file);


    printf(
        "\nBenchmark summary exported to:\n"
    );

    printf(
        "results/benchmark_summary.csv\n"
    );
}


/* =========================================
   MAIN BENCHMARK DASHBOARD
   ========================================= */

void runPerformanceBenchmark(
    Graph *graph)
{
    /*
        Graph is retained in the interface
        so graph-specific timed comparisons
        can be added without changing the
        benchmark API.
    */

    (void)graph;


    printf("\n\n");

    printf(
        "============================================================\n"
    );

    printf(
        "             ROUTEBITE PERFORMANCE DASHBOARD\n"
    );

    printf(
        "============================================================\n"
    );


    benchmarkSorting();

    benchmarkSearching();

    displayComplexityTable();

    exportBenchmarkSummary();


    printf(
        "\n============================================================\n"
    );

    printf(
        "Benchmark completed successfully.\n"
    );

    printf(
        "============================================================\n"
    );
}