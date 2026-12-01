#ifndef MAP_MANAGER_H
#define MAP_MANAGER_H

/*
* $0934: per-frame stage timer. While the stage-active flag ($C177 bit 7) is set it counts
* $C186 down; every $1C2 frames it also runs the $094A stage-counter advance.
*/
void orig_stage_timer( void );		/* $0934 */

/*
* $094A: advances the intro tick (wraps at $10 into the stage index, which wraps at 9 stages,
* or 3 in the bonus round), then runs the $C188 refresh countdown.
*/
void map_advance_stage_counter( void );

#endif//MAP_MANAGER_H
