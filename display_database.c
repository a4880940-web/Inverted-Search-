
#include "inverted_search.h"

int display_database(Flist *head, hash_t arr[])
{
    mainnode_t *mtemp;
    subnode_t *stemp;

    printf("+-------+------------+----------------------+-----------------------------------------------+\n");
    printf("| Index | File Count | Word                 | Files (Word Count)                            |\n");
    printf("+-------+------------+----------------------+-----------------------------------------------+\n");

    for(int i = 0; i < 27; i++)
    {
        if(arr[i].link != NULL)
        {
            mtemp = arr[i].link;

            while(mtemp != NULL)
            {
                printf("| %-5d | %-10d | %-20s | ", i, mtemp->file_count, mtemp->word);

                stemp = mtemp->sublink;

                while(stemp != NULL)
                {
                    printf("%s (%d)", stemp->filename, stemp->word_count);

                    stemp = stemp->link;

                    if(stemp != NULL)
                        printf(", ");
                }

                printf(" |\n");

                mtemp = mtemp->link;
            }
        }
    }

    printf("+-------+------------+----------------------+-----------------------------------------------+\n");

    return SUCCESS;
}
