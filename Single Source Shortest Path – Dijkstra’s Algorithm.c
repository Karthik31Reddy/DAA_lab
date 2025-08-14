#include <stdio.h>
#define INF 9999
#define MAX 100

void dijkstra(int G[MAX][MAX], int n, int start)
{
    int cost[MAX][MAX], distance[MAX], pred[MAX];
    int visited[MAX], count, mindistance, nextnode;

    // Create cost matrix
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cost[i][j] = (G[i][j] == 0) ? INF : G[i][j];

    for (int i = 0; i < n; i++)
    {
        distance[i] = cost[start][i];
        pred[i] = start;
        visited[i] = 0;
    }

    distance[start] = 0;
    visited[start] = 1;
    count = 1;

    while (count < n - 1)
    {
        mindistance = INF;
        for (int i = 0; i < n; i++)
            if (distance[i] < mindistance && !visited[i])
            {
                mindistance = distance[i];
                nextnode = i;
            }

        visited[nextnode] = 1;
        for (int i = 0; i < n; i++)
            if (!visited[i] && mindistance + cost[nextnode][i] < distance[i])
            {
                distance[i] = mindistance + cost[nextnode][i];
                pred[i] = nextnode;
            }
        count++;
    }

    printf("Vertex\tDistance from Source\n");
    for (int i = 0; i < n; i++)
        printf("%d\t%d\n", i, distance[i]);
}

int main()
{
    int G[MAX][MAX], n, start;
    printf("Enter number of vertices: ");
    scanf("%d", &n);
    printf("Enter adjacency matrix (0 for no edge):\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &G[i][j]);
    printf("Enter starting vertex: ");
    scanf("%d", &start);
    dijkstra(G, n, start);
    return 0;
}

//   output
/*
Enter number of vertices: 5
Enter adjacency matrix (0 for no edge):
0 10 0 30 100
0 0 50 0 0
0 0 0 20 10
0 0 0 0 60
0 0 0 0 0
Enter starting vertex: 0
Vertex	Distance from Source
0	0
1	10
2	60
3	30
4	70
*/