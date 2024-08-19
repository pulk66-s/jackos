#include <stdlib.h>
#include "front/parser.h"

JOS_IR_node_t *parse_code(const char **str)
{
    return parse_or(str, (JOS_IR_fn[3]){ parse_secondary_expr, parse_value, NULL });
}
