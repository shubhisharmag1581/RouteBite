#include <stdio.h>

int chineseRemainder(
    int remainder[],
    int modulus[],
    int n)
{
    int x = 0;

    while (1)
    {
        int valid = 1;

        for (int i = 0; i < n; i++)
        {
            if (x % modulus[i] != remainder[i])
            {
                valid = 0;
                break;
            }
        }

        if (valid)
            return x;

        x++;
    }
}

void runCRTDemo(void)
{
    int remainder[] = {2, 3, 2};
    int modulus[] = {3, 5, 7};

    printf("\nCRT reconstructed value: %d\n",
           chineseRemainder(remainder, modulus, 3));
}