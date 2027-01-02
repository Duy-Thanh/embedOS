#include "arch.h"

static void task_exit(void)
{
    for (;;)
    {
        // task must not return
    }
}

uint32_t *arch_stack_init(uint32_t *stack_top, void (*entry)(void *), void *arg)
{
    uint32_t *sp = stack_top;

    *--sp = 0x01000000u;                    // xPSR: bit Thumb
    *--sp = (uint32_t)entry & ~1u;          // PC
    *--sp = (uint32_t)task_exit;            // LR
    *--sp = 0;                              // R12
    *--sp = 0;                              // R3
    *--sp = 0;                              // R2
    *--sp = 0;                              // R1
    *--sp = (uint32_t)arg;                  // R0

    // Get: R11 -> R4
    for (int i = 0; i < 8; i++)
    {
        *--sp = 0;
    }

    return sp;
}