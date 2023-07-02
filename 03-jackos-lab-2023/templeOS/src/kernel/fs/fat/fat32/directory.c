#include <fs/fat32.h>
#include <display/vga.h>
#include <lib/mem.h>
#include <mem/heap.h>

static struct fat32_directory create_root_directory(void)
{
    return (struct fat32_directory) {
        .dir_name = "/\0\0\0\0\0\0\0\0\0\0",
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
        .dir_name = ".\0\0\0\0\0\0\0\0\0\0",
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
        .dir_name = "..\0\0\0\0\0\0\0\0\0",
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

void fat32_create_empty_directory(
    struct disk_driver *disk,
    size_t cluster,
    size_t previous_cluster
)
{
    size_t nb_directories = 2;
    struct fat32_directory dot = create_dot_file(cluster);
    struct fat32_directory dot_dot = create_dot_dot_file(previous_cluster);
    struct fat32_directory directories[2] = { dot, dot_dot };
    lba_t cluster_lba = fat32_cluster_to_lba(cluster);
    uint8_t buffer[512] = { 0 };

    memcpy(buffer, directories, sizeof (struct fat32_directory) * nb_directories);
    ((uint32_t *)buffer)[nb_directories * sizeof (struct fat32_directory) / 4] = FAT32_END_OF_CLUSTER;
    disk->write(buffer, cluster_lba, 1);
}

void fat32_init_root_directory(struct disk_driver *disk)
{
    size_t first_root_cluster = 0;

    fat32_set_cluster(first_root_cluster, FAT32_END_OF_CLUSTER, disk);
    fat32_create_empty_directory(disk, first_root_cluster, first_root_cluster);
}

size_t fat32_calc_nb_cluster(uint32_t cluster)
{
    size_t nb_clusters = 0;

    while (!fat32_is_end_of_cluster(cluster)) {
        cluster = fat32_get_cluster(cluster);
        nb_clusters++;
    }
    return nb_clusters;
}

static struct fat32_directory *fat32_get_directory(
    uint32_t cluster,
    struct disk_driver *disk
)
{
    size_t nb_clusters = fat32_calc_nb_cluster(cluster);
    uint8_t *buffer = malloc(sizeof (uint8_t) * 512 * nb_clusters);

    disk->read(buffer, fat32_cluster_to_lba(cluster), nb_clusters);
    return (struct fat32_directory *)buffer;
}

static size_t fat32_directory_size(struct fat32_directory *dirs)
{
    size_t size = 0;
    uint8_t *ptr = (uint8_t *)dirs;
    uint32_t *ptr32 = (uint32_t *)ptr;

    while (!fat32_is_end_of_cluster(*ptr32)) {
        ptr += 32;
        ptr32 = (uint32_t *)ptr;
        size++;
    }
    return size;
}

/**
 * @brief   List the content of a directory in the given path
 * @param   disk    The disk drive
 * @param   path    The path of the directory to list
 * @return  A list of strings containing the names of the files in the directory
*/
char **fat32_list_dir(struct disk_driver *disk, char *path)
{
    uint32_t root_cluster = 0;
    struct fat32_directory *current_directory = fat32_get_directory(root_cluster, disk);
    size_t nb_dirs = fat32_directory_size(current_directory);
    char **names = malloc(sizeof (char *) * (nb_dirs + 1));

    memset(names, 0, sizeof (char *) * (nb_dirs + 1));
    for (size_t i = 0; i < nb_dirs; i++) {
        names[i] = malloc(sizeof (char) * 12);
        memcpy(names[i], current_directory[i].dir_name, 11);
        names[i][11] = '\0';
    }
    return names;
}
