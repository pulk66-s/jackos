#include <fs/header.h>

/**
 * @brief   read the fat header from the boot sector.
 * @param   buffer  The buffer containing the boot sector.
 *                  The buffer must contains the whole boot sector.
 * @return  The fat header.
*/
struct fat_header read_fat_header(uint8_t *buffer)
{
    return (struct fat_header) {0};
}
