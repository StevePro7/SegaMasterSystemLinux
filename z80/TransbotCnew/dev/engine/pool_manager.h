#ifndef POOL_MANAGER_H
#define POOL_MANAGER_H

#include <stdint.h>

/* $0F99: 1 if any of count consecutive 32-byte object slots from first is active (bit 7 of +0), else 0. */
uint8_t pool_any_active( const volatile uint8_t *first, uint8_t count );

#endif//POOL_MANAGER_H
