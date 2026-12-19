#include "index.h"

int main(int argc, char *argv[])
{
    hash_t arr[27];

    create_hashtable(arr, 27);

    Dlist *head = NULL;
    Dlist *tail = NULL;

    validate_arguments(argc, argv, &head, &tail);

    int choice;

    while (1)
    {
        printf("\n1. Create Database");
        printf("\n2. Display Database");
        printf("\n3. Search Database");
        printf("\n4. Save Database");
        printf("\n5. Update Database");
        printf("\n6. Exit");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                create_database(head, arr, 27);
                break;

            case 2:
                display_database(arr, 27);
                break;

            case 3:
            {
                int status = search_database(arr);

                if (status == DATA_NOT_FOUND)
                {
                    printf("Data not found\n");
                }
                break;
            }

            case 4:
                save_database(arr, 27);
                break;

            case 5:
                update_database(arr, 27, &head, &tail);
                break;

            case 6:
                exit(0);

            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}