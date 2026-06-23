#include "../include/io.h"

struct idt_entry {
    unsigned short base_lo;
    unsigned short sel;
    unsigned char always0;
    unsigned char flags;
    unsigned short base_hi;
} __attribute__((packed));

struct idt_ptr {
    unsigned short limit;
    unsigned int base;
} __attribute__((packed));

struct idt_entry idt[256];
struct idt_ptr idtp;

extern void keyboard_handler_asm(void);
extern void dummy_handler_asm(void);
extern void load_idt(unsigned int);

void set_idt_gate(unsigned char num, unsigned long base, unsigned short sel, unsigned char flags) {
    idt[num].base_lo = base & 0xFFFF;
    idt[num].base_hi = (base >> 16) & 0xFFFF;
    idt[num].sel = sel;
    idt[num].always0 = 0;
    idt[num].flags = flags;
}

void init_idt(void) {
    idtp.limit = (sizeof(struct idt_entry) * 256) - 1;
    idtp.base = (unsigned int)&idt;

    // КРОК ЗАХИСТУ: Забиваємо ВСІ гейти заглушкою
    for(int i = 0; i < 256; i++) {
        set_idt_gate(i, (unsigned long)dummy_handler_asm, 0x08, 0x8E);
    }

    // Налаштування PIC
    outb(0x20, 0x11); outb(0xA0, 0x11);
    outb(0x21, 0x20); outb(0xA1, 0x28);
    outb(0x22, 0x04); outb(0xA2, 0x02);
    outb(0x23, 0x01); outb(0xA3, 0x01);
    outb(0x21, 0x00); outb(0xA1, 0x00);

    // Ставимо бойовий обробник клавіатури на IRQ1 (33)
    set_idt_gate(33, (unsigned long)keyboard_handler_asm, 0x08, 0x8E);

    load_idt((unsigned int)&idtp);
}