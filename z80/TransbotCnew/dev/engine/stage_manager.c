/*
* Transbot stage phase sequencer - C port of TransbotASM/engine/stage_manager.inc ($050A-$0816).
*
* ORIG_STAGE_PHASE ($C16F) indexes the phase table below and ORIG_STAGE_STEP ($C170) is the
* sub-step inside a phase. Phase and object names are inferred from behaviour; the numbers in
* the comments are the original Z80 addresses.
*/
#include "stage_manager.h"
#include "map_manager.h"
#include "pool_manager.h"
#include "../object/original_ram.h"
#include "../object/sprite_object.h"

#define OBJ_PLAYER     0xc300u	/* object slot 0 */
#define OBJ_STAGE_MARK 0xc4c0u
#define OBJ_POOL_START 0xc3e0u	/* first of the 16 slots scanned by $0F99 */
#define OBJ_POOL_COUNT 0x10

#define PHASE_COUNT    6

/* Per-player saved state ($C200 = player 1, $C220 = player 2): $C152 flag bit then $C153-$C167. */
#define PLAYER1_SAVE   0xc200u
#define PLAYER2_SAVE   0xc220u
#define PLAYER_SAVE_SIZE 0x16u

/* Same as Z80 LDIR: forward byte copy. */
static void copy_ram( uint16_t dst, uint16_t src, uint16_t size )
{
	while( size-- )
	{
		ORIG_BYTE( dst++ ) = ORIG_BYTE( src++ );
	}
}

/* Z80 "ld hl,(nn) / dec hl / ld (nn),hl / ld a,l / or h": returns non-zero once the countdown hits 0. */
static uint8_t stage_timer_expired( void )
{
	uint16_t timer = ( uint16_t ) ( ORIG_STAGE_TIMER - 1 );

	ORIG_STAGE_TIMER = timer;
	return timer == 0;
}

void orig_stage_start( void )	/* $06A9 */
{
	ORIG_BYTE( OBJ_STAGE_MARK + 0 ) = 0xc0;
	ORIG_BYTE( OBJ_STAGE_MARK + 2 ) = 0x50;
	ORIG_BYTE( OBJ_PLAYER + 0 ) = 0x80;
	ORIG_BYTE( OBJ_PLAYER + 2 ) = 0x00;
	ORIG_BYTE( 0xc31f ) = 0x03;
	ORIG_SOUND_COMMAND = 0x95;
	ORIG_STAGE_TIMER = 0x0120;
}

/* $0692: (re)activate the player object, keeping its low three bits. */
static void stage_setup_player( void )
{
	volatile uint8_t *iy = ORIG_OBJ( OBJ_PLAYER );

	iy[ 0 ] = ( iy[ 0 ] & 0x07 ) | 0x80;
	iy[ 13 ] = 0x60;
	iy[ 16 ] = 0x08;
}

/* $051F: once the scroll has advanced $1A, bring in the stage marker object. */
static void stage_phase_scroll_wait( void )
{
	volatile uint8_t *iy;

	if( ORIG_SCROLL_DISTANCE < 0x001a )
	{
		return;
	}
	if( !( ORIG_SCROLL_FLAGS & SCROLL_FLAG_SCROLLING ) )
	{
		return;
	}
	iy = ORIG_OBJ( OBJ_STAGE_MARK );
	if( iy[ 0 ] & 0x80 )
	{
		return;
	}
	iy[ 0 ] = 0x80;
	iy[ 2 ] = 0x0e;
	ORIG_SCROLL_DISTANCE = 0;
}

