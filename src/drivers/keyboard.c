#include "keyboard.h"

static const char scancode_to_ascii[128] = {
    0,  27, '1','2','3','4','5','6','7','8','9','0','-','=', '\b',
    '\t','q','w','e','r','t','y','u','i','o','p','[',']','\n',
    0, 'a','s','d','f','g','h','j','k','l',';','\'','`',
    0,'\\','z','x','c','v','b','n','m',',','.','/', 0,
    '*', 0, ' ', 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

static const char scancode_to_ascii_shift[128] = {
    0,  27, '!','@','#','$','%','^','&','*','(',')','_','+','\b',
    '\t','Q','W','E','R','T','Y','U','I','O','P','{','}','\n',0,
    'A','S','D','F','G','H','J','K','L',':','"','~',0,'|','Z','X','C','V',
    'B','N','M','<','>','?',0,'*',0,' ',0
};

static bool shift;
static Buffer buffer;

void keyboard_handler(struct regs *r) {
    uint8_t c = 0;
    uint8_t scancode = read_port(KEYBOARD_DATA_PORT);

    if (scancode == 0x2A || scancode == 0x36){
        shift = true;
    } else if (scancode == 0xAA || scancode == 0xB6) {
        shift = false;
    } else if (scancode < 0x80) {
        c = shift ? scancode_to_ascii_shift[scancode] : scancode_to_ascii[scancode];
    }

    if (c) rb_push(&buffer, c);
}

void init_keyboard(void){
    int result = register_irq_handler(1, keyboard_handler);
    
    if (result == -1){
        dprintf("Error registering keyboard handler\n");
        asm volatile("cli; hlt");
    }

    pic_change_irq_status(KEYBOARD_IRQ, true);
}

int keyboard_getch(){
    return rb_pop(&buffer);
}

