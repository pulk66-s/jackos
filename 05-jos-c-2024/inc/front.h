#ifndef __JL_FRONT_H__
#define __JL_FRONT_H__

#include "front/parser.h"

JOS_IR_node_t *create_JOS_IR(const char **content);
void destroy_JOS_IR_node(JOS_IR_node_t *node);

#endif
