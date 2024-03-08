ORG 0x7c00
BITS 16

CODE_SEG equ gdt_code - gdt_start
DATA_SEG equ gdt_data - gdt_start

jmp short start
nop

; FAT32 Header
; refer to this link https://www.cs.fsu.edu/~cop4610t/assignments/project3/spec/fatspec.pdf
; 'jmp short start' is the BS_jmpBoot
; BS = related to the boot sector
; BPB = BIOS Parameter Block (for FAT)
BS_OEMName      db 'TempleOS' ; 8
BPB_BytsPerSec  dw 0x200 ; 2
BPB_SecPerClus  db 0x80 ; 1
BPB_RsvdSecCnt  dw 0x20 ; 2
BPB_NumFATs     db 0x02 ; 1
BPB_RootEntCnt  dw 0x00 ; 2
BPB_TotSec16    dw 0x00 ; 2
BPB_Media       db 0xF0 ; 1
BPB_FATSz16     dw 0x00 ; 2
BPB_SecPerTrk   dw 0x00 ; 2
BPB_NumHeads    dw 0x00 ; 2
BPB_HiddSec     dd 0x00 ; 4
BPB_TotSec32    dd 0x1000000 ; 2  ; arbitrary value
BPB_FATSz32     dd 0x80    ; 4 ; idk what this is
BPB_ExtFlags    dw 0x00    ; 2 ; idk what this is
BPB_FSVer       dw 0x00 ; 2
BPB_RootClus    dd 0x02 ; 4
BPB_FSInfo      dw 0x01 ; 2
BPB_BkBootSec   dw 0x06 ; 2
BPB_Reserved    times 12 db 0x00 ; 12
BS_DrvNum       db 0x80 ; 1
BS_Reserved1    db 0x00 ; 1
BS_BootSig      db 0x29 ; 1
BS_VolID        dd 0x12345678 ; 4   ; arbitrary value
BS_VolLab       db 'TEMPLEOS   ' ; 11
BS_FilSysType   db 'FAT32   '  ; 8

start:
    jmp 0:step2

step2:
    cli ; Clear Interrupts
    mov ax, 0x00
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7c00
    sti ; Enables Interrupts

.load_protected:
    cli
    lgdt[gdt_descriptor]
    mov eax, cr0
    or eax, 0x1
    mov cr0, eax
    jmp CODE_SEG:load32
    
; GDT
gdt_start:
gdt_null:
    dd 0x0
    dd 0x0

; offset 0x8
gdt_code:     ; CS SHOULD POINT TO THIS
    dw 0xffff ; Segment limit first 0-15 bits
    dw 0      ; Base first 0-15 bits
    db 0      ; Base 16-23 bits
    db 0x9a   ; Access byte
    db 11001111b ; High 4 bit flags and the low 4 bit flags
    db 0        ; Base 24-31 bits

; offset 0x10
gdt_data:      ; DS, SS, ES, FS, GS
    dw 0xffff ; Segment limit first 0-15 bits
    dw 0      ; Base first 0-15 bits
    db 0      ; Base 16-23 bits
    db 0x92   ; Access byte
    db 11001111b ; High 4 bit flags and the low 4 bit flags
    db 0        ; Base 24-31 bits

gdt_end:

gdt_descriptor:
    dw gdt_end - gdt_start-1
    dd gdt_start
 
 [BITS 32]
 load32:
    mov eax, 1
    mov ecx, 100
    mov edi, 0x0100000
    call ata_lba_read
    jmp CODE_SEG:0x0100000

ata_lba_read:
    mov ebx, eax, ; Backup the LBA
    ; Send the highest 8 bits of the lba to hard disk controller
    shr eax, 24
    or eax, 0xE0 ; Select the  master drive
    mov dx, 0x1F6
    out dx, al
    ; Finished sending the highest 8 bits of the lba

    ; Send the total sectors to read
    mov eax, ecx
    mov dx, 0x1F2
    out dx, al
    ; Finished sending the total sectors to read

    ; Send more bits of the LBA
    mov eax, ebx ; Restore the backup LBA
    mov dx, 0x1F3
    out dx, al
    ; Finished sending more bits of the LBA

    ; Send more bits of the LBA
    mov dx, 0x1F4
    mov eax, ebx ; Restore the backup LBA
    shr eax, 8
    out dx, al
    ; Finished sending more bits of the LBA

    ; Send upper 16 bits of the LBA
    mov dx, 0x1F5
    mov eax, ebx ; Restore the backup LBA
    shr eax, 16
    out dx, al
    ; Finished sending upper 16 bits of the LBA

    mov dx, 0x1f7
    mov al, 0x20
    out dx, al

    ; Read all sectors into memory
.next_sector:
    push ecx

; Checking if we need to read
.try_again:
    mov dx, 0x1f7
    in al, dx
    test al, 8
    jz .try_again

; We need to read 256 words at a time
    mov ecx, 256
    mov dx, 0x1F0
    rep insw
    pop ecx
    loop .next_sector
    ; End of reading sectors into memory
    ret

times 510-($ - $$) db 0
dw 0xAA55

