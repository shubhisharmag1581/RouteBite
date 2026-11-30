#include <stdio.h>


int btBestValue = 0;


void knapsackBacktrack(
    int weights[],
    int values[],
    int n,
    int index,
    int capacity,
    int currentWeight,
    int currentValue)
{
    if (currentWeight >
        capacity)
    {
        return;
    }


    if (index == n)
    {
        if (currentValue >
            btBestValue)
        {
            btBestValue =
                currentValue;
        }

        return;
    }


    knapsackBacktrack(
        weights,
        values,
        n,
        index + 1,
        capacity,
        currentWeight +
        weights[index],
        currentValue +
        values[index]
    );


    knapsackBacktrack(
        weights,
        values,
        n,
        index + 1,
        capacity,
        currentWeight,
        currentValue
    );
}


void runBacktrackingKnapsack(void)
{
    int weights[] =
    {
        2,
        3,
        4,
        5
    };


    int values[] =
    {
        12,
        20,
        25,
        30
    };


    int capacity = 7;


    btBestValue = 0;


    knapsackBacktrack(
        weights,
        values,
        4,
        0,
        capacity,
        0,
        0
    );


    printf("\n========================================\n");
    printf("       BACKTRACKING KNAPSACK\n");
    printf("========================================\n");


    printf(
        "Best Value: %d\n",
        btBestValue
    );
}