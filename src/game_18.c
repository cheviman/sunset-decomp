/**
 *    Name:        game_18.c
 *    Description: the game's functions, part 18 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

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

/* When the screen flash flag is set, activates the flash and advances the object's animation state. */
void trigger_boss_screen_flash(uint32_t object)
{
	uint32_t a1 = 0;

	if (unk_1060AD != 0u)
	{
		a1 = unk_10615C;
		r49 = a1;
		mem_write8(a1 + 0x42u, 1u);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	}
}

/* Clears the hit flash bit from all eight animation frame entries and resets their tile data, then
   advances the object's state. */
void clear_hit_flash_frames(uint32_t object)
{
	uint32_t a1 = 0;

	a1 = unk_10615C;
	if ((mem_read8(a1 + 0x96u) & 4u) != 0u)
	{
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
		io_write8(object + 0x196u, io_read8(object + 0x196u) & ~4u);
		io_write8(object + 0x216u, io_read8(object + 0x216u) & ~4u);
		io_write8(object + 6u, 0x20u);
		io_write8(object + 0x86u, 0x20u);
		io_write8(object + 0x106u, 0x20u);
		io_write8(object + 0x186u, 0x20u);
		io_write8(object + 0x206u, 0x20u);
		io_write8(object + 0x286u, 0x20u);
		io_write8(object + 0x306u, 0x20u);
		io_write8(object + 0x386u, 0x20u);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	}
	r49 = a1;
}

/* Stops the hit flash countdown by clearing the flash bit from all animation frame entries and advancing
   the object's state. */
void stop_hit_flash_timer(uint32_t object)
{
	if ((io_read8(object + 0x96u) & 4u) != 0u)
	{
		io_write8(object + 0x72u, 0x42u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
		io_write8(object + 0x196u, io_read8(object + 0x196u) & ~4u);
		io_write8(object + 0x216u, io_read8(object + 0x216u) & ~4u);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	}
}

/* Decrements the hit flash countdown timer and when it reaches one, sets the facing direction and
   advances the object's state. */
void tick_hit_flash_countdown(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x13u, 1u);
		io_write8(object + 0x16u, 0u);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	}
}

/* Checks the wave flag on the object, clears it on all sub-entities, increments the spawn counter, and
   spawns the next wave of enemies. */
void spawn_wave_from_object(uint32_t object, uint32_t *p_sub_state, uint32_t *p_spawn_data, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_table_address)
{
	uint32_t spawn_data = *p_spawn_data;
	uint32_t extend = 0;
	uint32_t entity = 0, ignored = 0, ignored_2 = 0, table_address = 0;

	if ((io_read8(object + 0x96u) & 4u) == 0u)
		return;
	io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
	io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
	io_write8(object + 0x196u, io_read8(object + 0x196u) & ~4u);
	io_write8(object + 0x216u, io_read8(object + 0x216u) & ~4u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	entity = object;
	table_address = child_script_029c7c_ADDRESS;
	spawn_wave_from_entity(entity, p_sub_state, &spawn_data, p_speed_x, p_speed_y, p_speed_z, &ignored, &ignored_2, p_table_address, &table_address, &extend);
	*p_spawn_data = (*p_spawn_data & 0xFFFF0000u) | (spawn_data & 0xFFFFu);
}

/* When the hit flash bit is set, activates the flash and sets all eight animation frame entries to tile
   data 8, then advances the object's state. */
void trigger_hit_flash_frames(uint32_t object)
{
	uint32_t a1 = 0;

	if ((io_read8(object + 0x96u) & 4u) != 0u)
	{
		a1 = unk_10615C;
		r49 = a1;
		mem_write8(a1 + 0x42u, 1u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
		io_write8(object + 0x196u, io_read8(object + 0x196u) & ~4u);
		io_write8(object + 0x216u, io_read8(object + 0x216u) & ~4u);
		io_write8(object + 6u, 8u);
		io_write8(object + 0x86u, 8u);
		io_write8(object + 0x106u, 8u);
		io_write8(object + 0x186u, 8u);
		io_write8(object + 0x206u, 8u);
		io_write8(object + 0x286u, 8u);
		io_write8(object + 0x306u, 8u);
		io_write8(object + 0x386u, 8u);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	}
}

/* When the direction flag is set, clears the high bit from all eight animation frame direction bytes,
   resets the flash timer, and advances the object's state. */
void clear_direction_high_bit(uint32_t object)
{
	uint32_t a1 = 0;

	a1 = unk_10615C;
	if ((mem_read8(a1 + 0x16u) & 4u) != 0u)
	{
		io_write8(object + 2u, io_read8(object + 2u) & 0x7Fu);
		io_write8(object + 0x82u, io_read8(object + 0x82u) & 0x7Fu);
		io_write8(object + 0x102u, io_read8(object + 0x102u) & 0x7Fu);
		io_write8(object + 0x182u, io_read8(object + 0x182u) & 0x7Fu);
		io_write8(object + 0x202u, io_read8(object + 0x202u) & 0x7Fu);
		io_write8(object + 0x282u, io_read8(object + 0x282u) & 0x7Fu);
		io_write8(object + 0x302u, io_read8(object + 0x302u) & 0x7Fu);
		io_write8(object + 0x382u, io_read8(object + 0x382u) & 0x7Fu);
		io_write8(object + 0x72u, 0x30u);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	}
	r49 = a1;
}

/* Decrements the object's bullet timer and, when it reaches one, sets the animation bit, adjusts the
   animation frame, and moves the object to its next state. */
void decrement_bullet_timer(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 2u, io_read8(object + 2u) | 0x80u);
		io_write8(object + 0x82u, io_read8(object + 0x82u) | 0x80u);
		io_write8(object + 0x102u, io_read8(object + 0x102u) | 0x80u);
		io_write8(object + 0x182u, io_read8(object + 0x182u) | 0x80u);
		io_write8(object + 0x202u, io_read8(object + 0x202u) | 0x80u);
		io_write8(object + 0x282u, io_read8(object + 0x282u) | 0x80u);
		io_write8(object + 0x302u, io_read8(object + 0x302u) | 0x80u);
		io_write8(object + 0x382u, io_read8(object + 0x382u) | 0x80u);
		io_write8(object + 0x13u, 3u);
		io_write8(object + 0x16u, 0u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + 0x60u);
		io_write8(object + 3u, io_read8(object + 3u) & 0xEFu);
		io_write8(object + 3u, io_read8(object + 3u) | 0x20u);
		io_write16(object + 0x7Cu, 0xFF00u);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	}
}

