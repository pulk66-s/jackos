#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>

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

int launch_interpreter(void)
{
    bool exit = false;
    const char *input;

    while (!exit) {
        print_prompt();
        input = get_input();
        printf("%s", input);
        if (input[0] == 'q')
            exit = true;
    }
    return 0;
}
