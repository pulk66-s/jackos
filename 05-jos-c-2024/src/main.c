#include <stdio.h>
#include <interpreter.h>
#include "files.h"
#include "global.h"

// static int launch_compilation(char *file_path)
// {
//     const char *content = read_file(file_path);

//     if (!content)
//         return 1;
    
// }

// static int launch_compiler(int ac, const char **av)
// {
//     if (ac < 2) {
//         printf("There is no file\n");
//         return 0;
//     }
//     return launch_compilation(av[1]);
// }

int main(int ac, const char **av)
{
    setup_global();
    if (ac > 1 && !freopen(av[1], "r", stdin)) {
        perror(av[1]);
        return 1;
    }
    // return launch_compiler(ac, av);
    return launch_interpreter();
}
