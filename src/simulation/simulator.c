#include <stdio.h>

#include "../../include/order.h"
#include "../../include/rider.h"
#include "../../include/restaurant.h"
#include "../../include/graph.h"
#include "../../include/algorithms.h"
#include "../../include/simulator.h"


void smartDispatch(
    Order orders[],
    int orderCount,
    Restaurant restaurants[],
    int restaurantCount,
    Rider riders[],
    int riderCount,
    Graph *cityGraph)
{
    if (orderCount == 0)
    {
        printf("\nNo orders available.\n");
        return;
    }

    if (restaurantCount == 0)
    {
        printf("\nNo restaurants available.\n");
        return;
    }

    if (riderCount == 0)
    {
        printf("\nNo riders available.\n");
        return;
    }


    int orderId;

    printf("\n========================================\n");
    printf("          SMART DISPATCH SYSTEM\n");
    printf("========================================\n");

    printf("Enter Order ID to dispatch: ");
    scanf("%d", &orderId);


    int orderIndex = -1;

    for (int i = 0; i < orderCount; i++)
    {
        if (orders[i].orderId == orderId)
        {
            orderIndex = i;
            break;
        }
    }


    if (orderIndex == -1)
    {
        printf("\nOrder not found!\n");
        return;
    }


    if (orders[orderIndex].status != 0)
    {
        printf("\nThis order has already been assigned or delivered.\n");
        return;
    }


    int restaurantIndex = -1;

    for (int i = 0; i < restaurantCount; i++)
    {
        if (restaurants[i].restaurantId ==
            orders[orderIndex].restaurantId)
        {
            restaurantIndex = i;
            break;
        }
    }


    if (restaurantIndex == -1)
    {
        printf("\nRestaurant for this order was not found!\n");
        return;
    }


    int selectedRider = -1;


    for (int i = 0; i < riderCount; i++)
    {
        if (riders[i].available &&
            riders[i].currentOrders < riders[i].capacity)
        {
            selectedRider = i;
            break;
        }
    }


    if (selectedRider == -1)
    {
        printf("\nNo rider is currently available!\n");
        return;
    }


    orders[orderIndex].assignedRiderId =
        riders[selectedRider].riderId;

    orders[orderIndex].status = 1;

    riders[selectedRider].currentOrders++;


    if (riders[selectedRider].currentOrders >=
        riders[selectedRider].capacity)
    {
        riders[selectedRider].available = 0;
    }


    restaurants[restaurantIndex].activeOrders++;


    printf("\n========================================\n");
    printf("          DISPATCH CONFIRMED\n");
    printf("========================================\n");

    printf("Order ID        : %d\n",
           orders[orderIndex].orderId);

    printf("Customer        : %s\n",
           orders[orderIndex].customerName);

    printf("Restaurant      : %s\n",
           restaurants[restaurantIndex].restaurantName);

    printf("Restaurant Node : %d\n",
           restaurants[restaurantIndex].locationNode);

    printf("Customer Node   : %d\n",
           orders[orderIndex].destination);

    printf("Assigned Rider  : %s (#%d)\n",
           riders[selectedRider].riderName,
           riders[selectedRider].riderId);

    printf("\n--- Rider to Restaurant ---\n");

    dijkstra(
        cityGraph,
        riders[selectedRider].currentNode,
        restaurants[restaurantIndex].locationNode
    );


    printf("\n--- Restaurant to Customer ---\n");

    dijkstra(
        cityGraph,
        restaurants[restaurantIndex].locationNode,
        orders[orderIndex].destination
    );


    printf("\nOrder successfully assigned!\n");
}