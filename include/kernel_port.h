#ifndef KERNEL_PORT_H
#define KERNEL_PORT_H

#include <stdint.h>

void kernel_tick(void);
uint32_t *kernel_switch_context(uint32_t *saved_sp);

#endif