/* Handles a rider being hit by a projectile, loading a new map block and resetting the object's state. */
void rider_hit_by_projectile(uint32_t object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_map_row_count, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_map_flags, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d7 = 0, ignored = 0, source_pointer = 0, y_position = 0;

	*p_x_position |= r65 & 0xFF00u;
	*p_y_position = (*p_y_position & ~0xFFFFu) | (r67 & 0xFFFFu);
	update_rider_map_direction((uint16_t)*p_x_position, (uint16_t)*p_y_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_map_flags, &ignored);
	*p_map_flags = (*p_map_flags & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = *p_map_flags;
	y_position = (uint16_t)r67;
	check_sprite_collision(*p_tile_number, object, 0u, p_collision_tile, p_y_distance, p_map_flags, &y_position, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		return;
	}
	io_write16(object + 0x7Cu, 0u);
	unk_104318 = 0u;
	io_write8(object + 0x60u, io_read8(object + 0x60u) | 0x40u);
	source_pointer = data_029df2_ADDRESS;
	*p_map_flags = 0x68u;
	d7 = 0x20u;
	load_map_block_with_source(source_pointer, p_x_position, p_y_position, p_map_row_count, p_tile_number, p_y_distance, p_map_flags, &d7, p_target_slot);
	generate_random_object_speed(d7, object);
	io_write8(object + 0x2Au, 1u);
	io_write8(object + 0x73u, 0u);
}

/* Generates a random seed, masks and adjusts it into a speed or direction value, and stores the result
   in the object's byte at offset 0x32. */
uint32_t generate_random_object_speed(uint32_t seed, uint32_t object)
{
	seed = generate_random_seed(seed);
	seed = seed & ~0xE0u;
	io_write8(object + 0x32u, seed);
	seed = (seed & ~0xFFu) | unk_104310;
	seed = seed & ~0xF0u;
	seed = (seed & ~0xFFu) | (uint8_t)(seed - 0xFu);
	seed = (seed & ~0xFFu) | (uint8_t)(0u - seed);
	seed = (seed & ~0xFFFFu) | (uint16_t)(seed + 8u);
	io_write8(object + 0x32u, seed);
	return seed;
}

/* Updates the rider's map animations and dispatches behaviour based on the state byte and a visibility
   flag. */
void update_rider_behaviour(uint32_t object, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_state_value, uint32_t *p_target_slot)
{
	uint32_t x_position = *p_x_position;
	uint16_t d7 = 0, y_position = 0;
	uint32_t d6 = 0, ignored = 0;

	x_position |= r65 & 0xFF00u;
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations((uint16_t)x_position, y_position, *p_tile_number, object, p_collision_tile, p_y_distance, &d6, &ignored, p_target_slot);
	if ((io_read8(object + 3u) & 0x20u) == 0u)
	{
		d7 = (uint16_t)((uint32_t)(int8_t)io_read8(object + 0x73u) << 2);
		switch ((uint32_t)(int16_t)d7)
		{
		case 0:
			update_npc_random_action(d7, object, &x_position, p_tile_number, p_collision_tile, p_y_distance, &d6);
			break;
		case 4:
			x_position = boss_enter_screen(x_position, d7, object);
			break;
		case 8:
			d6 = compute_bullet_direction(d6, object);
			break;
		}
	}
	else
	{
		d7 = (uint16_t)((uint32_t)(int8_t)io_read8(object + 0x73u) << 2);
		switch ((uint32_t)(int16_t)d7)
		{
		case 0:
			update_enemy_spawn_behaviour(d7, object, &x_position, p_tile_number, p_collision_tile, p_y_distance, &d6);
			break;
		case 4:
			entity_check_screen_and_respond(d7, object, &x_position, p_tile_number, p_collision_tile, p_y_distance, &d6, p_target_slot);
			break;
		}
	}
	*p_x_position = x_position;
	*p_state_value = (*p_state_value & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Updates the enemy's spawn behaviour: sets facing, despawns when off-screen or timed out, checks screen
   proximity and nearby sprite slots to decide whether to randomize state or begin active movement. */
void update_enemy_spawn_behaviour(uint32_t seed, uint32_t enemy, uint32_t *p_timer, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_angle, uint32_t *p_facing_offset)
{
	uint32_t timer = *p_timer;
	uint32_t angle = *p_angle;
	uint32_t facing_offset = *p_facing_offset;
	uint32_t zero = 0, carry = 0;
	uint32_t lookup_result = 0, object = 0, sprite = 0;
	uint16_t t1 = 0;

	if (io_read8(enemy + 0x41u) == 0u)
		set_object_facing(enemy);
	else if (io_read8(enemy + 0x41u) == 1u)
	{
		io_write8(enemy + 0x2Bu, 0u);
		io_write8(enemy + 0x2Au, 9u);
		clear_player_state_and_velocities(enemy);
	}
	else
	{
		timer = (timer & ~0xFFFFu) | io_read16(enemy + 0x50u);
		t1 = timer;
		timer = (timer & ~0xFFFFu) | (uint16_t)(t1 - 0x60u);
		r65 = timer;
		if (t1 < 0x60u)
		{
			io_write8(enemy + 0x2Bu, 0u);
			io_write8(enemy + 0x2Au, 9u);
			clear_player_state_and_velocities(enemy);
		}
		else
		{
			timer = (timer & ~0xFFFFu) | (uint16_t)(timer - 0x20u);
			r65 = timer;
			if ((uint16_t)timer >= 0x100u)
			{
				io_write8(enemy + 0x2Bu, 0u);
				io_write8(enemy + 0x2Au, 9u);
				clear_player_state_and_velocities(enemy);
			}
			else
			{
				carry = check_screen_proximity_four(enemy);
				if (carry)
					randomize_object_state(seed, enemy);
				else
				{
					carry = find_nearby_sprite_slot(enemy);
					if (carry)
					{
						if (io_read8(enemy + 0x40u) == 0u)
							randomize_object_state(seed, enemy);
						else
						{
							compute_entity_sprite_speeds(enemy, &timer, p_speed_x, p_speed_y, &angle, &facing_offset, &seed, &sprite);
							if (io_read8(sprite + 0x12u) == 0u)
								randomize_object_state(seed, enemy);
							else
							{
								object = enemy;
								lookup_sprite_table(object, &seed, &lookup_result, &zero);
								if ((mem_read8(lookup_result + 3u) & 0x20u) == 0u)
									randomize_object_state(seed, enemy);
								else
								{
									io_write8(enemy + 0x2Au, 3u);
									clear_player_state_and_velocities(enemy);
								}
							}
						}
					}
					else if (io_read8(enemy + 0x74u) == 0u)
						set_object_facing(enemy);
					else
						timer = set_object_direction_by_position(enemy);
				}
			}
		}
	}
	*p_timer = timer;
	*p_angle = (*p_angle & 0xFFFF0000u) | (angle & 0xFFFFu);
	*p_facing_offset = (*p_facing_offset & 0xFFFF0000u) | (facing_offset & 0xFFFFu);
}

/* Sets the object's facing direction to right or left based on whether its horizontal position exceeds
   256, increments the animation frame counter, and resets the direction timers. */
uint32_t set_object_direction_by_position(uint32_t object)
{
	uint32_t d0 = 0;

	d0 = 0u;
	r65 = 0u;
	if (io_read16(object + 0x50u) >= 0x100u)
		d0 = (uint8_t)(d0 + 1u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	set_object_direction((uint8_t)d0, object);
	return d0;
}

/* Sets the object's direction and resets eight sub-object animation timers to their initial value. */
void set_object_direction(uint8_t direction, uint32_t object)
{
	io_write8(object + 0x2Bu, direction);
	io_write8(object + 0x26u, 0x40u);
	io_write8(object + 0xA6u, 0x40u);
	io_write8(object + 0x126u, 0x40u);
	io_write8(object + 0x1A6u, 0x40u);
	io_write8(object + 0x226u, 0x40u);
	io_write8(object + 0x2A6u, 0x40u);
	io_write8(object + 0x326u, 0x40u);
	io_write8(object + 0x3A6u, 0x40u);
}

/* Generates a random seed and uses it to pick one of two states for the object, setting the state byte
   and clearing velocities. */
void randomize_object_state(uint32_t seed, uint32_t object)
{
	seed = generate_random_seed(seed);
	seed = seed & ~0xF0u;
	if ((uint8_t)seed < 8u)
	{
		io_write8(object + 0x2Bu, 0u);
		io_write8(object + 0x2Au, 9u);
		clear_player_state_and_velocities(object);
		return;
	}
	generate_random_object_speed(seed, object);
	io_write8(object + 0x2Au, 4u);
	clear_player_state_and_velocities(object);
}

/* Sets the object to state 2, writes a facing value (positive or negated) into eight offset fields, and
   clears the direction flag. */
void set_object_facing(uint32_t object)
{
	uint16_t d0 = 0;

	io_write8(object + 0x2Au, 2u);
	clear_player_state_and_velocities(object);
	io_write8(object + 0x13u, 3u);
	io_write8(object + 0x16u, 0u);
	d0 = 0x40u;
	if (0x40u != io_read8(object + 0x26u))
	{
		io_write8(object + 0x2Bu, 0u);
		return;
	}
	if (io_read8(object + 0x2Bu) != 0u)
	{
		d0 = (uint16_t)(0u - (d0 | (r65 & 0xFF00u)));
		r65 = d0;
	}
	io_write8(object + 0x26u, (uint8_t)d0);
	io_write8(object + 0xA6u, (uint8_t)d0);
	io_write8(object + 0x126u, (uint8_t)d0);
	io_write8(object + 0x1A6u, (uint8_t)d0);
	io_write8(object + 0x226u, (uint8_t)d0);
	io_write8(object + 0x2A6u, (uint8_t)d0);
	io_write8(object + 0x326u, (uint8_t)d0);
	io_write8(object + 0x3A6u, (uint8_t)d0);
	io_write8(object + 0x2Bu, 0u);
}

/* Checks whether the entity is near a screen edge to randomize its state, otherwise tests for a sprite
   collision and clears state, generates a random speed, or enters a follow state based on the result. */
void entity_check_screen_and_respond(uint32_t seed, uint32_t entity, uint32_t *p_speed_x, uint32_t *p_screen_x, uint32_t *p_screen_y, uint32_t *p_y_distance, uint32_t *p_facing_offset, uint32_t *p_target_slot)
{
	uint32_t screen_x = *p_screen_x;
	uint32_t facing_offset = *p_facing_offset;
	uint32_t zero = 0, carry = 0, extend = 0;
	uint32_t lookup_result = 0, object = 0, sprite = 0;

	carry = check_screen_proximity_four(entity);
	if (carry)
		randomize_object_state(seed, entity);
	else if (io_read8(entity + 0x74u) == 0u)
		set_object_facing(entity);
	else
	{
		facing_offset = (uint16_t)r70;
		r82 = facing_offset;
		seed = (uint16_t)((screen_x & ~0xFF00u) | (r74 & 0xFF00u));
		check_sprite_collision(screen_x, entity, 0u, p_screen_y, p_y_distance, &facing_offset, &seed, p_target_slot, &carry, &extend);
		r76 = *p_screen_y;
		if (carry == 0u)
		{
			io_write8(entity + 0x2Bu, 0u);
			io_write8(entity + 0x2Au, 9u);
			clear_player_state_and_velocities(entity);
		}
		else if ((uint8_t)screen_x != 3u)
		{
			generate_random_object_speed(seed, entity);
			io_write8(entity + 0x2Au, 4u);
			clear_player_state_and_velocities(entity);
		}
		else
		{
			compute_entity_sprite_speeds(entity, p_speed_x, &screen_x, p_screen_y, p_y_distance, &facing_offset, &seed, &sprite);
			if (io_read8(sprite + 0x12u) == 0u)
				randomize_object_state(seed, entity);
			else
			{
				object = entity;
				lookup_sprite_table(object, &seed, &lookup_result, &zero);
				if ((mem_read8(lookup_result + 3u) & 0x20u) == 0u)
					randomize_object_state(seed, entity);
				else
				{
					io_write8(entity + 0x2Au, 6u);
					clear_player_state_and_velocities(entity);
				}
			}
		}
	}
	*p_screen_x = screen_x;
	*p_facing_offset = (*p_facing_offset & 0xFFFF0000u) | (facing_offset & 0xFFFFu);
}

/* Unused: Empty function that does nothing. */
void unreached_029fa6(void)
{
}

/* Advances an NPC's timer and, when it expires, picks a random action such as facing, walking, or
   jumping, checking screen proximity and sprite availability. */
void update_npc_random_action(uint32_t seed, uint32_t npc, uint32_t *p_timer_value, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_sprite)
{
	uint32_t timer_value = *p_timer_value;
	uint32_t speed_z = *p_speed_z;
	uint32_t sprite = *p_sprite;
	uint32_t zero = 0, carry = 0;
	uint32_t lookup_result = 0, object = 0, sprite_2 = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0;

	timer_value = (timer_value & ~0xFFFFu) | io_read16(npc + 0x50u);
	t1 = timer_value;
	timer_value = (timer_value & ~0xFFFFu) | (uint16_t)(t1 - 0x60u);
	r65 = timer_value;
	if (t1 < 0x60u)
		io_write8(npc + 0x73u, io_read8(npc + 0x73u) + 1u);
	else
	{
		timer_value = (timer_value & ~0xFFFFu) | (uint16_t)(timer_value - 0x20u);
		r65 = timer_value;
		if ((uint16_t)timer_value >= 0x100u)
			io_write8(npc + 0x73u, io_read8(npc + 0x73u) + 1u);
		else
		{
			carry = check_screen_proximity_four(npc);
			if (carry)
				pick_random_player_action(seed, npc);
			else
			{
				compute_entity_sprite_speeds(npc, &timer_value, p_speed_x, p_speed_y, &speed_z, &sprite, &seed, &sprite_2);
				if (io_read8(sprite_2 + 0x12u) == 0u)
				{
					carry = find_nearby_sprite_slot(npc);
					if (carry)
					{
						seed = generate_random_seed(seed);
						seed = seed & ~0xF8u;
						if ((uint8_t)seed < 5u)
							set_object_facing(npc);
						else
						{
							generate_random_object_speed(seed, npc);
							io_write8(npc + 0x2Au, 5u);
							clear_player_state_and_velocities(npc);
						}
					}
					else if (io_read8(npc + 0x74u) == 0u)
						set_object_facing(npc);
					else if (io_read8(npc + 0x32u) != 0u)
						io_write8(npc + 0x73u, 2u);
					else
					{
						generate_random_object_speed(seed, npc);
						io_write8(npc + 0x2Au, 4u);
						clear_player_state_and_velocities(npc);
					}
				}
				else
				{
					object = npc;
					lookup_sprite_table(object, &seed, &lookup_result, &zero);
					if ((mem_read8(lookup_result + 3u) & 0x20u) != 0u)
					{
						carry = find_nearby_sprite_slot(npc);
						if (carry)
						{
							seed = generate_random_seed(seed);
							seed = seed & ~0xF8u;
							if ((uint8_t)seed < 5u)
								set_object_facing(npc);
							else
							{
								generate_random_object_speed(seed, npc);
								io_write8(npc + 0x2Au, 5u);
								clear_player_state_and_velocities(npc);
							}
						}
						else if (io_read8(npc + 0x74u) == 0u)
							set_object_facing(npc);
						else if (io_read8(npc + 0x32u) != 0u)
							io_write8(npc + 0x73u, 2u);
						else
						{
							generate_random_object_speed(seed, npc);
							io_write8(npc + 0x2Au, 4u);
							clear_player_state_and_velocities(npc);
						}
					}
					else
					{
						carry = find_nearby_sprite_slot(npc);
						if (carry == 0u)
						{
							if (io_read8(npc + 0x74u) == 0u)
								set_object_facing(npc);
							else if (io_read8(npc + 0x32u) != 0u)
							{
								seed = generate_random_seed(seed);
								if ((seed & 0x10u) == 0u)
								{
									io_write8(npc + 0x2Au, 5u);
									clear_player_state_and_velocities(npc);
								}
								else
									io_write8(npc + 0x73u, io_read8(npc + 0x73u) + 1u);
							}
							else
							{
								seed = generate_random_object_speed(seed, npc);
								seed = generate_random_seed(seed);
								t2 = seed & 4u;
								seed = (seed & ~0xFFu) | t2;
								if (t2 == 0u)
									io_write8(npc + 0x73u, 2u);
								else
								{
									generate_random_object_speed(seed, npc);
									io_write8(npc + 0x2Au, 4u);
									clear_player_state_and_velocities(npc);
								}
							}
						}
						else if (io_read8(npc + 0x40u) == 0u)
						{
							if (io_read8(npc + 0x32u) != 0u)
								io_write8(npc + 0x73u, 2u);
							else
							{
								generate_random_object_speed(seed, npc);
								io_write8(npc + 0x73u, io_read8(npc + 0x73u) + 1u);
							}
						}
						else if (io_read8(npc + 0x74u) == 0u)
						{
							io_write8(npc + 0x2Au, 3u);
							clear_player_state_and_velocities(npc);
						}
						else if (io_read8(npc + 0x32u) != 0u)
							io_write8(npc + 0x73u, 2u);
						else
						{
							generate_random_object_speed(seed, npc);
							io_write8(npc + 0x73u, io_read8(npc + 0x73u) + 1u);
						}
					}
				}
			}
		}
	}
	*p_timer_value = timer_value;
	*p_speed_z = (*p_speed_z & 0xFFFF0000u) | (speed_z & 0xFFFFu);
	*p_sprite = (*p_sprite & 0xFFFF0000u) | (sprite & 0xFFFFu);
}

/* Generates a random seed and uses it to pick one of four player actions: idle, a speed change with
   state four, set facing, or state five with cleared velocities. */
void pick_random_player_action(uint32_t seed, uint32_t player)
{
	seed = generate_random_seed(seed);
	seed = seed & ~0xF8u;
	if ((uint8_t)seed < 2u)
	{
		io_write8(player + 0x73u, 2u);
		return;
	}
	if ((uint8_t)seed < 4u)
	{
		generate_random_object_speed(seed, player);
		io_write8(player + 0x2Au, 4u);
		clear_player_state_and_velocities(player);
		return;
	}
	if ((uint8_t)seed < 6u)
	{
		set_object_facing(player);
		return;
	}
	io_write8(player + 0x2Au, 5u);
	clear_player_state_and_velocities(player);
}

/* Checks whether the boss is near a screen position; if so picks a random player action, otherwise sets
   the boss's direction, facing flag, state, and clears its velocities to begin its screen entry. */
uint32_t boss_enter_screen(uint32_t result, uint16_t seed, uint32_t boss)
{
	uint32_t carry = 0;
	uint32_t d0 = 0;

	carry = check_screen_proximity_four(boss);
	if (carry)
	{
		pick_random_player_action(seed, boss);
		return result;
	}
	d0 = 0u;
	r65 = 0u;
	if (io_read16(boss + 0x50u) >= 0x100u)
		d0 = (uint8_t)(d0 + 1u);
	set_object_direction((uint8_t)d0, boss);
	d0 = 0u;
	if ((int16_t)io_read16(boss + 0x50u) >= 0 && io_read16(boss + 0x50u) >= 0x100u)
		d0 = 1u;
	io_write8(boss + 0x2Bu, d0);
	io_write8(boss + 0x2Au, 0xBu);
	clear_player_state_and_velocities(boss);
	return d0;
}

/* Unused: Increments a counter byte at offset 0x73 when a condition at 0x40 and 0x74 is met, otherwise
   sets the object's state to 3 and clears velocities. */
void unreached_02a0fc(uint32_t object)
{
	if (mem_read8(object + 0x40u) == 0u || mem_read8(object + 0x74u) != 0u)
	{
		mem_write8(object + 0x73u, mem_read8(object + 0x73u) + 1u);
		return;
	}
	mem_write8(object + 0x2Au, 3u);
	clear_player_state_and_velocities(object);
}

/* Computes the bullet's speed and carry from the object, then sets the object's state byte to 8 or 14
   depending on the carry result. */
uint32_t compute_bullet_direction(uint32_t speed, uint32_t object)
{
	uint32_t carry = 0;

	compute_bullet_speed(object, &speed, &carry);
	if (carry == 0u)
	{
		io_write8(object + 0x2Au, 0xEu);
		clear_player_state_and_velocities(object);
		return speed;
	}
	io_write8(object + 0x2Bu, 0u);
	io_write8(object + 0x2Au, 8u);
	clear_player_state_and_velocities(object);
	return speed;
}

/* Reads the object's speed word and maps it through four ranges to produce a carry flag and a speed
   byte. */
void compute_bullet_speed(uint32_t object, uint32_t *p_speed_low, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint16_t speed_low = 0;

	speed_low = io_read16(object + 0x50u);
	carry = speed_low < 0xA0u;
	if (speed_low < 0xA0u)
	{
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		r82 = speed_low;
	}
	else if (speed_low < 0xF0u)
	{
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
		r82 = speed_low;
	}
	else
	{
		carry = speed_low < 0x118u;
		if (speed_low < 0x118u)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			r82 = speed_low;
		}
		else
		{
			carry = speed_low < 0x150u;
			if (speed_low < 0x150u)
			{
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
				r82 = speed_low;
			}
			else
			{
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				r82 = speed_low;
			}
		}
	}
	*p_speed_low = (*p_speed_low & 0xFFFF0000u) | speed_low;
	*p_carry = carry;
}

/* Updates the rider's map direction, then dispatches on the object's state to reset the bullet timer,
   handle the boss facing timer, clear landing flags, advance or cycle the facing animation. */
void handle_rider_map_state(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t d6 = 0;

	x_position |= r65 & 0xFF00u;
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &d6, p_target_slot);
	if (io_read8(object + 0x41u) != 2u)
		io_write8(object + 0x386u, 0x20u);
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 0:
		reset_bullet_timer(object);
		break;
	case 1:
		boss_handle_facing_timer(object, p_y_distance, &d6);
		break;
	case 2:
		clear_bullet_landing_flags(object);
		break;
	case 3:
		advance_facing_timer(object);
		break;
	case 4:
		cycle_facing_animation(object);
		break;
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Resets the bullet timer to zero when it has expired, or computes the animation speed bytes from the
   remaining timer value. */
void reset_bullet_timer(uint32_t object)
{
	uint8_t d1 = 0;
	uint16_t d0 = 0;
	uint16_t t1 = 0;

	t1 = io_read16(object + 0x50u);
	d0 = (uint16_t)(t1 - 0x60u);
	if (t1 < 0x60u)
	{
		io_write8(object + 0x2Au, 1u);
		io_write8(object + 0x73u, 0u);
		r65 = d0;
		return;
	}
	d0 -= 0x20u;
	if (d0 >= 0x100u)
	{
		io_write8(object + 0x2Au, 1u);
		io_write8(object + 0x73u, 0u);
		r65 = d0;
		return;
	}
	io_write32(object + 0x48u, 0x15300u);
	io_write8(object + 0x12u, 1u);
	d0 = (uint16_t)((d0 & ~0xFFu) | unk_104310);
	d0 = (uint16_t)(d0 & ~0xF0u);
	d1 = (uint8_t)d0;
	d0 = (uint16_t)((d0 & ~0xFFu) | ((uint8_t)d0 >> 1));
	d0 = (uint16_t)((d0 & ~0xFFu) | (uint8_t)(0u - d0));
	d0 = (uint16_t)((d0 & ~0xFFu) | (uint8_t)(d0 + 0xBu));
	io_write8(object + 0x74u, (uint8_t)d0);
	d1 = (uint8_t)((d1 >> 2) + 6u);
	io_write8(object + 0x75u, d1);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x39u, 0u);
	r65 = d0;
	r67 = d1;
}

/* Counts down the boss's facing timer and calls boss_face_player when it expires, or faces the player's
   position otherwise. */
void boss_handle_facing_timer(uint32_t boss, uint32_t *p_angle, uint32_t *p_facing_offset)
{
	uint32_t angle = *p_angle;
	uint32_t facing_offset = *p_facing_offset;
	uint32_t zero = 0, carry = 0;
	uint32_t a4 = 0, ignored = 0, lookup_result = 0;
	uint8_t t1 = 0;

	if (io_read8(boss + 0x74u) == 0u)
		boss_face_player(boss, &angle, &facing_offset);
	else
	{
		t1 = io_read8(boss + 0x74u);
		io_write8(boss + 0x74u, t1 - 1u);
		if (t1 == 1u)
			boss_face_player(boss, &angle, &facing_offset);
		else if (io_read8(boss + 0x41u) != 2u)
		{
			a4 = boss;
			lookup_sprite_table(a4, &ignored, &lookup_result, &zero);
			if (mem_read8(lookup_result + 2u) == 0u)
				cycle_facing_animation(boss);
			else
				face_toward_target_position(boss, a4, lookup_result, &angle, &facing_offset);
		}
		else
		{
			carry = check_screen_proximity_four(boss);
			if (carry)
			{
				io_write8(boss + 0x2Au, 1u);
				io_write8(boss + 0x73u, 0u);
			}
			else
			{
				a4 = boss;
				lookup_sprite_table(a4, &ignored, &lookup_result, &zero);
				if (mem_read8(lookup_result + 2u) == 0u)
					cycle_facing_animation(boss);
				else
					face_toward_target_position(boss, a4, lookup_result, &angle, &facing_offset);
			}
		}
	}
	*p_angle = (*p_angle & 0xFFFF0000u) | (angle & 0xFFFFu);
	*p_facing_offset = (*p_facing_offset & 0xFFFF0000u) | (facing_offset & 0xFFFFu);
}

/* Computes the facing angle from the object's screen position toward a target, writes the facing byte on
   all sub-entities, and sets the facing flag on each. */
void face_toward_target_position(uint32_t object, uint32_t screen_position, uint32_t target_position, uint32_t *p_combined_angle, uint32_t *p_x_component)
{
	uint8_t d7 = 0;
	uint32_t combined_angle = 0, ignored = 0, x_component = 0;

	compute_sprite_facing_from_offset(object, screen_position, target_position, &combined_angle, &x_component, &ignored);
	d7 = io_read8(object + 0x28u);
	io_write8(object + 0x26u, d7);
	io_write8(object + 0xA6u, d7);
	io_write8(object + 0x126u, d7);
	io_write8(object + 0x1A6u, d7);
	io_write8(object + 0x226u, d7);
	io_write8(object + 0x2A6u, d7);
	io_write8(object + 0x326u, d7);
	io_write8(object + 0x3A6u, d7);
	io_write8(object + 0x16u, io_read8(object + 0x16u) | 1u);
	io_write8(object + 0x96u, io_read8(object + 0x96u) | 1u);
	io_write8(object + 0x116u, io_read8(object + 0x116u) | 1u);
	io_write8(object + 0x196u, io_read8(object + 0x196u) | 1u);
	io_write8(object + 0x216u, io_read8(object + 0x216u) | 1u);
	io_write8(object + 0x296u, io_read8(object + 0x296u) | 1u);
	io_write8(object + 0x316u, io_read8(object + 0x316u) | 1u);
	io_write8(object + 0x396u, io_read8(object + 0x396u) | 1u);
	*p_combined_angle = (*p_combined_angle & 0xFFFF0000u) | (combined_angle & 0xFFFFu);
	*p_x_component = (*p_x_component & 0xFFFF0000u) | (x_component & 0xFFFFu);
}

/* Looks up the boss's sprite table and decides how to face the player, advancing the aim state, setting
   the facing animation, or starting a charge, then writes back the angle and offset. */
void boss_face_player(uint32_t boss, uint32_t *p_angle, uint32_t *p_facing_offset)
{
	uint32_t angle = *p_angle;
	uint32_t facing_offset = *p_facing_offset;
	uint32_t zero = 0;
	uint32_t a4 = 0, ignored = 0, lookup_result = 0;

	a4 = boss;
	lookup_sprite_table(a4, &ignored, &lookup_result, &zero);
	if (mem_read8(lookup_result + 2u) == 0u || (mem_read8(lookup_result + 0x60u) & 0x40u) == 0u)
	{
		io_write8(boss + 0x75u, io_read8(boss + 0x75u) - 1u);
		cycle_facing_animation(boss);
	}
	else if ((io_read8(boss + 3u) & 0x20u) == 0u)
	{
		if ((mem_read8(lookup_result + 3u) & 0x20u) != 0u)
		{
			face_toward_target_position(boss, a4, lookup_result, &angle, &facing_offset);
			io_write8(boss + 0x73u, io_read8(boss + 0x73u) + 1u);
			io_write8(boss + 0x39u, io_read8(boss + 0x39u) | 0x10u);
		}
		else if ((mem_read8(lookup_result + 0x23u) & 1u) != 0u)
		{
			io_write32(boss + 0x48u, 0x1531Cu);
			io_write8(boss + 0x13u, 4u);
			io_write8(boss + 0x16u, 0u);
			io_write8(boss + 0x2Au, 3u);
			io_write8(boss + 0x73u, 1u);
			io_write8(boss + 0x39u, 0u);
			face_toward_sprite_table(boss, &angle, &facing_offset);
		}
		else
		{
			face_toward_target_position(boss, a4, lookup_result, &angle, &facing_offset);
			io_write8(boss + 0x73u, io_read8(boss + 0x73u) + 1u);
			io_write8(boss + 0x39u, io_read8(boss + 0x39u) | 0x10u);
		}
	}
	else if ((mem_read8(lookup_result + 3u) & 0x20u) != 0u)
	{
		if ((mem_read8(lookup_result + 0x23u) & 1u) != 0u)
		{
			io_write32(boss + 0x48u, 0x1531Cu);
			io_write8(boss + 0x13u, 4u);
			io_write8(boss + 0x16u, 0u);
			io_write8(boss + 0x2Au, 3u);
			io_write8(boss + 0x73u, 1u);
			io_write8(boss + 0x39u, 0u);
			face_toward_sprite_table(boss, &angle, &facing_offset);
		}
		else
		{
			face_toward_target_position(boss, a4, lookup_result, &angle, &facing_offset);
			io_write8(boss + 0x73u, io_read8(boss + 0x73u) + 1u);
			io_write8(boss + 0x39u, io_read8(boss + 0x39u) | 0x10u);
		}
	}
	else
	{
		face_toward_target_position(boss, a4, lookup_result, &angle, &facing_offset);
		io_write8(boss + 0x73u, io_read8(boss + 0x73u) + 1u);
		io_write8(boss + 0x39u, io_read8(boss + 0x39u) | 0x10u);
	}
	*p_angle = (*p_angle & 0xFFFF0000u) | (angle & 0xFFFFu);
	*p_facing_offset = (*p_facing_offset & 0xFFFF0000u) | (facing_offset & 0xFFFFu);
}

/* Clears two landing-related flags on the object, resetting the animation state and advancing the timer
   when either flag was set. */
void clear_bullet_landing_flags(uint32_t object)
{
	uint8_t t1 = 0, t2 = 0;

	t1 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t1 & ~2u);
	if ((t1 & 2u) != 0u)
	{
		io_write8(object + 0x2Au, 1u);
		io_write8(object + 0x73u, 0u);
		return;
	}
	t2 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t2 & ~1u);
	if ((t2 & 1u) != 0u)
	{
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x216u, io_read8(object + 0x216u) & ~4u);
		io_write8(object + 0x396u, io_read8(object + 0x396u) & ~4u);
		io_write8(object + 0x39u, io_read8(object + 0x39u) & 0xEFu);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	}
}

