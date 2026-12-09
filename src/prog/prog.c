#include "prog.h"

struct command_entry  {
    const char *command;
    fn_command handler;    
};

struct command_entry commands[128];

int strcmp(const char *a, const char *b){
    int ptr = 0;

    while (a[ptr] != '\0' && a[ptr] == b[ptr]){
        ptr++;
    }

    return a[ptr] - b[ptr];
}

int pg_register_command(int id, const char *name, fn_command handler){
    if (commands[id].command == NULL){
        commands[id] = (struct command_entry){name, handler};
        return 0;
    }

    return -1;
}

int pg_parse_commands(const char *string){
    for (int i = 0; i <= 128; i++){
        struct command_entry cmd_entry = commands[i];

        int result = strcmp(cmd_entry.command, string);
        if (result == 0){
            cmd_entry.handler("");
            return 0;
        }
    }

    return 1;

}

