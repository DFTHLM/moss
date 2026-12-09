#ifndef PROG_H
#define PROG_H

#include <stddef.h>

typedef void (*fn_command) (const char *args);

int pg_parse_commands(const char *string);
int pg_register_command(int id, const char *name, fn_command handler);

#endif
