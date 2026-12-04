#include <efi/efi.h>
#include <efi/efilib.h>
#include <elf.h>
#include "uefi_fs.h"
#include "uefi_logger.h"
#include "types.h"
#include "config.h"
#include "mem.h"
#include "boot.h"
#include "paging.h"

static int check_elf_header(Elf64_Ehdr *ehdr)
{
    struct logger logger;

    uefi_logger_get(&logger);
    if (
        ehdr->e_ident[EI_MAG0] != ELFMAG0 ||
        ehdr->e_ident[EI_MAG1] != ELFMAG1 ||
        ehdr->e_ident[EI_MAG2] != ELFMAG2 ||
        ehdr->e_ident[EI_MAG3] != ELFMAG3
    ) {
        logger.error(L"Invalid ELF magic number.");
        return 0;
    }
    if (ehdr->e_ident[EI_CLASS] != ELFCLASS64) {
        logger.error(L"Unsupported ELF class. Only 64-bit is supported.");
        return 0;
    }
    if (ehdr->e_type != ET_EXEC) {
        logger.error(L"Unsupported ELF type. Only executable files are supported.");
        return 0;
    }
    if (ehdr->e_machine != EM_X86_64) {
        logger.error(L"Unsupported ELF machine type. Only x86_64 is supported.");
        return 0;
    }
    logger.info(L"ELF header is valid.");
    return 1;
}

struct kernel_image {
    UINT64 entry;       // virtual address of _start
    UINT64 virt_base;   // lowest PT_LOAD virtual address (page aligned)
    UINT64 phys_base;   // where the segments were copied
    UINT64 size;        // page aligned size of the loaded image
};

typedef void (*kernel_entry_t)(struct boot_info *);

static int load_kernel_in_memory(struct file *kernel_file, struct kernel_image *kimg)
{
    Elf64_Ehdr *ehdr;
    Elf64_Phdr *phdr;
    uint8_t *data = kernel_file->content;
    struct logger logger;
    UINT64 vmin = UINT64_MAX;
    UINT64 vmax = 0;
    UINT64 pmin = UINT64_MAX;
    EFI_PHYSICAL_ADDRESS base_phys;
    EFI_STATUS status;

    uefi_logger_get(&logger);
    ehdr = (Elf64_Ehdr *)data;
    if (!check_elf_header(ehdr))
        return EXIT_FAILURE;
    logger.info(L"Loading kernel segments into memory...");
    logger.info(L"phdr_offset: %d", ehdr->e_phoff);
    logger.info(L"phnum: %d", ehdr->e_phnum);
    for (int i = 0; i < ehdr->e_phnum; i++) {
        logger.info(L"== Processing program header %d/%d", i + 1, ehdr->e_phnum);
        phdr = (Elf64_Phdr *)(data + ehdr->e_phoff + i * sizeof(Elf64_Phdr));
        if (phdr->p_type != PT_LOAD)
            continue;
        logger.info(L"== Loading segment %d: p_offset=0x%lx, p_vaddr=0x%lx, p_paddr=0x%lx, p_filesz=0x%lx, p_memsz=0x%lx",
            i, phdr->p_offset, phdr->p_vaddr, phdr->p_paddr, phdr->p_filesz, phdr->p_memsz);
        if (phdr->p_vaddr < vmin)
            vmin = phdr->p_vaddr;
        if (phdr->p_vaddr + phdr->p_memsz > vmax)
            vmax = phdr->p_vaddr + phdr->p_memsz;
        if (phdr->p_paddr < pmin)
            pmin = phdr->p_paddr;
    }
    if (vmax == 0) {
        logger.error(L"No PT_LOAD segment in kernel.");
        return EXIT_FAILURE;
    }
    vmin &= ~0xFFFUL;
    pmin &= ~0xFFFUL;
    kimg->size = ALIGN_4096(vmax - vmin);
    logger.info(L"Total memory to allocate for kernel: 0x%lx bytes", kimg->size);
    // The kernel is linked higher-half (VMA) but asks to be loaded at its
    // LMA: try that physical address first, anywhere else otherwise (the
    // higher-half mapping hides the difference from the kernel).
    base_phys = pmin;
    status = uefi_call_wrapper(
        gBS->AllocatePages,
        4, // Number of arguments
        AllocateAddress,
        EfiLoaderData,
        EFI_SIZE_TO_PAGES(kimg->size),
        &base_phys
    );
    if (EFI_ERROR(status)) {
        logger.warn(L"Cannot allocate at 0x%lx (%r), using any address", pmin, status);
        status = uefi_call_wrapper(
            gBS->AllocatePages,
            4, // Number of arguments
            AllocateAnyPages,
            EfiLoaderData,
            EFI_SIZE_TO_PAGES(kimg->size),
            &base_phys
        );
        if (EFI_ERROR(status)) {
            logger.error(L"Failed to allocate kernel pages: %r", status);
            return EXIT_FAILURE;
        }
    }
    ZeroMem((void *)base_phys, kimg->size);
    for (int i = 0; i < ehdr->e_phnum; i++) {
        phdr = (Elf64_Phdr *)(data + ehdr->e_phoff + i * sizeof(Elf64_Phdr));
        if (phdr->p_type != PT_LOAD)
            continue;
        // p_memsz - p_filesz (.bss) is already zeroed
        CopyMem((void *)(base_phys + (phdr->p_vaddr - vmin)),
            data + phdr->p_offset, phdr->p_filesz);
    }
    kimg->entry = ehdr->e_entry;
    kimg->virt_base = vmin;
    kimg->phys_base = base_phys;
    logger.info(L"Kernel loaded at 0x%lx (virtual 0x%lx), entry 0x%lx",
        kimg->phys_base, kimg->virt_base, kimg->entry);
    return EXIT_SUCCESS;
}

