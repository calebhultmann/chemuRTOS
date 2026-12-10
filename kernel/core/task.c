#include "kernel.h"
#include "kprintf.h"
#include "arch_api.h"

#include <stdint.h>
#include <stdbool.h>

#include "config.h"
#include "task.h"

static uint32_t taskStacks[MAX_TASKS][STACK_SIZE_WORDS] __attribute__((aligned(8)));

static TCB_t tcbPool[MAX_TASKS];

static void task_exit(void) {
    kprintf("task returned from entry function\n");
    while(1);
}

// should take a function pointer arg? for the actual task to do
TaskID create_task(void (*entry)(void *), void *arg, const char *name) {
    TaskID id = -1;

    for (int i = 0; i < MAX_TASKS; i++) {
        if (tcbPool[i].state == TASK_UNUSED) {
            id = i;
            break;
        }
    }

    if (id < 0) {
        return id;
    }
    
    TCB_t *task = &tcbPool[id];
    task->name = name;
    task->stackPointer = arch_task_stack_init(&taskStacks[id][STACK_SIZE_WORDS],
                                              entry, arg, task_exit);
    task->state = TASK_READY;
    
    return id;
}