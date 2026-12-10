#include "kernel.h"

#include <stdint.h>
#include <stdbool.h>

#include "config.h"
#include "task.h"

static uint32_t taskStacks[MAX_TASKS][STACK_SIZE_WORDS];

static TCB_t tcbPool[MAX_TASKS];

// should take a function pointer arg? for the actual task to do
TaskID create_task(void (*entry)(void *), void *args, const char *name) {
    TaskID id = -1;

    for (int i = 0; i < MAX_TASKS; i++) {
        if (tcbPool[i].state == TASK_UNUSED) {
            id = i;
        }
    }

    if (id < 0) {
        return id;
    }
    
    TCB task;
    task.name = name;

    
    (void) entry;
    (void) args;
    (void) taskStacks;

    // Set up TCB struct w/ stack
    // Set up exception frame in stack
    // Add to task list

    // set task state to ready
    task.state = TASK_READY;
    
    // return task id? (Is this needed?)
    return id;
}