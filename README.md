# 🕹️ chemuRTOS
*A preemptive real-time OS kernel for ARM Cortex-M3 written from scratch in C and Thumb-2 assembly. Runs on QEMU (MPS2-AN385)*

<img src="docs/chemuRTOS_demo.gif" width="40%" alt="chemuRTOS Demo with alternating tasks">

## 💡 Features
 - Preemptive round-robin scheduling driven by SysTick
 - Context switching in PendSV, first-task launch through SVC
 - Static TCB and stack allocation
 - `task_delay(ms)` with an idle task
 - Polled UART driver and freestanding `kprintf(fmt)`
 - HardFault handler with decoded register reporting

## 🔧 Build & Run
Requires `arm-none-eabi-gcc`, `qemu-system-arm`, and `make`.
```sh
make          # build build/chemuRTOS.elf
make run      # run in QEMU, UART output to terminal (quit: Ctrl-A, X)
make debug    # start halted, GDB server on :3333
```
## ⚙️ How it works
  Code is split into `arch/` (Cortex-M3), `board/` (MPS2-AN385), and a portable `kernel/`, which talk only through headers in `include/`; the Makefile enforces those boundaries.
  
  SysTick and `task_yield()` only *request* a switch by pending PendSV. PendSV saves R4–R11 onto the task's stack and calls `kernel_switch_context()`, which stores that stack pointer and returns the next task's. A new task is a hand-built exception frame in the same layout, so starting a task and resuming one are the same operation.

## 📜 References
Here is a list of references and documentation used in the creation of this project:
 - [Cortex-M3 Generic User Guide](https://support.arm.com/documentation/dui0552/a/)
 - [Cortex-M3 Technical Reference Manual](https://www.keil.com/dd/docs/datashts/arm/cortex_m3/r2p0/ddi0337g_cortex_m3_r2p0_trm.pdf)
 - [Application Note 385](https://support.arm.com/documentation/dai0385/d/)
 - [CMSDK Technical Reference Manual](https://support.arm.com/documentation/ddi0479/d)
 - [ARMv7-M Architecture Reference Manual](https://support.arm.com/documentation/ddi0403/d/)
 - [Zero-to-main()](https://interrupt.memfault.com/blog/zero-to-main-1/)
