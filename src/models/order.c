#include <stdio.h>
#include "../../include/order.h"


void addOrder(Order orders[], int *orderCount)
{
    if (*orderCount >= MAX_ORDERS)
    {
        printf("\nOrder storage is full!\n");
        return;
    }

    Order newOrder;

    printf("\n========================================\n");
    printf("            ADD NEW ORDER\n");
    printf("========================================\n");

    printf("Enter Order ID: ");
    scanf("%d", &newOrder.orderId);

    printf("Enter Customer Name: ");
    scanf(" %49[^\n]", newOrder.customerName);

    printf("Enter Restaurant ID: ");
    scanf("%d", &newOrder.restaurantId);

    printf("Enter Destination Node: ");
    scanf("%d", &newOrder.destination);

    printf("Enter Preparation Time (minutes): ");
    scanf("%d", &newOrder.preparationTime);

    printf("Enter Priority (1 = High, 0 = Normal): ");
    scanf("%d", &newOrder.priority);

    newOrder.assignedRiderId = -1;
    newOrder.status = 0;

    orders[*orderCount] = newOrder;

    (*orderCount)++;

    printf("\nOrder #%d added successfully!\n",
           newOrder.orderId);
}


void displayOrder(Order order)
{
    printf("\n----------------------------------------\n");

    printf("Order ID         : %d\n", order.orderId);

    printf("Customer         : %s\n", order.customerName);

    printf("Restaurant ID    : %d\n", order.restaurantId);

    printf("Destination Node : %d\n", order.destination);

    printf("Preparation Time : %d minutes\n",
           order.preparationTime);


    if (order.priority == 1)
        printf("Priority         : HIGH\n");
    else
        printf("Priority         : NORMAL\n");


    if (order.status == 0)
        printf("Status           : Waiting\n");

    else if (order.status == 1)
        printf("Status           : Assigned\n");

    else
        printf("Status           : Delivered\n");


    if (order.assignedRiderId == -1)
        printf("Assigned Rider   : None\n");

    else
        printf("Assigned Rider   : %d\n",
               order.assignedRiderId);


    printf("----------------------------------------\n");
}


void displayAllOrders(Order orders[], int orderCount)
{
    if (orderCount == 0)
    {
        printf("\nNo orders available.\n");
        return;
    }


    printf("\n========================================\n");
    printf("             ALL ORDERS\n");
    printf("========================================\n");


    for (int i = 0; i < orderCount; i++)
    {
        displayOrder(orders[i]);
    }


    printf("\nTotal Orders: %d\n", orderCount);
}