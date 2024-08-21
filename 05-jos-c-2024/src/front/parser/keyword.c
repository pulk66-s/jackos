#include <string.h>
#include <stdlib.h>
#include "front/parser.h"

static bool check_keyword(const char **str, const char *keyword)
{
    for (int i = 0; (*str)[i] && keyword[i]; i++) {
        if ((*str)[i] != keyword[i])
            return false;
    }
    return true;
}

static JOS_IR_node_t *parse_keyword(const char **str, const char *keyword)
{
    JOS_IR_node_t *node;
    size_t size = strlen(keyword);

    if (!check_keyword(str, keyword))
        return NULL;
    if (!(node = malloc(sizeof (JOS_IR_node_t))))
        return NULL;
    node->type = JOS_IR_keyword;
    node->value.keyword = malloc(sizeof(char) * (size + 1));
    node->value.keyword[size] = '\0';
    memcpy(node->value.keyword, keyword, size);
    *str += size;
    return node;
}

JOS_IR_node_t *parse_return_keyword(const char **str)
{
    return parse_keyword(str, "return");
}

void destroy_keyword(char *keyword)
{
    if (keyword)
        free(keyword);
}
