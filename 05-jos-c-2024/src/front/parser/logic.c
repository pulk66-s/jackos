#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "front/parser.h"

JOS_IR_node_t *parse_or(const char **str, JOS_IR_fn *funcs)
{
    JOS_IR_node_t *node;
    const char *saved_value = *str;

    for (int i = 0; funcs[i]; i++) {
        parse_spaces(str);
        if ((node = funcs[i](str)) != NULL)
            return node;
        *str = saved_value;
    }
    return NULL;
}

JOS_IR_node_t **parse_and(const char **str, JOS_IR_fn *funcs)
{
    int size = 0;
    JOS_IR_node_t **results;

    for (; funcs[size]; size++);
    results = malloc(sizeof(JOS_IR_node_t *) * (size + 1));
    memset(results, 0, sizeof(JOS_IR_node_t *) * (size + 1));
    for (int i = 0; funcs[i]; i++) {
        parse_spaces(str);
        JOS_IR_node_t *res = funcs[i](str);

        if (!res)
            goto err_end;
        results[i] = res;
    }
    return results;
err_end:
    for (int i = 0; i < size; i++) {
        if (results[i])
            free(results[i]);
    }
    return NULL;
}

JOS_IR_node_t **parse_many_loops(const char **str, JOS_IR_fn *funcs)
{
    char *saved_ptr = NULL;
    size_t nb_funcs = 0;
    size_t size = 1;
    JOS_IR_node_t **results = malloc(sizeof(JOS_IR_node_t *) * size);
    JOS_IR_node_t *res;

    for (; funcs[nb_funcs]; nb_funcs++);
    if (!results)
        return NULL;
    while (true) {
        saved_ptr = *str;
        parse_spaces(str);
        printf("nb_funcs %ld, size %ld, (%s)\n", nb_funcs, size, *str);
        if (!(res = funcs[(size - 1) % nb_funcs](str))) {
            *str = saved_ptr;
            break;
        }
        printf("pass\n");
        results[size - 1] = res;
        size++;
        realloc(results, sizeof(JOS_IR_node_t *) * size);
    }
    printf("size %ld\n", size);
    results[size - 1] = NULL;
    int test_size = 0;
    for (; results[test_size]; test_size++);
    printf("test size %d\n", test_size);
    return results;
}

JOS_IR_node_t **parse_many(const char **str, JOS_IR_fn func)
{
    size_t size = 0;
    JOS_IR_node_t **results = malloc(sizeof(JOS_IR_node_t *));
    JOS_IR_node_t *res;

    if (!results)
        return NULL;
    while (true) {
        parse_spaces(str);
        if (!(res = func(str)))
            break;
        results[size] = res;
        size++;
        realloc(results, sizeof(JOS_IR_node_t) * (size + 1));
    }
    results[size] = NULL;
    return results;
}
