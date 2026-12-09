#include "kernel.h"

void kernel_main(void)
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
    asm volatile("sti");
    tty_run();
}
