#ifndef __JL_INC_FS_FAT_DATA_H__
#define __JL_INC_FS_FAT_DATA_H__

#include <types.h>

struct fat32_header {
    uint8_t jmp[3];
    uint8_t bs_oem_name[8];
    uint16_t bpb_byts_per_sec;
    uint8_t bpb_sec_per_clus;
    uint16_t bpb_rsvd_sec_cnt;
    uint8_t bpb_num_fats;
    uint16_t bpb_root_ent_cnt;
    uint16_t bpb_tot_sec_16;
    uint8_t bpb_media;
    uint16_t bpb_fat_sz_16;
    uint16_t bpb_sec_per_trk;
    uint16_t bpb_num_heads;
    uint32_t bpb_hidd_sec;
    uint32_t bpb_tot_sec_32;
    uint32_t bpb_fat_sz_32;
    uint16_t bpb_ext_flags;
    uint16_t bpb_fs_ver;
    uint32_t bpb_root_clus;
    uint16_t bpb_fs_info;
    uint16_t bpb_bk_boot_sec;
    uint8_t bpb_reserved[12];
    uint8_t bs_drv_num;
    uint8_t bs_reserved1;
    uint8_t bs_boot_sig;
    uint32_t bs_vol_id;
    uint8_t bs_vol_lab[11];
    uint8_t bs_file_sys_type[8];
} __attribute__((packed));

enum fat32_dir_attr {
    ATTR_READ_ONLY  = (1 << 0),
    ATTR_HIDDEN     = (1 << 1),
    ATTR_SYSTEM     = (1 << 2),
    ATTR_VOLUME_ID  = (1 << 3),
    ATTR_DIRECTORY  = (1 << 4),
    ATTR_ARCHIVE    = (1 << 5),
    ATTR_LONG_NAME  = ATTR_READ_ONLY | ATTR_HIDDEN | ATTR_SYSTEM | ATTR_VOLUME_ID,
};

struct fat32_directory {
    uint8_t dir_name[11]; // 11
    enum fat32_dir_attr dir_attr; // 12
    uint8_t dir_nt_res; // 13
    uint8_t dir_crt_time_tenth; // 14
    uint16_t dir_crt_time; // 16
    uint16_t dir_crt_date; // 18
    uint16_t dir_lst_acc_date; // 20
    uint16_t dir_fst_clus_hi; // 22
    uint16_t dir_wrt_time; // 24
    uint16_t dir_wrt_date; // 26
    uint16_t dir_fst_clus_lo; // 28
    uint32_t dir_file_size; // 32
} __attribute__((packed));

#endif
