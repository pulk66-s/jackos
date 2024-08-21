#include <stdlib.h>
#include "front.h"

static JOS_IR_node_t **parse_function_call_args(const char **str)
{
    return parse_many_loops(str, (JOS_IR_fn[3]){ parse_rvalue_expr, parse_comma, NULL });
}

JOS_IR_node_t *parse_function_call(const char **str)
{
    JOS_IR_function_call_t *function_call;
    JOS_IR_node_t *res;
    JOS_IR_node_t **start_nodes, **args, *end_par;
    size_t nb_args = 0;

    parse_spaces(str);
    start_nodes = parse_and(str, (JOS_IR_fn[3]){ parse_identifier, parse_open_par, NULL });
    if (!start_nodes)
        goto err_end;
    if (!(args = parse_function_call_args(str)))
        goto err_end_args;
    parse_spaces(str);
    if (!(end_par = parse_close_par(str)))
        goto err_end_close_par;
    if (!(res = malloc(sizeof (JOS_IR_node_t))))
        goto end_err_res;
    if (!(function_call = malloc(sizeof (JOS_IR_function_call_t))))
        goto end_err_function_call;
    function_call->identifier = start_nodes[0]->value.identifier;
    for (; args[nb_args]; nb_args++);
    nb_args = nb_args % 2 == 0 ? nb_args / 2 : nb_args / 2 + 1;
    function_call->args = malloc(sizeof (JOS_IR_node_t *) * (nb_args + 1));
    for (size_t i = 0; i < nb_args; i++)
        function_call->args[i] = args[i * 2];
    function_call->args[nb_args] = NULL;
    *res = (JOS_IR_node_t){ .type = JOS_IR_function_call, .value.function_call = function_call };
    destroy_JOS_IR_node(start_nodes[1]);
    free(start_nodes);
    return res;
end_err_function_call:
    free(res);
end_err_res:
    free(end_par);
err_end_close_par:
    for (int i = 0; args[i]; i++)
        free(args[i]);
    free(args);
err_end_args:
    for (int i = 0; start_nodes[i]; i++)
        free(start_nodes[i]);
    free(start_nodes);
err_end:
    return NULL;
}

void destroy_function_call(JOS_IR_function_call_t *call)
{
    if (!call)
        return;
    destroy_identifier(call->identifier);
    for (int i = 0; call->args[i]; i++)
        destroy_JOS_IR_node(call->args[i]);
    free(call->args);
    free(call);
}
