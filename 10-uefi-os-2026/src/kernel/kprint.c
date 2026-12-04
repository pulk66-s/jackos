#include "kernel.h"

static inline void outb(uint16_t port, uint8_t value)
{
    __asm__ volatile("outb %0, %1" : : "a"(value), "Nd"(port));
}

static inline uint8_t inb(uint16_t port)
{
    uint8_t value;

    __asm__ volatile("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}

// 115200 baud, 8N1, FIFO enabled
void serial_init(void)
{
    outb(COM1 + 1, 0x00);   // no interrupts
    outb(COM1 + 3, 0x80);   // DLAB on
    outb(COM1 + 0, 0x01);   // divisor 1 (low byte)
    outb(COM1 + 1, 0x00);   // divisor 1 (high byte)
    outb(COM1 + 3, 0x03);   // 8 bits, no parity, 1 stop bit
    outb(COM1 + 2, 0xC7);   // FIFO
    outb(COM1 + 4, 0x03);   // DTR + RTS
}

void serial_putc(char c)
{
    while (!(inb(COM1 + 5) & 0x20))
        ;
    outb(COM1, c);
}

void serial_puts(const char *str)
{
    while (*str)
        serial_putc(*str++);
}

void serial_putnbr(uint64_t nb)
{
    if (nb >= 10)
        serial_putnbr(nb / 10);
    serial_putc('0' + nb % 10);
}
