
#include "index.h"

int validate_arguments(int argc, char *argv[], Dlist **head, Dlist **tail)
{
    int i;
    FILE *fp;
    int len;

    if (argc < 2)
    {
        printf("Error: No input files provided\n");
        return 1;
    }

    for (i = 1; i < argc; i++)
    {
        len = strlen(argv[i]);

        // Check .txt extension
        if (len < 4 || strcmp(argv[i] + len - 4, ".txt") != 0)
        {
            printf("%s : Invalid file extension\n", argv[i]);
            continue;
        }

        // Check file availability
        fp = fopen(argv[i], "r");

        if (fp == NULL)
        {
            printf("%s : File not available\n", argv[i]);
            continue;
        }

        // Check whether file is empty
        fseek(fp, 0, SEEK_END);

        if (ftell(fp) == 0)
        {
            printf("%s : File is empty\n", argv[i]);
            fclose(fp);
            continue;
        }
        // Check duplicate filename
        Dlist *temp = *head;
        int duplicate = 0;

        while (temp != NULL)
        {
            if (strcmp(temp->file_name, argv[i]) == 0)
            {
                duplicate = 1;
                break;
            }

            temp = temp->next;
        }
        if (duplicate)
        {
            printf("%s : Duplicate file\n", argv[i]);
            fclose(fp);
            continue;
        }

        fclose(fp);

        // Insert valid filename into DLL
        insert_last(argv[i], head, tail);
    }

    return 0;
}
