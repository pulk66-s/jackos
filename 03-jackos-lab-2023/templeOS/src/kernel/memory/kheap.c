#include <mem/kheap.h>
#include <types.h>
#include <config.h>

static struct heap_table kheap_table;
static struct heap kheap;

static int check_config(void)
{
    if (JOS_HEAP_ADDR % JOS_HEAP_BLOCK_SIZE != 0)
        return ERR_CONFIG;
    if (JOS_HEAP_SIZE % JOS_HEAP_BLOCK_SIZE != 0)
        return ERR_CONFIG;
    if (JOS_HEAP_END < JOS_HEAP_ADDR)
        return ERR_CONFIG;
    if (JOS_HEAP_END - JOS_HEAP_ADDR != JOS_HEAP_SIZE)
        return ERR_CONFIG;
    return OK;
}

int kheap_init(void)
{
    int res = check_config();

    if (res < 0)
        return res;
    kheap_table.entries = (uint8_t *)JOS_HEAP_TABLE_ADDR;
    kheap_table.size = JOS_HEAP_NB_BLOCKS;
    kheap.table = &kheap_table;
    kheap.saddr = (void *)JOS_HEAP_ADDR;
    return OK;
}

struct heap_table *kheap_get_table(void)
{
    return kheap.table;
}

struct heap *kheap_get(void)
{
    return &kheap;
}