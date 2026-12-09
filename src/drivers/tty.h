#ifndef TTY_H
#define TTY_H

#include <stdint.h>
#include <stdbool.h>
#include "keyboard.h"
#include "../prog/prog.h"

extern void write_port(unsigned short port, char value);

#define VGA_MEMORY ((uint16_t*)0xB8000)
#define CURSOR_INDEX 0x3D4
#define CURSOR_DATA 0x3D5
#define LINE_MAX 80

void tty_run(void);
void kprintf(const char *str, ...);

#endif