/* Counts down the facing timer and advances the animation frame counter while the facing flag is set. */
void advance_facing_timer(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) == 0u)
		return;
	if (io_read8(object + 0x75u) != 0u)
		io_write8(object + 0x75u, io_read8(object + 0x75u) - 1u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
}

/* Cycles the animation frame counter from one to five, and sets the sprite number and animation state
   from the facing direction table. */
void cycle_facing_animation(uint32_t object)
{
	io_write8(object + 0x12u, io_read8(object + 0x12u) + 1u);
	if (io_read8(object + 0x12u) >= 5u)
		io_write8(object + 0x12u, 1u);
	if (io_read8(object + 0x75u) == 0u)
	{
		io_write8(object + 0x74u, TABLE8(rank_pairs_01540c, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		io_write8(object + 0x2Au, 1u);
		io_write8(object + 0x73u, 0u);
		return;
	}
	io_write8(object + 0x73u, 1u);
	io_write8(object + 0x74u, TABLE8(rank_pairs_01540c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
}

/* Updates the boss's map direction, then dispatches on the state byte to check screen position, update
   facing and action, or reset the boss to idle. */
void handle_boss_screen_state(uint32_t boss, uint32_t *p_screen_x, uint32_t *p_screen_y, uint32_t *p_speed_flag, uint32_t *p_angle, uint32_t *p_y_distance, uint32_t *p_target_slot)
{
	uint16_t d7 = 0, y_position = 0;
	uint32_t d6 = 0;

	*p_screen_x |= r65 & 0xFF00u;
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction((uint16_t)*p_screen_x, y_position, *p_screen_y, boss, p_speed_flag, p_angle, &d6, p_target_slot);
	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(boss + 0x73u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		boss_check_screen_position(d7, boss, p_screen_x, p_screen_y, p_speed_flag, p_angle, &d6);
		break;
	case 4:
	case 20:
		update_boss_facing_and_action(boss, p_angle, &d6);
		break;
	case 8:
	case 24:
		handle_facing_interrupt(boss);
		break;
	case 12:
		tick_facing_frame(boss);
		break;
	case 16:
		set_facing_frame_and_sprite(boss);
		break;
	case 28:
		check_player_duck_release(boss);
		break;
	case 32:
		reset_player_to_idle(boss);
		break;
	}
	*p_y_distance = (*p_y_distance & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Reads the boss's screen position and resets it to idle when it goes off screen, otherwise sets its
   state and either decides the boss's next action or advances its state. */
void boss_check_screen_position(uint32_t speed_z, uint32_t boss, uint32_t *p_screen_x, uint32_t *p_screen_y, uint32_t *p_speed_flag, uint32_t *p_angle, uint32_t *p_facing_offset)
{
	uint32_t screen_x = *p_screen_x;
	uint32_t angle = *p_angle;
	uint32_t facing_offset = *p_facing_offset;
	uint32_t sprite = 0;
	uint16_t t1 = 0;

	screen_x = (screen_x & ~0xFFFFu) | io_read16(boss + 0x50u);
	t1 = screen_x;
	screen_x = (screen_x & ~0xFFFFu) | (uint16_t)(t1 - 0x60u);
	if (t1 < 0x60u)
	{
		r65 = screen_x;
		reset_player_to_idle(boss);
	}
	else
	{
		screen_x = (screen_x & ~0xFFFFu) | (uint16_t)(screen_x - 0x20u);
		if ((uint16_t)screen_x >= 0x100u)
		{
			r65 = screen_x;
			reset_player_to_idle(boss);
		}
		else
		{
			io_write32(boss + 0x48u, 0x1531Cu);
			io_write8(boss + 0x13u, 4u);
			io_write8(boss + 0x16u, 0u);
			compute_entity_sprite_speeds(boss, &screen_x, p_screen_y, p_speed_flag, &angle, &facing_offset, &speed_z, &sprite);
			if (io_read8(sprite + 0x12u) == 0u)
				boss_decide_action(boss, &angle, &facing_offset);
			else
			{
				io_write8(boss + 0x73u, io_read8(boss + 0x73u) + 1u);
				io_write8(boss + 0x39u, 0u);
			}
		}
	}
	*p_screen_x = screen_x;
	*p_angle = (*p_angle & 0xFFFF0000u) | (angle & 0xFFFFu);
	*p_facing_offset = (*p_facing_offset & 0xFFFF0000u) | (facing_offset & 0xFFFFu);
}

/* Updates the boss's facing and action: if in special state and near a screen position, resets to idle;
   otherwise ticks a timer and either faces toward the sprite table or decides the next action. */
void update_boss_facing_and_action(uint32_t boss, uint32_t *p_angle, uint32_t *p_facing_offset)
{
	uint32_t angle = *p_angle;
	uint32_t facing_offset = *p_facing_offset;
	uint32_t carry = 0;
	uint8_t t1 = 0;

	if (io_read8(boss + 0x41u) != 2u)
	{
		if (io_read8(boss + 0x74u) == 0u)
			face_toward_sprite_table(boss, &angle, &facing_offset);
		else
		{
			t1 = io_read8(boss + 0x74u);
			io_write8(boss + 0x74u, t1 - 1u);
			if (t1 == 1u)
				face_toward_sprite_table(boss, &angle, &facing_offset);
			else
				boss_decide_action(boss, &angle, &facing_offset);
		}
	}
	else
	{
		carry = check_screen_proximity_four(boss);
		if (carry)
			reset_player_to_idle(boss);
		else if (io_read8(boss + 0x74u) == 0u)
			face_toward_sprite_table(boss, &angle, &facing_offset);
		else
		{
			t1 = io_read8(boss + 0x74u);
			io_write8(boss + 0x74u, t1 - 1u);
			if (t1 == 1u)
				face_toward_sprite_table(boss, &angle, &facing_offset);
			else
				boss_decide_action(boss, &angle, &facing_offset);
		}
	}
	*p_angle = (*p_angle & 0xFFFF0000u) | (angle & 0xFFFFu);
	*p_facing_offset = (*p_facing_offset & 0xFFFF0000u) | (facing_offset & 0xFFFFu);
}

/* Computes the angle to the player and decides whether the boss charges, jumps away, or faces the
   player, setting the boss's action byte and timers accordingly. */
void boss_decide_action(uint32_t boss, uint32_t *p_angle, uint32_t *p_facing_offset)
{
	uint32_t zero = 0;
	uint8_t d1 = 0, direction = 0;
	uint32_t a4 = 0, a6 = 0, d5 = 0, d6 = 0, d7 = 0, ignored = 0;

	a4 = boss;
	lookup_sprite_table(a4, &ignored, &a6, &zero);
	compute_sprite_facing_from_offset(boss, a4, a6, &d5, &d6, &d7);
	d7 = (d7 & ~0xFFu) | io_read8(boss + 0x28u);
	d7 = (d7 & ~0xFFu) | (uint8_t)(d7 - 0x30u);
	if ((uint8_t)d7 < 0x20u)
	{
		direction = 0x40u;
		set_all_facing_directions(direction, boss);
	}
	else
	{
		d7 = (d7 & ~0xFFu) | (uint8_t)(d7 + 0x80u);
		if ((uint8_t)d7 >= 0x20u)
		{
			if (io_read8(boss + 0x41u) != 2u)
			{
				io_write32(boss + 0x48u, 0x15300u);
				d1 = (uint8_t)(((unk_104310 & 0xFu) >> 2) + 6u);
				io_write8(boss + 0x75u, d1);
				io_write8(boss + 0x2Au, 2u);
				io_write8(boss + 0x73u, 1u);
				io_write8(boss + 0x39u, 0u);
				io_write8(boss + 0x13u, 3u);
				io_write8(boss + 0x16u, 0u);
				r67 = d1;
				boss_face_player(boss, &d5, &d6);
			}
			else
			{
				d7 = generate_random_seed(d7);
				if ((d7 & 0x20u) == 0u)
				{
					if ((io_read8(boss + 3u) & 0x20u) != 0u)
					{
						io_write8(boss + 0x2Bu, 0u);
						io_write8(boss + 0x2Au, 9u);
						clear_player_state_and_velocities(boss);
					}
					else
					{
						io_write8(boss + 0x2Au, 5u);
						clear_player_state_and_velocities(boss);
					}
				}
				else
				{
					io_write32(boss + 0x48u, 0x15300u);
					d1 = (uint8_t)(((unk_104310 & 0xFu) >> 2) + 6u);
					io_write8(boss + 0x75u, d1);
					io_write8(boss + 0x2Au, 2u);
					io_write8(boss + 0x73u, 1u);
					io_write8(boss + 0x39u, 0u);
					io_write8(boss + 0x13u, 3u);
					io_write8(boss + 0x16u, 0u);
					r67 = d1;
					boss_face_player(boss, &d5, &d6);
				}
			}
		}
		else
		{
			direction = 0xC0u;
			set_all_facing_directions(direction, boss);
		}
	}
	*p_angle = (*p_angle & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_facing_offset = (*p_facing_offset & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Sets the facing direction on all eight facing slots of the object and enables the facing flag on each
   one. */
void set_all_facing_directions(uint8_t direction, uint32_t object)
{
	io_write8(object + 0x28u, direction);
	io_write8(object + 0x26u, direction);
	io_write8(object + 0xA6u, direction);
	io_write8(object + 0x126u, direction);
	io_write8(object + 0x1A6u, direction);
	io_write8(object + 0x226u, direction);
	io_write8(object + 0x2A6u, direction);
	io_write8(object + 0x326u, direction);
	io_write8(object + 0x3A6u, direction);
	io_write8(object + 0x16u, io_read8(object + 0x16u) | 1u);
	io_write8(object + 0x96u, io_read8(object + 0x96u) | 1u);
	io_write8(object + 0x116u, io_read8(object + 0x116u) | 1u);
	io_write8(object + 0x196u, io_read8(object + 0x196u) | 1u);
	io_write8(object + 0x216u, io_read8(object + 0x216u) | 1u);
	io_write8(object + 0x296u, io_read8(object + 0x296u) | 1u);
	io_write8(object + 0x316u, io_read8(object + 0x316u) | 1u);
	io_write8(object + 0x396u, io_read8(object + 0x396u) | 1u);
}

/* Looks up the object's sprite table, computes the facing angle toward it, sets all facing directions to
   left or right based on the facing byte, and increments the state counter. */
void face_toward_sprite_table(uint32_t object, uint32_t *p_combined_angle, uint32_t *p_x_component)
{
	uint32_t zero = 0;
	uint8_t direction = 0;
	uint32_t a4 = 0, a6 = 0, combined_angle = 0, ignored = 0, x_component = 0;

	a4 = object;
	lookup_sprite_table(a4, &ignored, &a6, &zero);
	compute_sprite_facing_from_offset(object, a4, a6, &combined_angle, &x_component, &ignored);
	direction = 0x40u;
	if (io_read8(object + 0x28u) >= 0x80u)
		direction = 0xC0u;
	set_all_facing_directions(direction, object);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x39u, io_read8(object + 0x39u) | 0x10u);
	*p_combined_angle = (*p_combined_angle & 0xFFFF0000u) | (combined_angle & 0xFFFFu);
	*p_x_component = (*p_x_component & 0xFFFF0000u) | (x_component & 0xFFFFu);
}

/* Unused: Sets all facing directions based on the facing byte, tries to find a nearby sprite slot, and
   either sets facing, resets to idle, or clears the state counter. */
void unreached_02a530(uint32_t object)
{
	uint32_t carry = 0;
	uint8_t direction = 0;

	direction = 0x40u;
	if (mem_read8(object + 0x28u) >= 0x80u)
		direction = 0xC0u;
	set_all_facing_directions(direction, object);
	carry = find_nearby_sprite_slot(object);
	if (carry == 0u)
	{
		set_object_facing(object);
		return;
	}
	if (mem_read8(object + 0x40u) == 0u)
	{
		reset_player_to_idle(object);
		return;
	}
	mem_write8(object + 0x73u, 0u);
}

/* Checks the facing interrupt flags; the first flag jumps the animation state to eight, the second
   clears the facing flag and advances the animation. */
void handle_facing_interrupt(uint32_t object)
{
	uint8_t t1 = 0, t2 = 0;

	t1 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t1 & ~2u);
	if ((t1 & 2u) != 0u)
	{
		io_write8(object + 0x73u, 8u);
		return;
	}
	t2 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t2 & ~1u);
	if ((t2 & 1u) != 0u)
	{
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x39u, io_read8(object + 0x39u) & 0xEFu);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	}
}

/* Advances the animation frame counter when the facing flag is set. */
void tick_facing_frame(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
}

/* Advances the animation frame counter and sets the sprite number from the facing direction table. */
void set_facing_frame_and_sprite(uint32_t object)
{
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x74u, TABLE8(rank_pairs_01540c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
}

/* If the player is no longer holding duck, sets the player's animation state byte at offset 0x73 to 8. */
void check_player_duck_release(uint32_t player)
{
	if ((io_read8(player + 0x16u) & 4u) != 0u)
		io_write8(player + 0x73u, 8u);
}

/* Resets the player object to its idle state by clearing the state fields and setting the animation
   state to 0. */
void reset_player_to_idle(uint32_t player)
{
	io_write8(player + 0x13u, 3u);
	io_write8(player + 0x16u, 0u);
	io_write8(player + 0x2Au, 1u);
	io_write8(player + 0x73u, 0u);
}

/* Updates the boss's map animations, then dispatches on state to either aim at a target with a random
   angle or update vertical movement with a sprite collision check. */
void handle_boss_vertical_state(uint32_t boss, uint32_t *p_target_x, uint32_t *p_tile_number, uint32_t *p_y_speed, uint32_t *p_y_distance, uint32_t *p_facing_offset, uint32_t *p_target_slot)
{
	uint16_t d7 = 0, y_position = 0;
	uint32_t ignored = 0;

	*p_target_x |= r65 & 0xFF00u;
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations((uint16_t)*p_target_x, y_position, *p_tile_number, boss, p_y_speed, p_y_distance, p_facing_offset, &ignored, p_target_slot);
	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(boss + 0x73u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		aim_object_at_target(d7, boss, p_y_distance, p_facing_offset);
		return;
	case 4:
		update_boss_vertical_movement(boss, p_target_x, p_tile_number, p_y_speed, p_y_distance, p_facing_offset, p_target_slot);
		return;
	}
}

/* Generates a random facing angle, writes it into eight offset fields, computes the sprite direction
   vector, and returns the speed and vector through the output pointers. */
void aim_object_at_target(uint32_t seed, uint32_t object, uint32_t *p_speed, uint32_t *p_direction_vector)
{
	uint8_t d4 = 0;
	uint16_t d5 = 0;
	uint32_t a4 = 0;

	seed = generate_random_seed(seed);
	io_write8(object + 0x72u, (seed & 0xFu) + 0x20u);
	io_write8(object + 0x13u, 2u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x26u, 0x40u);
	io_write8(object + 0xA6u, 0x40u);
	io_write8(object + 0x126u, 0x40u);
	io_write8(object + 0x1A6u, 0x40u);
	io_write8(object + 0x226u, 0x40u);
	io_write8(object + 0x2A6u, 0x40u);
	io_write8(object + 0x326u, 0x40u);
	io_write8(object + 0x3A6u, 0x40u);
	d4 = io_read8(object + 0x26u);
	if (io_read8(object + 0x2Bu) != 0u)
		d4 = (uint8_t)(0u - d4);
	a4 = object;
	d5 = io_read16(a4 + 0x76u);
	r79 = d5;
	*p_direction_vector = set_sprite_direction_vector(d4, d5, a4);
	*p_speed = (*p_speed & 0xFFFF0000u) | d5;
}

/* Checks the boss's vertical bounds, decrements a timer, and when expired performs a sprite collision
   check to decide whether the boss transitions to a new state or computes entity sprite speeds. */
void update_boss_vertical_movement(uint32_t boss, uint32_t *p_target_x, uint32_t *p_tile_number, uint32_t *p_y_speed, uint32_t *p_y_distance, uint32_t *p_facing_offset, uint32_t *p_target_slot)
{
	uint32_t y_speed = *p_y_speed;
	uint32_t facing_offset = *p_facing_offset;
	uint32_t zero = 0, carry = 0, extend = 0;
	uint32_t d7 = 0, ignored = 0, lookup_result = 0, object = 0, sprite = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0;

	t1 = io_read16(boss + 0x50u);
	y_speed = (y_speed & ~0xFFFFu) | t1;
	if ((int16_t)t1 < 0)
	{
		r76 = y_speed;
		reset_player_to_idle(boss);
	}
	else
	{
		y_speed = (y_speed & ~0xFFFFu) | (uint16_t)(y_speed - 0x80u);
		if ((uint16_t)y_speed >= 0x101u)
		{
			r76 = y_speed;
			reset_player_to_idle(boss);
		}
		else
		{
			t2 = io_read8(boss + 0x72u);
			io_write8(boss + 0x72u, t2 - 1u);
			if (t2 == 1u)
			{
				r76 = y_speed;
				reset_player_to_idle(boss);
			}
			else
			{
				facing_offset = (uint16_t)((*p_target_x & ~0xFF00u) | (r65 & 0xFF00u));
				r82 = facing_offset;
				d7 = (uint16_t)r67;
				check_sprite_collision(*p_tile_number, boss, 0u, &y_speed, p_y_distance, &facing_offset, &d7, p_target_slot, &carry, &extend);
				r76 = y_speed;
				if (carry == 0u || (uint8_t)r76 == 3u)
				{
					if ((io_read8(boss + 3u) & 0x20u) == 0u)
					{
						io_write8(boss + 0x2Au, 6u);
						clear_player_state_and_velocities(boss);
					}
					else
					{
						compute_entity_sprite_speeds(boss, p_target_x, p_tile_number, &y_speed, p_y_distance, &facing_offset, &d7, &sprite);
						if (io_read8(sprite + 0x12u) == 0u)
						{
							io_write8(boss + 0x2Bu, 0u);
							io_write8(boss + 0x2Au, 9u);
							clear_player_state_and_velocities(boss);
						}
						else
						{
							object = boss;
							lookup_sprite_table(object, &ignored, &lookup_result, &zero);
							if ((mem_read8(lookup_result + 3u) & 0x20u) != 0u)
							{
								io_write8(boss + 0x2Bu, 0u);
								io_write8(boss + 0x2Au, 9u);
								clear_player_state_and_velocities(boss);
							}
							else
							{
								io_write8(boss + 0x2Au, 6u);
								clear_player_state_and_velocities(boss);
							}
						}
					}
				}
			}
		}
	}
	*p_y_speed = y_speed;
	*p_facing_offset = (*p_facing_offset & 0xFFFF0000u) | (facing_offset & 0xFFFFu);
}

/* Updates the rider's map animations, then dispatches on state to either set direction and speed or
   check the player's speed bounds. */
void handle_rider_direction_state(uint32_t tile_number, uint32_t object, uint32_t *p_direction_flag, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_speed_low, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0;

	*p_direction_flag |= r65 & 0xFF00u;
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations((uint16_t)*p_direction_flag, y_position, tile_number, object, p_collision_tile, p_y_distance, p_speed_low, &ignored, p_target_slot);
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 0:
		set_direction_and_speed(object, p_direction_flag, p_y_distance, p_speed_low);
		return;
	case 1:
		*p_speed_low = check_player_speed_bounds(*p_speed_low, object);
		return;
	}
}

/* Sets the object's direction flag and speed, computes the direction vector, and writes the results
   back. */
void set_direction_and_speed(uint32_t object, uint32_t *p_direction_flag, uint32_t *p_speed_low, uint32_t *p_direction_vector)
{
	uint8_t d4 = 0;
	uint16_t d5 = 0;
	uint32_t a4 = 0, d0 = 0;

	io_write8(object + 0x13u, 2u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x26u, 0x40u);
	io_write8(object + 0xA6u, 0x40u);
	io_write8(object + 0x126u, 0x40u);
	io_write8(object + 0x1A6u, 0x40u);
	io_write8(object + 0x226u, 0x40u);
	io_write8(object + 0x2A6u, 0x40u);
	io_write8(object + 0x326u, 0x40u);
	io_write8(object + 0x3A6u, 0x40u);
	d0 = 0u;
	r65 = 0u;
	if (io_read16(object + 0x50u) >= 0x100u)
		d0 = (uint8_t)(d0 + 1u);
	io_write8(object + 0x2Bu, d0);
	d4 = io_read8(object + 0x26u);
	if (io_read8(object + 0x2Bu) != 0u)
		d4 = (uint8_t)(0u - d4);
	a4 = object;
	d5 = io_read16(a4 + 0x76u);
	r79 = d5;
	*p_direction_vector = set_sprite_direction_vector(d4, d5, a4);
	*p_direction_flag = d0;
	*p_speed_low = (*p_speed_low & 0xFFFF0000u) | d5;
}

/* Resets the player to idle if the speed at offset 0x50 is out of range, otherwise computes bullet speed
   and clears state if carry is set. */
uint32_t check_player_speed_bounds(uint32_t result_carry, uint32_t player)
{
	uint32_t carry = 0;
	uint16_t d4 = 0;
	uint16_t t1 = 0;

	t1 = io_read16(player + 0x50u);
	d4 = t1;
	if ((int16_t)t1 < 0)
	{
		r76 = d4;
		reset_player_to_idle(player);
		return result_carry;
	}
	d4 -= 0x80u;
	if (d4 >= 0x101u)
	{
		r76 = d4;
		reset_player_to_idle(player);
		return result_carry;
	}
	compute_bullet_speed(player, &result_carry, &carry);
	if (carry == 0u)
	{
		r76 = d4;
		return result_carry;
	}
	io_write8(player + 0x2Bu, 0u);
	io_write8(player + 0x2Au, 8u);
	r76 = d4;
	clear_player_state_and_velocities(player);
	return result_carry;
}

/* Updates the rider's map animations, then dispatches on state to set the facing state, apply upward
   knockback, or clamp the boss's Y position and check collision. */
void handle_rider_facing_knockback(uint32_t tile_number, uint32_t object, uint32_t *p_direction_flag, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_speed_low, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0;

	*p_direction_flag |= r65 & 0xFF00u;
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations((uint16_t)*p_direction_flag, y_position, tile_number, object, p_collision_tile, p_y_distance, p_speed_low, &ignored, p_target_slot);
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 0:
		*p_direction_flag = set_object_facing_state(object);
		return;
	case 1:
		apply_upward_knockback(object, p_y_distance, p_speed_low);
		return;
	case 2:
		*p_direction_flag = (*p_direction_flag & ~0xFF00u) | (r65 & 0xFF00u);
		y_position = (uint16_t)(r67 & 0xFFFFu);
		clamp_boss_y_and_check_collision((uint16_t)*p_direction_flag, y_position, tile_number, object, p_collision_tile, p_y_distance, p_speed_low, p_target_slot);
		return;
	}
}

/* Sets the object's facing direction by position and changes its state to 9. */
uint32_t set_object_facing_state(uint32_t object)
{
	uint32_t d0 = 0;

	d0 = set_object_direction_by_position(object);
	io_write8(object + 0x13u, 9u);
	io_write8(object + 0x16u, 0u);
	return d0;
}

/* Checks the knockback flag on the object, sets a fixed upward speed with the correct sign from the
   facing byte, calls set_object_direction_vector, and moves the object to state seven. */
void apply_upward_knockback(uint32_t object, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint16_t speed_x = (uint16_t)*p_speed_x;
	uint8_t d4 = 0;
	uint16_t d5 = 0;

	if ((io_read8(object + 0x16u) & 4u) == 0u)
		return;
	d4 = 0x20u;
	if (io_read8(object + 0x2Bu) != 0u)
		d4 = (uint8_t)(0u - d4);
	d5 = 0x640u;
	r79 = 0x640u;
	*p_speed_y = set_object_direction_vector(d4, d5, object);
	io_write8(object + 0x13u, 7u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | d5;
}

/* Clamps the boss's Y position if it has gone too far negative, then performs a sprite collision check
   and transitions the boss to state 10 with adjusted position on a hit. */
void clamp_boss_y_and_check_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t boss, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_facing_offset, uint32_t *p_target_slot)
{
	uint32_t facing_offset = *p_facing_offset;
	uint32_t carry = 0, extend = 0;
	uint32_t y_position_2 = 0;

	if ((int16_t)io_read16(boss + 0x7Cu) < 0)
	{
		clamp_object_y_position(boss);
		facing_offset = (uint16_t)x_position;
		r82 = facing_offset;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, boss, 0u, p_tile_line, p_y_distance, &facing_offset, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_tile_line;
		if (carry && (uint8_t)r76 != 3u)
		{
			io_write16(boss + 0x54u, io_read16(boss + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
			io_write8(boss + 0x2Au, 0xAu);
			clear_player_state_and_velocities(boss);
		}
	}
	*p_facing_offset = (*p_facing_offset & 0xFFFF0000u) | (facing_offset & 0xFFFFu);
}

/* Updates the rider's map animations, then dispatches on state to advance the player state, start a fast
   facing move, or clamp the boss's Y position and check collision. */
void handle_rider_state_move(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_speed_low, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0;

	x_position |= r65 & 0xFF00u;
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_speed_low, &ignored, p_target_slot);
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		clamp_boss_y_and_check_collision(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_speed_low, p_target_slot);
		return;
	case 0:
		advance_player_state(object);
		return;
	case 1:
		start_fast_facing_move(object, p_y_distance, p_speed_low);
		return;
	}
}

/* Increments the player's animation state byte at offset 0x73 and sets the state fields to 9 and 0. */
void advance_player_state(uint32_t player)
{
	io_write8(player + 0x73u, io_read8(player + 0x73u) + 1u);
	io_write8(player + 0x13u, 9u);
	io_write8(player + 0x16u, 0u);
}

/* Starts a fast move in a facing direction when the move-pending flag is set, sets the object's state to
   7, and clears the flag. */
void start_fast_facing_move(uint32_t object, uint32_t *p_speed, uint32_t *p_direction_vector)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t d4 = 0;

	if ((io_read8(object + 0x16u) & 4u) == 0u)
		return;
	d4 = 8u;
	if (io_read8(object + 0x2Bu) != 0u)
		d4 = (uint8_t)(0u - d4);
	speed = 0x640u;
	r79 = 0x640u;
	*p_direction_vector = set_object_direction_vector(d4, speed, object);
	io_write8(object + 0x13u, 7u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Updates the rider's map animations, then switches on the rider's state to advance it, start a slow
   facing move, or clamp and check collision. */
void update_rider_state_animations(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0;

	x_position |= r65 & 0xFF00u;
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, &ignored, p_target_slot);
	switch ((uint32_t)(int8_t)io_read8(rider + 0x73u))
	{
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		clamp_boss_y_and_check_collision(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 0:
		advance_player_state(rider);
		return;
	case 1:
		start_slow_facing_move(rider, p_y_distance, p_updated_x_position);
		return;
	}
}

/* Starts a slower move in a facing direction when the move-pending flag is set, sets the object's state
   to 7, and clears the flag. */
void start_slow_facing_move(uint32_t object, uint32_t *p_speed, uint32_t *p_direction_vector)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t d4 = 0;

	if ((io_read8(object + 0x16u) & 4u) == 0u)
		return;
	d4 = 8u;
	if (io_read8(object + 0x2Bu) != 0u)
		d4 = (uint8_t)(0u - d4);
	speed = 0x280u;
	r79 = 0x280u;
	*p_direction_vector = set_object_direction_vector(d4, speed, object);
	io_write8(object + 0x13u, 7u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Steps through the rider's states zero to four, advancing the animation, starting a run, checking map
   direction or falling, or starting a centered move. */
void run_rider_state_machine(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_direction_vector, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	switch ((uint32_t)(int8_t)io_read8(rider + 0x73u))
	{
	case 0:
		advance_player_state(rider);
		return;
	case 1:
		player_start_running(rider);
		return;
	case 2:
		x_position |= r65 & 0xFF00u;
		rider_check_map_direction(x_position, tile_number, rider, p_collision_tile, p_speed, p_direction_vector, p_target_slot);
		return;
	case 3:
		start_centered_move(rider, p_speed, p_direction_vector);
		return;
	case 4:
		x_position |= r65 & 0xFF00u;
		y_position = (uint16_t)(r67 & 0xFFFFu);
		rider_update_direction_or_fall(x_position, y_position, tile_number, rider, p_collision_tile, p_speed, p_direction_vector, p_target_slot);
		return;
	}
}

/* If the player is running, clears a movement flag, sets a speed value, changes the player's state to 5,
   and advances the animation state. */
void player_start_running(uint32_t player)
{
	if ((io_read8(player + 0x16u) & 4u) != 0u)
	{
		io_write8(player + 0x60u, io_read8(player + 0x60u) & 0xBFu);
		io_write16(player + 0x7Cu, 0x400u);
		io_write8(player + 0x13u, 5u);
		io_write8(player + 0x16u, 0u);
		io_write8(player + 0x73u, io_read8(player + 0x73u) + 1u);
	}
}

/* Updates the rider's map direction, checks for a sprite collision, and on a hit adjusts position and
   advances the rider's state. */
void rider_check_map_direction(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = (uint16_t)x_position;
	r82 = updated_x_position;
	y_position_2 = 0x28u;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry && (r76 & 0x800u) != 0u)
	{
		io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write16(rider + 0x7Eu, 0u);
		io_write16(rider + 0x7Cu, 0u);
		io_write8(rider + 0x16u, io_read8(rider + 0x16u) & ~4u);
		io_write8(rider + 0x96u, io_read8(rider + 0x96u) & ~4u);
		io_write8(rider + 0x116u, io_read8(rider + 0x116u) & ~4u);
		io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Updates the sprite frame counter, then starts a centered move when the move-pending flag is set,
   clearing the flag from the object and its sub-objects. */
void start_centered_move(uint32_t object, uint32_t *p_speed, uint32_t *p_direction_vector)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t direction = 0;

	*p_direction_vector = update_sprite_frame_counter(*p_direction_vector, object);
	if ((io_read8(object + 0x16u) & 4u) == 0u)
	{
		return;
	}
	direction = 0u;
	speed = 0x640u;
	r79 = 0x640u;
	*p_direction_vector = set_object_direction_vector(direction, speed, object);
	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
	io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Updates the rider's direction when above ground, or when falling checks for a collision and on a hit
   generates a random speed and clears state. */
void rider_update_direction_or_fall(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d7 = 0, ignored = 0, ignored_2 = 0, updated_x_position = 0;

	if ((int16_t)io_read16(rider + 0x7Cu) >= 0)
		updated_x_position = update_sprite_frame_counter(updated_x_position, rider);
	else
	{
		update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
		clamp_object_y_position(rider);
		updated_x_position = (uint16_t)x_position;
		r82 = updated_x_position;
		d7 = y_position;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &d7, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry && (uint8_t)r76 != 3u)
		{
			io_write8(rider + 0x60u, io_read8(rider + 0x60u) | 0x40u);
			generate_random_object_speed(d7, rider);
			io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
			io_write8(rider + 0x2Au, 0xAu);
			clear_player_state_and_velocities(rider);
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Steps through the rider's walk states zero to two, advancing the animation, starting a slow facing
   move, or checking ground direction and collision. */
void run_rider_walk_state_machine(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_direction_vector, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	switch ((uint32_t)(int8_t)io_read8(rider + 0x73u))
	{
	case 0:
		advance_player_state(rider);
		return;
	case 1:
		start_slow_facing_move_with_flags(rider, p_speed, p_direction_vector);
		return;
	case 2:
		x_position |= r65 & 0xFF00u;
		y_position = (uint16_t)(r67 & 0xFFFFu);
		rider_ground_direction_collision(x_position, y_position, tile_number, rider, p_collision_tile, p_speed, p_direction_vector, p_target_slot);
		return;
	}
}

/* Starts a slow move in a facing direction when the move-pending flag is set, sets the object's state to
   6, and writes a flag value to eight sub-object offsets. */
void start_slow_facing_move_with_flags(uint32_t object, uint32_t *p_speed, uint32_t *p_direction_vector)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t direction = 0;

	if ((io_read8(object + 0x16u) & 4u) == 0u)
		return;
	io_write8(object + 0x60u, io_read8(object + 0x60u) & 0xBFu);
	direction = 0u;
	speed = 0x400u;
	r79 = fill_000400_ADDRESS;
	*p_direction_vector = set_object_direction_vector(direction, speed, object);
	io_write8(object + 0x13u, 6u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 6u, 0x10u);
	io_write8(object + 0x86u, 0x10u);
	io_write8(object + 0x106u, 0x10u);
	io_write8(object + 0x186u, 0x10u);
	io_write8(object + 0x206u, 0x10u);
	io_write8(object + 0x286u, 0x10u);
	io_write8(object + 0x306u, 0x10u);
	io_write8(object + 0x386u, 0x10u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Updates the rider's map direction when on or above ground, or when falling checks for a collision and
   on a hit generates speed and clears state. */
void rider_ground_direction_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d7 = 0, updated_x_position = 0;

	if (io_read16(rider + 0x7Cu) == 0u)
	{
		io_write8(rider + 0x16u, io_read8(rider + 0x16u) & ~4u);
		io_write8(rider + 0x96u, io_read8(rider + 0x96u) & ~4u);
		io_write8(rider + 0x116u, io_read8(rider + 0x116u) & ~4u);
		io_write8(rider + 0x196u, io_read8(rider + 0x196u) & ~4u);
		update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	}
	else if ((int16_t)io_read16(rider + 0x7Cu) >= 0)
		update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	else
	{
		update_sprite_frame_counter(updated_x_position, rider);
		clamp_object_y_position(rider);
		updated_x_position = (uint16_t)x_position;
		r82 = updated_x_position;
		d7 = y_position;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &d7, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry && (uint8_t)r76 != 3u && (r76 & 0x800u) == 0u)
		{
			generate_random_object_speed(d7, rider);
			if (io_read8(rider + 0x41u) == 1u)
			{
				io_write8(rider + 0x60u, io_read8(rider + 0x60u) | 0x40u);
				io_write8(rider + 0x41u, io_read8(rider + 0x41u) + 1u);
			}
			io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
			io_write8(rider + 0x2Au, 0xAu);
			clear_player_state_and_velocities(rider);
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Updates the rider's map animations, then switches on the rider's state to advance it or start a random
   facing move. */
void rider_update_state_animations(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t d7 = 0, y_position = 0;
	uint32_t ignored = 0, updated_x_position = 0;

	x_position |= r65 & 0xFF00u;
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, &ignored, p_target_slot);
	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(rider + 0x73u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		advance_player_state(rider);
		break;
	case 4:
		start_facing_move_random(d7, rider);
		break;
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Starts a facing move when the move-pending flag is set, generates a random speed, and sets the
   object's facing direction. */
void start_facing_move_random(uint32_t seed, uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) == 0u)
		return;
	io_write8(object + 0x60u, io_read8(object + 0x60u) | 0x40u);
	generate_random_object_speed(seed, object);
	set_object_facing(object);
}

/* Updates the rider's map animations then dispatches on the player's animation state to advance, shoot,
   check ground landing, update or decrement a timer, or start a facing move. */
void update_rider_player_state(uint16_t x_position, uint32_t tile_number, uint32_t player, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint16_t d7 = 0, y_position = 0;
	uint32_t d6 = 0, ignored = 0;

	x_position |= r65 & 0xFF00u;
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, player, p_collision_tile, p_collision_distance, &d6, &ignored, p_target_slot);
	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(player + 0x73u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		advance_player_state(player);
		break;
	case 4:
		player_start_shooting(player);
		break;
	case 8:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		check_player_ground_landing(x_position, y_position, tile_number, player, p_collision_tile, p_collision_distance, &d6, p_target_slot);
		break;
	case 12:
		update_enemy_state_timer(player);
		break;
	case 16:
		decrement_enemy_state_timer(player);
		break;
	case 20:
		start_facing_move_random_reset_speed(d7, player);
		break;
	}
	*p_updated_y_position = (*p_updated_y_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* If the player is shooting, clears a movement flag, sets horizontal speed by facing direction, changes
   the state to 8, stores a position, and advances the animation state. */
void player_start_shooting(uint32_t player)
{
	uint16_t d4 = 0;

	if ((io_read8(player + 0x16u) & 4u) == 0u)
		return;
	io_write8(player + 0x60u, io_read8(player + 0x60u) & 0xBFu);
	d4 = 0x300u;
	r76 = 0x300u;
	if (io_read8(player + 0x2Bu) != 0u)
	{
		d4 = (uint16_t)(0u - d4);
		r76 = d4;
	}
	io_write16(player + 0x7Cu, 0x340u);
	io_write16(player + 0x78u, d4);
	io_write16(player + 0x7Eu, 0xFFC0u);
	io_write8(player + 0x13u, 8u);
	io_write8(player + 0x16u, 0u);
	io_write16(player + 0x1D4u, io_read16(player + 0x54u));
	io_write8(player + 0x73u, io_read8(player + 0x73u) + 1u);
}

/* Checks the player's ground collision when falling and snaps the player onto the surface, clearing
   movement flags. */
void check_player_ground_landing(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t player, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_tile_line, uint32_t *p_target_slot)
{
	uint32_t tile_line = *p_tile_line;
	uint32_t carry = 0, extend = 0;
	uint32_t y_position_2 = 0;

	copy_player_position(player);
	if ((int16_t)io_read16(player + 0x7Cu) < 0)
	{
		clamp_object_y_position(player);
		tile_line = (uint16_t)x_position;
		r82 = tile_line;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, player, 0u, p_collision_tile, p_collision_distance, &tile_line, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry && (uint8_t)r76 != 3u)
		{
			io_write16(player + 0x54u, io_read16(player + 0x54u) + ((*p_collision_distance & ~0xFFu) | (r79 & 0xFFu)));
			io_write16(player + 0x7Eu, 0u);
			io_write16(player + 0x7Cu, 0u);
			io_write8(player + 0x73u, io_read8(player + 0x73u) + 1u);
			io_write8(player + 0x16u, io_read8(player + 0x16u) & ~4u);
			io_write8(player + 0x96u, io_read8(player + 0x96u) & ~4u);
			io_write8(player + 0x116u, io_read8(player + 0x116u) & ~4u);
			io_write8(player + 0x196u, io_read8(player + 0x196u) & ~4u);
		}
	}
	*p_tile_line = (*p_tile_line & 0xFFFF0000u) | (tile_line & 0xFFFFu);
}

/* Copies the player's position, then increments the enemy's state timer if the enemy's state flags at
   offset 0x16 have bit 2 set. */
void update_enemy_state_timer(uint32_t enemy)
{
	copy_player_position(enemy);
	if ((io_read8(enemy + 0x16u) & 4u) != 0u)
	{
		io_write8(enemy + 0x72u, 0xCu);
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	}
}

/* Sets the enemy's facing from its screen position, decrements the state timer, and when it reaches one
   clears the enemy's state flags and increments the state counter. */
void decrement_enemy_state_timer(uint32_t enemy)
{
	uint8_t t1 = 0;

	set_enemy_facing_from_screen_x(enemy);
	t1 = io_read8(enemy + 0x72u);
	io_write8(enemy + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(enemy + 0x13u, 0xCu);
		io_write8(enemy + 0x16u, 0u);
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	}
}

/* Copies the player's x position from offset 0x50 to offset 0x18C and sets a related field at offset
   0x188 to a fixed value. */
void copy_player_position(uint32_t player)
{
	io_write16(player + 0x18Cu, io_read16(player + 0x50u));
	io_write16(player + 0x188u, 0x18u);
}

/* Sets the enemy's facing direction and screen position from its current screen X, storing the direction
   byte and speed. */
void set_enemy_facing_from_screen_x(uint32_t enemy)
{
	uint16_t d0 = 0, d1 = 0;

	d0 = io_read16(enemy + 0x50u);
	d1 = 0xFFE0u;
	if (io_read8(enemy + 0x2Bu) == 0u)
		d1 = (uint16_t)(0u - d1);
	d0 += d1;
	io_write16(enemy + 0x18Cu, d0);
	io_write16(enemy + 0x188u, 0x20u);
	r65 = d0;
	r67 = d1;
}

/* Starts a facing move when the move-pending flag is set, resets the object's speed to zero, generates a
   random speed, and sets the object's facing direction. */
void start_facing_move_random_reset_speed(uint32_t seed, uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) == 0u)
		return;
	io_write8(object + 0x60u, io_read8(object + 0x60u) | 0x40u);
	io_write16(object + 0x78u, 0u);
	generate_random_object_speed(seed, object);
	set_object_facing(object);
}

/* Updates the rider enemy's map direction and dispatches to a state handler based on the enemy's state
   byte at offset 0x73. */
void update_rider_enemy_state_dispatch(uint32_t object, uint32_t *p_x_position, uint32_t *p_walk_speed, uint32_t *p_speed_flag, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_count, uint32_t *p_target_slot)
{
	*p_x_position |= r65 & 0xFF00u;
	*p_walk_speed = (*p_walk_speed & ~0xFFFFu) | (r67 & 0xFFFFu);
	update_rider_map_direction((uint16_t)*p_x_position, (uint16_t)*p_walk_speed, *p_tile_number, object, p_collision_tile, p_y_distance, p_count, p_target_slot);
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 0:
		set_enemy_facing_away(object, p_x_position, p_walk_speed, p_count);
		return;
	case 1:
		init_rider_wave(object, p_x_position, p_walk_speed, p_tile_number, p_collision_tile, p_count, p_target_slot);
		return;
	case 2:
		fill_tile_ram_pattern(object);
		return;
	case 3:
		spawn_wave_with_palette(object, p_x_position, p_tile_number, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 4:
		update_type_minus_77_timer(object);
		return;
	case 5:
		update_rider_group(object, p_x_position, p_walk_speed, p_speed_flag, p_tile_number, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 6:
		enable_rider_group(object, p_x_position, p_walk_speed, p_tile_number, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 7:
		decrement_enemy_timer(object);
		return;
	case 8:
		skip_rider_state_step();
		return;
	}
}

/* Sets the enemy to face away from the player by choosing the horizontal speed and facing direction from
   the player's position, clears velocities, and clears a palette bank. */
void set_enemy_facing_away(uint32_t enemy, uint32_t *p_colour, uint32_t *p_direction, uint32_t *p_text_colour)
{
	uint16_t d0 = 0;
	uint32_t d1 = 0;

	unk_105805 = 1u;
	io_write8(enemy + 0x60u, io_read8(enemy + 0x60u) & 0x3Fu);
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	io_write8(enemy + 0x13u, 0xAu);
	io_write8(enemy + 0x16u, 0u);
	io_write16(enemy + 0x7Au, 0u);
	d1 = 1u;
	d0 = 0x180u;
	if (io_read16(enemy + 0x50u) >= 0x100u)
	{
		d0 = (uint16_t)(0u - d0);
		d1 = (uint8_t)(d1 - 1u);
	}
	io_write16(enemy + 0x78u, d0);
	io_write8(enemy + 0x2Bu, d1);
	io_write16(enemy + 0x7Cu, 0x680u);
	io_write16(enemy + 0x7Eu, 0xFFC0u);
	io_write8(enemy + 0x32u, 0x18u);
	r67 = d1;
	clear_palette_bank(p_colour, p_text_colour);
	*p_direction = d1;
}

/* Clears a bank of palette entries by writing a fixed colour value repeatedly, and returns the count and
   colour. */
void clear_palette_bank(uint32_t *p_count, uint32_t *p_colour)
{
	uint32_t a4 = 0, colour = 0, count = 0;
	uint16_t t1 = 0;

	a4 = PALETTE_RAM + 0xC00u;
	count = 0x1Fu;
	colour = 0x7FFF7FFFu;
	do
	{
		io_write32(a4, colour);
		a4 += 4u;
		io_write32(a4, colour);
		a4 += 4u;
		io_write32(a4, colour);
		a4 += 4u;
		io_write32(a4, colour);
		a4 += 4u;
		io_write32(a4, colour);
		a4 += 4u;
		io_write32(a4, colour);
		a4 += 4u;
		io_write32(a4, colour);
		a4 += 4u;
		io_write32(a4, colour);
		t1 = count - 1u;
		count = t1;
		a4 += 4u;
	} while (t1 != 0xFFFFu);
	r65 = count;
	r82 = colour;
	r84 = colour;
	*p_count = count;
	*p_colour = colour;
}

/* Clamps and stops the enemy, then when its timer fires, clears the facing flags and spawns four rider
   groups via init_rider_spawn. */
void init_rider_wave(uint32_t enemy, uint32_t *p_sprite_index, uint32_t *p_sprite_count, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_source_data, uint32_t *p_object_slot)
{
	uint32_t a1 = 0, rider = 0;
	uint32_t stack = 0;
	uint8_t t1 = 0;

	clamp_object_y_position(enemy);
	stop_enemy_at_screen_edge(enemy);
	t1 = io_read8(enemy + 0x32u);
	io_write8(enemy + 0x32u, t1 - 1u);
	if (t1 != 1u)
		return;
	unk_1061A2 = 1u;
	io_write8(enemy + 0x43u, 1u);
	io_write8(enemy + 2u, io_read8(enemy + 2u) & 0x7Fu);
	io_write8(enemy + 0x82u, io_read8(enemy + 0x82u) & 0x7Fu);
	io_write8(enemy + 0x102u, io_read8(enemy + 0x102u) & 0x7Fu);
	io_write8(enemy + 0x182u, io_read8(enemy + 0x182u) & 0x7Fu);
	io_write8(enemy + 0x202u, io_read8(enemy + 0x202u) & 0x7Fu);
	io_write8(enemy + 0x282u, io_read8(enemy + 0x282u) & 0x7Fu);
	io_write8(enemy + 0x302u, io_read8(enemy + 0x302u) & 0x7Fu);
	io_write8(enemy + 0x382u, io_read8(enemy + 0x382u) & 0x7Fu);
	a1 = unk_10615C;
	r49 = a1;
	mem_write8(a1 + 2u, mem_read8(a1 + 2u) & 0x7Fu);
	mem_write8(a1 + 0x82u, mem_read8(a1 + 0x82u) & 0x7Fu);
	unk_104211 = 0u;
	unk_104212 = 4u;
	unk_104251 = 0u;
	unk_104252 = 4u;
	unk_104291 = 0u;
	unk_104292 = 4u;
	unk_1042D1 = 0u;
	unk_1042D2 = 4u;
	stack = enemy;
	rider = SPRITE_RAM + 0x1C80u;
	init_rider_spawn(rider, p_sprite_index, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_source_data, p_object_slot);
	rider = SPRITE_RAM + 0x1F80u;
	init_rider_spawn(rider, p_sprite_index, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_source_data, p_object_slot);
	rider = SPRITE_RAM + 0x2280u;
	init_rider_spawn(rider, p_sprite_index, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_source_data, p_object_slot);
	rider = SPRITE_RAM + 0x2580u;
	init_rider_spawn(rider, p_sprite_index, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_source_data, p_object_slot);
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x3Fu);
	io_write8(stack + 0x73u, io_read8(stack + 0x73u) + 1u);
}

/* Activates the rider's sub-objects, spawns its follow-up and boss groups, and sets up its animation
   link and facing direction. */
void init_rider_spawn(uint32_t rider, uint32_t *p_sprite_index, uint32_t *p_count, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_source_data, uint32_t *p_object_slot)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t carry = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;

	if (io_read8(rider + 2u) == 0u)
		return;
	io_write8(rider + 2u, io_read8(rider + 2u) & 0x7Fu);
	io_write8(rider + 0x82u, io_read8(rider + 0x82u) & 0x7Fu);
	io_write8(rider + 0x102u, io_read8(rider + 0x102u) & 0x7Fu);
	io_write8(rider + 0x182u, io_read8(rider + 0x182u) & 0x7Fu);
	io_write8(rider + 0x202u, io_read8(rider + 0x202u) & 0x7Fu);
	io_write8(rider + 0x282u, io_read8(rider + 0x282u) & 0x7Fu);
	io_write16(rider + 0x22u, 0x8100u);
	io_write8(rider + 0xCDu, 4u);
	horse_rider_spawn_followup_group(rider, &ignored, &ignored_2, &ignored_3, p_sprite_attributes, p_source_data, &ignored_4, &ignored_5);
	io_write8(rider + 0x75u, 0u);
	io_write8(rider + 0x31u, 3u);
	io_write8(rider + 0x35u, 0u);
	io_write8(rider + 0x2Cu, 0u);
	count = 0x153u;
	r65 = 0x153u;
	spawn_boss_group_plain(rider, &count, p_count, &ignored_3, p_sprite_attributes, p_source_data, &ignored_6, &ignored_7, &ignored_4, &ignored_5);
	boss_group_spawn_facing_right(rider, &sprite_index, p_sprite_flags, p_sprite_attributes, p_source_data, &ignored_6, &ignored_7, p_object_slot, &ignored_5, &carry);
	sprite_index = IN_PAGE(sprite_index, io_read8(rider + 0x20u));
	sprite_index = LINKED(sprite_index, sprite_index & 3u);
	sprite_index = LINKED(sprite_index, (uint16_t)(sprite_index << 1));
	r65 = sprite_index;
	r49 = data_0586b4_ADDRESS;
	io_write16(rider + 0x50u, data_0586b4[(uint16_t)sprite_index / 2u]);
	io_write16(rider + 0x54u, 0x38u);
	io_write8(rider + 3u, io_read8(rider + 3u) & 0xCFu);
	io_write8(rider + 3u, io_read8(rider + 3u) | 0x10u);
	*p_sprite_index = sprite_index;
}

/* Stops the enemy at the edge and fills two tile RAM regions with alternating 0 and 0x31 byte patterns. */
void fill_tile_ram_pattern(uint32_t enemy)
{
	uint8_t d0 = 0, d1 = 0;
	uint32_t a1 = 0, a2 = 0;
	uint32_t t1 = 0, t2 = 0;

	stop_enemy_at_edge(enemy);
	d0 = 0u;
	d1 = 0x31u;
	a1 = TILE_RAM + 0x2000u;
	a2 = TILE_RAM + 0x1000u;
	do
	{
		io_write8(a1, d0);
		t1 = a2;
		a2++;
		io_write8(t1, d0);
		a1++;
		io_write8(a1, d1);
		t2 = a2;
		a2++;
		io_write8(t2, d1);
		a1++;
	} while (a1 != TILE_RAM + 0x3000u);
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	r49 = a1;
	r50 = a2;
	r67 = d1;
}

/* Stops the enemy's horizontal movement at the screen edge and clears its velocities when it is moving
   left and its vertical position is above a threshold. */
void stop_enemy_at_edge(uint32_t enemy)
{
	stop_enemy_at_screen_edge(enemy);
	if ((int16_t)io_read16(enemy + 0x7Cu) < 0 && io_read16(enemy + 0x54u) < 0x38u)
		clear_object_velocities(enemy);
}

/* Stops the enemy at the screen edge, copies a palette bank, spawns a wave from the enemy's script, and
   sets its action byte and counter. */
void spawn_wave_with_palette(uint32_t enemy, uint32_t *p_sub_state, uint32_t *p_spawn_data, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data_pointer)
{
	uint32_t spawn_data = *p_spawn_data;
	uint32_t extend = 0;
	uint32_t entity = 0, ignored = 0, ignored_2 = 0, record = 0, table_address = 0;

	stop_enemy_at_edge(enemy);
	record = palette_record_06f120_ADDRESS;
	copy_palette_from_record(record, p_speed_y, &ignored, p_wave_data_pointer);
	entity = enemy;
	table_address = child_script_02ae20_ADDRESS;
	spawn_wave_from_entity(entity, p_sub_state, &spawn_data, p_speed_x, p_speed_y, p_speed_z, &ignored, &ignored_2, p_wave_data_pointer, &table_address, &extend);
	io_write8(enemy + 0x32u, 0x60u);
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	io_write8(enemy + 0x33u, 0u);
	*p_spawn_data = (*p_spawn_data & 0xFFFF0000u) | (spawn_data & 0xFFFFu);
}

/* Counts down the enemy's timer, stopping it at the edge, and on expiry plays a sound and resets the
   timer to either 0x68 or 0x48 depending on which tick it reached. */
void update_type_minus_77_timer(uint32_t enemy)
{
	uint8_t sound_byte = 0;
	uint8_t t1 = 0;

	stop_enemy_at_edge(enemy);
	t1 = io_read8(enemy + 0x32u);
	io_write8(enemy + 0x32u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(enemy + 0x33u, io_read8(enemy + 0x33u) + 1u);
	if (io_read8(enemy + 0x33u) == 1u)
	{
		sound_byte = 0x37u;
		queue_or_play_sound(sound_byte, 0u);
		io_write8(enemy + 0x32u, 0x68u);
		return;
	}
	sound_byte = 0x38u;
	queue_or_play_sound(sound_byte, 0u);
	io_write8(enemy + 0x32u, 0x48u);
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
}

/* Stops the enemy at the screen edge, then when the rider's sub-object is inactive, runs the scroll
   phases for the group. */
void update_rider_group(uint32_t enemy, uint32_t *p_sprite_index, uint32_t *p_result_flags, uint32_t *p_scroll_base, uint32_t *p_x_speed, uint32_t *p_y_speed, uint32_t *p_speed_flags, uint32_t *p_extra_flags, uint32_t *p_handler_type)
{
	uint32_t a1 = 0;

	stop_enemy_at_edge(enemy);
	a1 = unk_106158;
	r49 = a1;
	if (mem_read8(a1 + 2u) != 0u)
		return;
	render_rider_scroll(p_sprite_index, p_result_flags, p_scroll_base, p_x_speed, p_y_speed, p_speed_flags, p_extra_flags, p_handler_type);
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
}

/* Activates the rider's sub-objects, copies the palette from a record, sets the facing flags on all
   sprite layers, and activates four rider groups. */
void enable_rider_group(uint32_t enemy, uint32_t *p_sprite_index, uint32_t *p_sprite_count, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_fill_mask, uint32_t *p_source_data, uint32_t *p_first_entry)
{
	uint32_t a1 = 0, ignored = 0, record = 0;

	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	io_write8(enemy + 0x13u, 0xBu);
	io_write8(enemy + 0x16u, 0u);
	io_write16(enemy + 0x54u, 0x38u);
	record = palette_record_010d9e_ADDRESS;
	copy_palette_from_record(record, p_fill_mask, &ignored, p_first_entry);
	io_write8(enemy + 2u, io_read8(enemy + 2u) | 0x80u);
	io_write8(enemy + 0x82u, io_read8(enemy + 0x82u) | 0x80u);
	io_write8(enemy + 0x102u, io_read8(enemy + 0x102u) | 0x80u);
	io_write8(enemy + 0x182u, io_read8(enemy + 0x182u) | 0x80u);
	io_write8(enemy + 0x202u, io_read8(enemy + 0x202u) | 0x80u);
	io_write8(enemy + 0x282u, io_read8(enemy + 0x282u) | 0x80u);
	io_write8(enemy + 0x302u, io_read8(enemy + 0x302u) | 0x80u);
	io_write8(enemy + 0x382u, io_read8(enemy + 0x382u) | 0x80u);
	a1 = unk_10615C;
	mem_write8(a1 + 2u, mem_read8(a1 + 2u) | 0x80u);
	mem_write8(a1 + 0x82u, mem_read8(a1 + 0x82u) | 0x80u);
	r49 = SPRITE_RAM + 0x1C80u;
	activate_rider_group(p_sprite_index, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_source_data, p_first_entry);
	r49 = SPRITE_RAM + 0x1F80u;
	activate_rider_group(p_sprite_index, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_source_data, p_first_entry);
	r49 = SPRITE_RAM + 0x2280u;
	activate_rider_group(p_sprite_index, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_source_data, p_first_entry);
	r49 = SPRITE_RAM + 0x2580u;
	activate_rider_group(p_sprite_index, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_source_data, p_first_entry);
	unk_105805 = 0u;
	unk_1061A2 = 0u;
	unk_105830 = 1u;
	io_write8(enemy + 0x34u, 0x18u);
}

/* Sets the active flag on the rider's sub-objects, spawns its follow-up group, and resets its
   animations. */
void activate_rider_group(uint32_t *p_direction_byte, uint32_t *p_speed_byte, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_source_data, uint32_t *p_object_slot)
{
	uint32_t horse_rider = 0, ignored = 0;

	if (io_read8(r49 + 2u) == 0u)
		return;
	horse_rider = r49;
	io_write8(r49 + 2u, io_read8(r49 + 2u) | 0x80u);
	io_write8(r49 + 0x82u, io_read8(r49 + 0x82u) | 0x80u);
	io_write8(r49 + 0x102u, io_read8(r49 + 0x102u) | 0x80u);
	io_write8(r49 + 0x182u, io_read8(r49 + 0x182u) | 0x80u);
	io_write8(r49 + 0x202u, io_read8(r49 + 0x202u) | 0x80u);
	io_write8(r49 + 0x282u, io_read8(r49 + 0x282u) | 0x80u);
	horse_rider_spawn_followup_group(horse_rider, p_direction_byte, p_speed_byte, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot, &ignored);
	horse_rider_reset_animations(horse_rider);
}

/* Decrements the enemy's timer byte, and when it reaches one, increments a counter and a global tally. */
void decrement_enemy_timer(uint32_t enemy)
{
	uint8_t t1 = 0;

	t1 = io_read8(enemy + 0x34u);
	io_write8(enemy + 0x34u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		unk_104007++;
	}
}

/* Empty handler for an enemy type that does nothing each frame. */
void skip_rider_state_step(void)
{
}

/* Updates the rider enemy's map direction then dispatches on its state to set walk direction, check
   ground landing, check platform snap, or force idle. */
void update_rider_enemy_state(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_walk_speed, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint32_t walk_speed = *p_walk_speed;
	uint32_t d6 = 0;

	x_position |= r65 & 0xFF00u;
	walk_speed = (walk_speed & ~0xFFFFu) | (r67 & 0xFFFFu);
	update_rider_map_direction(x_position, (uint16_t)walk_speed, tile_number, enemy, p_collision_tile, p_collision_distance, &d6, p_target_slot);
	switch ((uint32_t)(int8_t)io_read8(enemy + 0x73u))
	{
	case 0:
		walk_speed = set_enemy_walk_direction(enemy);
		break;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		walk_speed = (walk_speed & ~0xFFFFu) | (r67 & 0xFFFFu);
		check_enemy_ground_landing(x_position, (uint16_t)walk_speed, tile_number, enemy, p_collision_tile, p_collision_distance, &d6, p_target_slot);
		break;
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		walk_speed = (walk_speed & ~0xFFFFu) | (r67 & 0xFFFFu);
		check_enemy_platform_snap(x_position, (uint16_t)walk_speed, tile_number, enemy, p_collision_tile, p_collision_distance, &d6, p_target_slot);
		break;
	case 3:
		force_player_idle_state(enemy);
		break;
	}
	*p_walk_speed = walk_speed;
	*p_updated_y_position = (*p_updated_y_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Sets the enemy's facing direction and speed based on its screen position, and resets several movement
   fields. */
uint32_t set_enemy_walk_direction(uint32_t enemy)
{
	uint16_t d0 = 0;
	uint32_t d1 = 0;

	io_write8(enemy + 0x60u, io_read8(enemy + 0x60u) & 0x3Fu);
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	io_write8(enemy + 0x13u, 0xEu);
	io_write8(enemy + 0x16u, 0u);
	io_write16(enemy + 0x7Au, 0u);
	d1 = 1u;
	d0 = 0x180u;
	if (io_read16(enemy + 0x50u) >= 0x100u)
	{
		d0 = (uint16_t)(0u - d0);
		d1 = (uint8_t)(d1 - 1u);
	}
	io_write16(enemy + 0x78u, d0);
	io_write8(enemy + 0x2Bu, d1);
	io_write16(enemy + 0x7Cu, 0x600u);
	io_write16(enemy + 0x7Eu, 0xFFC0u);
	r65 = d0;
	r67 = d1;
	return d1;
}

/* Stops the enemy at the screen edge, then checks ground collision when falling and lands the enemy on
   the surface. */
void check_enemy_ground_landing(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_tile_line, uint32_t *p_target_slot)
{
	uint32_t tile_line = *p_tile_line;
	uint32_t carry = 0, extend = 0;
	uint32_t y_position_2 = 0;

	stop_enemy_at_screen_edge(enemy);
	if (io_read16(enemy + 0x7Cu) == 0u)
	{
		io_write8(enemy + 0x16u, io_read8(enemy + 0x16u) & ~4u);
		io_write8(enemy + 0x96u, io_read8(enemy + 0x96u) & ~4u);
		io_write8(enemy + 0x116u, io_read8(enemy + 0x116u) & ~4u);
		io_write8(enemy + 0x196u, io_read8(enemy + 0x196u) & ~4u);
		io_write8(enemy + 0x216u, io_read8(enemy + 0x216u) & ~4u);
	}
	else if ((int16_t)io_read16(enemy + 0x7Cu) < 0)
	{
		clamp_object_y_position(enemy);
		tile_line = (uint16_t)x_position;
		r82 = tile_line;
		y_position_2 = (uint16_t)(y_position + 0x10u);
		check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_collision_distance, &tile_line, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry && (r76 & 0x800u) == 0u)
		{
			io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((*p_collision_distance & ~0xFFu) | (r79 & 0xFFu)));
			io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
			io_write16(enemy + 0x7Cu, 0x300u);
			io_write16(enemy + 0x7Eu, 0xFFC0u);
			io_write8(enemy + 0x16u, io_read8(enemy + 0x16u) & ~4u);
			io_write8(enemy + 0x96u, io_read8(enemy + 0x96u) & ~4u);
			io_write8(enemy + 0x116u, io_read8(enemy + 0x116u) & ~4u);
			io_write8(enemy + 0x196u, io_read8(enemy + 0x196u) & ~4u);
			io_write8(enemy + 0x216u, io_read8(enemy + 0x216u) & ~4u);
		}
	}
	*p_tile_line = (*p_tile_line & 0xFFFF0000u) | (tile_line & 0xFFFFu);
}

/* Checks the falling enemy's collision with the platform below and snaps the enemy onto it, clearing all
   velocities. */
void check_enemy_platform_snap(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_tile_line, uint32_t *p_target_slot)
{
	uint32_t tile_line = *p_tile_line;
	uint32_t carry = 0, extend = 0;
	uint32_t y_position_2 = 0;

	if ((int16_t)io_read16(enemy + 0x7Cu) < 0)
	{
		clamp_object_y_position(enemy);
		tile_line = (uint16_t)x_position;
		r82 = tile_line;
		y_position_2 = (uint16_t)(y_position + 0x10u);
		check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_collision_distance, &tile_line, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry && (r76 & 0x800u) == 0u)
		{
			io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((*p_collision_distance & ~0xFFu) | (r79 & 0xFFu)));
			io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + 0x10u);
			io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
			clear_object_velocities(enemy);
			io_write8(enemy + 0x16u, io_read8(enemy + 0x16u) & ~4u);
			io_write8(enemy + 0x96u, io_read8(enemy + 0x96u) & ~4u);
			io_write8(enemy + 0x116u, io_read8(enemy + 0x116u) & ~4u);
			io_write8(enemy + 0x196u, io_read8(enemy + 0x196u) & ~4u);
			io_write8(enemy + 0x216u, io_read8(enemy + 0x216u) & ~4u);
		}
	}
	*p_tile_line = (*p_tile_line & 0xFFFF0000u) | (tile_line & 0xFFFFu);
}

/* Resets the player to idle state when the player's state flags have bit 2 set, by clearing animation
   state, restoring the screen position, and resetting movement flags. */
void force_player_idle_state(uint32_t player)
{
	if ((io_read8(player + 0x16u) & 4u) == 0u)
		return;
	io_write8(player + 0x60u, io_read8(player + 0x60u) | 0x40u);
	io_write8(player + 0x31u, 2u);
	io_write16(player + 0xAu, io_read16(player + 0x62u));
	io_write8(player + 0xC3u, 1u);
	unk_104317 = 0u;
	unk_104308 = 0u;
	reset_player_to_idle(player);
}

/* Stops the enemy's horizontal movement when it reaches the edge of the screen on either side. */
void stop_enemy_at_screen_edge(uint32_t enemy)
{
	if (io_read16(enemy + 0x50u) < 0x80u)
	{
		if ((int16_t)io_read16(enemy + 0x78u) >= 0)
			return;
		io_write16(enemy + 0x7Au, 0u);
		io_write16(enemy + 0x78u, 0u);
		return;
	}
	if (io_read16(enemy + 0x50u) < 0x180u || (int16_t)io_read16(enemy + 0x78u) < 0)
		return;
	io_write16(enemy + 0x7Au, 0u);
	io_write16(enemy + 0x78u, 0u);
}

/* Checks whether the object is near any of four fixed screen positions in sprite RAM, returning the
   first one found or zero if none match. */
uint32_t check_screen_proximity_four(uint32_t object)
{
	uint32_t carry = 0;
	uint32_t other_object = 0;

	r49 = SPRITE_RAM + 0x1C80u;
	other_object = SPRITE_RAM + 0x1C80u;
	carry = check_object_screen_proximity(object, other_object);
	if (carry == 0u)
	{
		r49 = SPRITE_RAM + 0x1F80u;
		other_object = SPRITE_RAM + 0x1F80u;
		carry = check_object_screen_proximity(object, other_object);
		if (carry == 0u)
		{
			r49 = SPRITE_RAM + 0x2280u;
			other_object = SPRITE_RAM + 0x2280u;
			carry = check_object_screen_proximity(object, other_object);
			if (carry == 0u)
			{
				r49 = SPRITE_RAM + 0x2580u;
				other_object = SPRITE_RAM + 0x2580u;
				return check_object_screen_proximity(object, other_object);
			}
		}
	}
	return carry;
}

/* Checks whether one object is within a small screen-distance of another by comparing their screen
   coordinates, returning whether it is close. */
uint32_t check_object_screen_proximity(uint32_t object, uint32_t other_object)
{
	uint32_t carry = 0;
	uint16_t d0 = 0;

	d0 = (uint16_t)(io_read16(object + 0x54u) - io_read16(other_object + 0x54u) + 0x28u);
	carry = d0 < 0x51u;
	if (d0 < 0x51u)
	{
		d0 = (uint16_t)(io_read16(object + 0x50u) - io_read16(other_object + 0x50u) + 0x28u);
		carry = d0 < 0x51u;
	}
	r65 = d0;
	return carry;
}

/* Scans the sprite RAM for an unused slot near the given object's screen position and, if found, marks
   it and advances the object's counter. */
uint32_t find_nearby_sprite_slot(uint32_t object)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint16_t d0 = 0, d1 = 0;
	uint32_t a1 = 0;
	uint8_t t1 = 0;

	a1 = SPRITE_RAM + 0x2880u;
	for (;;)
	{
		if (io_read8(a1 + 2u) != 0u)
		{
			d0 = (uint16_t)(io_read16(a1 + 0x50u) - io_read16(object + 0x3Cu) + 0x38u);
			r65 = d0;
			if (d0 < 0x70u)
			{
				d1 = (uint16_t)(io_read16(a1 + 0x54u) - io_read16(object + 0x3Eu) + 0x38u);
				r67 = d1;
				if (d1 < 0x70u)
					break;
			}
		}
		a1 += 0x80u;
		carry = a1 < SPRITE_RAM + 0x3880u;
		if (a1 >= SPRITE_RAM + 0x3880u)
		{
			r49 = a1;
			return carry;
		}
	}
	io_write8(object + 0x40u, 0u);
	carry = d1 < 0x38u;
	if (d1 >= 0x38u)
	{
		t1 = io_read8(object + 0x40u);
		carry = (uint8_t)(t1 + 1u) < t1;
		io_write8(object + 0x40u, t1 + 1u);
	}
	carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	r49 = a1;
	return carry;
}

/* Dispatches the enemy's state through init, update, clamp, and slot-clear handlers for the type minus
   77 object. */
uint32_t dispatch_type_minus_77_state(uint32_t return_value, uint16_t state, uint32_t enemy)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		return init_type_minus_77_parts(enemy);
	case 4:
		update_type_minus_77_parts(enemy);
		return return_value;
	case 8:
		clamp_enemy_vertical_position(enemy);
		return return_value;
	case 12:
		check_and_clear_enemy_slots(enemy);
		return return_value;
	}
	unreachable();
}

/* Initializes an object from the type minus 77 parts table, setting its speed, flags, and Y position. */
uint32_t init_type_minus_77_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x3F80Au);
	io_write8(object + 6u, 2u);
	io_write8(object + 0x13u, 0xDu);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 0x78u, 0x180u);
	io_write16(object + 0x7Cu, 0x400u);
	io_write16(object + 0x7Eu, 0xFFC0u);
	data_pointer = type_minus_77_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	return d4;
}

