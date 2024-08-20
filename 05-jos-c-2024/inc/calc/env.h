#ifndef __JL_CALC_ENV_H__
#define __JL_CALC_ENV_H__

typedef struct JOS_calc_env_s JOS_calc_env_t;
typedef struct JOS_calc_env_variables_s JOS_calc_env_variables_t;
typedef enum JOS_calc_type_s JOS_calc_type_t;
typedef union JOS_calc_value_s JOS_calc_value_t;

enum JOS_calc_type_s {
    JOS_calc_type_int
};

union JOS_calc_value_s {
    int number;
};

struct JOS_calc_env_variables_s {
    JOS_calc_type_t type;
    JOS_calc_value_t value;
    char *name;
    JOS_calc_env_variables_t *next;
};

struct JOS_calc_env_s {
    JOS_calc_env_variables_t *variables;
};

void add_variable(JOS_calc_env_variables_t **variables, enum JOS_calc_type_s type, union JOS_calc_value_s value, char *name);
JOS_calc_env_variables_t *get_variable(JOS_calc_env_variables_t **variables, char *name);

#endif
