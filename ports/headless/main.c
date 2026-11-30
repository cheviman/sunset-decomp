/**
 *    Name:        main.c
 *    Description: runs the game with no screen or sound, with the controls a script drives, and writes hashes of
 *                 every frame in the formats tools/core/konami/reference/kref writes
 *    Version:     0.1.0
 *    Created:     30-11-2026
 *    Modified:    30-11-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Usage: ssriders_game_headless [--frames N] [--hashes FILE] [--sound-hashes FILE] [--script FILE] [--service]
 *                                  [--assets FOLDER] [--rom FOLDER] [--dump FRAME ... --dump-dir DIR]
 *           ssriders_game_headless --assets-check [--assets FOLDER] [--rom FOLDER]
 *    The program's data is its assets (game/assets.h), the files tools/data_assets.py writes: --assets, or the
 *    folder 'assets'. The other regions (the sound program, the samples, the tiles, the sprites, the EEPROM's
 *    first contents) are the ROM set's for now, --rom or the folder 'rom'; once it is read, the program's ROM is
 *    cleared, so that nothing of it can be read by mistake.
 *
 *    --assets-check compares every byte the assets give with the ROM set's program, says what differs and runs
 *    nothing.
 *
 *    The board runs with frame timing (ssriders/frame.h), as a kref built with it does by default; the script is
 *    applied when each VBLANK starts, and the hashes are kref's ("FRAME HASH": ssriders_state_hash; with
 *    --sound-hashes, "FRAME SAMPLES RAM", the sound board's), so the two compare line by line. The sound board only
 *    runs with --sound-hashes, as kref's only does with its sound options, with which the Z80's answers are its
 *    own: --hashes compares with a kref that has them too, or with one that has none when this has none.
 *
 *    --dump writes the board's memories at the end of those frames into --dump-dir's folder as kref --dump does
 *    (FRAME_work_ram.bin, in the order of the addresses, and the palette, the tile RAM and the sprite RAM), to
 *    compare them. --service holds the test switch.
 */
#include "game/assets.h"
#include "game/data.h"
#include "game/extract.h"
#include "game/game.h"
#include "ssriders/machine.h"
#include "ssriders/program.h"
#include "ssriders/script.h"
#include "ssriders/sound_board.h"

#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define USAGE "Usage: ssriders_game_headless [--frames N] [--hashes FILE] [--sound-hashes FILE] [--script FILE]" \
	" [--service] [--assets FOLDER] [--rom FOLDER] [--dump FRAME ... --dump-dir DIR] [--assets-check]\n"
#define DUMPS_MAX 64

static uint64_t frames_wanted = 600;
static FILE *hashes;
static FILE *sound_hashes;
static ssriders_script *script;
static uint64_t dumps[DUMPS_MAX];
static int dump_count;
static const char *dump_dir = ".";

/* The board's memories into dump_dir, a file each, as kref --dump writes them */
static void dump_memories(void)
{
	uint8_t work_ram[SSRIDERS_WORK_RAM_SIZE];
	const struct { const char *name; const void *data; size_t size; } memories[] = {
		{ "work_ram", work_ram, sizeof(work_ram) },
		{ "palette", ssriders_board.palette, sizeof(ssriders_board.palette) },
		{ "tile_ram", ssriders_board.tile_ram, sizeof(ssriders_board.tile_ram) },
		{ "sprite_ram", ssriders_board.sprite_ram, sizeof(ssriders_board.sprite_ram) },
	};

	for (uint32_t offset = 0; offset < SSRIDERS_WORK_RAM_SIZE; offset++)
		work_ram[offset] = *ssriders_work_ram_byte(SSRIDERS_WORK_RAM + offset);
	for (size_t index = 0; index < sizeof(memories) / sizeof(memories[0]); index++)
	{
		char path[1024];
		FILE *file;

		snprintf(path, sizeof(path), "%s/%" PRIu64 "_%s.bin", dump_dir, ssriders_board.frame, memories[index].name);
		file = fopen(path, "wb");
		if (!file)
		{
			fprintf(stderr, "%s: cannot be written\n", path);
			exit(1);
		}
		fwrite(memories[index].data, 1, memories[index].size, file);
		fclose(file);
	}
}

static void on_frame_done(void)
{
	/* the controls change when the VBLANK starts, then the frame's state is taken */
	if (script)
		ssriders_script_apply(script, ssriders_board.frame);
	game_end_frame();
	if (hashes)
		fprintf(hashes, "%" PRIu64 " %016" PRIx64 "\n", ssriders_board.frame, ssriders_state_hash());
	if (sound_hashes)
		fprintf(sound_hashes, "%" PRIu64 " %016" PRIx64 " %016" PRIx64 "\n", ssriders_board.frame,
			ssriders_sound_samples_hash(), ssriders_sound_state_hash());
	for (int index = 0; index < dump_count; index++)
		if (dumps[index] == ssriders_board.frame)
		{
			dump_memories();
			break;
		}
	if (ssriders_board.frame >= frames_wanted)
		program_stop();
}

