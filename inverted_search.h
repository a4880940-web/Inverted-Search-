
#ifndef INVERTED_SEARCH_H
#define INVERTED_SEARCH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SUCCESS 0
#define FAILURE -1

typedef struct file_node
{
    char filename[50];
    struct file_node *link;
} Flist;

typedef struct node1
{
    int word_count;
    char filename[50];
    struct node1 *link;
} subnode_t;

typedef struct node2
{
    int file_count;
    char word[30];
    subnode_t *sublink;
    struct node2 *link;
} mainnode_t;

typedef struct node
{
    int index;
    mainnode_t *link;
} hash_t;

extern hash_t arr[27];

int insert_last(Flist **head, char *filename);

void print_list(Flist *head);

int file_validation(char *argv[], int argc, Flist **head);

int search_file(Flist *head, char *filename);

int update_database(Flist *head, hash_t arr[], char *filename);

int search_file(Flist *head, char *filename);

int create_database(Flist *head, hash_t arr[]);

int display_database(Flist *head, hash_t arr[]);

int save_database(hash_t arr[], char filename[]);

int search_database(Flist *head, hash_t arr[], char *word);


#endif
