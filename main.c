#include "kernel.h"
#include "kprintf.h"

static void task_a(void *arg) {
    (void) arg;
    int i = 0;
    while (1) {
        kprintf("A: %d\n", i++);
        //task_yield();
    }
}

static void task_b(void *arg) {
    (void) arg;
    int i = 0;
    while (1) {
        kprintf("B: %d\n", i++);
        //task_yield();
    }
}

int main(void) {
    create_task(task_a, (void *)0xAAAAAAAA, "A");
    create_task(task_b, (void *)0xBBBBBBBB, "B");
    scheduler_start();
}