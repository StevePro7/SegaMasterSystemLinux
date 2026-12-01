/*
* Transbot sprite objects - C port of TransbotASM/object/sprite_object.inc ($0A40).
* Offsets are the ix+n of the Z80 code.
*/
#include "sprite_object.h"
#include "original_ram.h"

void sprite_object_clear( volatile uint8_t *ix )
{
	ix[ 0 ] &= 0x7f;	/* inactive */
	ix[ 3 ] = 0;
	ix[ 4 ] = 0;
	ix[ 10 ] = 0;
	ix[ 11 ] = 0;
	ix[ 12 ] = 0;
	ix[ 13 ] = 0xe0;	/* Y: below the visible area */
	ix[ 15 ] = 0;
	ix[ 16 ] = 0xf8;	/* X: left of the visible area */
	ix[ 18 ] = 0;
	ix[ 19 ] = 0;
	ix[ 20 ] = 0;
	ix[ 21 ] = 0;
}
