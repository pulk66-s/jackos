# Read disk sectors using int 13, real mode only
# Args: al      -> The number of sectors to read
# Args: es:bx   -> Buffer Address Pointer
# Args: dl      -> The disk to read from
read_disk:
    mov $0x02, %ah
    mov $0x00, %ch
    mov $0x02, %cl
    mov $0x00, %dh
    int $0x13
    jc 1f
    ret
1:
    mov $error_message, %bx
    call print_string
    ret
error_message:
    .ascii "Error while reading system\n\r"
    .word 0
