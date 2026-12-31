/* Memory layout for an ESP32-C3 program that starts by direct boot: the chip maps flash into its address
   space twice, at 0x42000000 for code and at 0x3C000000 for constants, and jumps to the ninth byte. */
MEMORY
{
    code (rx)     : ORIGIN = 0x42000000, LENGTH = 4M
    constants (r) : ORIGIN = 0x3C000000, LENGTH = 4M
    ram (rw)      : ORIGIN = 0x3FC80000, LENGTH = 320K
}

ENTRY(_entry)

/* Every section is stored in flash at the offset it is seen at, so its load address is its address minus
   the start of the mapping. The first section must not need more than 8-byte alignment. */
SECTIONS
{
    .header ORIGIN(code) : AT(0)
    {
        LONG(0xaedb041d)
        LONG(0xaedb041d)
    } > code

    .entry ORIGIN(code) + 8 : AT(8)
    {
        KEEP(*(.text.entry))
    } > code

    .text : AT(ADDR(.text) - ORIGIN(code))
    {
        *(.text.traps)
        *(.text .text.*)
        . = ALIGN(4);
    } > code
    __code_size = ADDR(.text) + SIZEOF(.text) - ORIGIN(code);

    .rodata ORIGIN(constants) + __code_size : AT(__code_size)
    {
        *(.rodata .rodata.* .srodata .srodata.*)
        . = ALIGN(4);
    } > constants
    __data_load = __code_size + SIZEOF(.rodata);

    .data ORIGIN(ram) : AT(__data_load)
    {
        __data_start = .;
        *(.data .data.*)
        __global_pointer$ = . + 0x800;
        *(.sdata .sdata.*)
        . = ALIGN(4);
        __data_end = .;
    } > ram
    __data_in_flash = ORIGIN(constants) + __data_load;

    .bss (NOLOAD) :
    {
        __bss_start = .;
        *(.sbss .sbss.* .bss .bss.* COMMON)
        . = ALIGN(4);
        __bss_end = .;
    } > ram

    __stack_top = ORIGIN(ram) + LENGTH(ram);
    ASSERT(_entry == ORIGIN(code) + 8, "the chip jumps to the ninth byte of flash, but the program starts elsewhere")
    ASSERT(LOADADDR(.text) == ADDR(.text) - ORIGIN(code), "code is stored at a different place than it runs from")
    ASSERT(SIZEOF(.bss) + SIZEOF(.data) + 16K < LENGTH(ram), "no room left for the stack")
    /DISCARD/ : { *(.comment) *(.riscv.attributes) *(.eh_frame*) *(.note*) }
}
