#include "kernel.h"
#include "kprintf.h"

static void task_a(void *arg) {
    kprintf("task_a running, arg=%x\n", (unsigned int)arg);
    while(1);
}

int main(void) {
    kprintf("main: creating task\n");
    create_task(task_a, (void *)0xAAAAAAAA, "A");
    kprintf("main: starting scheduler\n");
    scheduler_start();
}