#ifndef __JL_CALC_H__
#define __JL_CALC_H__

#include <stdbool.h>
#include "IR.h"
#include "calc/env.h"

typedef struct JOS_calc_result_s JOS_calc_result_t;

struct JOS_calc_result_s {
    int res;
    JOS_calc_env_t *env;
    bool error;
    bool ret;
    char *err_string;
};

enum JOS_calc_type_s get_type(JOS_IR_type_t *type);

JOS_calc_result_t calc_JOS_IR_node(JOS_IR_node_t *node, JOS_calc_env_t *env);
JOS_calc_result_t calc_JOS_IR_binop(JOS_IR_binop_t *node, JOS_calc_env_t *env);
JOS_calc_result_t calc_JOS_IR_number(JOS_IR_number_t *nb, JOS_calc_env_t *env);
JOS_calc_result_t calc_JOS_IR_identifier(JOS_IR_identifier_t *identifier, JOS_calc_env_t *env);
JOS_calc_result_t calc_JOS_IR_variable_decl(JOS_IR_variable_decl_t *decl, JOS_calc_env_t *env);
JOS_calc_result_t calc_JOS_IR_function(JOS_IR_function_t *decl, JOS_calc_env_t *env);
JOS_calc_result_t calc_JOS_IR_function_call(JOS_IR_function_call_t *call, JOS_calc_env_t *env);
JOS_calc_result_t calc_JOS_IR_return(JOS_IR_node_t *expr, JOS_calc_env_t *env);

JOS_calc_result_t calc_err(char *str, JOS_calc_env_t *env);
JOS_calc_result_t calc_result(int nb, JOS_calc_env_t *env);
JOS_calc_result_t calc_ret(int nb, JOS_calc_env_t *env);

#endif
