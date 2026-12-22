
#include "inverted_search.h"

int create_database(Flist *head, hash_t arr[])
{
    Flist *temp = head;
    FILE *fptr;
    char word[30];
    int index;

    while(temp != NULL)
    {
        fptr = fopen(temp->filename, "r");

        if(fptr == NULL)
        {
            printf("ERROR: Unable to open %s\n", temp->filename);
            return FAILURE;
        }

        while(fscanf(fptr, "%29s", word) == 1)
        {
            // Calculate hash index
            if(word[0] >= 'a' && word[0] <= 'z')
                index = word[0] - 'a';
            else if(word[0] >= 'A' && word[0] <= 'Z')
                index = word[0] - 'A';
            else
                index = 26;

            // Search word in main node
            mainnode_t *mtemp = arr[index].link;

            while(mtemp != NULL)
            {
                if(strcmp(mtemp->word, word) == 0)
                    break;

                mtemp = mtemp->link;
            }

            // Word already exists
            if(mtemp != NULL)
            {
                subnode_t *stemp = mtemp->sublink;

                while(stemp != NULL)
                {
                    if(strcmp(stemp->filename, temp->filename) == 0)
                    {
                        stemp->word_count++;
                        break;
                    }

                    stemp = stemp->link;
                }

                // New filename for existing word
                if(stemp == NULL)
                {
                    subnode_t *new_sub = malloc(sizeof(subnode_t));

                    if(new_sub == NULL)
                    {
                        fclose(fptr);
                        return FAILURE;
                    }

                    strcpy(new_sub->filename, temp->filename);
                    new_sub->word_count = 1;
                    new_sub->link = NULL;

                    if(mtemp->sublink == NULL)
                        mtemp->sublink = new_sub;
                    else
                    {
                        stemp = mtemp->sublink;

                        while(stemp->link != NULL)
                            stemp = stemp->link;

                        stemp->link = new_sub;
                    }

                    mtemp->file_count++;
                }
            }
            else
            {
                // New word: create main and sub nodes
                mainnode_t *new_main = malloc(sizeof(mainnode_t));
                subnode_t *new_sub = malloc(sizeof(subnode_t));

                if(new_main == NULL || new_sub == NULL)
                {
                    free(new_main);
                    free(new_sub);
                    fclose(fptr);
                    return FAILURE;
                }

                strcpy(new_main->word, word);
                new_main->file_count = 1;

                strcpy(new_sub->filename, temp->filename);
                new_sub->word_count = 1;
                new_sub->link = NULL;

                new_main->sublink = new_sub;

                new_main->link = arr[index].link;
                arr[index].link = new_main;
            }
        }

        fclose(fptr);
        temp = temp->link;
    }

    return SUCCESS;
}
