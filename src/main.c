#include <stdio.h>

#include "../include/order.h"
#include "../include/rider.h"
#include "../include/restaurant.h"
#include "../include/graph.h"
#include "../include/algorithms.h"
#include "../include/simulator.h"
#include "../include/advanced_algorithms.h"


/* =========================================
   FUNCTION PROTOTYPES
   ========================================= */

void displayMainMenu(void);

void algorithmLab(Graph *cityGraph);


/* =========================================
   MAIN MENU
   ========================================= */

void displayMainMenu(void)
{
    printf("\n\n");

    printf("====================================================\n");
    printf("                    ROUTEBITE\n");
    printf("        INTELLIGENT DELIVERY CONTROL CENTER\n");
    printf("====================================================\n");


    printf("\nORDER MANAGEMENT\n");
    printf("----------------------------------------------------\n");

    printf("1.  Add New Order\n");
    printf("2.  View All Orders\n");
    printf("3.  Sort Orders using Merge Sort\n");
    printf("4.  Sort Orders using Quick Sort\n");
    printf("5.  Search Order using Binary Search\n");


    printf("\nRESOURCE MANAGEMENT\n");
    printf("----------------------------------------------------\n");

    printf("6.  Add Restaurant\n");
    printf("7.  View Restaurants\n");
    printf("8.  Add Rider\n");
    printf("9.  View Riders\n");


    printf("\nROUTE INTELLIGENCE\n");
    printf("----------------------------------------------------\n");

    printf("10. View City Road Network\n");
    printf("11. Find Shortest Delivery Route\n");
    printf("12. Smart Order Dispatch\n");


    printf("\nLIVE OPERATIONS\n");
    printf("----------------------------------------------------\n");

    printf("13. Simulate Road Block\n");
    printf("14. Restore Road\n");


    printf("\nDAA ANALYTICS\n");
    printf("----------------------------------------------------\n");

    printf("15. Algorithm Lab 2.0\n");


    printf("\n----------------------------------------------------\n");

    printf("0.  Exit RouteBite\n");

    printf("====================================================\n");

    printf("Enter your choice: ");
}


/* =========================================
   MAIN
   ========================================= */

