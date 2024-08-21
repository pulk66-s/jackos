#ifndef __JL_IR_H__
#define __JL_IR_H__

typedef struct JOS_IR_binop_s JOS_IR_binop_t;
typedef struct JOS_IR_node_s JOS_IR_node_t;
typedef struct JOS_IR_function_s JOS_IR_function_t;
typedef struct JOS_IR_variable_decl_s JOS_IR_variable_decl_t;
typedef struct JOS_IR_function_call_s JOS_IR_function_call_t;
typedef JOS_IR_node_t JOS_IR_return_t;
typedef struct JOS_IR_s JOS_IR_t;

typedef char * JOS_IR_type_t;
typedef char * JOS_IR_identifier_t;
typedef int JOS_IR_number_t;
typedef char JOS_IR_char_t;

typedef JOS_IR_node_t *(*JOS_IR_fn)(const char **str);

struct JOS_IR_function_call_s {
    JOS_IR_identifier_t *identifier;
    JOS_IR_node_t **args;
};

struct JOS_IR_variable_decl_s {
    JOS_IR_type_t *type;
    JOS_IR_identifier_t *name;
    JOS_IR_node_t *value;
};

struct JOS_IR_binop_s {
    char *op;
    JOS_IR_node_t *left, *right;
};

struct JOS_IR_function_s {
    JOS_IR_identifier_t *type;
    JOS_IR_type_t *name;
    JOS_IR_variable_decl_t **params;
    JOS_IR_node_t **body;
};

struct JOS_IR_node_s {
    enum JOS_IR_type {
        JOS_IR_number,
        JOS_IR_binop,
        JOS_IR_function,
        JOS_IR_identifier,
        JOS_IR_type,
        JOS_IR_char,
        JOS_IR_variable_decl,
        JOS_IR_return,
        JOS_IR_keyword,
        JOS_IR_function_call
    } type;
    union JOS_IR_NODE {
        JOS_IR_binop_t *binop;
        JOS_IR_function_t *function;
        JOS_IR_number_t *number;
        JOS_IR_identifier_t *identifier;
        JOS_IR_variable_decl_t *variable_decl;
        JOS_IR_type_t *type;
        JOS_IR_char_t *c;
        char *keyword;
        JOS_IR_return_t *ret;
        JOS_IR_function_call_t *function_call;
    } value;
};

struct JOS_IR_s {
    JOS_IR_node_t *node;
};

#endif
