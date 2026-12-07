#include "qemu_printf.h"

void dputc(char c){
    write_port(QEMU_PORT, c);
}

void dprintf(const char *str, ...){
    va_list ap;
    va_start(ap, str);

    fmt_vprint(dputc, str, ap);

    va_end(ap);
}

