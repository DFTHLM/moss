#include "interrupts.h"

void idt_init_interrupts(void)
{
    for (uint8_t i = 0; i < 32; i++){
        set_idt_entry(PIC_OFFSET + i, irq_stub_table[i], 0x08, 0x8E);
    }
}

void irq_handler(struct regs *r){
    irq_handler_pointers[r->int_no - PIC_OFFSET](r);
    pic_send_eoi(r->int_no - PIC_OFFSET);
}

int register_irq_handler(int irq, handler_fn handler){
    if (irq_handler_pointers[irq] != NULL) {
        dprintf("Redefinition of IRQ 0x%x", irq);
        return -1;
    }

    irq_handler_pointers[irq] = handler;

    return 0;
}
