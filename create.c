
#include "index.h"

void create_database(Dlist *head, hash_t *arr, int size)
{
    Dlist *temp = head;
    FILE *fp;
    char word[10];
    int index;

    main_t *main;
    sub_t *sub;

    while (temp != NULL)
    {
        fp = fopen(temp->file_name, "r");

        if (fp == NULL)
        {
            printf("Unable to open %s\n", temp->file_name);
            temp = temp->next;
            continue;
        }

        while (fscanf(fp, "%9s", word) == 1)
        {
            // Find hash index
            if (word[0] >= 'a' && word[0] <= 'z')
                index = word[0] % 97;
            else if (word[0] >= 'A' && word[0] <= 'Z')
                index = word[0] % 65;
            else
                index = 26;

            // First insertion
            if (arr[index].main_node_link == NULL)
            {
                main = malloc(sizeof(main_t));
                sub = malloc(sizeof(sub_t));

                if (main == NULL || sub == NULL)
                {
                    free(main);
                    free(sub);
                    fclose(fp);
                    return;
                }

                strcpy(main->word, word);
                main->file_count = 1;
                main->sub_link = sub;
                main->main_link = NULL;

                sub->word_count = 1;
                strcpy(sub->file_name, temp->file_name);
                sub->next_sublink = NULL;

                arr[index].main_node_link = main;
            }
            else
            {
                main_t *mt = arr[index].main_node_link;
                main_t *prev = NULL;

                // Search for the word
                while (mt != NULL)
                {
                    if (strcmp(mt->word, word) == 0)
                        break;

                    prev = mt;
                    mt = mt->main_link;
                }

                // Different word: create new main node
                if (mt == NULL)
                {
                    main = malloc(sizeof(main_t));
                    sub = malloc(sizeof(sub_t));

                    if (main == NULL || sub == NULL)
                    {
                        free(main);
                        free(sub);
                        fclose(fp);
                        return;
                    }

                    strcpy(main->word, word);
                    main->file_count = 1;
                    main->sub_link = sub;
                    main->main_link = NULL;

                    sub->word_count = 1;
                    strcpy(sub->file_name, temp->file_name);
                    sub->next_sublink = NULL;

                    prev->main_link = main;
                }
                else
                {
                    // Same word found: search subnode
                    sub_t *st = mt->sub_link;
                    sub_t *sprev = NULL;

                    while (st != NULL)
                    {
                        if (strcmp(st->file_name, temp->file_name) == 0)
                            break;

                        sprev = st;
                        st = st->next_sublink;
                    }

                    // Same word and same file
                    if (st != NULL)
                    {
                        st->word_count++;
                    }
                    else
                    {
                        // Same word but different file
                        sub = malloc(sizeof(sub_t));

                        if (sub == NULL)
                        {
                            fclose(fp);
                            return;
                        }

                        sub->word_count = 1;
                        strcpy(sub->file_name, temp->file_name);
                        sub->next_sublink = NULL;

                        sprev->next_sublink = sub;
                        mt->file_count++;
                    }
                }
            }
        }

        fclose(fp);
        temp = temp->next;
    }
}
