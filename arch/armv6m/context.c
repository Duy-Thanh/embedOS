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

uint32_t *arch_first_sp;

void SVC_Handler(void);

__attribute__((naked)) void SVC_Handler(void)
{
    __asm volatile(
        ".syntax unified        \n"
        "ldr r0, =arch_first_sp \n" // r0 = variable address
        "ldr r0, [r0]           \n" // r0 = SP value of stack
        "adds r0, #16           \n" // Jump to block where contain R8..R11
        "ldmia r0!, {r4-r7}     \n"
        "mov r8, r4             \n"
        "mov r9, r5             \n"
        "mov r10, r6            \n"
        "mov r11, r7            \n"
        "subs r0, #32           \n" // Return here
        "ldmia r0!, {r4-r7}     \n" // Real R4..R7
        "adds r0, #16           \n" // Skip R8..R11
        "msr psp, r0            \n" // PSP point to hardware
        "ldr r0, =0xFFFFFFFD    \n" // Exit code: goto thread, stop PSP
        "bx r0                  \n"
        ".ltorg                 \n"
    );
}

void arch_start_first_task(uint32_t* sp)
{
    arch_first_sp = sp;
    __asm volatile("cpsie i \n svc 0" ::: "memory");

    for (;;)
    {
        // never reach here
    }
}