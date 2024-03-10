#include <lib/dict.h>
#include <types.h>
#include <mem/heap.h>

/**
 * @brief   Push a new key-value pair to the dictionary
 * @param   dict    The dictionary to push to
 * @param   key     The key to push
 * @param   value   The value to push
 * @return  0 if the key-value pair was pushed successfully, -1 otherwise
*/
int dict_push(dict_t **dict, void *key, void *value)
{
    if (!dict)
        return -1;

    dict_t *new = (dict_t *)malloc(sizeof(dict_t));

    if (!new)
        return -1;
    new->key = key;
    new->value = value;
    new->next = NULL;
    if (!*dict) {
        *dict = new;
        return 0;
    }

    dict_t *current = *dict;

    while (current->next)
        current = current->next;
    current->next = new;
    return 0;
}
