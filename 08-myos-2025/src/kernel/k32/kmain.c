#include "tty.h"
#include "drivers/ps2.h"
#include "drivers/vga.h"

extern void kmain(void) {
    struct tty tty = {0};

    init_tty(&tty);
    for (;;);
}
