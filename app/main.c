#include "console.h"

int main(void)
{
    console_init();
    console_puts("Hello from embedOS!\n");

    for (;;) 
    {
        // Loop...
    }
}