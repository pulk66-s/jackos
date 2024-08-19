#ifndef __JL_FRONT_PARSER_H__
#define __JL_FRONT_PARSER_H__

#include "IR.h"

JOS_IR_node_t *parse_code(const char **str);
JOS_IR_node_t *parse_number(const char **str);

#endif
