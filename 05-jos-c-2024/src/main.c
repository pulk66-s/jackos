#include <stdio.h>
#include "files.h"

int main(int ac, const char **av)
{
    if (ac < 2) {
        printf("There is no file\n");
        return 0;
    }
    printf("Hello World\n");
    read_file(av[1]);
    return 0;
}
