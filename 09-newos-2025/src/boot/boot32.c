typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;

#define ATA_STATUS      0x1F7
#define ATA_SECCOUNT    0x1F2
#define ATA_LBA_LOW     0x1F3
#define ATA_LBA_MID     0x1F4
#define ATA_LBA_HIGH    0x1F5
#define ATA_DRIVE       0x1F6
#define ATA_CMD         0x1F7

#define VGA_WIDTH 80
#define VGA_HEIGHT 25

#define KERNEL_LBA_START 5

typedef struct {
    uint8_t e_ident[16]; // Magie + infos
    uint16_t e_type;
    uint16_t e_machine;
    uint32_t e_version;
    uint32_t e_entry;    // Adresse d’entrée du programme
    uint32_t e_phoff;    // Offset table des segments (program headers)
    uint32_t e_shoff;    // Offset table des sections (section headers)
    uint32_t e_flags;
    uint16_t e_ehsize;   // Taille de cet en-tête
    uint16_t e_phentsize;// Taille d’une entrée de phdr
    uint16_t e_phnum;    // Nombre d’entrées phdr
    uint16_t e_shentsize;// Taille d’une entrée de shdr
    uint16_t e_shnum;    // Nombre d’entrées shdr
    uint16_t e_shstrndx; // Index de la section contenant les noms
} Elf32_Ehdr;

typedef struct {
    uint32_t p_type;     // PT_LOAD = segment à charger
    uint32_t p_offset;   // Offset du segment dans le fichier
    uint32_t p_vaddr;
    uint32_t p_paddr;    // Adresse physique de destination
    uint32_t p_filesz;   // Taille dans le fichier
    uint32_t p_memsz;    // Taille en mémoire (le reste = .bss, mis à 0)
    uint32_t p_flags;
    uint32_t p_align;
} Elf32_Phdr;

#define PT_LOAD 1

static uint8_t *vidmem = (uint8_t *)0xB8000;

void clear_screen(void)
{
    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT * 2; i++)
        vidmem[i] = 0;
}

void print_message(const char *msg, int x, int y)
{
    for (int i = 0; msg[i]; i++) {
        vidmem[(y * VGA_WIDTH + x + i) * 2] = msg[i];
        vidmem[(y * VGA_WIDTH + x + i) * 2 + 1] = 0x0F;
    }
}

static inline void print_hello_message(void)
{
    const char *msg = "Hello from C in second sector!";

    print_message(msg, 0, 0);
}

static void inb(uint16_t port, uint8_t *data)
{
    __asm__ volatile ("inb %1, %0" : "=a"(*data) : "Nd"(port));
}

static uint16_t inw(uint16_t port)
{
    uint16_t data;

    __asm__ volatile ("inw %1, %0" : "=a"(data) : "Nd"(port));
    return data;
}

static void outb(uint16_t port, uint8_t data)
{
    __asm__ volatile ("outb %0, %1" : : "a"(data), "Nd"(port));
}

static void wait_not_busy(void)
{
    uint8_t status;

    do {
        inb(ATA_STATUS, &status);
    } while (status & 0x80); // Attendre que le bit BSY soit à 0
}

static void wait_drq(void)
{
    uint8_t status;

    do {
        inb(ATA_STATUS, &status);
    } while (!(status & 0x08)); // Attendre que le bit DRQ soit à 1
}

static void print_stage1(void)
{
    const char *msg = "Stage 1";

    print_message(msg, 0, 1);
}

static void print_stage2(void)
{
    const char *msg = "Stage 2";

    print_message(msg, 0, 2);
}

static void print_stage3(void)
{
    const char *msg = "Stage 3";

    print_message(msg, 0, 3);
}

static void print_stage4(void)
{
    const char *msg = "Stage 4";

    print_message(msg, 0, 4);
}

