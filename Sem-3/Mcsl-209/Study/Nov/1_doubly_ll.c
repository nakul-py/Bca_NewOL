#include <stdio.h>
#include <stdlib.h>

struct node
{
    int info;
    struct node *prev, *next;
} *start;

void create_doubly_list(int);
void display_doubly_list();
void insert_at_beg(int);
void insert_at_end(int);

void main()
{
    int choice, val;
    start = NULL;
    while (1)
    {
        printf("1. to create doubly linked list \n");
        printf("2. to display doubly linked list \n");
        printf("3. to insert at beginning \n");
        printf("4. to insert at end \n");
        printf("5. to exit \n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            printf("Enter the value to be inserted: ");
            scanf("%d", &val);
            create_doubly_list(val);
            break;
        case 2:
            display_doubly_list();
            break;
        case 3:
            printf("Enter the value to be inserted: ");
            scanf("%d", &val);
            insert_at_beg(val);
            break;
        case 4:
            printf("Enter the value to be inserted: ");
            scanf("%d", &val);
            insert_at_end(val);
            break;
        case 5:
            exit(0);
        default:
            printf("Invalid choice!\n");
        }
    }
}

void create_doubly_list(int val)
{
    struct node *nn, *p;
    nn = (struct node *)malloc(sizeof(struct node));
    nn->info = val;
    nn->prev = NULL;
    nn->next = NULL;
    if (start == NULL)
    {
        start = nn;
    }
    else
    {
        p = start;
        while (p->next != NULL)
        {
            p = p->next;
        }
        p->next = nn;
        nn->prev = p;
    }
}

void display_doubly_list()
{
    struct node *p;
    if (start == NULL)
    {
        printf("List is empty \n");
    }
    else
    {
        p = start;
        while (p != NULL)
        {
            printf("%d ", p->info);
            p = p->next;
        }
    }
    printf("\n");
}

void insert_at_beg(int val)
{
    struct node *nn, *p;
    nn = (struct node *)malloc(sizeof(struct node));
    nn->prev = NULL;
    nn->info = val;
    nn->next = NULL;

    if (start == NULL)
    {
        start = nn;
    }
    else
    {
        p = start;
        nn->next = p;
        p->prev = nn;
        start = nn;
    }
}

void insert_at_end(int val)
{
    struct node *nn, *p;
    nn = (struct node *)malloc(sizeof(struct node));
    nn->info = val;
    nn->prev = NULL;
    nn->next = NULL;

    if (start == NULL)
    {
        start = nn;
    }
    else
    {
        p = start;
        while (p->next != NULL)
        {
            p = p->next;
        }
        p->next = nn;
        nn->prev = p;
    }
}