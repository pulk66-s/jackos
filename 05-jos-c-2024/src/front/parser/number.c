#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "front/parser.h"

#define MAX_INT_SIZE    10

static JOS_IR_number_t *get_number(const char **str)
{
    JOS_IR_number_t *res = malloc(sizeof(JOS_IR_number_t));

    if (!res)
        return NULL;
    *res = atoi(*str);
    return res;
}

JOS_IR_node_t *parse_number(const char **str)
{
    JOS_IR_node_t *node = malloc(sizeof (JOS_IR_node_t));

    if (!node)
        return NULL;
    node->type = JOS_IR_number;
    if ((node->value.number = get_number(str)) == NULL) {
        free(node);
        return NULL;
    }
    if ((*str)[0] == '-')
        (*str)++;
    for (; (*str)[0] >= '0' && (*str)[0] <= '9'; (*str)++);
    return node;
}

void destroy_number(JOS_IR_number_t *nb)
{
    free(nb);
}