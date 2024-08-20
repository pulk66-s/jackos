#include <stdio.h>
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

static JOS_calc_result_t add(JOS_calc_result_t left, JOS_calc_result_t right, JOS_calc_env_t *env)
{
    return (JOS_calc_result_t){ .env = env, .err_string = NULL, .error = false, .res = left.res + right.res };
}

static JOS_calc_result_t sub(JOS_calc_result_t left, JOS_calc_result_t right, JOS_calc_env_t *env)
{
    return (JOS_calc_result_t){ .env = env, .err_string = NULL, .error = false, .res = left.res - right.res };
}

static JOS_calc_result_t mul(JOS_calc_result_t left, JOS_calc_result_t right, JOS_calc_env_t *env)
{
    return (JOS_calc_result_t){ .env = env, .err_string = NULL, .error = false, .res = left.res * right.res };
}

static JOS_calc_result_t div(JOS_calc_result_t left, JOS_calc_result_t right, JOS_calc_env_t *env)
{
    return (JOS_calc_result_t){ .env = env, .err_string = NULL, .error = false, .res = left.res / right.res };
}

JOS_calc_result_t calc_JOS_IR_binop(JOS_IR_binop_t *binop, JOS_calc_env_t *env)
{
    JOS_calc_result_t left = calc_JOS_IR_node(binop->left, env);
    JOS_calc_result_t right = calc_JOS_IR_node(binop->right, env);
    char *op = binop->op;

    printf("left %d, right %d\n", left.res, right.res);
    if (is_add(op))
        return add(left, right, env);
    if (is_sub(op))
        return sub(left, right, env);
    if (is_mul(op))
        return mul(left, right, env);
    if (is_div(op))
        return div(left, right, env);
    return (JOS_calc_result_t){ .env = env, .err_string = NULL, .error = false, .res = 0 };
}
