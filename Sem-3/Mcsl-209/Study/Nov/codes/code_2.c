
// 2 Binary Tree Traversals Without Recursion
// Enter the keys in preorder, using -1 for each empty child. The program uses an explicit stack to read the tree and another stack for traversal. It prints preorder (root, left, right), postorder (left, right, root) and inorder (left, root, right).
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

typedef enum
{
    PREORDER,
    INORDER,
    POSTORDER
} Order;

typedef struct Frame
{
    const Node *node;
    Order step;
} Frame;

static void traverse(const Node *root, Order order, const char *label)
{
    Frame stack[MAX_NODES];
    Frame *frame;
    const Node *child;
    int top = 0;

    printf("%s:", label);
    if (root != NULL)
    {
        stack[top].node = root;
        stack[top++].step = PREORDER;
    }
    while (top > 0)
    {
        frame = &stack[top - 1];
        if (frame->step == order)
        {
            printf(" %d", frame->node->key);
        }
        if (frame->step == PREORDER)
        {
            child = frame->node->left;
            frame->step = INORDER;
        }
        else if (frame->step == INORDER)
        {
            child = frame->node->right;
            frame->step = POSTORDER;
        }
        else
        {
            top--;
            continue;
        }
        if (child != NULL)
        {
            stack[top].node = child;
            stack[top++].step = PREORDER;
        }
    }
    putchar('\n');
}

int main(void)
{
    Tree tree;

    if (!read_tree(&tree))
    {
        puts("Invalid tree input.");
        return 1;
    }
    traverse(tree.root, PREORDER, "Preorder");
    traverse(tree.root, POSTORDER, "Postorder");
    traverse(tree.root, INORDER, "Inorder");
    return 0;
}
// Sample Run
// Input   10 5 2 -1 -1 7 -1 -1 15 -1 -1
// Output  Preorder: 10 5 2 7 15
//         Postorder: 2 7 5 15 10
//         Inorder: 2 5 7 10 15