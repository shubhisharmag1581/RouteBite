#include <stdio.h>

#define NQ 4

int safeQueen(int board[NQ][NQ], int row, int col)
{
    for (int i = 0; i < col; i++)
        if (board[row][i])
            return 0;

    for (int i = row, j = col; i >= 0 && j >= 0; i--, j--)
        if (board[i][j])
            return 0;

    for (int i = row, j = col; i < NQ && j >= 0; i++, j--)
        if (board[i][j])
            return 0;

    return 1;
}

int solveQueens(int board[NQ][NQ], int col)
{
    if (col >= NQ)
        return 1;

    for (int row = 0; row < NQ; row++)
    {
        if (safeQueen(board, row, col))
        {
            board[row][col] = 1;

            if (solveQueens(board, col + 1))
                return 1;

            board[row][col] = 0;
        }
    }

    return 0;
}

void runNQueens(void)
{
    int board[NQ][NQ] = {0};

    if (!solveQueens(board, 0))
    {
        printf("No solution.\n");
        return;
    }

    printf("\nN-QUEENS VALIDATION\n");

    for (int i = 0; i < NQ; i++)
    {
        for (int j = 0; j < NQ; j++)
            printf("%d ", board[i][j]);

        printf("\n");
    }
}