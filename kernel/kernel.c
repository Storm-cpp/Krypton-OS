void init_idt(void);

void kmain(void) {
    char *video_memory = (char*) 0xB8000;
    const char *str = "Krypton OS: Interrupts Enabled. Press 'Q'...";

    for (int i = 0; i < 80 * 25 * 2; i += 2) {
        video_memory[i] = ' ';
        video_memory[i+1] = 0x07;
    }

    int i = 0, j = 0;
    while (str[i] != '\0') {
        video_memory[j] = str[i];
        video_memory[j+1] = 0x0A;
        i++;
        j += 2;
    }

    init_idt();

    while(1);
} 