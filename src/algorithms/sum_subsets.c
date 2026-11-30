#include <stdio.h>


void subsetSearch(
    int values[],
    int n,
    int index,
    int currentSum,
    int target,
    int selected[])
{
    if (currentSum == target)
    {
        printf("Subset: ");

        for (int i = 0;
             i < index;
             i++)
        {
            if (selected[i])
            {
                printf(
                    "%d ",
                    values[i]
                );
            }
        }

        printf("\n");

        return;
    }


    if (index >= n ||
        currentSum > target)
    {
        return;
    }


    selected[index] = 1;


    subsetSearch(
        values,
        n,
        index + 1,
        currentSum + values[index],
        target,
        selected
    );


    selected[index] = 0;


    subsetSearch(
        values,
        n,
        index + 1,
        currentSum,
        target,
        selected
    );
}


void runSumOfSubsets(void)
{
    int values[] =
    {
        5,
        10,
        12,
        13,
        15,
        18
    };


    int selected[6] =
    {
        0
    };


    int target = 30;


    printf("\n========================================\n");
    printf("          SUM OF SUBSETS\n");
    printf("========================================\n");

    printf(
        "Target = %d\n\n",
        target
    );


    subsetSearch(
        values,
        6,
        0,
        0,
        target,
        selected
    );
}