#ifndef CHEMU_TASK_H
#define CHEMU_TASK_H

#include <stdint.h>

#include "config.h"

typedef enum {
    TASK_UNUSED,
    TASK_READY,
    TASK_RUNNING,
    TASK_BLOCKED,
    TASK_SUSPENDED
} TaskState;

typedef struct TCB {
    volatile uint32_t* stackPointer;
    volatile TaskState state;
    const char* name;
} TCB_t;

extern TCB_t *volatile current_task;

extern TCB_t tcbPool[MAX_TASKS];

#endif