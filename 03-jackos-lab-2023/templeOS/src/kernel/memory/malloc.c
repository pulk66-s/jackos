#include <mem/heap.h>
#include <mem/kheap.h>
#include <config.h>

static size_t get_nb_blocks(size_t size)
{
    size_t nb_blocks = size / JOS_HEAP_BLOCK_SIZE;

    if (size % JOS_HEAP_BLOCK_SIZE != 0)
        nb_blocks++;
    return nb_blocks;
}

static int first_fit_block(size_t nb_blocks)
{
    struct heap_table *table = kheap_get_table();
    uint8_t *entries = table->entries;
    bool is_valid_block = false;
    size_t i;

    for (i = 0; i < table->size; i++) {
        if (!is_block_free(entries + i))
            continue;
        is_valid_block = true;
        for (size_t j = i; j < i + nb_blocks; j++) {
            if (!is_block_free(entries + j)) {
                is_valid_block = false;
                break;
            }
        }
        if (is_valid_block) {
            return i;
        }
    }
    return -1;
}

static void map_used_blocks(size_t starting_block, size_t nb_blocks)
{
    struct heap_table *table = kheap_get_table();
    uint8_t *entries = table->entries;

    for (size_t i = starting_block; i < starting_block + nb_blocks; i++) {
        map_used_entry(entries + i);
    }
    map_last_entry(entries + starting_block + nb_blocks - 1);
}

void *malloc(size_t size)
{
    size_t nb_blocks = get_nb_blocks(size);
    int starting_block = 0;

    if (nb_blocks == 0)
        return NULL;
    starting_block = first_fit_block(nb_blocks);
    if (starting_block < 0) {
        return NULL;
    }
    map_used_blocks(starting_block, nb_blocks);
    return convert_entry_to_addr(starting_block);
}