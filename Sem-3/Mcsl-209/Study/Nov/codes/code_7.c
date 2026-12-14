
#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    int key, height;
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
    node->height = 1;
    return node;
}

static int height(const Node *node)
{
    return node == NULL ? 0 : node->height;
}

static void update_height(Node *node)
{
    int left = height(node->left);
    int right = height(node->right);

    node->height = 1 + (left > right ? left : right);
}

static int balance(const Node *node)
{
    return height(node->left) - height(node->right);
}

static Node *rotate_left(Node *root)
{
    Node *child = root->right;

    root->right = child->left;
    child->left = root;
    update_height(root);
    update_height(child);
    return child;
}

static Node *rotate_right(Node *root)
{
    Node *child = root->left;

    root->left = child->right;
    child->right = root;
    update_height(root);
    update_height(child);
    return child;
}

static Node *insert(Node *root, int key)
{
    int difference;

    if (root == NULL)
    {
        return new_node(key);
    }
    if (key < root->key)
    {
        root->left = insert(root->left, key);
    }
    else if (key > root->key)
    {
        root->right = insert(root->right, key);
    }
    else
    {
        return root;
    }

    update_height(root);
    difference = balance(root);
    if (difference > 1)
    {
        if (balance(root->left) < 0)
        {
            root->left = rotate_left(root->left);
        }
        return rotate_right(root);
    }
    if (difference < -1)
    {
        if (balance(root->right) > 0)
        {
            root->right = rotate_right(root->right);
        }
        return rotate_left(root);
    }
    return root;
}

static void print_preorder(const Node *root)
{
    if (root != NULL)
    {
        printf(" %d", root->key);
        print_preorder(root->left);
        print_preorder(root->right);
    }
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
    const int keys[] = {15, 25, 2, 4, 3, 1, 50};
    Node *root = NULL;
    size_t i;

    for (i = 0; i < sizeof keys / sizeof keys[0]; i++)
    {
        root = insert(root, keys[i]);
        printf("After inserting %d, root = %d\n", keys[i], root->key);
    }
    printf("Final preorder:");
    print_preorder(root);
    putchar('\n');
    free_tree(root);
    return 0;
}
// Sample Run
//     Input Sequence is defined in the program.Output After inserting 15,
//     root = 15 After inserting 25, root = 15 After inserting 2, root = 15 After inserting 4, root = 15 After inserting 3, root = 15 After inserting 1, root = 3 After inserting 50, root = 3 Final preorder : 3 2 1 15 4 25 50 8 Find Articulation Points in an Undirected Graph Enter the vertex and edge counts, then one pair of endpoints per edge.The DFS checks every component.A DFS root is an articulation point if it has multiple DFS children.For other vertices, a child whose subtree cannot reach a strict ancestor identifies an articulation point.