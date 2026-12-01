/*
* Differential test driver, built twice from the same source and run in the SDCC Z80 simulator:
*   oracle     - the pristine original Z80 asm (tools/verify/baseline/original_game_z80.s)
*   production - the current dev/ sources (C ports + remaining asm)
* Both run identical pseudo-random RAM states through the routine under test and record a
* checksum of the outcome per trial; run_verify.py compares the two result tables.
*
* -DTEST=n   routine under test      -DTRIALS=n  number of trials (<= 2500)
* -DSEED=n   seed offset             -DDUMP=n    trial whose full outcome is copied to dump_buf
*/
#include <stdint.h>

#ifndef TEST
#define TEST 1
#endif
#ifndef TRIALS
#define TRIALS 1000
#endif
#ifndef SEED
#define SEED 0
#endif
#ifndef DUMP
#define DUMP -1
#endif

#define RB(a) (*(volatile uint8_t *)(a))
#define RW(a) (*(volatile uint16_t *)(a))

typedef struct { uint16_t af, bc, de, hl, ix, iy, fn; } regs_t;
regs_t cg;
void call_asm( void );

/* Entry points: exported by both builds (the oracle copy has its $xxxx labels made global). */
void orig_stage_sequencer( void );
void orig_stage_start( void );
void orig_stage_timer( void );
void orig_screen_setup( void );
void orig_object_update( void );
void orig_scroll_prepare( void );
void orig_map_trigger( void );
void orig_map_next( void );
void orig_spawn_pending( void );
void orig_vblank_columns( void );
void orig_scroll_advance( void );
void orig_input_update( void );
void orig_player_update( void );
void orig_timer_update( void );
void orig_score_update( void );
void orig_hud_update( void );
extern uint8_t LABEL_A40_[];
extern uint8_t LABEL_F99_[];

/* Compared RAM: game variables/objects and the sound command byte. */
#define REGION1 0xc000u
#define REGION1_SIZE 0x0620u
#define REGION2 0xde00u
#define REGION2_SIZE 0x0010u

uint16_t res_s1[ TRIALS ];
uint16_t res_s2[ TRIALS ];
uint8_t dump_buf[ REGION1_SIZE + REGION2_SIZE + 16 ];
volatile uint16_t report_done;

static uint16_t rs;
static uint16_t rnd16( void )
{
	rs ^= rs << 7;
	rs ^= rs >> 9;
	rs ^= rs << 8;
	return rs;
}
static uint8_t rnd8( void ) { return ( uint8_t ) ( rnd16() >> 3 ); }
/* returns 0..n-1 */
static uint8_t pick( uint8_t n ) { return ( uint8_t ) ( ( rnd16() >> 4 ) % n ); }

static uint16_t f1, f2;
static void sum_byte( uint8_t b )
{
	f1 = ( uint16_t ) ( f1 + b + 1 );
	f2 = ( uint16_t ) ( f2 + f1 );
}
static void sum_word( uint16_t w ) { sum_byte( ( uint8_t ) w ); sum_byte( ( uint8_t ) ( w >> 8 ) ); }
static void sum_region( uint16_t a, uint16_t n )
{
	const volatile uint8_t *p = ( const volatile uint8_t * ) a;
	while( n-- ) sum_byte( *p++ );
}

static void fill_random( void )
{
	volatile uint8_t *p = ( volatile uint8_t * ) REGION1;
	uint16_t n = REGION1_SIZE;
	while( n-- ) *p++ = rnd8();
	p = ( volatile uint8_t * ) REGION2;
	n = REGION2_SIZE;
	while( n-- ) *p++ = rnd8();
}

/* Value that is interesting for counters/timers: boundaries most of the time. */
static uint8_t edge8( uint8_t a, uint8_t b, uint8_t c )
{
	switch( pick( 6 ) ) { case 0: return a; case 1: return b; case 2: return c; default: return rnd8(); }
}

/* Biases the object pool ($C3E0, 16 slots) so "any active?" is true or false about equally. */
static void constrain_pool( void )
{
	uint8_t i, mode = pick( 4 );
	for( i = 0; i < 16; i++ )
	{
		volatile uint8_t *o = ( volatile uint8_t * ) ( 0xc3e0u + ( uint16_t ) i * 0x20 );
		if( mode == 0 ) *o &= 0x7f;                 /* all inactive */
		else if( mode == 1 ) { *o &= 0x7f; if( i == ( rs & 15 ) ) *o |= 0x80; }	/* exactly one active */
	}
}

