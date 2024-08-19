#include <stdlib.h>
#include "front.h"

void destroy_JOS_IR_node(JOS_IR_node_t *node)
{
    switch (node->type) {
        case JOS_IR_binop:
            destroy_binop(node->value.binop);
            break;
        default:
            break;
    }
    free(node);
}
