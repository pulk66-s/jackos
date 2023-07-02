#include <mem.h>
#include <mem/physical.h>

static struct page_directory *kernel_directory = 0;

static inline void set_dir_flag(page_directory_entry *dir, enum Page_Directory_Flag flag) {
    *dir |= flag;
}

static inline void clear_dir_flag(page_directory_entry *dir, enum Page_Directory_Flag flag) {
    *dir &= ~flag;
}

static inline void set_table_flag(page_table_entry *table, enum Page_Table_Flag flag) {
    *table |= flag;
}

static inline void clear_table_flag(page_table_entry *table, enum Page_Table_Flag flag) {
    *table &= ~flag;
}

static inline void set_table_addr(page_table_entry *table, void *addr) {
    *table = (*table & ~0x7FFFF000) | (uint32_t)addr;
}

static inline void set_dir_addr(page_directory_entry *dir, void *addr) {
    *dir = (*dir & ~0x7FFFF000) | (uint32_t)addr;
}

static void set_page_directory(struct page_directory *dir)
{
    kernel_directory = dir;

    __asm__ __volatile__ ("movl %%EAX, %%CR3" : : "a"(kernel_directory) );
}

/**
 * @brief   Initialize the virtual memory
*/
void init_virtual_memory(void)
{
    struct page_directory *kernel_directory = alloc_physical_block(sizeof(struct page_directory));

    memset(kernel_directory, 0, sizeof(struct page_directory));
    for (size_t i = 0; i < PAGE_DIRECTORY_SIZE; i++) {
        set_dir_flag(&kernel_directory->entries[i], PD_FLAG_READWRITE);
    }

    // Allocates first 0-4MB of memory
    struct page_table *page = alloc_physical_block(sizeof(struct page_table));

    memset(page, 0, sizeof(struct page_table));
    for (
        size_t i = 0, frame = 0, virt = 0;
        i < PAGE_TABLE_SIZE;
        i++, frame += PAGE_SIZE, virt += PAGE_SIZE
    ) {
        page_table_entry page = 0;

        set_table_flag(&page, PT_FLAG_PRESENT);
        set_table_flag(&page, PT_FLAG_READWRITE);
        set_table_addr(&page, (void *)frame);
        kernel_directory->entries[i] = page;
    }

    page_directory_entry *dir = &kernel_directory->entries[0];

    set_dir_flag(dir, PD_FLAG_PRESENT);
    set_dir_flag(dir, PD_FLAG_READWRITE);
    set_dir_addr(dir, page);

    set_page_directory(kernel_directory);
    __asm__ __volatile__ ("movl %CR0, %EAX; orl $0x80000001, %EAX; movl %EAX, %CR0");
}
