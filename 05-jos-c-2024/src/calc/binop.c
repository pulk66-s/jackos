#include <stdbool.h>
#include "calc.h"

static bool is_add(char *str)
{
    return str[0] == '+' && str[1] == '\0';
}

static bool is_sub(char *str)
{
    return str[0] == '-' && str[1] == '\0';
}

static bool is_mul(char *str)
{
    return str[0] == '*' && str[1] == '\0';
}

static bool is_div(char *str)
{
    return str[0] == '/' && str[1] == '\0';
}

static JOS_calc_result add(JOS_calc_result left, JOS_calc_result right)
{
    return left + right;
}

static JOS_calc_result sub(JOS_calc_result left, JOS_calc_result right)
{
    return left - right;
}

static JOS_calc_result mul(JOS_calc_result left, JOS_calc_result right)
{
    return left * right;
}

static JOS_calc_result div(JOS_calc_result left, JOS_calc_result right)
{
    return left / right;
}

JOS_calc_result calc_JOS_IR_binop(JOS_IR_binop_t *binop)
{
    JOS_calc_result left = calc_JOS_IR_node(binop->left);
    JOS_calc_result right = calc_JOS_IR_node(binop->right);
    char *op = binop->op;

    if (is_add(op))
        return add(left, right);
    if (is_sub(op))
        return sub(left, right);
    if (is_mul(op))
        return mul(left, right);
    if (is_div(op))
        return div(left, right);
    return 0;
}
