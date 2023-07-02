#include <lib/mem.h>

void memset(void *dst, uint8_t val, size_t size)
{
    uint8_t *dst8 = (uint8_t *)dst;

    for (size_t i = 0; i < size; i++)
        dst8[i] = val;
}
