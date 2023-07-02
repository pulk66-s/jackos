/**
 * @file    This file provides functions to manage the PIC
 */

#ifndef __JL_DRIVERS_PIC_H__
#define __JL_DRIVERS_PIC_H__

#include "lib.h"

/**
 * @brief           Read a byte from the PIC
 * @param   port    The port to read from
 * @return          The byte read
 */
static inline uint8_t pic_read(uint16_t port)
{
    uint8_t ret;

    asm volatile("inb %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}

/**
 * @brief           Write a byte to the PIC
 * @param   port    The port to write to
 * @param   data    The byte to write
*/
static inline void pic_write(uint16_t port, uint8_t data)
{
    asm volatile("outb %0, %1" : : "a"(data), "Nd"(port));
}

#endif
