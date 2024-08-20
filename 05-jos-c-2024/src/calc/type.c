#include <string.h>
#include "calc.h"

enum JOS_calc_type_s get_type(JOS_IR_type_t *type)
{
    if (strcmp(*type, "int") == 0)
        return JOS_calc_type_int;
    return JOS_calc_type_int;
}
