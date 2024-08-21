#include <stdlib.h>
#include "calc.h"

JOS_calc_result_t calc_err(char *str, JOS_calc_env_t *env)
{
    return (JOS_calc_result_t){
        .env=env,
        .err_string=str,
        .error=true,
        .res=0,
        .ret=false
    };
}

JOS_calc_result_t calc_result(int nb, JOS_calc_env_t *env)
{
    return (JOS_calc_result_t){
        .env=env,
        .err_string=NULL,
        .error=false,
        .res=nb,
        .ret=false
    };
}

JOS_calc_result_t calc_ret(int nb, JOS_calc_env_t *env)
{
    return (JOS_calc_result_t){
        .env=env,
        .err_string=NULL,
        .error=false,
        .res=nb,
        .ret=true
    };
}
