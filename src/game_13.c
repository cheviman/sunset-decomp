/**
 *    Name:        game_13.c
 *    Description: the game's functions, part 13 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Resets the enemy's animation and movement fields to their initial values and updates the sprite frame
   counter. */
uint32_t init_enemy_object_state(uint32_t count, uint32_t enemy)
{
	io_write8(enemy + 3u, io_read8(enemy + 3u) & 0x7Fu);
	io_write8(enemy + 0x31u, 0xFDu);
	io_write8(enemy + 0xFu, 8u);
	io_write16(enemy + 0x7Cu, 0x80u);
	io_write8(enemy + 0x74u, 0x20u);
	io_write8(enemy + 0x16u, 0u);
	io_write8(enemy + 0x60u, 0u);
	io_write8(enemy + 0x6Cu, 0x3Fu);
	count = update_sprite_frame_counter(count, enemy);
	io_write8(enemy + 6u, 0x40u);
	return count;
}

/* Spawns a horse for the enemy by copying its direction, setting the gallop animation and speed, and
   advancing the enemy's animation timer. */
void spawn_enemy_horse(uint32_t enemy)
{
	io_write8(enemy + 0x6Eu, io_read8(enemy + 0x43u));
	io_write8(enemy + 0x60u, 0x80u);
	io_write8(enemy + 0x6Fu, 0u);
	io_write16(enemy + 0xAu, io_read16(enemy + 0x62u));
	io_write16(enemy + 0x32u, 0x1A4u);
	io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) + 1u);
	io_write8(enemy + 0x71u, io_read8(enemy + 0x71u) + 1u);
}

/* Searches through sprite slot ranges for a free direction slot and advances the enemy's sprite index by
   two. */
void advance_enemy_sprite_slot(uint32_t enemy)
{
	uint32_t carry = 0;
	uint8_t direction_bit = 0;
	uint32_t enemy_2 = 0;

	direction_bit = io_read8(enemy + 0x43u) & 1u;
	r49 = SPRITE_RAM + 0x1C80u;
	enemy_2 = SPRITE_RAM + 0x1C80u;
	carry = check_enemy_direction_bit(direction_bit, enemy_2);
	if (carry == 0u)
	{
		r49 = SPRITE_RAM + 0x1F80u;
		enemy_2 = SPRITE_RAM + 0x1F80u;
		carry = check_enemy_direction_bit(direction_bit, enemy_2);
		if (carry == 0u)
		{
			r49 = SPRITE_RAM + 0x2280u;
			enemy_2 = SPRITE_RAM + 0x2280u;
			carry = check_enemy_direction_bit(direction_bit, enemy_2);
			if (carry == 0u)
			{
				r49 = SPRITE_RAM + 0x2580u;
				enemy_2 = SPRITE_RAM + 0x2580u;
				carry = check_enemy_direction_bit(direction_bit, enemy_2);
				if (carry)
					io_write8(enemy + 0x71u, io_read8(enemy + 0x71u) + 1u);
				io_write8(enemy + 0x71u, io_read8(enemy + 0x71u) + 1u);
				return;
			}
		}
	}
	io_write8(enemy + 0x71u, io_read8(enemy + 0x71u) + 1u);
	io_write8(enemy + 0x71u, io_read8(enemy + 0x71u) + 1u);
}

/* Returns whether the enemy is active and the bit for the given direction index is clear in its
   direction mask. */
uint32_t check_enemy_direction_bit(uint8_t direction_bit, uint32_t enemy)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;

	carry = 0u;
	if (io_read8(enemy + 2u) != 0u && (io_read8(enemy + 0x27u) & shl32(1u, (int)(direction_bit))) == 0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	return carry;
}

/* Sets the enemy's speed to sixty and advances its animation timer by one. */
void set_enemy_speed(uint32_t enemy)
{
	io_write16(enemy + 0x32u, 0x3Cu);
	io_write8(enemy + 0x71u, io_read8(enemy + 0x71u) + 1u);
}

/* Resets the dying enemy's death state or advances its fall timer, transitioning to a ground landing
   when the timer expires. */
void update_dying_enemy_fall(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_output_slot)
{
	uint32_t x_position = *p_x_position;
	uint32_t y_position = *p_y_position;
	uint32_t target_slot = *p_target_slot;

	if ((int8_t)io_read8(enemy + 0x31u) < 0)
		reset_enemy_death_state(enemy);
	else
	{
		io_write16(enemy + 0x32u, io_read16(enemy + 0x32u) - 1u);
		x_position = (x_position & ~0xFFu) | io_read8(enemy + 0x2Au);
		x_position = (x_position & ~0xFFu) | (uint8_t)(x_position - 2u);
		if ((uint8_t)x_position >= 2u || (int16_t)io_read16(enemy + 0x32u) >= 0)
			run_rider_direction_handler(enemy, &x_position, &y_position, p_collision_tile, p_y_distance, &target_slot, p_output_slot);
		else
		{
			io_write8(enemy + 0x71u, io_read8(enemy + 0x71u) + 1u);
			io_write8(enemy + 0x2Au, 0u);
			io_write8(enemy + 0x75u, 0u);
			io_write16(enemy + 0x7Au, 0u);
			io_write16(enemy + 0x78u, 0u);
			io_write16(enemy + 0x7Eu, 0u);
			io_write16(enemy + 0x7Cu, 0u);
			target_slot = (target_slot & ~0xFFFFu) | 0x707u;
			if (io_read8(enemy + 0x43u) != 0xEu)
				target_slot = (target_slot & ~0xFFFFu) | ((uint16_t)target_slot >> 8);
			io_write8(enemy + 0x13u, target_slot);
			io_write8(enemy + 0x16u, 0u);
			r82 = target_slot;
		}
	}
	*p_x_position = x_position;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
	*p_target_slot = target_slot;
}

/* Resets the enemy's death state if it is dying, otherwise runs its normal movement and collision
   handler. */
void update_enemy_death_or_move(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_output_slot)
{
	uint32_t y_position = *p_y_position;

	if ((int8_t)io_read8(enemy + 0x31u) < 0)
		reset_enemy_death_state(enemy);
	else
		run_rider_direction_handler(enemy, p_x_position, &y_position, p_collision_tile, p_y_distance, p_target_slot, p_output_slot);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Resets the enemy's death state by clearing its timers and velocities, setting the sprite to frame 8,
   and playing a sound. */
void reset_enemy_death_state(uint32_t enemy)
{
	uint8_t sound_byte = 0;

	io_write8(enemy + 0x71u, 8u);
	io_write8(enemy + 0x60u, 0u);
	io_write8(enemy + 0x2Au, 8u);
	io_write8(enemy + 0x73u, 0u);
	io_write16(enemy + 0x7Au, 0u);
	io_write16(enemy + 0x78u, 0u);
	io_write16(enemy + 0x7Eu, 0u);
	io_write16(enemy + 0x7Cu, 0u);
	io_write8(enemy + 0x31u, 1u);
	sound_byte = 6u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Resets the enemy's death state when its timer has expired, otherwise increments a counter each frame
   while a bit is set. */
void update_enemy_death_timer(uint32_t enemy)
{
	if ((int8_t)io_read8(enemy + 0x31u) < 0)
	{
		reset_enemy_death_state(enemy);
		return;
	}
	if ((io_read8(enemy + 0x16u) & 4u) != 0u)
		io_write8(enemy + 0x71u, io_read8(enemy + 0x71u) + 1u);
}

/* Dispatches enemy type 0x0E through its state handler table and updates the sprite frame bounds. */
void dispatch_enemy_type_0x0e_state(uint16_t state_index, uint32_t enemy, uint32_t *p_spawn_count, uint32_t *p_spawn_result, uint32_t *p_frame_count)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_023b8a, 0x10u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case spawn_enemy_type_0x0e_ADDRESS:
		spawn_enemy_type_0x0e(enemy, p_spawn_count, p_spawn_result);
		break;
	case update_enemy_horse_timer_ADDRESS:
		update_enemy_horse_timer(enemy);
		break;
	case update_enemy_horse_position_ADDRESS:
		update_enemy_horse_position(enemy);
		break;
	case reset_enemy_horse_state_ADDRESS:
		reset_enemy_horse_state();
		break;
	case update_enemy_spawn_timer_ADDRESS:
		update_enemy_spawn_timer(enemy);
		break;
	case tick_enemy_spawn_timer_ADDRESS:
		tick_enemy_spawn_timer(enemy);
		break;
	case update_enemy_byte_timer_ADDRESS:
		update_enemy_byte_timer(enemy);
		break;
	}
	*p_frame_count = update_enemy_frame_bounds(*p_frame_count, enemy);
}

