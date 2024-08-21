#include <stdlib.h>
#include "front/parser.h"

JOS_IR_node_t *parse_value(const char **str)
{
    parse_spaces(str);
    return parse_or(str, (JOS_IR_fn[3]){ parse_identifier, parse_number, NULL });
}
