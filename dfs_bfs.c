#include <stdio.h>
#include <stdlib.h>

#define MAX 100

int graph[MAX][MAX]; // Adjacency matrix
int visited[MAX];
int queue[MAX];
int front = -1, rear = -1;
int num_nodes;

// Function to add an edge to the graph
void addEdge(int u, int v)
{
    graph[u][v] = 1; // Directed edge
}

// BFS Function
void bfs(int start)
{
    for (int i = 0; i < num_nodes; i++)
        visited[i] = 0;

    front = rear = -1;
    queue[++rear] = start;
    visited[start] = 1;

    printf("BFS traversal from node %d:\n", start);
    while (front != rear)
    {
        int current = queue[++front];
        printf("%d ", current);

        for (int i = 0; i < num_nodes; i++)
        {
            if (graph[current][i] && !visited[i])
            {
                queue[++rear] = i;
                visited[i] = 1;
            }
        }
    }
    printf("\n");
}

// DFS Function
void dfsUtil(int node)
{
    visited[node] = 1;
    printf("%d ", node);

    for (int i = 0; i < num_nodes; i++)
    {
        if (graph[node][i] && !visited[i])
        {
            dfsUtil(i);
        }
    }
}

void dfs(int start)
{
    for (int i = 0; i < num_nodes; i++)
        visited[i] = 0;

    printf("DFS traversal from node %d:\n", start);
    dfsUtil(start);
    printf("\n");
}

// --- Main function ---
int main()
{
    int edges, u, v, start;

    printf("Enter number of nodes: ");
    scanf("%d", &num_nodes);

    printf("Enter number of edges: ");
    scanf("%d", &edges);

    printf("Enter edges (from to):\n");
    for (int i = 0; i < edges; i++)
    {
        scanf("%d%d", &u, &v);
        addEdge(u, v);
    }

    printf("Enter starting node: ");
    scanf("%d", &start);

    bfs(start);
    dfs(start);

    return 0;
}