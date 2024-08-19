#ifndef __JL_FRONT_PARSER_H__
#define __JL_FRONT_PARSER_H__

#include "IR.h"
#include <stdbool.h>

JOS_IR_node_t *parse_code(const char **str);

JOS_IR_node_t *parse_number(const char **str);

JOS_IR_node_t *parse_binop(const char **str);
void destroy_binop(JOS_IR_binop_t *binop);

JOS_IR_node_t *parse_or(const char **str, JOS_IR_fn *funcs);

JOS_IR_node_t *parse_value(const char **str);
void destroy_value(JOS_IR_node_t *node);

JOS_IR_node_t *parse_secondary_expr(const char **str);

void parse_spaces(const char **str);

#endif