static int get_framebuffer(struct framebuffer *fb)
{
    EFI_GRAPHICS_OUTPUT_PROTOCOL *gop = NULL;
    EFI_STATUS status;
    struct logger logger;

    uefi_logger_get(&logger);
    status = LibLocateProtocol(&GraphicsOutputProtocol, (void **)&gop);
    if (EFI_ERROR(status) || !gop) {
        logger.error(L"No Graphics Output Protocol: %r", status);
        return EXIT_FAILURE;
    }
    fb->base = gop->Mode->FrameBufferBase;
    fb->size = gop->Mode->FrameBufferSize;
    fb->width = gop->Mode->Info->HorizontalResolution;
    fb->height = gop->Mode->Info->VerticalResolution;
    fb->pitch = gop->Mode->Info->PixelsPerScanLine;
    fb->format = gop->Mode->Info->PixelFormat;
    logger.info(L"Framebuffer: 0x%lx %dx%d pitch %d format %d",
        fb->base, fb->width, fb->height, fb->pitch, fb->format);
    if (fb->format != FB_FORMAT_RGBX && fb->format != FB_FORMAT_BGRX) {
        logger.error(L"Unsupported pixel format.");
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}

// Gets the memory map and leaves boot services. No UEFI call (Print
// included) is allowed once this succeeds.
static int exit_boot_services(EFI_HANDLE image, struct boot_info *binfo)
{
    UINTN map_size = 0;
    UINTN map_key;
    UINTN desc_size;
    UINT32 desc_version;
    UINTN buffer_size;
    EFI_STATUS status;

    uefi_call_wrapper(gBS->GetMemoryMap, 5,
        &map_size, NULL, &map_key, &desc_size, &desc_version);
    // Room for the descriptors created by this allocation and by retries
    buffer_size = map_size + 16 * desc_size;
    binfo->mmap = AllocatePool(buffer_size);
    if (!binfo->mmap)
        return EXIT_FAILURE;
    for (int tries = 0; tries < 8; tries++) {
        map_size = buffer_size;
        status = uefi_call_wrapper(gBS->GetMemoryMap, 5,
            &map_size, (EFI_MEMORY_DESCRIPTOR *)binfo->mmap,
            &map_key, &desc_size, &desc_version);
        if (EFI_ERROR(status))
            return EXIT_FAILURE;
        status = uefi_call_wrapper(gBS->ExitBootServices, 2, image, map_key);
        if (status == EFI_SUCCESS) {
            binfo->mmap_size = map_size;
            binfo->mmap_desc_size = desc_size;
            binfo->mmap_desc_version = desc_version;
            return EXIT_SUCCESS;
        }
        // EFI_INVALID_PARAMETER: the map changed, get a fresh key
        if (status != EFI_INVALID_PARAMETER)
            return EXIT_FAILURE;
    }
    return EXIT_FAILURE;
}

EFI_STATUS efi_main(void *image_info, void *image_table)
{
    struct fs fs;
    struct uefi_fs_init fs_init_data = {
        .image_handle = (EFI_HANDLE)image_info,
        .system_table = (EFI_SYSTEM_TABLE *)image_table,
    };
    struct logger logger;
    struct file file;
    struct kernel_image kimg;
    struct boot_info *binfo;
    UINT64 *pml4;

    InitializeLib(image_info, image_table);
    uefi_logger_get(&logger);
    uefi_get_fs((struct uefi_fs *)&fs);
    if (fs.init(&fs, (void *)&fs_init_data) != EXIT_SUCCESS) {
        return EFI_LOAD_ERROR;
    }
    if (fs.list(&fs) == EXIT_SUCCESS) {
        logger.info(L"Listed root directory successfully.");
    } else {
        logger.error(L"Failed to list root directory.");
    }
    if (fs.open(&fs, KERNEL_PATH, &file) == EXIT_SUCCESS) {
        logger.info(L"Opened kernel file successfully.");
    } else {
        logger.error(L"Failed to open kernel file.");
        return EFI_LOAD_ERROR;
    }
    if (fs.read(&fs, &file, 0) == EXIT_SUCCESS) {
        logger.info(L"Read kernel file successfully.");
    } else {
        logger.error(L"Failed to read kernel file.");
        return EFI_LOAD_ERROR;
    }
    if (load_kernel_in_memory(&file, &kimg) == EXIT_SUCCESS) {
        logger.info(L"Applied kernel from file successfully.");
    } else {
        logger.error(L"Failed to apply kernel from file.");
        return EFI_LOAD_ERROR;
    }
    if (fs.close(&fs, &file) == EXIT_SUCCESS) {
        logger.info(L"Closed kernel file successfully.");
    } else {
        logger.error(L"Failed to close kernel file.");
    }
    binfo = AllocateZeroPool(sizeof(*binfo));
    if (!binfo || get_framebuffer(&binfo->fb) != EXIT_SUCCESS)
        return EFI_LOAD_ERROR;
    // Firmware identity mapping in the lower half + kernel in the higher half
    pml4 = paging_clone_uefi_pml4();
    if (!pml4 || paging_map(pml4, kimg.virt_base, kimg.phys_base, kimg.size) != EXIT_SUCCESS) {
        logger.error(L"Failed to set up kernel page tables.");
        return EFI_LOAD_ERROR;
    }
    logger.info(L"Exiting boot services and jumping to the kernel...");
    if (exit_boot_services(fs_init_data.image_handle, binfo) != EXIT_SUCCESS) {
        logger.error(L"ExitBootServices failed.");
        return EFI_LOAD_ERROR;
    }
    __asm__ volatile("cli; mov %0, %%cr3" : : "r"(pml4) : "memory");
    ((kernel_entry_t)kimg.entry)(binfo);
    while (1)
        __asm__ volatile("hlt");
    return EFI_SUCCESS;
}
