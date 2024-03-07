/**
 * @brief Virtual memory management
 * This file contains the functions and structures used to manage virtual memory.
*/

#ifndef __JOS_INC_MEM_VIRTUAL_H__
#define __JOS_INC_MEM_VIRTUAL_H__

#include <lib/types.h>
#include <mem/mmu.h>

// Types to understand the virtual memory
// Type for directory entries
typedef uint32_t page_directory_entry;

// Type for table entries
typedef uint32_t page_table_entry;

/**
 * @brief   Flags for the page directory and page table entry
*/

// Page directory entry flags
enum Page_Directory_Flag {
    PD_FLAG_PRESENT = 1 << 0,   // 0 if not present in phys memory, 1 if present
    PD_FLAG_READWRITE = 1 << 1, // 0 if read-only, 1 if read-write
    PD_FLAG_USER = 1 << 2       // 0 if supervisor level, 1 if user level
};

// Page table entry flags
enum Page_Table_Flag {
    PT_FLAG_PRESENT = 1 << 0,   // 0 if not present in phys memory, 1 if present
    PT_FLAG_READWRITE = 1 << 1, // 0 if read-only, 1 if read-write
    PT_FLAG_USER = 1 << 2,      // 0 if supervisor level, 1 if user level
};

/**
 * @brief   Initialize the virtual memory
*/
void init_virtual_memory(void);

// Size of a page
#define PAGE_SIZE           4096

// Max number of pages in a page table
#define PAGE_TABLE_SIZE     1024

// Max number of page tables in a page directory
#define PAGE_DIRECTORY_SIZE 1024

// Struct for a page table
// It contains an array of page table entries
// Each page table contains 1024 pages of 4096 bytes
// So a page table is 4MB
struct page_table {
    page_table_entry entries[PAGE_TABLE_SIZE];
};

// Struct for a page directory
// It contains an array of page directory entries
// Each page directory contains 1024 page tables
// So a page directory is 4GB of virtual memory
struct page_directory {
    page_directory_entry entries[PAGE_DIRECTORY_SIZE];
};

// Convert macros

// Convert a virtual address to a page table index
// Max index 1023 = 0x3FF
#define VIR_TO_PTX(addr) (((addr) >> 12) & 0x3FF)

#endif
