
#include "inverted_search.h"

int file_validation(char *argv[], int argc, Flist **head)
{
    FILE *fp;
    char *ext;
    int count = 0;

    for(int i = 1; i < argc; i++)
    {
        // Check .txt extension
        ext = strrchr(argv[i], '.');

        if(ext == NULL || strcmp(ext, ".txt") != 0)
        {
            printf("Invalid extension: %s\n", argv[i]);
            continue;
        }

        // Check file existence
        fp = fopen(argv[i], "r");

        if(fp == NULL)
        {
            printf("File not found: %s\n", argv[i]);
            continue;
        }

        // Check empty file
        int ch = fgetc(fp);

        if(ch == EOF)
        {
            printf("Empty file: %s\n", argv[i]);
            fclose(fp);
            continue;
        }

        fclose(fp);

        // Check duplicate filename
        Flist *temp = *head;
        int found = 0;

        while(temp != NULL)
        {
            if(strcmp(temp->filename, argv[i]) == 0)
            {
                found = 1;
                break;
            }

            temp = temp->link;
        }

        // Insert valid filename
        if(found == 0)
        {
            if(insert_last(head, argv[i]) == FAILURE)
            {
                return FAILURE;
            }

            count++;
        }
        else
        {
            printf("Duplicate file: %s\n", argv[i]);
        }
    }

    if(count == 0)
    {
        printf("No valid input files\n");
        return FAILURE;
    }

    return SUCCESS;
}
