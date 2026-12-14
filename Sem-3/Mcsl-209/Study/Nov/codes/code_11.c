
#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    int key, red;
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
    node->red = 1;
    return node;
}

static int is_red(const Node *node)
{
    return node != NULL && node->red;
}

static Node *rotate_left(Node *root)
{
    Node *child = root->right;

    root->right = child->left;
    child->left = root;
    child->red = root->red;
    root->red = 1;
    return child;
}

static Node *rotate_right(Node *root)
{
    Node *child = root->left;

    root->left = child->right;
    child->right = root;
    child->red = root->red;
    root->red = 1;
    return child;
}

/* Both child pointers are present at every call to flip_colors. */
static void flip_colors(Node *root)
{
    root->red = !root->red;
    root->left->red = !root->left->red;
    root->right->red = !root->right->red;
}

static Node *balance(Node *root)
{
    if (is_red(root->right) && !is_red(root->left))
    {
        root = rotate_left(root);
    }
    if (is_red(root->left) && is_red(root->left->left))
    {
        root = rotate_right(root);
    }
    if (is_red(root->left) && is_red(root->right))
    {
        flip_colors(root);
    }
    return root;
}

static Node *insert(Node *root, int key)
{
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
    return balance(root);
}

/* Move a red link toward the branch where deletion will occur. */
static Node *move_red_left(Node *root)
{
    flip_colors(root);
    if (is_red(root->right->left))
    {
        root->right = rotate_right(root->right);
        root = rotate_left(root);
        flip_colors(root);
    }
    return root;
}

static Node *move_red_right(Node *root)
{
    flip_colors(root);
    if (is_red(root->left->left))
    {
        root = rotate_right(root);
        flip_colors(root);
    }
    return root;
}

static Node *delete_min(Node *root)
{
    if (root->left == NULL)
    {
        free(root);
        return NULL;
    }
    if (!is_red(root->left) && !is_red(root->left->left))
    {
        root = move_red_left(root);
    }
    root->left = delete_min(root->left);
    return balance(root);
}

/* The caller has verified that key exists. */
static Node *erase(Node *root, int key)
{
    Node *successor;

    if (key < root->key)
    {
        if (!is_red(root->left) && !is_red(root->left->left))
        {
            root = move_red_left(root);
        }
        root->left = erase(root->left, key);
    }
    else
    {
        if (is_red(root->left))
        {
            root = rotate_right(root);
        }
        if (key == root->key && root->right == NULL)
        {
            free(root);
            return NULL;
        }
        if (!is_red(root->right) && !is_red(root->right->left))
        {
            root = move_red_right(root);
        }
        if (key == root->key)
        {
            successor = root->right;
            while (successor->left != NULL)
            {
                successor = successor->left;
            }
            root->key = successor->key;
            root->right = delete_min(root->right);
        }
        else
        {
            root->right = erase(root->right, key);
        }
    }
    return balance(root);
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

static Node *root;

static void print_preorder(const Node *node)
{
    if (node != NULL)
    {
        printf(" %d(%c)", node->key, node->red ? 'R' : 'B');
        print_preorder(node->left);
        print_preorder(node->right);
    }
}

static void print_tree(void)
{
    if (root == NULL)
    {
        puts("Tree is empty.");
    }
    else
    {
        printf("Preorder:");
        print_preorder(root);
        putchar('\n');
    }
}

static void insert_key(int key)
{
    root = insert(root, key);
    root->red = 0;
}

static int delete_key(int key)
{
    if (!contains(root, key))
    {
        return 0;
    }
    if (!is_red(root->left) && !is_red(root->right))
    {
        root->red = 1;
    }
    root = erase(root, key);
    if (root != NULL)
    {
        root->red = 0;
    }
    return 1;
}

int main(void)
{
    char command;
    int key;

    while (scanf(" %c", &command) == 1)
    {
        switch (command)
        {
        case 'i':
        case 'd':
            if (scanf("%d", &key) != 1)
            {
                puts("Expected an integer key.");
                free_tree(root);
                return 1;
            }
            if (command == 'i')
            {
                insert_key(key);
            }
            else if (!delete_key(key))
            {
                puts("Key not found.");
            }
            break;
        case 'p':
            print_tree();
            break;
        case 'q':
            free_tree(root);
            return 0;
        default:
            puts("Use i key, d key, p, or q.");
            free_tree(root);
            return 1;
        }
    }
    free_tree(root);
    return 0;
}
// Sample Run
//     Input i 20 i 10 i 30 i 25 i 40 p d 20 d 10 p q
//         Output Preorder : 30(B)20(R)10(B)25(B)40(B)
//             Preorder : 30(B)25(B)40(B)12 AA Tree Creation Insertion and Deletion
//     Enter i key to insert,
//     d key to delete, p to print preorder, and q to quit.Skew removes a same - level left link and split fixes two consecutive same - level right links.After deletion the program lowers levels where needed and applies both operations.The output shows each key's level in parentheses.