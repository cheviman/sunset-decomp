/**
 *    Name:        game_15.c
 *    Description: the game's functions, part 15 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Dispatches the object's state to set up scenery type 6 or to clear the slot table when the object is
   offscreen. */
void run_scenery_type_6_states(uint32_t tile_number, uint16_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_025c3e, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case setup_scenery_type_6_ADDRESS:
		setup_scenery_type_6(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case clear_slot_table_if_offscreen_ADDRESS:
		clear_slot_table_if_offscreen(object);
		break;
	}
}

/* Dispatches the object's state to set up a generic scenery object or to clear the slot table when it is
   offscreen. */
void run_generic_object_states(uint32_t tile_number, uint16_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_025c56, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case setup_generic_object_ADDRESS:
		setup_generic_object(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case clear_slot_table_if_offscreen_ADDRESS:
		clear_slot_table_if_offscreen(object);
		break;
	}
}

/* Sets up a scenery object of type 1, loads its part data from the table, and updates its collision
   state. */
void setup_scenery_type_1(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_pointer = 0, ignored = 0;

	io_write8(object + 0x13u, 1u);
	io_write8(object + 0xFu, 0x20u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write32(object + 0x4Cu, 0x38F64u);
	data_pointer = part_records_025cfe_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_pointer);
	update_scenery_collision_state(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Sets up a scenery object of type 2, loads its part data from the table, and updates its collision
   state. */
void setup_scenery_type_2(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_pointer = 0, ignored = 0;

	io_write8(object + 0x13u, 2u);
	io_write8(object + 0xFu, 0x1Cu);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write32(object + 0x4Cu, 0x38F64u);
	data_pointer = part_records_025cfe_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_pointer);
	update_scenery_collision_state(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Sets up a scenery object of type 3, loads its part data from the table, and updates its collision
   state. */
void setup_scenery_type_3(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_pointer = 0, ignored = 0;

	io_write8(object + 0x13u, 3u);
	io_write8(object + 0xFu, 0x18u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write32(object + 0x4Cu, 0x38F64u);
	data_pointer = part_records_025cfe_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_pointer);
	update_scenery_collision_state(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Sets up a scenery object of type 4, loads its part data from the table, and updates its collision
   state. */
void setup_scenery_type_4(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_pointer = 0, ignored = 0;

	io_write8(object + 0x13u, 4u);
	io_write8(object + 0xFu, 0x14u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write32(object + 0x4Cu, 0x38F64u);
	data_pointer = part_records_025cfe_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_pointer);
	update_scenery_collision_state(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Sets up a scenery object of type 5, loads its part data from the table, and updates its collision
   state. */
void setup_scenery_type_5(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_pointer = 0, ignored = 0;

	io_write8(object + 0x13u, 5u);
	io_write8(object + 0xFu, 0x10u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write32(object + 0x4Cu, 0x38F64u);
	data_pointer = part_records_025cfe_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_pointer);
	update_scenery_collision_state(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Sets up a scenery object of type 6, loads its part data from the table, and updates its collision
   state. */
void setup_scenery_type_6(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_pointer = 0, ignored = 0;

	io_write8(object + 0x13u, 6u);
	io_write8(object + 0xFu, 0x24u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write32(object + 0x4Cu, 0x38F64u);
	data_pointer = part_records_025cfe_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_pointer);
	update_scenery_collision_state(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Loads object data from a scenery table, sets the object's state and animation counter, and updates its
   map collision. */
void setup_generic_object(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_pointer = 0, ignored = 0;

	io_write8(object + 0x13u, 7u);
	io_write8(object + 0xFu, 0x28u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write32(object + 0x4Cu, 0x38F64u);
	data_pointer = part_records_025cfe_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_pointer);
	update_scenery_collision_state(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Resets the y position and a register, checks map collision and updates the animation flags, then sets
   the object's facing byte based on its direction flag. */
void update_scenery_collision_state(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint8_t d0 = 0;
	uint32_t sprite_flags = 0;

	*p_y_position = 0u;
	r82 = 0u;
	r84 = 0u;
	sprite_flags = 0xFFDCu;
	update_map_collision_animations(tile_number, object, p_collision_tile, p_y_distance, p_y_position, &sprite_flags, p_target_slot);
	d0 = 0x10u;
	if ((io_read8(object + 3u) & 0x20u) == 0u)
		d0 = 0x40u;
	io_write8(object + 6u, d0);
}

/* Clears the enemy slot table when the object's scroll offset has moved it past the left edge of the
   screen. */
void clear_slot_table_if_offscreen(uint32_t object)
{
	if ((int16_t)(io_read16(object + 0x50u) + 0x10u) < 0)
		clear_enemy_slot_table(object);
}

/* Increments the object's timer at offset 0x71 only when its state byte at offset 0x31 equals 3. */
void advance_object_timer(uint32_t object)
{
	if (io_read8(object + 0x31u) == 3u)
		io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
}

/* Counts down the object's timer at offset 0x74; when it reaches zero it resets the timer to twelve and
   advances the counter at offset 0x71. */
void count_down_object_repeat_timer(uint32_t object)
{
	uint8_t t1 = 0;

	if (io_read8(object + 0x74u) == 0u)
	{
		io_write8(object + 0x74u, 0xCu);
		return;
	}
	t1 = io_read8(object + 0x74u);
	io_write8(object + 0x74u, t1 - 1u);
	if (t1 == 1u)
		io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
}

/* Unused: Decreases the object's word value at offset 0x50 by eighty, increments the byte at offset
   0x71, and sets a global flag. */
void unreached_025e00(uint32_t object)
{
	mem_write16(object + 0x50u, mem_read16(object + 0x50u) - 0x50u);
	mem_write8(object + 0x71u, mem_read8(object + 0x71u) + 1u);
	unk_105804 |= 1u;
}

/* Dispatches the scenery object's state to rider init, facing, scroll, or motion handlers, then checks
   group bounds. */
void dispatch_scenery_state_table(uint32_t tile_number, uint16_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t bounds = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_025e1a, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case init_rider_object_ADDRESS:
		init_rider_object(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case update_rider_facing_and_land_ADDRESS:
		update_rider_facing_and_land(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case advance_scenery_state_after_delay_ADDRESS:
		advance_scenery_state_after_delay(object);
		break;
	case update_object_scroll_motion_ADDRESS:
		update_object_scroll_motion(object);
		break;
	case update_scenery_scroll_state_ADDRESS:
		update_scenery_scroll_state(object);
		break;
	}
	bounds = box_025e2c_ADDRESS;
	check_group_bounds(object, bounds);
}

/* Dispatches the object's state for rider scenery, spawning enemies, landing the rider, or updating
   scroll and countdown timers. */
void run_rider_scenery_states(uint32_t tile_number, uint16_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_025e52, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_type_minus_49_ADDRESS:
		*p_collision_tile = spawn_type_minus_49(object);
		break;
	case clear_animation_state_ADDRESS:
		clear_animation_state();
		break;
	case land_rider_on_surface_ADDRESS:
		land_rider_on_surface(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case advance_scenery_state_after_delay_ADDRESS:
		advance_scenery_state_after_delay(object);
		break;
	case update_object_scroll_motion_ADDRESS:
		update_object_scroll_motion(object);
		break;
	case update_scenery_scroll_state_ADDRESS:
		update_scenery_scroll_state(object);
		break;
	}
}

/* Spawns a type-minus-49 enemy by loading its data from the parts table, sets its direction flags, and
   advances the object's state. */
uint32_t spawn_type_minus_49(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	data_pointer = type_minus_49_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write32(object + 0x4Cu, 0x3AB8Au);
	io_write8(object + 6u, 8u);
	io_write8(object + 0x86u, 8u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Loads object data from a rider table, sets initial vertical speeds and position, advances the
   animation counter, and updates the rider's map collision. */
void init_rider_object(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_pointer = 0, ignored = 0;

	data_pointer = part_records_025eda_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_pointer);
	io_write32(object + 0x4Cu, 0x3AB8Au);
	io_write16(object + 0x78u, 0xFE80u);
	io_write16(object + 0x7Cu, 0x480u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x7Eu, 0xFFC0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	set_rider_direction_facing(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Updates the rider's map collision and animation flags, then sets the facing direction based on a bit
   of the rider's state. */
void set_rider_direction_facing(uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_sprite_flags)
{
	uint8_t d0 = 0;
	uint32_t sprite_flags = 0;

	*p_target_slot = 0u;
	r82 = 0u;
	r84 = 0u;
	sprite_flags = 0xFFF7u;
	update_map_collision_animations(tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, &sprite_flags, p_sprite_flags);
	d0 = 0x10u;
	if ((io_read8(rider + 3u) & 0x20u) == 0u)
		d0 = 0x40u;
	io_write8(rider + 6u, d0);
}

/* Empty function; does nothing when called. */
void clear_animation_state(void)
{
}

/* Sets the rider's facing direction, clears the landing flag when airborne, then lands the rider on the
   surface. */
void update_rider_facing_and_land(uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t ignored = 0, ignored_2 = 0;

	set_rider_direction_facing(tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	if (io_read16(rider + 0x7Cu) != 0u)
	{
		land_rider_on_surface(tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	}
	io_write8(rider + 0x16u, io_read8(rider + 0x16u) & ~4u);
	land_rider_on_surface(tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Clamps the rider's vertical position, checks for a surface below, adjusts the y position and
   animation, resets the rider's fall state, and plays a landing sound. */
void land_rider_on_surface(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint8_t sound_byte = 0;
	uint32_t a1 = 0, d0 = 0, d7 = 0, y_position = 0;
	uint16_t t2 = 0;
	uint32_t t1 = 0;

	clamp_object_y_position(object);
	*p_y_position = 0u;
	r82 = 0u;
	r84 = 0u;
	y_position = 0xFFF7u;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		return;
	}
	t1 = io_read32(object + 0x40u);
	d0 = t1;
	if (t1 == 0u)
	{
		if ((uint8_t)r76 == 0xBu)
		{
			return;
		}
		t2 = r76 & 0x800u;
		r76 = t2;
		if (t2 != 0u)
		{
			return;
		}
		io_write8(object + 2u, io_read8(object + 2u) | 4u);
	}
	else
	{
		a1 = d0;
		r49 = a1;
		if ((mem_read8(a1 + 3u) & 0x20u) == 0u)
		{
			if ((uint8_t)r76 == 0xBu)
			{
				return;
			}
			t2 = r76 & 0x800u;
			r76 = t2;
			if (t2 != 0u)
			{
				return;
			}
			io_write8(object + 2u, io_read8(object + 2u) | 4u);
		}
		else
		{
			io_write16(object + 0x42u, 0u);
			io_write16(object + 0x40u, 0u);
			if ((uint8_t)r76 != 0xBu)
				io_write8(object + 2u, io_read8(object + 2u) | 4u);
			else
			{
				io_write32(object + 0x40u, *p_target_slot);
				io_write8(object + 3u, io_read8(object + 3u) & 0xCFu);
				io_write8(object + 3u, io_read8(object + 3u) | 0x20u);
				io_write16(object + 0x54u, io_read16(object + 0x54u) - 4u);
				io_write8(object + 2u, io_read8(object + 2u) | 4u);
				*p_y_position = update_sprite_frame_counter(*p_y_position, object);
				io_write8(object + 2u, io_read8(object + 2u) & ~4u);
			}
		}
	}
	io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
	io_write16(object + 0x54u, io_read16(object + 0x54u) + 0x18u);
	if ((io_read8(object + 2u) & 4u) != 0u)
		update_scenery_collision_state(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
	io_write8(object + 2u, io_read8(object + 2u) | 4u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
	io_write8(object + 0x60u, io_read8(object + 0x60u) | 0x80u);
	io_write8(object + 0x6Eu, 3u);
	io_write32(object + 0x4Cu, 0x38F64u);
	io_write8(object + 0x13u, 0x10u);
	io_write8(object + 0x16u, 0u);
	io_write16(object + 0x62u, 0xFFFFu);
	io_write16(object + 0xAu, 0xFFFFu);
	io_write8(object + 3u, io_read8(object + 3u) | 0x80u);
	sound_byte = 0x15u;
	queue_or_play_sound(sound_byte, 0u);
	*p_y_position = (*p_y_position & ~0xFFFFu) | 0x38u;
	r82 = *p_y_position;
	d7 = 0x50u;
	*p_y_position = (*p_y_position & ~0xFFu) | (r82 & 0xFFu);
	randomise_group_spacing((uint16_t)*p_y_position, p_y_distance, &d7);
	io_write8(object + 0x34u, d7);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	apply_object_scroll_offset(object);
}

/* Reads a scroll offset from the object's word fields and adds it to the screen scroll positions at
   offsets 0x50 and 0x54, wrapping the high words. */
void apply_object_scroll_offset(uint32_t object)
{
	uint32_t a1 = 0, d0 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	t1 = io_read32(object + 0x40u);
	d0 = t1;
	if (t1 != 0u)
	{
		a1 = d0;
		r49 = a1;
		t2 = io_read32(object + 0x50u) + ((uint32_t)(int16_t)mem_read16(a1 + 0x40u) << 8);
		io_write16(object + 0x52u, t2);
		io_write16(object + 0x50u, t2 >> 16);
		t3 = io_read32(object + 0x54u) + ((uint32_t)(int16_t)mem_read16(a1 + 0x42u) << 8);
		io_write16(object + 0x56u, t3);
		io_write16(object + 0x54u, t3 >> 16);
	}
}

/* Applies the object's scroll offset, decrements a countdown timer, and when it expires advances the
   state and resets the animation. */
void advance_scenery_state_after_delay(uint32_t object)
{
	uint8_t t1 = 0;

	apply_object_scroll_offset(object);
	t1 = io_read8(object + 0x34u);
	io_write8(object + 0x34u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
		io_write8(object + 0x13u, 0x11u);
		io_write8(object + 0x16u, 0u);
	}
}

/* Applies the object's scroll offset and clears its motion fields if the object's flag bit is set. */
void update_object_scroll_motion(uint32_t object)
{
	apply_object_scroll_offset(object);
	if ((io_read8(object + 0x16u) & 4u) != 0u)
		clear_object_motion_fields(object);
}

/* Updates the scenery object's scroll: applies the scroll offset while in the settled state, otherwise
   decrements a timer and transitions back once it expires. */
void update_scenery_scroll_state(uint32_t object)
{
	uint8_t t1 = 0;

	if (io_read32(object + 0x4Cu) != 0x38F64u)
	{
		io_write16(object + 0x7Eu, 0xFFC0u);
		io_write8(object + 0x60u, io_read8(object + 0x60u) & 0xBFu);
		io_write8(object + 0x31u, 2u);
		return;
	}
	if (io_read8(object + 0x13u) == 0x11u)
	{
		update_object_scroll_motion(object);
		return;
	}
	apply_object_scroll_offset(object);
	t1 = io_read8(object + 0x34u);
	io_write8(object + 0x34u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x13u, 0x11u);
		io_write8(object + 0x16u, 0u);
	}
}

/* Dispatches the scenery object's state handler by its state index and checks the group bounds. */
void dispatch_scenery_state_handler(uint32_t tile_number, uint16_t state_index, uint32_t scenery_object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t bounds = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_02606c, 0x4u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case advance_scenery_state_after_delay_ADDRESS:
		advance_scenery_state_after_delay(scenery_object);
		break;
	case update_object_scroll_motion_ADDRESS:
		update_object_scroll_motion(scenery_object);
		break;
	case update_scenery_scroll_state_ADDRESS:
		update_scenery_scroll_state(scenery_object);
		break;
	case init_type_minus_93_object_ADDRESS:
		init_type_minus_93_object(tile_number, scenery_object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	}
	bounds = box_025944_ADDRESS;
	check_group_bounds(scenery_object, bounds);
}

/* Loads object data from the type-minus-93 parts table, randomises group spacing, sets the object's
   state and speed, and updates its map collision. */
void init_type_minus_93_object(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint16_t base_offset = 0;
	uint32_t d7 = 0, data_pointer = 0, ignored = 0;

	data_pointer = type_minus_93_parts_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_pointer);
	io_write32(object + 0x4Cu, 0x38F64u);
	io_write8(object + 0x13u, 0x10u);
	base_offset = 0x40u;
	d7 = 0x60u;
	randomise_group_spacing(base_offset, p_y_distance, &d7);
	io_write8(object + 0x34u, d7 + ((unk_104310 & 0xFu) << 2));
	io_write8(object + 6u, 0x40u);
	update_scenery_collision_state(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
}

/* Clears the top bit of the object's byte at offset 0x60, leaving the low seven bits unchanged. */
void stream_handler_0260dc(uint32_t object)
{
	io_write8(object + 0x60u, io_read8(object + 0x60u) & 0x7Fu);
}

/* Runs the scenery object's left-moving step for the given step code, then checks the group bounds and
   preserves the high word of the y position. */
void dispatch_scenery_left_step(uint16_t step_code, uint32_t object, uint32_t *p_y_position, uint32_t *p_result, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_extend)
{
	uint32_t y_position = *p_y_position;
	uint32_t bounds = 0;

	switch ((uint32_t)(int16_t)step_code)
	{
	case 0:
		*p_result = spawn_scenery_part_left(object);
		break;
	case 4:
		check_and_clear_object_flag(object);
		break;
	case 8:
		play_hit_sound_if_flagged(object);
		break;
	case 12:
		set_timer_and_advance_counter(object);
		break;
	case 16:
		tick_loop_timer_a(object);
		break;
	case 20:
		advance_counter_on_flag(object);
		break;
	case 24:
		handle_hit_flag_variants(object);
		break;
	case 28:
		tick_loop_timer_b(object);
		break;
	case 32:
		initialise_child_wave_batch(object, &y_position, p_result, p_speed_x, p_speed_y, p_extend);
		break;
	case 36:
		skip_spawn_type_step();
		break;
	}
	bounds = box_014496_ADDRESS;
	check_group_bounds(object, bounds);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Shifts the scenery object's horizontal scroll position left by two pixels, sets its state, and spawns
   a random part object. */
uint32_t spawn_scenery_part_left(uint32_t object)
{
	io_write16(object + 0x50u, io_read16(object + 0x50u) - 2u);
	io_write8(object + 0x13u, 0xAu);
	return spawn_random_part_object(object);
}

/* Sets the scenery object's part index to four, sets its state, and spawns a random part object. */
uint32_t spawn_scenery_part_up(uint32_t object)
{
	io_write8(object + 0x86u, 4u);
	io_write8(object + 0x13u, 0xCu);
	return spawn_random_part_object(object);
}

/* Loads an object's part data from a table, sets a random variation flag, and initialises its state. */
uint32_t spawn_random_part_object(uint32_t object)
{
	uint32_t d4 = 0, d7 = 0, data_pointer = 0;

	data_pointer = part_records_02616c_ADDRESS;
	load_object_data_from_table(object, &d4, &d7, &data_pointer);
	d7 = generate_random_seed(d7);
	io_write8(object + 0x43u, ((uint8_t)d7 >> 3) & 1u);
	io_write32(object + 0x4Cu, 0x38F64u);
	io_write8(object + 6u, 4u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* If the object's byte at 0x42 is set, clears that byte and the byte at 0x60, then advances the counter
   at 0x31 by one. */
void check_and_clear_object_flag(uint32_t object)
{
	if (io_read8(object + 0x42u) != 0u)
	{
		io_write8(object + 0x60u, 0u);
		io_write8(object + 0x42u, 0u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	}
}

/* If the object's hit flag is set, clears it, stops the object's loop animation, plays sound 5 and bumps
   its sound index. */
void play_hit_sound_if_flagged(uint32_t object)
{
	uint8_t sound_byte = 0;

	if (io_read8(object + 0x42u) != 0u)
	{
		io_write8(object + 0x42u, 0u);
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		sound_byte = 5u;
		queue_or_play_sound(sound_byte, 0u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	}
}

/* When bit 2 of the flags at offset 0x16 is set, resets the word timer at 0x32 to 20 and advances the
   counter at 0x31 by one. */
void set_timer_and_advance_counter(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write16(object + 0x32u, 0x14u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	}
}

/* Decrements the object's loop timer and when it reaches one, stops the loop animation, plays sound 4
   and bumps the sound index. */
void tick_loop_timer_a(uint32_t object)
{
	uint8_t sound_byte = 0;
	uint16_t t1 = 0;

	t1 = io_read16(object + 0x32u);
	io_write16(object + 0x32u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		sound_byte = 4u;
		queue_or_play_sound(sound_byte, 0u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	}
}

/* When bit 2 of the flags at offset 0x16 is set, advances the counter at offset 0x31 by one. */
void advance_counter_on_flag(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
}

/* Checks the object's hit flag: if greater than one, resets the loop timer to 180 and clears the flag;
   if one, stops the loop animation, plays sound 5 and bumps the sound index by two. */
void handle_hit_flag_variants(uint32_t object)
{
	uint8_t sound_byte = 0;

	if (io_read8(object + 0x42u) == 0u)
		return;
	if (io_read8(object + 0x42u) != 1u)
	{
		io_write16(object + 0x32u, 0xB4u);
		io_write8(object + 0x42u, 0u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
		return;
	}
	io_write8(object + 0x42u, 0u);
	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	sound_byte = 5u;
	queue_or_play_sound(sound_byte, 0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 2u);
}

/* Decrements the object's loop timer and when it reaches one, stops the loop animation, plays sound 5
   and bumps the sound index. */
void tick_loop_timer_b(uint32_t object)
{
	uint8_t sound_byte = 0;
	uint16_t t1 = 0;

	t1 = io_read16(object + 0x32u);
	io_write16(object + 0x32u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		sound_byte = 5u;
		queue_or_play_sound(sound_byte, 0u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	}
}

/* If the object's spawn flag is set, initialises a child wave batch from the script table and steps the
   object, otherwise does nothing; preserves the high word of the y position. */
void initialise_child_wave_batch(uint32_t object, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_extend)
{
	uint32_t y_position = *p_y_position;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;

	if ((io_read8(object + 0x16u) & 4u) == 0u)
		skip_spawn_type_step();
	else
	{
		table_address = child_script_026260_ADDRESS;
		initialise_wave_batch(object, table_address, &ignored, &y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_extend, p_extend);
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
		skip_spawn_type_step();
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* An empty handler that performs no action. */
void skip_spawn_type_step(void)
{
}

/* Runs the scenery object's upward step for the given step code, then checks the group bounds and
   preserves the high word of the y position. */
void dispatch_scenery_up_step(uint16_t step_code, uint32_t object, uint32_t *p_y_position, uint32_t *p_result, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_extend)
{
	uint32_t y_position = *p_y_position;
	uint32_t bounds = 0;

	switch ((uint32_t)(int16_t)step_code)
	{
	case 0:
		*p_result = spawn_scenery_part_up(object);
		break;
	case 4:
		check_and_clear_object_flag(object);
		break;
	case 8:
		clear_hit_and_play_death(object);
		break;
	case 12:
		set_timer_and_advance_counter(object);
		break;
	case 16:
		decrement_timer_advance_counter(object);
		break;
	case 20:
		stop_loops_and_mark_dead(object);
		break;
	case 24:
		initialise_child_wave_no_step(object, &y_position, p_result, p_speed_x, p_speed_y, p_extend);
		break;
	case 28:
		skip_spawn_type_step();
		break;
	}
	bounds = box_014496_ADDRESS;
	check_group_bounds(object, bounds);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* If the object's hit flag is set, clears it, stops both the loop animation and the flag at offset 0x96,
   plays sound 60 and bumps the sound index. */
void clear_hit_and_play_death(uint32_t object)
{
	uint8_t sound_byte = 0;

	if (io_read8(object + 0x42u) != 0u)
	{
		io_write8(object + 0x42u, 0u);
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		sound_byte = 0x3Cu;
		queue_or_play_sound(sound_byte, 0u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	}
}

/* Decrements the word timer at offset 0x32 by one, and when the timer reaches one, advances the counter
   at offset 0x31 by one. */
void decrement_timer_advance_counter(uint32_t object)
{
	uint16_t t1 = 0;

	t1 = io_read16(object + 0x32u);
	io_write16(object + 0x32u, t1 - 1u);
	if (t1 == 1u)
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
}

/* If the object's hit flag is set, stops both loop animations, sets the object's active and dead flags
   to one, plays sound 60 and bumps the sound index. */
void stop_loops_and_mark_dead(uint32_t object)
{
	uint8_t sound_byte = 0;

	if (io_read8(object + 0x42u) != 0u)
	{
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		io_write8(object + 6u, 1u);
		io_write8(object + 0x86u, 1u);
		sound_byte = 0x3Cu;
		queue_or_play_sound(sound_byte, 0u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	}
}

/* If the object's spawn flag is set, initialises a child wave batch from the script table, steps the
   object, and updates the y position; otherwise returns without action. */
void initialise_child_wave_no_step(uint32_t object, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_extend)
{
	uint32_t y_position = *p_y_position;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;

	if ((io_read8(object + 0x16u) & 4u) == 0u)
		return;
	table_address = child_script_02631a_ADDRESS;
	initialise_wave_batch(object, table_address, &ignored, &y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_extend, p_extend);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Dispatches an entity event: spawns a type-minus-30 object, clears the hit flag with a death sound, or
   clears a flag and steps the object, then checks the entity against the group bounds table. */
uint32_t dispatch_entity_event(uint32_t result, uint16_t event, uint32_t object)
{
	uint32_t bounds = 0;

	switch ((uint32_t)(int16_t)event)
	{
	case 0:
		result = spawn_type_minus_30_object(object);
		break;
	case 4:
		clear_hit_and_play_death(object);
		break;
	case 8:
		clear_object_flag_and_step(object);
		break;
	}
	bounds = box_014496_ADDRESS;
	check_group_bounds(object, bounds);
	return result;
}

/* Loads object data from the type-minus-30 table, sets its state fields, and stores the object as the
   current reference. */
uint32_t spawn_type_minus_30_object(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x38F64u);
	data_pointer = type_minus_30_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 4u);
	io_write8(object + 0x86u, 4u);
	io_write8(object + 0x13u, 0xFu);
	unk_10615C = object;
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Clears bit 2 of the object's state flags and increments the object's step counter at offset 0x31. */
void clear_object_flag_and_step(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write8(object + 0x13u, 0xCu);
		io_write8(object + 0x16u, 0u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
	}
}

/* Dispatches on the spawn type to either do nothing or spawn a type-four part object. */
uint32_t dispatch_spawn_type_four(uint32_t result, uint16_t spawn_type, uint32_t object)
{
	switch ((uint32_t)(int16_t)spawn_type)
	{
	case 4:
		skip_spawn_type_step();
		return result;
	case 0:
		return spawn_part_object_type_four(object);
	}
	unreachable();
}

/* Dispatches on the spawn type to either do nothing or spawn a type-one part object. */
uint32_t dispatch_spawn_type_one(uint32_t result, uint16_t spawn_type, uint32_t object)
{
	switch ((uint32_t)(int16_t)spawn_type)
	{
	case 4:
		skip_spawn_type_step();
		return result;
	case 0:
		return spawn_part_object_type_one(object);
	}
	unreachable();
}

/* Loads object data from a part table, sets the object type to four and a flag to nine, and increments
   the spawn counter. */
uint32_t spawn_part_object_type_four(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 6u, 4u);
	io_write32(object + 0x4Cu, 0x38F64u);
	data_pointer = part_records_0264ca_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x13u, 9u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Loads object data from a part table, sets the object type to one and a flag to nine, and increments
   the spawn counter. */
uint32_t spawn_part_object_type_one(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 6u, 1u);
	io_write32(object + 0x4Cu, 0x38F64u);
	data_pointer = part_records_0264ca_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x13u, 9u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Dispatches on the spawn type to either do nothing or spawn a type-two part object. */
uint32_t dispatch_spawn_type_two(uint32_t result, uint16_t spawn_type, uint32_t object)
{
	switch ((uint32_t)(int16_t)spawn_type)
	{
	case 4:
		skip_spawn_type_step();
		return result;
	case 0:
		return spawn_part_object_type_two(object);
	}
	unreachable();
}

/* Loads object data from a part table, sets the object type to two and a flag to eleven, and increments
   the spawn counter. */
uint32_t spawn_part_object_type_two(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x38F64u);
	data_pointer = part_records_0264ca_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 2u);
	io_write8(object + 0x13u, 0xBu);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Dispatches a train car object's state through its steps: init, scroll, clear flag, advance step, or
   clear state. */
void dispatch_train_car_state(uint16_t state_index, uint32_t object, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_scroll_offset, uint32_t *p_tile_data_table)
{
	uint32_t scroll_offset = *p_scroll_offset;

	switch ((uint32_t)(int16_t)state_index)
	{
	case 8:
	case 16:
		advance_counter_on_flag(object);
		break;
	case 0:
		*p_tile_offset = init_train_car_object(object);
		break;
	case 4:
		scroll_scenery_layer_line(object, p_map_base, p_tile_index, p_tile_offset, p_tile_line, &scroll_offset, p_tile_data_table);
		break;
	case 12:
		clear_flag_and_advance_step(object);
		break;
	case 20:
		clear_flag_and_advance_step_alt(object);
		break;
	case 24:
		handle_train_car_step(object);
		break;
	case 28:
		clear_train_car_state();
		break;
	}
	*p_scroll_offset = (*p_scroll_offset & 0xFFFF0000u) | (scroll_offset & 0xFFFFu);
}

/* Initializes a train car object with sprite type 4, sets its speed and position fields, and registers
   it as the active train car. */
uint32_t init_train_car_object(uint32_t object)
{
	uint32_t a1 = 0, d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x38F64u);
	data_pointer = part_records_0264ca_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 4u);
	io_write8(object + 0x86u, 4u);
	io_write8(object + 0x106u, 4u);
	io_write8(object + 0x13u, 0xDu);
	io_write16(object + 0x50u, 0x120u);
	io_write16(object + 0x54u, 0x70u);
	io_write16(object + 0xD4u, 0x70u);
	io_write16(object + 0x78u, 0xFF00u);
	io_write16(object + 0xFCu, 0xFE00u);
	io_write16(object + 0x17Cu, 0x500u);
	io_write16(object + 0x17Eu, 0xFFC0u);
	a1 = unk_10615C;
	mem_write8(a1 + 0x42u, 1u);
	unk_106158 = object;
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	r49 = a1;
	return d4;
}

/* Scrolls the scenery object's layer by its accumulated speed, fetches the map tile line, and on a carry
   wraps the layer, resets the object's state flags and queues a sound. */
void scroll_scenery_layer_line(uint32_t object, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_scroll_offset, uint32_t *p_tile_data_table)
{
	uint32_t carry = 0;
	uint8_t scroll_flags = 0, sound_byte = 0;
	uint32_t d7 = 0, scroll_offset = 0;
	uint32_t t1 = 0;

	io_write16(object + 0x17Cu, io_read16(object + 0x17Cu) + io_read16(object + 0x17Eu));
	io_write16(object + 0x154u, io_read16(object + 0x154u) + io_read16(object + 0x17Cu));
	if ((int16_t)io_read16(object + 0x154u) < 0)
		io_write16(object + 0x154u, 0u);
	t1 = io_read32(object + 0xD4u) + ((uint32_t)(int16_t)io_read16(object + 0xFCu) << 8);
	io_write16(object + 0xD6u, t1);
	io_write16(object + 0xD4u, t1 >> 16);
	io_write32(object + 0x54u, ((uint32_t)(int16_t)io_read16(object + 0x154u) << 8) + io_read32(object + 0xD4u));
	scroll_offset = 0u;
	d7 = 0xFFE7u;
	scroll_flags = 0u;
	fetch_scroll_line_map_layer(scroll_flags, object, p_map_base, p_tile_index, p_tile_offset, p_tile_line, &scroll_offset, &d7, p_tile_data_table, &carry);
	if (carry)
	{
		io_write16(object + 0x54u, io_read16(object + 0x54u) + d7);
		io_write16(object + 0x54u, io_read16(object + 0x54u) - 8u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Cu, 0u);
		io_write8(object + 6u, 0x40u);
		io_write8(object + 0x86u, 0x40u);
		io_write8(object + 0x106u, 0x40u);
		io_write8(object + 0x13u, 0xEu);
		io_write8(object + 0x16u, 0u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
		sound_byte = 0x4Eu;
		queue_or_play_sound(sound_byte, 0u);
	}
	*p_scroll_offset = (*p_scroll_offset & 0xFFFF0000u) | (scroll_offset & 0xFFFFu);
}

/* When the object's flag at offset 0x42 is set, clears bit 2 of the state flags at offsets 0x16 and
   0x96, resets the flag, and increments the step counter. */
void clear_flag_and_advance_step(uint32_t object)
{
	if (io_read8(object + 0x42u) != 0u)
	{
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		io_write8(object + 0x42u, 0u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	}
}

/* Unused: Empty function body with no operations. */
void unreached_026584(void)
{
}

/* When the object's flag at offset 0x42 is set, clears bit 2 of the state flags at offsets 0x16 and
   0x96, resets the flag, and increments the step counter. */
void clear_flag_and_advance_step_alt(uint32_t object)
{
	if (io_read8(object + 0x42u) != 0u)
	{
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		io_write8(object + 0x42u, 0u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	}
}

/* Increments the object's step counter and clears its state if the train car is active, otherwise just
   clears the state. */
void handle_train_car_step(uint32_t object)
{
	if (io_read8(object + 0x42u) == 0u)
	{
		clear_train_car_state();
		return;
	}
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	clear_train_car_state();
}

/* Clears the object's state by writing zeros to the state flags and step counter fields. */
void clear_train_car_state(void)
{
}

/* Dispatches the object's state handler by index, calling the appropriate action for the current state. */
uint32_t dispatch_wave_entity_action(uint32_t return_value, uint16_t state_index, uint32_t object)
{
	switch ((uint32_t)(int16_t)state_index)
	{
	case 0:
		return init_platform_object(object);
	case 4:
		restart_object_animation(object);
		return return_value;
	case 8:
		decrement_explosion_timer(object);
		return return_value;
	case 12:
		set_explosion_state(object);
		return return_value;
	case 16:
		update_explosion_duration(object);
		return return_value;
	case 20:
		advance_boss_dialog_step(object);
		return return_value;
	case 24:
		clear_boss_dialog_state();
		return return_value;
	}
	unreachable();
}

/* Initializes a platform object with sprite type 1, sets direction-dependent fields from a table, and
   registers it with the object system. */
uint32_t init_platform_object(uint32_t object)
{
	uint16_t d0 = 0;
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x38F64u);
	data_pointer = part_records_0264ca_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 1u);
	io_write8(object + 0x86u, 1u);
	io_write8(object + 0x106u, 1u);
	io_write8(object + 0x26u, 0xC0u);
	io_write8(object + 0xA6u, 0xC0u);
	io_write8(object + 0x126u, 0xC0u);
	io_write8(object + 0x13u, 0x13u);
	io_write16(object + 0x50u, 0x138u);
	io_write16(object + 0x54u, 0x90u);
	io_write16(object + 0x78u, 0xFF00u);
	io_write8(object + 0x43u, unk_106185);
	d0 = io_read8(object + 0x43u);
	if (d0 == 2u)
		unk_106158 = object;
	d0 = (uint16_t)((uint32_t)(int8_t)d0 << 1);
	io_write8(object + 0x72u, TABLE8(data_026664, (uint32_t)(int16_t)d0));
	io_write8(object + 0x6Cu, TABLE8(data_026664, 0x1u + (uint32_t)(int16_t)d0));
	io_write8(object + 0xECu, io_read8(object + 0x6Cu));
	io_write8(object + 0x16Cu, io_read8(object + 0x6Cu));
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	r49 = data_026664_ADDRESS;
	return d4;
}

/* Decrements the countdown timer at offset 0x72; when it reaches one, resets the animation frame, state
   flags, and step counter to restart the object's animation cycle. */
void restart_object_animation(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write16(object + 0x78u, 0u);
		io_write8(object + 0x26u, 0x40u);
		io_write8(object + 0xA6u, 0x40u);
		io_write8(object + 0x126u, 0x40u);
		io_write8(object + 6u, 4u);
		io_write8(object + 0x86u, 4u);
		io_write8(object + 0x106u, 4u);
		io_write8(object + 0x13u, 0x14u);
		io_write8(object + 0x16u, 0u);
		io_write8(object + 0x42u, 2u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	}
}

/* Decrements the explosion timer and advances the animation frame; when it reaches one it clears the
   explosion flag and resets the explosion frames. */
void decrement_explosion_timer(uint32_t object)
{
	uint8_t t1 = 0;

	if ((io_read8(object + 0x16u) & 4u) == 0u)
		return;
	t1 = io_read8(object + 0x42u);
	io_write8(object + 0x42u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
		return;
	}
	io_write8(object + 0x26u, 0xC0u);
	io_write8(object + 0xA6u, 0xC0u);
	io_write8(object + 0x126u, 0xC0u);
	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
	io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
}

/* Sets the explosion animation frame based on whether the explosion type is two, and advances the
   animation counter. */
void set_explosion_state(uint32_t object)
{
	if (io_read8(object + 0x43u) != 2u)
	{
		io_write8(object + 0x13u, 0x16u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 2u);
	}
	else
	{
		io_write8(object + 0x13u, 0x17u);
		io_write8(object + 0x72u, 0x40u);
	}
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
}

/* Decrements the explosion duration counter and, when it expires, resets the explosion speed and
   advances the animation. */
void update_explosion_duration(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write16(object + 0x34u, 0x2D0u);
		io_write8(object + 0x33u, 0u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	}
}

/* Steps through the boss's scripted dialog, playing a sound and showing secret text before moving to the
   next step. */
void advance_boss_dialog_step(uint32_t boss)
{
	uint32_t carry = 0, extend = 0;
	uint8_t d0 = 0, sound_byte = 0;
	uint32_t data_pointer = 0, entry_table = 0, ignored = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0;

	d0 = io_read8(boss + 0x33u);
	carry = d0 == 0u;
	if (d0 == 1u)
	{
		if (io_read16(boss + 0x34u) == 0x258u)
			unk_106157 = 2u;
		t1 = io_read16(boss + 0x34u);
		io_write16(boss + 0x34u, t1 - 1u);
		if (t1 != 1u)
		{
			clear_boss_dialog_state();
			return;
		}
		io_write8(boss + 0x13u, 0x16u);
		io_write8(boss + 0x16u, 0u);
		io_write8(boss + 0x72u, 0x40u);
		io_write8(boss + 0x33u, io_read8(boss + 0x33u) + 1u);
		io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
		return;
	}
	if (carry == 0u)
	{
		t2 = io_read8(boss + 0x72u);
		io_write8(boss + 0x72u, t2 - 1u);
		if (t2 != 1u)
		{
			clear_boss_dialog_state();
			return;
		}
		entry_table = rose_secret_text_ADDRESS;
		decompress_text_entry(entry_table);
		unk_106185++;
		io_write8(boss + 0x31u, io_read8(boss + 0x31u) + 1u);
		clear_boss_dialog_state();
		return;
	}
	io_write8(boss + 0x13u, 0x15u);
	io_write8(boss + 0x16u, 0u);
	sound_byte = 0x49u;
	queue_or_play_sound(sound_byte, 0u);
	io_write8(boss + 0x33u, io_read8(boss + 0x33u) + 1u);
	data_pointer = rose_secret_text_ADDRESS;
	read_hex_word_from_data(&ignored, &data_pointer, &extend);
}

/* Clears the object's state variables, likely resetting its animation or status fields to zero. */
void clear_boss_dialog_state(void)
{
}

/* Dispatches the object's state index through the handler table to run the matching state action. */
void run_state_handler(uint32_t tile_number, uint16_t state_index, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_state_value, uint32_t *p_sprite_flags)
{
	uint32_t state_value = *p_state_value;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0267ac, 0x14u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case initialise_rider_from_table_ADDRESS:
		initialise_rider_from_table(tile_number, object, p_collision_tile, p_y_distance, &state_value, p_sprite_flags);
		break;
	case reset_explosion_if_needed_ADDRESS:
		reset_explosion_if_needed(object);
		break;
	case set_explosion_position_ADDRESS:
		set_explosion_position(object);
		break;
	case advance_object_step_counter_ADDRESS:
		advance_object_step_counter(object);
		break;
	case update_train_car_timer_ADDRESS:
		update_train_car_timer(object);
		break;
	case check_train_car_active_ADDRESS:
		check_train_car_active(object);
		break;
	case reset_stream_handler_state_ADDRESS:
		reset_stream_handler_state();
		break;
	}
	*p_state_value = (*p_state_value & 0xFFFF0000u) | (state_value & 0xFFFFu);
}

/* Loads the rider's object data from the ROM table, updates map collision direction, sets initial facing
   and movement flags, and increments the spawn counter. */
void initialise_rider_from_table(uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_collision_flags, uint32_t *p_sprite_flags)
{
	uint8_t d0 = 0;
	uint16_t sprite_flags = 0;
	uint32_t d6 = 0, data_pointer = 0, ignored = 0;

	io_write32(rider + 0x4Cu, 0x38F64u);
	data_pointer = type_minus_48_parts_ADDRESS;
	load_object_data_from_table(rider, p_collision_tile, &ignored, &data_pointer);
	d6 = 0u;
	r82 = 0u;
	sprite_flags = 0xFFEBu;
	update_map_collision_direction(tile_number, sprite_flags, rider, p_collision_tile, p_y_distance, &d6, p_sprite_flags);
	io_write8(rider + 6u, 1u);
	io_write8(rider + 0x86u, 1u);
	io_write16(rider + 0x54u, io_read16(rider + 0x54u) + 4u);
	d0 = 0x40u;
	if (io_read16(rider + 0x50u) >= 0x120u)
		d0 = 0xC0u;
	io_write8(rider + 0x26u, d0);
	io_write8(rider + 0xA6u, d0);
	io_write8(rider + 0x13u, 0x18u);
	io_write8(rider + 0x31u, io_read8(rider + 0x31u) + 1u);
	*p_collision_flags = (*p_collision_flags & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Resets the explosion timer, speed, and animation state when the global explosion flag is set or the
   timer has expired. */
void reset_explosion_if_needed(uint32_t object)
{
	if (unk_104317 != 0u || io_read8(object + 0x42u) != 0u)
	{
		io_write8(object + 0x42u, 0u);
		io_write8(object + 0x60u, 0u);
		io_write8(object + 0x31u, 0xFFu);
	}
}

/* Sets the explosion position, animation frame, and speed values, and advances the animation counter. */
void set_explosion_position(uint32_t object)
{
	io_write16(object + 0x7Eu, 0xFFC0u);
	io_write16(object + 0x7Cu, 0x380u);
	io_write8(object + 0x13u, 0x19u);
	io_write8(object + 0x16u, 0u);
	io_write16(object + 0x54u, io_read16(object + 0x54u) + 0xCu);
	io_write16(object + 0x40u, io_read16(object + 0x54u));
	io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
}

/* When the object's step counter has reached the stored target, advances it, clears two fields, and
   decrements the state counter. */
void advance_object_step_counter(uint32_t object)
{
	uint16_t d0 = 0;

	d0 = io_read16(object + 0x40u);
	if (io_read16(object + 0x54u) <= d0)
	{
		io_write16(object + 0x54u, d0);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
	}
}

/* Decrements the train car's timer, and deactivates the car when the global flag is set or the timer
   expires. */
void update_train_car_timer(uint32_t train_car)
{
	if ((io_read8(train_car + 0x16u) & 4u) == 0u)
		return;
	if (unk_104317 != 0u)
	{
		io_write8(train_car + 0x31u, io_read8(train_car + 0x31u) - 1u);
		deactivate_train_car(train_car);
		return;
	}
	io_write8(train_car + 2u, io_read8(train_car + 2u) & 0x7Fu);
	io_write8(train_car + 0x82u, io_read8(train_car + 0x82u) & 0x7Fu);
	io_write8(train_car + 0x31u, io_read8(train_car + 0x31u) - 1u);
}

/* Deactivates the train car if its active flag is zero, otherwise resets the stream handler state. */
void check_train_car_active(uint32_t train_car)
{
	if (io_read8(train_car + 0x42u) == 0u)
	{
		reset_stream_handler_state();
		return;
	}
	deactivate_train_car(train_car);
}

/* Deactivates a train car by reversing its direction, setting sprite flags, disabling it, and
   decrementing the step counter. */
void deactivate_train_car(uint32_t object)
{
	uint8_t d1 = 0;
	uint16_t d0 = 0;

	io_write8(object + 0x13u, 0x13u);
	io_write8(object + 0x16u, 0u);
	d0 = 0xFF00u;
	d1 = 0xC0u;
	if (io_read16(object + 0x50u) >= 0x120u)
	{
		d0 = (uint16_t)(0u - d0);
		d1 = 0x40u;
	}
	io_write16(object + 0x78u, d0);
	io_write8(object + 0x26u, d1);
	io_write8(object + 0xA6u, d1);
	io_write8(object + 2u, io_read8(object + 2u) | 0x80u);
	io_write8(object + 0x82u, io_read8(object + 0x82u) | 0x80u);
	io_write8(object + 0x42u, 0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
	r67 = d1;
	reset_stream_handler_state();
}

/* Resets the stream handler's state to its initial default values. */
void reset_stream_handler_state(void)
{
}

/* Unused: Decrements the object's active flag at offset 0x42 and calls the stream handler toggle for
   that object. */
void unreached_026904(uint32_t object)
{
	mem_write8(object + 0x42u, mem_read8(object + 0x42u) - 1u);
	stream_handler_026908(0u, object);
}

/* Reads the object's byte at offset 0x26, toggles bit 7, writes the result back to that byte and to two
   other offsets, and returns it. */
uint32_t stream_handler_026908(uint32_t stream_value, uint32_t object)
{
	stream_value = (stream_value & ~0xFFu) | io_read8(object + 0x26u);
	stream_value = stream_value ^ 0x80u;
	io_write8(object + 0x26u, stream_value);
	io_write8(object + 0xA6u, stream_value);
	io_write8(object + 0x126u, stream_value);
	return stream_value;
}

/* Dispatches the effect object's step code to spawn an explosion, sync or update the boss dialog, tick
   its countdown, or clear the secondary stream state. */
uint32_t dispatch_effect_step(uint32_t return_value, uint16_t step_code, uint32_t object)
{
	switch ((uint32_t)(int16_t)step_code)
	{
	case 0:
		return init_explosion_effect(object);
	case 4:
		sync_boss_sprite_position(object);
		return return_value;
	case 8:
		update_boss_dialog_animation(object);
		return return_value;
	case 12:
		advance_effect_countdown(object);
		return return_value;
	case 16:
		clear_secondary_stream_state();
		return return_value;
	}
	unreachable();
}

/* Initializes an explosion effect with sprite type 8, sets its position and speed, marks it as the
   active explosion, and increments its step counter. */
uint32_t init_explosion_effect(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x3E9D6u);
	io_write8(object + 0x2Bu, 1u);
	data_pointer = type_minus_66_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 8u);
	io_write8(object + 0x86u, 8u);
	io_write8(object + 0x106u, 8u);
	io_write8(object + 0x186u, 8u);
	io_write8(object + 0x13u, 0xCu);
	io_write16(object + 0x50u, 0x1A0u);
	io_write16(object + 0x54u, 0x38u);
	io_write16(object + 0x78u, 0xFE80u);
	unk_106158 = object;
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write8(object + 0x72u, 3u);
	return d4;
}

/* Plays the boss dialog lines, then syncs the boss's position and sprite slot to a shared reference
   object and advances its animation step. */
void sync_boss_sprite_position(uint32_t boss)
{
	uint32_t zero = 0;
	uint8_t d1 = 0;
	uint32_t a1 = 0, sprite_slot = 0;

	play_boss_dialog_lines(boss);
	a1 = unk_10615C;
	r49 = a1;
	if ((uint16_t)(io_read16(boss + 0x50u) - mem_read16(a1 + 0x50u) + 2u) >= 5u)
		return;
	io_write16(boss + 0x50u, mem_read16(a1 + 0x50u));
	io_write8(boss + 0x2Bu, mem_read8(a1 + 0x2Bu));
	io_write16(boss + 0x78u, 0u);
	find_idle_sprite_slot(&sprite_slot, &zero);
	r49 = sprite_slot;
	d1 = 0xAu;
	r67 = 0xAu;
	if (io_read16(boss + 0x50u) < io_read16(r49 + 0x50u))
	{
		d1++;
		r67 = d1;
	}
	io_write8(boss + 0x13u, d1);
	io_write8(boss + 0x40u, d1);
	io_write8(boss + 0x16u, 0u);
	io_write8(boss + 0x31u, io_read8(boss + 0x31u) + 1u);
}

/* Plays the boss dialog lines and clears the motion flag when the animation countdown has expired. */
void update_boss_dialog_animation(uint32_t boss)
{
	play_boss_dialog_lines(boss);
	if ((int8_t)io_read8(boss + 0x72u) < 0)
	{
		io_write8(boss + 0x196u, io_read8(boss + 0x196u) & ~4u);
		io_write8(boss + 0x31u, io_read8(boss + 0x31u) + 1u);
		return;
	}
}

/* Plays a sequence of dialog sounds from a table, counting down a delay between each line. */
void play_boss_dialog_lines(uint32_t boss)
{
	uint8_t sound_byte = 0;
	uint32_t a2 = 0;
	uint32_t stack = 0;
	uint8_t t1 = 0;

	if (io_read8(boss + 0x74u) != 0u)
	{
		t1 = io_read8(boss + 0x74u);
		io_write8(boss + 0x74u, t1 - 1u);
		if (t1 == 1u)
		{
			if ((int8_t)io_read8(boss + 0x72u) >= 0)
			{
				a2 = 0x26B17u + (int16_t)((int8_t)io_read8(boss + 0x72u) * 0xCu);
				io_write8(boss + 0x74u, DATA8(a2));
				a2++;
				sound_byte = (uint8_t)DATA16(a2);
				stack = a2 + 2u;
				queue_or_play_sound(sound_byte, 0u);
				r50 = stack;
				io_write8(boss + 0x72u, io_read8(boss + 0x72u) - 1u);
			}
		}
		return;
	}
	if ((int8_t)io_read8(boss + 0x72u) >= 0)
	{
		a2 = 0x26B17u + (int16_t)((int8_t)io_read8(boss + 0x72u) * 0xCu);
		io_write8(boss + 0x74u, DATA8(a2));
		a2++;
		sound_byte = (uint8_t)DATA16(a2);
		stack = a2 + 2u;
		queue_or_play_sound(sound_byte, 0u);
		r50 = stack;
		io_write8(boss + 0x72u, io_read8(boss + 0x72u) - 1u);
	}
}

/* Decrements the object's countdown byte and, when it reaches one, copies the object's byte at 0x40 into
   0x13, clears 0x16, bumps the counter at 0x31 and resets the secondary stream state. */
void advance_effect_countdown(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x74u);
	io_write8(object + 0x74u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(object + 0x13u, io_read8(object + 0x40u));
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	clear_secondary_stream_state();
}

/* Clears the secondary stream handler's state to its initial default values. */
void clear_secondary_stream_state(void)
{
}

/* Dispatches a type 72 object's state, spawning it, loading wave map blocks, or resetting its stream
   buffer. */
void dispatch_type_72_handler(uint16_t state_index, uint32_t object, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_tile_index, uint32_t *p_spawn_result, uint32_t *p_tile_offset, uint32_t *p_source_pointer, uint32_t *p_source_data)
{
	switch ((uint32_t)(int16_t)state_index)
	{
	case 0:
		*p_spawn_result = spawn_type_minus_72(object);
		break;
	case 4:
		load_wave_map_blocks(object, p_column_count, p_row_count, p_tile_index, p_tile_offset, p_source_pointer, p_source_data);
		break;
	case 8:
		reset_object_stream_buffer();
		break;
	}
}

/* Loads the type 72 object data from its parts table, sets the object's position and flags, writes its
   state byte and returns the loaded count. */
uint32_t spawn_type_minus_72(uint32_t table)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	unk_10615C = table;
	data_pointer = type_minus_72_parts_ADDRESS;
	load_object_data_from_table(table, &d4, &ignored, &data_pointer);
	io_write32(table + 0x4Cu, 0x38F64u);
	io_write8(table + 6u, 4u);
	io_write8(table + 0x86u, 4u);
	io_write8(table + 0x106u, 4u);
	io_write8(table + 0x186u, 4u);
	io_write8(table + 0x13u, 0x1Fu);
	io_write8(table + 0x31u, io_read8(table + 0x31u) + 1u);
	return d4;
}

/* Resets the stream buffer, then loads three map blocks onto the enemy object with the given tile
   offsets and data tables. */
void load_wave_map_blocks(uint32_t enemy, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_tile_index, uint32_t *p_tile_offset_out, uint32_t *p_source_pointer)
{
	uint8_t tile_offset = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, source_pointer = 0;

	if (io_read8(enemy + 0x40u) == 0u)
	{
		reset_object_stream_buffer();
		return;
	}
	io_write8(enemy + 0x16u, io_read8(enemy + 0x16u) & ~4u);
	io_write8(enemy + 0x96u, io_read8(enemy + 0x96u) & ~4u);
	io_write8(enemy + 0x116u, io_read8(enemy + 0x116u) & ~4u);
	io_write8(enemy + 0x196u, io_read8(enemy + 0x196u) & ~4u);
	io_write8(enemy + 6u, 0x40u);
	io_write8(enemy + 0x86u, 0x40u);
	io_write8(enemy + 0x106u, 0x40u);
	io_write8(enemy + 0x186u, 0x40u);
	io_write16(enemy + 0x50u, io_read16(enemy + 0x50u) + 0x40u);
	io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) - 0x40u);
	source_pointer = data_026c48_ADDRESS;
	*p_tile_offset_out = 0xFFC0u;
	tile_offset = 0x20u;
	r79 = 1u;
	load_wave_map_block(tile_offset, enemy, &ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_tile_offset_out, &ignored_6, &source_pointer);
	source_pointer = data_026c56_ADDRESS;
	*p_tile_offset_out = 0xFFE0u;
	tile_offset = 0xE0u;
	r79 = 1u;
	load_wave_map_block(tile_offset, enemy, &ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_tile_offset_out, &ignored_6, &source_pointer);
	source_pointer = data_026c5c_ADDRESS;
	*p_tile_offset_out = 0xFFA0u;
	tile_offset = 0xE0u;
	r79 = 0u;
	load_wave_map_block(tile_offset, enemy, &ignored, p_column_count, p_row_count, p_copy_flags, p_tile_index, p_tile_offset_out, p_source_pointer, &source_pointer);
	io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) + 1u);
	reset_object_stream_buffer();
}

/* Resets the object's stream buffer to its initial state. */
void reset_object_stream_buffer(void)
{
}

/* Dispatches the boss wave state by index, spawning enemies or stepping the wave timer and motion flags. */
void dispatch_boss_wave_handler(uint16_t state_index, uint32_t boss, uint32_t *p_wave_state, uint32_t *p_result, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_wave_data)
{
	uint32_t wave_state = *p_wave_state;

	switch ((uint32_t)(int16_t)state_index)
	{
	case 0:
		*p_result = spawn_type_minus_74(boss);
		break;
	case 4:
		spawn_boss_wave(boss, &wave_state, p_result, p_speed_x, p_speed_y, p_wave_data);
		break;
	case 8:
		decrement_object_delay(boss);
		break;
	case 12:
		clear_motion_on_flag(boss);
		break;
	}
	*p_wave_state = (*p_wave_state & 0xFFFF0000u) | (wave_state & 0xFFFFu);
}

/* Loads the type 74 object data from its parts table, sets the object's position, flags and a word
   value, writes its state byte and returns the count. */
uint32_t spawn_type_minus_74(uint32_t table)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	unk_106158 = table;
	data_pointer = type_minus_74_parts_ADDRESS;
	load_object_data_from_table(table, &d4, &ignored, &data_pointer);
	io_write32(table + 0x4Cu, 0x38F64u);
	io_write8(table + 6u, 4u);
	io_write8(table + 0x86u, 4u);
	io_write8(table + 0x13u, 0x21u);
	io_write16(table + 0x72u, 0xF0u);
	io_write8(table + 0x31u, io_read8(table + 0x31u) + 1u);
	return d4;
}

/* Plays a sound and spawns two batches of enemies from script tables when the boss's wave timer expires. */
void spawn_boss_wave(uint32_t boss, uint32_t *p_wave_state, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t wave_state = *p_wave_state;
	uint32_t extend = 0;
	uint8_t sound_byte = 0;
	uint32_t entity = 0, ignored = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, table_address = 0;
	uint16_t t1 = 0;

	t1 = io_read16(boss + 0x72u);
	io_write16(boss + 0x72u, t1 - 1u);
	if (t1 != 1u)
		return;
	sound_byte = 3u;
	queue_or_play_sound(sound_byte, 0u);
	io_write32(boss + 0x4Cu, 0x30CCEu);
	io_write8(boss + 0x13u, 0u);
	io_write8(boss + 0x16u, 0u);
	io_write8(boss + 0x31u, io_read8(boss + 0x31u) + 1u);
	unk_105801 = 0x20u;
	io_write8(boss + 0x72u, 8u);
	table_address = child_script_026d16_ADDRESS;
	entity = boss;
	spawn_wave_from_entity(entity, &ignored, &wave_state, p_speed_x, p_speed_y, p_speed_z, &ignored_3, &ignored_4, &ignored_5, &table_address, &extend);
	table_address = 0x26D1Eu;
	entity = boss;
	spawn_wave_from_entity(entity, &ignored, &wave_state, p_speed_x, p_speed_y, p_speed_z, &ignored_3, &ignored_4, p_wave_data, &table_address, &extend);
	*p_wave_state = (*p_wave_state & 0xFFFF0000u) | (wave_state & 0xFFFFu);
}

/* Decrements the object's delay counter and, when it reaches one, increments the state counter and sets
   a flag on a shared object. */
void decrement_object_delay(uint32_t object)
{
	uint32_t a1 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
		a1 = unk_10615C;
		r49 = a1;
		mem_write8(a1 + 0x40u, 1u);
	}
}

/* Dispatches the boss type handler by index, spawning enemies, clearing flash flags, or setting the
   animation flip flag. */
uint32_t dispatch_boss_type_handler(uint32_t return_value, uint16_t state_index, uint32_t boss)
{
	switch ((uint32_t)(int16_t)state_index)
	{
	case 0:
		return spawn_type_minus_76(boss);
	case 4:
		clear_boss_flash_flag(boss);
		return return_value;
	case 8:
		set_animation_flip_flag(boss);
		return return_value;
	case 12:
		clear_boss_flash_flag_alt(boss);
		return return_value;
	case 16:
		empty_stub_handler();
		return return_value;
	}
	unreachable();
}

/* Loads the type 76 object data from its parts table, sets the object's position and flags, writes its
   state byte and returns the loaded count. */
uint32_t spawn_type_minus_76(uint32_t table)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	unk_10615C = table;
	data_pointer = type_minus_76_parts_ADDRESS;
	load_object_data_from_table(table, &d4, &ignored, &data_pointer);
	io_write32(table + 0x4Cu, 0x38F64u);
	io_write8(table + 6u, 4u);
	io_write8(table + 0x86u, 4u);
	io_write8(table + 0x13u, 0x22u);
	io_write8(table + 0x31u, io_read8(table + 0x31u) + 1u);
	return d4;
}

/* Clears the boss's flash flag and plays sound four when the flag at offset 0x42 is set. */
void clear_boss_flash_flag(uint32_t boss)
{
	uint8_t sound_byte = 0;

	if (io_read8(boss + 0x42u) != 0u)
	{
		io_write8(boss + 0x42u, 0u);
		io_write8(boss + 0x16u, io_read8(boss + 0x16u) & ~4u);
		io_write8(boss + 0x96u, io_read8(boss + 0x96u) & ~4u);
		sound_byte = 4u;
		queue_or_play_sound(sound_byte, 0u);
		io_write8(boss + 0x31u, io_read8(boss + 0x31u) + 1u);
	}
}

/* Sets the animation flip flag on the object when its state flags have bit 2. */
void set_animation_flip_flag(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
}

/* Clears the boss's flash flag and plays sound five when the flag at offset 0x42 is set. */
void clear_boss_flash_flag_alt(uint32_t boss)
{
	uint8_t sound_byte = 0;

	if (io_read8(boss + 0x42u) == 0u)
	{
		empty_stub_handler();
		return;
	}
	io_write8(boss + 0x42u, 0u);
	io_write8(boss + 0x16u, io_read8(boss + 0x16u) & ~4u);
	io_write8(boss + 0x96u, io_read8(boss + 0x96u) & ~4u);
	sound_byte = 5u;
	queue_or_play_sound(sound_byte, 0u);
	io_write8(boss + 0x31u, io_read8(boss + 0x31u) + 1u);
	empty_stub_handler();
}

/* Does nothing at all; it is an empty handler left in the code. */
void empty_stub_handler(void)
{
}

/* Dispatches a train command: spawns a type-83 object or resets the enemy slot table. */
uint32_t dispatch_object_spawn_command(uint32_t result, uint16_t command, uint32_t table)
{
	switch ((uint32_t)(int16_t)command)
	{
	case 0:
		return spawn_type_minus_83(table);
	case 4:
		reset_enemy_slot_table(table);
		return result;
	}
	unreachable();
}

/* Loads the type 83 object data from its parts table, sets the object's position and its four sub-object
   flags, then returns the loaded count. */
uint32_t spawn_type_minus_83(uint32_t table)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	data_pointer = type_minus_83_parts_ADDRESS;
	load_object_data_from_table(table, &d4, &ignored, &data_pointer);
	io_write32(table + 0x4Cu, 0x38F64u);
	io_write8(table + 6u, 0x40u);
	io_write8(table + 0x86u, 0x40u);
	io_write8(table + 0x106u, 0x40u);
	io_write8(table + 0x186u, 0x40u);
	io_write8(table + 0x13u, 0x2Bu);
	io_write8(table + 0x31u, io_read8(table + 0x31u) + 1u);
	return d4;
}

/* Clears the enemy slot table at the given address when the global flag is set or the object's word at
   0x50 plus 0x30 is negative. */
void reset_enemy_slot_table(uint32_t table)
{
	if (unk_1060AD != 0u || (int16_t)(io_read16(table + 0x50u) + 0x30u) < 0)
		clear_enemy_slot_table(table);
}

/* Dispatches the train stage handler by index, initializing the wave, updating sprite RAM, flashing
   palettes, and loading palette data. */
void dispatch_train_stage_handler(uint16_t state_index, uint32_t train_object, uint32_t *p_wave_state, uint32_t *p_object_count, uint32_t *p_palette_offset, uint32_t *p_palette_result, uint32_t *p_palette_address)
{
	uint32_t wave_state = *p_wave_state;

	switch ((uint32_t)(int16_t)state_index)
	{
	case 0:
		init_train_stage_wave(train_object, &wave_state, p_object_count, p_palette_offset, p_palette_result, p_palette_address);
		break;
	case 4:
		update_object_and_sprite_ram(train_object, &wave_state, p_palette_result, p_palette_address);
		break;
	case 8:
		*p_palette_result = flash_object_palette_on_timeout(*p_palette_result, train_object);
		break;
	case 12:
		update_train_flash_wave(train_object, &wave_state, p_object_count, p_palette_offset, p_palette_result, p_palette_address);
		break;
	case 16:
		load_train_palette_data(train_object, &wave_state, p_palette_offset, p_palette_result, p_palette_address);
		break;
	case 20:
		flush_sprites_and_clear_enemies(train_object, &wave_state, p_palette_result, p_palette_address);
		break;
	}
	*p_wave_state = (*p_wave_state & 0xFFFF0000u) | (wave_state & 0xFFFFu);
}

/* Initialises a train stage object with sprite and animation data, loads its palette, then spawns the
   enemy wave entries for the stage. */
void init_train_stage_wave(uint32_t train_object, uint32_t *p_wave_state, uint32_t *p_object_count, uint32_t *p_palette_offset, uint32_t *p_result, uint32_t *p_palette_address)
{
	uint32_t wave_state = *p_wave_state;
	uint32_t extend = 0;
	uint32_t data_pointer = 0, entity = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, source = 0, table_address = 0;

	unk_106158 = train_object;
	io_write8(train_object + 0xFu, 0x28u);
	io_write8(train_object + 0x72u, 2u);
	data_pointer = type_minus_98_parts_ADDRESS;
	load_object_data_from_table(train_object, p_object_count, &ignored, &data_pointer);
	io_write32(train_object + 0x4Cu, 0x37416u);
	io_write8(train_object + 6u, 0x40u);
	io_write8(train_object + 0x13u, 0x12u);
	io_write16(train_object + 0x50u, 0xB0u);
	io_write16(train_object + 0x54u, 0x60u);
	io_write16(train_object + 0x78u, 0x6Au);
	io_write16(train_object + 0x7Cu, 0x2Du);
	io_write16(train_object + 0x32u, 0x10Eu);
	source = fade_06f1a6_ADDRESS;
	decompress_palette_records(source, &wave_state, p_palette_offset, p_result, p_palette_address);
	entity = train_object;
	table_address = child_script_026fe2_ADDRESS;
	spawn_wave_from_entity(entity, &ignored_2, &wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address, &extend);
	entity = train_object;
	table_address = 0x26FEAu;
	spawn_wave_from_entity(entity, &ignored_2, &wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address, &extend);
	entity = train_object;
	table_address = 0x26FF2u;
	spawn_wave_from_entity(entity, &ignored_2, &wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address, &extend);
	entity = train_object;
	table_address = 0x26FFAu;
	spawn_wave_from_entity(entity, &ignored_2, &wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address, &extend);
	entity = train_object;
	table_address = 0x27002u;
	spawn_wave_from_entity(entity, &ignored_2, &wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address, &extend);
	entity = train_object;
	table_address = 0x2700Au;
	spawn_wave_from_entity(entity, &ignored_2, &wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address, &extend);
	entity = train_object;
	table_address = 0x27012u;
	spawn_wave_from_entity(entity, &ignored_2, &wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address, &extend);
	entity = train_object;
	table_address = 0x2701Au;
	spawn_wave_from_entity(entity, &ignored_2, &wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address, &extend);
	entity = train_object;
	table_address = 0x27022u;
	spawn_wave_from_entity(entity, &ignored_2, &wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address, &extend);
	entity = train_object;
	table_address = 0x2702Au;
	spawn_wave_from_entity(entity, &ignored_2, &wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address, &extend);
	entity = train_object;
	table_address = 0x27032u;
	spawn_wave_from_entity(entity, &ignored_2, &wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address, &extend);
	entity = train_object;
	table_address = 0x2703Au;
	spawn_wave_from_entity(entity, &ignored_2, &wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address, &extend);
	entity = train_object;
	table_address = 0x27042u;
	spawn_wave_from_entity(entity, &ignored_2, &wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address, &extend);
	entity = train_object;
	table_address = 0x2704Au;
	spawn_wave_from_entity(entity, &ignored_2, &wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address, &extend);
	entity = train_object;
	table_address = 0x27052u;
	spawn_wave_from_entity(entity, &ignored_2, &wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, p_palette_address, &table_address, &extend);
	io_write8(train_object + 0x31u, io_read8(train_object + 0x31u) + 1u);
	*p_wave_state = (*p_wave_state & 0xFFFF0000u) | (wave_state & 0xFFFFu);
}

/* Counts down the object's timer and Y position, then flushes pending sprite RAM words; if the buffer is
   done it increments the object's layer priority. */
void update_object_and_sprite_ram(uint32_t object, uint32_t *p_count, uint32_t *p_packed_nybbles, uint32_t *p_next_write_ptr)
{
	uint32_t count = *p_count;
	uint32_t packed_nybbles = *p_packed_nybbles;
	uint32_t carry = 0;

	flash_object_palette_frames(object);
	io_write16(object + 0x32u, io_read16(object + 0x32u) - 1u);
	update_sprite_ram_words(&count, &packed_nybbles, p_next_write_ptr, &carry);
	if (carry)
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
	*p_packed_nybbles = (*p_packed_nybbles & 0xFFFF0000u) | (packed_nybbles & 0xFFFFu);
}

/* Counts down the object's timer and Y position; when the timer expires it triggers the palette flash,
   increments the layer priority, and sets layer priorities. */
uint32_t flash_object_palette_on_timeout(uint32_t colour, uint32_t object)
{
	uint32_t carry = 0;
	uint16_t t1 = 0;

	flash_object_palette_frames(object);
	t1 = io_read16(object + 0x32u);
	io_write16(object + 0x32u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x40u, 1u);
		io_write8(object + 0x33u, 0u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
		io_write8(PRIORITY_5C0713, 0x3Cu);
		io_write8(PRIORITY_5C0715, 0x36u);
		flash_palette_colour(object, &colour, &carry);
	}
	return colour;
}

/* Counts down the object's timer byte; when it reaches one it decrements the state counter, sets the
   animation flip flag, and resets the timer to two. */
void flash_object_palette_frames(uint32_t object)
{
	uint8_t t1 = 0;

	if (io_read8(object + 0xFu) != 0x20u)
	{
		t1 = io_read8(object + 0x72u);
		io_write8(object + 0x72u, t1 - 1u);
		if (t1 == 1u)
		{
			io_write8(object + 0xFu, io_read8(object + 0xFu) - 1u);
			io_write8(object + 0x16u, io_read8(object + 0x16u) | 1u);
			io_write8(object + 0x72u, 2u);
		}
	}
}

/* Counts down the object's byte timer; when it reaches zero it triggers the palette flash, otherwise
   keeps the carry flag set for the next call. */
void flash_object_byte_timer(uint32_t object, uint32_t *p_colour, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x32u);
	carry = t1 == 0u;
	io_write8(object + 0x32u, t1 - 1u);
	if (t1 != 1u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	else
		flash_palette_colour(object, p_colour, &carry);
	*p_carry = carry;
}

/* Fills 32 palette entries at a fixed offset with the colour from a lookup table, cycling through four
   colours per frame, and sets the layer priority and background colour on the last one. */
void flash_palette_colour(uint32_t object, uint32_t *p_colour, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint16_t count = 0;
	uint32_t a1 = 0, a4 = 0, colour = 0;
	uint16_t t1 = 0;

	a1 = data_02711c_ADDRESS;
	colour = data_02711c[io_read8(object + 0x33u)];
	a4 = PALETTE_RAM + 0xC00u;
	count = 0x1Fu;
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
	io_write8(object + 0x33u, io_read8(object + 0x33u) + 1u);
	if (io_read8(object + 0x33u) == 4u)
	{
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x3Fu);
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
		r49 = a1;
		r82 = colour;
		r84 = colour;
	}
	else
	{
		carry = 0u;
		io_write8(object + 0x32u, 2u);
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		r49 = a1;
		r82 = colour;
		r84 = colour;
	}
	*p_colour = colour;
	*p_carry = carry;
}

/* Counts down the train object's flash timer and, when it expires, clears the flash bit, spawns the next
   batch of wave entries, and advances the stage counter. */
void update_train_flash_wave(uint32_t train_object, uint32_t *p_wave_state, uint32_t *p_object_count, uint32_t *p_palette_offset, uint32_t *p_result, uint32_t *p_palette_address)
{
	uint32_t wave_state = *p_wave_state;
	uint32_t carry = 0, extend = 0;
	uint32_t entity = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, table_address = 0;

	flash_object_byte_timer(train_object, p_result, &carry);
	if (carry == 0u)
	{
		io_write8(train_object + 0x16u, io_read8(train_object + 0x16u) & ~4u);
		entity = train_object;
		table_address = child_script_02724c_ADDRESS;
		spawn_wave_from_entity(entity, &ignored, &wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
		entity = train_object;
		table_address = 0x27254u;
		spawn_wave_from_entity(entity, &ignored, &wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
		entity = train_object;
		table_address = 0x2725Cu;
		spawn_wave_from_entity(entity, &ignored, &wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
		entity = train_object;
		table_address = 0x27264u;
		spawn_wave_from_entity(entity, &ignored, &wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
		entity = train_object;
		table_address = 0x2726Cu;
		spawn_wave_from_entity(entity, &ignored, &wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
		entity = train_object;
		table_address = 0x27274u;
		spawn_wave_from_entity(entity, &ignored, &wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
		entity = train_object;
		table_address = 0x2727Cu;
		spawn_wave_from_entity(entity, &ignored, &wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
		entity = train_object;
		table_address = 0x27284u;
		spawn_wave_from_entity(entity, &ignored, &wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
		entity = train_object;
		table_address = 0x2728Cu;
		spawn_wave_from_entity(entity, &ignored, &wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
		entity = train_object;
		table_address = 0x27294u;
		spawn_wave_from_entity(entity, &ignored, &wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
		entity = train_object;
		table_address = 0x2729Cu;
		spawn_wave_from_entity(entity, &ignored, &wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
		entity = train_object;
		table_address = 0x272A4u;
		spawn_wave_from_entity(entity, &ignored, &wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
		entity = train_object;
		table_address = 0x272ACu;
		spawn_wave_from_entity(entity, &ignored, &wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
		entity = train_object;
		table_address = 0x272B4u;
		spawn_wave_from_entity(entity, &ignored, &wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
		entity = train_object;
		table_address = 0x272BCu;
		spawn_wave_from_entity(entity, &ignored, &wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
		entity = train_object;
		table_address = 0x272C4u;
		spawn_wave_from_entity(entity, &ignored, &wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
		entity = train_object;
		table_address = 0x272CCu;
		spawn_wave_from_entity(entity, &ignored, &wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
		entity = train_object;
		table_address = 0x272D4u;
		spawn_wave_from_entity(entity, &ignored, &wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
		entity = train_object;
		table_address = 0x272DCu;
		spawn_wave_from_entity(entity, &ignored, &wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, p_palette_address, &table_address, &extend);
		io_write16(train_object + 0x32u, 0x90u);
		io_write8(train_object + 0x31u, io_read8(train_object + 0x31u) + 1u);
	}
	*p_wave_state = (*p_wave_state & 0xFFFF0000u) | (wave_state & 0xFFFFu);
}

/* Decrements the train car's countdown and when it reaches one, decompresses palette records and
   increments the timer. */
void load_train_palette_data(uint32_t train_car, uint32_t *p_count, uint32_t *p_palette_offset, uint32_t *p_result, uint32_t *p_palette_ram_address)
{
	uint32_t count = *p_count;
	uint32_t palette_offset = *p_palette_offset;
	uint16_t result = (uint16_t)*p_result;
	uint32_t d6 = 0, source = 0;
	uint16_t t1 = 0;

	t1 = io_read16(train_car + 0x32u);
	io_write16(train_car + 0x32u, t1 - 1u);
	if (t1 != 1u)
		return;
	source = fade_06f1c2_ADDRESS;
	decompress_palette_records(source, &count, &palette_offset, &d6, p_palette_ram_address);
	io_write8(train_car + 0x31u, io_read8(train_car + 0x31u) + 1u);
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
	*p_palette_offset = (*p_palette_offset & 0xFFFF0000u) | (palette_offset & 0xFFFFu);
	*p_result = (*p_result & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Flushes pending sprite RAM words; when the buffer is fully written it clears the enemy slot table at
   the given base address. */
void flush_sprites_and_clear_enemies(uint32_t table_base, uint32_t *p_packed_count, uint32_t *p_packed_nybbles, uint32_t *p_next_write_ptr)
{
	uint32_t packed_count = *p_packed_count;
	uint32_t packed_nybbles = *p_packed_nybbles;
	uint32_t carry = 0;

	update_sprite_ram_words(&packed_count, &packed_nybbles, p_next_write_ptr, &carry);
	if (carry)
		clear_enemy_slot_table(table_base);
	*p_packed_count = (*p_packed_count & 0xFFFF0000u) | (packed_count & 0xFFFFu);
	*p_packed_nybbles = (*p_packed_nybbles & 0xFFFF0000u) | (packed_nybbles & 0xFFFFu);
}

/* Runs the train part's state machine, dispatching to init, tick, or group setup based on the state. */
void run_train_part_state(uint16_t state, uint32_t train_object, uint32_t *p_object_count, uint32_t *p_spacing, uint32_t *p_offset)
{
	uint32_t spacing = *p_spacing;
	uint32_t offset = *p_offset;

	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		init_train_part_object(train_object, p_object_count, &spacing, &offset);
		break;
	case 4:
		tick_object_and_clear_if_flagged(train_object);
		break;
	case 8:
		setup_train_car_group(train_object, &spacing, &offset);
		break;
	}
	*p_spacing = (*p_spacing & 0xFFFF0000u) | (spacing & 0xFFFFu);
	*p_offset = (*p_offset & 0xFFFF0000u) | (offset & 0xFFFFu);
}

/* Loads part record data into a train object, sets its sprite and animation properties, advances the
   stage counter, and randomises the spacing between train car groups. */
void init_train_part_object(uint32_t train_object, uint32_t *p_object_count, uint32_t *p_spacing, uint32_t *p_offset)
{
	uint32_t d5 = 0, d6 = 0, data_pointer = 0, ignored = 0;

	data_pointer = part_records_027360_ADDRESS;
	load_object_data_from_table(train_object, p_object_count, &ignored, &data_pointer);
	io_write32(train_object + 0x4Cu, 0x37416u);
	io_write8(train_object + 6u, 0x40u);
	io_write8(train_object + 0x13u, 0x13u);
	io_write16(train_object + 0x78u, 0xFFC0u);
	io_write8(train_object + 0x31u, io_read8(train_object + 0x31u) + 1u);
	randomise_train_group_spacing(train_object, &d5, &d6);
	*p_spacing = (*p_spacing & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_offset = (*p_offset & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Randomises the spacing between train car groups and stores the result on the train car. */
void randomise_train_group_spacing(uint32_t train_car, uint32_t *p_spacing, uint32_t *p_offset)
{
	uint16_t d6 = 0;
	uint32_t d7 = 0, spacing = 0;

	r82 = 0x30u;
	d7 = 0x58u;
	d6 = 0x30u;
	randomise_group_spacing(d6, &spacing, &d7);
	io_write8(train_car + 0x74u, d7);
	*p_spacing = (*p_spacing & 0xFFFF0000u) | (spacing & 0xFFFFu);
	*p_offset = (*p_offset & 0xFFFF0000u) | d6;
}
