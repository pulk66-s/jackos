#include <gdt.h>
#include <lib/mem.h>

static struct gdt_entry gdt[JOS_GDT_SEGMENTS];

static void set_entry(uint8_t index, uint32_t base, uint32_t limit, uint8_t access, uint8_t granularity)
{
    gdt[index].base_low = base & 0xFFFF;
    gdt[index].base_middle = (base >> 16) & 0xFF;
    gdt[index].base_high = (base >> 24) & 0xFF;

    gdt[index].limit_low = limit & 0xFFFF;
    gdt[index].granularity = (limit >> 16) & 0x0F;

    gdt[index].granularity |= granularity & 0xF0;
    gdt[index].access = access;
}

void init_gdt(void)
{
    memset(gdt, 0, sizeof(gdt));
    set_entry(0, 0, 0, 0, 0);   // Null segment
    set_entry(1, 0, 0xFFFFFFFF, 0x9A, 0xCF);   // Code segment
    set_entry(2, 0, 0xFFFFFFFF, 0x92, 0xCF);   // Data segment
    set_entry(3, 0, 0xFFFFFFFF, 0xFA, 0xCF);   // User mode code segment
    set_entry(4, 0, 0xFFFFFFFF, 0xF2, 0xCF);   // User mode data segment

    gdt_load(gdt, sizeof(gdt));
}
