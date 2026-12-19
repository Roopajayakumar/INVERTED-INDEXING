
#include "index.h"

void update_database(hash_t *arr, int size, Dlist **head, Dlist **tail)
{
    FILE *fp;
    char filename[50];
    char line[200];
    char *token;

    char word[50];
    char file_name[50];

    int index, file_count, word_count;
    int len, i;

    main_t *mt;
    main_t *prev;
    main_t *new_main;

    sub_t *stemp;
    sub_t *sprev;
    sub_t *new_sub;

    // These parameters are not needed for rebuilding the hash table
    (void)head;
    (void)tail;

    // 1. Get filename
    printf("Enter the update filename: ");
    scanf("%49s", filename);

    // 2. Validate extension
    len = strlen(filename);

    if (len < 4 || strcmp(filename + len - 4, ".txt") != 0)
    {
        printf("Invalid file extension\n");
        return;
    }

    // 3. Open file
    fp = fopen(filename, "r");

    if (fp == NULL)
    {
        printf("Unable to open file\n");
        return;
    }

    // 4. Free existing hash table
    for (i = 0; i < size; i++)
    {
        mt = arr[i].main_node_link;

        while (mt != NULL)
        {
            stemp = mt->sub_link;

            while (stemp != NULL)
            {
                sub_t *temp_sub = stemp;
                stemp = stemp->next_sublink;
                free(temp_sub);
            }

            main_t *temp_main = mt;
            mt = mt->main_link;
            free(temp_main);
        }

        arr[i].main_node_link = NULL;
    }

    // 5. Read file line by line
    while (fgets(line, sizeof(line), fp) != NULL)
    {
        line[strcspn(line, "\n")] = '\0';

        len = strlen(line);

        // Validate starting and ending '#'
        if (len < 2 || line[0] != '#' || line[len - 1] != '#')
        {
            printf("Invalid database file\n");
            fclose(fp);
            return;
        }

        // Remove starting and ending '#'
        line[len - 1] = '\0';

        // 6. Read fields using strtok()
        token = strtok(line + 1, ",");

        if (token == NULL)
            goto invalid_data;
        index = atoi(token);

        token = strtok(NULL, ",");

        if (token == NULL)
            goto invalid_data;
        strcpy(word, token);

        token = strtok(NULL, ",");

        if (token == NULL)
            goto invalid_data;
        file_count = atoi(token);

        token = strtok(NULL, ",");

        if (token == NULL)
            goto invalid_data;
        strcpy(file_name, token);

        token = strtok(NULL, ",");

        if (token == NULL)
            goto invalid_data;
        word_count = atoi(token);

        // Validate index
        if (index < 0 || index >= size)
            goto invalid_data;

        if (strtok(NULL, ",") != NULL)
            goto invalid_data;

        // 7. Search word in main node
        mt = arr[index].main_node_link;
        prev = NULL;

        while (mt != NULL)
        {
            if (strcmp(mt->word, word) == 0)
                break;

            prev = mt;
            mt = mt->main_link;
        }

        // 8. Create new main node if word not found
        if (mt == NULL)
        {
            new_main = malloc(sizeof(main_t));

            if (new_main == NULL)
            {
                fclose(fp);
                return;
            }

            strcpy(new_main->word, word);
            new_main->file_count = file_count;
            new_main->sub_link = NULL;
            new_main->main_link = NULL;

            if (prev == NULL)
                arr[index].main_node_link = new_main;
            else
                prev->main_link = new_main;

            mt = new_main;
        }

        // 9. Create subnode
        new_sub = malloc(sizeof(sub_t));

        if (new_sub == NULL)
        {
            fclose(fp);
            return;
        }

        strcpy(new_sub->file_name, file_name);
        new_sub->word_count = word_count;
        new_sub->next_sublink = NULL;

        // 10. Attach subnode
        stemp = mt->sub_link;
        sprev = NULL;

        while (stemp != NULL)
        {
            sprev = stemp;
            stemp = stemp->next_sublink;
        }

        if (sprev == NULL)
            mt->sub_link = new_sub;
        else
            sprev->next_sublink = new_sub;

        mt->file_count = file_count;
    }

    fclose(fp);

    printf("Database updated successfully\n");
    return;

invalid_data:
    printf("Invalid database file format\n");
    fclose(fp);
}
