/**
 *    Name:        bosses/richard_rose.c
 *    Description: Sir Richard Rose, the last boss
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Dispatches on the boss's state index through a jump table, calling the handler for each state such as
   loading parts, death, or boss entry. */
uint32_t dispatch_richard_rose_state(uint32_t return_value, uint16_t state_index, uint32_t boss)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0299cc, 0x8u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case load_richard_rose_parts_ADDRESS:
		return load_richard_rose_parts(boss);
	case handle_object_death_ADDRESS:
		handle_object_death(boss);
		return return_value;
	case trigger_boss_entry_ADDRESS:
		trigger_boss_entry(boss);
		return return_value;
	case tick_boss_entry_ADDRESS:
		tick_boss_entry(boss);
		return return_value;
	case skip_richard_rose_phase_ADDRESS:
		skip_richard_rose_phase();
		return return_value;
	}
	unreachable();
}

/* Initializes the object with a vertical speed offset, sets the parts table, loads object data from the
   table, sets the initial direction, and increments the animation frame counter. */
uint32_t load_richard_rose_parts(uint32_t object)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	unk_106158 = object;
	io_write16(object + 0x54u, io_read16(object + 0x54u) + 6u);
	io_write32(object + 0x4Cu, 0x3F80Au);
	unk_104318 = 1u;
	a6 = sir_richard_rose_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &a6);
	set_object_initial_direction(object, a6);
	io_write8(object + 0x75u, 0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Handles the object's death by decrementing the frame counter, setting the death state, and playing the
   appropriate sound depending on whether the object is in a special state. */
void handle_object_death(uint32_t object)
{
	uint8_t sound_byte = 0;
	uint32_t ignored = 0;

	io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
	unk_104317 = 1u;
	unk_104308 = 1u;
	if (io_read8(object + 0xC3u) == 0u)
	{
		io_write8(object + 0x2Au, 0xDu);
		io_write8(object + 0x73u, 0u);
		sound_byte = 9u;
		queue_or_play_sound(sound_byte, 0u);
		return;
	}
	unk_104007++;
	io_write8(object + 0x2Au, 0xCu);
	io_write8(object + 0x73u, 0u);
	sound_byte = 0xFEu;
	queue_or_play_sound(sound_byte, 0u);
	sound_byte = 9u;
	queue_or_play_sound(sound_byte, ignored);
}

/* When the boss entry flag is set, increments the boss's counter and starts the boss appearance
   sequence. */
void trigger_boss_entry(uint32_t boss)
{
	if ((unk_104302 & 0x80u) != 0u)
	{
		io_write8(boss + 0x31u, io_read8(boss + 0x31u) + 1u);
		start_boss_appearance(boss);
	}
}

/* Counts down the boss's entry timer with the boss entrance sound number and calls the empty handler. */
void tick_boss_entry(uint32_t boss)
{
	uint8_t sound_number = 0;

	sound_number = 0x92u;
	tick_boss_entry_timer(sound_number, boss);
	skip_richard_rose_phase();
}

/* An empty handler that leaves the object untouched. */
void skip_richard_rose_phase(void)
{
}

/* Decrements the object's timers, then dispatches to the appropriate rider or boss state handler based
   on the object's state byte at offset 0x2A. */
void update_rider_main_state(uint32_t object, uint32_t *p_x_position, uint32_t *p_walk_speed, uint32_t *p_speed_flag, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_count, uint32_t *p_target_slot)
{
	if (io_read8(object + 0x32u) != 0u)
		io_write8(object + 0x32u, io_read8(object + 0x32u) - 1u);
	if (io_read8(object + 0x74u) != 0u)
		io_write8(object + 0x74u, io_read8(object + 0x74u) - 1u);
	*p_x_position &= ~0xFFFFu;
	r65 = *p_x_position;
	r67 = 0xFFDFu;
	*p_speed_flag = (*p_speed_flag & ~0xFFFFu) | 0x10u;
	*p_tile_number = (*p_tile_number & ~0xFFFFu) | 0xFFDFu;
	r74 = *p_tile_number;
	if (io_read8(object + 0x2Bu) != 0u)
		*p_speed_flag = (*p_speed_flag & ~0xFFFFu) | (uint16_t)(0u - *p_speed_flag);
	switch (io_read8(object + 0x2Au))
	{
	case 0:
		r70 = *p_speed_flag;
		dispatch_boss_sequence_state(object, p_x_position, p_walk_speed, p_speed_flag, p_tile_number, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 1:
		r70 = *p_speed_flag;
		update_rider_behaviour(object, p_x_position, p_tile_number, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 2:
		r70 = *p_speed_flag;
		handle_rider_map_state((uint16_t)*p_x_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 3:
		r70 = *p_speed_flag;
		handle_boss_screen_state(object, p_x_position, p_tile_number, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 4:
		r70 = *p_speed_flag;
		handle_boss_vertical_state(object, p_x_position, p_tile_number, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 14:
		r70 = *p_speed_flag;
		handle_rider_direction_state(*p_tile_number, object, p_x_position, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 5:
		r70 = *p_speed_flag;
		handle_rider_facing_knockback(*p_tile_number, object, p_x_position, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 6:
		r70 = *p_speed_flag;
		handle_rider_state_move((uint16_t)*p_x_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 7:
		r70 = *p_speed_flag;
		update_rider_state_animations((uint16_t)*p_x_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 8:
		r70 = *p_speed_flag;
		run_rider_state_machine((uint16_t)*p_x_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 9:
		r70 = *p_speed_flag;
		run_rider_walk_state_machine((uint16_t)*p_x_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 10:
		r70 = *p_speed_flag;
		rider_update_state_animations((uint16_t)*p_x_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 11:
		r70 = *p_speed_flag;
		update_rider_player_state((uint16_t)*p_x_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 12:
		r70 = *p_speed_flag;
		update_rider_enemy_state_dispatch(object, p_x_position, p_walk_speed, p_speed_flag, p_tile_number, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 13:
		r70 = *p_speed_flag;
		update_rider_enemy_state((uint16_t)*p_x_position, *p_tile_number, object, p_walk_speed, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	}
}

/* Dispatches the boss object's state to flash, hit-flash, countdown, wave spawn, or projectile-hit
   handlers. */
void dispatch_boss_sequence_state(uint32_t boss_object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_map_row_count, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_map_flags, uint32_t *p_target_slot)
{
	switch ((uint32_t)(int8_t)io_read8(boss_object + 0x73u))
	{
	case 0:
		trigger_boss_screen_flash(boss_object);
		return;
	case 1:
		clear_hit_flash_frames(boss_object);
		return;
	case 2:
		stop_hit_flash_timer(boss_object);
		return;
	case 3:
		tick_hit_flash_countdown(boss_object);
		return;
	case 4:
		spawn_wave_from_object(boss_object, p_x_position, p_tile_number, p_collision_tile, p_y_distance, p_map_flags, p_target_slot);
		return;
	case 5:
		trigger_hit_flash_frames(boss_object);
		return;
	case 6:
		clear_direction_high_bit(boss_object);
		return;
	case 7:
		decrement_bullet_timer(boss_object);
		return;
	case 8:
		rider_hit_by_projectile(boss_object, p_x_position, p_y_position, p_map_row_count, p_tile_number, p_collision_tile, p_y_distance, p_map_flags, p_target_slot);
		return;
	}
}
