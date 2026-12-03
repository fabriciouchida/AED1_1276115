#include <stdio.h>

#define MAX 26

int graph[MAX][MAX];
int component[MAX];

void dfs(int v, int n, int id)
{
    int i;

    component[v] = id; // Mark the current vertex as belonging to the current component

    for (i = 0; i < n; i++)
    {
        if (graph[v][i] && component[i] == 0)// If there is an edge and the vertex is unvisited
            dfs(i, n, id);
    }
}

void bfs(int v, int n, int id)
{
    int i;
    int queue[MAX];
    int front = 0;
    int rear = 0;

    component[v] = id; // Mark the current vertex as belonging to the current component
    queue[rear++] = v;// Enqueue the current vertex

    while (front < rear)// While there are vertices in the queue
    {
        v = queue[front++];

        for (i = 0; i < n; i++)
        {
            if (graph[v][i] && component[i] == 0) // If there is an edge and the vertex is unvisited
            {
                component[i] = id; // Mark the vertex as belonging to the current component
                queue[rear++] = i;
            }
        }
    }
}

int main(void)
{
    int T;// Number of test cases
    int n, e;// Number of vertices and edges
    int i, j, k;// Loop variables
    int id;// Component identifier
    char a, b;// Variables to read edges

    scanf("%d", &T);

    for (i = 1; i <= T; i++)
    {
        scanf("%d %d", &n, &e);

        for (j = 0; j < n; j++)
        {
            component[j] = 0;// Initialize all vertices as unvisited

            for (k = 0; k < n; k++)
                graph[j][k] = 0;// Initialize the adjacency matrix to 0 (no edges)
        }

        for (j = 0; j < e; j++)
        {
            scanf(" %c %c", &a, &b);

            graph[a - 'a'][b - 'a'] = 1;// Mark the edge in the adjacency matrix
            graph[b - 'a'][a - 'a'] = 1;// Since the graph is undirected, mark both directions
        }

        id = 0;

        for (j = 0; j < n; j++)// Iterate through all vertices
        {
            if (component[j] == 0)// If the vertex is unvisited, it is a new component
            {
                id++;// Increment the component identifier
                dfs(j, n, id);// Perform DFS to mark all vertices in this component
            }
        }

        printf("Case #%d:\n", i);

        for (k = 1; k <= id; k++)
        {
            for (j = 0; j < n; j++)
            {
                if (component[j] == k)
                    printf("%c,", 'a' + j);
            }

            printf("\n");
        }

        printf("%d connected components\n\n", id);
    }

    return 0;
}