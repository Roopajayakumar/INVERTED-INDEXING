#include "index.h"

void create_hashtable(hash_t *arr, int size)
{
    int i;

    for (i = 0; i < size; i++)
    {
        arr[i].index = i;
        arr[i].main_node_link = NULL;
    }
}