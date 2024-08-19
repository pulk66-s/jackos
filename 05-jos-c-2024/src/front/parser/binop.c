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

JOS_IR_node_t *parse_binop(const char **str)
{
    JOS_IR_node_t *left, *right, *res;
    char *op;

    if (!(left = parse_value(str)))
        goto end_left;
    parse_spaces(str);
    if (!(op = get_op(str)))
        goto end_op;
    right = parse_or(str, (JOS_IR_fn[3]){ parse_secondary_expr, parse_value, NULL });
    if (!right)
        goto end_right;

    JOS_IR_binop_t *binop = malloc(sizeof(JOS_IR_binop_t));

    *binop = (JOS_IR_binop_t){ .left = left, .right = right, .op = op };
    res = malloc(sizeof (JOS_IR_node_t));
    res->type = JOS_IR_binop;
    res->value.binop = binop;
    return res;
end_right:
    if (op)
        free(op);
end_op:
    if (left)
        destroy_value(left);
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
