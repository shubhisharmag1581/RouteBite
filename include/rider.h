#ifndef RIDER_H
#define RIDER_H

#define MAX_RIDERS 50
#define MAX_RIDER_NAME 50

typedef struct
{
    int riderId;
    char riderName[MAX_RIDER_NAME];
    int currentNode;
    int capacity;
    int currentOrders;
    int available;

} Rider;

void addRider(Rider riders[], int *riderCount);

void displayRiders(Rider riders[], int riderCount);

#endif