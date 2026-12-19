#include "index.h"

int insert_last(char *data, Dlist **head, Dlist **tail)
{
    Dlist *new = malloc(sizeof(Dlist));

    if (new == NULL)
        return DATA_NOT_FOUND;

    strcpy(new->file_name, data);

    new->prev = *tail;
    new->next = NULL;

    if (*head == NULL)
    {
        *head = new;
        *tail = new;
    }
    else
    {
        (*tail)->next = new;
        *tail = new;
    }

    return SUCCESS;
}