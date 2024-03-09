#ifndef __JL_INC_PIC_H__
#define __JL_INC_PIC_H__

#include <types.h>

/**
 * @brief           Read a byte from the PIC
 * @param   port    The port to read from
 * @return          The byte read
 */
static inline uint8_t pic_read(uint16_t port)
{
    uint8_t ret;
    asm volatile ( "inb %1, %0"
                   : "=a"(ret)
                   : "Nd"(port)
                   : "memory");
    return ret;
}

/**
 * @brief           Write a byte to the PIC
 * @param   port    The port to write to
 * @param   data    The byte to write
*/
static inline void pic_write(uint16_t port, uint8_t data)
{
    asm volatile ( "outb %0, %1" : : "a"(data), "Nd"(port) :"memory");
    /* There's an outb %al, $imm8  encoding, for compile-time constant port numbers that fit in 8b.  (N constraint).
     * Wider immediate constants would be truncated at assemble-time (e.g. "i" constraint).
     * The  outb  %al, %dx  encoding is the only option for all other cases.
     * %1 expands to %dx because  port  is a uint16_t.  %w1 could be used if we had the port number a wider C type */
}

static inline void pic_wait(void)
{
    pic_write(0x80, 0);
}

#endif
