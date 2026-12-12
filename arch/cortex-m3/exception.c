#include "arch_api.h"
#include "kernel_port.h"
#include "kprintf.h"

#include <stdint.h>

#include "handlers.h"
#include "arch.h"

// Set PendSV and Systick to lowest priority
// This ensures a context switch only ever interrupts a running
// task and not another interrupt, as well as ensuring a tick
// never interrupts a time-sensitive interrupt
void arch_set_exception_priorities(void) {
    SCB_SHPR3 |= (0xFFu << 24) | (0xFFu << 16);
}

void hard_fault_report(const uint32_t *frame, uint32_t exc_return) {
    // TODO: Make custom/nice formatting
    //          depends on the print formatting of each item in the frame
    kprintf("\n*** HARD FAULT OCCURRED ***\n");
    kprintf("PC  %x   LR  %x   xPSR  %x\n", frame[6], frame[5], frame[7]);
    kprintf("R0  %x   R1  %x   R2  %x   R3  %x   R12  %x\n",
                frame[0], frame[1], frame[2], frame[3], frame[4]);
    kprintf("CFSR  %x   HFSR  %x   EXC_RETURN  %x", SCB_CFSR, SCB_HFSR, exc_return);
    if (SCB_CFSR & (1u << 7)) kprintf("MMFAR  %x", SCB_MMFAR);
    if (SCB_CFSR & (1u << 15)) kprintf("BFAR  %x", SCB_BFAR);    
    
    while(1);
}

__attribute__((naked)) void hard_fault_handler(void) {
    __asm volatile(
        "tst lr, #4          \n" // EXC_RETURN bit 2: 0 = MSP, 1 = PSP
        "ite eq              \n"
        "mrseq r0, msp       \n" // Set stack frame to MSP
        "mrsne r0, psp       \n" // Set stack frame to PSP
        "mov r1, lr          \n"
        "b hard_fault_report \n"
    );
}

__attribute__((naked)) void svc_handler(void) {
    __asm volatile(
        "ldr r0, [sp]           \n" // acquire psp from main stack
        "ldr r1, =_stack        \n" // load default stack pointer
        "msr msp, r1            \n" // reset msp
        "ldm r0!, {r4-r11}      \n" // pop r4-r11
        "msr psp, r0            \n" // load psp
        "ldr lr, =0xFFFFFFFD    \n" // set EXC_RETURN = psp
        "bx lr                  \n"
    );
}

__attribute__((naked)) void pendsv_handler(void) {
    __asm volatile(
        "mrs r0, psp                \n" // store psp in r0
        "stmdb r0!, {r4-r11}        \n" // push r4-r11 to psp
        "cpsid i                    \n" // disable interrupts
        "bl  kernel_switch_context  \n" // r0 is old sp for arg, and new sp for return
        "cpsie i                    \n" // enable interrupts
        "ldm r0!, {r4-r11}          \n" // pop r4-r11
        "msr psp, r0                \n" // load psp
        "ldr lr, =0xFFFFFFFD        \n" // set EXC_RETURN = psp
        "bx lr                      \n"
    );
}

void systick_handler(void) {
    kernel_tick();
}

void default_handler(void) {
    while(1);
}