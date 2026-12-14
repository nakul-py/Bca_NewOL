
// 4 Check Whether a Binary Tree Is Full
// Enter the keys in preorder, using -1 for each empty child. A full binary tree has either zero or two children at every node. This program also treats an empty tree as full.
#include <stdio.h>

#define MAX_NODES 100

typedef struct Node
{
    int key;
    struct Node *left, *right;
} Node;

typedef struct Tree
{
    Node nodes[MAX_NODES];
    Node *root;
    int count;
} Tree;

/* Read preorder tokens. A -1 means that the current link is empty. */
static int read_tree(Tree *tree)
{
    Node **slots[MAX_NODES + 1];
    Node **slot, *node;
    int top = 0, key;

    tree->count = 0;
    slots[top++] = &tree->root;
    while (top > 0)
    {
        slot = slots[--top];
        if (scanf("%d", &key) != 1)
        {
            return 0;
        }
        if (key == -1)
        {
            *slot = NULL;
        }
        else
        {
            if (tree->count == MAX_NODES)
            {
                return 0;
            }
            node = &tree->nodes[tree->count++];
            node->key = key;
            *slot = node;
            slots[top++] = &node->right;
            slots[top++] = &node->left;
        }
    }
    return 1;
}

static int is_full(const Node *node)
{
    if (node == NULL)
    {
        return 1;
    }
    if ((node->left == NULL) != (node->right == NULL))
    {
        return 0;
    }
    return is_full(node->left) && is_full(node->right);
}

int main(void)
{
    Tree tree;

    if (!read_tree(&tree))
    {
        puts("Invalid tree input.");
        return 1;
    }
    if (is_full(tree.root))
    {
        puts("The binary tree is full.");
    }
    else
    {
        puts("The binary tree is not full.");
    }
    return 0;
}
// Sample Run
// Input   10 5 -1 -1 15 -1 -1
// Output  The binary tree is full.