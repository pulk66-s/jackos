#ifndef __JL_INC_TTY_H__
#define __JL_INC_TTY_H__

#include <display/vga.h>

typedef void (*vga_tty_callback_t)(char *, struct vga_print_info *);

/**
 * @brief   Initialize the VGA TTY
 * @return  0 if the TTY was initialized successfully, -1 otherwise
*/
int vga_tty_init(void);

void vga_launch_tty_command(char *buffer, struct vga_print_info *info);

int vga_tty_init_commands(void);

int vga_tty_add_command(char *command, vga_tty_callback_t callback);

vga_tty_callback_t vga_tty_get_command(char *command);

void vga_clear_command(char *buffer, struct vga_print_info *info);

void vga_ls_command(char *buffer, struct vga_print_info *info);

void update_print_info(size_t printed_size);

void vga_tty_newline(void);

void tty_vga_clear(void);

#endif