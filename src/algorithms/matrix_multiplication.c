#include <stdio.h>


void classicalMatrixMultiply(
    int A[2][2],
    int B[2][2],
    int C[2][2])
{
    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            C[i][j] = 0;

            for (int k = 0; k < 2; k++)
            {
                C[i][j] +=
                    A[i][k] *
                    B[k][j];
            }
        }
    }
}


void strassen2x2(
    int A[2][2],
    int B[2][2],
    int C[2][2])
{
    int m1 =
        (A[0][0] + A[1][1]) *
        (B[0][0] + B[1][1]);

    int m2 =
        (A[1][0] + A[1][1]) *
        B[0][0];

    int m3 =
        A[0][0] *
        (B[0][1] - B[1][1]);

    int m4 =
        A[1][1] *
        (B[1][0] - B[0][0]);

    int m5 =
        (A[0][0] + A[0][1]) *
        B[1][1];

    int m6 =
        (A[1][0] - A[0][0]) *
        (B[0][0] + B[0][1]);

    int m7 =
        (A[0][1] - A[1][1]) *
        (B[1][0] + B[1][1]);


    C[0][0] =
        m1 + m4 - m5 + m7;

    C[0][1] =
        m3 + m5;

    C[1][0] =
        m2 + m4;

    C[1][1] =
        m1 - m2 + m3 + m6;
}


void printMatrix2x2(
    int matrix[2][2])
{
    for (int i = 0; i < 2; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            printf(
                "%5d",
                matrix[i][j]
            );
        }

        printf("\n");
    }
}


void runMatrixDemo(void)
{
    int A[2][2] =
    {
        {1, 2},
        {3, 4}
    };


    int B[2][2] =
    {
        {5, 6},
        {7, 8}
    };


    int classical[2][2];

    int strassen[2][2];


    classicalMatrixMultiply(
        A,
        B,
        classical
    );


    strassen2x2(
        A,
        B,
        strassen
    );


    printf("\n========================================\n");
    printf("       MATRIX MULTIPLICATION\n");
    printf("========================================\n");


    printf("\nClassical Result:\n");

    printMatrix2x2(
        classical
    );


    printf("\nStrassen Result:\n");

    printMatrix2x2(
        strassen
    );
}