
#include <stdio.h>

#define MAX 4
#define INF 1000000

int graph[MAX][MAX] = {
    {0, 5, INF, 10},
    {INF, 0, 3, INF},
    {INF, INF, 0, 1},
    {INF, INF, 4, 0}};

int dist[MAX][MAX];
int num_nodes = MAX;

void floydWarshall()
{
    for (int i = 0; i < num_nodes; i++)
        for (int j = 0; j < num_nodes; j++)
            dist[i][j] = graph[i][j];

    for (int k = 0; k < num_nodes; k++)
    {
        for (int i = 0; i < num_nodes; i++)
        {
            for (int j = 0; j < num_nodes; j++)
            {
                if (dist[i][k] + dist[k][j] < dist[i][j])
                    dist[i][j] = dist[i][k] + dist[k][j];
            }
        }
    }
}

void printDistanceMatrix()
{
    printf("All pairs shortest path matrix:\n");
    for (int i = 0; i < num_nodes; i++)
    {
        for (int j = 0; j < num_nodes; j++)
        {
            if (dist[i][j] == INF)
                printf("INF ");
            else
                printf("%3d ", dist[i][j]);
        }
        printf("\n");
    }
}

int main()
{
    floydWarshall();
    printDistanceMatrix();
    return 0;
}
