#include <stdio.h>
#include <stdlib.h>
#include "front/parser.h"

static JOS_IR_variable_decl_t **parse_params(const char **str)
{
    JOS_IR_node_t *open_par, *close_par;
    JOS_IR_node_t **params_content;
    JOS_IR_variable_decl_t **decls;
    size_t nb_decls = 0;

    if (!(open_par = parse_open_par(str)))
        goto err_end;
    if (!(params_content = parse_many_loops(str, (JOS_IR_fn[3]){ parse_variable_decl, parse_comma, NULL })))
        goto err_end_params;
    for (; params_content[nb_decls]; nb_decls++);
    nb_decls = nb_decls % 2 == 0 ? nb_decls / 2 : nb_decls / 2 + 1;
    if (!(close_par = parse_close_par(str)))
        goto err_end_close_par;
    if (!(decls = malloc(sizeof(JOS_IR_variable_decl_t *) * (nb_decls + 1))))
        goto err_end_decls;
    decls[nb_decls] = NULL;
    for (size_t i = 0; i < nb_decls; i++)
        decls[i] = params_content[i * 2]->value.variable_decl;
    return decls;
err_end_decls:
    free(close_par);
err_end_close_par:
    for (int i = 0; params_content[i]; i++)
        free(params_content[i]);
    free(params_content);
err_end_params:
    free(open_par);
err_end:
    return NULL;
}

static JOS_IR_node_t **parse_function_body(const char **str)
{
    JOS_IR_node_t *open_bra, *close_bra;
    JOS_IR_node_t **lines;

    parse_spaces(str);
    if (!(open_bra = parse_open_bra(str)))
        goto err_end;
    parse_spaces(str);
    if (!(lines = parse_many(str, parse_function_expr)))
        goto err_body;
    printf("str %s\n", *str);
    if (!(close_bra = parse_close_bra(str)))
        goto err_close_bra;
    free(open_bra);
    free(close_bra);
    return lines;
err_close_bra:
    printf("err_close_bra\n");
    for (int i = 0; lines[i]; i++)
        free(lines[i]);
    free(lines);
err_body:
    printf("err_body\n");
    free(open_bra);
err_end:
    printf("err_end\n");
    return NULL;
}

JOS_IR_node_t *parse_function(const char **str)
{
    JOS_IR_node_t *node = malloc(sizeof(JOS_IR_node_t));
    JOS_IR_node_t **res;
    JOS_IR_function_t *function;

    if (!node)
        goto err_end;
    node->type = JOS_IR_function;
    if ((function = malloc(sizeof(JOS_IR_function_t))) == NULL)
        goto err_end_function;
    res = parse_and(str, (JOS_IR_fn[3]){ parse_type, parse_identifier, NULL });
    if (!res)
        goto err_end_exprs;
    function->type = res[0]->value.type;
    function->name = res[1]->value.identifier;
    if (!(function->params = parse_params(str)))
        goto end_err_params;
    if (!(function->body = parse_function_body(str)))
        goto end_err_body;
    *node = (JOS_IR_node_t) { .type = JOS_IR_function, .value.function = function };
    return node;
end_err_body:
    for (int i = 0; function->params[i]; i++)
        free(function->params[i]);
    free(function->params);
end_err_params:
    for (int i = 0; res[i]; i++)
        free(res[i]);
    free(res);
err_end_exprs:
    free(function);
err_end_function:
    free(node);
err_end:
    return NULL;
}

void destroy_function(JOS_IR_function_t *fn)
{
    free(fn->name);
    for (int i = 0; fn->params[i]; i++) {
        if (fn->params[i])
            free(fn->params[i]);
    }
    free(fn->params);
    free(fn->type);
    free(fn);
}
