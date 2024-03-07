#ifndef __JOS_INC_IDT_H__
#define __JOS_INC_IDT_H__

#include <types.h>

#define NB_IDT_ENTRIES 256

struct idt_entry
{
    uint16_t offset_low;    // Offset bits 0 - 15
    uint16_t gdt_selector;  // Selector thats in our GDT
    uint8_t zero;           // Does nothing, unused set to zero
    uint8_t type_attr;      // Descriptor type and attributes
    uint16_t offset_high;   // Offset bits 16-31
} __attribute__((packed));

struct idt_desc
{
    uint16_t limit; // Size of descriptor table -1
    uint32_t base;  // Base address of the start of the interrupt descriptor table
} __attribute__((packed));

struct interrupt_arguments
{
    uint32_t edi;
    uint32_t esi;
    uint32_t ebp;
    uint32_t reserved;
    uint32_t ebx;
    uint32_t edx;
    uint32_t ecx;
    uint32_t eax;
    uint32_t ip;
    uint32_t cs;
    uint32_t flags;
    uint32_t esp;
    uint32_t ss;
} __attribute__((packed));

typedef void (*idt_callback)(struct interrupt_arguments *args);
typedef void*(*ISR80H_COMMAND)(struct interrupt_arguments* frame);

void init_idt(void);

#endif