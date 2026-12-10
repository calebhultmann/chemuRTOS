#include "arch_api.h"
#include "board_api.h"
#include "kernel_port.h"
#include "kernel.h"

#include "config.h"
#include "task.h"

TCB_t *volatile current_task;

__attribute__((noreturn)) void scheduler_start(void) {
    // set exception priorities
    arch_systick_init(board_cpu_hz(), SYSTICK_HZ);

    // Pick first task
    for (int i = 0; i < MAX_TASKS; i++) {
        if (tcbPool[i].state == TASK_READY) {
            current_task = &tcbPool[i];
            break;
        }
    }

    // What to do if no ready tasks?

    arch_systick_start();

    arch_start_first_task(current_task->stackPointer);

    while(1);
}

void kernel_tick(void) {
    // Pause current task
    // resume next ready task
    // pend pendsv
}