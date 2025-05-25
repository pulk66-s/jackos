#include "io_port/io.h"

int keyboard_data_available() {
    return inb(0x64) & 1;
}

unsigned char read_scancode() {
    while (!keyboard_data_available());
    return inb(0x60);
}
