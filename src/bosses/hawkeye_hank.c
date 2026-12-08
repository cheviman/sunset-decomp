/**
 *    Name:        bosses/hawkeye_hank.c
 *    Description: Hawkeye Hank Hatfield
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Dispatches Hawkeye Hank's state to the matching handler, such as initializing parts, stepping, ticking
   entry, or doing nothing. */
uint32_t dispatch_hawkeye_hank_state(uint32_t return_value, uint16_t state_index, uint32_t boss)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_02785c, 0x8u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case init_hawkeye_hank_parts_ADDRESS:
		return init_hawkeye_hank_parts(boss);
	case hawkeye_hank_step_ADDRESS:
		hawkeye_hank_step(boss);
		return return_value;
	case tick_hawkeye_hank_entry_ADDRESS:
		tick_hawkeye_hank_entry(boss);
		return return_value;
	case skip_hawkeye_hank_state_ADDRESS:
		skip_hawkeye_hank_state();
		return return_value;
	}
	unreachable();
}

/* Initializes Hawkeye Hank's hatfield parts by loading object data from a table, setting the initial
   direction, and starting the boss appearance. */
uint32_t init_hawkeye_hank_parts(uint32_t boss)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(boss + 0x4Cu, 0x3BD4Cu);
	a6 = hawkeye_hank_hatfield_parts_ADDRESS;
	load_object_data_from_table(boss, &d4, &ignored, &a6);
	set_object_initial_direction(boss, a6);
	io_write8(boss + 0x75u, 0u);
	io_write16(boss + 0x50u, io_read16(boss + 0x50u) + 8u);
	io_write8(boss + 0x31u, io_read8(boss + 0x31u) + 1u);
	start_boss_appearance(boss);
	return d4;
}

/* Steps the Hawkeye Hank boss state, decrementing its counter and setting its state to 3 when the step
   is not yet done, or resetting the entry state when it is. */
void hawkeye_hank_step(uint32_t boss)
{
	uint8_t sound_byte = 0;

	if (io_read8(boss + 0x43u) == 0u)
	{
		io_write8(boss + 0x31u, 1u);
		io_write16(boss + 0xAu, 2u);
		tick_hawkeye_hank_entry(boss);
		return;
	}
	io_write8(boss + 0x31u, io_read8(boss + 0x31u) - 1u);
	unk_104317 = 1u;
	unk_104308 = 1u;
	unk_104007++;
	io_write8(boss + 0x2Au, 3u);
	io_write8(boss + 0x73u, 0u);
	io_write8(boss + 6u, 0x40u);
	io_write8(boss + 0x86u, 0x40u);
	io_write8(boss + 0x106u, 0x40u);
	io_write8(boss + 0x186u, 0x40u);
	sound_byte = 0xFEu;
	queue_or_play_sound(sound_byte, 0u);
	tick_hawkeye_hank_entry(boss);
}

/* Ticks the boss entry timer for Hawkeye Hank and plays the stored entrance sound when it expires. */
void tick_hawkeye_hank_entry(uint32_t boss)
{
	uint8_t sound_number = 0;

	sound_number = 0x87u;
	tick_boss_entry_timer(sound_number, boss);
	skip_hawkeye_hank_state();
}

/* An empty handler that does nothing; the enemy's state uses it as a no-op or placeholder. */
void skip_hawkeye_hank_state(void)
{
}
