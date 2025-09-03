void kmain(void) {
    char *vidmem = (char*)0xB8000;
    const char *msg = "Kernel is loaded in 32-bit Protected Mode!";
    int i = 0;
    while (msg[i]) {
        vidmem[i*2] = msg[i];
        vidmem[i*2+1] = 0x0F; // blanc sur noir
        i++;
    }
    for(;;); // boucle infinie
}