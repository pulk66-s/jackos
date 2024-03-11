#include <gdt.h>
#include <idt.h>
#include <mem/heap.h>
#include <config.h>
#include <tests.h>
#include <display/vga.h>
#include <fs.h>
#include <disk/ata.h>
#include <disk/drive.h>
#include <boot_sector.h>
#include <drivers/keyboard.h>
#include <tty.h>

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
    vga_printf("HEAP INIT OK", default_vga_info );
    init_idt();
    init_keyboard_driver();

    struct disk_drive drive = init_default_disk_drive();
    struct filesystem *fs = fs_init(&drive);

    if (fs == NULL) {
        default_vga_info.cursor.y++;
        vga_prints("FAT32 INIT FAILED", default_vga_info);
        goto end;
    }
    default_vga_info.cursor.y++;
    vga_printf("FAT32 INIT OK", default_vga_info);
    if (vga_tty_init() < 0) {
        default_vga_info.cursor.y++;
        vga_prints("TTY INIT FAILED", default_vga_info);
        goto end;
    }

#if LAUNCH_TESTS == 1
    launch_tests();
#endif

end:
    // Loop forever to prevent the CPU from reading random memory
    for (;;);
}
