#include <stdlib.h>
#include "calc.h"

JOS_calc_result_t calc_JOS_IR_number(JOS_IR_number_t *nb, JOS_calc_env_t *env)
{
    return calc_result(*nb, env);
}

void destroy_JOS_IR_number(JOS_IR_number_t *res)
{
    if (res)
        free(res);
}
