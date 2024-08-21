#include <stdlib.h>
#include "front.h"

void destroy_JOS_IR_node(JOS_IR_node_t *node)
{
    switch (node->type) {
        case JOS_IR_number:
            destroy_number(node->value.number);
            break;
        case JOS_IR_function:
            destroy_function(node->value.function);
            break;
        case JOS_IR_identifier:
            destroy_identifier(node->value.identifier);
            break;
        case JOS_IR_type:
            destroy_type(node->value.type);
            break;
        case JOS_IR_char:
            destroy_char(node->value.c);
            break;
        case JOS_IR_binop:
            destroy_binop(node->value.binop);
            break;
        case JOS_IR_variable_decl:
            destroy_variable_decl(node->value.variable_decl);
            break;
        case JOS_IR_return:
            destroy_return(node->value.ret);
            break;
        case JOS_IR_keyword:
            destroy_keyword(node->value.keyword);
            break;
        case JOS_IR_function_call:
            destroy_function_call(node->value.function_call);
            break;
        default:
            break;
    }
    free(node);
}
