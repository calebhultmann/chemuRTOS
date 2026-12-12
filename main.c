#include "kernel.h"
#include "kprintf.h"

#include <stdint.h>

static void task_a(void *arg) {
    (void) arg;
    uint32_t i = 0;
    while (1) {
        kprintf("A: %u (tick %u)\n", i++, kernel_get_ticks());
        uint32_t start = kernel_get_ticks();
        while ((kernel_get_ticks() - start) < 200u) {};
        //task_yield();
    }
}

static void task_b(void *arg) {
    (void) arg;
    uint32_t i = 0;
    while (1) {
        kprintf("B: %u (tick %u)\n", i++, kernel_get_ticks());
        uint32_t start = kernel_get_ticks();
        while ((kernel_get_ticks() - start) < 200u) {};
        //task_yield();
    }
}

int main(void) {
    create_task(task_a, (void *)0xAAAAAAAA, "A");
    create_task(task_b, (void *)0xBBBBBBBB, "B");
    scheduler_start();
}