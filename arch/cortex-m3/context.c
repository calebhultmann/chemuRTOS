#include "arch_api.h"

#include <stdint.h>

#include "arch.h"

uint32_t *arch_task_stack_init(uint32_t *stack_top, void (*entry)(void *), void *arg, void (*exit_fn)(void)) {
    uint32_t *sp = stack_top;
    *--sp = 0x01000000;             // xPSR
    *--sp = (uint32_t) entry & ~1u; // PC
    *--sp = (uint32_t) exit_fn;     // LR
    *--sp = 0x12121212;             // r12
    *--sp = 0x03030303;             // r3
    *--sp = 0x02020202;             // r2
    *--sp = 0x01010101;             // r1
    *--sp = (uint32_t)arg;          // r0
    // ========== HARDWARE LINE ==========
    *--sp = 0x11111111;             // r11
    *--sp = 0x10101010;             // r10
    *--sp = 0x09090909;             // r9
    *--sp = 0x08080808;             // r8
    *--sp = 0x07070707;             // r7
    *--sp = 0x06060606;             // r6
    *--sp = 0x05050505;             // r5
    *--sp = 0x04040404;             // r4
    return sp;
}

__attribute__((noreturn)) void arch_start_first_task(uint32_t *sp) {
    __asm volatile(
        "mov r0, %0 \n"
        "svc 0      \n"
        :: "r" (sp) : "r0", "memory"
    );
    
    while(1);
}

void arch_request_context_switch(void) {
    SCB_ICSR = ICSR_PENDSVSET;
    __asm volatile(
        "dsb    \n"
        "isb    \n"
        ::: "memory"
    );
}

static inline uint32_t arch_irq_save(void) {
    uint32_t primask;
    __asm volatile (
        "mrs %0, primask    \n"
        "cpsid i            \n"
        : "=r" (primask) :: "memory"
    );
    return primask;
}

static inline void arch_irq_restore(uint32_t primask) {
    __asm volatile (
        "msr primask, %0    \n"
        :: "r" (primask) : "memory"
    );
}