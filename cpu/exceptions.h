#ifndef EXCEPTIONS
#define EXCEPTIONS

#include <stdint.h>
#include "IDT.h"
#include "../drivers/PIC.h"
#include "../misc/printf.h"
#include "../misc/qemu_printf.h"
#include "../misc/regs.h"

#define ERR_EXT 0x01
#define ERR_IDT 0x02
#define ERR_LDT 0x04

extern uint32_t isr_stub_table[32];

void idt_init_exceptions(void);

void exception_handler(struct regs *r);

#endif
