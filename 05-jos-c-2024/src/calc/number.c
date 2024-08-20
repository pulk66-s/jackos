#include <stdlib.h>
#include <stdio.h>
#include "calc.h"

JOS_calc_result_t calc_JOS_IR_number(JOS_IR_number_t *nb, JOS_calc_env_t *env)
{
    return (JOS_calc_result_t){ .env = env, .err_string = NULL, .res = *nb, .error = false };
}
