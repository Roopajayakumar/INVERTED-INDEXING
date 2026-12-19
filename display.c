#include "index.h"
void display_database(hash_t *arr, int size)
{
    int i;
    main_t *temp;
    sub_t *stemp;

    printf("Index\tWord\tFilecount\tFilename\tWordcount\n");

    for (i = 0; i < size; i++)
    {
        temp = arr[i].main_node_link;

        while (temp != NULL)
        {
            stemp = temp->sub_link;

            while (stemp != NULL)
            {
                printf("%d\t%s\t%d\t\t%s\t\t%d\n",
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
