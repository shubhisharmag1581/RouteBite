#include <stdio.h>
#include <string.h>
#include <limits.h>


int dpMax(int a, int b)
{
    return (a > b) ? a : b;
}


/* =========================================
   LONGEST COMMON SUBSEQUENCE
   ========================================= */

int lcs(
    char first[],
    char second[])
{
    int m = strlen(first);

    int n = strlen(second);


    int table[100][100] = {0};


    for (int i = 1;
         i <= m;
         i++)
    {
        for (int j = 1;
             j <= n;
             j++)
        {
            if (first[i - 1] ==
                second[j - 1])
            {
                table[i][j] =
                    table[i - 1][j - 1] + 1;
            }
            else
            {
                table[i][j] =
                    dpMax(
                        table[i - 1][j],
                        table[i][j - 1]
                    );
            }
        }
    }


    return table[m][n];
}


/* =========================================
   MATRIX CHAIN MULTIPLICATION
   ========================================= */

int matrixChain(
    int dimensions[],
    int n)
{
    int dp[20][20] = {0};


    for (int length = 2;
         length < n;
         length++)
    {
        for (int i = 1;
             i < n - length + 1;
             i++)
        {
            int j =
                i + length - 1;


            dp[i][j] =
                INT_MAX;


            for (int k = i;
                 k < j;
                 k++)
            {
                int cost =
                    dp[i][k] +
                    dp[k + 1][j] +
                    dimensions[i - 1] *
                    dimensions[k] *
                    dimensions[j];


                if (cost < dp[i][j])
                {
                    dp[i][j] = cost;
                }
            }
        }
    }


    return dp[1][n - 1];
}


/* =========================================
   OPTIMAL BST
   ========================================= */

int sumFrequency(
    int frequency[],
    int i,
    int j)
{
    int sum = 0;


    for (int k = i;
         k <= j;
         k++)
    {
        sum += frequency[k];
    }


    return sum;
}


int optimalBST(
    int frequency[],
    int n)
{
    int cost[20][20] = {0};


    for (int i = 0;
         i < n;
         i++)
    {
        cost[i][i] =
            frequency[i];
    }


    for (int length = 2;
         length <= n;
         length++)
    {
        for (int i = 0;
             i <= n - length;
             i++)
        {
            int j =
                i + length - 1;


            cost[i][j] =
                INT_MAX;


            int frequencySum =
                sumFrequency(
                    frequency,
                    i,
                    j
                );


            for (int root = i;
                 root <= j;
                 root++)
            {
                int left =
                    (root > i)
                    ? cost[i][root - 1]
                    : 0;


                int right =
                    (root < j)
                    ? cost[root + 1][j]
                    : 0;


                int current =
                    left +
                    right +
                    frequencySum;


                if (current <
                    cost[i][j])
                {
                    cost[i][j] =
                        current;
                }
            }
        }
    }


    return cost[0][n - 1];
}


/* =========================================
   DP DEMONSTRATION
   ========================================= */

void runAdvancedDPDemo(void)
{
    printf("\n========================================\n");
    printf("      DYNAMIC PROGRAMMING LAB\n");
    printf("========================================\n");


    char route1[] =
        "ABCDE";

    char route2[] =
        "ACE";


    printf(
        "\nLCS Length: %d\n",
        lcs(route1, route2)
    );


    int dimensions[] =
    {
        10,
        30,
        5,
        60
    };


    printf(
        "Minimum Matrix Chain Cost: %d\n",
        matrixChain(
            dimensions,
            4
        )
    );


    int frequencies[] =
    {
        34,
        8,
        50
    };


    printf(
        "Optimal BST Cost: %d\n",
        optimalBST(
            frequencies,
            3
        )
    );
}