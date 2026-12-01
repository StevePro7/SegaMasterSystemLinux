#ifndef SPRITE_OBJECT_H
#define SPRITE_OBJECT_H

#include <stdint.h>

/* $0A40: deactivate an object slot and reset its state, timers and position to the off-screen defaults. */
void sprite_object_clear( volatile uint8_t *ix );

#endif//SPRITE_OBJECT_H
