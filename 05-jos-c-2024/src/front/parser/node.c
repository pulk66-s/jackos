#include "front.h"

void destroy_JOS_IR_node(JOS_IR_node_t *node)
{
    switch (node->type) {
        case JOS_IR_number:
            /* code */
            break;
        case JOS_IR_binop:
            break;
        default:
            break;
    }
}
