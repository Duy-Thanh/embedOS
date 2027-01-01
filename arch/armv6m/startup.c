// Startup code for ARMv6-M architecture

#include <stdint.h>

extern uint32_t _stack_top;
extern uint32_t _sidata[];
extern uint32_t _sdata[], _edata[];
extern uint32_t _sbss[], _ebss[];

/* experimental variables */
volatile uint32_t x = 5;
volatile uint32_t y;

void Reset_Handler(void);

typedef struct
{
    uint32_t *initial_sp;
    void (*reset)(void);
} vector_table_t;

__attribute__((section(".vectors"), used))
static const vector_table_t vectors = {
    .initial_sp = &_stack_top,
    .reset      = Reset_Handler,
};

void Reset_Handler(void)
{
    /* Copy .data from flash to RAM */
    const uint32_t *src = _sidata;
    for (uint32_t *dst = _sdata; dst < _edata; dst++) {
        *dst = *src++;
    }

    /* Clear .bss to 0 */
    for (uint32_t *dst = _sbss; dst < _ebss; dst++) {
        *dst = 0;
    }
    
    volatile uint32_t count = 0;

    for (;;) {
        count = count + 1;
    }
}