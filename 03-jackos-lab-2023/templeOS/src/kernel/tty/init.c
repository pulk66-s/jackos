#include <tty.h>
#include <display/vga.h>
#include <drivers/keyboard.h>

static uint8_t vga_tty_prompt_size = 3;
static char vga_tty_prompt[] = "$> ";
static struct vga_print_info vga_tty_print_info = {
    .cursor = { .x=0, .y=0 },
    .color = { .bg=VGA_COLOR_BLACK, .fg=VGA_COLOR_WHITE },
};

static void update_print_info(size_t printed_size);

static void print_prompt(void)
{
    size_t size = vga_printf(vga_tty_prompt, vga_tty_print_info);

    update_print_info(size);
}


static void update_print_info(size_t printed_size)
{
    size_t new_x = (vga_tty_print_info.cursor.x + printed_size) % VGA_WIDTH;
    size_t new_y = vga_tty_print_info.cursor.y + (vga_tty_print_info.cursor.x + printed_size) / VGA_WIDTH;

    vga_tty_print_info.cursor.x = new_x;
    vga_tty_print_info.cursor.y = new_y;
    if (new_x == 0) {
        print_prompt();
    }
}

static void keyboard_callback(char c)
{
    switch (c) {
        case '\n':
            vga_tty_print_info.cursor.x = 0;
            vga_tty_print_info.cursor.y++;
            print_prompt();
            break;
        case '\b':
            if (vga_tty_print_info.cursor.x > vga_tty_prompt_size) {
                vga_tty_print_info.cursor.x--;
                vga_printc(' ', vga_tty_print_info);
            }
            break;
        default:
            update_print_info(vga_printc(c, vga_tty_print_info));
            break;
    }
}

/**
 * @brief   Initialize the VGA TTY
 * @return  0 if the TTY was initialized successfully, -1 otherwise
*/
int vga_tty_init(void)
{
    vga_clear();
    print_prompt();
    return keyboard_drive_add_callback(keyboard_callback);
}
