#!/bin/bash

mkdir -p build
arm-none-eabi-gcc -mcpu=cortex-m0 -mthumb -ffreestanding -nostdlib -g -Og -fno-tree-loop-distribute-patterns \
    -Wall -Wextra -Werror -T board/microbit/link.ld \
    -Iinclude \
    arch/armv6m/startup.c arch/armv6m/context.c board/microbit/uart.c \
    drivers/console.c app/main.c \
    -o build/firmware.elf