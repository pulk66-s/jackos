#include <stdio.h>
#include <stdlib.h>
#include "front/parser.h"

static JOS_IR_node_t *parse_return_value(const char **str)
{
    printf("*str %s\n", *str);
    return parse_or(str, (JOS_IR_fn[3]){ parse_secondary_expr, parse_value, NULL });
}

JOS_IR_node_t *parse_return_expr(const char **str)
{
    JOS_IR_node_t **nodes = parse_and(str, (JOS_IR_fn[3]){ parse_return_keyword, parse_return_value, NULL });
    JOS_IR_node_t *expr, *res;

    if (!nodes)
        goto err_end;
    expr = nodes[1];
    if (!(res = malloc(sizeof (JOS_IR_node_t))))
        goto err_res;
    *res = (JOS_IR_node_t){ .type = JOS_IR_return, .value.expr = expr };
    return res;
err_res:
    for (int i = 0; nodes[i]; i++)
        free(nodes[i]);
    free(nodes);
err_end:
    return NULL;
}
