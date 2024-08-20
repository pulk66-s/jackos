#include <stdlib.h>
#include "calc.h"

JOS_calc_result calc_JOS_IR_node(JOS_IR_node_t *node)
{
    switch (node->type) {
        case JOS_IR_number:
            return *node->value.number;
        case JOS_IR_binop:
            return calc_JOS_IR_binop(node->value.binop);
        default:
            return 0;
    }
}
