#ifndef __JL_IR_H__
#define __JL_IR_H__

typedef struct JOS_IR_binop_s JOS_IR_binop_t;
typedef struct JOS_IR_node_s JOS_IR_node_t;

struct JOS_IR_binop_s {
    char *op;
    JOS_IR_node_t *left, *right;
};

struct JOS_IR_node_s {
    enum JOS_IR_type {
        JOS_IR_value
    } type;
    union JOS_IR_NODE {
        JOS_IR_binop_t *binop;
    } node;
};

typedef struct {
    JOS_IR_node_t *node;
} JOS_IR;

#endif
