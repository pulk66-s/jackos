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
    return parse_or(str, (JOS_IR_fn[2]){ parse_binop, NULL });
}
