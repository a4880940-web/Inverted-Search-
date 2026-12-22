
#include "apc.h"

/* Remove leading zeros */
static void remove_zeros(Dlist **head, Dlist **tail)
{
    while (*head != NULL &&
           (*head)->data == 0 &&
           (*head)->next != NULL)
    {
        Dlist *del = *head;
        *head = (*head)->next;
        (*head)->prev = NULL;
        free(del);
    }

    if (*head != NULL)
    {
        *tail = *head;

        while ((*tail)->next != NULL)
            *tail = (*tail)->next;
    }
}

/* Free list */
static void free_list(Dlist **head, Dlist **tail)
{
    Dlist *temp = *head;

    while (temp != NULL)
    {
        Dlist *del = temp;
        temp = temp->next;
        free(del);
    }

    *head = NULL;
    *tail = NULL;
}

/* Subtract smaller number from bigger number */
static void subtract_lists(Dlist **head1, Dlist **tail1,
                           Dlist **head2, Dlist **tail2,
                           Dlist **headR, Dlist **tailR)
{
    Dlist *temp1 = *tail1;
    Dlist *temp2 = *tail2;

    int borrow = 0, digit;

    while (temp1 != NULL)
    {
        digit = temp1->data - borrow;

        if (temp2 != NULL)
        {
            digit -= temp2->data;
            temp2 = temp2->prev;
        }

        if (digit < 0)
        {
            digit += 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        insert_first(headR, tailR, digit);
        temp1 = temp1->prev;
    }

    remove_zeros(headR, tailR);
}

/* Division */
int division(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2,Dlist **headR, Dlist **tailR,
             int sign1, int sign2)
{
    Dlist *temp1 = *head1;

    Dlist *head3 = NULL, *tail3 = NULL;
    Dlist *headSub = NULL, *tailSub = NULL;

    int count;

    /* Check division by zero */
    Dlist *check = *head2;

    if (check == NULL)
        return FAILURE;

    while (check != NULL && check->data == 0)
        check = check->next;

    if (check == NULL)
    {
        printf("Division by zero\n");
        return FAILURE;
    }

    /* Take dividend digits one by one */
    while (temp1 != NULL)
    {
        insert_last(&head3, &tail3, temp1->data);

        remove_zeros(&head3, &tail3);

        count = 0;

        /* Compare and subtract repeatedly */
        while (compare_list(head3, *head2) >= 0)
        {
            subtract_lists(&head3, &tail3,
                           head2, tail2,
                           &headSub, &tailSub);

            free_list(&head3, &tail3);

            head3 = headSub;
            tail3 = tailSub;

            headSub = NULL;
            tailSub = NULL;

            count++;
        }

        /* Store quotient digit */
        if (*headR != NULL || count != 0)
        {
            insert_last(headR, tailR, count);
        }

        temp1 = temp1->next;
    }

    /* If quotient is zero */
    if (*headR == NULL)
    {
        insert_last(headR, tailR, 0);
    }

    remove_zeros(headR, tailR);

    /* Print negative sign if required */
    if (sign1 != sign2 &&
        !((*headR)->data == 0 && (*headR)->next == NULL))
    {
        printf("-");
    }

    free_list(&head3, &tail3);

    return SUCCESS;
}
