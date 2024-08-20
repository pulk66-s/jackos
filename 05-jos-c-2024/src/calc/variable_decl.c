#include <string.h>
#include <stdlib.h>
#include "IR.h"
#include "calc.h"

JOS_calc_result_t calc_JOS_IR_variable_decl(JOS_IR_variable_decl_t *decl, JOS_calc_env_t *env)
{
    JOS_calc_env_variables_t *var;
    JOS_calc_result_t decl_result;
    JOS_calc_value_t *value = malloc(sizeof(JOS_calc_value_t));

    if ((var = get_variable(&env->variables, *decl->name)))
        return (JOS_calc_result_t){ .env=env, .err_string=strdup("Error, the variable already exists"), .error=true, .res=0 };
    decl_result = calc_JOS_IR_node(decl->value, env);
    if (decl_result.error)
        return decl_result;
    (*value).number = decl_result.res;
    add_variable(&env->variables, get_type(decl->type), value, *decl->name);
    return (JOS_calc_result_t){ .env=env, .err_string=NULL, .error=false, .res=0 };
}
