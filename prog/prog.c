#include "prog.h"

typedef void (*fn_command) (const char *args);

struct command_entry  {
    const char *command;
    fn_command handler;    
};

void help(const char *args){
   return; 
}

static const struct command_entry commands[] = {
    {"help", help},
    {NULL, NULL}
};

int pg_parse_commands(const char *string){
    return 0;
}

