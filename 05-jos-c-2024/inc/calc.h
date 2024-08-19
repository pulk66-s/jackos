#ifndef __JL_CALC_H__
#define __JL_CALC_H__

#include "IR.h"

typedef int JOS_calc_result;

JOS_calc_result calc_JOS_IR_node(JOS_IR_node_t *node);
JOS_calc_result calc_JOS_IR_binop(JOS_IR_binop_t *node);

#endif
