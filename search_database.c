
#include "inverted_search.h"

int search_database(Flist *head, hash_t arr[], char word[])
{
    int index;

    // Calculate hash index
    if(word[0] >= 'a' && word[0] <= 'z')
        index = word[0] - 'a';

    else if(word[0] >= 'A' && word[0] <= 'Z')
        index = word[0] - 'A';

    else
        index = 26;

    if(arr[index].link == NULL)
    {
        printf("Word not found\n");
        return FAILURE;
    }

    mainnode_t *mtemp = arr[index].link;

    // Search word in main node list
    while(mtemp != NULL)
    {
        if(strcmp(word, mtemp->word) == 0)
        {
            printf("Word %s is present in %d files\n",mtemp->word, mtemp->file_count);

            subnode_t *stemp = mtemp->sublink;

            while(stemp != NULL)
            {
                printf("In  %s : %d times\n",stemp->filename, stemp->word_count);

                stemp = stemp->link;
            }

            return SUCCESS;
        }

        mtemp = mtemp->link;
    }

    printf("Word not found\n");

    return FAILURE;
}
