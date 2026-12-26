OUTPUT_ARCH("riscv")
ENTRY(_start)

MEMORY {
    ROM_RAM (rwx) : ORIGIN = 0x80000000, LENGTH = 16M
}

SECTIONS {
    .text : {
        *(.text.init)
        *(.text .text.*)
    } > ROM_RAM

    .rodata : {
        *(.rodata .rodata.*)
    } > ROM_RAM

    .data : {
        *(.data .data.*)
    } > ROM_RAM

    .bss (NOLOAD) : {
        *(.bss .bss.*)
        . = ALIGN(16);
        _stack_bottom = .;
        . += 64K;
        _stack_top = .;
    } > ROM_RAM
}
