#include <stdlib.h>
#include "front/parser.h"

JOS_IR_node_t *parse_or(const char **str, JOS_IR_fn *funcs)
{
    JOS_IR_node_t *node;
    const char *saved_value = *str;

    for (int i = 0; funcs[i]; i++) {
        if ((node = funcs[i](str)) != NULL)
            return node;
        *str = saved_value;
    }
    return NULL;
}
