#include <string.h>
#include "calc.h"

JOS_calc_result_t calc_JOS_IR_identifier(JOS_IR_identifier_t *identifier, JOS_calc_env_t *env)
{
    JOS_calc_env_variables_t *var = get_variable(&env->variables, *identifier);

    if (!var)
        return calc_err("variable is not found", env);
    return calc_result(var->value->number, env);
}
