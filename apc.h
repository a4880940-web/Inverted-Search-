
#ifndef APC_H
#define APC_H

#include<stdlib.h>
#include<stdio.h>

#define SUCCESS 0
#define FAILURE -1

typedef struct node
{
	int data;
	struct node *prev;
	struct node *next;
}Dlist;

//insert first function
static int insert_first(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));

    new->data = data;
    new->prev = NULL;
    new->next = *head;

    if(*head == NULL)
    {
        *tail = new;
    }
    else
    {
        (*head)->prev = new;
    }

    *head = new;

    return SUCCESS;
}
// insert last function 
static int insert_last(Dlist **head, Dlist **tail, int data)
{
    // 1. Allocate memory
	Dlist *new=malloc(sizeof(Dlist));


    new->data = data;
    new->prev =*tail;
    new->next = NULL;

    if(*head==NULL)
	{
		*head=new;
		*tail=new;
	}
	else
	{
		(*tail)->next=new;
		*tail=new;
	}
    

    return SUCCESS;
}
// print list function

static void print_list(Dlist *head)
{ 
    while(head != NULL)
    {
        printf("%d", head->data);
        head = head->next;
    }
    printf("\n");
}

/* Include the prototypes here */

/*store the operands into the list */
static void digit_to_list(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2,char *argv[])
{
    int i = (argv[1][0] == '-') ? 1 : 0;

    while (argv[1][i] != '\0')
    {
        insert_last(head1, tail1, argv[1][i] - '0');
        i++;
    }

    i = (argv[3][0] == '-') ? 1 : 0;

    while (argv[3][i] != '\0')
    {
        insert_last(head2, tail2, argv[3][i] - '0');
        i++;
    }
}

/*Addition */
int addition(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **headR,Dlist **tailR);

/*subtraction*/
int subtraction(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **headR,Dlist **tailR);

/*Multiplication*/
int multiplication(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **headR,Dlist **tailR,int sign1,int sign2);


/*Division */
int division(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2,Dlist **headR, Dlist **tailR,int sign1, int sign2);

int compare_list(Dlist *head1, Dlist *head2);

#endif