/* Clamps the Y position of the object and advances its state counter when it reaches the bottom
   threshold. */
void update_type_minus_77_parts(uint32_t object)
{
	if ((int16_t)io_read16(object + 0x7Cu) < 0)
	{
		clamp_object_y_position(object);
		if (io_read16(object + 0x54u) < 0x41u)
		{
			io_write16(object + 0x54u, 0x40u);
			io_write16(object + 0x7Cu, 0x100u);
			io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
		}
	}
}

/* Clamps the enemy's vertical position if it goes negative, resets velocities and increments a counter
   when the Y value at offset 0x54 is below a threshold. */
void clamp_enemy_vertical_position(uint32_t enemy)
{
	if ((int16_t)io_read16(enemy + 0x7Cu) < 0)
	{
		clamp_object_y_position(enemy);
		if (io_read16(enemy + 0x54u) < 0x41u)
		{
			io_write16(enemy + 0x54u, 0x40u);
			clear_object_velocities(enemy);
			io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) + 1u);
			check_and_clear_enemy_slots(enemy);
			return;
		}
	}
	check_and_clear_enemy_slots(enemy);
}

/* Clears the enemy slot table if the global flag at 0x43 is set, otherwise leaves it unchanged. */
void check_and_clear_enemy_slots(uint32_t table_base)
{
	uint32_t a1 = 0;

	a1 = unk_106158;
	r49 = a1;
	if (mem_read8(a1 + 0x43u) != 0u)
		clear_enemy_slot_table(table_base);
}

