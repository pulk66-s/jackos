#include <lib/dict.h>
#include <display/vga.h>

/**
 * @brief   Get the value of a key in the dictionary
 * @param   dict    The dictionary to get from
 * @param   cmp     The comparison function to use
 * @param   key     The key to get
 * @return  The value of the key if it exists, NULL otherwise
*/
void *dict_get(dict_t **dict, bool (*cmp)(void *, void *), void *key)
{
    if (!dict)
        return NULL;

    dict_t *current = *dict;

    while (current) {
        if (cmp(current->key, key))
            return current->value;
        current = current->next;
    }
    return NULL;
}
