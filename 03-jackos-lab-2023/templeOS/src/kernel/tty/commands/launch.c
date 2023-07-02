#include <tty.h>
#include <mem/heap.h>

static size_t get_command_size(char *buffer)
{
    size_t size = 0;

    while (*buffer && (*buffer != ' ' || *buffer != '\n')) {
        buffer++;
        size++;
    }
    return size;
}

static char *get_command(char *buffer)
{
    size_t size = get_command_size(buffer);
    char *command = (char *)malloc(size + 1);

    if (!command)
        return NULL;
    for (size_t i = 0; i < size; i++)
        command[i] = buffer[i];
    command[size] = '\0';
    return command;
}

static void command_not_found(struct vga_print_info *info)
{
    update_print_info(vga_printf("Command not found", *info, 18));
    vga_tty_newline();
}

void vga_launch_tty_command(char *buffer, struct vga_print_info *info)
{
    if (!buffer || buffer[0] == '\0')
        return;

    char *command = get_command(buffer);

    if (!command)
        return;

    vga_tty_callback_t callback = vga_tty_get_command(command);

    if (!callback) {
        command_not_found(info);
        return;
    }
    callback(buffer, info);
}
