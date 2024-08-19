#include "front.h"
#include "IR.h"

JOS_IR_node_t *create_JOS_IR(const char **content)
{
    return parse_code(content);
}