static FILE *open_output(const char *path)
{
	FILE *file = fopen(path, "w");

	if (!file)
	{
		fprintf(stderr, "%s: cannot be written\n", path);
		exit(1);
	}
	return file;
}

/* Every byte the assets give against the ROM set's program */
static int check_assets(void)
{
	uint32_t first = 0;
	const char *name = "";
	size_t given = 0;
	const size_t differ = assets_compare(game_program, GAME_PROGRAM_SIZE, &first, &name, &given);

	printf("the program's data: %u pieces, %u bytes, %u differ from the ROM set's", (unsigned)assets_count(),
		(unsigned)given, (unsigned)differ);
	if (differ)
		printf(" (the first at %06X, in %s)", (unsigned)first, name);
	printf("\n");
	return differ ? 1 : 0;
}

int main(int argc, char **argv)
{
	const char *hashes_path = NULL, *sound_hashes_path = NULL, *script_path = NULL;
	const char *assets = "assets", *rom = "rom", *problem;
	bool frames_given = false, service = false, assets_check = false;

	for (int index = 1; index < argc; index++)
	{
		if (strcmp(argv[index], "--frames") == 0 && index + 1 < argc)
		{
			frames_wanted = strtoull(argv[++index], NULL, 10);
			frames_given = true;
		}
		else if (strcmp(argv[index], "--hashes") == 0 && index + 1 < argc)
			hashes_path = argv[++index];
		else if (strcmp(argv[index], "--sound-hashes") == 0 && index + 1 < argc)
			sound_hashes_path = argv[++index];
		else if (strcmp(argv[index], "--script") == 0 && index + 1 < argc)
			script_path = argv[++index];
		else if (strcmp(argv[index], "--assets") == 0 && index + 1 < argc)
			assets = argv[++index];
		else if (strcmp(argv[index], "--rom") == 0 && index + 1 < argc)
			rom = argv[++index];
		else if (strcmp(argv[index], "--service") == 0)
			service = true;
		else if (strcmp(argv[index], "--assets-check") == 0)
			assets_check = true;
		else if (strcmp(argv[index], "--dump") == 0 && index + 1 < argc)
			while (index + 1 < argc && argv[index + 1][0] != '-' && dump_count < DUMPS_MAX)
				dumps[dump_count++] = strtoull(argv[++index], NULL, 10);
		else if (strcmp(argv[index], "--dump-dir") == 0 && index + 1 < argc)
			dump_dir = argv[++index];
		else
		{
			fprintf(stderr, USAGE);
			return 1;
		}
	}
	if ((problem = game_rom_set_load(rom)) != NULL)
	{
		fprintf(stderr, "The ROM set in %s cannot be read: %s\n", rom, problem);
		return 1;
	}
	if ((problem = game_load(assets)) != NULL)
	{
		fprintf(stderr, "The game's assets in %s cannot be read: %s\n", assets, problem);
		return 1;
	}
	if (assets_check)
		return check_assets();
	memset(game_program, 0, sizeof(game_program));    /* (the program's data is the assets') */
	if ((problem = game_reset(service, sound_hashes_path != NULL)) != NULL)
	{
		fprintf(stderr, "The game does not start: %s\n", problem);
		return 1;
	}
	if (script_path)
	{
		char error[256];

		script = ssriders_script_load(script_path, error, sizeof(error));
		if (!script)
		{
			fprintf(stderr, "%s\n", error);
			return 1;
		}
		if (!frames_given && ssriders_script_frames(script))
			frames_wanted = ssriders_script_frames(script);
		ssriders_script_apply(script, 0);
	}
	if (hashes_path)
		hashes = open_output(hashes_path);
	if (sound_hashes_path)
		sound_hashes = open_output(sound_hashes_path);

	program_frame_done = on_frame_done;
	program_run();

	if (hashes)
		fclose(hashes);
	if (sound_hashes)
		fclose(sound_hashes);
	if (script)
		ssriders_script_free(script);
	printf("frames:            %" PRIu64 "\n", program_frames());
	printf("interrupts taken:  %u\n", (unsigned)program_interrupts());
	printf("started again:     %u\n", (unsigned)program_restarts());
	printf("sound commands:    %u\n", (unsigned)ssriders_board.sound_irqs);
	printf("watchdog resets:   %u\n", (unsigned)ssriders_board.watchdog_resets);
	printf("unmapped reads:    %u\n", (unsigned)ssriders_board.unmapped);
	printf("unknown 053990:    %u\n", (unsigned)ssriders_board.protection_unknown);
	return 0;
}
