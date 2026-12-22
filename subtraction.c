#include "apc.h"

int subtraction(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2,
Dlist **headR, Dlist **tailR)
{
    Dlist *temp1, *temp2, *temp;
    int digit, borrow = 0;

    // Compare both lists
    int negative = compare_list(*head1, *head2);

    // Swap if List 2 is greater
    if (negative == -1)
    {
        temp = *head1;
        *head1 = *head2;
        *head2 = temp;

        temp = *tail1;
        *tail1 = *tail2;
        *tail2 = temp;
    }

    // Start subtraction from last nodes
    temp1 = *tail1;
    temp2 = *tail2;

    while (temp1 != NULL)
    {
        digit = temp1->data - borrow;

        if (temp2 != NULL)
        {
            digit = digit - temp2->data;
            temp2 = temp2->prev;
        }

        if (digit < 0)
        {
            digit = digit + 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        insert_first(headR, tailR, digit);

        temp1 = temp1->prev;
    }

    // Print negative sign if List 2 was originally greater
    if (negative == -1)
    {
        printf("-");
    }

    return SUCCESS;
}