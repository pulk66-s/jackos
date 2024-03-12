#include <fs/fat32.h>

/**
 * @brief   Do the calculs to check if it's a FAT32 filesystem.
*/
static int check_fat_version(void)
{
    struct fat32_header *fat32_header = fat32_get_header();

    size_t root_dir_sectors = fat32_calc_root_dir_sector(
        fat32_header->bpb_root_ent_cnt, 
        fat32_header->bpb_byts_per_sec
    );
    size_t tot_sec_32 = fat32_calc_tot_sec(
        fat32_header->bpb_tot_sec_16, 
        fat32_header->bpb_tot_sec_32
    );
    size_t fat_size = fat32_fat_size_calc(
        fat32_header->bpb_fat_sz_16, 
        fat32_header->bpb_fat_sz_32
    );
    size_t data_sec = fat32_calc_data_sec(
        tot_sec_32, 
        fat32_header->bpb_rsvd_sec_cnt, 
        fat32_header->bpb_num_fats, 
        fat_size,
        root_dir_sectors
    );
    size_t cluster_count = fat32_calc_clus_count(
        data_sec, 
        fat32_header->bpb_sec_per_clus
    );

    return fat32_fat_type(cluster_count) == 2 ? OK : ERROR;
}

/**
 * @brief   Initialise the fat32 and check if everything is correct.
 * @param   disk    The disk drive.
 * @return  0 if everything is correct.
 * @return  -1 if it's FAT12 or FAT16.
 * @return  -2 if the disk is NULL.
*/
int fat32_init(struct disk_driver *disk)
{
    uint8_t boot_sector[512] = {0};

    if (!disk)
        return -2;
    disk->read(boot_sector, 0, 1);
    fat32_init_header(boot_sector);

    struct fat32_header *fat32_header = fat32_get_header();

    fat32_init_fat(fat32_header->bpb_rsvd_sec_cnt, fat32_fat_size_calc(
        fat32_header->bpb_fat_sz_16, 
        fat32_header->bpb_fat_sz_32
    ), fat32_header->bpb_num_fats, disk);
    fat32_init_root_directory(disk);
    return 0;
}
