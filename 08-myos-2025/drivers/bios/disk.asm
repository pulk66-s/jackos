; param: CH	Cylinder
; param: CL	Sector
; param: DH	Head
; ES:BX	Buffer Address Pointer (dest)
; return ah: Error code 
read_drive_disk:
    push dx
    mov dl, 0x80
    mov ah, 0x02
    int 0x13
    pop dx
    ret
