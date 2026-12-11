#ifndef CHEMU_HANDLERS_H
#define CHEMU_HANDLERS_H

#include <stdint.h>

#define SCB_CFSR  (*(volatile uint32_t *)0xE000ED28)
#define SCB_HFSR  (*(volatile uint32_t *)0xE000ED2C)
#define SCB_MMFAR (*(volatile uint32_t *)0xE000ED34)
#define SCB_BFAR  (*(volatile uint32_t *)0xE000ED38)

void hard_fault_report(const uint32_t *frame, uint32_t exc_return);

void reset_handler(void);
// void nmi_handler(void);
void hard_fault_handler(void);
// void mem_management_handler(void);
// void bus_fault_handler(void);
// void usage_fault_handler(void);
void svc_handler(void);
void pendsv_handler(void);
void systick_handler(void);

void default_handler(void);

#endif