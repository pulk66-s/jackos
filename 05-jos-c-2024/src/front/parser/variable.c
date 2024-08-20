#include <stdio.h>
#include <stdlib.h>
#include "front/parser.h"

JOS_IR_node_t *parse_variable_body(const char **str)
{
    return parse_or(str, (JOS_IR_fn[3]){ parse_secondary_expr, parse_value, NULL });
}

JOS_IR_node_t *parse_variable_decl(const char **str)
{
    JOS_IR_node_t *node = malloc(sizeof (JOS_IR_node_t));
    JOS_IR_node_t **decl_infos, **assign_infos;
    JOS_IR_variable_decl_t *decl;

    if (!node)
        goto err_end;
    decl_infos = parse_and(str, (JOS_IR_fn[3]){ parse_type, parse_identifier, NULL });
    if (!decl_infos)
        goto err_decl_infos;
    parse_spaces(str);
    assign_infos = parse_and(str, (JOS_IR_fn[3]){ parse_equal, parse_variable_body, NULL });
    if (!(decl = malloc(sizeof(JOS_IR_variable_decl_t))))
        goto err_decl;
    *decl = (JOS_IR_variable_decl_t){ .type=decl_infos[0]->value.type, .name=decl_infos[1]->value.identifier };
    *node = (JOS_IR_node_t){ .type=JOS_IR_variable_decl, .value.variable_decl=decl };
    return node;
err_decl:
    printf("err_decl\n");
    for (int i = 0; assign_infos[i]; i++)
        free(assign_infos[i]);
    free(assign_infos);
    printf("err_assign_infos\n");
    for (int i = 0; decl_infos[i]; i++)
        free(decl_infos[i]);
    free(decl_infos);
err_decl_infos:
    printf("err_decl_infos\n");
    free(node);
err_end:
    printf("err_end\n");
    return NULL;
}
