OUTPUT_FORMAT(elf32-i386)
ENTRY(start)

SECTIONS
{
    . = 0x100000;

    kernel_start = .;

    .text : {
        KEEP(*(.multiboot))
        *(.text*)
    }

    .rodata : ALIGN(0x1000) {
        *(.rodata*)
    }

    .data : ALIGN(0x1000) {
        *(.data*)
    }

    .bss : ALIGN(0x1000) {
        *(.bss*)
        *(COMMON)

        . = ALIGN(0x1000);
        stack_guard_page = .;
        . += 0x1000;

        stack_space_start = .;
        *(.kernel_stack)
        . = ALIGN(0x1000);
        stack_space_end = .;

        bitmap_start = .;
        . += (32 * 0x1000);
        bitmap_end = .;
    }

    kernel_end = ALIGN(0x1000);
}

