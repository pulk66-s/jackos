// Entry point for our second sector
// This will be loaded at 0x7e00 and executed in 32-bit protected mode
void __attribute__((section(".text.start"))) _start(void)
{
    char *vidmem = (char*)0xB8000;
    const char *msg = "Hello from C in second sector!";
    int i = 0;
    while (msg[i]) {
        vidmem[i*2] = msg[i];
        vidmem[i*2+1] = 0x0F; // blanc sur noir
        i++;
    }
    for(;;); // boucle infinie
}