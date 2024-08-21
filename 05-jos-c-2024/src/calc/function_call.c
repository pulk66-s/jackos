#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "calc.h"

static JOS_calc_result_t calc_body(JOS_calc_env_callable_t *callable, JOS_calc_env_t *env)
{
    for (int i = 0; callable->body[i]; i++) {
        JOS_calc_result_t res = calc_JOS_IR_node(callable->body[i], env);

        if (res.error)
            return res;
        if (res.ret)
            return res;
    }
    return calc_result(0, env);
}

JOS_calc_result_t calc_JOS_IR_function_call(JOS_IR_function_call_t *call, JOS_calc_env_t *env)
{
    JOS_calc_env_callable_t *callable = get_callable(&env->callables, *call->identifier);
    JOS_calc_env_variables_t *params;
    JOS_calc_env_t *function_env = new_env();

    if (!callable)
        return calc_err("Error finding the function", env);
    params = callable->params;
    for (int i = 0; call->args[i]; i++) {
        JOS_calc_result_t arg_res;
        JOS_calc_value_t *value = malloc(sizeof(JOS_calc_value_t));

        if (!params)
            break;
        arg_res = calc_JOS_IR_node(call->args[i], env);
        if (arg_res.error)
            return arg_res;
        value->number = arg_res.res;
        if (!set_variable(&function_env->variables, params->name, value))
            add_variable(&function_env->variables, JOS_calc_type_int, value, params->name);
        params = params->next;
    }
    copy_callables(function_env, &env->callables);
    return calc_body(callable, function_env);
}
