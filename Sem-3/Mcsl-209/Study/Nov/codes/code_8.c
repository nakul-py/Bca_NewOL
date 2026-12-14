
#include <stdio.h>

#define MAX_VERTICES 50

static int graph[MAX_VERTICES + 1][MAX_VERTICES + 1];
static int vertex_count;

static int read_graph(void)
{
    int edge_count, i, from, to;

    if (scanf("%d %d", &vertex_count, &edge_count) != 2 ||
        vertex_count < 1 || vertex_count > MAX_VERTICES || edge_count < 0)
    {
        return 0;
    }
    for (i = 0; i < edge_count; i++)
    {
        if (scanf("%d %d", &from, &to) != 2 ||
            from < 1 || from > vertex_count ||
            to < 1 || to > vertex_count)
        {
            return 0;
        }
        graph[from][to] = 1;
        graph[to][from] = 1;
    }
    return 1;
}

static int discovery[MAX_VERTICES + 1];
static int low[MAX_VERTICES + 1];
static int cut[MAX_VERTICES + 1];
static int timer;

static void dfs(int vertex, int parent)
{
    int next, children = 0;

    discovery[vertex] = low[vertex] = ++timer;
    for (next = 1; next <= vertex_count; next++)
    {
        if (!graph[vertex][next] || next == parent)
        {
            continue;
        }
        if (discovery[next] == 0)
        {
            children++;
            dfs(next, vertex);
            if (low[next] < low[vertex])
            {
                low[vertex] = low[next];
            }
            if (parent != 0 && low[next] >= discovery[vertex])
            {
                cut[vertex] = 1;
            }
        }
        else if (discovery[next] < low[vertex])
        {
            low[vertex] = discovery[next];
        }
    }
    if (parent == 0 && children > 1)
    {
        cut[vertex] = 1;
    }
}

int main(void)
{
    int vertex, found = 0;

    if (!read_graph())
    {
        puts("Invalid graph input.");
        return 1;
    }
    for (vertex = 1; vertex <= vertex_count; vertex++)
    {
        if (discovery[vertex] == 0)
        {
            dfs(vertex, 0);
        }
    }
    printf("Articulation points:");
    for (vertex = 1; vertex <= vertex_count; vertex++)
    {
        if (cut[vertex])
        {
            printf(" %d", vertex);
            found = 1;
        }
    }
    if (!found)
    {
        printf(" None");
    }
    putchar('\n');
    return 0;
}
// Sample Run
//     Input 6 6 1 2 2 3 3 1 2 4 4 5 4 6 Output Articulation points : 2 4 9 Print Strongly Connected Components of a Directed Graph
//         Enter the vertex and edge counts,
//     then each directed edge as source and destination.Kosaraju's algorithm records DFS finish order, then explores the reversed edges in decreasing finish order. Each search in the second pass prints one component.