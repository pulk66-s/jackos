#include "front/parser.h"

void parse_spaces(const char **str)
{
    for (; **str == ' ' || **str == '\t' || **str == '\n'; (*str)++);
}
