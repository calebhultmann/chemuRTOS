#include "arch_api.h"
#include "board_api.h"
#include "kernel_port.h"
#include "kernel.h"
#include "kprintf.h"

#include "config.h"
#include "task.h"

TCB_t *volatile current_task = 0;
static unsigned int slice_ticks = 0;
static volatile uint32_t ticks = 0;

__attribute__((noreturn)) void scheduler_start(void) {
    arch_set_exception_priorities();
    arch_systick_init(board_cpu_hz(), SYSTICK_HZ);

    for (int i = 0; i < MAX_TASKS; i++) {
        if (tcbPool[i].state == TASK_READY) {
            current_task = &tcbPool[i];
            break;
        }
    }

    if (current_task == 0) {
        kprintf("scheduler_start: no tasks ready\n");
        while(1);
    }
    

    arch_systick_start();

    arch_start_first_task(current_task->stackPointer);

    while(1);
}

uint32_t *kernel_switch_context(uint32_t *saved_sp) {
    current_task->stackPointer = saved_sp;
    uint32_t idx = (uint32_t)(current_task - tcbPool);
    
    for (int i = 1; i <= MAX_TASKS; i++) {
        TCB_t *t = &tcbPool[(idx + i) % MAX_TASKS];
        
        if (t->state == TASK_READY) {
            current_task = t;
            break;
        }
    }

    return current_task->stackPointer;
}

void task_yield(void) {
    arch_request_context_switch();
}

void task_delay(uint32_t ms) {
    uint32_t s = arch_irq_save();
    current_task->wakeUpTick = ticks + ms;
    current_task->state = TASK_BLOCKED;
    arch_irq_restore(s);
    task_yield();
}

void kernel_tick(void) {
    ticks++;

    // Wake up scheduled blocked tasks
    for (int i = 0; i < MAX_TASKS; i++) {
        TCB_t *t = &tcbPool[i];
        if (t->state == TASK_BLOCKED) {
            if ((int32_t)(ticks - t->wakeUpTick) >= 0) {
                t->state = TASK_READY;
            }
        }
    }

    if (++slice_ticks >= TIME_SLICE_TICKS) {
        slice_ticks = 0;
        arch_request_context_switch();
    }
}

uint32_t kernel_get_ticks(void) {
    return ticks;
}