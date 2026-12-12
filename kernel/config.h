#ifndef CHEMU_CONFIG_H
#define CHEMU_CONFIG_H

// Task Stack Buffers
#define MAX_TASKS           8
#define STACK_SIZE_WORDS    256

// Systick Tick Rate
#define SYSTICK_HZ          1000

// Number of ticks per time slice
#define TIME_SLICE_TICKS    10

#endif