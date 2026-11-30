#include <stdio.h>
#include "../../include/rider.h"


void addRider(Rider riders[], int *riderCount)
{
    if (*riderCount >= MAX_RIDERS)
    {
        printf("\nRider storage is full!\n");
        return;
    }

    Rider newRider;

    printf("\n========================================\n");
    printf("              ADD RIDER\n");
    printf("========================================\n");

    printf("Enter Rider ID: ");
    scanf("%d", &newRider.riderId);

    printf("Enter Rider Name: ");
    scanf(" %49[^\n]", newRider.riderName);

    printf("Enter Current Location Node (0-7): ");
    scanf("%d", &newRider.currentNode);

    printf("Enter Maximum Order Capacity: ");
    scanf("%d", &newRider.capacity);

    newRider.currentOrders = 0;
    newRider.available = 1;

    riders[*riderCount] = newRider;

    (*riderCount)++;

    printf("\nRider #%d added successfully!\n",
           newRider.riderId);
}


void displayRiders(Rider riders[], int riderCount)
{
    printf("\n========================================\n");
    printf("                RIDERS\n");
    printf("========================================\n");

    if (riderCount == 0)
    {
        printf("No riders available.\n");
        printf("========================================\n");
        return;
    }

    for (int i = 0; i < riderCount; i++)
    {
        printf("\nRider ID      : %d\n",
               riders[i].riderId);

        printf("Name          : %s\n",
               riders[i].riderName);

        printf("Current Node  : %d\n",
               riders[i].currentNode);

        printf("Order Load    : %d/%d\n",
               riders[i].currentOrders,
               riders[i].capacity);

        if (riders[i].available == 1)
        {
            printf("Status        : AVAILABLE\n");
        }
        else
        {
            printf("Status        : UNAVAILABLE\n");
        }

        printf("----------------------------------------\n");
    }

    printf("Total Riders: %d\n", riderCount);
}