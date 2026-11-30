#include <stdio.h>

#define PEOPLE 4


int findCelebrity(
    int knows[PEOPLE][PEOPLE])
{
    int candidate = 0;


    for (int i = 1; i < PEOPLE; i++)
    {
        if (knows[candidate][i])
            candidate = i;
    }


    for (int i = 0; i < PEOPLE; i++)
    {
        if (i == candidate)
            continue;


        if (knows[candidate][i] ||
            !knows[i][candidate])
        {
            return -1;
        }
    }


    return candidate;
}


void runCelebrityDemo(void)
{
    /*
        In RouteBite we map this to finding a
        "central known dispatcher" in a toy
        relationship matrix.
    */

    int knows[PEOPLE][PEOPLE] =
    {
        {0, 1, 1, 0},
        {0, 0, 1, 0},
        {0, 0, 0, 0},
        {0, 0, 1, 0}
    };


    int celebrity =
        findCelebrity(knows);


    printf("\n========================================\n");
    printf("          CELEBRITY PROBLEM\n");
    printf("========================================\n");


    if (celebrity == -1)
    {
        printf(
            "No celebrity exists.\n"
        );
    }
    else
    {
        printf(
            "Celebrity index: %d\n",
            celebrity
        );
    }
}