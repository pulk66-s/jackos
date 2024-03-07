#ifndef __JOS_INC_MEM_KHEAP_H__
#define __JOS_INC_MEM_KHEAP_H__

#include <types.h>

struct heap_table {
    uint8_t *entries;
    uint32_t size;
};

struct heap {
    struct heap_table *table;
    void *saddr;
};

int kheap_init(void);
struct heap_table *kheap_get_table(void);
struct heap *kheap_get(void);

#endif
