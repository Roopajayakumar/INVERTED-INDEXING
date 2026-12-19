
#include "index.h"

void save_database(hash_t *arr, int size)
{
    char filename[50];
    char choice;
    int len, i;

    FILE *fp;
    FILE *check;

    main_t *temp;
    sub_t *stemp;

    printf("Enter the filename: ");
    scanf("%49s", filename);

    // Check .txt extension
    len = strlen(filename);

    if (len < 4 || strcmp(filename + len - 4, ".txt") != 0)
    {
        printf("Invalid file extension\n");
        return;
    }

    // Check whether file already exists
    check = fopen(filename, "r");

    if (check != NULL)
    {
        fclose(check);

        printf("File already exists. Do you want to overwrite? (y/n): ");
        scanf(" %c", &choice);

        if (choice != 'y' && choice != 'Y')
        {
            printf("Database not saved\n");
            return;
        }
    }

    // Open file for writing
    fp = fopen(filename, "w");

    if (fp == NULL)
    {
        printf("Unable to open file\n");
        return;
    }

    // Traverse hash table
    for (i = 0; i < size; i++)
    {
        temp = arr[i].main_node_link;

        while (temp != NULL)
        {
            stemp = temp->sub_link;

            while (stemp != NULL)
            {
                fprintf(fp, "#%d,%s,%d,%s,%d#\n",
                        i,
                        temp->word,
                        temp->file_count,
                        stemp->file_name,
                        stemp->word_count);

                stemp = stemp->next_sublink;
            }

            // Move to next main node
            temp = temp->main_link;
        }
    }

    fclose(fp);

    printf("Database saved successfully\n");
}
