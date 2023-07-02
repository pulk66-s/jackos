#ifndef __JOS_INC_LIB_MEM_H__
#define __JOS_INC_LIB_MEM_H__

#include <types.h>

void memset(void *dst, uint8_t val, size_t size);
void memcpy(void *dst, const void *src, size_t size);

#endif
