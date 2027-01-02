#ifndef ARCH_H
#define ARCH_H

#include <stdint.h>

uint32_t *arch_stack_init(uint32_t* stack_top,
                          void (*entry)(void *),
                          void *arg);

#endif