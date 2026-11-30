#ifndef ORDER_H
#define ORDER_H

#define MAX_NAME_LENGTH 50
#define MAX_ORDERS 100

typedef struct
{
    int orderId;
    char customerName[MAX_NAME_LENGTH];
    int restaurantId;
    int destination;
    int preparationTime;
    int priority;
    int assignedRiderId;
    int status;

} Order;


/* Function declarations */

void addOrder(Order orders[], int *orderCount);

void displayOrder(Order order);

void displayAllOrders(Order orders[], int orderCount);

#endif