#include <stdio.h>

#define HUFFMAN_SIZE 20

typedef struct
{
    char symbol;
    int frequency;
} HuffmanItem;

void runHuffmanDemo(void)
{
    HuffmanItem items[] =
    {
        {'O', 5},
        {'R', 9},
        {'D', 12},
        {'E', 13},
        {'L', 16},
        {'A', 45}
    };

    int n = 6;
    int frequency[HUFFMAN_SIZE];

    for (int i = 0; i < n; i++)
        frequency[i] = items[i].frequency;

    int size = n;
    int totalCost = 0;

    while (size > 1)
    {
        /* Sort frequencies */
        for (int i = 0; i < size - 1; i++)
        {
            for (int j = i + 1; j < size; j++)
            {
                if (frequency[i] > frequency[j])
                {
                    int temp = frequency[i];
                    frequency[i] = frequency[j];
                    frequency[j] = temp;
                }
            }
        }

        int combined = frequency[0] + frequency[1];

        totalCost += combined;

        frequency[0] = combined;

        for (int i = 1; i < size - 1; i++)
            frequency[i] = frequency[i + 1];

        size--;
    }

    printf("\n========================================\n");
    printf("          HUFFMAN CODING\n");
    printf("========================================\n");

    printf("Symbols used for delivery-log demo:\n");

    for (int i = 0; i < n; i++)
        printf("%c : %d\n",
               items[i].symbol,
               items[i].frequency);

    printf("\nWeighted Huffman Cost: %d\n",
           totalCost);
}
