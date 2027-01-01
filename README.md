# embedOS

Small RTOS for STM32, written from scratch for learning.

- Base chip: STM32F030F4 (Cortex-M0, 16 KB flash, 4 KB RAM)
- Emulator: QEMU microbit
- Design: tasks call the kernel through SVC and use handles