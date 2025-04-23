#include "io_port/io.h"

void vga_set_cursor(int x, int y) {
    unsigned short position = y * 80 + x; // 80 caractères par ligne

    // Sélection de l'octet bas de la position
    outb(0x3D4, 0x0F);
    outb(0x3D5, position & 0xFF);
    
    // Sélection de l'octet haut
    outb(0x3D4, 0x0E);
    outb(0x3D5, (position >> 8) & 0xFF);    
}