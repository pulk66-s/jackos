#include <string.h>
#include "IR.h"
#include "calc.h"

static enum JOS_calc_type_s get_type(JOS_IR_type_t *type)
{
    if (strcmp(*type, "int") == 0)
        return JOS_calc_type_int;
    return JOS_calc_type_int;
}

JOS_calc_result_t calc_JOS_IR_variable_decl(JOS_IR_variable_decl_t *decl, JOS_calc_env_t *env)
{
    JOS_calc_env_variables_t *var;
    JOS_calc_result_t decl_result;

    if ((var = get_variable(&env->variables, *decl->name)))
        return (JOS_calc_result_t){ .env=env, .err_string=strdup("Error, the variable already exists"), .error=true, .res=0 };
    decl_result = calc_JOS_IR_node(decl->value, env);
    if (decl_result.error)
        return decl_result;
    add_variable(&env->variables, get_type(decl->type), (union JOS_calc_value_s){ .number = decl_result.res }, *decl->name);
    return (JOS_calc_result_t){ .env=env, .err_string=NULL, .error=false, .res=0 };
}
