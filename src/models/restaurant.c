#include <stdio.h>
#include "../../include/restaurant.h"

void addRestaurant(Restaurant restaurants[], int *restaurantCount)
{
    if (*restaurantCount >= MAX_RESTAURANTS)
    {
        printf("\nRestaurant storage full!\n");
        return;
    }

    Restaurant r;

    printf("\n========================================\n");
    printf("          ADD RESTAURANT\n");
    printf("========================================\n");

    printf("Enter Restaurant ID: ");
    scanf("%d", &r.restaurantId);

    printf("Enter Restaurant Name: ");
    scanf(" %49[^\n]", r.restaurantName);

    printf("Enter Location Node: ");
    scanf("%d", &r.locationNode);

    r.activeOrders = 0;

    restaurants[*restaurantCount] = r;

    (*restaurantCount)++;

    printf("\nRestaurant added successfully!\n");
}

void displayRestaurants(Restaurant restaurants[], int restaurantCount)
{
    if (restaurantCount == 0)
    {
        printf("\nNo restaurants available.\n");
        return;
    }

    printf("\n========================================\n");
    printf("             RESTAURANTS\n");
    printf("========================================\n");

    for (int i = 0; i < restaurantCount; i++)
    {
        printf("\nRestaurant ID : %d\n",
               restaurants[i].restaurantId);

        printf("Name          : %s\n",
               restaurants[i].restaurantName);

        printf("Location Node : %d\n",
               restaurants[i].locationNode);

        printf("Active Orders : %d\n",
               restaurants[i].activeOrders);

        printf("----------------------------------------\n");
    }

    printf("Total Restaurants: %d\n", restaurantCount);
}