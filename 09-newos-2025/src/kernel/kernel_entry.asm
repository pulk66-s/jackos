[bits 32]

extern kmain

global _start
_start:
    ; Call kernel main
    call kmain
    
    ; Hang if kernel returns
.hang:
    hlt
    jmp .hang
