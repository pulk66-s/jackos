#include <boot_sector.h>
#include <math.h>

/**
 * @brief   Read nb_bytes from the boot sector in the memory and store it in the buffer
 * @param   buffer      the buffer to store the boot sector, it must be at least nb_bytes long
 * @param   nb_bytes    the number of bytes to read from the boot sector
*/
void read_boot_sector(uint8_t *buffer, size_t nb_bytes)
{
    uint8_t *boot_sector = (uint8_t *)0x7C00;

    nb_bytes = MIN(nb_bytes, 512);
    for (size_t i = 0; i < nb_bytes; i++) {
        buffer[i] = boot_sector[i];
    }
}
