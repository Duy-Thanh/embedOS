// Startup code for ARMv6-M architecture

#include <stdint.h>

extern uint32_t _stack_top;
extern uint32_t _sidata[];
extern uint32_t _sdata[], _edata[];
extern uint32_t _sbss[], _ebss[];

int main(void);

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

    // Copy loop from _sdata to _edata
    for (uint32_t *dst = _sdata; dst < _edata; dst++) {
        *dst = *src++;
    }

    /* Clear .bss to 0 */
    // Simple! Set from _sbss to _ebss to zero
    for (uint32_t *dst = _sbss; dst < _ebss; dst++) {
        *dst = 0;
    }

    main();

    for (;;) {
        /* main khong duoc phep thoat; neu thoat thi dung o day */
    }
}