#include <stdlib.h>
#include "front.h"

static char *get_op(const char *str)
{
    char *res = NULL;

    switch (str[0]) {
        case '+':
        case '-':
        case '*':
        case '/': {
            res = malloc(sizeof(char) * 2);
            res[0] = str[0];
            res[1] = '\0';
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

    left = parse_value(str);
    op = get_op(*str);
    right = parse_value(str);

    if (left && right && op) {
        JOS_IR_binop_t *binop = malloc(sizeof(JOS_IR_binop_t));

        *binop = (JOS_IR_binop_t){ .left = left, .right = right, .op = op };
        res = malloc(sizeof (JOS_IR_node_t));
        res->type = JOS_IR_binop;
        res->value.binop = binop;
        return res;
    }
    if (left)
        destroy_value(left);
    if (right)
        destroy_value(right);
    if (op)
        free(op);
    return NULL;
}

void destroy_binop(JOS_IR_binop_t *binop)
{
    destroy_JOS_IR_node(binop->left);
    destroy_JOS_IR_node(binop->right);
    free(binop->op);
    free(binop->left);
    free(binop->right);
}
