
// 6 Binary Search Tree Creation and Search
// Enter the number of keys, the keys to insert, then the key to search for. Smaller keys go left and larger keys go right. The program ignores duplicate keys and follows only the branch where the search key could occur.
#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    int key;
    struct Node *left, *right;
} Node;

static Node *new_node(int key)
{
    Node *node = malloc(sizeof *node);

    if (node == NULL)
    {
        fputs("Memory allocation failed.\n", stderr);
        exit(EXIT_FAILURE);
    }
    node->key = key;
    node->left = node->right = NULL;
    return node;
}

static void insert(Node **link, int key)
{
    while (*link != NULL)
    {
        if (key == (*link)->key)
        {
            return;
        }
        if (key < (*link)->key)
        {
            link = &(*link)->left;
        }
        else
        {
            link = &(*link)->right;
        }
    }
    *link = new_node(key);
}

static int contains(const Node *root, int key)
{
    while (root != NULL)
    {
        if (key == root->key)
        {
            return 1;
        }
        root = key < root->key ? root->left : root->right;
    }
    return 0;
}

static void free_tree(Node *root)
{
    if (root != NULL)
    {
        free_tree(root->left);
        free_tree(root->right);
        free(root);
    }
}

int main(void)
{
    Node *root = NULL;
    int count, i, key;

    if (scanf("%d", &count) != 1 || count < 0)
    {
        puts("Invalid number of keys.");
        return 1;
    }
    for (i = 0; i < count; i++)
    {
        if (scanf("%d", &key) != 1)
        {
            puts("Invalid key.");
            free_tree(root);
            return 1;
        }
        insert(&root, key);
    }
    if (scanf("%d", &key) != 1)
    {
        puts("Missing search key.");
        free_tree(root);
        return 1;
    }
    if (contains(root, key))
    {
        printf("Key %d found in the BST.\n", key);
    }
    else
    {
        printf("Key %d not found in the BST.\n", key);
    }
    free_tree(root);
    return 0;
}
// Sample Run
//     Input 7 40 20 60 10 30 50 70 50 Output Key 50 found in the BST.7 Insert Keys into an AVL Tree
//         The program inserts 15,
//     25, 2, 4, 3, 1 and 50 in that order.It updates subtree heights after each insertion and uses rotations when the heights differ by more than one.It prints each new root and the final preorder.