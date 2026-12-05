#include "exceptions.h"
// register handlers for all exceptions

void idt_init_exceptions(void)
{
    for (uint8_t i = 0; i < 32; i++){
        set_idt_entry(i, isr_stub_table[i], 0x08, 0x8E);
    }
}

// a common handler for all exceptions
// TODO: Extend for 8, 10, 17, 21, 29 and 30
// TODO: to handle error codes (helpful!!!!!)

void selector_handler(uint32_t error) {
    // External:
    
    if (error & ERR_EXT) {
        dprintf("External; ");
    }

    // Tbl:
    if (error & ERR_IDT) {
        dprintf("IDT; ");
    } else {
        if (error & ERR_LDT) {
            dprintf("LDT; ");
        } else {
            dprintf("GDT; ");
        }
    }

    uint32_t selector = (error >> 0x03) & 0x1FFF;
    dprintf("Index 0x%x\n", selector);
}

void exception_handler(struct regs *r)
{
    const char *interrupt ;

    if (r->int_no <= 32){
        interrupt = exception_names[r->int_no]; 
    }

    dprintf("EXCEPTION %u: %s err=0x%x eip=0x%x\n", r->int_no, interrupt, r->err_code, r->eip);
    if (r->int_no >= 10 && r->int_no < 14) {
        selector_handler(r->err_code);
    }
    for (;;) __asm__ volatile ("cli; hlt"); //halt for now, TODO: extend later
}
