#include "../../include/algorithms.h"

void swapOrders(Order *a, Order *b)
{
    Order temp = *a;
    *a = *b;
    *b = temp;
}

int partitionOrders(Order orders[], int low, int high)
{
    int pivot = orders[high].orderId;

    int i = low - 1;

    for (int j = low; j < high; j++)
    {
        if (orders[j].orderId < pivot)
        {
            i++;
            swapOrders(&orders[i], &orders[j]);
        }
    }

    swapOrders(&orders[i + 1], &orders[high]);

    return i + 1;
}

void quickSortOrders(Order orders[], int low, int high)
{
    if (low < high)
    {
        int pivotIndex = partitionOrders(orders, low, high);

        quickSortOrders(orders, low, pivotIndex - 1);
        quickSortOrders(orders, pivotIndex + 1, high);
    }
}