#ifndef __JOS_INC_MEM_HEAP_H__
#define __JOS_INC_MEM_HEAP_H__

#include <mem/kheap.h>

// Heap flags
#define HEAP_FLAG_FREE  0x00
#define HEAP_FLAG_USED  0x01
#define HEAP_FLAG_LAST  0x02

int heap_init(void);

// Useful function
bool is_block_free(uint8_t *entry);
void map_used_entry(uint8_t *entry);
void map_last_entry(uint8_t *entry);
void *convert_entry_to_addr(size_t entry);
bool is_last_entry(uint8_t *entry);
void clear_last_entry(uint8_t *entry);

// Heap functions
void *malloc(size_t size);
void free(void *ptr);

#endif