int main(void)
{
    Order orders[MAX_ORDERS];

    int orderCount = 0;


    Restaurant restaurants[MAX_RESTAURANTS];

    int restaurantCount = 0;


    Rider riders[MAX_RIDERS];

    int riderCount = 0;


    Graph cityGraph;


    initializeGraph(
        &cityGraph
    );


    /* =====================================
       DEFAULT CITY NETWORK
       ===================================== */

    addRoad(
        &cityGraph,
        0,
        1,
        4
    );

    addRoad(
        &cityGraph,
        0,
        2,
        3
    );

    addRoad(
        &cityGraph,
        1,
        2,
        2
    );

    addRoad(
        &cityGraph,
        1,
        3,
        5
    );

    addRoad(
        &cityGraph,
        2,
        3,
        3
    );

    addRoad(
        &cityGraph,
        2,
        4,
        6
    );

    addRoad(
        &cityGraph,
        3,
        4,
        1
    );

    addRoad(
        &cityGraph,
        3,
        5,
        4
    );

    addRoad(
        &cityGraph,
        4,
        6,
        5
    );

    addRoad(
        &cityGraph,
        5,
        6,
        2
    );

    addRoad(
        &cityGraph,
        5,
        7,
        6
    );

    addRoad(
        &cityGraph,
        6,
        7,
        3
    );


    int choice;


    printf("\n");

    printf("====================================================\n");
    printf("                    ROUTEBITE\n");
    printf("          Intelligent Food Delivery System\n");
    printf("====================================================\n");

    printf("\nSystem initialized successfully.\n");

    printf(
        "City network loaded with %d nodes.\n",
        MAX_NODES
    );


    /* =====================================
       MAIN LOOP
       ===================================== */

    do
    {
        displayMainMenu();


        if (scanf("%d", &choice) != 1)
        {
            printf(
                "\nInvalid input. "
                "Please enter a number.\n"
            );


            while (getchar() != '\n');


            choice = -1;


            continue;
        }


        switch (choice)
        {

            /* =================================
               ORDER MANAGEMENT
               ================================= */


            case 1:
            {
                addOrder(
                    orders,
                    &orderCount
                );

                break;
            }


            case 2:
            {
                displayAllOrders(
                    orders,
                    orderCount
                );

                break;
            }


            case 3:
            {
                if (orderCount == 0)
                {
                    printf(
                        "\nNo orders available "
                        "to sort.\n"
                    );

                    break;
                }


                mergeSortOrders(
                    orders,
                    0,
                    orderCount - 1
                );


                printf(
                    "\nOrders sorted using "
                    "Merge Sort.\n"
                );


                displayAllOrders(
                    orders,
                    orderCount
                );


                break;
            }


            case 4:
            {
                if (orderCount == 0)
                {
                    printf(
                        "\nNo orders available "
                        "to sort.\n"
                    );

                    break;
                }


                quickSortOrders(
                    orders,
                    0,
                    orderCount - 1
                );


                printf(
                    "\nOrders sorted using "
                    "Quick Sort.\n"
                );


                displayAllOrders(
                    orders,
                    orderCount
                );


                break;
            }


            case 5:
            {
                if (orderCount == 0)
                {
                    printf(
                        "\nNo orders available.\n"
                    );

                    break;
                }


                int searchId;


                printf(
                    "\nEnter Order ID: "
                );


                scanf(
                    "%d",
                    &searchId
                );


                /*
                    Binary search requires
                    sorted input.
                */

                mergeSortOrders(
                    orders,
                    0,
                    orderCount - 1
                );


                int iterativeResult =
                    binarySearchOrder(
                        orders,
                        orderCount,
                        searchId
                    );


                int recursiveResult =
                    recursiveBinarySearchOrder(
                        orders,
                        0,
                        orderCount - 1,
                        searchId
                    );


                printf("\n");
                printf(
                    "Iterative Binary Search: "
                );


                if (iterativeResult != -1)
                    printf("FOUND\n");
                else
                    printf("NOT FOUND\n");


                printf(
                    "Recursive Binary Search: "
                );


                if (recursiveResult != -1)
                    printf("FOUND\n");
                else
                    printf("NOT FOUND\n");


                if (iterativeResult != -1)
                {
                    displayOrder(
                        orders[iterativeResult]
                    );
                }


                break;
            }


            /* =================================
               RESTAURANTS
               ================================= */


            case 6:
            {
                addRestaurant(
                    restaurants,
                    &restaurantCount
                );

                break;
            }


            case 7:
            {
                displayRestaurants(
                    restaurants,
                    restaurantCount
                );

                break;
            }


            /* =================================
               RIDERS
               ================================= */


            case 8:
            {
                addRider(
                    riders,
                    &riderCount
                );

                break;
            }


            case 9:
            {
                displayRiders(
                    riders,
                    riderCount
                );

                break;
            }


            /* =================================
               ROUTING
               ================================= */


            case 10:
            {
                displayRoadNetwork(
                    &cityGraph
                );

                break;
            }


            case 11:
            {
                int source;

                int destination;


                printf(
                    "\nEnter Source Node (0-%d): ",
                    MAX_NODES - 1
                );


                scanf(
                    "%d",
                    &source
                );


                printf(
                    "Enter Destination Node (0-%d): ",
                    MAX_NODES - 1
                );


                scanf(
                    "%d",
                    &destination
                );


                if (
                    source < 0 ||
                    source >= MAX_NODES ||
                    destination < 0 ||
                    destination >= MAX_NODES
                )
                {
                    printf(
                        "\nInvalid node.\n"
                    );

                    break;
                }


                dijkstra(
                    &cityGraph,
                    source,
                    destination
                );


                break;
            }


            /* =================================
               SMART DISPATCH
               ================================= */


            case 12:
            {
                smartDispatch(
                    orders,
                    orderCount,
                    restaurants,
                    restaurantCount,
                    riders,
                    riderCount,
                    &cityGraph
                );


                break;
            }


            /* =================================
               ROAD DISRUPTION
               ================================= */


            case 13:
            {
                int source;

                int destination;


                printf(
                    "\nEnter first road node: "
                );


                scanf(
                    "%d",
                    &source
                );


                printf(
                    "Enter second road node: "
                );


                scanf(
                    "%d",
                    &destination
                );


                blockRoad(
                    &cityGraph,
                    source,
                    destination
                );


                printf(
                    "\nRoad blocked successfully.\n"
                );


                printf(
                    "Routes will now be "
                    "recalculated dynamically.\n"
                );


                break;
            }


            case 14:
            {
                int source;

                int destination;

                int distance;


                printf(
                    "\nEnter first road node: "
                );


                scanf(
                    "%d",
                    &source
                );


                printf(
                    "Enter second road node: "
                );


                scanf(
                    "%d",
                    &destination
                );


                printf(
                    "Enter road distance: "
                );


                scanf(
                    "%d",
                    &distance
                );


                restoreRoad(
                    &cityGraph,
                    source,
                    destination,
                    distance
                );


                break;
            }


            /* =================================
               ALGORITHM LAB
               ================================= */


            case 15:
            {
                algorithmLab(
                    &cityGraph
                );


                break;
            }


            /* =================================
               EXIT
               ================================= */


            case 0:
            {
                printf("\n");

                printf(
                    "========================================\n"
                );

                printf(
                    "        ROUTEBITE SHUTDOWN\n"
                );

                printf(
                    "========================================\n"
                );

                printf(
                    "Thank you for using RouteBite.\n"
                );


                break;
            }


            default:
            {
                printf(
                    "\nInvalid menu choice.\n"
                );
            }
        }

    }
    while (choice != 0);


    return 0;
}


