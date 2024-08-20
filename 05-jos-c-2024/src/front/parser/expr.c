#include <stdio.h>
#include <stdlib.h>
#include "front/parser.h"

JOS_IR_node_t *parse_primary_expr(const char **str)
{
    parse_spaces(str);
    return parse_or(str, (JOS_IR_fn[2]){ parse_function, NULL });
}

JOS_IR_node_t *parse_secondary_expr(const char **str)
{
    parse_spaces(str);
    return parse_or(str, (JOS_IR_fn[2]){ parse_variable_decl, NULL });
}

JOS_IR_node_t *parse_third_expr(const char **str)
{
    parse_spaces(str);
    return parse_or(str, (JOS_IR_fn[3]){ parse_function_call, parse_binop, NULL });
}

JOS_IR_node_t *parse_rvalue_expr(const char **str)
{
    parse_spaces(str);
    return parse_or(str, (JOS_IR_fn[3]){ parse_third_expr, parse_value, NULL });
}

static JOS_IR_node_t *parse_function_expr_line_kind(const char **str)
{
    return parse_or(str, (JOS_IR_fn[5]){ parse_return_expr, parse_secondary_expr, parse_third_expr, parse_value, NULL });
}

JOS_IR_node_t *parse_function_expr(const char **str)
{
    printf("parse_function_expr str %s\n", *str);
    JOS_IR_node_t **nodes = parse_and(str, (JOS_IR_fn[3]){ parse_function_expr_line_kind, parse_semicolon, NULL });

    if (!nodes)
        return NULL;
    return nodes[0];
}
