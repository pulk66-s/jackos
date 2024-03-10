#include <fs/fat32.h>
#include <display/vga.h>
#include <lib/mem.h>

static struct fat32_directory create_root_directory(void)
{
    return (struct fat32_directory) {
        .dir_name = "/          ",
        .dir_attr = ATTR_DIRECTORY,
        .dir_nt_res = 0,
        .dir_crt_time_tenth = 0,
        .dir_crt_time = 0,
        .dir_crt_date = 0,
        .dir_lst_acc_date = 0,
        .dir_fst_clus_hi = 0,
        .dir_wrt_time = 0,
        .dir_wrt_date = 0,
        .dir_fst_clus_lo = 0,
        .dir_file_size = 0
    };
}

static struct fat32_directory create_dot_file(size_t cluster)
{
    return (struct fat32_directory) {
        .dir_name = ".          ",
        .dir_attr = ATTR_DIRECTORY,
        .dir_nt_res = 0,
        .dir_crt_time_tenth = 0,
        .dir_crt_time = 0,
        .dir_crt_date = 0,
        .dir_lst_acc_date = 0,
        .dir_fst_clus_hi = 0,
        .dir_wrt_time = 0,
        .dir_wrt_date = 0,
        .dir_fst_clus_lo = cluster,
        .dir_file_size = 0
    };
}

static struct fat32_directory create_dot_dot_file(size_t previous_cluster)
{
    return (struct fat32_directory) {
        .dir_name = "..         ",
        .dir_attr = ATTR_DIRECTORY,
        .dir_nt_res = 0,
        .dir_crt_time_tenth = 0,
        .dir_crt_time = 0,
        .dir_crt_date = 0,
        .dir_lst_acc_date = 0,
        .dir_fst_clus_hi = 0,
        .dir_wrt_time = 0,
        .dir_wrt_date = 0,
        .dir_fst_clus_lo = previous_cluster,
        .dir_file_size = 0
    };
}

void fat32_create_empty_directory(struct disk_drive *disk, size_t cluster, size_t previous_cluster)
{
    struct fat32_directory dot = create_dot_file(cluster);
    struct fat32_directory dot_dot = create_dot_dot_file(previous_cluster);
    struct fat32_directory directories[2] = { dot, dot_dot };
    lba_t cluster_lba = fat32_cluster_to_lba(cluster);
    uint8_t buffer[512] = { 0 };

    memcpy(buffer, directories, sizeof (struct fat32_directory) * 2);
    disk->write(buffer, cluster_lba, 1);
}

void fat32_init_root_directory(struct disk_drive *disk)
{
    size_t first_root_cluster = 0;

    fat32_set_cluster(first_root_cluster, FAT32_END_OF_CLUSTER);
    fat32_create_empty_directory(disk, first_root_cluster, first_root_cluster);
}
