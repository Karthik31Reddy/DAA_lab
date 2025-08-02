#include <stdio.h>
#include <limits.h>

#define MAX 16
#define INF INT_MAX

int n;
int dist[MAX][MAX];

// For Brute Force
int visited[MAX];
int min_cost_brute = INT_MAX;
int best_path_brute[MAX];

// For DP (Held-Karp)
int dp[1 << MAX][MAX];

// ---------- Brute Force TSP ----------
void tsp_bruteforce(int pos, int count, int cost, int path[])
{
    if (count == n && dist[pos][0])
    {
        int total_cost = cost + dist[pos][0];
        if (total_cost < min_cost_brute)
        {
            min_cost_brute = total_cost;
            for (int i = 0; i < n; i++)
                best_path_brute[i] = path[i];
        }
        return;
    }

    for (int i = 0; i < n; i++)
    {
        if (!visited[i] && dist[pos][i])
        {
            visited[i] = 1;
            path[count] = i;
            tsp_bruteforce(i, count + 1, cost + dist[pos][i], path);
            visited[i] = 0;
        }
    }
}

// ---------- DP (Held-Karp) TSP ----------
int tsp_dp(int mask, int pos)
{
    if (mask == ((1 << n) - 1))
        return dist[pos][0];

    if (dp[mask][pos] != -1)
        return dp[mask][pos];

    int ans = INF;
    for (int city = 0; city < n; city++)
    {
        if ((mask & (1 << city)) == 0 && dist[pos][city] != 0)
        {
            int newAns = dist[pos][city] + tsp_dp(mask | (1 << city), city);
            if (newAns < ans)
                ans = newAns;
        }
    }
    return dp[mask][pos] = ans;
}

int main()
{
    printf("Enter number of cities (max %d): ", MAX);
    scanf("%d", &n);

    printf("Enter distance matrix:\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &dist[i][j]);

    printf("\nChoose algorithm:\n1. Brute Force\n2. Dynamic Programming (Held-Karp)\nEnter choice: ");
    int choice;
    scanf("%d", &choice);

    if (choice == 1)
    {
        // Brute Force
        for (int i = 0; i < n; i++)
            visited[i] = 0;
        int path[MAX];
        path[0] = 0;
        visited[0] = 1;

        tsp_bruteforce(0, 1, 0, path);

        printf("Minimum cost (Brute Force): %d\n", min_cost_brute);
        printf("Path: 0 ");
        for (int i = 1; i < n; i++)
            printf("-> %d ", best_path_brute[i]);
        printf("-> 0\n");
    }
    else if (choice == 2)
    {
        // DP
        for (int i = 0; i < (1 << n); i++)
            for (int j = 0; j < n; j++)
                dp[i][j] = -1;

        int answer = tsp_dp(1, 0);
        printf("Minimum cost (DP Held-Karp): %d\n", answer);
    }
    else
    {
        printf("Invalid choice\n");
    }

    return 0;
}

/*
#include <stdio.h>
#include <limits.h>

#define MAX 4   // Update size to match your matrix
#define INF INT_MAX

int n = MAX;
int dist[MAX][MAX] = {
    {0, 10, 15, 20},
    {10, 0, 35, 25},
    {15, 35, 0, 30},
    {20, 25, 30, 0}
};


int main()
{
    printf("Number of cities: %d\n", n);

    printf("\nChoose algorithm:\n1. Brute Force\n2. Dynamic Programming (Held-Karp)\nEnter choice: ");
    int choice;
    scanf("%d", &choice);

    if (choice == 1)
    {
        // Brute Force
        for (int i = 0; i < n; i++)
            visited[i] = 0;
        int path[MAX];
        path[0] = 0;
        visited[0] = 1;

        tsp_bruteforce(0, 1, 0, path);

        printf("Minimum cost (Brute Force): %d\n", min_cost_brute);
        printf("Path: 0 ");
        for (int i = 1; i < n; i++)
            printf("-> %d ", best_path_brute[i]);
        printf("-> 0\n");
    }
    else if (choice == 2)
    {
        // DP
        for (int i = 0; i < (1 << n); i++)
            for (int j = 0; j < n; j++)
                dp[i][j] = -1;

        int answer = tsp_dp(1, 0);
        printf("Minimum cost (DP Held-Karp): %d\n", answer);
    }
    else
    {
        printf("Invalid choice\n");
    }

    return 0;
}

*/