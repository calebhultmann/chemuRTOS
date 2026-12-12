#include "kernel.h"
#include "kprintf.h"

#include <stdint.h>

static void task_idle(void *arg) {
    (void) arg;
    while (1) {
        __asm volatile (
            "wfi"
        );
    }
}

static void task_a(void *arg) {
    (void) arg;
    uint32_t i = 0;
    while (1) {
        kprintf("A: %u (tick %u)\n", i++, kernel_get_ticks());
        task_delay(250);
    }
}

static void task_b(void *arg) {
    (void) arg;
    uint32_t i = 0;
    while (1) {
        kprintf("B: %u (tick %u)\n", i++, kernel_get_ticks());
        task_delay(1000);
    }
}

int main(void) {
    create_task(task_idle, (void *)0xFFFFFFFF, "idle");
    create_task(task_a, (void *)0xAAAAAAAA, "A");
    create_task(task_b, (void *)0xBBBBBBBB, "B");
    scheduler_start();
}