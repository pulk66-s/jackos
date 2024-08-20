#ifndef __JL_FRONT_PARSER_H__
#define __JL_FRONT_PARSER_H__

#include "IR.h"
#include <stdbool.h>

JOS_IR_node_t *parse_code(const char **str);

JOS_IR_node_t *parse_number(const char **str);

JOS_IR_node_t *parse_function(const char **str);
void destroy_function(JOS_IR_function_t *fn);

JOS_IR_node_t *parse_function_call(const char **str);

JOS_IR_node_t *parse_binop(const char **str);
void destroy_binop(JOS_IR_binop_t *binop);

JOS_IR_node_t *parse_or(const char **str, JOS_IR_fn *funcs);
JOS_IR_node_t **parse_and(const char **str, JOS_IR_fn *funcs);
JOS_IR_node_t **parse_many(const char **str, JOS_IR_fn func);
JOS_IR_node_t **parse_many_loops(const char **str, JOS_IR_fn *funcs);

JOS_IR_node_t *parse_variable_decl(const char **str);

JOS_IR_node_t *parse_value(const char **str);
void destroy_value(JOS_IR_node_t *node);

JOS_IR_node_t *parse_primary_expr(const char **str);
JOS_IR_node_t *parse_secondary_expr(const char **str);
JOS_IR_node_t *parse_third_expr(const char **str);
JOS_IR_node_t *parse_rvalue_expr(const char **str);
JOS_IR_node_t *parse_function_expr(const char **str);

JOS_IR_node_t *parse_return_expr(const char **str);

void parse_spaces(const char **str);

JOS_IR_identifier_t *get_identifier_string(const char **str);
JOS_IR_node_t *parse_identifier(const char **str);
void destroy_identifier(char *identifier);

JOS_IR_node_t *parse_type(const char **str);
void destroy_type(JOS_IR_type_t *type);

JOS_IR_node_t *parse_open_par(const char **str);
JOS_IR_node_t *parse_close_par(const char **str);

JOS_IR_node_t *parse_open_bra(const char **str);
JOS_IR_node_t *parse_close_bra(const char **str);

JOS_IR_node_t *parse_comma(const char **str);
JOS_IR_node_t *parse_equal(const char **str);
JOS_IR_node_t *parse_semicolon(const char **str);

JOS_IR_node_t *parse_return_keyword(const char **str);

#endif
