#include "kernel.h"

void kernel_main(uint32_t magic, multiboot_info_t *mem_ptr)
{
    // initialize everything
    init_gdt();
    pic_init();
    idt_init();
    idt_init_exceptions();
    idt_init_interrupts();
    // enable the irq only after idt has a way to handle the interrupt
    init_keyboard();
    init_help();

    // enable interrupts after initializing the IDT and PIC so they dont recieve them sooner
    mem_print_info(mem_ptr);
    asm volatile("sti");
    tty_run();
}
