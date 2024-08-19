#include "front/parser.h"

JOS_IR_node_t *parse_code(const char **str)
{
    return parse_number(str);
}
