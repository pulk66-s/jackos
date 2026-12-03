#include <efi/efi.h>
#include <efi/efilib.h>
#include <elf.h>
#include "uefi_fs.h"
#include "uefi_logger.h"
#include "types.h"
#include "config.h"
#include "mem.h"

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

static int load_kernel_in_memory(struct file *kernel_file)
{
    Elf64_Ehdr *ehdr;
    Elf64_Phdr *phdr;
    uint8_t *data = kernel_file->content;
    struct logger logger;
    UINT64 vmin = UINT64_MAX;
    UINT64 vmax = 0;
    UINT64 load_size;
    EFI_PHYSICAL_ADDRESS kernel_base_addr = 0x200000; // 2 MiB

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
        logger.info(L"== Loading segment %d: p_offset=0x%x, p_vaddr=0x%x, p_filesz=0x%x, p_memsz=0x%x",
            i, phdr->p_offset, phdr->p_vaddr, phdr->p_filesz, phdr->p_memsz);
        if (phdr->p_vaddr < vmin)
            vmin = phdr->p_vaddr;
        if (phdr->p_vaddr + phdr->p_memsz > vmax)
            vmax = phdr->p_vaddr + phdr->p_memsz;
    }
    load_size = ALIGN_4096(vmax - vmin);
    logger.info(L"Total memory to allocate for kernel: 0x%x bytes", load_size);
    uefi_call_wrapper(
        gBS->AllocatePages,
        4, // Number of arguments
        AllocateAddress,
        EfiLoaderData,
        pages(size),
        &base_phys
    )
    return EXIT_SUCCESS;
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
    }
    if (fs.read(&fs, &file, 0) == EXIT_SUCCESS) {
        logger.info(L"Read kernel file successfully.");
    } else {
        logger.error(L"Failed to read kernel file.");
    }
    if (load_kernel_in_memory(&file) == EXIT_SUCCESS) {
        logger.info(L"Applied kernel from file successfully.");
    } else {
        logger.error(L"Failed to apply kernel from file.");
    }
    if (fs.close(&fs, &file) == EXIT_SUCCESS) {
        logger.info(L"Closed kernel file successfully.");
    } else {
        logger.error(L"Failed to close kernel file.");
    }
    while (1);
    return EFI_SUCCESS;
}
