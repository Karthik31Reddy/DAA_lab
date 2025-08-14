#include <stdio.h>
#include <stdbool.h>

#define NMAX 20

// --------- N-Queens ---------
int N;
bool isSafeQueen(int board[NMAX][NMAX], int row, int col)
{
    for (int i = 0; i < col; i++)
        if (board[row][i])
            return false;
    for (int i = row, j = col; i >= 0 && j >= 0; i--, j--)
        if (board[i][j])
            return false;
    for (int i = row, j = col; j >= 0 && i < N; i++, j--)
        if (board[i][j])
            return false;
    return true;
}

bool solveNQUtil(int board[NMAX][NMAX], int col)
{
    if (col >= N)
        return true;
    for (int i = 0; i < N; i++)
    {
        if (isSafeQueen(board, i, col))
        {
            board[i][col] = 1;
            if (solveNQUtil(board, col + 1))
                return true;
            board[i][col] = 0;
        }
    }
    return false;
}

void solveNQ()
{
    int board[NMAX][NMAX] = {0};
    if (!solveNQUtil(board, 0))
    {
        printf("Solution does not exist\n");
        return;
    }
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
            printf("%d ", board[i][j]);
        printf("\n");
    }
}

// --------- Hamiltonian Cycle ---------
int V, path[NMAX];
int graphHam[NMAX][NMAX];

bool isSafeHam(int v, int pos)
{
    if (graphHam[path[pos - 1]][v] == 0)
        return false;
    for (int i = 0; i < pos; i++)
        if (path[i] == v)
            return false;
    return true;
}

bool hamCycleUtil(int pos)
{
    if (pos == V)
    {
        return graphHam[path[pos - 1]][path[0]] == 1;
    }
    for (int v = 1; v < V; v++)
    {
        if (isSafeHam(v, pos))
        {
            path[pos] = v;
            if (hamCycleUtil(pos + 1))
                return true;
            path[pos] = -1;
        }
    }
    return false;
}

void hamCycle()
{
    for (int i = 0; i < V; i++)
        path[i] = -1;
    path[0] = 0;
    if (!hamCycleUtil(1))
    {
        printf("No Hamiltonian cycle exists\n");
        return;
    }
    for (int i = 0; i < V; i++)
        printf("%d ", path[i]);
    printf("%d\n", path[0]);
}

// --------- Graph Coloring ---------
int colorGraph[NMAX][NMAX], colors[NMAX], mColors;

bool isSafeColor(int v, int c)
{
    for (int i = 0; i < V; i++)
        if (colorGraph[v][i] && colors[i] == c)
            return false;
    return true;
}

bool graphColorUtil(int v)
{
    if (v == V)
        return true;
    for (int c = 1; c <= mColors; c++)
    {
        if (isSafeColor(v, c))
        {
            colors[v] = c;
            if (graphColorUtil(v + 1))
                return true;
            colors[v] = 0;
        }
    }
    return false;
}

void graphColoring()
{
    for (int i = 0; i < V; i++)
        colors[i] = 0;
    if (!graphColorUtil(0))
    {
        printf("No solution\n");
        return;
    }
    for (int i = 0; i < V; i++)
        printf("Vertex %d ---> Color %d\n", i, colors[i]);
}

int main()
{
    int choice;
    printf("Choose problem:\n1. N-Queens\n2. Hamiltonian Cycle\n3. Graph Coloring\nEnter choice: ");
    scanf("%d", &choice);

    if (choice == 1)
    {
        printf("Enter N: ");
        scanf("%d", &N);
        solveNQ();
    }
    else if (choice == 2)
    {
        printf("Enter number of vertices: ");
        scanf("%d", &V);
        printf("Enter adjacency matrix:\n");
        for (int i = 0; i < V; i++)
            for (int j = 0; j < V; j++)
                scanf("%d", &graphHam[i][j]);
        hamCycle();
    }
    else
    {
        printf("Enter number of vertices: ");
        scanf("%d", &V);
        printf("Enter adjacency matrix:\n");
        for (int i = 0; i < V; i++)
            for (int j = 0; j < V; j++)
                scanf("%d", &colorGraph[i][j]);
        printf("Enter number of colors: ");
        scanf("%d", &mColors);
        graphColoring();
    }
    return 0;
}

// output
/*
Choose problem:
1. N-Queens
2. Hamiltonian Cycle
3. Graph Coloring
Enter choice: 1
Enter N: 4
0 1 0 0
0 0 0 1
1 0 0 0
0 0 1 0
Choose problem:
1. N-Queens
2. Hamiltonian Cycle
3. Graph Coloring
Enter choice: 2
Enter number of vertices: 4
Enter adjacency matrix:
0 1 1 0
0 0 1 1
0 0 0 1
1 0 0 1
0 1 2 3 0
Choose problem:
1. N-Queens
2. Hamiltonian Cycle
3. Graph Coloring
Enter choice: 3
Enter number of vertices: 4
Enter adjacency matrix:
0 1 1 0
0 0 1 1
0 0 0 1
0 1 2 3
Enter number of colors: 3
Vertex 0 ---> Color 1
Vertex 1 ---> Color 2
Vertex 2 ---> Color 3
Vertex 3 ---> Color 1
*/
