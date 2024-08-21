#ifndef __JL_CALC_ENV_H__
#define __JL_CALC_ENV_H__

typedef struct JOS_calc_env_s JOS_calc_env_t;
typedef struct JOS_calc_env_variables_s JOS_calc_env_variables_t;
typedef enum JOS_calc_type_s JOS_calc_type_t;
typedef union JOS_calc_value_s JOS_calc_value_t;
typedef struct JOS_calc_env_callable_s JOS_calc_env_callable_t;

enum JOS_calc_type_s {
    JOS_calc_type_int
};

union JOS_calc_value_s {
    int number;
};

struct JOS_calc_env_variables_s {
    JOS_calc_type_t type;
    JOS_calc_value_t *value;
    char *name;
    JOS_calc_env_variables_t *next;
};

struct JOS_calc_env_callable_s {
    char *name;
    JOS_IR_node_t **body;
    JOS_calc_type_t type;
    JOS_calc_env_variables_t *params;
    JOS_calc_env_callable_t *next;
};

struct JOS_calc_env_s {
    JOS_calc_env_variables_t *variables;
    JOS_calc_env_callable_t *callables;
};

void add_variable(JOS_calc_env_variables_t **variables, JOS_calc_type_t type, JOS_calc_value_t *value, char *name);
JOS_calc_env_variables_t *get_variable(JOS_calc_env_variables_t **variables, char *name);
bool set_variable(JOS_calc_env_variables_t **variables, char *name, JOS_calc_value_t *value);
void copy_variables(JOS_calc_env_t *env, JOS_calc_env_variables_t **variables);
JOS_calc_env_variables_t *empty_variables(void);
void print_variables(JOS_calc_env_variables_t **variables);
void destroy_variables(JOS_calc_env_variables_t **variables);

void add_callable(JOS_calc_env_callable_t **callables, char *name, JOS_calc_type_t type, JOS_IR_node_t **body, JOS_calc_env_variables_t *params);
JOS_calc_env_callable_t *get_callable(JOS_calc_env_callable_t **callables, char *name);
void copy_callables(JOS_calc_env_t *env, JOS_calc_env_callable_t **callables);
JOS_calc_env_callable_t *empty_callables(void);
void destroy_callables(JOS_calc_env_callable_t **callables);

JOS_calc_env_t *new_env(void);
JOS_calc_env_t *copy_env(JOS_calc_env_t *env);
void destroy_env(JOS_calc_env_t *env);

#endif
