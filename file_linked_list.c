
#include "inverted_search.h"

int insert_last(Flist **head, char *filename)
{
    Flist *new = malloc(sizeof(Flist));

    if(new == NULL)
        return FAILURE;

    strcpy(new->filename, filename);
    new->link = NULL;

    if(*head == NULL)
    {
        *head = new;
        return SUCCESS;
    }

    Flist *temp = *head;

    while(temp->link != NULL)
    {
        temp = temp->link;
    }

    temp->link = new;

    return SUCCESS;
}

void print_list(Flist *head)
{
    while(head != NULL)
    {
        printf("%s -> ", head->filename);
        head = head->link;
    }

    printf("NULL\n");
}
