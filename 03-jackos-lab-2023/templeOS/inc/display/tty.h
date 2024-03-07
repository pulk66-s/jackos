#ifndef __JOS_INC_DISPLAY_TTY_H__
#define __JOS_INC_DISPLAY_TTY_H__

#include <display/vga.h>

struct vga_tty {
    struct vga_print_info curr;
    char prompt[5];
};

#endif
