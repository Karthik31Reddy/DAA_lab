#include <stdio.h>
#include <stdlib.h>

#define MAX 100
#define INF 9999

int cost[MAX][MAX], visited[MAX], parent[MAX];
int n;

// ---------- Kruskal Helper Functions ----------
int find(int i)
{
    while (parent[i])
        i = parent[i];
    return i;
}

int union_set(int i, int j)
{
    if (i != j)
    {
        parent[j] = i;
        return 1;
    }
    return 0;
}

// ---------- Prim's Algorithm ----------
void prim()
{
    int i, j, min, u = 0, v = 0;
    int ne = 1, mincost = 0;
    for (i = 1; i <= n; i++)
        visited[i] = 0;

    visited[1] = 1;

    printf("\nPrim's Algorithm - Minimum Spanning Tree:\n");
    printf("Edge\tWeight\n");

    while (ne < n)
    {
        min = INF;
        for (i = 1; i <= n; i++)
        {
            if (visited[i])
            {
                for (j = 1; j <= n; j++)
                {
                    if (!visited[j] && cost[i][j] < min)
                    {
                        min = cost[i][j];
                        u = i;
                        v = j;
                    }
                }
            }
        }

        visited[v] = 1;
        printf("%d - %d\t%d\n", u, v, min);
        mincost += min;
        ne++;
    }

    printf("Total Minimum Cost = %d\n", mincost);
}

// ---------- Kruskal's Algorithm ----------
void kruskal()
{
    int i, j, a, b, u, v;
    int ne = 1, min, mincost = 0;

    for (i = 1; i <= n; i++)
        parent[i] = 0;

    printf("\nKruskal's Algorithm - Minimum Spanning Tree:\n");
    printf("Edge\tWeight\n");

    while (ne < n)
    {
        min = INF;
        for (i = 1; i <= n; i++)
        {
            for (j = 1; j <= n; j++)
            {
                if (cost[i][j] < min)
                {
                    min = cost[i][j];
                    a = u = i;
                    b = v = j;
                }
            }
        }

        u = find(u);
        v = find(v);

        if (union_set(u, v))
        {
            printf("%d - %d\t%d\n", a, b, min);
            mincost += min;
            ne++;
        }

        cost[a][b] = cost[b][a] = INF;
    }

    printf("Total Minimum Cost = %d\n", mincost);
}

// ---------- Main ----------
int main()
{
    int i, j, choice;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter the cost adjacency matrix (0 for no edge):\n");
    for (i = 1; i <= n; i++)
    {
        for (j = 1; j <= n; j++)
        {
            scanf("%d", &cost[i][j]);
            if (cost[i][j] == 0)
                cost[i][j] = INF;
        }
    }

    printf("\nChoose Algorithm to find Minimum Spanning Tree:\n");
    printf("1. Prim's Algorithm\n");
    printf("2. Kruskal's Algorithm\n");
    printf("Enter your choice (1 or 2): ");
    scanf("%d", &choice);

    if (choice == 1)
        prim();
    else if (choice == 2)
        kruskal();
    else
        printf("Invalid choice.\n");

    return 0;
}