#include <string.h>
#include <stdlib.h>
#include "IR.h"
#include "calc.h"

static JOS_calc_env_variables_t *create_node(
    JOS_calc_type_t type,
    JOS_calc_value_t *value,
    char *name
) {
    JOS_calc_env_variables_t *node = malloc(sizeof (JOS_calc_env_variables_t));

    if (!node)
        return NULL;
    *node = (JOS_calc_env_variables_t){ .name = name, .type = type, .value = value, .next = NULL};
    return node;
}

void add_variable(
    JOS_calc_env_variables_t **variables,
    JOS_calc_type_t type,
    JOS_calc_value_t *value,
    char *name
) {
    JOS_calc_env_variables_t *node = create_node(type, value, name);

    node->next = *variables;
    *variables = node;
}

JOS_calc_env_variables_t *get_variable(JOS_calc_env_variables_t **variables, char *name)
{
    for (JOS_calc_env_variables_t *var = *variables; var; var = var->next) {
        if (strcmp(name, var->name) == 0)
            return var;
    }
    return NULL;
}

bool set_variable(
    JOS_calc_env_variables_t **variables,
    char *name,
    JOS_calc_value_t *value
) {
    JOS_calc_env_variables_t *variable = get_variable(variables, name);

    if (!variable)
        return false;
    variable->value = value;
    return true;
}
