#include <stdbool.h>
#include <stdlib.h>
#include "front/parser.h"

#define MAX_INT_SIZE    10

JOS_IR_node_t *parse_number(const char **str)
{
    int number = atoi(*str);
    JOS_IR_node_t *node = malloc(sizeof (JOS_IR_node_t));

    if (!node)
        return NULL;
    if ((*str)[0] == '-')
        (*str)++;
    for (; (*str)[0] >= '0' && (*str)[0] <= '9'; (*str)++);
    node->type = JOS_IR_number;
    node->value.number = number;
    return node;
}
