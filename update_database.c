
#include "inverted_search.h"

int update_database(Flist *head, hash_t arr[], char *filename)
{
    FILE *fptr;
    char line[1000];
    char *token;
    int index, file_count, word_count;
    char word[30], fname[50];

    Flist *db_head = NULL;
    Flist *new_head = NULL;

    fptr = fopen(filename, "r");

    // First-time database creation
    if(fptr == NULL)
    {
        printf("INFO: Creating new database\n");

        if(create_database(head, arr) == FAILURE)
            return FAILURE;

        if(save_database(arr, filename) == FAILURE)
            return FAILURE;

        return SUCCESS;
    }

    // Check whether hash table is empty
    int empty = 1;

    for(int i = 0; i < 27; i++)
    {
        if(arr[i].link != NULL)
        {
            empty = 0;
            break;
        }
    }

    // Read existing database
    if(empty)
    {
        while(fgets(line, sizeof(line), fptr) != NULL)
        {
            int len = strlen(line);

            if(len > 0 && line[len - 1] == '\n')
                line[--len] = '\0';

            if(len == 0 || line[0] != '#' || line[len - 1] != '#')
            {
                printf("ERROR: Invalid database line: %s\n", line);
                fclose(fptr);
                return FAILURE;
            }

            // Read index
            token = strtok(line, " :\t");

            if(token == NULL || token[0] != '#' ||
               sscanf(token + 1, "%d", &index) != 1 ||
               index < 0 || index >= 27)
            {
                fclose(fptr);
                return FAILURE;
            }

            // Read words in the index
            while(1)
            {
                token = strtok(NULL, " :\t");

                if(token == NULL)
                {
                    fclose(fptr);
                    return FAILURE;
                }

                if(strcmp(token, "#") == 0)
                    break;

                file_count = atoi(token);

                if(file_count <= 0)
                {
                    fclose(fptr);
                    return FAILURE;
                }

                // Read word
                token = strtok(NULL, " :\t");

                if(token == NULL || strcmp(token, "#") == 0 ||
                   strlen(token) >= sizeof(word))
                {
                    fclose(fptr);
                    return FAILURE;
                }

                strcpy(word, token);

                // Create main node
                mainnode_t *new = malloc(sizeof(mainnode_t));

                if(new == NULL)
                {
                    fclose(fptr);
                    return FAILURE;
                }

                new->file_count = file_count;
                strcpy(new->word, word);
                new->sublink = NULL;
                new->link = NULL;

                if(arr[index].link == NULL)
                    arr[index].link = new;
                else
                {
                    mainnode_t *mt = arr[index].link;

                    while(mt->link != NULL)
                        mt = mt->link;

                    mt->link = new;
                }

                // Read subnodes
                for(int i = 0; i < file_count; i++)
                {
                    token = strtok(NULL, " :\t");

                    if(token == NULL || strcmp(token, "#") == 0)
                    {
                        fclose(fptr);
                        return FAILURE;
                    }

                    word_count = atoi(token);

                    if(word_count <= 0)
                    {
                        fclose(fptr);
                        return FAILURE;
                    }

                    token = strtok(NULL, " :\t");

                    if(token == NULL || strcmp(token, "#") == 0 ||
                       strlen(token) >= sizeof(fname))
                    {
                        fclose(fptr);
                        return FAILURE;
                    }

                    strcpy(fname, token);

                    subnode_t *snew = malloc(sizeof(subnode_t));

                    if(snew == NULL)
                    {
                        fclose(fptr);
                        return FAILURE;
                    }

                    snew->word_count = word_count;
                    strcpy(snew->filename, fname);
                    snew->link = NULL;

                    if(new->sublink == NULL)
                        new->sublink = snew;
                    else
                    {
                        subnode_t *st = new->sublink;

                        while(st->link != NULL)
                            st = st->link;

                        st->link = snew;
                    }

                    // Collect existing filenames
                    if(search_file(db_head, fname) == FAILURE)
                    {
                        if(insert_last(&db_head, fname) == FAILURE)
                        {
                            fclose(fptr);
                            return FAILURE;
                        }
                    }
                }
            }

            // Check for extra data after end marker
            if(strtok(NULL, " :\t") != NULL)
            {
                fclose(fptr);
                return FAILURE;
            }
        }
    }
    else
    {
        // Collect filenames from existing hash table
        for(int i = 0; i < 27; i++)
        {
            mainnode_t *mt = arr[i].link;

            while(mt != NULL)
            {
                subnode_t *st = mt->sublink;

                while(st != NULL)
                {
                    if(search_file(db_head, st->filename) == FAILURE)
                    {
                        if(insert_last(&db_head, st->filename) == FAILURE)
                        {
                            fclose(fptr);
                            return FAILURE;
                        }
                    }

                    st = st->link;
                }

                mt = mt->link;
            }
        }
    }

    fclose(fptr);

    // Find new files
    Flist *temp = head;

    while(temp != NULL)
    {
        if(search_file(db_head, temp->filename) == FAILURE)
        {
            if(search_file(new_head, temp->filename) == FAILURE)
            {
                if(insert_last(&new_head, temp->filename) == FAILURE)
                    return FAILURE;
            }
        }

        temp = temp->link;
    }

    // Create database for new files
    if(new_head != NULL)
    {
        if(create_database(new_head, arr) == FAILURE)
            return FAILURE;

        printf("INFO: New files added successfully\n");
    }
    else
    {
        printf("INFO: No new files found\n");
    }

    // Save updated database
    if(save_database(arr, filename) == FAILURE)
        return FAILURE;

    return SUCCESS;
}
