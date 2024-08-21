#include <stdio.h>
#include <stdlib.h>
#include "calc.h"

JOS_calc_result_t calc_JOS_IR_function(JOS_IR_function_t *decl, JOS_calc_env_t *env)
{
    JOS_calc_env_variables_t *params = NULL;

    for (int i = 0; decl->params[i]; i++)
        add_variable(&params, get_type(decl->params[i]->type), NULL, *decl->params[i]->name);
    printf("add callable\n");
    add_callable(&env->callables, *decl->name, get_type(decl->type), decl->body, params);
    
    return calc_result(0, env);
}
