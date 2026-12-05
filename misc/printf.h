#ifndef PRINTF_H
#define PRINTF_H

#include <stdarg.h>
#include <stdint.h>

typedef void (*putc_fn) (char);
void fmt_vprint(putc_fn out, const char *str, va_list ap);

#endif
