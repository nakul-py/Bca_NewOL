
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
    }
    return 1;
}

static int visited[MAX_VERTICES + 1];
static int finish[MAX_VERTICES];
static int finish_count;

static void record_finish_order(int vertex)
{
    int next;

    visited[vertex] = 1;
    for (next = 1; next <= vertex_count; next++)
    {
        if (graph[vertex][next] && !visited[next])
        {
            record_finish_order(next);
        }
    }
    finish[finish_count++] = vertex;
}

static void print_component(int vertex)
{
    int next;

    visited[vertex] = 1;
    printf(" %d", vertex);
    for (next = 1; next <= vertex_count; next++)
    {
        /* Read the matrix by column to traverse the transpose. */
        if (graph[next][vertex] && !visited[next])
        {
            print_component(next);
        }
    }
}

int main(void)
{
    int vertex, component = 0;

    if (!read_graph())
    {
        puts("Invalid graph input.");
        return 1;
    }
    for (vertex = 1; vertex <= vertex_count; vertex++)
    {
        if (!visited[vertex])
        {
            record_finish_order(vertex);
        }
    }
    for (vertex = 1; vertex <= vertex_count; vertex++)
    {
        visited[vertex] = 0;
    }
    while (finish_count > 0)
    {
        vertex = finish[--finish_count];
        if (!visited[vertex])
        {
            printf("Component %d:", ++component);
            print_component(vertex);
            putchar('\n');
        }
    }
    return 0;
}
// Sample Run
//     Input 6 7 1 2 2 3 3 1 3 4 4 5 5 4 5 6 Output Component 1 : 1 3 2 Component 2 : 4 5 Component 3 : 6 10 Insert Keys into a Splay Tree
//         The program inserts 15,
//     25, 2, 4, 3, 1 and 50 in that order.Top - down splaying rearranges the current tree so that each newly inserted key can become the root.The program prints each root and the final preorder.