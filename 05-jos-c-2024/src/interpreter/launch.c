#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>
#include <unistd.h>
#include "front.h"
#include "calc.h"
#include "debug.h"
#include "global.h"

#define MAX_LINE_SIZE   255

static char *get_input(void)
{
    char *line = NULL;
    size_t read_size = 0;

    errno = 0;
    if (getline(&line, &read_size, stdin) < 0) {
        if (errno)
            fprintf(stderr, "Error while getting user input: %s\n", strerror(errno));
        free(line);
        return NULL;
    }
    return line;
}

static void print_prompt(void)
{
    if (isatty(STDIN_FILENO)) {
        printf("> ");
        fflush(stdout);
    }
}

static void interpretation(const char *str, JOS_calc_env_t *env)
{
    JOS_IR_node_t *node = create_JOS_IR(&str);
    JOS_calc_result_t res;

    if (!node) {
        printf("NOO\n");
        return;
    }
    if (is_debug()) {
        printf("{ \"debug_JOS_IR\": \n");
        print_JOS_IR(node);
        printf("\n}\n");
    }
    res = calc_JOS_IR_node(node, env);
    if (res.error)
        fprintf(stderr, "err: %s\n", res.err_string);
    else
        printf("%d\n", res.res);
    destroy_JOS_IR_node(node);
}

int launch_interpreter(void)
{
    char *input;
    JOS_calc_env_t *env = malloc(sizeof(JOS_calc_env_t));

    memset(env, 0, sizeof(JOS_calc_env_t));
    while (true) {
        print_prompt();
        input = get_input();
        if (!input)
            break;
        if (input[0] == 'q') {
            free(input);
            break;
        }
        interpretation(input, env);
        free(input);
    }
    destroy_env(env);
    return 0;
}
