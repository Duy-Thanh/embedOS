#include "arch.h"
#include "console.h"

static uint32_t stack_a[64] __attribute__((aligned(8)));
uint32_t *sp_a;

static void task_a(void *arg)
{
    (void)arg;
    for (;;)
    {
        // loop
    }
}

int main(void)
{
    console_init();
    console_puts("Hello from embedOS!\n");

    sp_a = arch_stack_init(&stack_a[64], task_a, (void *)0x1234);
    console_puts("stack ready!\n");

    for (;;) 
    {
        // Loop...
    }
}