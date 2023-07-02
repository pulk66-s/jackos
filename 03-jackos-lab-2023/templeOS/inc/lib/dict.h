#ifndef __JL_INC_LIB_DICT_H__
#define __JL_INC_LIB_DICT_H__

#include <types.h>

typedef struct dict {
    void *key;
    void *value;
    struct dict *next;
} dict_t;

/**
 * @brief   Push a new key-value pair to the dictionary
 * @param   dict    The dictionary to push to
 * @param   key     The key to push
 * @param   value   The value to push
 * @return  0 if the key-value pair was pushed successfully, -1 otherwise
*/
int dict_push(dict_t **dict, void *key, void *value);

/**
 * @brief   Get the value of a key in the dictionary
 * @param   dict    The dictionary to get from
 * @param   cmp     The comparison function to use
 * @param   key     The key to get
 * @return  The value of the key if it exists, NULL otherwise
*/
void *dict_get(dict_t **dict, bool (*cmp)(void *, void *), void *key);

#endif
