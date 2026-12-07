#ifndef QEMU_DEBUG_H
#define QEMU_DEBUG_H

#include <stdarg.h>
#include "printf.h"

#define QEMU_PORT 0xE9

void dputc(char c);
void dprintf(const char *str, ...);

extern void write_port(unsigned short port, char value);

#endif
