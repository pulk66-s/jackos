#include <efi/efi.h>
#include <efi/efilib.h>
#include "paging.h"
#include "types.h"

static UINT64 *alloc_table(void)
{
    EFI_PHYSICAL_ADDRESS addr = 0;
    EFI_STATUS status;

    status = uefi_call_wrapper(
        gBS->AllocatePages,
        4, // Number of args
        AllocateAnyPages,
        EfiLoaderData,
        1,
        &addr
    );
    if (EFI_ERROR(status))
        return NULL;
    ZeroMem((void *)addr, PAGE_SIZE);
    return (UINT64 *)addr;
}

// Returns the table pointed by table[index], allocating it if needed
static UINT64 *next_table(UINT64 *table, UINT64 index)
{
    UINT64 *next;

    if (table[index] & PTE_PRESENT)
        return (UINT64 *)(table[index] & PTE_ADDR_MASK);
    next = alloc_table();
    if (!next)
        return NULL;
    table[index] = (UINT64)next | PTE_PRESENT | PTE_WRITABLE;
    return next;
}

// Copies the PML4 set up by the firmware (which identity maps the
// physical memory) and drops its upper half, that will hold the kernel.
UINT64 *paging_clone_uefi_pml4(void)
{
    UINT64 cr3;
    UINT64 *pml4;

    __asm__ volatile("mov %%cr3, %0" : "=r"(cr3));
    pml4 = alloc_table();
    if (!pml4)
        return NULL;
    CopyMem(pml4, (void *)(cr3 & PTE_ADDR_MASK), 256 * sizeof(UINT64));
    return pml4;
}

// Maps [virt, virt + size) to [phys, phys + size) with 4 KiB pages
int paging_map(UINT64 *pml4, UINT64 virt, UINT64 phys, UINT64 size)
{
    UINT64 *pdpt;
    UINT64 *pd;
    UINT64 *pt;

    for (UINT64 off = 0; off < size; off += PAGE_SIZE) {
        UINT64 va = virt + off;

        pdpt = next_table(pml4, (va >> 39) & 0x1FF);
        if (!pdpt)
            return EXIT_FAILURE;
        pd = next_table(pdpt, (va >> 30) & 0x1FF);
        if (!pd)
            return EXIT_FAILURE;
        pt = next_table(pd, (va >> 21) & 0x1FF);
        if (!pt)
            return EXIT_FAILURE;
        pt[(va >> 12) & 0x1FF] = ((phys + off) & PTE_ADDR_MASK)
            | PTE_PRESENT | PTE_WRITABLE;
    }
    return EXIT_SUCCESS;
}
