#include "console.h"

void console_puts(const char *s)
{
    while (*s != '\0')
    {
        if (*s == '\n')
        {
            console_putc('\r');
        }

        console_putc(*s++);
    }
}