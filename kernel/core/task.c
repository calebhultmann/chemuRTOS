#include "kernel.h"
#include "kprintf.h"

#include <stdint.h>
#include <stdbool.h>

#include "config.h"
#include "task.h"

static uint32_t taskStacks[MAX_TASKS][STACK_SIZE_WORDS];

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

    uint32_t *sp = &taskStacks[id][STACK_SIZE_WORDS];
    *--sp = 0x01000000;             // xPSR
    *--sp = (uint32_t) entry & ~1u; // PC
    *--sp = (uint32_t) task_exit;   // LR
    *--sp = 0x12121212;             // r12
    *--sp = 0x03030303;             // r3
    *--sp = 0x02020202;             // r2
    *--sp = 0x01010101;             // r1
    *--sp = (uint32_t)arg;          // r0
    *--sp = 0x11111111;             // r11
    *--sp = 0x10101010;             // r10
    *--sp = 0x09090909;             // r9
    *--sp = 0x08080808;             // r8
    *--sp = 0x07070707;             // r7
    *--sp = 0x06060606;             // r6
    *--sp = 0x05050505;             // r5
    *--sp = 0x04040404;             // r4

    task->stackPointer = sp;
    task->state = TASK_READY;
    
    return id;
}