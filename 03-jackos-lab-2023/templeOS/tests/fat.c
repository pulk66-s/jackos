#include <lib/string.h>
#include <tests.h>
#include <fs/fat32.h>
#include <boot_sector.h>
#include <display/vga.h>

static int check_fat_header_size(struct fat32_header header)
{
    int nb_errors = 0;

    if (sizeof (header) != 90) {
        nb_errors += test_error("fat header size is not 90 bytes");
    }
    return nb_errors;
}

static int check_oem_name(uint8_t *oem_name)
{
    int nb_errors = 0;

    if (
        oem_name[0] != 0x54 || oem_name[1] != 0x65 || oem_name[2] != 0x6d
        || oem_name[3] != 0x70 || oem_name[4] != 0x6c || oem_name[5] != 0x65
        || oem_name[6] != 0x4f || oem_name[7] != 0x53
    ) {
        nb_errors += test_error("fat header oem name is not TEMPLEOS");
    }
    return nb_errors;
}

static int check_vol_lab(uint8_t *vol_lab)
{
    int nb_errors = 0;

    if (
        vol_lab[0] != 0x54 || vol_lab[1] != 0x45 || vol_lab[2] != 0x4d
        || vol_lab[3] != 0x50 || vol_lab[4] != 0x4c || vol_lab[5] != 0x45
        || vol_lab[6] != 0x4f || vol_lab[7] != 0x53 || vol_lab[8] != 0x20
        || vol_lab[9] != 0x20 || vol_lab[10] != 0x20
    ) {
        nb_errors += test_error("fat header volume label is not TEMPLEOS");
    }
    return nb_errors;
}

static int check_file_sys_type(uint8_t *file_sys_type)
{
    int nb_errors = 0;

    if (
        file_sys_type[0] != 0x46 || file_sys_type[1] != 0x41 || file_sys_type[2] != 0x54
        || file_sys_type[3] != 0x33 || file_sys_type[4] != 0x32 || file_sys_type[5] != 0x20
        || file_sys_type[6] != 0x20 || file_sys_type[7] != 0x20
    ) {
        nb_errors += test_error("fat header file system type is not FAT32");
    }
    return nb_errors;
}

static int check_fat_content(struct fat32_header header)
{
    int nb_errors = 0;

    nb_errors += check_oem_name(header.bs_oem_name);
    nb_errors += check_vol_lab(header.bs_vol_lab);
    nb_errors += check_file_sys_type(header.bs_file_sys_type);
    return nb_errors;
}

int launch_fat_tests(void)
{
    int nb_errors = 0;
    uint8_t buffer[90];

    read_boot_sector(buffer, 90);

    struct fat32_header header = read_fat_header(buffer);

    nb_errors += check_fat_header_size(header);
    nb_errors += check_fat_content(header);
    return nb_errors;
}
