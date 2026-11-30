#include "../../include/algorithms.h"

void merge(Order orders[], int left, int mid, int right)
{
    int n1 = mid - left + 1;
    int n2 = right - mid;

    Order leftArray[MAX_ORDERS];
    Order rightArray[MAX_ORDERS];

    for (int i = 0; i < n1; i++)
        leftArray[i] = orders[left + i];

    for (int j = 0; j < n2; j++)
        rightArray[j] = orders[mid + 1 + j];

    int i = 0;
    int j = 0;
    int k = left;

    while (i < n1 && j < n2)
    {
        if (leftArray[i].orderId <= rightArray[j].orderId)
            orders[k++] = leftArray[i++];
        else
            orders[k++] = rightArray[j++];
    }

    while (i < n1)
        orders[k++] = leftArray[i++];

    while (j < n2)
        orders[k++] = rightArray[j++];
}

void mergeSortOrders(Order orders[], int left, int right)
{
    if (left < right)
    {
        int mid = left + (right - left) / 2;

        mergeSortOrders(orders, left, mid);
        mergeSortOrders(orders, mid + 1, right);

        merge(orders, left, mid, right);
    }
}