/* Dispatches enemy type 0x0F through its state handler table and updates the sprite frame bounds. */
void dispatch_enemy_type_0x0f_state(uint16_t state_index, uint32_t enemy, uint32_t *p_spawn_count, uint32_t *p_spawn_result, uint32_t *p_frame_count)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_023bbc, 0x10u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case spawn_enemy_type_0x0f_ADDRESS:
		spawn_enemy_type_0x0f(enemy, p_spawn_count, p_spawn_result);
		break;
	case update_enemy_horse_timer_ADDRESS:
		update_enemy_horse_timer(enemy);
		break;
	case update_enemy_horse_position_ADDRESS:
		update_enemy_horse_position(enemy);
		break;
	case reset_enemy_horse_state_ADDRESS:
		reset_enemy_horse_state();
		break;
	case update_enemy_spawn_timer_ADDRESS:
		update_enemy_spawn_timer(enemy);
		break;
	case tick_enemy_spawn_timer_ADDRESS:
		tick_enemy_spawn_timer(enemy);
		break;
	case update_enemy_byte_timer_ADDRESS:
		update_enemy_byte_timer(enemy);
		break;
	}
	*p_frame_count = update_enemy_frame_bounds(*p_frame_count, enemy);
}

/* Updates the sprite frame counter and checks the enemy against its group bounds. */
uint32_t update_enemy_frame_bounds(uint32_t count, uint32_t enemy)
{
	uint32_t bounds = 0;

	count = update_sprite_frame_counter(count, enemy);
	bounds = box_01448e_ADDRESS;
	check_group_bounds(enemy, bounds);
	return count;
}

/* Sets the enemy's type to 0x0E and its sprite identifiers, then spawns it from the ROM table. */
void spawn_enemy_type_0x0e(uint32_t enemy, uint32_t *p_spawn_count, uint32_t *p_spawn_result)
{
	io_write8(enemy + 0x43u, 0xEu);
	io_write8(enemy + 0xECu, 0x52u);
	io_write8(enemy + 0x16Cu, 0x52u);
	spawn_enemy_from_table(enemy, p_spawn_count, p_spawn_result);
}

/* Sets the enemy's type to 0x0F and its sprite identifiers, then spawns it from the ROM table. */
void spawn_enemy_type_0x0f(uint32_t enemy, uint32_t *p_spawn_count, uint32_t *p_spawn_result)
{
	io_write8(enemy + 0x43u, 0xFu);
	io_write8(enemy + 0xECu, 0x53u);
	io_write8(enemy + 0x16Cu, 0x53u);
	spawn_enemy_from_table(enemy, p_spawn_count, p_spawn_result);
}

/* Loads enemy data from a ROM table, looks up the spawn entry, and sets the enemy's vertical position
   based on its screen coordinates. */
void spawn_enemy_from_table(uint32_t enemy, uint32_t *p_count, uint32_t *p_spawn_result)
{
	uint16_t d0 = 0;
	uint32_t data_pointer = 0, ignored = 0;

	io_write32(enemy + 0x4Cu, 0x37416u);
	data_pointer = part_records_023c52_ADDRESS;
	load_object_data_from_table(enemy, p_count, &ignored, &data_pointer);
	*p_spawn_result = lookup_spawn_table_entry(enemy);
	d0 = 0x380u;
	if ((int16_t)io_read16(enemy + 0x50u) < 0 || io_read16(enemy + 0x50u) < 0x100u)
		d0 = 0x480u;
	io_write16(enemy + 0x78u, d0);
	io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) + 1u);
}

/* Counts down the enemy's horse timer and resets the horse state each cycle, advancing the enemy's state
   when the timer expires. */
void update_enemy_horse_timer(uint32_t enemy)
{
	uint16_t t1 = 0;

	if ((unk_104302 & 0x80u) != 0u)
	{
		io_write16(enemy + 0x78u, 0x100u);
		return;
	}
	t1 = io_read16(enemy + 0x32u);
	io_write16(enemy + 0x32u, t1 - 1u);
	if (t1 != 1u)
	{
		reset_enemy_horse_state();
		return;
	}
	io_write8(enemy + 0x83u, io_read8(enemy + 0x83u) | 0x80u);
	io_write16(enemy + 0x32u, 0x3Cu);
	io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) + 1u);
}

/* Updates the enemy horse's position, resetting its state if the flag is set or the position is below
   the threshold, otherwise moving it forward. */
void update_enemy_horse_position(uint32_t object)
{
	if ((unk_104302 & 0x80u) != 0u)
	{
		io_write16(object + 0x78u, 0x100u);
		return;
	}
	if (io_read16(object + 0x50u) < 0x180u)
	{
		reset_enemy_horse_state();
		return;
	}
	io_write16(object + 0x78u, 0x380u);
	reset_enemy_horse_state();
}

/* Resets the enemy's horse state to its initial values for the next animation cycle. */
void reset_enemy_horse_state(void)
{
}

/* Decrements the enemy spawn timer and initializes the spawn object when the timer reaches zero,
   resetting position if the flag is set. */
void update_enemy_spawn_timer(uint32_t object)
{
	uint16_t t1 = 0;

	if ((unk_104302 & 0x80u) != 0u)
		io_write16(object + 0x78u, 0x100u);
	t1 = io_read16(object + 0x32u);
	io_write16(object + 0x32u, t1 - 1u);
	if (t1 != 1u)
		return;
	init_enemy_spawn_object(object);
}

/* Initializes the enemy spawn object, setting its animation state, timer, and spawn direction. */
void init_enemy_spawn_object(uint32_t object)
{
	io_write16(object + 0x78u, 0x100u);
	io_write8(object + 0x60u, 0u);
	io_write8(object + 0x31u, 4u);
	io_write8(object + 0x13u, 0xFu);
	io_write8(object + 0x16u, 0u);
}

/* Ticks the enemy spawn timer and decrements the spawn counter when the timer expires. */
void tick_enemy_spawn_timer(uint32_t object)
{
	uint8_t t1 = 0;

	if ((io_read8(object + 0x74u) & 1u) == 0u)
		io_write16(object + 0x88u, io_read16(object + 0x88u) + 1u);
	io_write8(object + 0x8Fu, io_read8(object + 0x8Fu) + 1u);
	io_write8(object + 0x96u, io_read8(object + 0x96u) | 1u);
	t1 = io_read8(object + 0x74u);
	io_write8(object + 0x74u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x74u, 0x10u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
	}
}

/* Decrements the byte timer at offset 0x74 and initializes the spawn object when the timer reaches zero. */
void update_enemy_byte_timer(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x74u);
	io_write8(object + 0x74u, t1 - 1u);
	if (t1 == 1u)
	{
		init_enemy_spawn_object(object);
		return;
	}
}

/* Reads the current map scroll direction and updates the enemy spawn direction accordingly. */
void update_enemy_spawn_direction(uint32_t object)
{
	uint8_t d7 = 0;

	d7 = (uint8_t)mem_read16(r50);
	if (io_read8(object + 0x43u) != 0xEu)
		d7++;
	io_write8(object + 0x13u, d7);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
}

/* Reads a signed offset from the level data stream and stores it in the object's spawn position fields. */
void stream_handler_023d3c(uint32_t object, uint32_t *p_stream_value, uint32_t *p_table_pointer, uint32_t *p_stream_pointer)
{
	uint16_t stream_value = 0;

	*p_table_pointer = data_023d54_ADDRESS;
	stream_value = (uint16_t)((uint32_t)mem_read16(*p_stream_pointer) << 1);
	io_write16(object + 0xDCu, TABLE16(data_023d54, (uint32_t)(int16_t)stream_value));
	io_write16(object + 0x15Cu, TABLE16(data_023d54, (uint32_t)(int16_t)stream_value));
	r82 = stream_value;
	*p_stream_pointer += 2u;
	*p_stream_value = (*p_stream_value & 0xFFFF0000u) | stream_value;
}

