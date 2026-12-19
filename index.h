
#ifndef INDEX_H
#define INDEX_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SUCCESS 0
#define DATA_NOT_FOUND -1

typedef struct sub_node
{
    int word_count;
    char file_name[10];
    struct sub_node *next_sublink;
} sub_t;

typedef struct main_node
{
    char word[10];
    int file_count;
    struct sub_node *sub_link;
    struct main_node *main_link;
} main_t;

typedef struct hash_table
{
    int index;
    struct main_node *main_node_link;
} hash_t;

typedef struct node
{
    struct node *prev;
    char file_name[10];
    struct node *next;
} Dlist;


// FUNCTION PROTOTYPES

void create_hashtable(hash_t *arr, int size);

int validate_arguments(int argc, char *argv[],
                       Dlist **head, Dlist **tail);

void create_database(Dlist *head, hash_t *arr, int size);

void display_database(hash_t *arr, int size);

int search_database(hash_t *arr);

void save_database(hash_t *arr, int size);

void update_database(hash_t *arr, int size,
                     Dlist **head, Dlist **tail);

int insert_last(char *data, Dlist **head, Dlist **tail);

#endif
