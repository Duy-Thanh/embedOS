#include <stdint.h>
#include "console.h"

#define REG(addr)       (*(volatile uint32_t *)(addr))

#define UART0_BASE      0x40002000u
#define UART_STARTTX    REG(UART0_BASE + 0x008)
#define UART_TXDRDY     REG(UART0_BASE + 0x11C)
#define UART_ENABLE     REG(UART0_BASE + 0x500)
#define UART_PSELTXD    REG(UART0_BASE + 0x50C)
#define UART_TXD        REG(UART0_BASE + 0x51C)
#define UART_BAUDRATE   REG(UART0_BASE + 0x524)

void console_init(void)
{
    UART_PSELTXD = 24; // Pin of microbit is P0.24
    UART_BAUDRATE = 0x01D7E000u; // 115200
    UART_ENABLE = 4; // Enable UART
    UART_STARTTX = 1; // Begin to broadcast
}

void console_putc(char c)
{
    UART_TXDRDY = 0;
    UART_TXD = (uint32_t)c;
    while (UART_TXDRDY == 0) {
        /* wait for sent */
    }
}