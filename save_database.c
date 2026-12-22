
#include "inverted_search.h"

int save_database(hash_t arr[], char filename[])
{
    FILE *fptr;

    int len = strlen(filename);

    if(len < 5 || strcmp(filename + len - 4, ".txt") != 0)
    {
        printf("ERROR: Enter .txt file only\n");
        return FAILURE;
    }

    fptr = fopen(filename, "w");

    if(fptr == NULL)
    {
        printf("ERROR: File cannot be opened\n");
        return FAILURE;
    }

    for(int i = 0; i < 27; i++)
    {
        if(arr[i].link != NULL)
        {
            fprintf(fptr, "#%d ", i);

            mainnode_t *mtemp = arr[i].link;

            while(mtemp != NULL)
            {
                fprintf(fptr, ":%d :%s ",
                        mtemp->file_count, mtemp->word);

                subnode_t *stemp = mtemp->sublink;

                while(stemp != NULL)
                {
                    fprintf(fptr, ":%d :%s ",
                            stemp->word_count, stemp->filename);

                    stemp = stemp->link;
                }

                mtemp = mtemp->link;
            }

            fprintf(fptr, ":#\n");
        }
    }

    fclose(fptr);

    printf("INFO: Database saved successfully\n");

    return SUCCESS;
}
