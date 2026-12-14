
// 3 Convert a General Tree to a Binary Tree
// Enter the node count n (1 to 100), then one parent number for each node from 1 to n. Use 0 for the root's parent. In the result, each node's first child becomes its left child and its next sibling becomes its right child. The program orders siblings by node number and prints 0 for a missing link.
#include <stdio.h>

#define MAX_NODES 100

static int parent[MAX_NODES + 1];
static int left_child[MAX_NODES + 1];
static int right_sibling[MAX_NODES + 1];
static int last_child[MAX_NODES + 1];

static int read_parents(int n)
{
    int i, root = 0;

    for (i = 1; i <= n; i++)
    {
        if (scanf("%d", &parent[i]) != 1 || parent[i] < 0 ||
            parent[i] > n || parent[i] == i)
        {
            return 0;
        }
        if (parent[i] == 0)
        {
            if (root != 0)
            {
                return 0;
            }
            root = i;
        }
    }
    return root;
}

static int convert_tree(int n, int root)
{
    int i, p, node, steps;

    for (i = 1; i <= n; i++)
    {
        node = i;
        steps = 0;
        while (node != root && steps < n)
        {
            node = parent[node];
            steps++;
        }
        if (node != root)
        {
            return 0;
        }
    }

    /* The first child becomes the left child. Siblings link to the right. */
    for (i = 1; i <= n; i++)
    {
        p = parent[i];
        if (p == 0)
        {
            continue;
        }
        if (last_child[p] == 0)
        {
            left_child[p] = i;
        }
        else
        {
            right_sibling[last_child[p]] = i;
        }
        last_child[p] = i;
    }
    return 1;
}

int main(void)
{
    int n, i, root;

    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_NODES)
    {
        puts("Invalid number of nodes.");
        return 1;
    }
    root = read_parents(n);
    if (root == 0 || !convert_tree(n, root))
    {
        puts("Invalid parent list.");
        return 1;
    }
    printf("Binary tree root: %d\n", root);
    puts("Node  Left  Right");
    for (i = 1; i <= n; i++)
    {
        printf("%4d %5d %6d\n", i, left_child[i], right_sibling[i]);
    }
    return 0;
}
// Sample Run
// Input   6
//         0 1 1 1 2 2
// Output  Binary tree root: 1
//         Node  Left  Right
//            1     2      0
//            2     5      3
//            3     0      4
//            4     0      0
//            5     0      6
//            6     0      0