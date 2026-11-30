/**
 *    Name:        game.c
 *    Description: the game as the ports run it: the board with the assets' data in place of the program's ROM, and
 *                 the decompiled program on it
 *    Version:     0.1.0
 *    Created:     30-11-2026
 *    Modified:    30-11-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#include "game/game.h"

#include "game/assets.h"
#include "ssriders/machine.h"
#include "ssriders/program.h"
#include "ssriders/sound_board.h"

static bool g_sound;

const char *game_load(const char *folder)
{
	return assets_load(folder);
}

const char *game_reset(bool service, bool sound)
{
	const char *problem;

	ssriders_reset();
	if (service)
		ssriders_board.test_switch = 0;
	g_sound = sound;
	if (sound)
	{
		/* (its program's data is the ROM set's image, as its reset adds up the whole program: sound_board.c) */
		if ((problem = ssriders_sound_init()) != NULL)
			return problem;
		ssriders_sound_attach();
	}
	return program_reset();
}

void game_end_frame(void)
{
	if (g_sound)
		ssriders_sound_end_frame(ssriders_board.cycles);
}
