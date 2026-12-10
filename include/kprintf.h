#ifndef CHEMU_KPRINTF_H
#define CHEMU_KPRINTF_H

#include <stdint.h>

void kputc(char c);
void kputs(const char *c);

void kprintf(const char *fmt, ...);

#endif