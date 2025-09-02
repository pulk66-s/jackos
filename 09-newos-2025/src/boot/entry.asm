[org 0x7c00]
[bits 16]              ; code en 16-bit

start:
    cli
    mov al, 'H'
    mov ah, 0x0E
    int 0x10
    call print_nl
    
    call enable_a20
    call check_a20
    jz a20_off      ; ZF=1 → A20 désactivée
    call setup_stage2
    call switch_32

setup_stage2:
    mov ax, 0x0500
    mov es, ax          ; segment = 0x5000 (destination = 0x0500:0x0000)
    mov ah, 0x02        ; fonction "read sectors"
    mov al, 0x01        ; nombre de secteurs à lire = 1
    mov ch, 0x00        ; cylindre 0
    mov dh, 0x00        ; tête 0
    mov cl, 0x02        ; secteur = 2 (secteur #2, car BIOS compte depuis 1)
    mov dl, 0x80        ; disque = premier disque dur (0x00 pour floppy)
    mov bx, 0x0000      ; offset
    int 0x13
    jc .disk_error       ; si Carry=1 → erreur
    ret
    
.disk_error:
    mov al, 'E'        ; E pour Error
    mov ah, 0x0E
    int 0x10
    jmp hang

; -----------------------------------------------------------
; enable_a20:
;   Essaie d’activer la ligne A20 par plusieurs méthodes :
;     1. Port 0x92 (fast A20)
;     2. Contrôleur clavier 8042
;   Vérifie avec check_a20, boucle tant qu’elle n’est pas active
; -----------------------------------------------------------
enable_a20:
    call check_a20
    jnz .done            ; déjà activée → fini

.try_fast_a20:
    in   al, 0x92
    or   al, 00000010b   ; set bit 1 (A20 enable)
    and  al, 11111101b   ; clear bit 0 (reset)
    out  0x92, al
    call check_a20
    jnz .done

.try_kbc_a20:             ; méthode clavier 8042
    call .wait_input
    mov al, 0xAD          ; disable keyboard
    out 0x64, al

    call .wait_input
    mov al, 0xD0          ; read output port
    out 0x64, al

    call .wait_output
    in   al, 0x60
    push ax               ; sauver le port

    call .wait_input
    mov al, 0xD1          ; write output port
    out 0x64, al

    call .wait_input
    pop ax
    or  al, 00000010b     ; set A20
    out 0x60, al

    call .wait_input
    mov al, 0xAE          ; enable keyboard
    out 0x64, al

    call check_a20
    jnz .done

.loop:                    ; si toujours off → on attend
    call check_a20
    jz .loop

.done:
    ret

; -----------------------------------------------------------
; Attente : buffer d’entrée vide
; -----------------------------------------------------------
.wait_input:
    in   al, 0x64
    test al, 2
    jnz .wait_input
    ret

; -----------------------------------------------------------
; Attente : buffer de sortie plein
; -----------------------------------------------------------
.wait_output:
    in   al, 0x64
    test al, 1
    jz .wait_output
    ret

a20_off:
    mov al, 'A'      ; A20 off
    mov ah, 0x0E
    int 0x10
    jmp hang

; -----------------------------------------------------------
; check_a20:
;   Retourne ZF=0 si A20 activée, ZF=1 si désactivée
; -----------------------------------------------------------
check_a20:
    pushf
    cli

    push ds
    push es
    push si
    push di
    push ax
    push bx
    push dx

    xor ax, ax
    mov ds, ax
    mov si, 0

    mov ax, 0xFFFF
    mov es, ax
    mov di, 0x0010

    mov dl, [ds:si]    ; sauver original bas
    mov dh, [es:di]    ; sauver original haut

    mov byte [ds:si], 0xAA
    mov byte [es:di], 0x55

    mov al, [ds:si]
    mov bl, [es:di]

    mov [ds:si], dl    ; restaurer
    mov [es:di], dh

    cmp al, bl         ; si égaux → wrap → A20 off

    pop dx
    pop bx
    pop ax
    pop di
    pop si
    pop es
    pop ds
    popf
    ret

print_nl:
    mov ah, 0x0E
    mov al, 0x0D    ; Carriage return
    int 0x10
    mov al, 0x0A    ; Line feed
    int 0x10
    ret

; -----------------------------------------------------------
; print_hex16:
;   Affiche un nombre 16-bit en hexadécimal (format: 0x1234)
;   Entrée: DX = valeur à afficher
; -----------------------------------------------------------
print_hex16:
    push ax
    push bx
    push cx
    push dx
    
    ; Afficher "0x"
    mov ah, 0x0E
    mov al, '0'
    int 0x10
    mov al, 'x'
    int 0x10
    
    ; Traiter chaque chiffre hex (4 chiffres pour 16 bits)
    mov cx, 4               ; 4 chiffres hex
    
.next_digit:
    ; Prendre les 4 bits de poids fort de DX
    mov ax, dx
    shr ax, 12              ; décaler de 12 bits pour obtenir les 4 bits de gauche
    and al, 0x0F            ; masquer pour garder seulement 4 bits
    
    ; Convertir en caractère ASCII
    cmp al, 9
    jle .is_digit
    add al, 'A' - 10        ; convertir A-F
    jmp .print_it
.is_digit:
    add al, '0'             ; convertir 0-9
    
.print_it:
    mov ah, 0x0E
    int 0x10
    
    ; Décaler DX vers la gauche de 4 bits pour le prochain chiffre
    shl dx, 4
    
    loop .next_digit
    
    pop dx
    pop cx
    pop bx
    pop ax
    ret

switch_32:
    lgdt [gdt_descriptor]

; Activer le bit PE (Protection Enable) dans CR0
    mov eax, cr0
    or eax, 1
    mov cr0, eax

; Far jump pour recharger CS avec le nouveau segment code
    jmp 0x08:protected_mode_entry   ; 0x08 = sélecteur du code segment (2ème entrée GDT)

[bits 32]              ; à partir d'ici, code en 32-bit
protected_mode_entry:
    mov ax, 0x10       ; 0x10 = sélecteur du data segment (3ème entrée GDT)
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax

    mov esp, 0x90000   ; initialiser la pile, valeur temporaire et arbitraire

    ; Jump to the loaded C code at 0x5000 (segment 0x500, offset 0x0000)
    ; The setup_stage2 function loaded the second sector there
    jmp 0x08:0x5000

    cld
    mov esi, msg                ; ESI -> chaîne
    mov edi, 0xB8000            ; mémoire vidéo texte
.print:
    lodsb                       ; AL = *ESI++, lit un octet
    test al, al
    jz .done
    mov ah, 0x0F                ; attribut: blanc sur noir
    stosw                       ; écrit AX (char+attr) à [EDI], EDI += 2
    jmp .print
.done:
hang:
    hlt
    jmp hang

gdt_start:
    dq 0x0000000000000000       ; [0] Null descriptor (obligatoire)

    dq 0x00CF9A000000FFFF       ; [1] Code segment
                                ; base=0x00000000, limit=0xFFFFF (4 Go)
                                ; Access=0x9A (code segment, exécutable, lecture)
                                ; Flags=0xC (32-bit, granularité 4K)

    dq 0x00CF92000000FFFF       ; [2] Data segment
                                ; base=0x00000000, limit=0xFFFFF (4 Go)
                                ; Access=0x92 (données lecture/écriture)
                                ; Flags=0xC (32-bit, granularité 4K)

gdt_end:

gdt_descriptor:
    dw gdt_end - gdt_start - 1   ; taille de la GDT (longueur -1)
    dd gdt_start                 ; adresse linéaire de la GDT


msg db "Hello from 32-bit Protected Mode!", 0
loaded_msg db "Loaded stage2 data:", 0

times 510-($-$$) db 0 ; Fill the rest of the boot sector with zeros
dw 0xAA55

