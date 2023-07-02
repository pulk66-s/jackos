#ifndef __JOS_INC_IDT_H__
#define __JOS_INC_IDT_H__

#include <types.h>
#include <idt/irq.h>

/**
 * @brief The size of the IDT in entry (idt_entry_t)
*/
    #define IDT_SIZE 48

/**
 * @brief the GDT segment used by the IDT It's the kernel code segment
 * 0x08 = kernel code segment in GDT
*/
    #define IDT_USED_SEGMENT 0x08

/**
 * @brief This is the structure of an IDT entry.
 * The IDT entry is 8 bytes long. (Protected mode)
 * The IDT contains IDT_SIZE entries.
 * It contains:
 *  - 2 bytes for the callback low bytes address
 *  - 2 bytes for the segment selector
 *  - 1 byte for the zero
 *  - 1 byte for the type
 *  - 2 bytes for the callback high bytes address
*/
typedef struct idt_entry_s {
    uint16_t call_low;
    uint16_t segment;
    uint8_t always_null;
    uint8_t flags;
    uint16_t call_high;
} __attribute__((packed)) idt_entry_t;

/**
 * @brief IDT descriptor, must be describe the IDT,
 * it contains:
 *  - size: the size of the IDT - 1
 *  - idt: the address of the IDT
 * The IDT descriptor is used by the lidt instruction.
*/
typedef struct idt_descriptor_s {
    uint16_t size;
    idt_entry_t *idt;
} __attribute__((packed)) idt_descriptor_t;

/**
 * @brief This is the structure of all the data provides by the STUB.
 * The STUB is a small functions that is called after the interrupts,
 * to make the transition from asm to C.
 * This structure contains all the content pushed in the stack
*/
typedef struct registers_s {
    uint32_t ds;
    uint32_t edi, esi, ebp, useless, ebx, edx, ecx, eax;
    uint32_t interrupt, error;
    uint32_t eip, cs, eflags, esp, ss;
} __attribute__((packed)) registers_t;

/**
 * @brief This is the enum of all the flags of the IDT entries.
 * The flags are used to describe the IDT entry permissions and othe
 * informations.
*/
typedef enum {
    IDT_FLAG_GATE_32BIT_INT     = 0xe,
    IDT_FLAG_RING0              = (0 << 5),
    IDT_FLAG_PRESENT            = 0x80
} IDT_FLAGS;

/**
 * @brief This is a typedef to a function pointer.
 * It will launch the function when an interrupt is called.
*/
typedef void (*handler_t)(registers_t *regs);

/**
 * @brief load the IDT with the descriptor.
 * It's a wrapper of the lidt instruction.
*/
void lidt(void);

/**
 * @brief Create an IDT entry.
 * @param index The index of the IDT entry.
 * @param call The address of the function to call when the interrupt is triggered.
 * @param selector The selector of the segment.
 * @param flags The type and attributes of the entry.
*/
void create_idt_entry(uint8_t index, void *call, uint16_t segment, uint8_t flags);

/**
 * @brief Enable all the interrupts. It's adding the FLAG 0x80
 * to all the IDT entries.
*/
void enable_all_idt_entries(void);

/**
 * @brief Disable all the interrupts. It's removing the FLAG 0x80
 * @param index The index of the IDT entry.
*/
void disable_entry(uint8_t index);

/**
 * @brief Enable the interrupts index. It's adding the FLAG 0x80
 * @param index The index of the IDT entry.
*/
void enable_entry(uint8_t index);

void init_idt();

/**
 * @brief This function returns a pointer to the idt_descriptor 
*/
idt_descriptor_t *get_idt_descriptor();


/**
 * @brief ISR handler, called by all the ISR, it will be used
 * by the call of the isr stub
 * @param regs All the registers passed by the stub
*/
extern void isr_handler(registers_t *regs);

/**
 * @brief IRQ handler, called by all the IRQ, it will be used
 * by the call of the isr stub
 * @param regs All the registers passed by the stub
*/
extern void irq_handler(registers_t *regs);

/**
 * @brief set the callback of an interrupt
 * @param index the interrupt number
 * @param call the callback
*/
void set_idt_callback(uint8_t index, handler_t call);

#endif