/* $0547: stage intro. Step 0 sets everything up, then waits out ORIG_STAGE_TIMER. */
static void stage_phase_intro( void )
{
	if( ORIG_STAGE_STEP != 1 )
	{
		ORIG_STAGE_STEP = 1;
		ORIG_BYTE( 0xc5e0 ) = 0x80;
		ORIG_BYTE( 0xc600 ) = 0x80;
		ORIG_BYTE( 0xc5ff ) = 0x30;
		ORIG_BYTE( 0xc61f ) = 0x30;
		ORIG_SCROLL_FLAGS |= SCROLL_FLAG_SCROLLING;
		map_advance_stage_counter();
		stage_setup_player();
		ORIG_MODE_FLAGS |= MODE_FLAG_INPUT;
	}

	if( !stage_timer_expired() )
	{
		return;
	}

	ORIG_STAGE_PHASE = 0;
	ORIG_STAGE_STEP = 0;
	ORIG_BYTE( 0xc18b ) = 0;
	ORIG_BYTE( 0xc31f ) = 0;
	sprite_object_clear( ORIG_OBJ( OBJ_STAGE_MARK ) );

	ORIG_BYTE( 0xc177 ) = 0x80;	/* $05B9 */
	ORIG_BYTE( 0xc178 ) = 0x01;
	ORIG_BYTE( 0xc179 ) = 0x00;
	ORIG_WORD( 0xc186 ) = 0x012c;
	ORIG_BYTE( 0xc188 ) = 0x48;

	ORIG_SOUND_COMMAND = ( ORIG_SCROLL_FLAGS & SCROLL_FLAG_BONUS ) ? 0x84 : 0x83;
}

/*
* $05BC (kind 1) / $05F3 (kind 2): stage clear. Waits for the object pool to drain, flags the
* player object ($C31F) with kind, and when it answers with bit 7 swaps the stage position
* between the two players' slots and restarts the phase sequence.
*/
static void stage_phase_clear( uint8_t kind )
{
	uint8_t step = ORIG_STAGE_STEP;
	uint16_t saved;

	if( step != 1 && step != 2 )
	{
		ORIG_STAGE_STEP = 1;
		ORIG_BYTE( 0xc177 ) &= 0x7f;
		ORIG_SCROLL_FLAGS &= ( uint8_t ) ~SCROLL_FLAG_SCROLLING;
		step = 1;
	}

	if( step == 1 )
	{
		if( pool_any_active( ORIG_OBJ( OBJ_POOL_START ), OBJ_POOL_COUNT ) )
		{
			return;
		}
		ORIG_STAGE_STEP = 2;
		ORIG_BYTE( 0xc31f ) = kind;
	}

	if( !( ORIG_BYTE( 0xc31f ) & 0x80 ) )
	{
		return;
	}
	ORIG_STAGE_STATE = ( kind == 1 ) ? 2 : 1;

	/* $0636: swap the word at $C159 (stage index/tick) with the one at $C15B. */
	saved = ORIG_WORD( 0xc159 );
	ORIG_WORD( 0xc159 ) = ORIG_WORD( 0xc15b );
	ORIG_WORD( 0xc15b ) = saved;

	ORIG_STAGE_STEP = 0;
	ORIG_STAGE_PHASE = 0;
	ORIG_STAGE_TIMER = 0x0001;
	ORIG_SOUND_COMMAND = 0x00;
}

/* $064F: spawn the object in $C3E0 (type $12) once the pool is empty. */
static void stage_phase_spawn( void )
{
	volatile uint8_t *ix;

	if( pool_any_active( ORIG_OBJ( OBJ_POOL_START ), OBJ_POOL_COUNT ) )
	{
		return;
	}
	ORIG_SCROLL_FLAGS &= ( uint8_t ) ~SCROLL_FLAG_SCROLLING;

	ix = ORIG_OBJ( OBJ_POOL_START );
	ix[ 0 ] = 0x82;
	ix[ 22 ] = 0x04;
	ix[ 2 ] = 0x12;
	ix[ 13 ] = 0x70;
	ix[ 16 ] = 0xd0;
	ix[ 4 ] = 0x4b;
	ix[ 31 ] = 0x09;
	ix[ 20 ] = 0x00;
	ix[ 21 ] = 0x01;
	ix[ 29 ] = 0x10;
	ix[ 23 ] = 0;
	ORIG_STAGE_PHASE = 0;
}

/* $07FF: common tail after a death or a player switch; restarts the stage or, in demo mode, raises $C18D bit 7. */
static void stage_restart( void )
{
	uint8_t previous = ORIG_BYTE( 0xc174 );

	ORIG_BYTE( 0xc174 ) = 0xe0;
	ORIG_BYTE( 0xc175 ) = previous;
	ORIG_STAGE_STEP = 0;

	if( ORIG_MODE_FLAGS & MODE_FLAG_DEMO )
	{
		ORIG_BYTE( 0xc18d ) |= 0x80;	/* same as the Z80 routine at $2543, still used by $2519 */
	}
	else
	{
		orig_stage_start();
	}
}