/* =========================================
   ALGORITHM LAB 2.0
   ========================================= */

void algorithmLab(
    Graph *cityGraph)
{
    int choice;


    do
    {
        printf("\n\n");

        printf(
            "====================================================\n"
        );

        printf(
            "              ROUTEBITE ALGORITHM LAB 2.0\n"
        );

        printf(
            "====================================================\n"
        );


        printf("\nGRAPH & ROUTING\n");
        printf(
            "----------------------------------------------------\n"
        );

        printf(
            "1.  Bellman-Ford\n"
        );

        printf(
            "2.  Floyd-Warshall\n"
        );

        printf(
            "3.  Prim Minimum Spanning Tree\n"
        );

        printf(
            "4.  Kruskal Minimum Spanning Tree\n"
        );


        printf("\nGREEDY ALGORITHMS\n");
        printf(
            "----------------------------------------------------\n"
        );

        printf(
            "5.  Activity Selection + Fractional Knapsack\n"
        );

        printf(
            "6.  Huffman Coding\n"
        );


        printf("\nDYNAMIC PROGRAMMING\n");
        printf(
            "----------------------------------------------------\n"
        );

        printf(
            "7.  0/1 Knapsack\n"
        );

        printf(
            "8.  LCS + Matrix Chain + Optimal BST\n"
        );

        printf(
            "9.  Travelling Salesperson\n"
        );


        printf("\nDIVIDE AND CONQUER\n");
        printf(
            "----------------------------------------------------\n"
        );

        printf(
            "10. Maximum Subarray + Fast Power\n"
        );

        printf(
            "11. Celebrity Problem\n"
        );

        printf(
            "12. Classical vs Strassen Matrix Multiplication\n"
        );


        printf("\nBACKTRACKING\n");
        printf(
            "----------------------------------------------------\n"
        );

        printf(
            "13. N-Queens\n"
        );

        printf(
            "14. Sum of Subsets\n"
        );

        printf(
            "15. 0/1 Knapsack using Backtracking\n"
        );


        printf("\nBRANCH AND BOUND\n");
        printf(
            "----------------------------------------------------\n"
        );

        printf(
            "16. FIFO / LIFO / Least-Cost Comparison\n"
        );


        printf("\nFLOW & MATCHING\n");
        printf(
            "----------------------------------------------------\n"
        );

        printf(
            "17. Ford-Fulkerson Maximum Flow\n"
        );


        printf("\nNUMBER THEORY\n");
        printf(
            "----------------------------------------------------\n"
        );

        printf(
            "18. Chinese Remainder Theorem\n"
        );


        printf("\nSTRING MATCHING\n");
        printf(
            "----------------------------------------------------\n"
        );

        printf(
            "19. Naive / Rabin-Karp / KMP / Finite Automaton\n"
        );


        printf(
            "\n----------------------------------------------------\n"
        );

        printf(
            "0.  Return to RouteBite\n"
        );

        printf(
            "====================================================\n"
        );


        printf(
            "Enter Algorithm Lab choice: "
        );


        if (scanf("%d", &choice) != 1)
        {
            printf(
                "\nInvalid input.\n"
            );


            while (getchar() != '\n');


            choice = -1;


            continue;
        }


        switch (choice)
        {
            /* Bellman-Ford */

            case 1:
            {
                int source;


                printf(
                    "\nEnter source node (0-%d): ",
                    MAX_NODES - 1
                );


                scanf(
                    "%d",
                    &source
                );


                if (
                    source >= 0 &&
                    source < MAX_NODES
                )
                {
                    bellmanFord(
                        cityGraph,
                        source
                    );
                }
                else
                {
                    printf(
                        "\nInvalid source node.\n"
                    );
                }


                break;
            }


            /* Floyd-Warshall */

            case 2:
            {
                floydWarshall(
                    cityGraph
                );

                break;
            }


            /* Prim */

            case 3:
            {
                runPrim(
                    cityGraph
                );

                break;
            }


            /* Kruskal */

            case 4:
            {
                runKruskal(
                    cityGraph
                );

                break;
            }


            /* Greedy */

            case 5:
            {
                runGreedyDemo();

                break;
            }


            /* Huffman */

            case 6:
            {
                runHuffmanDemo();

                break;
            }


            /* 0/1 Knapsack DP */

            case 7:
            {
                runKnapsackDemo();

                break;
            }


            /* Advanced DP */

            case 8:
            {
                runAdvancedDPDemo();

                break;
            }


            /* TSP */

            case 9:
            {
                int start;


                printf(
                    "\nEnter starting node (0-%d): ",
                    MAX_NODES - 1
                );


                scanf(
                    "%d",
                    &start
                );


                if (
                    start >= 0 &&
                    start < MAX_NODES
                )
                {
                    runTSP(
                        cityGraph,
                        start
                    );
                }
                else
                {
                    printf(
                        "\nInvalid starting node.\n"
                    );
                }


                break;
            }


            /* Divide & Conquer */

            case 10:
            {
                runDivideConquerDemo();

                break;
            }


            /* Celebrity */

            case 11:
            {
                runCelebrityDemo();

                break;
            }


            /* Matrix Multiplication */

            case 12:
            {
                runMatrixDemo();

                break;
            }


            /* N Queens */

            case 13:
            {
                runNQueens();

                break;
            }


            /* Sum of Subsets */

            case 14:
            {
                runSumOfSubsets();

                break;
            }


            /* Backtracking Knapsack */

            case 15:
            {
                runBacktrackingKnapsack();

                break;
            }


            /* Branch & Bound */

            case 16:
            {
                runBranchBoundDemo();

                break;
            }


            /* Ford Fulkerson */

            case 17:
            {
                runFordFulkerson();

                break;
            }


            /* CRT */

            case 18:
            {
                runCRTDemo();

                break;
            }


            /* String Matching */

            case 19:
            {
                runStringDemo();

                break;
            }


            /* Back */

            case 0:
            {
                printf(
                    "\nReturning to RouteBite "
                    "Control Center...\n"
                );

                break;
            }


            default:
            {
                printf(
                    "\nInvalid Algorithm Lab choice.\n"
                );
            }
        }

    }
    while (choice != 0);
}