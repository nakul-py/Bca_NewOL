/* Program of circular nexted list*/
#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>

struct node
{
    int info;
    struct node *next;
} *last;

void create_list(int);
void addatbeg(int);
void addafter(int, int);
void del(int);
void display();

void main()
{
    int choice, n, m, po, i;
    last = NULL;
    while (1)
    {
        printf("1.Create List\n");
        printf("2.Add at begining\n");
        printf("3.Add after \n");
        printf("4.Delete\n");
        printf("5.Display\n");
        printf("6.Quit\n");
        printf("Enter your choice : ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            printf("How many nodes you want : ");
            scanf("%d", &n);
            for (i = 0; i < n; i++)
            {
                printf("Enter the element : ");
                scanf("%d", &m);
                create_list(m);
            }
            break;
        case 2:
            printf("Enter the element : ");
            scanf("%d", &m);
            addatbeg(m);
            break;
        case 3:
            printf("Enter the element : ");
            scanf("%d", &m);
            printf("Enter the position after which this element is inserted : ");
            scanf("%d", &po);
            addafter(m, po);
            break;
        case 4:
            if (last == NULL)
            {
                printf("List underflow\n");
                continue;
            }
            printf("Enter the number for deletion : ");
            scanf("%d", &m);
            del(m);
            break;
        case 5:
            display();
            break;
        case 6:
            exit(1);
            break;
        default:
            printf("Wrong choice\n");
        } /*End of switch*/
    } /*End of while*/
} /*End of main()*/

void create_list(int num)
{
    struct node *q, *tmp;
    tmp = malloc(sizeof(struct node));
    tmp->info = num;

    if (last == NULL)
    {
        last = tmp;
        tmp->next = last;
    }
    else
    {
        tmp->next = last->next; /*added at the end of list*/
        last->next = tmp;
        last = tmp;
    }
} /*End of create_list()*/

void addatbeg(int num)
{
    struct node *tmp;
    tmp = malloc(sizeof(struct node));
    tmp->info = num;
    if (last == NULL)
    {
        last = tmp;
        tmp->next = last;
    }
    else
    {
        tmp->next = last->next;
        last->next = tmp;
    }
} /*End of addatbeg()*/

void addafter(int num, int pos)
{

    struct node *tmp, *q;
    int i;
    q = last->next;
    for (i = 0; i < pos - 1; i++)
    {
        q = q->next;
        if (q == last->next)
        {
            printf("There are less than %d elements\n", pos);
            return;
        }
    } /*End of for*/
    tmp = malloc(sizeof(struct node));
    tmp->next = q->next;
    tmp->info = num;
    q->next = tmp;
    if (q == last) /*Element inserted at the end*/
        last = tmp;
} /*End of addafter()*/

void del(int num)
{
    struct node *tmp, *q;
    if (last->next == last && last->info == num) /*Only one element*/
    {
        tmp = last;
        last = NULL;
        free(tmp);
        return;
    }
    q = last->next;
    if (q->info == num)
    {
        tmp = q;
        last->next = q->next;
        free(tmp);
        return;
    }
    while (q->next != last)
    {
        if (q->next->info == num) /*Element deleted in between*/
        {
            tmp = q->next;
            q->next = tmp->next;
            free(tmp);
            printf("%d deleted\n", num);
            return;
        }
        q = q->next;
    } /*End of while*/
    if (q->next->info == num) /*Last element deleted q->next=last*/
    {
        tmp = q->next;
        q->next = last->next;
        free(tmp);
        last = q;
        return;
    }
    printf("Element %d not found\n", num);
} /*End of del()*/

void display()
{
    struct node *q;
    if (last == NULL)
    {
        printf("List is empty\n");
        return;
    }
    q = last->next;
    printf("List is :\n");
    while (q != last)
    {
        printf("%d ", q->info);
        q = q->next;
    }
    printf("%d\n", last->info);
} /*End of display()*/