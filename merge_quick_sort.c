#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100000

// Function to swap two integers
void swap(int *a, int *b)
{
    int t = *a;
    *a = *b;
    *b = t;
}

// ---------- Merge Sort ----------
void merge(int arr[], int l, int m, int r)
{
    int i, j, k;
    int n1 = m - l + 1;
    int n2 = r - m;

    // Create temp arrays
    int *L = (int *)malloc(n1 * sizeof(int));
    int *R = (int *)malloc(n2 * sizeof(int));

    for (i = 0; i < n1; i++)
        L[i] = arr[l + i];
    for (j = 0; j < n2; j++)
        R[j] = arr[m + 1 + j];

    // Merge the temp arrays back into arr[l..r]
    i = j = 0;
    k = l;

    while (i < n1 && j < n2)
    {
        if (L[i] <= R[j])
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }

    while (i < n1)
        arr[k++] = L[i++];
    while (j < n2)
        arr[k++] = R[j++];

    free(L);
    free(R);
}

void mergeSort(int arr[], int l, int r)
{
    if (l < r)
    {
        int m = l + (r - l) / 2;

        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);

        merge(arr, l, m, r);
    }
}

// ---------- Quick Sort ----------
int partition(int arr[], int low, int high)
{
    int pivot = arr[high]; // pivot
    int i = (low - 1);     // index of smaller element

    for (int j = low; j <= high - 1; j++)
    {
        if (arr[j] < pivot)
        {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }

    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

void quickSort(int arr[], int low, int high)
{
    if (low < high)
    {
        int pi = partition(arr, low, high);

        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// ---------- Utility ----------
void copyArray(int dest[], int src[], int n)
{
    for (int i = 0; i < n; i++)
        dest[i] = src[i];
}

void printArray(int arr[], int n)
{
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

// ---------- Main ----------
int main()
{
    int arr[MAX], arr1[MAX], arr2[MAX], n;
    clock_t start, end;
    double time_merge, time_quick;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    if (n > MAX)
    {
        printf("Too many elements.\n");
        return 1;
    }

    printf("Enter elements:\n");
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    copyArray(arr1, arr, n);
    copyArray(arr2, arr, n);

    // Time Merge Sort
    start = clock();
    mergeSort(arr1, 0, n - 1);
    end = clock();
    time_merge = ((double)(end - start)) / CLOCKS_PER_SEC;

    // Time Quick Sort
    start = clock();
    quickSort(arr2, 0, n - 1);
    end = clock();
    time_quick = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("\nSorted array (Merge Sort):\n");
    printArray(arr1, n);
    printf("Time taken by Merge Sort: %.6f seconds\n", time_merge);

    printf("\nSorted array (Quick Sort):\n");
    printArray(arr2, n);
    printf("Time taken by Quick Sort: %.6f seconds\n", time_quick);

    return 0;
}