/* Resets scroll state and calls render_scroll_phases to render the camera scroll phases for the rider's
   layers. */
void render_rider_scroll(uint32_t *p_scroll_accumulator, uint32_t *p_result_flags, uint32_t *p_scroll_base, uint32_t *p_x_speed, uint32_t *p_y_speed, uint32_t *p_speed_flags, uint32_t *p_extra_flags, uint32_t *p_handler_type)
{
	uint32_t d1 = 0, d2 = 0, ignored = 0;

	unk_106000 = 0u;
	unk_106002 = 0u;
	unk_106004 = 0u;
	unk_106006 = 0u;
	unk_104302 = 0u;
	unk_1060AC = 1u;
	unk_10609A = unk_106012;
	unk_10609E = unk_10601A;
	unk_1060AB = unk_106008;
	unk_106008 = (unk_106008 | 0x11u) & 0x7Fu;
	d1 = 0x40000u;
	unk_1060AA = 0x58u;
	d2 = 0xFEA00000u;
	if ((unk_106009 & 1u) != 0u)
	{
		d1 = 0u - d1;
		d2 = 0u - d2;
	}
	unk_106012 += d2;
	unk_106012 &= ~0x1FFFFFu;
	unk_1040F8 = d1;
	d1 = 0x40000u;
	d2 = 0xFEA00000u;
	if ((unk_106009 & 4u) != 0u)
	{
		d1 = 0u - d1;
		d2 = 0u - d2;
	}
	unk_10601A += d2;
	unk_10601A &= ~0x1FFFFFu;
	unk_104100 = d1;
	unk_1060AD = 0u;
	render_scroll_phases(p_scroll_accumulator, p_result_flags, p_scroll_base, p_x_speed, p_y_speed, p_speed_flags, p_extra_flags, p_handler_type, &ignored);
	unk_1060AD = 1u;
}

