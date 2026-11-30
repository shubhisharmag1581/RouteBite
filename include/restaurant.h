#ifndef RESTAURANT_H
#define RESTAURANT_H

#define MAX_RESTAURANTS 20
#define MAX_RESTAURANT_NAME 50

typedef struct
{
    int restaurantId;
    char restaurantName[MAX_RESTAURANT_NAME];
    int locationNode;
    int activeOrders;

} Restaurant;

void addRestaurant(Restaurant restaurants[], int *restaurantCount);

void displayRestaurants(Restaurant restaurants[], int restaurantCount);

#endif