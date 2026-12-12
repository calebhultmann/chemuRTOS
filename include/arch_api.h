#ifndef ARCH_API_H
#define ARCH_API_H

#include <stdint.h>

void arch_systick_init(uint32_t cpu_hz, uint32_t tick_hz);
void arch_systick_start(void);

uint32_t *arch_task_stack_init(uint32_t *stack_top,
                               void (*entry)(void *), void *arg,
                               void (*exit_fn)(void));

__attribute__((noreturn)) void arch_start_first_task(uint32_t *sp);
void arch_set_exception_priorities(void);
void arch_request_context_switch(void);

uint32_t arch_irq_save(void);
void arch_irq_restore(uint32_t);

#endif