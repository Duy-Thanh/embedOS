#!/bin/bash

mkdir -p build
arm-none-eabi-gcc -mcpu=cortex-m0 -mthumb -ffreestanding -nostdlib -g -Og \
    -Wall -Wextra -Werror -T board/microbit/link.ld \
    arch/armv6m/startup.c -o build/firmware.elf