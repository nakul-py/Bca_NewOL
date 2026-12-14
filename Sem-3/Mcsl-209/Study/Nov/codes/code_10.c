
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

static Node *rotate_left(Node *root)
{
    Node *child = root->right;

    root->right = child->left;
    child->left = root;
    return child;
}

static Node *rotate_right(Node *root)
{
    Node *child = root->left;

    root->left = child->right;
    child->right = root;
    return child;
}

static Node *splay(Node *root, int key)
{
    Node header;
    Node *left_tail = &header, *right_tail = &header;

    header.left = header.right = NULL;
    while (key != root->key)
    {
        if (key < root->key)
        {
            if (root->left == NULL)
            {
                break;
            }
            if (key < root->left->key)
            {
                root = rotate_right(root);
                if (root->left == NULL)
                {
                    break;
                }
            }
            right_tail->left = root;
            right_tail = root;
            root = root->left;
        }
        else
        {
            if (root->right == NULL)
            {
                break;
            }
            if (key > root->right->key)
            {
                root = rotate_left(root);
                if (root->right == NULL)
                {
                    break;
                }
            }
            left_tail->right = root;
            left_tail = root;
            root = root->right;
        }
    }
    /* Reassemble the smaller keys, the root and the larger keys. */
    left_tail->right = root->left;
    right_tail->left = root->right;
    root->left = header.right;
    root->right = header.left;
    return root;
}

static Node *insert(Node *root, int key)
{
    Node *node;

    if (root == NULL)
    {
        return new_node(key);
    }
    root = splay(root, key);
    if (root->key == key)
    {
        return root;
    }
    node = new_node(key);
    if (key < root->key)
    {
        node->left = root->left;
        node->right = root;
        root->left = NULL;
    }
    else
    {
        node->right = root->right;
        node->left = root;
        root->right = NULL;
    }
    return node;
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
//     root = 15 After inserting 25, root = 25 After inserting 2, root = 2 After inserting 4, root = 4 After inserting 3, root = 3 After inserting 1, root = 1 After inserting 50, root = 50 Final preorder : 50 25 2 1 4 3 15 11 Red Black Tree Creation Insertion and Deletion Enter i key to insert, d key to delete, p to print preorder, and q to quit.This left - leaning Red - Black tree uses rotations and color flips to maintain its invariants.Before descending during deletion, it moves a red link onto the branch when needed.The output marks each key with R or B.