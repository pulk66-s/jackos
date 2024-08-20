#include <stdlib.h>
#include "front/parser.h"

JOS_IR_node_t *parse_type(const char **str)
{
    JOS_IR_node_t *node = malloc(sizeof(JOS_IR_node_t));
    JOS_IR_type_t *res;

    if (!node)
        goto err_end;
    if (!(res = get_identifier_string(str)))
        goto err_end_identifier;
    *node = (JOS_IR_node_t) { .type = JOS_IR_type, .value.type = res };
    return node;
err_end_identifier:
    free(node);
err_end:
    return NULL;
}

void destroy_type(JOS_IR_type_t *type)
{
    free(type);
}
