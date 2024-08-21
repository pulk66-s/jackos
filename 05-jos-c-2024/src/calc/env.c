#include <string.h>
#include <stdlib.h>
#include "calc.h"

JOS_calc_env_t *new_env(void)
{
    JOS_calc_env_t *env = malloc(sizeof (JOS_calc_env_t));

    memset(env, 0, sizeof (JOS_calc_env_t));
    return env;
}

JOS_calc_env_t *copy_env(JOS_calc_env_t *env)
{
    JOS_calc_env_t *new = new_env();

    copy_variables(env, &new->variables);
    copy_callables(env, &new->callables);
    return new;
}

void destroy_env(JOS_calc_env_t *env)
{
    destroy_callables(&env->callables);
    destroy_variables(&env->variables);
    free(env);
}
