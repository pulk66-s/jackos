#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>
#include "front.h"

#define MAX_LINE_SIZE   255

static char *get_input(void)
{
    char *line = malloc(sizeof (char) * MAX_LINE_SIZE);
    size_t read_size;

    if (getline((char **)(&line), &read_size, stdin) < 0) {
        fprintf(stderr, "Error while getting user input: %s\n", strerror(errno));
        return NULL;
    }
    return line;
}

static void print_prompt(void)
{
    printf("> ");
}

static void print_JOS_IR(JOS_IR_node_t *node)
{
    switch (node->type) {
        case JOS_IR_number:
            printf("{ \"number\": %d }", node->value.number);
            break;
        case JOS_IR_binop:
            printf("\"binop\": { \"left\": ");
            print_JOS_IR(node->value.binop->left);
            printf(", \"right\": ");
            print_JOS_IR(node->value.binop->right);
            printf("}\n");
            break;
        default:
            fprintf(stderr, "Unknown JOS_IR type\n");
            break;
    }
}

static void interpretation(const char *str)
{
    JOS_IR_node_t *node = create_JOS_IR(&str);

    if (!node) {
        printf("NOO\n");
        return;
    }
    print_JOS_IR(node);
}

int launch_interpreter(void)
{
    const char *input;

    while (true) {
        print_prompt();
        input = get_input();
        if (input[0] == 'q')
            break;
        interpretation(input);
    }
    return 0;
}
