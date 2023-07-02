#include <mem/kheap.h>
#include <mem/heap.h>
#include <config.h>

static void map_free_entry(uint8_t *entry)
{
    *entry &= ~HEAP_FLAG_USED;
}

void free(void *ptr)
{
    struct heap *heap = kheap_get();
    struct heap_table *table = heap->table;
    uint8_t *entries = table->entries;
    size_t entry = (ptr - heap->saddr) / JOS_HEAP_BLOCK_SIZE;

    do {
        map_free_entry(entries + entry);
        entry++;
    } while (!is_last_entry(entries + entry));
    clear_last_entry(entries + entry);
}
