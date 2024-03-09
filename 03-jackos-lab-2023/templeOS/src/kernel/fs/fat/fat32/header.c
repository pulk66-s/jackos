#include <fs/fat32.h>
#include <boot_sector.h>
#include <display/vga.h>

static struct fat32_header fat32_boot_sector_header;

/**
 * @brief   read the fat header from the boot sector.
 * @param   buffer  The buffer containing the boot sector.
 *                  The buffer must contains the whole boot sector.
 * @return  The fat header.
 * @warning The buffer must be at least 90 bytes long.
 * @warning The conversion is just a cast, the header can be unaligned.
 */
struct fat32_header read_fat_header(uint8_t *buffer)
{
    uint8_t boot_sector_buffer[90];

    read_boot_sector(boot_sector_buffer, 90);
    return *(struct fat32_header *)boot_sector_buffer;
}

/**
 * @brief   Do the calculs to check if it's a FAT32 filesystem.
*/
static int check_fat_version(void)
{
    size_t root_dir_sectors = fat32_calc_root_dir_sector(
        fat32_boot_sector_header.bpb_root_ent_cnt, 
        fat32_boot_sector_header.bpb_byts_per_sec
    );
    size_t tot_sec_32 = fat32_calc_tot_sec(
        fat32_boot_sector_header.bpb_tot_sec_16, 
        fat32_boot_sector_header.bpb_tot_sec_32
    );
    size_t fat_size = fat32_fat_size_calc(
        fat32_boot_sector_header.bpb_fat_sz_16, 
        fat32_boot_sector_header.bpb_fat_sz_32
    );
    size_t data_sec = fat32_calc_data_sec(
        tot_sec_32, 
        fat32_boot_sector_header.bpb_rsvd_sec_cnt, 
        fat32_boot_sector_header.bpb_num_fats, 
        fat_size,
        root_dir_sectors
    );
    size_t cluster_count = fat32_calc_clus_count(data_sec, fat32_boot_sector_header.bpb_sec_per_clus);

    return fat32_fat_type(cluster_count) == 2 ? OK : ERROR;
}

/**
 * @brief   Initialise the fat32 and check if everything is correct.
 * @return  0 if everything is correct.
 * @return  -1 if it's FAT12 or FAT16.
*/
int fat32_init(void)
{
    uint8_t boot_sector[512] = {0};

    read_boot_sector(boot_sector, 512);
    fat32_boot_sector_header = read_fat_header(boot_sector);
    return check_fat_version();
}
