#include <tty.h>
#include <lib/dict.h>
#include <lib/string.h>

static dict_t *vga_tty_commands = NULL;

int vga_tty_add_command(char *command, vga_tty_callback_t callback)
{
    if (!command || !callback)
        return -1;
    return dict_push(&vga_tty_commands, command, callback);
}

int vga_tty_init_commands(void)
{
    int res = 0;

    if ((res = vga_tty_add_command("clear", vga_clear_command)) < 0)
        goto end;
    if ((res = vga_tty_add_command("ls", vga_ls_command)) < 0)
        goto end;
end:
    return res;
}

static bool vga_tty_cmp(void *a, void *b)
{
    return !strcmp((char *)a, (char *)b);
}

vga_tty_callback_t vga_tty_get_command(char *command)
{
    void *callback = dict_get(&vga_tty_commands, vga_tty_cmp, command);

    if (!callback)
        return NULL;
    return (vga_tty_callback_t)callback;
}
