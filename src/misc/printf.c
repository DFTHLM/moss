#include "printf.h"

static void out_char(putc_fn out, char c){
    out(c);
}

static void out_str(putc_fn out, const char *str){
    while (*str != '\0'){
        out_char(out, *str++);
    }
}

static void unsigned_handler(putc_fn out, uint32_t num, int base){
    if (num == 0) {
        out_char(out, '0');
        return;
    }

    char digits[32] = {0};
    int length = 0;
    static const char *lookup = "0123456789abcdef";

    while (num > 0){
        digits[length] = lookup[num % base];
        length++;
        num /= base;
    }

    for (int i = length - 1; i >= 0; i--) {
        out_char(out, digits[i]);
    }
}

static void signed_handler(putc_fn out, int num){
    uint32_t unsigned_num;

    if (num < 0){
        out_char(out, '-');
        unsigned_num = -(uint32_t)num;
    } else {
        unsigned_num = (uint32_t)num;
    }

    unsigned_handler(out, unsigned_num, 10);
}

void fmt_vprint(putc_fn out, const char *str, va_list ap){
    while (*str != '\0'){

        if (*str == '%'){
            char next = *(str + 1);

            if (next == 's'){
                str += 2;
                const char *string = va_arg(ap, const char *);
                if (string == ((void *)0)){
                    out_str(out, "(null)");
                    continue;
                }
                out_str(out, string);
                continue;

            } else if (next == 'c'){
                str += 2;
                int number = va_arg(ap, int);
                out_char(out, (char)number);
                continue;

            } else if (next == '%') {
                str += 2;
                out_char(out, '%');
                continue;

            } else if (next == 'u') {
                str += 2;
                uint32_t num = va_arg(ap, uint32_t);
                unsigned_handler(out, num, 10);
                continue;

            } else if (next == 'd') {
                str += 2;
                int num = va_arg(ap, int);
                signed_handler(out, num);
                continue;

            } else if (next == 'x'){
                str += 2;
                uint32_t num = va_arg(ap, uint32_t);
                unsigned_handler(out, num, 16);
                continue;
            } else if (next == 'b'){
                str += 2;
                uint32_t num = va_arg(ap, uint32_t);
                unsigned_handler(out, num, 2);
                continue;
            }
        }

        out_char(out, *str++);
    }

}

