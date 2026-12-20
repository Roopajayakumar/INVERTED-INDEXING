
#include "index.h"

void display_database(hash_t *arr, int size)
{
    int i;
    main_t *temp;
    sub_t *stemp;

    printf("%-10s %-20s %-15s %-20s %-15s\n",
           "Index", "Word", "File Count", "File Name", "Word Count");

    printf("--------------------------------------------------------------------------------\n");

    for (i = 0; i < size; i++)
    {
        temp = arr[i].main_node_link;

        while (temp != NULL)
        {
            stemp = temp->sub_link;

            while (stemp != NULL)
            {
                printf("%-10d %-20s %-15d %-20s %-15d\n",
                       i,
                       temp->word,
                       temp->file_count,
                       stemp->file_name,
                       stemp->word_count);

                stemp = stemp->next_sublink;
            }

            temp = temp->main_link;
        }
    }
}
