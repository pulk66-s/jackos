#include <idt.h>
#include <lib/mem.h>
#include <io.h>

struct idt_entry idt_entries[NB_IDT_ENTRIES];
struct idt_desc idt_descriptor;

extern void* interrupt_pointer_table[NB_IDT_ENTRIES];
static idt_callback interrupt_callbacks[NB_IDT_ENTRIES];
static ISR80H_COMMAND isr80h_commands[1024];

extern void idt_load(struct idt_desc* ptr);

void no_interrupt_handler()
{
    outb(0x20, 0x20);
}

void interrupt_handler(int interrupt, struct interrupt_arguments* frame)
{
    if (interrupt_callbacks[interrupt] != 0) {
        interrupt_callbacks[interrupt](frame);
    }
    outb(0x20, 0x20);
}

void set_idt_entry(void *ptr)
{
    struct idt_entry *entry = (struct idt_entry *)ptr;

    entry->offset_low = (uint16_t)(
        (uint32_t)interrupt_pointer_table[entry->offset_low] & 0xFFFF
    );
    entry->offset_high = (uint16_t)(
        ((uint32_t)interrupt_pointer_table[entry->offset_low] >> 16) & 0xFFFF
    );
    entry->gdt_selector = 0x08;
    entry->zero = 0;
    entry->type_attr = 0x8E;
}

void init_idt(void)
{
    memset(idt_entries, 0, sizeof(idt_entries));
    idt_descriptor.limit = sizeof(idt_entries) - 1;
    idt_descriptor.base = (uint32_t)idt_entries;
    for (int i = 0; i < NB_IDT_ENTRIES; i++) {
        set_idt_entry(&idt_entries[i]);
    }
    idt_load(&idt_descriptor);
}

void* isr80h_handle_command(int command, struct interrupt_arguments* frame)
{
    void* result = 0;

    if(command < 0 || command >= 1024)
    {
        // Invalid command
        return 0;
    }

    ISR80H_COMMAND command_func = isr80h_commands[command];
    if (!command_func)
    {
        return 0;
    }

    result = command_func(frame);
    return result;
}

void *isr80h_handler(int command, struct interrupt_arguments* frame)
{
    return isr80h_handle_command(command, frame);
}
