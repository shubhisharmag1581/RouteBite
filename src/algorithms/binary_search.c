#include "../../include/algorithms.h"


/* =========================================
   ITERATIVE BINARY SEARCH
   ========================================= */

int binarySearchOrder(
    Order orders[],
    int count,
    int orderId)
{
    int low = 0;

    int high =
        count - 1;


    while (low <= high)
    {
        int middle =
            low +
            (high - low) / 2;


        if (orders[middle].orderId ==
            orderId)
        {
            return middle;
        }


        if (orders[middle].orderId <
            orderId)
        {
            low =
                middle + 1;
        }
        else
        {
            high =
                middle - 1;
        }
    }


    return -1;
}


/* =========================================
   RECURSIVE BINARY SEARCH
   ========================================= */

int recursiveBinarySearchOrder(
    Order orders[],
    int low,
    int high,
    int orderId)
{
    if (low > high)
        return -1;


    int middle =
        low +
        (high - low) / 2;


    if (orders[middle].orderId ==
        orderId)
    {
        return middle;
    }


    if (orders[middle].orderId >
        orderId)
    {
        return recursiveBinarySearchOrder(
            orders,
            low,
            middle - 1,
            orderId
        );
    }


    return recursiveBinarySearchOrder(
        orders,
        middle + 1,
        high,
        orderId
    );
}