static void constrain_stage( void )
{
	RB( 0xc16f ) = pick( 6 );                       /* phase */
	RB( 0xc170 ) = edge8( 0, 1, 2 );                /* step; random values >2 take the "start" path */
	RW( 0xc171 ) = ( uint16_t ) ( pick( 4 ) == 0 ? rnd16() : pick( 4 ) );	/* timer: 0..3 mostly */
	RB( 0xc15d ) = edge8( 0, 1, 2 );                /* lives */
	RB( 0xc15a ) = edge8( 0x0f, 0x10, 0xff );       /* intro tick */
	RB( 0xc159 ) = edge8( 2, 8, 0 );                /* stage index */
	RB( 0xc188 ) = edge8( 0, 1, 2 );                /* refresh countdown */
	RW( 0xc15f ) = ( uint16_t ) ( pick( 3 ) == 0 ? rnd16() : 0x19 + pick( 3 ) );	/* around the $1A threshold */
	RW( 0xc186 ) = ( uint16_t ) ( pick( 3 ) == 0 ? rnd16() : pick( 3 ) );
	if( pick( 4 ) ) RB( 0xc152 ) |= 0x08;           /* scrolling flag mostly set */
	if( pick( 3 ) == 0 ) RB( 0xc000 ) |= 0x30; else RB( 0xc000 ) = ( uint8_t ) ( ( RB( 0xc000 ) & 0xcf ) | ( pick( 2 ) ? 0x10 : 0x20 ) );
	constrain_pool();
	if( pick( 3 ) == 0 )
	{
		/* targeted: the "turn is over" timer-expiry steps of phase 4/2/3 need several fields to line up */
		RB( 0xc16f ) = pick( 2 ) ? 4 : ( uint8_t ) ( 2 + pick( 2 ) );
		RB( 0xc170 ) = pick( 3 ) ? 1 : 2;
		RW( 0xc171 ) = 1;
		RB( 0xc000 ) = ( uint8_t ) ( ( RB( 0xc000 ) & 0x0f ) | ( pick( 2 ) ? 0x10 : 0x20 ) | ( rnd8() & 0xc0 ) );
		if( pick( 2 ) ) { uint8_t i; for( i = 0; i < 16; i++ ) RB( 0xc3e0u + ( uint16_t ) i * 0x20 ) &= 0x7f; }
	}
}

static void mix_regs( uint16_t mask )
{
	if( mask & 0x0001 ) { sum_byte( ( uint8_t ) ( cg.af & 0xd7 ) ); sum_byte( ( uint8_t ) ( cg.af >> 8 ) ); }	/* F without undocumented bits 3/5 (sz80 does not model them) */
	if( mask & 0x0040 ) sum_byte( ( uint8_t ) ( cg.af & 0x40 ) );	/* Z flag only */
	if( mask & 0x0002 ) sum_word( cg.bc );
	if( mask & 0x0004 ) sum_word( cg.de );
	if( mask & 0x0008 ) sum_word( cg.hl );
	if( mask & 0x0010 ) sum_word( cg.ix );
	if( mask & 0x0020 ) sum_word( cg.iy );
}

static void capture( uint16_t t, uint16_t regmask )
{
	f1 = 0; f2 = 0;
	sum_region( REGION1, REGION1_SIZE );
	sum_region( REGION2, REGION2_SIZE );
	mix_regs( regmask );
	res_s1[ t ] = f1;
	res_s2[ t ] = f2;
	if( t == ( uint16_t ) DUMP )
	{
		uint16_t i;
		for( i = 0; i < REGION1_SIZE; i++ ) dump_buf[ i ] = RB( REGION1 + i );
		for( i = 0; i < REGION2_SIZE; i++ ) dump_buf[ REGION1_SIZE + i ] = RB( REGION2 + i );
		i = REGION1_SIZE + REGION2_SIZE;
		dump_buf[ i + 0 ] = ( uint8_t ) cg.af; dump_buf[ i + 1 ] = ( uint8_t ) ( cg.af >> 8 );
		dump_buf[ i + 2 ] = ( uint8_t ) cg.bc; dump_buf[ i + 3 ] = ( uint8_t ) ( cg.bc >> 8 );
		dump_buf[ i + 4 ] = ( uint8_t ) cg.de; dump_buf[ i + 5 ] = ( uint8_t ) ( cg.de >> 8 );
		dump_buf[ i + 6 ] = ( uint8_t ) cg.hl; dump_buf[ i + 7 ] = ( uint8_t ) ( cg.hl >> 8 );
		dump_buf[ i + 8 ] = ( uint8_t ) cg.ix; dump_buf[ i + 9 ] = ( uint8_t ) ( cg.ix >> 8 );
		dump_buf[ i + 10 ] = ( uint8_t ) cg.iy; dump_buf[ i + 11 ] = ( uint8_t ) ( cg.iy >> 8 );
	}
}

