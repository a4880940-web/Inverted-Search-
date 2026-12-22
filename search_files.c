#include "inverted_search.h"

int search_file(Flist *head, char *filename)
{
    while(head != NULL)
    {
        if(strcmp(head->filename, filename) == 0)
            return SUCCESS;

        head = head->link;
    }

    return FAILURE;
}