#include <string.h>
#include <stdlib.h>
#include "IR.h"
#include "calc.h"
#include "front.h"

static JOS_calc_env_callable_t *create_node(
    char *name,
    JOS_calc_type_t type,
    JOS_IR_node_t **body,
    JOS_calc_env_variables_t *params
) {
    JOS_calc_env_callable_t *node = malloc(sizeof (JOS_calc_env_callable_t));

    if (!node)
        return NULL;
    *node = (JOS_calc_env_callable_t){ .type=type, .body=body, .name=strdup(name), .next=NULL, .params=params };
    return node;
}

void add_callable(
    JOS_calc_env_callable_t **callables,
    char *name,
    JOS_calc_type_t type,
    JOS_IR_node_t **body,
    JOS_calc_env_variables_t *params
) {
    JOS_calc_env_callable_t *node = create_node(name, type, body, params);

    node->next = *callables;
    *callables = node;
}

JOS_calc_env_callable_t *get_callable(JOS_calc_env_callable_t **callables, char *name)
{
    for (JOS_calc_env_callable_t *var = *callables; var; var = var->next) {
        if (strcmp(name, var->name) == 0)
            return var;
    }
    return NULL;
}

void copy_callables(JOS_calc_env_t *env, JOS_calc_env_callable_t **callables)
{
    for (JOS_calc_env_callable_t *tmp = *callables; tmp; tmp = tmp->next)
        add_callable(&env->callables, tmp->name, tmp->type, tmp->body, tmp->params);
}

JOS_calc_env_callable_t *empty_callables(void)
{
    return NULL;
}

static void destroy_callable(JOS_calc_env_callable_t *callable)
{
    free(callable->name);
    destroy_variables(&callable->params);
    for (int i = 0; callable->body[i]; i++)
        destroy_JOS_IR_node(callable->body[i]);
    free(callable->body);
}

void destroy_callables(JOS_calc_env_callable_t **callables)
{
    for (JOS_calc_env_callable_t *tmp = *callables, *next; tmp; tmp = next) {
        next = tmp->next;
        destroy_callable(tmp);
        free(tmp);
    }
}
