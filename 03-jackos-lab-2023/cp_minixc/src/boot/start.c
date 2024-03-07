#include "include/boot.h"

// /**
//  * @brief       Print a character on the screen to test the boot process
//  * @param   c   The character to print
// */
// static inline void print_char(char c)
// {
//     char *video = (char *)0xb8000;
//     static int i = 0;

//     *(video + i++) = c;
//     *(video + i++) = 0x0F;
// }

void start_boot(void)
{
    for (;;);
}