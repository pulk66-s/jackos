#ifndef __JOS_INC_IO_H__
#define __JOS_INC_IO_H__

#include <types.h>

static inline void outb (uint8_t __value, uint16_t __port)
{
  __asm__ __volatile__ ("outb %b0,%w1": :"a" (__value), "Nd" (__port));
}

#endif
