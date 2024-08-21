#include <stdio.h>
#include <stdlib.h>
#include "front.h"

static char *get_op(const char **str)
{
    char *res = NULL;

    switch ((*str)[0]) {
        case '+':
        case '-':
        case '*':
        case '/': {
            res = malloc(sizeof(char) * 2);
            res[0] = (*str)[0];
            res[1] = '\0';
            (*str)++;
            return res;
        }
        default:
            return res;
    }
}

static JOS_IR_node_t *parse_binop_right_value(const char **str)
{
    return parse_or(str, (JOS_IR_fn[3]){ parse_third_expr, parse_value, NULL });
}

JOS_IR_node_t *parse_binop(const char **str)
{
    JOS_IR_node_t *left, *right, *res;
    char *op;

    if (!(left = parse_value(str)))
        goto end_left;
    parse_spaces(str);
    if (!(op = get_op(str)))
        goto end_op;
    if (!(right = parse_binop_right_value(str)))
        goto end_right;

    JOS_IR_binop_t *binop = malloc(sizeof(JOS_IR_binop_t));

    *binop = (JOS_IR_binop_t){ .left = left, .right = right, .op = op };
    res = malloc(sizeof (JOS_IR_node_t));
    res->type = JOS_IR_binop;
    res->value.binop = binop;
    return res;
end_right:
    free(op);
end_op:
    destroy_JOS_IR_node(left);
end_left:
    return NULL;
}

void destroy_binop(JOS_IR_binop_t *binop)
{
    destroy_JOS_IR_node(binop->left);
    destroy_JOS_IR_node(binop->right);
    free(binop->op);
    free(binop);
}
