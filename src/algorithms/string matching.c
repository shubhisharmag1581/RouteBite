#include <stdio.h>
#include <string.h>

#define ALPHABET_SIZE 256
#define MAX_PATTERN 100


/* =========================================
   NAIVE STRING MATCHING
   ========================================= */

void naiveSearch(
    const char text[],
    const char pattern[])
{
    int n = strlen(text);

    int m = strlen(pattern);


    printf(
        "Naive Matches       : "
    );


    for (int i = 0;
         i <= n - m;
         i++)
    {
        int j;


        for (j = 0;
             j < m;
             j++)
        {
            if (text[i + j] !=
                pattern[j])
            {
                break;
            }
        }


        if (j == m)
            printf("%d ", i);
    }


    printf("\n");
}


/* =========================================
   RABIN-KARP
   ========================================= */

void rabinKarpSearch(
    const char text[],
    const char pattern[])
{
    int n = strlen(text);

    int m = strlen(pattern);


    int base = 256;

    int prime = 101;


    int patternHash = 0;

    int textHash = 0;

    int highestPower = 1;


    for (int i = 0;
         i < m - 1;
         i++)
    {
        highestPower =
            (highestPower * base) %
            prime;
    }


    for (int i = 0;
         i < m;
         i++)
    {
        patternHash =
            (base * patternHash +
             pattern[i]) %
            prime;


        textHash =
            (base * textHash +
             text[i]) %
            prime;
    }


    printf(
        "Rabin-Karp Matches  : "
    );


    for (int i = 0;
         i <= n - m;
         i++)
    {
        if (patternHash ==
            textHash)
        {
            int j;


            for (j = 0;
                 j < m;
                 j++)
            {
                if (text[i + j] !=
                    pattern[j])
                {
                    break;
                }
            }


            if (j == m)
                printf("%d ", i);
        }


        if (i < n - m)
        {
            textHash =
                (
                    base *
                    (
                        textHash -
                        text[i] *
                        highestPower
                    )
                    +
                    text[i + m]
                )
                %
                prime;


            if (textHash < 0)
                textHash += prime;
        }
    }


    printf("\n");
}


/* =========================================
   KMP
   ========================================= */

void computeLPS(
    const char pattern[],
    int m,
    int lps[])
{
    int length = 0;

    int i = 1;


    lps[0] = 0;


    while (i < m)
    {
        if (pattern[i] ==
            pattern[length])
        {
            lps[i] =
                length + 1;

            length++;

            i++;
        }
        else
        {
            if (length != 0)
            {
                length =
                    lps[length - 1];
            }
            else
            {
                lps[i] = 0;

                i++;
            }
        }
    }
}


void kmpSearch(
    const char text[],
    const char pattern[])
{
    int n = strlen(text);

    int m = strlen(pattern);


    int lps[MAX_PATTERN];


    computeLPS(
        pattern,
        m,
        lps
    );


    int i = 0;

    int j = 0;


    printf(
        "KMP Matches         : "
    );


    while (i < n)
    {
        if (pattern[j] ==
            text[i])
        {
            i++;

            j++;
        }


        if (j == m)
        {
            printf(
                "%d ",
                i - j
            );


            j =
                lps[j - 1];
        }
        else if (
            i < n &&
            pattern[j] != text[i]
        )
        {
            if (j != 0)
            {
                j =
                    lps[j - 1];
            }
            else
            {
                i++;
            }
        }
    }


    printf("\n");
}


/* =========================================
   FINITE AUTOMATON MATCHING
   ========================================= */

int getNextState(
    const char pattern[],
    int m,
    int state,
    unsigned char character)
{
    if (state < m &&
        character ==
        (unsigned char) pattern[state])
    {
        return state + 1;
    }


    for (int nextState = state;
         nextState > 0;
         nextState--)
    {
        if ((unsigned char)
            pattern[nextState - 1] ==
            character)
        {
            int i;


            for (i = 0;
                 i < nextState - 1;
                 i++)
            {
                if (pattern[i] !=
                    pattern[
                        state -
                        nextState +
                        1 +
                        i
                    ])
                {
                    break;
                }
            }


            if (i ==
                nextState - 1)
            {
                return nextState;
            }
        }
    }


    return 0;
}


void finiteAutomatonSearch(
    const char text[],
    const char pattern[])
{
    int n = strlen(text);

    int m = strlen(pattern);


    int transition
        [MAX_PATTERN + 1]
        [ALPHABET_SIZE];


    for (int state = 0;
         state <= m;
         state++)
    {
        for (int c = 0;
             c < ALPHABET_SIZE;
             c++)
        {
            transition[state][c] =
                getNextState(
                    pattern,
                    m,
                    state,
                    (unsigned char)c
                );
        }
    }


    int state = 0;


    printf(
        "Finite Automaton    : "
    );


    for (int i = 0;
         i < n;
         i++)
    {
        state =
            transition[state]
            [(unsigned char)text[i]];


        if (state == m)
        {
            printf(
                "%d ",
                i - m + 1
            );
        }
    }


    printf("\n");
}


/* =========================================
   DEMONSTRATION
   ========================================= */

void runStringDemo(void)
{
    const char text[] =
        "ORDER_DELAY ROAD_BLOCK "
        "ORDER_DELAY RIDER_ASSIGNED";


    const char pattern[] =
        "ORDER_DELAY";


    printf("\n========================================\n");
    printf("          STRING MATCHING LAB\n");
    printf("========================================\n");


    printf(
        "Text    : %s\n",
        text
    );


    printf(
        "Pattern : %s\n\n",
        pattern
    );


    naiveSearch(
        text,
        pattern
    );


    rabinKarpSearch(
        text,
        pattern
    );


    kmpSearch(
        text,
        pattern
    );


    finiteAutomatonSearch(
        text,
        pattern
    );
}