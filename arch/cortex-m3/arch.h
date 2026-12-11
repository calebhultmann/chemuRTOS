#ifndef CHEMU_ARCH_H
#define CHEMU_ARCH_H

#include <stdint.h>

// STCSR - Control and Status Register
//          This configures the SysTick clock, enables the SysTick interrupt,
//          and indicates the counter status
// STRVR - Reload Value Register
//          This provides the wrap value for the counter
// STCVR - Current Value Register
// STCR  - Calibration Value Register
//          This indicates the preload value required for a 10ms (100Hz) system clock.
typedef struct {
    volatile uint32_t CTRL;
    volatile uint32_t LOAD;
    volatile uint32_t VAL;
    volatile uint32_t CALIB;
} SysTick_Registers;

#define SYSTICK_BASE 0xE000E010
#define SysTick ((SysTick_Registers*)SYSTICK_BASE)

// SHPR3 - Systen Handler Priority Register 3
//          [31:24] | [23:16] | [15:8] | [7:0]
//          SysTick   PendSV   Reserved  Debug Monitor
#define SCB_SHPR3 (*(volatile uint32_t *)0xE000ED20u)

#endif