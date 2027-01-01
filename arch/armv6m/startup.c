// Startup code for ARMv6-M architecture

#include <stdint.h>

extern uint32_t _stack_top;

void Reset_Handler(void);

typedef struct {
    uint32_t *initial_sp;
    void (*reset)(void);
} vector_table_t;

__attribute__((section(".vectors"), used))
static const vector_table_t vectors = {
    .initial_sp = &_stack_top,
    .reset      = Reset_Handler,
};

void Reset_Handler(void) {
    volatile uint32_t count = 0;

    for (;;) {
        count = count + 1;
    }
}