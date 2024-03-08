#include <tests.h>
#include <display/vga.h>

static void print_result(int nb_errors)
{
    struct vga_print_info success_info = {
        .cursor = { .x = 0, .y = 24 },
        .color = { .fg = VGA_COLOR_GREEN, .bg = VGA_COLOR_BLACK },
    };
    struct vga_print_info error_info = {
        .cursor = { .x = 0, .y = 24 },
        .color = { .fg = VGA_COLOR_RED, .bg = VGA_COLOR_BLACK },
    };

    if (nb_errors == 0) {
        vga_prints("All tests passed", success_info);
    } else {
        vga_printf("%d tests failed", error_info, nb_errors);
    }
}

void launch_tests(void)
{
    int nb_errors = 0;

    nb_errors += launch_fat_tests();
    print_result(nb_errors);
}
