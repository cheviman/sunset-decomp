/**
 *    Name:        frame.h
 *    Description: where the Sunset Riders program waits for its next frame, for the tools that run it with frame
 *                 timing
 *    Version:     0.1.0
 *    Created:     30-11-2026
 *    Modified:    30-11-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The program does a frame's work in its VBLANK handler (001EF2) and in the jobs the frames leave in a queue,
 *    which its main loop (001554-00158C) runs: the pointer at 104014 is the next one, and a negative word there
 *    means there is none. At 00157E the loop reads that word: when it is negative the program has nothing to do
 *    until the next VBLANK. With frame timing (kref --timing frames, and the game) instructions take no time, and
 *    the board moves on to its next frame only there: the frames come where the program has finished its work, as
 *    on a board fast enough never to lag. The whole boot, hundreds of frames at the board's pace, comes before the
 *    first one. What else the program waits for is the EEPROM's and the Z80's, whose time machine.h says.
 *
 *    One wait more needs a frame and is not here yet: the test switch held at power on, which the boot waits to be
 *    let go (00170A-001724, once it has reset the EEPROM) and the controls change only at a frame. Until then a run
 *    that gets there stops (kref: "the program no longer reaches its frame loop"; the game: runtime/src/
 *    game_program.c's watchdog).
 */
#ifndef SSRIDERS_FRAME_H
#define SSRIDERS_FRAME_H

#include "ssriders/machine.h"

#include <stdbool.h>
#include <stdint.h>

#define SSRIDERS_FRAME_WAIT    0x00157Eu    /* move.w (A0), D1: the main loop reads the next job */
#define SSRIDERS_JOB_QUEUE     0x104014u    /* the pointer to it (104540-1046FF) */

/* The word at the head of the queue: a job, or a negative word when there is none */
static inline uint16_t ssriders_next_job(void)
{
	const uint32_t queue = (uint32_t)ssriders_read16(SSRIDERS_JOB_QUEUE, 0xFFFFu) << 16
		| ssriders_read16(SSRIDERS_JOB_QUEUE + 2u, 0xFFFFu);

	return ssriders_read16(queue & 0xFFFFFEu, 0xFFFFu);
}

/* True when the main loop, at SSRIDERS_FRAME_WAIT, finds no job */
static inline bool ssriders_frame_idle(void)
{
	return (ssriders_next_job() & 0x8000u) != 0;
}

#endif
