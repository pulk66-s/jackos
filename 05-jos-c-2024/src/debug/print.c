#include <stdio.h>
#include "IR.h"

void print_JOS_IR(JOS_IR_node_t *node);

static void print_number(JOS_IR_number_t *number)
{
    printf("{ \"number\": %d }", *number);
}

static void print_binop(JOS_IR_binop_t *binop)
{
    printf("{ \"binop\": { \"left\": ");
    print_JOS_IR(binop->left);
    printf(", \"right\": ");
    print_JOS_IR(binop->right);
    printf(", \"op\": \"%s\"", binop->op);
    printf(" } },");
}

static void print_variable_decl(JOS_IR_variable_decl_t *var_decl)
{
    printf("{ \"variable_decl\": { ");
    printf("\"name\": \"%s\", ", *var_decl->name);
    printf("\"type\": \"%s\", ", *var_decl->type);
    printf("\"value\": ");
    if (var_decl->value)
        print_JOS_IR(var_decl->value);
    else
        printf("{}");
    printf(" } }");
}

static void print_function(JOS_IR_function_t *function)
{
    printf("{ \"function\": { ");
    printf("\"name\": \"%s\", ", *function->name);
    printf("\"type\": \"%s\", ", *function->type);
    printf("\"params\": [ ");
    for (int i = 0; function->params[i]; i++) {
        print_variable_decl(function->params[i]);
        if (function->params[i + 1])
            printf(", ");
    }
    printf(" ], ");
    printf("\"body\": [ ");
    for (int i = 0; function->body[i]; i++) {
        print_JOS_IR(function->body[i]);
        if (function->body[i + 1])
            printf(", ");
    }
    printf(" ] } },");

}

static void print_return(JOS_IR_node_t *expr)
{
    printf("{ \"return\": ");
    print_JOS_IR(expr);
    printf(" },");
}

static void print_identifier(JOS_IR_identifier_t *identifier)
{
    printf("{ \"identifier\": \"%s\" }", *identifier);
}

static void print_function_call(JOS_IR_function_call_t *function_call)
{
    printf("{ \"function_call\": \"name\": \"%s\", ", *function_call->identifier);
    printf("\"args\": [ ");
    for (int i = 0; function_call->args[i]; i++)
        print_JOS_IR(function_call->args[i]);
    printf(" ] }");
}

void print_JOS_IR(JOS_IR_node_t *node)
{
    switch (node->type) {
        case JOS_IR_number:
            return print_number(node->value.number);
        case JOS_IR_binop:
            return print_binop(node->value.binop);
        case JOS_IR_function:
            return print_function(node->value.function);
        case JOS_IR_return:
            return print_return(node->value.expr);
        case JOS_IR_variable_decl:
            return print_variable_decl(node->value.variable_decl);
        case JOS_IR_identifier:
            return print_identifier(node->value.identifier);
        case JOS_IR_function_call:
            return print_function_call(node->value.function_call);
        default:
            fprintf(stderr, "Unknown JOS_IR type\n");
            break;
    }
}
