; Param si - pointer to string
print_string:
    pusha
.next_char:
    mov al, [si]           ; load character at [si]
    cmp al, 0              ; check for null terminator
    je .done               ; if zero, end of string
    mov ah, 0x0E           ; teletype output
    int 0x10               ; print character
    inc si                 ; move to next character
    jmp .next_char
.done:
    popa
    ret

print_nl:
    pusha
    mov si, .newline_code
    call print_string
.end:
    popa
    ret
.newline_code:
    db 0x0A, 0x0D, 0  ; Corrected newline sequence

; param si - pointer to bytes
; param dx - number of bytes to print
print_hex:
    pusha
    push si                 ; Save original data pointer

    mov si, .hex_prefix
    call print_string       ; Print "0x" prefix

    pop si                  ; Restore original pointer to data

    mov cx, dx              ; Number of bytes to print
    xor bx, bx              ; Clear BX (unused?)

.print_next_byte:
    mov al, [si]            ; Load the next byte
    shr al, 4               ; Get the high nibble
    call .print_nibble

    mov al, [si]
    and al, 0x0F            ; Get the low nibble
    call .print_nibble

    inc si
    loop .print_next_byte

    popa
    ret

.print_nibble:
    add al, '0'             ; Convertit 0–9 en '0'–'9'
    cmp al, '9'             
    jbe .print_char         ; Si c’est <= '9', c’est bon, on affiche

    add al, 7               ; Sinon on ajoute 7 pour atteindre 'A'–'F'

.print_char:
    call print_char         ; Affiche le caractère
    ret

.hex_prefix:
    db '0x', 0

; param al - character to print
print_char:
    pusha
    mov ah, 0x0E           ; teletype output
    int 0x10               ; print character
    popa
    ret

; param ax - number to print
print_nb:
    pusha
    mov cx, 0          ; Compteur de chiffres
    mov bx, 10         ; Diviseur (base 10)

.convert_loop:
    xor dx, dx         ; Clear DX avant division
    div bx             ; AX / 10 → quotient dans AX, reste dans DX
    push dx            ; Sauver chiffre (0–9)
    inc cx             ; Compter le chiffre
    cmp ax, 0
    jne .convert_loop  ; Répéter tant que quotient ≠ 0

.print_loop:
    pop dx             ; Charger chiffre (0–9)
    add dl, '0'        ; Convertir en ASCII
    mov ah, 0x0E
    mov al, dl
    int 0x10           ; Afficher le caractère
    loop .print_loop

    popa
    ret
