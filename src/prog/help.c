#include "help.h"

void help(const char *args){
    kprintf("Hello from a command");
}

void init_help(void){
    pg_register_command(0, "help", help);
}
