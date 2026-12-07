#ifndef INTERRUPTS_H
#define INTERRUPTS_H

#include <stddef.h>
#include <stdint.h>
#include "../misc/qemu_printf.h"
#include "../drivers/PIC.h"
#include "IDT.h"
#include "../misc/regs.h"

#define PIC_OFFSET 0x20

typedef void (*handler_fn)(struct regs *r);

static handler_fn irq_handler_pointers[16];

extern uint32_t irq_stub_table[16];

void idt_init_interrupts();
void irq_handler(struct regs *r);
int register_irq_handler(int irq, handler_fn handler);

#endif
