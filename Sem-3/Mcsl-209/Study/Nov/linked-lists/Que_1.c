// Write a program in ‘C’ language to implement multiple stacks in a single array

/* Program of stack using array */

#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int top1 = -1;
int top2 = MAX;
int stack_arr[MAX];

int push1();
int pop1();
int push2();
int pop2();
int display1();
int display2();

int main()
{
    int choice;

    while (1)
    {
        printf("\n1. Push in Stack 1\n");
        printf("2. Push in Stack 2\n");
        printf("3. Pop from Stack 1\n");
        printf("4. Pop from Stack 2\n");
        printf("5. Display Stack 1\n");
        printf("6. Display Stack 2\n");
        printf("7. Quit\n");
        printf("Enter your choice : ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            push1();
            break;

        case 2:
            push2();
            break;

        case 3:
            pop1();
            break;

        case 4:
            pop2();
            break;

        case 5:
            display1();
            break;

        case 6:
            display2();
            break;

        case 7:
            exit(0);

        default:
            printf("Wrong choice\n");
        }
    }
}

int push1()
{
    int pushed_item;

    if (top1 + 1 == top2)
        printf("Stack Overflow\n");
    else
    {
        printf("Enter the item to be pushed in stack : ");
        scanf("%d", &pushed_item);
        top1++;
        stack_arr[top1] = pushed_item;
    }

    return 0;
}

int push2()
{
    int pushed_item;

      if (top1 + 1 == top2)
        printf("Stack Overflow\n");
    else
    {
        printf("Enter the item to be pushed in stack : ");
        scanf("%d", &pushed_item);
        top2--;
        stack_arr[top2] = pushed_item;
    }

    return 0;

}

int pop1()
{
    if (top1 == -1)
        printf("Stack 1 Underflow\n");
    else
    {
        printf("Popped item is : %d\n", stack_arr[top1]);
        top1--;
    }

    return 0;
}

int pop2()
{
    if (top2 == MAX)
        printf("Stack 2 Underflow\n");
    else
    {
        printf("Popped item is : %d\n", stack_arr[top1]);
        top2++;
    }

    return 0;
}

int display1()
{
    int i;

    if (top1 == -1)
        printf("Stack 1 is empty\n");
    else
    {
        printf("Stack 1 elements are :\n");

        for (i = top1; i >= 0; i--)
            printf("%d\n", stack_arr[i]);
    }

    return 0;
}

int display2()
{
    int i;

    if (top2 == MAX)
        printf("Stack 2 is empty\n");
    else
    {
        printf("Stack 2 elements are :\n");

        for (i = top2; i < MAX; i++)
            printf("%d\n", stack_arr[i]);
    }

    return 0;
}

