#include "index.h"

int search_database(hash_t *arr)
{
    char target[10];
    int index;
    main_t *temp;
    sub_t *stemp;

    printf("Enter the word to search: ");
    scanf("%9s", target);

    // Find index
    if (target[0] >= 'a' && target[0] <= 'z')
        index = target[0] % 97;
    else if (target[0] >= 'A' && target[0] <= 'Z')
        index = target[0] % 65;
    else
        index = 26;

    // Traverse main nodes
    temp = arr[index].main_node_link;

    while (temp != NULL)
    {
        if (strcmp(temp->word, target) == 0)
        {
            stemp = temp->sub_link;

            while (stemp != NULL)
            {
                printf("%d\t%s\t%d\t%s\t%d\n",
                       index,
                       temp->word,
                       temp->file_count,
                       stemp->file_name,
                       stemp->word_count);

                stemp = stemp->next_sublink;
            }

            return SUCCESS;
        }

        temp = temp->main_link;
    }

    return DATA_NOT_FOUND;
}
