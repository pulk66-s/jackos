#include <fs/fat32.h>
#include <display/vga.h>

static struct fat32_directory create_root_directory(void) {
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

void fat32_init_root_directory(struct disk_drive *disk)
{
    size_t first_root_cluster = 0;

    fat32_set_cluster(first_root_cluster, FAT32_END_OF_CLUSTER);
}
