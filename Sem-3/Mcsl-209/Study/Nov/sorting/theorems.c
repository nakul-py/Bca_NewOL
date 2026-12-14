/* Dijkshtra / Prims / kruskal */

#include <stdio.h>
#include <limits.h>

#define MAX_V 100

    int graph[MAX_V][MAX_V];

void printPath(int vertex, int parent[])
{
    if (parent[vertex] != -1)
    {
        printPath(parent[vertex], parent);
        printf(" -> ");
    }

    printf("%d", vertex);
}

int main(void)
{
    int vertices, source, i, j, step, u;
    int visited[MAX_V] = {0};
    int parent[MAX_V];
    long distance[MAX_V];

    printf("Enter number of vertices: ");
    if (scanf("%d", &vertices) != 1 ||
        vertices < 1 || vertices > MAX_V)
    {
        printf("Invalid number of vertices.\n");
        return 1;
    }

    printf("Enter adjacency matrix (-1 for no edge):\n");

    for (i = 0; i < vertices; i++)
    {
        for (j = 0; j < vertices; j++)
        {
            if (scanf("%d", &graph[i][j]) != 1 ||
                graph[i][j] < -1)
            {
                printf("Invalid weight.\n");
                return 1;
            }
        }
    }

    printf("Enter source vertex: ");
    if (scanf("%d", &source) != 1 ||
        source < 0 || source >= vertices)
    {
        printf("Invalid source.\n");
        return 1;
    }

    for (i = 0; i < vertices; i++)
    {
        distance[i] = LONG_MAX;
        parent[i] = -1;
    }

    distance[source] = 0;

    for (step = 0; step < vertices; step++)
    {
        u = -1;

        for (i = 0; i < vertices; i++)
        {
            if (!visited[i] &&
                (u == -1 || distance[i] < distance[u]))
            {
                u = i;
            }
        }

        if (u == -1 || distance[u] == LONG_MAX)
            break;

        visited[u] = 1;

        for (j = 0; j < vertices; j++)
        {
            if (!visited[j] && graph[u][j] >= 0 &&
                distance[u] <= LONG_MAX - graph[u][j] &&
                distance[u] + graph[u][j] < distance[j])
            {

                distance[j] = distance[u] + graph[u][j];
                parent[j] = u;
            }
        }
    }

    printf("\nVertex\tDistance\tPath\n");

    for (i = 0; i < vertices; i++)
    {
        printf("%d\t", i);

        if (distance[i] == LONG_MAX)
            printf("Unreachable\n");
        else
        {
            printf("%ld\t\t", distance[i]);
            printPath(i, parent);
            printf("\n");
        }
    }

    return 0;
}