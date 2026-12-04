#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "IR.h"
#include "calc.h"
#include "front.h"

static JOS_calc_env_variables_t *create_node(
    JOS_calc_type_t type,
    JOS_calc_value_t *value,
    char *name
) {
    JOS_calc_env_variables_t *node = malloc(sizeof (JOS_calc_env_variables_t));

    if (!node)
        return NULL;
    *node = (JOS_calc_env_variables_t){ .name = strdup(name), .type = type, .value = value, .next = NULL};
    return node;
}

void add_variable(
    JOS_calc_env_variables_t **variables,
    JOS_calc_type_t type,
    JOS_calc_value_t *value,
    char *name
) {
    JOS_calc_env_variables_t *node = create_node(type, value, name);
    JOS_calc_env_variables_t *tmp = *variables;

    if (!tmp) {
        *variables = node;
        return;
    }
    node->next = NULL;
    for (; tmp->next; tmp = tmp->next);
    tmp->next = node;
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

void copy_variables(JOS_calc_env_t *env, JOS_calc_env_variables_t **variables)
{
    for (JOS_calc_env_variables_t *tmp = *variables; tmp; tmp = tmp->next)
        add_variable(&env->variables, tmp->type, tmp->value, tmp->name);
}

JOS_calc_env_variables_t *empty_variables(void)
{
    return NULL;
}

void print_variable(JOS_calc_env_variables_t *variables)
{
    printf("var name %s\n", variables->name);
}

void print_variables(JOS_calc_env_variables_t **variables)
{
    printf("=== printing variables\n");
    for (JOS_calc_env_variables_t *tmp = *variables; tmp; tmp = tmp->next)
        print_variable(tmp);
}

static void destroy_variable(JOS_calc_env_variables_t *variable)
{
    free(variable->name);
    free(variable->value);
}

void destroy_variables(JOS_calc_env_variables_t **variables)
{
    for (JOS_calc_env_variables_t *tmp = *variables, *next; tmp; tmp = next) {
        next = tmp->next;
        destroy_variable(tmp);
        free(tmp);
    }
}
