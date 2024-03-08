#include <tests.h>
#include <fs/fat32.h>

static int check_fat_header_size(void)
{
    int nb_errors = 0;

    if (sizeof (struct fat_header) != 90) {
        nb_errors += test_error("fat header size is not 90 bytes");
    }
    return nb_errors;
}

int launch_fat_tests(void)
{
    int nb_errors = 0;

    nb_errors += check_fat_header_size();
    return nb_errors;
}
