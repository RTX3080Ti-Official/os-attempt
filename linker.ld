SECTIONS
{
    . = 0x1000;

    .text : AT(ADDR(.text))
    {
        *(.text)
    }

    .rodata : AT(ADDR(.rodata))
    {
        *(.rodata*)
    }

    .data : AT(ADDR(.data))
    {
        *(.data)
    }

    .bss : AT(ADDR(.bss))
    {
        *(COMMON)
        *(.bss)
    }
}