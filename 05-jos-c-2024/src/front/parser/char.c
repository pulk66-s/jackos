#include <stdlib.h>
#include "front/parser.h"

static JOS_IR_node_t *create_node(const char **str, char c)
{
    JOS_IR_node_t *node;
    JOS_IR_char_t *content;

    (*str)++;
    if (!(node = malloc(sizeof (JOS_IR_node_t))))
        goto err_end;
    if (!(content = malloc(sizeof (JOS_IR_char_t))))
        goto err_end_content;
    *content = c;
    *node = (JOS_IR_node_t) { .type=JOS_IR_char, .value.c=content };
    return node;
err_end_content:
    free(node);
err_end:
    return NULL;
}

JOS_IR_node_t *parse_open_par(const char **str)
{
    if (**str != '(')
        return NULL;
    return create_node(str, '(');
}

JOS_IR_node_t *parse_close_par(const char **str)
{
    if (**str != ')')
        return NULL;
    return create_node(str, ')');
}

JOS_IR_node_t *parse_open_bra(const char **str)
{
    if (**str != '{')
        return NULL;
    return create_node(str, '{');
}

JOS_IR_node_t *parse_close_bra(const char **str)
{
    if (**str != '}')
        return NULL;
    return create_node(str, '}');
}

JOS_IR_node_t *parse_comma(const char **str)
{
    if (**str != ',')
        return NULL;
    return create_node(str, ',');
}

JOS_IR_node_t *parse_equal(const char **str)
{
    if (**str != '=')
        return NULL;
    return create_node(str, '=');
}

JOS_IR_node_t *parse_semicolon(const char **str)
{
    if (**str != ';')
        return NULL;
    return create_node(str, ';');
}

void destroy_char(JOS_IR_char_t *c)
{
    free(c);
}
