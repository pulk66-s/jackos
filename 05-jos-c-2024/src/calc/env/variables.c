#include <string.h>
#include <stdlib.h>
#include "IR.h"
#include "calc.h"

static JOS_calc_env_variables_t *create_node(
    enum JOS_calc_type_s type,
    union JOS_calc_value_s value,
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
    enum JOS_calc_type_s type,
    union JOS_calc_value_s value,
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