static void load_disk_sector(uint32_t lba)
{
    print_stage1();
    wait_not_busy();
    print_stage2();
    outb(ATA_SECCOUNT, 1); // Lire 1 secteur
    outb(ATA_LBA_LOW, lba & 0xFF);
    outb(ATA_LBA_MID, (lba >> 8) & 0xFF);
    outb(ATA_LBA_HIGH, (lba >> 16) & 0xFF);
    outb(ATA_DRIVE, 0xE0 | ((lba >> 24) & 0x0F));
    outb(ATA_CMD, 0x20); // Lire secteur
    print_stage3();
    wait_drq();
    print_stage4();
}

static void read_disk_sector(uint8_t *buffer)
{
    for (int i = 0; i < 256; i++) {
        uint16_t data = inw(0x1F0);

        buffer[i * 2] = data & 0xFF;
        buffer[i * 2 + 1] = (data >> 8) & 0xFF;
    }
}

static void print_memory(uint8_t *addr, int length, int x, int y)
{
    for (int i = 0; i < length; i++) {
        uint8_t byte = addr[i];
        char hex[3] = {0};

        hex[0] = "0123456789ABCDEF"[(byte >> 4) & 0x0F];
        hex[1] = "0123456789ABCDEF"[byte & 0x0F];
        print_message(hex, x + (i * 3), y);
    }
}

static void check_elf(uint8_t *buff)
{
    Elf32_Ehdr *ehdr = (Elf32_Ehdr *)buff;
    const char *elf_magic = "\x7F""ELF";

    print_memory(buff, 16, 0, 6);
    if (ehdr->e_ident[0] == elf_magic[0] &&
        ehdr->e_ident[1] == elf_magic[1] &&
        ehdr->e_ident[2] == elf_magic[2] &&
        ehdr->e_ident[3] == elf_magic[3]) {
        print_message("Valid ELF file", 0, 7);
    } else {
        print_message("Invalid ELF file", 0, 7);
        for (;;);
    }
}

// Copie les octets [offset, offset + size) du fichier ELF vers dest
static void read_kernel_bytes(uint8_t *dest, uint32_t offset, uint32_t size)
{
    uint8_t sector[512];

    while (size > 0) {
        uint32_t in_sector = offset % 512;
        uint32_t count = 512 - in_sector;

        if (count > size)
            count = size;
        load_disk_sector(KERNEL_LBA_START + offset / 512);
        read_disk_sector(sector);
        for (uint32_t i = 0; i < count; i++)
            dest[i] = sector[in_sector + i];
        dest += count;
        offset += count;
        size -= count;
    }
}

// Charge chaque segment PT_LOAD à son adresse physique
static void load_segments(Elf32_Ehdr *ehdr)
{
    Elf32_Phdr *phdr = (Elf32_Phdr *)((uint8_t *)ehdr + ehdr->e_phoff);

    if (ehdr->e_phoff + ehdr->e_phnum * sizeof(Elf32_Phdr) > 512) {
        print_message("Program headers outside the first sector", 0, 8);
        for (;;);
    }
    for (int i = 0; i < ehdr->e_phnum; i++) {
        uint8_t *dest = (uint8_t *)phdr[i].p_paddr;

        if (phdr[i].p_type != PT_LOAD)
            continue;
        read_kernel_bytes(dest, phdr[i].p_offset, phdr[i].p_filesz);
        for (uint32_t j = phdr[i].p_filesz; j < phdr[i].p_memsz; j++)
            dest[j] = 0;
    }
}

static uint32_t read_kernel()
{
    uint8_t kernel_sector[512] = {0};
    Elf32_Ehdr *ehdr = (Elf32_Ehdr *)kernel_sector;

    load_disk_sector(KERNEL_LBA_START);
    read_disk_sector(kernel_sector);
    print_message("Kernel sector read", 0, 5);
    check_elf(kernel_sector);
    load_segments(ehdr);
    return ehdr->e_entry;
}

static void print_end_message(void)
{
    const char *msg = "Kernel loaded successfully!";

    print_message(msg, 0, 8);
}

void __attribute__((section(".text.start"))) _start(void)
{
    void (*kernel_entry)(void);

    clear_screen();
    print_hello_message();
    kernel_entry = (void (*)(void))read_kernel();
    print_end_message();
    kernel_entry();
    for (;;);
}
