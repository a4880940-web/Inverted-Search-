/*NAME:ANUSHA K
BATCH ID:26018F_300
DESCRIPTION:The Inverted Search project is a file-based searching application developed using the C programming language. It uses a hash table and linked lists to store and search words from multiple text files efficiently.*/

#include "inverted_search.h"

hash_t arr[27];

int main(int argc, char *argv[])
{
    Flist *head = NULL;
    char filename[50];
    char word[30];
    int choice;

    // Initialize hash table
    for(int i = 0; i < 27; i++)
    {
        arr[i].index = i;
        arr[i].link = NULL;
    }

    // Check input files
    if(argc < 2)
    {
        printf("ERROR: Pass input files\n");
        return FAILURE;
    }

    if(file_validation(argv, argc, &head) == FAILURE)
    {
        return FAILURE;
    }

    printf("\nValid files:\n");
    print_list(head);

    // Get database filename
    printf("\nEnter database filename: ");
    scanf("%49s", filename);

    // Check existing database or create a new database
    if(update_database(head, arr, filename) == FAILURE)
    {
        printf("Database operation failed\n");
        return FAILURE;
    }

    // Main menu
    do
    {
        printf("\n========== INVERTED SEARCH ==========\n");
        printf("+------+----------------------+\n");
        printf("| No.  |        MENU          |\n");
        printf("+------+----------------------+\n");
        printf("|  1   | Create Database      |\n");
        printf("|  2   | Display Database     |\n");
        printf("|  3   | Search Database      |\n");
        printf("|  4   | Save Database        |\n");
        printf("|  5   | Update Database      |\n");
        printf("|  6   | Exit                 |\n");
        printf("+------+----------------------+\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                printf("Database is already created\n");
                break;

            case 2:
                display_database(head, arr);
                break;

            case 3:
                printf("Enter the word to search: ");
                scanf("%29s", word);
                search_database(head, arr, word);
                break;

            case 4:
                if(save_database(arr, filename) == SUCCESS)
                    printf("Database saved successfully\n");
                break;

            case 5:
            {
                char newfile[50];
                char *newargv[2];

                printf("Enter new filename: ");
                scanf("%49s", newfile);

                newargv[0] = argv[0];
                newargv[1] = newfile;

                if(file_validation(newargv, 2, &head) == SUCCESS)
                {
                    if(update_database(head, arr, filename) == SUCCESS)
                    {
                        printf("Database updated successfully\n");
                    }
                }

                break;
            }

            case 6:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice\n");
        }

    } while(choice != 6);

    return SUCCESS;
}
