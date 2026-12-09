#include "tty.h"

static int cursor_x = 0;
static int cursor_y = 0;

static char line_buffer[LINE_MAX];
static int len = 0;

static void move_cursor(int x, int y){
    uint16_t pos = y * 80 + x;

    write_port(CURSOR_INDEX, 0x0F);
    write_port(CURSOR_DATA, pos & 0xFF);

    write_port(CURSOR_INDEX, 0x0E);
    write_port(CURSOR_DATA, (pos >> 8) & 0xFF);
}

static void handle_backspace() {
    // if at top left, dont do anything
    if (cursor_x == 0 && cursor_y == 0) return;
    
    // normal function, not at start of line just delete character to the left
    if (cursor_x > 0) {
        cursor_x--;
    //if at x = 0 go up one line
    } else if (cursor_y > 0) {
        cursor_y--;
        cursor_x = 79;

        // find the start of text in the line
        while (cursor_x > 0 && !(VGA_MEMORY[cursor_y * 80 + cursor_x] & 0xFF)) {
            cursor_x--;
        }
    }

    VGA_MEMORY[cursor_y * 80 + cursor_x] = (0x0F << 8) | 0;
    move_cursor(cursor_x, cursor_y);

    if (len > 0){
        len--;
        line_buffer[len] = 0;
    }
}

static void clear_vga_memory() {
    // just sets the entire vga memory too 0 and resets the cursor position
    // effectively clearing it
    int i = 0;
	while(i < 80 * 25) {
		VGA_MEMORY[i] = (0x0F << 8) | 0;
		i++;
	}
    cursor_x = 0;
    cursor_y = 0;
}


static void putc(char c) {
    VGA_MEMORY[cursor_y * 80 + cursor_x] = (0x0F << 8) | (uint8_t) c;

    // keeping track of cursor x and y if i need it in the future
    // (just increments the y based on whether we are at the end of line)
    cursor_x++;
    if (cursor_x >= 80) {
        cursor_y++;
        cursor_x = 0;
    }

    move_cursor(cursor_x, cursor_y);

}

void kprintf(const char *str, ...){
    va_list ap;
    va_start(ap, str);

    fmt_vprint(putc, str, ap);
    va_end(ap);
}

static void putc_lb(char c){
    if (len >= LINE_MAX - 1){
        for (int i = 0; i < 80; i++) line_buffer[i] = 0;
        len = 0;
    }

    line_buffer[len] = c;
    len++;
}

static void handle_enter(void) { 
    cursor_y++; 
    cursor_x = 0;

    line_buffer[len] = '\0';
    int result = pg_parse_commands(line_buffer);
    if (result) {
        kprintf("Command not found: %s", line_buffer);
    }

    cursor_y++; 
    cursor_x = 0;

    move_cursor(cursor_x, cursor_y);

    len = 0;
    for (int i = 0; i < LINE_MAX; i++){
        line_buffer[i] = 0;
    }
}

// TODO: add either clearing the screen at bottom right or scrolling
void tty_run(void){
    clear_vga_memory();

    while (1){
        int ch = keyboard_getch();

        if (ch == -1) {
            asm volatile("sti; hlt");
        } else if (ch == '\n') {
            handle_enter();
        } else if (ch == '\b') {
            handle_backspace();
        } else if (ch == '\t'){
            for (int i = 0; i < 4; i++){
                putc(' ');
                putc_lb(' ');
            }
        } else {
            putc(ch);
            putc_lb(ch);
        }
    }
}

