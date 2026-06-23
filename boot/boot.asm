MODULEALIGN equ 1 << 0
MEMINFO     equ 1 << 1
FLAGS       equ MODULEALIGN | MEMINFO
MAGIC       equ 0x1BADB002
CHECKSUM    equ -(MAGIC + FLAGS)

section .multiboot
align 4
    dd MAGIC
    dd FLAGS
    dd CHECKSUM

section .text
global _start
global load_idt
global keyboard_handler_asm
global dummy_handler_asm
extern kmain            
extern keyboard_handler   

_start:
    cli                 
    mov esp, stack_space 
    call kmain          
    hlt                 

load_idt:
    mov edx, [esp + 4]
    lidt [edx]
    sti                 
    ret

keyboard_handler_asm:
    pushad              
    call keyboard_handler
    popad              
    iretd               

dummy_handler_asm:
    pushad
    ; Просто скидаємо PIC, якщо прилетіло ліве переривання
    mov al, 0x20
    out 0x20, al
    out 0xA0, al
    popad
    iretd

section .bss
resb 8192               
stack_space: