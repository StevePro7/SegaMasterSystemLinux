#ifndef STAGE_MANAGER_H
#define STAGE_MANAGER_H

/*
* Stage phase sequencer. Called once per gameplay frame; ORIG_STAGE_PHASE selects what runs.
*/
void orig_stage_sequencer( void );	/* $050A */

/* Resets the player and stage-marker objects and queues the stage intro jingle. */
void orig_stage_start( void );		/* $06A9 */

#endif//STAGE_MANAGER_H