/* Searches the spawn table for the entry matching the object's position and stores the result. */
uint32_t lookup_spawn_table_entry(uint32_t object)
{
	uint8_t d7 = 0;
	uint16_t count = 0, d4 = 0;
	uint32_t d5 = 0;
	uint16_t t1 = 0;

	d4 = io_read16(object + 0x54u);
	d5 = 0u;
	count = 5u;
	r84 = 5u;
	do
	{
		if ((int16_t)TABLE16(data_023d94, 0x2u + (uint32_t)(int16_t)d5) <= (int16_t)d4)
			break;
		d5 = (uint16_t)(d5 + 4u);
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	d7 = (uint8_t)TABLE16(data_023d94, (uint32_t)(int16_t)d5);
	io_write8(object + 6u, d7);
	io_write8(object + 0x86u, d7);
	io_write8(object + 0x106u, d7);
	io_write8(object + 0x186u, d7);
	r76 = d4;
	r79 = d5;
	return d5;
}

/* Clears the byte at offset 0x2B and increments the stream handler's counter by two. */
void stream_handler_023db0(uint32_t object, uint32_t stream_data)
{
	io_write8(object + 0x2Bu, 0u);
	stream_handler_023db4(stream_data);
}

/* Increments the enemy spawn counter by two. */
void stream_handler_023db4(uint32_t object)
{
	io_write8(object + 0x6Cu, io_read8(object + 0x6Cu) + 2u);
}

/* Decreases the object's byte at offset 0x6C by two, used as a stream handler for a timed or animated
   object. */
void stream_handler_023dba(uint32_t object)
{
	io_write8(object + 0x6Cu, io_read8(object + 0x6Cu) - 2u);
}

/* Sets the object's word at offset 0x78 to a position based on whether it is below a threshold,
   increments a counter at offset 0x71, and stores the high byte of the position. */
void update_stream_position(uint32_t object)
{
	uint16_t d0 = 0;

	d0 = 0x480u;
	if (io_read16(object + 0x78u) < 0x400u)
		d0 = 0x380u;
	io_write16(object + 0x78u, d0);
	io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
	r65 = d0;
}

/* Applies scroll speed, then dispatches the group part's state through a table to spawn, flash, or
   handle the part. */
void dispatch_group_part_state_table(uint16_t state_index, uint32_t object, uint32_t *p_y_position, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_output_slot)
{
	uint32_t y_position = *p_y_position;
	uint32_t jump_target = 0;

	apply_scroll_speed_upper(object);
	jump_target = TABLE32(state_handlers_023de8, 0x8u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case spawn_group_part_facing_ADDRESS:
		spawn_group_part_facing(y_position, object, p_collision_tile, p_y_distance, p_target_slot, p_output_slot);
		break;
	case empty_handler_one_ADDRESS:
		empty_handler_one();
		break;
	case hit_and_flash_enemy_ADDRESS:
		*p_target_slot = hit_and_flash_enemy(*p_target_slot, state_index, object);
		break;
	case group_part_common_handler_ADDRESS:
		group_part_common_handler(object, &y_position, p_collision_tile, p_y_distance, p_target_slot, p_output_slot);
		break;
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Dispatches the group part's walk state to spawn a walking part, handle hit, or run the common handler. */
void dispatch_group_part_walk(uint16_t state, uint32_t object, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_023e04, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_group_part_facing_walk_ADDRESS:
		spawn_group_part_facing_walk(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case empty_handler_one_ADDRESS:
		empty_handler_one();
		break;
	case apply_enemy_hit_response_ADDRESS:
		*p_y_position = apply_enemy_hit_response(*p_y_position, state, object);
		break;
	case group_part_common_handler_ADDRESS:
		group_part_common_handler(object, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	}
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Dispatches the group part's state to advance its animation by a large step and spawn a facing part. */
void dispatch_group_part_large_step(uint16_t state, uint32_t object, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_023e20, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_group_part_facing_large_step_ADDRESS:
		spawn_group_part_facing_large_step(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case empty_handler_one_ADDRESS:
		empty_handler_one();
		break;
	case apply_enemy_hit_response_ADDRESS:
		*p_y_position = apply_enemy_hit_response(*p_y_position, state, object);
		break;
	case group_part_common_handler_ADDRESS:
		group_part_common_handler(object, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	}
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Dispatches the group part's state to initialize it from a table, then clears its slot if its speed
   fields are negative. */
void dispatch_group_part_init(uint16_t state, uint32_t object, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_023e3c, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case init_object_with_table_ADDRESS:
		init_object_with_table(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case empty_handler_one_ADDRESS:
		empty_handler_one();
		break;
	case apply_enemy_hit_response_ADDRESS:
		*p_y_position = apply_enemy_hit_response(*p_y_position, state, object);
		break;
	case group_part_common_handler_ADDRESS:
		group_part_common_handler(object, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	}
	if ((int16_t)io_read16(object + 0x50u) < 0 || (int16_t)io_read16(object + 0x54u) < 0)
		clear_enemy_slot_table(object);
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Dispatches the group part's state to advance its animation by a medium step and spawn a facing part. */
void dispatch_group_part_medium_step(uint16_t state, uint32_t object, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_023e6c, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_group_part_facing_medium_step_ADDRESS:
		spawn_group_part_facing_medium_step(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case empty_handler_one_ADDRESS:
		empty_handler_one();
		break;
	case apply_enemy_hit_response_ADDRESS:
		*p_y_position = apply_enemy_hit_response(*p_y_position, state, object);
		break;
	case group_part_common_handler_ADDRESS:
		group_part_common_handler(object, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	}
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Resets the object's facing flag and animation offset, then spawns a group part with a facing-direction
   update. */
void spawn_group_part_facing(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	io_write32(object + 0x148u, 0x152ACu);
	io_write8(object + 0x40u, 0u);
	spawn_group_part_with_facing(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Advances the object's walk cycle and spawns a group part, nudging its position when the walk direction
   flag is set. */
void spawn_group_part_facing_walk(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	io_write16(object + 0x54u, io_read16(object + 0x54u) + 2u);
	io_write32(object + 0xC8u, 0x152ACu);
	io_write8(object + 0x40u, 1u);
	if (unk_104300 != 2u)
	{
		spawn_group_part_with_facing(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	}
	io_write16(object + 0x50u, io_read16(object + 0x50u) - 2u);
	spawn_group_part_with_facing(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Advances the object's animation frame by a large step and spawns a group part with a facing-direction
   update. */
void spawn_group_part_facing_large_step(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	io_write16(object + 0x54u, io_read16(object + 0x54u) + 5u);
	io_write32(object + 0xC8u, 0x152ACu);
	io_write8(object + 0x40u, 1u);
	spawn_group_part_with_facing(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Advances the object's animation frame by a medium step and spawns a group part with a facing-direction
   update. */
void spawn_group_part_facing_medium_step(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	io_write16(object + 0x54u, io_read16(object + 0x54u) + 4u);
	io_write32(object + 0xC8u, 0x152ACu);
	io_write8(object + 0x40u, 1u);
	spawn_group_part_with_facing(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Loads a group part's data from a dedicated table, sets its collision size, runs the map collision and
   facing-direction update, and advances its animation frame. */
void spawn_group_part_with_facing(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint16_t sprite_flags = 0;
	uint32_t data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x3820Au);
	io_write8(object + 0x6Cu, 0x28u);
	data_pointer = part_records_023f3c_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_pointer);
	*p_y_position = 0u;
	r82 = 0u;
	r84 = 0u;
	sprite_flags = 0u;
	update_map_collision_direction(tile_number, sprite_flags, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
}

/* Initializes the object's position and flags, loads part data from a table, and runs a map collision
   check to orient the object. */
void init_object_with_table(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_spawn_type, uint32_t *p_target_slot)
{
	uint16_t sprite_flags = 0;
	uint32_t data_pointer = 0, ignored = 0;

	io_write16(object + 0x54u, io_read16(object + 0x54u) + 0x87u);
	io_write32(object + 0xC8u, 0x152ACu);
	io_write8(object + 0x40u, 1u);
	io_write32(object + 0x4Cu, 0x3820Au);
	io_write8(object + 0x6Cu, 0x28u);
	data_pointer = part_records_023f54_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_pointer);
	*p_spawn_type = 0u;
	r82 = 0u;
	r84 = 0u;
	sprite_flags = 0u;
	update_map_collision_direction(tile_number, sprite_flags, object, p_collision_tile, p_y_distance, p_spawn_type, p_target_slot);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
}

/* Empty function with no effect; likely a stub or placeholder in the original code. */
void empty_handler_one(void)
{
}

/* Applies the enemy hit response (sprite and sound) and sets the enemy's flash flag to make it blink. */
uint32_t hit_and_flash_enemy(uint32_t seed, uint16_t wave_seed, uint32_t enemy)
{
	seed = apply_enemy_hit_response(seed, wave_seed, enemy);
	io_write8(enemy + 0x102u, io_read8(enemy + 0x102u) | 4u);
	return seed;
}

/* Enqueues a wave command, generates a random seed, and picks a two- or three-frame hit sprite for the
   enemy based on a coin-flip of the combined random values. */
uint32_t apply_enemy_hit_response(uint32_t seed, uint32_t wave_seed, uint32_t enemy)
{
	uint8_t sprite_id = 0;

	wave_seed = enqueue_wave_command_if_active(wave_seed, enemy);
	wave_seed = generate_random_seed(wave_seed);
	seed = (seed & ~0xFFFFu) | ((uint16_t)seed >> 8);
	if (((wave_seed + seed) & 0x10u) == 0u)
	{
		r67 = 2u;
		sprite_id = 2u;
		r82 = seed;
		set_enemy_hit_sprite(sprite_id, enemy);
		return seed;
	}
	r67 = 3u;
	sprite_id = 3u;
	r82 = seed;
	set_enemy_hit_sprite(sprite_id, enemy);
	return seed;
}

/* Sets the enemy's sprite to the given hit frame, decrements its counter, clears its timers, sets its
   active flag, and plays a sound. */
void set_enemy_hit_sprite(uint8_t sprite_id, uint32_t enemy)
{
	uint8_t sound_byte = 0;

	io_write8(enemy + 0x2Au, sprite_id);
	io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) - 1u);
	io_write8(enemy + 0x60u, 0u);
	io_write16(enemy + 0x22u, 0u);
	io_write8(enemy + 0x73u, 0u);
	io_write8(enemy + 2u, io_read8(enemy + 2u) | 4u);
	io_write8(enemy + 0x82u, io_read8(enemy + 0x82u) | 4u);
	sound_byte = 6u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Delegates to the common group part handler shared by all group part state dispatchers. */
void group_part_common_handler(uint32_t object, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;

	run_rider_collision_handler(object, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Reads the enemy's lower mode nibble and enqueues a wave command when the mode is 3, 4, or 5, storing
   the mode in a global variable. */
uint32_t enqueue_wave_command_if_active(uint32_t command_word, uint32_t enemy)
{
	uint8_t d1 = 0;

	d1 = io_read8(enemy + 0x6Fu) & 0xFu;
	if (d1 == 3u || d1 == 5u || d1 == 4u)
		command_word = push_wave_command(command_word, enemy);
	r67 = d1;
	return command_word;
}

/* Dispatches the group part's state to load its animation from a table, apply a six-frame hit, or run
   the common handler. */
void dispatch_group_part_init_from_table(uint16_t state, uint32_t object, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_023ff6, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case init_object_from_table_0x15338_ADDRESS:
		*p_collision_tile = init_object_from_table_0x15338(object);
		break;
	case skip_group_part_spawn_ADDRESS:
		skip_group_part_spawn();
		break;
	case apply_enemy_six_frame_hit_ADDRESS:
		apply_enemy_six_frame_hit(object);
		break;
	case common_spawn_handler_ADDRESS:
		common_spawn_handler(object, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	}
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Dispatches an object's spawn state to initialize it, apply a hit, or fall through to the common spawn
   handler. */
void dispatch_object_spawn_states(uint16_t state, uint32_t object, uint32_t *p_word_state, uint32_t *p_result, uint32_t *p_extra_result, uint32_t *p_count_out, uint32_t *p_count_2_out)
{
	uint32_t word_state = *p_word_state;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_024012, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case init_object_from_table_0x152ac_ADDRESS:
		*p_result = init_object_from_table_0x152ac(object);
		break;
	case skip_group_part_spawn_ADDRESS:
		skip_group_part_spawn();
		break;
	case apply_enemy_six_frame_hit_ADDRESS:
		apply_enemy_six_frame_hit(object);
		break;
	case common_spawn_handler_ADDRESS:
		common_spawn_handler(object, &word_state, p_result, p_extra_result, p_count_out, p_count_2_out);
		break;
	}
	*p_word_state = (*p_word_state & 0xFFFF0000u) | (word_state & 0xFFFFu);
}

/* Sets the object's animation pointer to a specific record and loads its data from the part records
   table. */
uint32_t init_object_from_table_0x15338(uint32_t object)
{
	uint32_t table_pointer = 0;

	table_pointer = part_records_024076_ADDRESS;
	io_write32(object + 0xC8u, 0x15338u);
	return load_object_data_with_defaults(object, table_pointer);
}

/* Increments the object's word field at offset 0x50 by 2, sets its animation pointer to a specific
   record, and loads its data from the part records table. */
uint32_t init_object_from_table_0x152ac(uint32_t object)
{
	uint32_t table_pointer = 0;

	table_pointer = part_records_024086_ADDRESS;
	io_write16(object + 0x50u, io_read16(object + 0x50u) + 2u);
	io_write32(object + 0xC8u, 0x152ACu);
	return load_object_data_with_defaults(object, table_pointer);
}

/* Loads object data from the table and sets default values for position, animation, and behavior fields. */
uint32_t load_object_data_with_defaults(uint32_t object, uint32_t table_pointer)
{
	uint32_t d4 = 0, ignored = 0;

	load_object_data_from_table(object, &d4, &ignored, &table_pointer);
	io_write8(object + 0x40u, 1u);
	io_write16(object + 0x54u, io_read16(object + 0x54u) + 3u);
	io_write32(object + 0x4Cu, 0x3820Au);
	io_write8(object + 0x6Cu, 0x28u);
	io_write8(object + 6u, 1u);
	io_write8(object + 0x86u, 1u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Empty function with no effect; likely a stub or placeholder in the original code. */
void skip_group_part_spawn(void)
{
}

/* Enqueues a wave command for the enemy and sets a six-frame hit sprite, used for a specific heavy-hit
   response. */
void apply_enemy_six_frame_hit(uint32_t enemy)
{
	uint8_t sprite_id = 0;

	enqueue_wave_command_if_active(0u, enemy);
	r67 = 6u;
	sprite_id = 6u;
	set_enemy_hit_sprite(sprite_id, enemy);
}

/* Forwards the object and its spawn parameters to the common spawn handler. */
void common_spawn_handler(uint32_t object, uint32_t *p_word_state, uint32_t *p_result, uint32_t *p_extra_result, uint32_t *p_count_out, uint32_t *p_count_2_out)
{
	uint32_t word_state = *p_word_state;

	run_rider_collision_handler(object, &word_state, p_result, p_extra_result, p_count_out, p_count_2_out);
	*p_word_state = (*p_word_state & 0xFFFF0000u) | (word_state & 0xFFFFu);
}

/* Dispatches on the action to load an object from part records (action zero) or to do nothing (action
   four). */
uint32_t dispatch_load_from_part_records(uint32_t return_value, uint16_t action, uint32_t object)
{
	switch ((uint32_t)(int16_t)action)
	{
	case 0:
		return load_object_from_part_records(object);
	case 4:
		empty_handler_three();
		return return_value;
	}
	unreachable();
}

/* Dispatches on the action to load part records with variant one (action zero) or to do nothing (action
   four). */
uint32_t dispatch_load_first_variant(uint32_t return_value, uint16_t action, uint32_t object)
{
	switch ((uint32_t)(int16_t)action)
	{
	case 0:
		return load_part_record_first_variant(object);
	case 4:
		empty_handler_three();
		return return_value;
	}
	unreachable();
}

/* Dispatches on the action to load part records with variant two and advance the counter (action zero)
   or to do nothing (action four). */
uint32_t dispatch_load_next_variant(uint32_t return_value, uint16_t action, uint32_t object)
{
	switch ((uint32_t)(int16_t)action)
	{
	case 0:
		return load_part_record_next_variant(object);
	case 4:
		empty_handler_three();
		return return_value;
	}
	unreachable();
}

/* Clears a flag, loads object data from the part records table, and increments the object's counter. */
uint32_t load_object_from_part_records(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 0x43u, 0u);
	io_write32(object + 0x4Cu, 0x3820Au);
	data_pointer = part_records_02411e_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Sets the object's variant byte to one, loads part records from the table into the object, and advances
   its part counter. */
uint32_t load_part_record_first_variant(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 0x43u, 1u);
	io_write32(object + 0x4Cu, 0x3820Au);
	data_pointer = part_records_02411e_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Sets the object's variant byte to two, increments a word counter, loads part records into the object,
   and advances its part counter. */
uint32_t load_part_record_next_variant(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 0x43u, 2u);
	io_write16(object + 0x50u, io_read16(object + 0x50u) + 1u);
	io_write32(object + 0x4Cu, 0x3820Au);
	data_pointer = part_records_02411e_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Empty function with no effect; likely a stub or placeholder in the original code. */
void empty_handler_three(void)
{
}

/* Unused: Dispatches on the action to load type-33 part records with variant zero (action zero) or to do
   nothing (action four). */
void unreached_024128(uint16_t action, uint32_t object)
{
	switch ((uint32_t)(int16_t)action)
	{
	case 0:
		load_type_33_parts_variant_zero(object);
		return;
	case 4:
		empty_handler_four();
		return;
	}
}

/* Unused: Dispatches on the action to load type-33 part records with variant one (action zero) or to do
   nothing (action four). */
void unreached_02413c(uint16_t action, uint32_t object)
{
	switch ((uint32_t)(int16_t)action)
	{
	case 0:
		load_type_33_parts_variant_one(object);
		return;
	case 4:
		empty_handler_four();
		return;
	}
}

/* Dispatches on the action to load type-33 part records with variant two and return the record count
   (action zero) or to do nothing (action four). */
uint32_t dispatch_load_variant_two(uint32_t return_value, uint16_t action, uint32_t object)
{
	switch ((uint32_t)(int16_t)action)
	{
	case 0:
		return load_type_33_parts_variant_two(object);
	case 4:
		empty_handler_four();
		return return_value;
	}
	unreachable();
}

/* Dispatches a type-33 object's state, loading variant-three parts for state zero or returning the value
   unchanged for state four. */
uint32_t dispatch_type_33_state(uint32_t pass_through_value, uint16_t state, uint32_t object)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		return load_type_33_parts_variant_three(object);
	case 4:
		empty_handler_four();
		return pass_through_value;
	}
	unreachable();
}

/* Sets the object's variant byte to zero, loads type-33 part records into the object, and advances its
   part counter. */
void load_type_33_parts_variant_zero(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, ignored_2 = 0;

	mem_write8(object + 0x35u, 0u);
	mem_write32(object + 0x4Cu, 0x3820Au);
	data_pointer = type_minus_33_parts_ADDRESS;
	load_object_data_from_table(object, &ignored, &ignored_2, &data_pointer);
	mem_write8(object + 0x31u, mem_read8(object + 0x31u) + 1u);
}

/* Sets the object's variant byte to one, loads type-33 part records into the object, and advances its
   part counter. */
void load_type_33_parts_variant_one(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, ignored_2 = 0;

	mem_write8(object + 0x35u, 1u);
	mem_write32(object + 0x4Cu, 0x3820Au);
	data_pointer = type_minus_33_parts_ADDRESS;
	load_object_data_from_table(object, &ignored, &ignored_2, &data_pointer);
	mem_write8(object + 0x31u, mem_read8(object + 0x31u) + 1u);
}

/* Sets the object's variant byte to two, loads type-33 part records into the object, advances its part
   counter, and returns the record count. */
uint32_t load_type_33_parts_variant_two(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 0x35u, 2u);
	io_write32(object + 0x4Cu, 0x3820Au);
	data_pointer = type_minus_33_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Sets the object's variant byte to three, loads type-33 part records into the object, advances its part
   counter, and returns the record count. */
uint32_t load_type_33_parts_variant_three(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 0x35u, 3u);
	io_write32(object + 0x4Cu, 0x3820Au);
	data_pointer = type_minus_33_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Empty function with no effect; likely a stub or placeholder in the original code. */
void empty_handler_four(void)
{
}

/* Sets the object's state byte at offset 0x32 to 4 and advances its frame counter. */
void set_object_state_four(uint32_t object)
{
	io_write8(object + 0x32u, 4u);
	io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
}

/* Decrements the wave timer and, when it reaches one, loads the next map block and advances the wave
   step. */
void tick_wave_timer_and_load(uint32_t wave, uint32_t *p_table_base, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_tile_index, uint32_t *p_palette, uint32_t *p_source_data)
{
	uint8_t tile_offset = 0;
	uint32_t source_pointer = 0;
	uint8_t t1 = 0;

	t1 = io_read8(wave + 0x32u);
	io_write8(wave + 0x32u, t1 - 1u);
	if (t1 != 1u)
		return;
	source_pointer = mem_read32(mem_read32(r50) + (uint16_t)((uint32_t)io_read8(wave + 0x43u) << 2));
	*p_palette = palettes_00fff0_ADDRESS;
	tile_offset = 0x20u;
	r79 = 0u;
	r50 += 4u;
	load_wave_map_block(tile_offset, wave, p_table_base, p_column_count, p_row_count, p_copy_flags, p_tile_index, p_palette, p_source_data, &source_pointer);
	io_write8(wave + 0x71u, io_read8(wave + 0x71u) + 1u);
}

/* Reads the next wave command from the entity's command stream at the current index, parses it, and
   increments the command index for the next call. */
void advance_wave_command(uint32_t wave_entity, uint32_t *p_command_result, uint32_t *p_table_base, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_tile_index, uint32_t *p_source_data)
{
	uint32_t command_data = 0, d0 = 0;

	d0 = io_read8(wave_entity + 0x35u);
	d0 = (uint16_t)(d0 << 2);
	command_data = mem_read32(mem_read32(r50) + d0);
	r50 += 4u;
	parse_wave_command(wave_entity, command_data, &d0, p_table_base, p_column_count, p_row_count, p_copy_flags, p_tile_index, p_source_data);
	io_write8(wave_entity + 0x71u, io_read8(wave_entity + 0x71u) + 1u);
	*p_command_result = d0;
}

/* Decrements the wave entity's countdown counter and parses a wave command when the counter reaches one. */
void parse_delayed_wave_command(uint32_t wave_entity, uint32_t *p_table_base, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_copy_flags_2, uint32_t *p_tile_index, uint32_t *p_source_data)
{
	uint32_t command_data = 0;
	uint8_t t1 = 0;

	t1 = io_read8(wave_entity + 0x32u);
	io_write8(wave_entity + 0x32u, t1 - 1u);
	if (t1 != 1u)
		return;
	command_data = io_read32(wave_entity + 0x40u);
	parse_wave_command(wave_entity, command_data, p_table_base, p_column_count, p_row_count, p_copy_flags, p_copy_flags_2, p_tile_index, p_source_data);
}

/* Reads a wave command from the data stream, loads the map block, or ends the wave if the command is a
   terminator. */
void parse_wave_command(uint32_t wave, uint32_t command_data, uint32_t *p_table_base, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_tile_index, uint32_t *p_palette, uint32_t *p_source_data)
{
	uint32_t table_base = *p_table_base;
	uint8_t tile_offset = 0;

	table_base = (table_base & ~0xFFFFu) | mem_read16(command_data);
	io_write16(wave + 0x32u, table_base);
	command_data += 2u;
	if ((uint8_t)table_base == 0xFFu)
	{
		io_write8(wave + 0x71u, io_read8(wave + 0x71u) + 1u);
		r65 = table_base;
	}
	else
	{
		*p_palette = (uint16_t)(int8_t)mem_read8(command_data);
		command_data++;
		tile_offset = (uint8_t)(uint16_t)(int8_t)mem_read8(command_data);
		command_data++;
		r79 = mem_read16(command_data);
		command_data += 2u;
		load_wave_map_block(tile_offset, wave, &table_base, p_column_count, p_row_count, p_copy_flags, p_tile_index, p_palette, p_source_data, &command_data);
		io_write32(wave + 0x40u, command_data);
	}
	*p_table_base = table_base;
}

/* Reads the enemy's map offsets, combines them with the running tile offset, and loads a map block with
   copy flags set to two. */
void load_wave_map_block(uint8_t tile_offset, uint32_t enemy, uint32_t *p_table_base, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_tile_index, uint32_t *p_tile_offset_out, uint32_t *p_source_data_pointer, uint32_t *p_source_pointer)
{
	uint32_t saved_r50 = 0;

	saved_r50 = r50;
	*p_tile_offset_out = (uint16_t)(*p_tile_offset_out + io_read16(enemy + 0x50u));
	tile_offset += io_read16(enemy + 0x54u);
	*p_tile_index = r79 & 0xFFu;
	load_map_block_copy(tile_offset, p_table_base, p_column_count, p_row_count, p_copy_flags, p_tile_index, p_tile_offset_out, p_source_data_pointer, p_source_pointer);
	r50 = saved_r50;
}

/* Advances the object's frame counter when the game is running and the start flag is set. */
void advance_frame_if_running(uint32_t object)
{
	if (unk_104318 == 0u && unk_1060AD != 0u)
		io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
}

/* Reads wave data from the enemy's pointer and initialises the next batch of enemies with their speeds,
   then increments the enemy's counter if the returned mode is nonzero. */
void initialise_wave_from_enemy(uint32_t enemy, uint32_t *p_mode_out, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_extend)
{
	uint32_t y_position = *p_y_position;
	uint32_t extend = 0;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;
	uint32_t stack = 0;
	uint8_t t1 = 0;

	table_address = mem_read32(r50);
	stack = r50 + 4u;
	initialise_wave_batch(enemy, table_address, &ignored, &y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_extend, &extend);
	d0 = r64 & 0xFFu;
	r50 = stack;
	t1 = d0 & 0xFu;
	*p_mode_out = t1;
	if (t1 != 0u)
		io_write8(enemy + 0x71u, io_read8(enemy + 0x71u) + 1u);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Checks a flag at offset 0x39, advances the frame counter if the flag's bit 4 is set, clears that bit,
   and advances the frame counter again. */
void clear_bit_four_advance_frame(uint32_t object)
{
	uint16_t d7 = 0;
	uint32_t t1 = 0;

	d7 = mem_read16(r50);
	r50 += 2u;
	if ((io_read8(object + 0x39u + (int16_t)d7) & 0x10u) != 0u)
		io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
	t1 = object + 0x39u + (int16_t)d7;
	io_write8(t1, io_read8(t1) & 0xEFu);
	io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
}

/* Counts down a delay timer at offset 0x74, loading a value from a table when it reaches zero, and
   advances the frame counter when the timer expires. */
void count_down_frame_delay(uint32_t object)
{
	uint8_t t1 = 0;

	if (io_read8(object + 0x74u) == 0u)
	{
		io_write8(object + 0x74u, TABLE8(rank_pairs_01593c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		return;
	}
	t1 = io_read8(object + 0x74u);
	io_write8(object + 0x74u, t1 - 1u);
	if (t1 == 1u)
		io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
}

/* Checks two condition flags at offset 0x39, advancing the frame counter and clearing the flags when
   either is set, and signals a sound effect when the second flag is active. */
void check_flags_advance_frame(uint32_t object)
{
	uint16_t d7 = 0;
	uint32_t t1 = 0;

	d7 = mem_read16(r50);
	r50 += 2u;
	if ((io_read8(object + 0x39u + (int16_t)d7) & 2u) != 0u)
	{
		io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
		t1 = object + 0x39u + (int16_t)d7;
		io_write8(t1, io_read8(t1) & 0xECu);
		unk_105804 |= 1u;
	}
	else if ((io_read8(object + 0x39u + (int16_t)d7) & 1u) != 0u)
	{
		io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
		io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
		t1 = object + 0x39u + (int16_t)d7;
		io_write8(t1, io_read8(t1) & 0xECu);
		unk_105804 |= 1u;
		return;
	}
}

/* Reads a value and a count of word offsets from the parameter data, writes the value to three bytes at
   each offset within the object, advances the frame counter, and returns the remaining count. */
uint32_t set_offsets_to_value(uint32_t object)
{
	uint8_t d0 = 0;
	uint16_t d7 = 0;
	uint32_t a2 = 0, count = 0;
	uint16_t t1 = 0;

	a2 = r50 + 1u;
	d0 = mem_read8(r50);
	count = mem_read8(a2);
	count = (uint8_t)(count - 1u);
	a2++;
	do
	{
		d7 = mem_read16(a2);
		io_write8(object + 0x27u + (int16_t)d7, d0);
		io_write8(object + 0x28u + (int16_t)d7, d0);
		io_write8(object + 0x26u + (int16_t)d7, d0);
		t1 = count - 1u;
		count = t1;
		a2 += 2u;
	} while (t1 != 0xFFFFu);
	io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
	r50 = a2;
	r67 = count;
	return count;
}

/* Applies the object's scroll speed, then dispatches its state to spawn parts, fall, or the common
   handler. */
void dispatch_scroll_enemy_states(uint16_t state, uint32_t object, uint32_t *p_word_state, uint32_t *p_result, uint32_t *p_extra_result, uint32_t *p_count_out, uint32_t *p_count_2_out)
{
	uint32_t word_state = *p_word_state;
	uint32_t jump_target = 0;

	apply_scroll_speed_normal(object);
	jump_target = TABLE32(state_handlers_0243f0, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_part_records_ADDRESS:
		spawn_part_records(object, p_result, p_count_out);
		break;
	case empty_body_stub_ADDRESS:
		empty_body_stub();
		break;
	case enemy_fall_state_ADDRESS:
		enemy_fall_state(object);
		break;
	case common_hit_handler_ADDRESS:
		common_hit_handler(object, &word_state, p_result, p_extra_result, p_count_out, p_count_2_out);
		break;
	}
	*p_word_state = (*p_word_state & 0xFFFF0000u) | (word_state & 0xFFFFu);
}

/* Applies the object's scroll speed, then dispatches its state to spawn type-minus-27 parts, enter hit
   state, or the common handler. */
void dispatch_hit_enemy_states(uint16_t state, uint32_t object, uint32_t *p_word_state, uint32_t *p_result, uint32_t *p_extra_result, uint32_t *p_count_out, uint32_t *p_count_2_out)
{
	uint32_t word_state = *p_word_state;
	uint32_t jump_target = 0;

	apply_scroll_speed_normal(object);
	jump_target = TABLE32(state_handlers_024410, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_type_minus_27_parts_ADDRESS:
		spawn_type_minus_27_parts(object, p_result, p_count_out);
		break;
	case empty_body_stub_ADDRESS:
		empty_body_stub();
		break;
	case enemy_hit_state_ADDRESS:
		enemy_hit_state(object);
		break;
	case common_hit_handler_ADDRESS:
		common_hit_handler(object, &word_state, p_result, p_extra_result, p_count_out, p_count_2_out);
		break;
	}
	*p_word_state = (*p_word_state & 0xFFFF0000u) | (word_state & 0xFFFFu);
}

/* Writes the object's tile and palette addresses, loads part records from a table, sets their frame
   flags, and increments the object's sub-type. */
void spawn_part_records(uint32_t object, uint32_t *p_count, uint32_t *p_count_2)
{
	uint32_t count = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x148u, 0x152ACu);
	io_write32(object + 0x4Cu, 0x3820Au);
	io_write8(object + 0x6Cu, 0x28u);
	data_pointer = part_records_02444e_ADDRESS;
	load_object_data_from_table(object, p_count, &ignored, &data_pointer);
	count = set_enemy_frame_flags(count, object);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	*p_count_2 = (*p_count_2 & 0xFFFF0000u) | (count & 0xFFFFu);
}

/* Loads type-minus-27 part records, sets flags at offsets 6, 0x86, and 0x106, counts sprite frames, and
   increments the object's sub-type. */
void spawn_type_minus_27_parts(uint32_t object, uint32_t *p_count, uint32_t *p_count_2)
{
	uint32_t count = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x148u, 0x15338u);
	io_write32(object + 0x4Cu, 0x3820Au);
	data_pointer = type_minus_27_parts_ADDRESS;
	load_object_data_from_table(object, p_count, &ignored, &data_pointer);
	io_write8(object + 6u, 1u);
	io_write8(object + 0x86u, 1u);
	io_write8(object + 0x106u, 1u);
	count = update_sprite_frame_counter(count, object);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	*p_count_2 = (*p_count_2 & 0xFFFF0000u) | (count & 0xFFFFu);
}

/* A function with an empty body that performs no operations. */
void empty_body_stub(void)
{
}

/* Enqueues a wave command, sets the enemy's state to fall, decrements its animation counter, and plays a
   sound. */
void enemy_fall_state(uint32_t enemy)
{
	uint8_t sound_byte = 0;

	enqueue_wave_command_if_active(0u, enemy);
	io_write8(enemy + 0x2Au, 4u);
	io_write8(enemy + 2u, io_read8(enemy + 2u) & ~4u);
	io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) - 1u);
	io_write8(enemy + 0x60u, 0u);
	io_write16(enemy + 0x22u, 0u);
	io_write8(enemy + 0x73u, 0u);
	sound_byte = 6u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Sets the enemy's state to hit, decrements its animation counter, and plays a sound. */
void enemy_hit_state(uint32_t enemy)
{
	uint8_t sound_byte = 0;

	io_write8(enemy + 0x2Au, 7u);
	io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) - 1u);
	io_write8(enemy + 0x60u, 0u);
	io_write16(enemy + 0x22u, 0u);
	io_write8(enemy + 0x73u, 0u);
	sound_byte = 6u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Forwards the object and its parameters to the common spawn handler for hit-state objects. */
void common_hit_handler(uint32_t object, uint32_t *p_word_state, uint32_t *p_result, uint32_t *p_extra_result, uint32_t *p_count_out, uint32_t *p_count_2_out)
{
	uint32_t word_state = *p_word_state;

	run_rider_collision_handler(object, &word_state, p_result, p_extra_result, p_count_out, p_count_2_out);
	*p_word_state = (*p_word_state & 0xFFFF0000u) | (word_state & 0xFFFFu);
}

/* Dispatches an object's state to spawn type-minus-8 parts, enter stumble state, or fall through to the
   common handler. */
void dispatch_stumble_enemy_states(uint16_t state, uint32_t object, uint32_t *p_word_state, uint32_t *p_result, uint32_t *p_extra_result, uint32_t *p_count_out, uint32_t *p_count_2_out)
{
	uint32_t word_state = *p_word_state;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_024500, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_type_minus_8_parts_ADDRESS:
		*p_result = spawn_type_minus_8_parts(object);
		break;
	case empty_body_placeholder_ADDRESS:
		empty_body_placeholder();
		break;
	case enemy_stumble_state_ADDRESS:
		enemy_stumble_state(object);
		break;
	case run_rider_state_wrapper_ADDRESS:
		run_rider_state_wrapper(object, &word_state, p_result, p_extra_result, p_count_out, p_count_2_out);
		break;
	}
	*p_word_state = (*p_word_state & 0xFFFF0000u) | (word_state & 0xFFFFu);
}

/* Selects a tile address based on two global flags, loads type-minus-8 part records, and increments the
   object's sub-type. */
uint32_t spawn_type_minus_8_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x148u, 0x152ACu);
	if (unk_10430B == 0u && unk_104300 == 0u)
		io_write32(object + 0x148u, 0x15354u);
	io_write32(object + 0x4Cu, 0x3820Au);
	io_write8(object + 0x6Cu, 0x28u);
	data_pointer = type_minus_8_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* A function with an empty body that performs no operations. */
void empty_body_placeholder(void)
{
}

/* Enqueues a wave command, sets the enemy's state to stumble, decrements its animation counter, and
   plays a sound. */
void enemy_stumble_state(uint32_t enemy)
{
	uint8_t sound_byte = 0;

	enqueue_wave_command_if_active(0u, enemy);
	io_write8(enemy + 0x2Au, 5u);
	io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) - 1u);
	io_write8(enemy + 0x60u, 0u);
	io_write16(enemy + 0x22u, 0u);
	io_write8(enemy + 0x73u, 0u);
	sound_byte = 6u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Delegates to the common rider state handler and merges the updated tile number back into the result. */
void run_rider_state_wrapper(uint32_t object, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;

	run_rider_collision_handler(object, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Dispatches the rider's state through a jump table to spawn parts, a no-op, die, or the common rider
   state handler. */
void dispatch_rider_state_table(uint16_t state, uint32_t object, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0245a6, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_type_minus_70_parts_ADDRESS:
		*p_collision_tile = spawn_type_minus_70_parts(object);
		break;
	case empty_body_noop_ADDRESS:
		empty_body_noop();
		break;
	case enemy_die_state_ADDRESS:
		enemy_die_state(object);
		break;
	case run_rider_state_common_ADDRESS:
		run_rider_state_common(object, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	}
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Sets the object's tile and palette addresses, loads type-minus-70 part records, and increments the
   object's sub-type. */
uint32_t spawn_type_minus_70_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x3820Au);
	io_write8(object + 0x6Cu, 0x29u);
	data_pointer = type_minus_70_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* A function with an empty body that performs no operations. */
void empty_body_noop(void)
{
}

/* Sets the enemy's state to die, decrements its animation counter, and plays a sound. */
void enemy_die_state(uint32_t enemy)
{
	uint8_t sound_byte = 0;

	io_write8(enemy + 0x2Au, 8u);
	io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) - 1u);
	io_write8(enemy + 0x60u, 0u);
	io_write16(enemy + 0x22u, 0u);
	io_write8(enemy + 0x73u, 0u);
	sound_byte = 6u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Delegates to the common rider state handler and merges the updated tile number back into the result. */
void run_rider_state_common(uint32_t object, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;

	run_rider_collision_handler(object, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Stores the object as the current scroll target and applies its scroll speed to the scroll position. */
void apply_scroll_speed_normal(uint32_t object)
{
	uint32_t scroll_position = 0;

	r49 = object;
	scroll_position = r49;
	apply_scroll_speed(object, scroll_position);
}

/* Stores the object offset by 0x80 as the current scroll target and applies its scroll speed to the
   scroll position. */
void apply_scroll_speed_upper(uint32_t object)
{
	uint32_t scroll_position = 0;

	r49 = object + 0x80u;
	scroll_position = r49;
	apply_scroll_speed(object, scroll_position);
}

/* Adds the object's scroll speed to the scroll position, using a different speed when the object's flag
   at offset 2 is set. */
void apply_scroll_speed(uint32_t object, uint32_t scroll_position)
{
	uint16_t d1 = 0;

	if ((io_read8(object + 2u) & 0x20u) != 0u)
	{
		io_write16(scroll_position + 8u, io_read16(scroll_position + 8u) + unk_104116);
		d1 = (uint16_t)(0u - unk_104114);
		io_write16(scroll_position + 0xCu, io_read16(scroll_position + 0xCu) + d1);
		r67 = d1;
		return;
	}
	io_write16(scroll_position + 8u, io_read16(scroll_position + 8u) + unk_104112);
	d1 = (uint16_t)(0u - unk_104110);
	io_write16(scroll_position + 0xCu, io_read16(scroll_position + 0xCu) + d1);
	r67 = d1;
}

/* Reads a word from a table pointed to by a counter, checks a flag in the object's data at that offset,
   and if set increments the object's state at offset 0x71 and sets offsets 0x74 and 0x73. */
void check_collision_flag(uint32_t object)
{
	uint16_t d7 = 0;

	d7 = mem_read16(r50);
	r50 += 2u;
	if ((io_read8(object + 0x16u + (int16_t)d7) & 4u) != 0u)
	{
		io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
		io_write8(object + 0x74u, 0xCu);
		io_write8(object + 0x73u, 0u);
	}
}

/* Checks whether the object's current position is within the scroll range defined at offsets 0xC0 and
   0xC2, and if so clears a flag and increments the state at offset 0x71. */
void check_scroll_range(uint32_t object, uint32_t *p_current_position, uint32_t *p_scroll_start)
{
	uint16_t current_position = 0, d7 = 0, scroll_start = 0;
	uint16_t t1 = 0;

	scroll_start = io_read16(object + 0xC0u);
	d7 = io_read16(object + 0xC2u);
	t1 = io_read16(object + 0x50u);
	current_position = (uint16_t)(t1 - scroll_start);
	if (scroll_start <= t1 && current_position < (uint16_t)(d7 - scroll_start + 1u))
	{
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
	}
	r79 = current_position;
	r82 = scroll_start;
	*p_current_position = (*p_current_position & 0xFFFF0000u) | current_position;
	*p_scroll_start = (*p_scroll_start & 0xFFFF0000u) | scroll_start;
}

/* Picks a random projectile type from a table using the seed, writes its data into the object at offsets
   0xC0 and 0xC2, and bumps the object's spawn counter. */
uint32_t spawn_random_projectile(uint32_t base_data, uint32_t seed, uint32_t object)
{
	uint16_t d7 = 0;

	seed = generate_random_seed(seed);
	seed = ((uint16_t)seed >> 1) & 0xEu;
	base_data = (base_data & ~0xFFFFu) | data_0246c8[seed / 2u];
	d7 = rom_0246CA[seed / 2u];
	io_write16(object + 0xC0u, base_data);
	io_write16(object + 0xC2u, d7);
	io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
	r82 = base_data;
	return base_data;
}

/* Ticks the wave's facing timer, updates the facing sprite and speeds, and advances the wave step when
   the timer expires. */
void tick_wave_facing(uint32_t wave, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_angle_x, uint32_t *p_angle_y)
{
	uint32_t angle_x = *p_angle_x;
	uint32_t angle_y = *p_angle_y;
	uint16_t d0 = 0, d7 = 0;
	uint32_t a2 = 0;
	uint8_t t1 = 0;

	a2 = r50 + 2u;
	d7 = mem_read16(r50);
	d0 = mem_read16(a2);
	r65 = d0;
	a2 += 2u;
	if (io_read8(wave + 0x73u) == 0u)
	{
		d7 = (uint16_t)((uint32_t)unk_104310 << 1);
		io_write8(wave + 0x72u, mem_read8(mem_read32(a2) + d7));
		io_write8(wave + 0x73u, io_read8(wave + 0x73u) + 1u);
		a2 += 4u;
	}
	aim_facing_sprite((uint8_t)d0, d7, wave, p_speed_y, p_speed_z, &angle_x, &angle_y);
	t1 = io_read8(wave + 0x72u);
	io_write8(wave + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(wave + 0x71u, io_read8(wave + 0x71u) + 1u);
		io_write16(wave + 0x72u, 0u);
	}
	r50 = a2;
	*p_angle_x = (*p_angle_x & 0xFFFF0000u) | (angle_x & 0xFFFFu);
	*p_angle_y = (*p_angle_y & 0xFFFF0000u) | (angle_y & 0xFFFFu);
}

/* When the entity's timer is one, updates sprite speeds, looks up the sprite table, and computes the
   facing angle from the offset, storing the facing direction and resetting the timer to eight. */
void aim_facing_sprite(uint8_t facing_direction, uint32_t sprite_offset, uint32_t entity, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_angle_x, uint32_t *p_angle_y)
{
	uint32_t angle_x = *p_angle_x;
	uint32_t angle_y = *p_angle_y;
	uint32_t zero = 0;
	uint8_t d0 = 0;
	uint32_t a4 = 0, a6 = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0, saved_r65 = 0;
	uint8_t t1 = 0;

	saved_r65 = r65;
	t1 = io_read8(entity + 0x74u);
	io_write8(entity + 0x74u, t1 - 1u);
	if (t1 == 1u)
	{
		a4 = entity + (int16_t)sprite_offset;
		stack = facing_direction;
		update_entity_sprite_speeds(entity, a4, &ignored, p_speed_y, p_speed_z, &angle_x, &angle_y, &sprite_offset);
		io_write8(entity + 0x74u, io_read8(entity + 0x74u) + 1u);
		lookup_sprite_table(a4, &ignored_2, &a6, &zero);
		d0 = (uint8_t)stack;
		if (zero == 0u)
		{
			stack = d0;
			compute_sprite_facing_from_offset(entity, a4, a6, &angle_x, &angle_y, &ignored_2);
			io_write8(a4 + 0x26u, io_read8(a4 + 0x28u));
			io_write8(entity + 0x13u, stack);
			io_write8(entity + 0x16u, 0u);
			io_write8(entity + 0x74u, 8u);
		}
	}
	r65 = saved_r65;
	*p_angle_x = (*p_angle_x & 0xFFFF0000u) | (angle_x & 0xFFFFu);
	*p_angle_y = (*p_angle_y & 0xFFFF0000u) | (angle_y & 0xFFFFu);
}

/* Writes a frame number and sets per-enemy animation flags in a block of enemy records, looping through
   each one. */
uint32_t set_enemy_frame_flags(uint32_t count, uint32_t enemies)
{
	uint8_t d7 = 0;
	uint32_t a6 = 0;
	uint16_t t1 = 0;

	count = (count & ~0xFFu) | io_read8(enemies + 0x21u);
	count = (count & ~0xFFFFu) | (uint16_t)(int8_t)count;
	count = (count & ~0xFFFFu) | (uint16_t)(count - 1u);
	a6 = enemies;
	do
	{
		d7 = io_read8(a6 + 0x19u) & 0x9Fu;
		if (unk_104300 != 2u)
			d7 |= 0x20u;
		else
			d7 |= 0x40u;
		io_write8(a6 + 0x19u, d7);
		a6 += 0x80u;
		t1 = count - 1u;
		count = (count & ~0xFFFFu) | t1;
	} while (t1 != 0xFFFFu);
	r82 = count;
	return count;
}

/* Calls initialise_wave_batch with a wave data table to spawn the next batch of enemies from a stream,
   returning the result byte and updated y position. */
void stream_handler_0247fa(uint32_t entity, uint32_t *p_result_byte, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_object_pointer, uint32_t *p_entity_out, uint32_t *p_wave_data_pointer)
{
	uint32_t y_position = *p_y_position;
	uint32_t extend = 0;
	uint32_t ignored = 0, table_address = 0;

	table_address = child_script_024810_ADDRESS;
	initialise_wave_batch(entity, table_address, &ignored, &y_position, p_speed_x, p_speed_y, p_speed_z, p_object_pointer, p_entity_out, p_wave_data_pointer, &extend);
	*p_result_byte = r64 & 0xFFu;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Dispatches to load enemy parts, resolve a fall, or clear enemy position based on the action index from
   a handler table. */
void dispatch_enemy_group_action(uint32_t tile_number, uint16_t action_index, uint32_t enemy, uint32_t *p_count, uint32_t *p_x_position, uint32_t *p_y_offset, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_024822, 0x4u + (uint32_t)(int16_t)action_index);
	switch (jump_target)
	{
	case load_enemy_parts_ADDRESS:
		load_enemy_parts(enemy, p_count, p_x_position, p_y_offset);
		break;
	case resolve_object_fall_ADDRESS:
		resolve_object_fall(tile_number, enemy, p_count, p_x_position, p_y_offset, p_target_slot);
		break;
	case clear_enemy_position_ADDRESS:
		clear_enemy_position(enemy);
		break;
	}
}

/* Loads enemy data from a ROM table, sets its sprite position, and initialises its animation and speed
   fields. */
void load_enemy_parts(uint32_t enemy, uint32_t *p_count, uint32_t *p_x_position, uint32_t *p_y_offset)
{
	uint32_t x_position = *p_x_position;
	uint32_t data_pointer = 0, ignored = 0;

	io_write32(enemy + 0x4Cu, 0x3D4AAu);
	data_pointer = type_minus_71_parts_ADDRESS;
	load_object_data_from_table(enemy, p_count, &ignored, &data_pointer);
	set_object_sprite_position(enemy, &x_position, p_y_offset);
	r82 = *p_y_offset;
	io_write16(enemy + 0x78u, (*p_y_offset & ~0xFFu) | (r82 & 0xFFu));
	io_write8(enemy + 0x13u, 6u);
	io_write8(enemy + 6u, 0x40u);
	io_write8(enemy + 0x86u, 0x40u);
	io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) + 1u);
	*p_x_position = (*p_x_position & 0xFFFF0000u) | (x_position & 0xFFFFu);
}

/* Checks the enemy for a ground collision, and if it falls, clamps its position, plays a sound, and
   increments its state. */
void resolve_object_fall(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_spawn_type, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint8_t sound_byte = 0;
	uint16_t sprite_flags = 0;
	uint32_t y_position = 0;

	*p_spawn_type = 0u;
	r82 = 0u;
	r84 = 0u;
	sprite_flags = 0xFFF8u;
	update_map_collision_direction(tile_number, sprite_flags, object, p_collision_tile, p_y_distance, p_spawn_type, p_target_slot);
	clamp_object_y_position(object);
	if ((int16_t)io_read16(object + 0x7Cu) < 0)
	{
		*p_spawn_type = 0u;
		r82 = 0u;
		r84 = 0u;
		y_position = 0xFFF8u;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_spawn_type, &y_position, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry)
		{
			io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
			io_write16(object + 0x54u, io_read16(object + 0x54u) - 8u);
			io_write16(object + 0x7Au, 0u);
			io_write16(object + 0x78u, 0u);
			io_write16(object + 0x7Eu, 0u);
			io_write16(object + 0x7Cu, 0u);
			io_write8(object + 3u, io_read8(object + 3u) | 0x30u);
			sound_byte = 3u;
			queue_or_play_sound(sound_byte, 0u);
			io_write32(object + 0x4Cu, 0x305FAu);
			io_write8(object + 0x13u, 0u);
			io_write8(object + 0x16u, 0u);
			io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
			unk_105801 = 0x20u;
			if ((int8_t)unk_10619D >= 0)
			{
				unk_10619D = 0x30u;
				unk_106184 = 1u;
			}
		}
	}
}

/* Clears the enemy's position and velocity fields to zero when a movement flag is set. */
void clear_enemy_position(uint32_t enemy)
{
	if ((io_read8(enemy + 0x16u) & 4u) != 0u)
	{
		io_write16(enemy, 0u);
		io_write16(enemy + 2u, 0u);
		io_write16(enemy + 0x60u, 0u);
		io_write16(enemy + 6u, 0u);
		io_write16(enemy + 0x22u, 0u);
	}
}

/* Sets the object's sprite position, choosing a random offset when no sprite slot is free or computing
   the horizontal offset and direction flag from the distance to the reference object. */
void set_object_sprite_position(uint32_t object, uint32_t *p_x_position, uint32_t *p_y_offset)
{
	uint16_t x_position = (uint16_t)*p_x_position;
	uint32_t carry = 0;
	uint16_t d7_2 = 0;
	uint32_t d7 = 0, ignored = 0, y_offset = 0;
	uint16_t t3 = 0;
	uint32_t t1 = 0, t2 = 0;

	select_next_sprite_slot(&ignored, &d7, &carry);
	if (carry == 0u)
	{
		d7 = generate_random_seed(d7);
		y_offset = (uint16_t)d7;
		io_write16(object + 0x7Cu, ((d7 & 7u) + 1u) << 7);
		io_write16(object + 0x7Eu, 0xFFC0u);
		y_offset = y_offset >> 8;
		y_offset = y_offset & 7u;
		y_offset = (uint16_t)(y_offset << 6);
		y_offset = (uint16_t)(y_offset + 0x100u);
		y_offset = (uint16_t)(0u - y_offset);
	}
	else
	{
		io_write32(object + 0x40u, r49);
		io_write8(object + 0xC0u, 0u);
		t1 = io_read32(object + 0x50u);
		t2 = io_read32(r49 + 0x50u);
		y_offset = t2 - t1;
		if (t2 < t1)
		{
			y_offset = 0u - y_offset;
			io_write8(object + 0xC0u, 1u);
		}
		d7_2 = 0x200u;
		y_offset = y_offset >> 8;
		y_offset = 0x33u == 0u ? y_offset : y_offset / 0x33u;
		r84 = y_offset;
		if (0x33u == 0u)
			halt_forever();
		y_offset = y_offset & ~0x3Fu;
		t3 = y_offset;
		x_position = (uint16_t)(t3 - 0x600u);
		if (t3 >= 0x600u)
		{
			x_position &= 0x1C0u;
			d7_2 += x_position;
			y_offset = (y_offset & ~0xFFFFu) | 0x600u;
		}
		io_write16(object + 0x7Cu, d7_2);
		io_write16(object + 0x7Eu, 0xFFC0u);
		if (io_read8(object + 0xC0u) != 0u)
			y_offset = (y_offset & ~0xFFFFu) | (uint16_t)(0u - y_offset);
		r79 = x_position;
	}
	*p_x_position = (*p_x_position & 0xFFFF0000u) | x_position;
	*p_y_offset = y_offset;
}

/* Dispatches an explosion object's state, loading explosion parts for the first state or returning the
   value unchanged for the remaining states. */
uint32_t dispatch_explosion_state(uint32_t pass_through_value, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(handlers_024988, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case load_explosion_parts_ADDRESS:
		return load_explosion_parts(object);
	case noop_empty_ADDRESS:
		noop_empty();
		return pass_through_value;
	case noop_empty_two_ADDRESS:
		noop_empty_two();
		return pass_through_value;
	}
	unreachable();
}

/* Loads explosion part data from the type_minus_3_parts table into the object and increments its part
   counter. */
uint32_t load_explosion_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x38F64u);
	data_pointer = type_minus_3_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* An empty function that does nothing. */
void noop_empty(void)
{
}

/* An empty function that does nothing. */
void noop_empty_two(void)
{
}

/* Unused: An empty function that does nothing. */
void noop_empty_three(void)
{
}
