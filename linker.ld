ENTRY(_start)

SECTIONS
{
    /* Стандартне місце в пам'яті для Multiboot-ядер (1 Мегабайт) */
    . = 1M;

    .text BLOCK(4K) : ALIGN(4K)
    {
        *(.multiboot)
        *(.text)
    }

    /* Read-only дані (наші рядки тексту) */
    .rodata BLOCK(4K) : ALIGN(4K)
    {
        *(.rodata)
    }

    /* Ініціалізовані змінні */
    .data BLOCK(4K) : ALIGN(4K)
    {
        *(.data)
    }

    /* Неініціалізовані змінні та стек */
    .bss BLOCK(4K) : ALIGN(4K)
    {
        *(COMMON)
        *(.bss)
    }
}