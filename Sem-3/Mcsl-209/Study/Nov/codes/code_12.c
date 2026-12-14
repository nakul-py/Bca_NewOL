
#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    int key, level;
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
    node->level = 1;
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

static int level(const Node *node)
{
    return node == NULL ? 0 : node->level;
}

/* Eliminate a left link between two nodes at the same level. */
static Node *skew(Node *node)
{
    if (node != NULL && level(node->left) == node->level)
    {
        return rotate_right(node);
    }
    return node;
}

/* Eliminate two consecutive right links at the same level. */
static Node *split(Node *node)
{
    if (node != NULL && node->right != NULL &&
        level(node->right->right) == node->level)
    {
        node = rotate_left(node);
        node->level++;
    }
    return node;
}

static Node *insert(Node *node, int key)
{
    if (node == NULL)
    {
        return new_node(key);
    }
    if (key < node->key)
    {
        node->left = insert(node->left, key);
    }
    else if (key > node->key)
    {
        node->right = insert(node->right, key);
    }
    return split(skew(node));
}

static Node *rebalance_after_delete(Node *node)
{
    int left = level(node->left);
    int right = level(node->right);
    int required_level = 1 + (left < right ? left : right);

    if (required_level < node->level)
    {
        node->level = required_level;
        if (right > required_level)
        {
            node->right->level = required_level;
        }
    }
    node = skew(node);
    node->right = skew(node->right);
    if (node->right != NULL)
    {
        node->right->right = skew(node->right->right);
    }
    node = split(node);
    node->right = split(node->right);
    return node;
}

static Node *erase(Node *node, int key)
{
    Node *replacement;

    if (node == NULL)
    {
        return NULL;
    }
    if (key < node->key)
    {
        node->left = erase(node->left, key);
    }
    else if (key > node->key)
    {
        node->right = erase(node->right, key);
    }
    else if (node->left == NULL || node->right == NULL)
    {
        replacement = node->left != NULL ? node->left : node->right;
        free(node);
        return replacement;
    }
    else
    {
        replacement = node->right;
        while (replacement->left != NULL)
        {
            replacement = replacement->left;
        }
        node->key = replacement->key;
        node->right = erase(node->right, node->key);
    }
    return rebalance_after_delete(node);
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
        printf(" %d(%d)", node->key, node->level);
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
}

static int delete_key(int key)
{
    if (!contains(root, key))
    {
        return 0;
    }
    root = erase(root, key);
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
//         Output Preorder : 20(2)10(1)30(2)25(1)40(1)
//             Preorder : 30(2)25(1)40(1)