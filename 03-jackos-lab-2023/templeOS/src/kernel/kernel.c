#include <gdt.h>
#include <idt.h>
#include <mem/heap.h>
#include <config.h>
#include <tests.h>
#include <display/vga.h>
#include <fs/fat32.h>
#include <disk/floppy.h>
#include <boot_sector.h>
#include <drivers/keyboard.h>

#define LAUNCH_TESTS    0

static struct vga_print_info default_vga_info = {
    .cursor = { .x = 0, .y = 0 },
    .color = { .fg = VGA_COLOR_WHITE, .bg = VGA_COLOR_BLACK },
};

void kernel_main(void)
{
    vga_clear();
    init_gdt();
    if (heap_init() < 0) {
        // vga_prints("HEAP INIT FAILED", default_vga_info);
        goto end;
    }
    init_idt();
    init_keyboard_driver();
    // vga_printf("HEAP INIT OK", default_vga_info );
    if (fat32_init() < 0) {
        // vga_prints("FAT32 INIT FAILED", default_vga_info);
        goto end;
    }
    // default_vga_info.cursor.y++;
    vga_printf("FAT32 INIT OK", default_vga_info);

#if LAUNCH_TESTS == 1
    launch_tests();
#endif

end:
    // Loop forever to prevent the CPU from reading random memory
    for (;;);
}
