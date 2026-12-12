#ifndef CHEMU_KERNEL_H
#define CHEMU_KERNEL_H

#include <stdint.h>

typedef int32_t TaskID;

__attribute__((noreturn)) void scheduler_start(void);
TaskID create_task(void (*entry)(void *), void *arg, const char *name);
void task_yield(void);
void task_delay(uint32_t ms);
uint32_t kernel_get_ticks(void);
#endif