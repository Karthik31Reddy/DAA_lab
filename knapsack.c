#include <stdio.h>

typedef struct
{
    int value;
    int weight;
} Item;

// -------------------------------
// 1. Brute Force Approach (Recursive 0/1 Knapsack)
// -------------------------------
int max(int a, int b)
{
    return (a > b) ? a : b;
}

int knapsack_bruteforce(Item items[], int n, int capacity, int index)
{
    if (index == n || capacity == 0)
        return 0;

    if (items[index].weight > capacity)
        return knapsack_bruteforce(items, n, capacity, index + 1);
    else
    {
        int include = items[index].value + knapsack_bruteforce(items, n, capacity - items[index].weight, index + 1);
        int exclude = knapsack_bruteforce(items, n, capacity, index + 1);
        return max(include, exclude);
    }
}

// -------------------------------
// 2. Greedy Approach (Simplified Fractional Knapsack)
// -------------------------------
void sortByRatio(Item items[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - 1 - i; j++)
        {
            double r1 = (double)items[j].value / items[j].weight;
            double r2 = (double)items[j + 1].value / items[j + 1].weight;
            if (r1 < r2)
            {
                Item temp = items[j];
                items[j] = items[j + 1];
                items[j + 1] = temp;
            }
        }
    }
}

double knapsack_greedy_simple(Item items[], int n, int capacity)
{
    sortByRatio(items, n);

    double total_value = 0.0;
    int remaining = capacity;

    for (int i = 0; i < n; i++)
    {
        if (items[i].weight <= remaining)
        {
            remaining -= items[i].weight;
            total_value += items[i].value;
        }
        else
        {
            total_value += items[i].value * ((double)remaining / items[i].weight);
            break;
        }
    }
    return total_value;
}

// -------------------------------
// 3. Dynamic Programming Approach (0/1 Knapsack)
// -------------------------------
int knapsack_dp(Item items[], int n, int capacity)
{
    int **dp = (int **)malloc((n + 1) * sizeof(int *));
    for (int i = 0; i <= n; i++)
    {
        dp[i] = (int *)malloc((capacity + 1) * sizeof(int));
    }

    for (int i = 0; i <= n; i++)
    {
        for (int w = 0; w <= capacity; w++)
        {
            if (i == 0 || w == 0)
                dp[i][w] = 0;
            else if (items[i - 1].weight <= w)
                dp[i][w] = max(items[i - 1].value + dp[i - 1][w - items[i - 1].weight], dp[i - 1][w]);
            else
                dp[i][w] = dp[i - 1][w];
        }
    }
    int result = dp[n][capacity];
    for (int i = 0; i <= n; i++)
    {
        free(dp[i]);
    }
    free(dp);
    return result;
}

// -------------------------------
// Main Function to Test All Methods
// -------------------------------
int main()
{
    Item items[] = {{60, 10}, {100, 20}, {120, 30}};
    int n = sizeof(items) / sizeof(items[0]);
    int capacity = 50;

    printf("Brute Force Result: %d\n", knapsack_bruteforce(items, n, capacity, 0));
    printf("Greedy (Fractional) Result: %.2f\n", knapsack_greedy_simple(items, n, capacity));
    printf("Dynamic Programming Result: %d\n", knapsack_dp(items, n, capacity));

    return 0;
}
