/*
* Transbot map manager - C port of TransbotASM/engine/map_manager.inc ($0934, $094A).
* ($0817, $0835 and $097B are still Z80 code.)
*/
#include "map_manager.h"
#include "../object/original_ram.h"

/* $0955 (al_p4_2): $C188 counts down; every $48 calls $C185 bit 7 is raised. */
static void map_refresh_countdown( void )
{
	ORIG_BYTE( 0xc188 ) = ( uint8_t ) ( ORIG_BYTE( 0xc188 ) - 1 );
	if( ORIG_BYTE( 0xc188 ) == 0 )
	{
		ORIG_BYTE( 0xc188 ) = 0x48;
		ORIG_BYTE( 0xc185 ) |= 0x80;
	}
}

void map_advance_stage_counter( void )	/* $094A */
{
	uint8_t tick = ( uint8_t ) ( ORIG_STAGE_TICK + 1 );
	uint8_t index;

	if( tick < 0x10 )
	{
		ORIG_STAGE_TICK = tick;
	}
	else
	{
		ORIG_STAGE_TICK = 0;
		index = ( uint8_t ) ( ORIG_STAGE_INDEX + 1 );
		if( index >= ( ( ORIG_SCROLL_FLAGS & SCROLL_FLAG_BONUS ) ? 3 : 9 ) )
		{
			index = 0;
		}
		ORIG_STAGE_INDEX = index;
	}

	map_refresh_countdown();
}

void orig_stage_timer( void )	/* $0934 */
{
	uint16_t countdown;

	if( !( ORIG_BYTE( 0xc177 ) & 0x80 ) )
	{
		return;
	}

	countdown = ( uint16_t ) ( ORIG_WORD( 0xc186 ) - 1 );
	ORIG_WORD( 0xc186 ) = countdown;
	if( countdown != 0 )
	{
		map_refresh_countdown();	/* jr nz,$0955: skips the tick advance */
		return;
	}

	ORIG_WORD( 0xc186 ) = 0x01c2;
	map_advance_stage_counter();	/* the Z80 code falls straight through into $094A */
}
