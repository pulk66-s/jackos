#ifndef __JOS_INC_GDT_H__
#define __JOS_INC_GDT_H__

#include <types.h>

#define JOS_GDT_SEGMENTS    6

struct gdt_entry {
    uint16_t limit_low;
    uint16_t base_low;
    uint8_t base_middle;
    uint8_t access;
    uint8_t granularity;
    uint8_t base_high;
} __attribute__((packed));

struct gdt_ptr {
    uint16_t limit;
    uint32_t base;
} __attribute__((packed));

void init_gdt(void);
void gdt_load(struct gdt_entry* gdt, int size);

#endif
