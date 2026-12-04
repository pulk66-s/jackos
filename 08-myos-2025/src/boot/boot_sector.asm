[org 0x7c00]
section .text
    global _start

_start:
    cli

    mov si, HelloWorld     ; SI will point to the string
    call print_string      ; call the print_string function
    call print_nl
    ; jmp loop

    mov al, 0x10        ; Lire 1 secteur
    mov ch, 0x00        ; Cylindre 0
    mov cl, 0x02        ; Secteur 2
    mov dh, 0x00        ; Tête 0
    xor bx, bx
    mov es, bx
    mov bx, 0x7e00      ; Buffer en 0x0000:0x7e00
    call read_drive_disk
    cmp ah, 0x00        ; Vérifie si l'appel a échoué
    jne .read_disk_error

    mov si, 0x7e00
    mov dx, 16
    call print_hex
    mov ax, [0x7e00]
    call print_nl
    call print_nb
    ; jmp loop ; Just in case
    jmp switch32
    jmp loop ; Just in case

.read_disk_error:
    mov si, ReadDiskError
    call print_string
    call print_nl
    mov al, ah
    mov ah, 0x0
    call print_nb
    jmp loop

loop:
    jmp loop               ; infinite loop

gdt_start:
gdt_null:                               ; Entrée nulle
    dd 0x00000000
    dd 0x00000000

gdt_code:                               ; Code segment (base 0, limit 4GB, exec/read)
    dw 0xFFFF          ; limit (bits 0-15)
    dw 0x0000          ; base (bits 0-15)
    db 0x00            ; base (bits 16-23)
    db 10011010b       ; access: present, ring 0, code, readable
    db 11001111b       ; flags: granularity=4k, 32-bit
    db 0x00            ; base (bits 24-31)

gdt_data:                               ; Data segment (base 0, limit 4GB, read/write)
    dw 0xFFFF
    dw 0x0000
    db 0x00
    db 10010010b
    db 11001111b
    db 0x00

gdt_end:

gdt_descriptor:
    dw gdt_end - gdt_start - 1          ; GDT size (limit)
    dd gdt_start                        ; GDT base address

CODE_SEL equ gdt_code - gdt_start       ; Offset de l’entrée dans GDT (0x08)
DATA_SEL equ gdt_data - gdt_start       ; (0x10)

switch32:
    lgdt [gdt_descriptor]

    ; Activer le bit PE (Protection Enable) dans CR0
    mov eax, cr0
    or eax, 1
    mov cr0, eax

    ; Far jump pour recharger CS avec un sélecteur 32 bits
    jmp CODE_SEL:protected_mode_start

; -------------------------
; Code 32-bit
; -------------------------
[BITS 32]

protected_mode_start:
    mov ax, DATA_SEL
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax
    mov esp, 0x90000
    ; call print_hello
    jmp 0x7e00
    jmp hang

print_hello:
    mov esi, message
    mov edi, 0xB8000       ; Adresse mémoire vidéo
.next_char:
    lodsb                  ; Charge octet pointé par ESI dans AL et avance ESI
    test al, al
    je .done               ; Fin si null byte
    mov ah, 0x0F           ; Attribut : texte blanc sur noir
    stosw                  ; Écrit AX dans [EDI] et avance EDI de 2
    jmp .next_char
.done:
    ret

message db "HELLO", 0

hang:
    jmp hang

[BITS 16]

HelloWorld:
    db 'Hello, World!', 0  ; null-terminated string

ReadDiskError:
    db 'Error Reading From disk', 0

ReadDiskSuccess:
    db 'Disk Read Success', 0

%include 'drivers/bios/string.asm'
%include 'drivers/bios/disk.asm'

times 510-($-$$) db 0
dw 0xAA55
