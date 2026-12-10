#ifndef CHEMU_KERNEL_H
#define CHEMU_KERNEL_H

#include <stdint.h>

typedef int32_t TaskID;

void scheduler_start(void);
TaskID create_task(void (*entry)(void *), void *args, const char *name);

#endif