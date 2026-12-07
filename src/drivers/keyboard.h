#ifndef KEYBOARD_H
#define KEYBOARD_H

#include <stdbool.h>
#include "../cpu/interrupts.h"
#include "../cpu/PIC.h"
#include "../misc/regs.h"
#include "../misc/qemu_printf.h"
#include "../misc/ringbuffer.h"

#define KEYBOARD_IRQ 1
#define KEYBOARD_DATA_PORT 0x60

extern uint8_t read_port(char port);

void init_keyboard(void);
int keyboard_getch();

#endif
