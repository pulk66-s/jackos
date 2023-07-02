#include <mem/heap.h>
#include <mem/kheap.h>
#include <types.h>
#include <config.h>

int heap_init(void)
{
    int res = kheap_init();

    if (res < 0)
        return res;
    return OK;
}

bool is_block_free(uint8_t *entry)
{
    return (*entry & HEAP_FLAG_USED) == HEAP_FLAG_FREE;
}

bool is_last_entry(uint8_t *entry)
{
    return (*entry & HEAP_FLAG_LAST) == HEAP_FLAG_LAST;
}

void map_used_entry(uint8_t *entry)
{
    *entry |= HEAP_FLAG_USED;
}

void map_last_entry(uint8_t *entry)
{
    *entry |= HEAP_FLAG_LAST;
}

void *convert_entry_to_addr(size_t entry)
{
    struct heap *heap = kheap_get();
    void *saddr = heap->saddr;

    return saddr + entry * JOS_HEAP_BLOCK_SIZE;
}

void clear_last_entry(uint8_t *entry)
{
    *entry &= ~HEAP_FLAG_LAST;
}
