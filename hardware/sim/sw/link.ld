OUTPUT_ARCH(riscv)
ENTRY(_start)
SECTIONS {
    . = 0x80000000;
    .text   : { *(.text.init) *(.text .text.*) }
    .rodata : ALIGN(64) { *(.rodata .rodata.* .srodata .srodata.*) }
    .data   : ALIGN(64) { *(.data .data.* .sdata .sdata.*) }
    .bss    : ALIGN(64) { _bss_start = .; *(.bss .bss.* .sbss .sbss.* COMMON) . = ALIGN(8); _bss_end = .; }
    . = ALIGN(4096); . += 0x10000; _stack_top = .;
    /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) *(.riscv.attributes) }
}
