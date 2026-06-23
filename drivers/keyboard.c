#include "../include/io.h"
int cursor = 160;
void keyboard_handler(void) {
    unsigned char scancode = inb(0x60);
    char *video_memory = (char*) 0xB8000;

    if (!(scancode & 0x80)) {
        if (scancode == 0x10) { // Клавіша 'Q'
            video_memory[cursor] = 'Q';
            video_memory[cursor + 1] = 0x0A;
        }
        if (scancode == 0x02) {
            video_memory[cursor] = '1';
            video_memory[cursor + 1] = 0x0A;
            cursor += 2;
        }
        if (scancode == 0x03) {
            video_memory[cursor] = '2';
            video_memory[cursor + 1] = 0x0A;
            cursor += 2;
        }
    }

    outb(0x20, 0x20); // Скидання преривання для PIC
}