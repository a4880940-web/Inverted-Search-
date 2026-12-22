/*NAME:ANUSHA K
DATE:09/12/2026
DESCRIPTION:Developed an Arbitrary Precision Calculator using C and Doubly Linked Lists to perform arithmetic operations on large integers beyond the limits of built-in data types.*/

#include "apc.h"
#include <stdio.h>

int main(int argc, char *argv[])
{
    Dlist *head1 = NULL, *tail1 = NULL;
    Dlist *head2 = NULL, *tail2 = NULL;
    Dlist *headR = NULL, *tailR = NULL;

    int sign1 = 1, sign2 = 1;

    if (argc != 4)
    {
        printf("Invalid arguments\n");
        return FAILURE;
    }

    /* Identify signs */
    if (argv[1][0] == '-')
        sign1 = -1;

    if (argv[3][0] == '-')
        sign2 = -1;

    char operator = argv[2][0];

    /* Convert input numbers into linked lists */
    digit_to_list(&head1, &tail1, &head2, &tail2, argv);

    switch (operator)
    {
        case '+':
            addition(&head1, &tail1, &head2, &tail2,
                     &headR, &tailR);
            print_list(headR);
            break;

        case '-':
            subtraction(&head1, &tail1, &head2, &tail2,
                        &headR, &tailR);
            print_list(headR);
            break;

        case '*':
            multiplication(&head1, &tail1, &head2, &tail2,
                           &headR, &tailR, sign1, sign2);
            print_list(headR);
            break;

        case '/':
            division(&head1, &tail1, &head2, &tail2,
                     &headR, &tailR, sign1, sign2);
            print_list(headR);
            break;

        default:
            printf("Invalid Input:-( Try again...\n");
    }

    return 0;
}