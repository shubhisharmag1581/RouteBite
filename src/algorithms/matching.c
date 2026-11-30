#include <stdio.h>

#define MAX_MATCH 20

int tryMatch(
    int rider,
    int compatibility[MAX_MATCH][MAX_MATCH],
    int orderCount,
    int seen[],
    int matchedOrder[])
{
    for (int order = 0; order < orderCount; order++)
    {
        if (compatibility[rider][order] && !seen[order])
        {
            seen[order] = 1;

            if (matchedOrder[order] == -1 ||
                tryMatch(
                    matchedOrder[order],
                    compatibility,
                    orderCount,
                    seen,
                    matchedOrder))
            {
                matchedOrder[order] = rider;
                return 1;
            }
        }
    }

    return 0;
}

int maximumMatching(
    int compatibility[MAX_MATCH][MAX_MATCH],
    int riderCount,
    int orderCount)
{
    int matchedOrder[MAX_MATCH];

    for (int i = 0; i < orderCount; i++)
        matchedOrder[i] = -1;

    int result = 0;

    for (int rider = 0; rider < riderCount; rider++)
    {
        int seen[MAX_MATCH] = {0};

        result += tryMatch(
            rider,
            compatibility,
            orderCount,
            seen,
            matchedOrder);
    }

    return result;
}