/* Initializes the next batch of enemies for a wave from the entity's script, setting their speeds and
   returning the spawn count. */
void stream_handler_02b314(uint32_t enemy, uint32_t *p_return_value, uint32_t *p_spawn_data, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_object_pointer, uint32_t *p_wave_data_pointer, uint32_t *p_table_address)
{
	uint32_t spawn_data = *p_spawn_data;
	uint32_t extend = 0;
	uint32_t ignored = 0, table_address = 0;

	table_address = child_script_02b32a_ADDRESS;
	initialise_wave_batch(enemy, table_address, &ignored, &spawn_data, p_speed_x, p_speed_y, p_speed_z, p_object_pointer, p_wave_data_pointer, p_table_address, &extend);
	*p_return_value = r64 & 0xFFu;
	*p_spawn_data = (*p_spawn_data & 0xFFFF0000u) | (spawn_data & 0xFFFFu);
}

/* Dispatches on the state byte to initialize platform parts, check platform snap-down, or update
   platform parts for the enemy. */
void dispatch_platform_snap_state(uint32_t tile_number, uint16_t state, uint32_t enemy, uint32_t *p_result, uint32_t *p_collision_distance, uint32_t *p_tile_line, uint32_t *p_target_slot)
{
	uint32_t tile_line = *p_tile_line;

	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		*p_result = init_type_minus_109_parts(enemy);
		break;
	case 4:
		check_enemy_platform_snap_down(tile_number, enemy, p_result, p_collision_distance, &tile_line, p_target_slot);
		break;
	case 8:
		update_type_minus_109_parts(enemy);
		break;
	}
	*p_tile_line = (*p_tile_line & 0xFFFF0000u) | (tile_line & 0xFFFFu);
}

