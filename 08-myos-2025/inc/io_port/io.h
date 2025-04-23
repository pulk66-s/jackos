#ifndef __APEOS_IO_PORT_H__
#define __APEOS_IO_PORT_H__

unsigned char inb(unsigned short port);
void outb(unsigned short port, unsigned char value);

#endif
