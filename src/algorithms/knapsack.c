#include <stdio.h>

int maxValue(int a, int b)
{
    return (a > b) ? a : b;
}

int knapsack01(int capacity, int weights[], int values[], int n)
{
    int dp[51][101] = {0};

    for (int i = 1; i <= n; i++)
    {
        for (int w = 0; w <= capacity; w++)
        {
            if (weights[i - 1] <= w)
            {
                dp[i][w] =
                    maxValue(
                        values[i - 1] +
                        dp[i - 1][w - weights[i - 1]],
                        dp[i - 1][w]
                    );
            }
            else
            {
                dp[i][w] = dp[i - 1][w];
            }
        }
    }

    return dp[n][capacity];
}

void runKnapsackDemo(void)
{
    int weights[] = {2, 3, 4, 5};
    int values[]  = {12, 20, 25, 30};

    int capacity = 7;

    printf("\nRIDER CAPACITY OPTIMIZATION\n");
    printf("Maximum priority value: %d\n",
           knapsack01(capacity, weights, values, 4));
}