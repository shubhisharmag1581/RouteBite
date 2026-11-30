#ifndef SIMULATOR_H
#define SIMULATOR_H

#include "order.h"
#include "rider.h"
#include "restaurant.h"
#include "graph.h"


void smartDispatch(
    Order orders[],
    int orderCount,
    Restaurant restaurants[],
    int restaurantCount,
    Rider riders[],
    int riderCount,
    Graph *cityGraph
);

#endif