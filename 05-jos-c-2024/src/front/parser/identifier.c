#include "front/parser.h"
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

static bool is_identifier_first_letter(char c)
{
    return (c >= 'a' && c <= 'z')
        || (c >= 'A' && c <= 'Z')
        || c == '_';
}

static bool is_identifier_letter(char c)
{
    return is_identifier_first_letter(c)
        || (c >= '0' && c <= '9');
}

JOS_IR_identifier_t *get_identifier_string(const char **str)
{
    size_t end_letter = 0;
    JOS_IR_identifier_t *res;

    parse_spaces(str);
    if (!is_identifier_first_letter(**str))
        goto err_end;
    for (; is_identifier_letter((*str)[end_letter]); end_letter++);
    if ((res = malloc(sizeof(JOS_IR_identifier_t))) == NULL)
        goto err_end;
    if ((*res = malloc(sizeof(char) * (end_letter + 1))) == NULL)
        goto err_end_identifier_content;
    memset(*res, 0, sizeof(char) * (end_letter + 1));
    for (size_t i = 0; i < end_letter; i++)
        (*res)[i] = (*str)[i];
    *str += end_letter;
    return res;
err_end_identifier_content:
    free(res);
err_end:
    return NULL;
}

JOS_IR_node_t *parse_identifier(const char **str)
{
    JOS_IR_node_t *node = malloc(sizeof(JOS_IR_node_t));
    JOS_IR_identifier_t *identifier;

    if (!node)
        goto err_end;
    if (!(identifier = get_identifier_string(str)))
        goto err_end_identifier;
    *node = (JOS_IR_node_t) { .type = JOS_IR_identifier, .value.identifier = identifier };
    return node;
err_end_identifier:
    free(node);
err_end:
    return NULL;
}

void destroy_identifier(JOS_IR_identifier_t *identifier)
{
    free(*identifier);
    free(identifier);
}
