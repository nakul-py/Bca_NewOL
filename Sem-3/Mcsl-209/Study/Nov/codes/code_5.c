
// 5 Check Whether Two Binary Trees Are Identical
// Enter two trees in preorder, in sequence. Use -1 for every empty child in each tree. The program compares corresponding keys and child positions. Two empty trees are identical.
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

static int same_tree(const Node *first, const Node *second)
{
    if (first == NULL || second == NULL)
    {
        return first == second;
    }
    return first->key == second->key &&
           same_tree(first->left, second->left) &&
           same_tree(first->right, second->right);
}

int main(void)
{
    Tree first, second;

    if (!read_tree(&first) || !read_tree(&second))
    {
        puts("Invalid tree input.");
        return 1;
    }
    if (same_tree(first.root, second.root))
    {
        puts("The two trees are the same.");
    }
    else
    {
        puts("The two trees are different.");
    }
    return 0;
}
// Sample Run
// Input   10 5 -1 -1 15 -1 -1
//         10 5 -1 -1 15 -1 -1
// Output  The two trees are the same.