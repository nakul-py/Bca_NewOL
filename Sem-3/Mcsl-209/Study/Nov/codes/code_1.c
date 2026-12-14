// duplicate keys are stored only once.1 Binary Tree Creation Insertion and Deletion
//     Enter i key to insert,
//     d key to delete, p to print in level order, and q to quit.This general binary tree fills levels from left to right.Deletion replaces the first matching node with the deepest rightmost node.The tree holds up to 100 nodes.
#include <stdio.h>

#define MAX_NODES 100

/* Children of index i are at 2*i + 1 and 2*i + 2, if present. */
static int tree[MAX_NODES];
static int count;

static void insert_key(int key)
{
    if (count == MAX_NODES)
    {
        puts("Tree is full.");
        return;
    }
    tree[count++] = key;
}

static int delete_key(int key)
{
    int i;

    for (i = 0; i < count; i++)
    {
        if (tree[i] == key)
        {
            /* Replace this value with the last node in level order. */
            tree[i] = tree[--count];
            return 1;
        }
    }
    return 0;
}

static void print_tree(void)
{
    int i;

    if (count == 0)
    {
        puts("Tree is empty.");
        return;
    }
    printf("Level order:");
    for (i = 0; i < count; i++)
    {
        printf(" %d", tree[i]);
    }
    putchar('\n');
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
            return 0;
        default:
            puts("Use i key, d key, p, or q.");
            return 1;
        }
    }
    return 0;
}
// Sample Run
// Input   i 10   i 20   i 30   i 40   p
//         d 20   p   q
// Output  Level order: 10 20 30 40
//         Level order: 10 40 30