/*
* $06CE (player 1) / $075F (player 2): the active player lost a life. Once the pool has drained,
* counts the life off; with lives left and the other player out the stage restarts, otherwise the
* turn passes to the other player (saving this player's state and loading theirs). With no
* lives left it waits $78 frames, then ends the game ($C003 = $85) or passes the turn.
*/
static void stage_phase_player_lost( void )
{
	uint8_t second;
	uint8_t own_alive;
	uint8_t other_alive;
	uint8_t step;

	if( pool_any_active( ORIG_OBJ( OBJ_POOL_START ), OBJ_POOL_COUNT ) )
	{
		return;
	}
	ORIG_MODE_FLAGS &= ( uint8_t ) ~MODE_FLAG_INPUT;

	second = ( ORIG_MODE_FLAGS & MODE_FLAG_PLAYER2 ) != 0;
	own_alive = second ? MODE_FLAG_P2_ALIVE : MODE_FLAG_P1_ALIVE;
	other_alive = second ? MODE_FLAG_P1_ALIVE : MODE_FLAG_P2_ALIVE;

	step = ORIG_STAGE_STEP;
	if( step == 1 )
	{
		/* $0747 / $07C5 */
		if( !stage_timer_expired() )
		{
			return;
		}
		if( !( ORIG_MODE_FLAGS & other_alive ) )
		{
			ORIG_GAME_STATE = 0x85;	/* $0811 */
			return;
		}
		ORIG_STAGE_STEP = 2;
		return;
	}

	if( step != 2 )
	{
		ORIG_HUD_REFRESH_B = 1;
		ORIG_HUD_REFRESH_A = 1;
		ORIG_LIVES = ( uint8_t ) ( ORIG_LIVES - 1 );
		if( ORIG_LIVES == 0 )
		{
			ORIG_MODE_FLAGS &= ( uint8_t ) ~own_alive;
			ORIG_STAGE_STEP = 1;
			ORIG_STAGE_TIMER = 0x0078;
			return;
		}
		if( !( ORIG_MODE_FLAGS & other_alive ) )
		{
			/* $07F1: restart this player's stage from phase 1 */
			ORIG_STAGE_PHASE = 1;
			ORIG_STAGE_STATE = 0;
			stage_restart();
			return;
		}
	}

	/* $072B / $079D: hand the turn to the other player. */
	if( second )
	{
		ORIG_MODE_FLAGS = ( uint8_t ) ( ( ORIG_MODE_FLAGS & ~MODE_FLAG_PLAYER2 ) | MODE_FLAG_PLAYER1 );
		ORIG_BYTE( OBJ_PLAYER + 1 ) = 0x00;
		ORIG_PLAYER_PALETTE = 0x81;
	}
	else
	{
		ORIG_MODE_FLAGS = ( uint8_t ) ( ( ORIG_MODE_FLAGS & ~MODE_FLAG_PLAYER1 ) | MODE_FLAG_PLAYER2 );
		ORIG_BYTE( OBJ_PLAYER + 1 ) = 0x01;
		ORIG_PLAYER_PALETTE = 0x82;
	}
	ORIG_HUD_REFRESH_B = 1;
	ORIG_HUD_REFRESH_A = 1;

	{
		uint16_t save_to = second ? PLAYER2_SAVE : PLAYER1_SAVE;
		uint16_t load_from = second ? PLAYER1_SAVE : PLAYER2_SAVE;

		ORIG_BYTE( save_to ) = ORIG_SCROLL_FLAGS & SCROLL_FLAG_BONUS;
		copy_ram( save_to + 1, 0xc153, 0x15 );
		copy_ram( 0xc152, load_from, PLAYER_SAVE_SIZE );
	}

	/* $07DD */
	ORIG_STAGE_STATE = ( ORIG_SCROLL_FLAGS & SCROLL_FLAG_BONUS ) ? 2 : 1;
	ORIG_STAGE_PHASE = 0;
	stage_restart();
}

void orig_stage_sequencer( void )	/* $050A */
{
	switch( ORIG_STAGE_PHASE )
	{
	case 0:		stage_phase_scroll_wait();	break;
	case 1:		stage_phase_intro();		break;
	case 2:		stage_phase_clear( 1 );		break;
	case 3:		stage_phase_clear( 2 );		break;
	case 4:		stage_phase_player_lost();	break;
	case 5:		stage_phase_spawn();		break;
	default:	break;	/* the Z80 jump table has no entry for these: undefined in the original */
	}
}
