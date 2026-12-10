[BITS 32]

global _start
global kernel_registers
extern kernel_main

CODE_SEG equ 0x08
DATA_SEG equ 0x10

_start:
    mov ax, DATA_SEG
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax
    mov ebp, 0x00200000
    mov esp, ebp

    ; Enable the A20 line
    in al, 0x92
    or al, 2
    out 0x92, al

    ; Remap both PICs: IRQ 0-7 to 0x20-0x27, IRQ 8-15 to 0x28-0x2F.
    ; The slave must move too, or the disk interrupt (IRQ 14) lands on a
    ; vector that has no IDT entry and raises a general protection fault.
    mov al, 00010001b ; ICW1: start init, ICW4 needed
    out 0x20, al
    out 0xA0, al

    mov al, 0x20 ; ICW2: vector offsets
    out 0x21, al
    mov al, 0x28
    out 0xA1, al

    mov al, 00000100b ; ICW3: slave on IRQ 2
    out 0x21, al
    mov al, 2
    out 0xA1, al

    mov al, 00000001b ; ICW4: 8086 mode
    out 0x21, al
    out 0xA1, al
    ; End remap of the PICs

    call kernel_main

    jmp $

kernel_registers:
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov gs, ax
    mov fs, ax
    ret

times 512-($ - $$) db 0
