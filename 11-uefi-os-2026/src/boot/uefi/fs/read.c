#include "uefi_logger.h"
#include "uefi_fs.h"

int uefi_fs_read_file(struct uefi_fs *fs, struct uefi_file *file, size_t req_size)
{
    UINTN file_size = 0;
    struct logger logger;

    uefi_logger_get(&logger);
    logger.info(L"Reading file: %s", file->path);
    fs->size_of(fs, file, &file_size);
    if (req_size > file_size || req_size == 0)
        req_size = file_size;
    logger.info(L"File size: %d bytes, reading %d bytes", file_size, req_size);
    file->content = AllocateZeroPool(req_size);
    if (!file->content)
        return EXIT_FAILURE;
    uefi_call_wrapper(
        file->protocol->Read,
        3, // Number of args
        file->protocol,
        &req_size,
        file->content
    );
    logger.info(L"Read %d bytes from file successfully.", req_size);
    logger.info(L"First 4 bytes: 0x%x 0x%x 0x%x 0x%x",
        file->content[0],
        file->content[1],
        file->content[2],
        file->content[3]
    );
    return EXIT_SUCCESS;
}
