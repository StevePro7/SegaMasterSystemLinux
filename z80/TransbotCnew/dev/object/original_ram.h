#ifndef ORIGINAL_RAM_H
#define ORIGINAL_RAM_H

#include <stdint.h>

/*
* The ported original routines address fixed RAM ($C000-$C61F, decode buffer at
* $D000). The link places SDCC's own variables at $C620 so the two never overlap.
*
* On the console (_CONSOLE) build there is no fixed RAM, so the same addresses are
* mapped onto orig_host_ram[] ($C000-$DFFF) and the ported code runs unchanged.
*/
#define ORIGINAL_RAM_START 0xc100u
#define ORIGINAL_RAM_SIZE  0x0520u
#define ORIGINAL_WORK_RAM_START 0xd000u
#define ORIGINAL_WORK_RAM_SIZE  0x0f02u

#ifdef _CONSOLE
#define ORIG_HOST_RAM_BASE 0xc000u
#define ORIG_HOST_RAM_SIZE 0x2000u
extern uint8_t orig_host_ram[ ORIG_HOST_RAM_SIZE ];
#define ORIG_PTR(address)  ((volatile uint8_t *)&orig_host_ram[ (address) - ORIG_HOST_RAM_BASE ])
#define ORIG_WORD(address) (*(volatile uint16_t *)ORIG_PTR(address))
#else
#define ORIG_PTR(address)  ((volatile uint8_t *)(address))
#define ORIG_WORD(address) (*(volatile uint16_t *)(address))
#endif

#define ORIG_BYTE(address) (*ORIG_PTR(address))

/*
* Variable names below are inferred from how the original code uses them (the
* disassembly only has $Cxxx addresses); where the role is a best guess it says so.
*/
#define ORIG_MODE_FLAGS      ORIG_BYTE(0xc000)  /* bit2 input, bit3 demo, bit4 1P pad, bit5 2P pad, bit6 P1 in game, bit7 P2 in game */
#define ORIG_FRAME_READY     ORIG_BYTE(0xc001)
#define ORIG_PAD_DETECT      ORIG_BYTE(0xc002)
#define ORIG_GAME_STATE      ORIG_BYTE(0xc003)  /* low nibble: state index; bit6 initialised; bit7 set with new state */
#define ORIG_FRAME_COUNTER   ORIG_BYTE(0xc00c)
#define ORIG_SECRET_FLAGS    ORIG_BYTE(0xc100)
#define ORIG_SAT_FLAGS       ORIG_BYTE(0xc181)  /* bit7: sprite buffers ready for upload */
#define ORIG_SCROLL_X_BOTTOM ORIG_BYTE(0xc145)
#define ORIG_SCROLL_X_TOP    ORIG_BYTE(0xc14f)
#define ORIG_SCROLL_FLAGS    ORIG_BYTE(0xc152)  /* bit3 scrolling, bit5 bonus, bit7 redraw */
#define ORIG_STAGE_STATE     ORIG_BYTE(0xc16e)

/* Stage sequencer ($050A) */
#define ORIG_HUD_REFRESH_A   ORIG_BYTE(0xc13e)  /* set to 1 on life lost / player switch (best guess: HUD refresh) */
#define ORIG_HUD_REFRESH_B   ORIG_BYTE(0xc13f)
#define ORIG_SCROLL_DISTANCE ORIG_WORD(0xc15f)  /* 16-bit scroll progress; $051F waits for >= $1A */
#define ORIG_STAGE_INDEX     ORIG_BYTE(0xc159)  /* advances when ORIG_STAGE_TICK wraps at $10 ($094A) */
#define ORIG_STAGE_TICK      ORIG_BYTE(0xc15a)
#define ORIG_LIVES           ORIG_BYTE(0xc15d)  /* lives of the active player; the other player's copy is saved in the $C200/$C220 blocks */
#define ORIG_PLAYER_PALETTE  ORIG_BYTE(0xc168)
#define ORIG_STAGE_PHASE     ORIG_BYTE(0xc16f)  /* index into the $050A phase table */
#define ORIG_STAGE_STEP      ORIG_BYTE(0xc170)  /* sub-step inside the current phase */
#define ORIG_STAGE_TIMER     ORIG_WORD(0xc171)  /* frame countdown used between steps */
#define ORIG_SOUND_COMMAND   ORIG_BYTE(0xde00)  /* music/SFX command for the sound driver */

#define SCROLL_FLAG_SCROLLING 0x08
#define SCROLL_FLAG_BONUS  0x20

#define MODE_FLAG_INPUT     0x04
#define MODE_FLAG_DEMO      0x08
#define MODE_FLAG_PLAYER1   0x10
#define MODE_FLAG_PLAYER2   0x20
#define MODE_FLAG_P1_ALIVE  0x40
#define MODE_FLAG_P2_ALIVE  0x80

/*
* Object slots are 32 bytes in $C300-$C61F. Fields are addressed by the same
* ix+n offsets the Z80 code uses: +0 flags (bit7 active), +2 type, +3 state.
*/
#define OBJECT_SIZE 0x20
#define ORIG_OBJ(address) ORIG_PTR(address)

#endif//ORIGINAL_RAM_H
