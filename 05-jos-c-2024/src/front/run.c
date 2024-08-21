#include "front.h"
#include "IR.h"

JOS_IR_node_t *create_JOS_IR(const char **content)
{
    return parse_code(content);
}

void destroy_JOS_IR(JOS_IR_node_t *node)
{
    switch (node->type) {
        case JOS_IR_binop:
            destroy_binop(node->value.binop);
            break;
        default:
            break;
    }
}
