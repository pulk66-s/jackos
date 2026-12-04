#ifndef __BOOT_H__
#define __BOOT_H__

#include "types.h"

// Pixel formats, same values as EFI_GRAPHICS_PIXEL_FORMAT
#define FB_FORMAT_RGBX  0
#define FB_FORMAT_BGRX  1

struct framebuffer {
    uint64_t base;      // physical address (identity mapped)
    uint64_t size;      // in bytes
    uint32_t width;
    uint32_t height;
    uint32_t pitch;     // pixels per scan line
    uint32_t format;    // FB_FORMAT_*
};

// Handed over by the bootloader to the kernel entry point (first argument)
struct boot_info {
    struct framebuffer fb;
    void *mmap;                 // EFI_MEMORY_DESCRIPTOR array
    uint64_t mmap_size;         // total size in bytes
    uint64_t mmap_desc_size;    // size of one descriptor
    uint32_t mmap_desc_version;
};

#endif
