#include "board_api.h"

#include <stdarg.h>
#include <stdint.h>
#include <stdbool.h>

#include "kprintf.h"

void kputc(char c) {
    board_putc(c);
}

void kputs(const char *s) {
    while (*s) {
        kputc(*s);
        s++;
    }
}

static void kprint_uint(uint32_t num) {
    char buf[32];
    int i = 0;

    const char *digits = "0123456789";
    if (num == 0) {
        kputc('0');
        return;
    }

    while (num > 0) {
        buf[i++] = digits[num % 10];
        num /= 10;
    }

    while (i > 0) {
        kputc(buf[--i]);
    }
}

static void kprint_int(int32_t num) {
    if (num == 0) {
        kputc('0');
        return;
    }
    
    uint32_t unum = num;
    if (num < 0) {
        kputc('-');
        unum = 0u - unum;
    }

    kprint_uint(unum);
}

static void kprint_hex(uint32_t num, bool upper) {
    char buf[32];
    int i = 0;
    const char *digits = upper ? "0123456789ABCDEF" : "0123456789abcdef";

    if (num == 0) {
        kputc('0');
        return;
    }

    while (num > 0) {
        buf[i++] = digits[num % 16];
        num /= 16;
    }

    while (i > 0) {
        kputc(buf[--i]);
    }
}

void kprintf(const char *fmt, ...) {
    va_list args;
    va_start (args, fmt);

    for (const char *p = fmt; *p != '\0'; p++) {
        if (*p != '%') {
            kputc(*p);
            continue;
        }

        p++;
        if (*p == '\0') break;

        /*  %f / %lf — floating-point / double
            %p — pointer address */
        switch (*p) {
            case '%':
                kputc('%');
                break;
            case 's':
                kputs(va_arg(args, char*));
                break;
            case 'u':
                kprint_uint((uint32_t)va_arg(args, unsigned int));
                break;
            case 'd':
            case 'i':
                kprint_int((int32_t)va_arg(args, int));
                break;
            case 'x':
                kprint_hex((uint32_t)va_arg(args, unsigned int), false);
                break;
            case 'X':
                kprint_hex((uint32_t)va_arg(args, unsigned int), true);
                break;
            case 'c':
                kputc((char)va_arg(args, int));
                break;
            default:
                kputc('%');
        }
    }

    va_end(args);
}