#include <fs/fat32.h>
#include <display/vga.h>
#include <lib/mem.h>
#include <mem/heap.h>

static size_t fat32_fat_sector_offset;
static size_t fat32_fat_size;
static uint32_t *fat32_fat = NULL;
static size_t fat32_nb_fat = 0;

static void read_fat(struct disk_driver *disk)
{
    size_t lba = fat32_fat_sector_offset;

    disk->read((uint8_t *)fat32_fat, lba, fat32_fat_size);
}

/**
 * @brief   Initialize the FAT32 FAT (File Allocation Table).
 * @param   fat_sector_offset   The offset of the FAT in sectors.
 * @param   fat_size            The size of the FAT in sectors.
 * @param   nb_fat              The number of FAT to create for redundancy.
 * @param   disk                The disk drive.
*/
void fat32_init_fat(
    size_t fat_sector_offset,
    size_t fat_size,
    size_t nb_fat,
    struct disk_driver *disk
)
{
    fat32_fat_sector_offset = fat_sector_offset;
    fat32_fat_size = fat_size;
    fat32_nb_fat = nb_fat;
    fat32_fat = (uint32_t *)malloc(sizeof (uint8_t) * (fat32_fat_size * 512));
    read_fat(disk);
    fat32_init_root_directory(disk);
}

static void update_fat_in_disk(
    memaddr_t *addr,
    size_t size,
    struct disk_driver *disk
)
{
    size_t lba = fat32_fat_sector_offset + (size_t)(
        ((size_t)addr - (size_t)fat32_fat) / 512
    );

    disk->write(addr, lba, size);
}

uint32_t fat32_get_cluster(size_t cluster)
{
    return fat32_fat[cluster];
}

void fat32_set_cluster(size_t cluster, uint32_t value, struct disk_driver *disk)
{
    fat32_fat[cluster] = value;
    update_fat_in_disk((memaddr_t *)&fat32_fat[cluster], fat32_fat_size, disk);
}

uint32_t fat32_find_free_sector(void)
{
    for (size_t i = 0; i < fat32_fat_size; i++) {
        if (fat32_fat[i] == FAT32_FREE_CLUSTER)
            return i;
    }
    return FAT32_BAD_CLUSTER;
}

bool fat32_is_free_cluster(uint32_t cluster)
{
    return cluster == FAT32_FREE_CLUSTER;
}

bool fat32_is_end_of_cluster(uint32_t cluster)
{
    return cluster >= FAT32_END_OF_CLUSTER;
}

bool fat32_is_bad_cluster(uint32_t cluster)
{
    return cluster == FAT32_BAD_CLUSTER;
}

/**
 * @brief   Get the lba address of a cluster in the FAT.
 * @param   cluster The index of the cluster to get.
 * @return  The lba address of the cluster.
*/
lba_t fat32_cluster_to_lba(size_t cluster)
{
    return fat32_fat_sector_offset + fat32_fat_size * fat32_nb_fat + cluster;
}