static void rand_regs( void )
{
	cg.af = rnd16(); cg.bc = rnd16(); cg.de = rnd16(); cg.hl = rnd16(); cg.ix = rnd16(); cg.iy = rnd16();
}

#if TEST == 6
/* Whole-game soak: boots like screen_game_screen_load() (stage 1, one player) and then runs
* one gameplay frame per "trial": the interrupt-time updates, then the main-loop updates, exactly
* as game_screen.c orders them. Every frame's RAM state is compared. */
static void soak_boot( void )
{
	volatile uint8_t *p;
	uint16_t n;
	for( p = ( volatile uint8_t * ) 0xc100, n = 0x520; n; n-- ) *p++ = 0;
	for( p = ( volatile uint8_t * ) 0xd000, n = 0x0f02; n; n-- ) *p++ = 0;
	RB( 0xc001 ) = 0;
	RB( 0xc00c ) = 0;
	RB( 0xc002 ) = 0xff;
	RB( 0xc000 ) = 0x50;
	RB( 0xc100 ) = 0x0f;
	orig_screen_setup();
	orig_stage_start();
	RB( 0xc16e ) = 1;
}
static void soak_frame( void )
{
	if( RB( 0xc00c ) < 0x0f ) RB( 0xc00c )++;
	RB( 0xc181 ) &= 0x7f;
	orig_vblank_columns();
	orig_scroll_advance();
	orig_input_update();
	orig_player_update();
	orig_timer_update();
	orig_score_update();
	orig_hud_update();
	orig_stage_timer();
	orig_object_update();
	orig_stage_sequencer();
	orig_scroll_prepare();
	orig_map_trigger();
	orig_map_next();
	orig_spawn_pending();
}
#endif

void main( void )
{
	uint16_t t;

#if TEST == 6
	soak_boot();
#endif

	for( t = 0; t < TRIALS; t++ )
	{
		rs = ( uint16_t ) ( 0x1234u + ( uint16_t ) ( t + SEED ) * 0x9e37u );
		if( rs == 0 ) rs = 1;
		rnd16(); rnd16();
#if TEST != 6
		fill_random();
		rand_regs();
#endif

#if TEST == 1		/* orig_stage_sequencer */
		constrain_stage();
		orig_stage_sequencer();
		capture( t, 0 );
#elif TEST == 2		/* orig_stage_start */
		orig_stage_start();
		capture( t, 0 );
#elif TEST == 3		/* orig_stage_timer */
		constrain_stage();
		RB( 0xc177 ) = ( uint8_t ) ( pick( 4 ) ? ( RB( 0xc177 ) | 0x80 ) : ( RB( 0xc177 ) & 0x7f ) );
		orig_stage_timer();
		capture( t, 0 );
#elif TEST == 4		/* $0A40 object clear: IX = a pool slot; all but A/F preserved, A = 0, Z set */
		cg.ix = ( uint16_t ) ( 0xc300u + ( uint16_t ) pick( 25 ) * 0x20 );
		cg.fn = ( uint16_t ) LABEL_A40_;
		call_asm();
		capture( t, 0x003f );
#elif TEST == 5		/* $0F99 any-active scan: HL = first slot, B = count; result = Z flag, HL kept */
		constrain_pool();
		cg.hl = ( uint16_t ) ( 0xc3e0u + ( uint16_t ) pick( 8 ) * 0x20 );
		cg.bc = ( uint16_t ) ( ( cg.bc & 0x00ff ) | ( ( uint16_t ) ( 1 + pick( 16 ) ) << 8 ) );
		cg.fn = ( uint16_t ) LABEL_F99_;
		call_asm();
		capture( t, 0x0040 | 0x0008 | 0x0010 | 0x0020 );
#elif TEST == 6		/* gameplay soak */
		soak_frame();
		capture( t, 0 );
#endif
		if( t == ( uint16_t ) DUMP ) break;
	}
	report_done = 0xd00e;
	__asm__( "halt" );
}
