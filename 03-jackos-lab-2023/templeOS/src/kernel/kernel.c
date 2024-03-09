#include <gdt.h>
#include <idt.h>
#include <mem/heap.h>
#include <config.h>
#include <tests.h>
#include <display/vga.h>
#include <fs/fat32.h>
#include <disk/ata.h>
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
    vga_printf("HEAP INIT OK", default_vga_info );
    init_idt();
    init_keyboard_driver();
    // if (fat32_init() < 0) {
    //     // vga_prints("FAT32 INIT FAILED", default_vga_info);
    //     goto end;
    // }
    // // default_vga_info.cursor.y++;
    // vga_printf("FAT32 INIT OK", default_vga_info);

    uint8_t buffer[512], buffer2[512];

    uint64_t lba;
    convert_chs_to_lba(&lba, 0, 0, 2);
    vga_printf("lba address: %x", default_vga_info, lba + 1);
    ata_lba_read_one(buffer, lba);
    buffer[0] = 0xEF;
    ata_lba_write_one(buffer, lba);
    ata_lba_read_one(buffer2, lba);

    default_vga_info.cursor.y++;
    vga_printf("Boot sector first byte: %x", default_vga_info, buffer2[0]);
    default_vga_info.cursor.y++;
    vga_printf("Boot sector first byte: %x", default_vga_info, buffer2[1]);

#if LAUNCH_TESTS == 1
    launch_tests();
#endif

end:
    // Loop forever to prevent the CPU from reading random memory
    for (;;);
}