/* Initializes an object from the type minus 109 parts table, setting its speed, flags, and Y position. */
uint32_t init_type_minus_109_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x3F80Au);
	data_pointer = type_minus_109_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x13u, 0xFu);
	io_write8(object + 6u, 0x40u);
	io_write16(object + 0x7Eu, 0xFFC0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Checks the enemy's collision with the platform below and snaps the enemy down onto it, resetting
   velocities and advancing the state counter. */
void check_enemy_platform_snap_down(uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_tile_line, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, y_position = 0;

	clamp_object_y_position(enemy);
	d6 = 0u;
	r82 = 0u;
	y_position = 0xFFF7u;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_collision_distance, &d6, &y_position, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry)
	{
		io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((*p_collision_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(enemy + 6u, 0x40u);
		io_write16(enemy + 0x7Cu, 0x300u);
		io_write16(enemy + 0x78u, 0x80u);
		io_write8(enemy + 0x13u, 0x10u);
		io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) + 1u);
	}
	*p_tile_line = (*p_tile_line & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Clamps the Y position of the object to prevent it from falling too far. */
void update_type_minus_109_parts(uint32_t object)
{
	if ((int16_t)io_read16(object + 0x7Cu) < 0)
		clamp_object_y_position(object);
}

/* Looks up the state handler by index, calls it (initializing type 2 parts or returning zero), then
   checks the object against group bounds. */
uint32_t dispatch_state_handler(uint32_t result, uint16_t state_index, uint32_t object)
{
	uint32_t bounds = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_040fec, 0x8u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case init_type_2_parts_ADDRESS:
		result = init_type_2_parts(object);
		break;
	case return_zero_ADDRESS:
		return_zero();
		break;
	case return_zero_alt_ADDRESS:
		return_zero_alt();
		break;
	}
	bounds = box_01448e_ADDRESS;
	check_group_bounds(object, bounds);
	return result;
}

/* Initializes an object from the type 2 parts table and increments its state counter. */
uint32_t init_type_2_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x42C02u);
	data_pointer = type_2_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Returns zero without performing any action. */
void return_zero(void)
{
}

/* Returns zero without performing any action. */
void return_zero_alt(void)
{
}

/* Dispatches the type 35 object's state, optionally spawning variant 0xA5, then checks the object
   against the group bounds. */
uint32_t dispatch_type_35_state_a(uint32_t return_value, uint16_t state, uint32_t object)
{
	uint32_t bounds = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_041042, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case return_zero_ADDRESS:
		return_zero();
		break;
	case return_zero_alt_ADDRESS:
		return_zero_alt();
		break;
	case spawn_type_35_variant_a5_ADDRESS:
		return_value = spawn_type_35_variant_a5(object);
		break;
	}
	bounds = box_01448e_ADDRESS;
	check_group_bounds(object, bounds);
	return return_value;
}
