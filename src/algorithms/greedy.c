#include <stdio.h>

/* =========================================
   ACTIVITY SELECTION
   ========================================= */

typedef struct
{
    int start;
    int finish;
} Activity;

void activitySelection(void)
{
    Activity activities[] =
    {
        {1, 2},
        {3, 4},
        {0, 6},
        {5, 7},
        {8, 9},
        {5, 9}
    };

    int n = 6;

    printf("\n========================================\n");
    printf("        ACTIVITY SELECTION\n");
    printf("========================================\n");

    printf("Selected delivery slots:\n");

    int last = 0;

    printf("(%d, %d)\n",
           activities[0].start,
           activities[0].finish);

    for (int i = 1; i < n; i++)
    {
        if (activities[i].start >=
            activities[last].finish)
        {
            printf("(%d, %d)\n",
                   activities[i].start,
                   activities[i].finish);

            last = i;
        }
    }
}


/* =========================================
   FRACTIONAL KNAPSACK
   ========================================= */

typedef struct
{
    float weight;
    float value;
    float ratio;
} Item;

void fractionalKnapsack(void)
{
    Item items[] =
    {
        {10, 60, 6},
        {20, 100, 5},
        {30, 120, 4}
    };

    int n = 3;

    float capacity = 50;

    float totalValue = 0;


    /* Sort according to value/weight ratio */

    for (int i = 0; i < n - 1; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (items[i].ratio < items[j].ratio)
            {
                Item temp = items[i];
                items[i] = items[j];
                items[j] = temp;
            }
        }
    }


    for (int i = 0; i < n; i++)
    {
        if (capacity >= items[i].weight)
        {
            capacity -= items[i].weight;

            totalValue += items[i].value;
        }
        else
        {
            totalValue +=
                items[i].ratio * capacity;

            break;
        }
    }


    printf("\n========================================\n");
    printf("       FRACTIONAL KNAPSACK\n");
    printf("========================================\n");

    printf("Maximum allocation value: %.2f\n",
           totalValue);
}


/* =========================================
   GREEDY DEMO
   ========================================= */

void runGreedyDemo(void)
{
    activitySelection();

    fractionalKnapsack();
}