/*
* Transbot object pool - C port of TransbotASM/engine/pool_manager.inc ($0F99).
* ($0F87, the pointer-table variant, is still Z80 code.)
*/
#include "pool_manager.h"
#include "../object/original_ram.h"

/*
* The Z80 loop is "bit 7,(hl) / djnz": a count of 0 scans 256 slots, and when no slot is
* active the routine leaves Z set. do/while keeps both behaviours.
*/
uint8_t pool_any_active( const volatile uint8_t *first, uint8_t count )
{
	do
	{
		if( first[ 0 ] & 0x80 )
		{
			return 1;
		}
		first += OBJECT_SIZE;
	} while( --count );

	return 0;
}
