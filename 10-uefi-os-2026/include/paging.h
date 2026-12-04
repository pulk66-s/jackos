#ifndef __PAGING_H__
#define __PAGING_H__

#include <efi/efi.h>

#define PAGE_SIZE       4096
#define PTE_PRESENT     (1UL << 0)
#define PTE_WRITABLE    (1UL << 1)
#define PTE_ADDR_MASK   0x000FFFFFFFFFF000UL

UINT64 *paging_clone_uefi_pml4(void);
int paging_map(UINT64 *pml4, UINT64 virt, UINT64 phys, UINT64 size);

#endif
