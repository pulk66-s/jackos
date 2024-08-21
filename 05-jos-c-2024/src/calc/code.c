#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "calc.h"

JOS_calc_result_t calc_JOS_IR_node(JOS_IR_node_t *node, JOS_calc_env_t *env)
{
    switch (node->type) {
        case JOS_IR_number:
            return calc_JOS_IR_number(node->value.number, env);
        case JOS_IR_binop:
            return calc_JOS_IR_binop(node->value.binop, env);
        case JOS_IR_variable_decl:
            return calc_JOS_IR_variable_decl(node->value.variable_decl, env);
        case JOS_IR_identifier:
            return calc_JOS_IR_identifier(node->value.identifier, env);
        case JOS_IR_function:
            return calc_JOS_IR_function(node->value.function, env);
        case JOS_IR_return:
            return calc_JOS_IR_return(node->value.expr, env);
        case JOS_IR_function_call:
            return calc_JOS_IR_function_call(node->value.function_call, env);
        default:
            return calc_err("JOS_IR type not found", env);
    }
}
