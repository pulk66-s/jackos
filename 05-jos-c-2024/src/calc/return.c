#include <stdlib.h>
#include "calc.h"

JOS_calc_result_t calc_JOS_IR_return(JOS_IR_node_t *expr, JOS_calc_env_t *env)
{
    JOS_calc_result_t res = calc_JOS_IR_node(expr, env);

    if (res.error)
        return res;
    return (JOS_calc_result_t){ .env=env, .err_string=NULL, .error=false, .res=res.res, .ret=true };
}
