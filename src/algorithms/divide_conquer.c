#include <stdio.h>
#include <limits.h>


int dcMaximum(int a, int b)
{
    return (a > b) ? a : b;
}


int dcMaximum3(int a, int b, int c)
{
    return dcMaximum(
        dcMaximum(a, b),
        c
    );
}


/* =========================================
   MAXIMUM CROSSING SUBARRAY
   ========================================= */

int maximumCrossingSum(
    int values[],
    int left,
    int middle,
    int right)
{
    int sum = 0;
    int leftSum = INT_MIN;

    for (int i = middle; i >= left; i--)
    {
        sum += values[i];

        if (sum > leftSum)
            leftSum = sum;
    }


    sum = 0;

    int rightSum = INT_MIN;

    for (int i = middle + 1; i <= right; i++)
    {
        sum += values[i];

        if (sum > rightSum)
            rightSum = sum;
    }


    return leftSum + rightSum;
}


/* =========================================
   DIVIDE & CONQUER MAXIMUM SUBARRAY
   ========================================= */

int maximumSubarrayDC(
    int values[],
    int left,
    int right)
{
    if (left == right)
        return values[left];


    int middle =
        left + (right - left) / 2;


    return dcMaximum3(
        maximumSubarrayDC(
            values,
            left,
            middle
        ),

        maximumSubarrayDC(
            values,
            middle + 1,
            right
        ),

        maximumCrossingSum(
            values,
            left,
            middle,
            right
        )
    );
}


/* =========================================
   FAST EXPONENTIATION
   ========================================= */

long long fastPower(
    long long base,
    int exponent)
{
    if (exponent == 0)
        return 1;


    long long half =
        fastPower(
            base,
            exponent / 2
        );


    if (exponent % 2 == 0)
        return half * half;


    return base * half * half;
}


/* =========================================
   DEMONSTRATION
   ========================================= */

void runDivideConquerDemo(void)
{
    int demandChanges[] =
    {
        -2,
        5,
        -1,
        6,
        -3,
        4
    };


    int n =
        sizeof(demandChanges) /
        sizeof(demandChanges[0]);


    printf("\n========================================\n");
    printf("        DIVIDE & CONQUER LAB\n");
    printf("========================================\n");


    printf(
        "Maximum Demand Subarray Sum: %d\n",
        maximumSubarrayDC(
            demandChanges,
            0,
            n - 1
        )
    );


    printf(
        "Fast Power 2^10: %lld\n",
        fastPower(2, 10)
    );
}