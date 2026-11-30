/**
 *    Name:        game.h
 *    Description: the game as the ports run it: the board with the assets' data in place of the program's ROM, and
 *                 the decompiled program on it
 *    Version:     0.1.0
 *    Created:     30-11-2026
 *    Modified:    30-11-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The ports (ports/headless) load the assets, reset the game and run it (ssriders/program.h); the program calls
 *    their program_frame_done after each frame's VBLANK events, where they apply the controls and take the frame's
 *    hashes. The program's data is the assets' (game/assets.h). The other regions (game/data.h: the sound
 *    program's, the samples, the tiles and sprites the test mode's MASK ROM CHECK reads, the EEPROM's first
 *    contents) are the port's to fill before the reset: the ROM set's, for now. The game has no video yet.
 */
#ifndef GAME_GAME_H
#define GAME_GAME_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Loads the assets in 'folder': NULL, or what failed */
const char *game_load(const char *folder);

/* The board after its reset with the program's data from the assets, the program at its reset; the test switch held
   if 'service'. With 'sound', its sound board at power on (ssriders/sound_board.h); without it the board's answers
   stand in for the Z80's (runtime/src/machine.c), as in a kref with none of its sound options: the two compare only
   when both have it or neither does. NULL, or what failed */
const char *game_reset(bool service, bool sound);

/* Closes the frame's sound, which the ports call when the frame is done (after their controls) */
void game_end_frame(void);

#ifdef __cplusplus
}
#endif

#endif
