#include <tty.h>
#include <display/vga.h>
#include <drivers/keyboard.h>

static uint8_t vga_tty_prompt_size = 3;
static char vga_tty_prompt[] = "$> ";
static char vga_tty_buffer[VGA_WIDTH] = {0};
static struct vga_print_info vga_tty_print_info = {
    .cursor = { .x=0, .y=0 },
    .color = { .bg=VGA_COLOR_BLACK, .fg=VGA_COLOR_WHITE },
};

static void print_prompt(void)
{
    size_t size = vga_printf(vga_tty_prompt, vga_tty_print_info);

    update_print_info(size);
}


void update_print_info(size_t printed_size)
{
    size_t new_x = (vga_tty_print_info.cursor.x + printed_size) % VGA_WIDTH;
    size_t new_y = vga_tty_print_info.cursor.y + (vga_tty_print_info.cursor.x + printed_size) / VGA_WIDTH;

    vga_tty_print_info.cursor.x = new_x;
    vga_tty_print_info.cursor.y = new_y;
}

void vga_tty_newline(void)
{
    vga_tty_print_info.cursor.x = 0;
    vga_tty_print_info.cursor.y++;
}

void tty_vga_clear(void)
{
    vga_clear();
    vga_tty_print_info.cursor.x = 0;
    vga_tty_print_info.cursor.y = 0;
}

static void clear_buffer(void)
{
    for (size_t i = 0; i < VGA_WIDTH; i++) {
        vga_tty_buffer[i] = 0;
    }
}

static void keyboard_callback(char c)
{
    switch (c) {
        case '\n':
            vga_tty_print_info.cursor.x = 0;
            vga_tty_print_info.cursor.y++;
            vga_launch_tty_command(vga_tty_buffer, &vga_tty_print_info);
            clear_buffer();
            print_prompt();
            break;
        case '\b':
            if (vga_tty_print_info.cursor.x > vga_tty_prompt_size) {
                vga_tty_buffer[vga_tty_print_info.cursor.x - vga_tty_prompt_size] = 0;
                vga_tty_print_info.cursor.x--;
                vga_printc(' ', vga_tty_print_info);
            }
            break;
        default:
            vga_tty_buffer[vga_tty_print_info.cursor.x - vga_tty_prompt_size] = c;
            update_print_info(vga_printc(c, vga_tty_print_info));
            if (vga_tty_print_info.cursor.x == 0)
                print_prompt();
            break;
    }
}

/**
 * @brief   Initialize the VGA TTY
 * @return  0 if the TTY was initialized successfully, -1 otherwise
*/
int vga_tty_init(void)
{
    int res = 0;

    if ((res = vga_tty_init_commands()) < 0)
        goto end;
    vga_clear();
    print_prompt();
    if ((res = keyboard_drive_add_callback(keyboard_callback)) < 0)
        goto end;
end:
    return res;
}
