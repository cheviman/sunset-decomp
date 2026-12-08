/**
 *    Name:        objects/scenery.c
 *    Description: the scenery that moves or breaks: platforms, barrels, doors and the like
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Spawns enemy type 46 when the value is 0, or updates its phase when the value is 4. */
uint32_t spawn_or_update_type_46(uint32_t result, uint16_t switch_value, uint32_t object)
{
	switch ((uint32_t)(int16_t)switch_value)
	{
	case 0:
		return spawn_enemy_type_46(object);
	case 4:
		update_enemy_type_46_phase(object);
		return result;
	}
	unreachable();
}

/* Spawns enemy type 46 with a downward movement vector and sets its phase counter to 2. */
uint32_t spawn_enemy_type_46(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x38F64u);
	io_write8(object + 0x13u, 0x2Eu);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0xFu, 0x20u);
	data_pointer = type_minus_86_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write16(object + 0x78u, 0xFE00u);
	io_write16(object + 0x7Cu, 0x600u);
	io_write16(object + 0x7Eu, 0xFFC0u);
	io_write8(object + 0x32u, 2u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Steps enemy type 46's phase counter and advances its animation frame when the phase expires, then
   clamps its vertical position. */
void update_enemy_type_46_phase(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x32u);
	io_write8(object + 0x32u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0xFu, io_read8(object + 0xFu) + 1u);
		io_write8(object + 0x32u, 2u);
	}
	clamp_object_y_position(object);
}

/* Spawns enemy type 47 when the value is 0, or updates the shared phase counter when the value is 4. */
uint32_t spawn_or_update_type_47(uint32_t result, uint16_t switch_value, uint32_t object)
{
	switch ((uint32_t)(int16_t)switch_value)
	{
	case 4:
		update_enemy_type_46_phase(object);
		return result;
	case 0:
		return spawn_enemy_type_47(object);
	}
	unreachable();
}

/* Spawns enemy type 47 with a leftward movement vector and sets its phase counter to 2. */
uint32_t spawn_enemy_type_47(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x38F64u);
	io_write8(object + 0x13u, 0x2Fu);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0xFu, 0x20u);
	data_pointer = type_minus_87_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write16(object + 0x78u, 0x200u);
	io_write16(object + 0x7Cu, 0x500u);
	io_write16(object + 0x7Eu, 0xFFC0u);
	io_write8(object + 0x32u, 2u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Spawns enemy type 48 when the value is 0, or updates the shared phase counter when the value is 4. */
uint32_t spawn_or_update_type_48(uint32_t result, uint16_t switch_value, uint32_t object)
{
	switch ((uint32_t)(int16_t)switch_value)
	{
	case 4:
		update_enemy_type_46_phase(object);
		return result;
	case 0:
		return spawn_enemy_type_48(object);
	}
	unreachable();
}

/* Spawns enemy type 48 with a rightward movement vector and sets its phase counter to 2. */
uint32_t spawn_enemy_type_48(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x38F64u);
	io_write8(object + 0x13u, 0x30u);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0xFu, 0x20u);
	data_pointer = type_minus_88_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write16(object + 0x78u, 0xFF00u);
	io_write16(object + 0x7Cu, 0x600u);
	io_write16(object + 0x7Eu, 0xFFC0u);
	io_write8(object + 0x32u, 2u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Spawns a type-minus-89 object when the value is 0, or updates the shared phase counter when the value
   is 4. */
uint32_t spawn_or_update_type_minus_89(uint32_t result, uint16_t switch_value, uint32_t object)
{
	switch ((uint32_t)(int16_t)switch_value)
	{
	case 4:
		update_enemy_type_46_phase(object);
		return result;
	case 0:
		return spawn_type_minus_89(object);
	}
	unreachable();
}

/* Spawns a type-minus-89 object by loading its parts from a table, setting its position and scroll
   values, and incrementing the object count. */
uint32_t spawn_type_minus_89(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x38F64u);
	io_write8(object + 0x13u, 0x31u);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0xFu, 0x20u);
	data_pointer = type_minus_89_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write16(object + 0x78u, 0x300u);
	io_write16(object + 0x7Cu, 0x400u);
	io_write16(object + 0x7Eu, 0xFFC0u);
	io_write8(object + 0x32u, 2u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Spawns a type-minus-90 object when the value is 0, or updates the shared phase counter when the value
   is 4. */
uint32_t spawn_or_update_type_minus_90(uint32_t result, uint16_t switch_value, uint32_t object)
{
	switch ((uint32_t)(int16_t)switch_value)
	{
	case 4:
		update_enemy_type_46_phase(object);
		return result;
	case 0:
		return spawn_type_minus_90(object);
	}
	unreachable();
}

/* Spawns a type-minus-90 object by loading its parts from a table, setting its position and scroll
   values, and incrementing the object count. */
uint32_t spawn_type_minus_90(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x38F64u);
	io_write8(object + 0x13u, 0x32u);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0xFu, 0x20u);
	data_pointer = type_minus_90_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write16(object + 0x78u, 0xFD00u);
	io_write16(object + 0x7Cu, 0x500u);
	io_write16(object + 0x7Eu, 0xFFC0u);
	io_write8(object + 0x32u, 2u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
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

/* Spawns a type 38 object or updates a moving scenery object depending on the spawn type. */
void spawn_or_update_object(uint16_t spawn_type, uint32_t object, uint32_t *p_spawned_result, uint32_t *p_scenery_state)
{
	switch ((uint32_t)(int16_t)spawn_type)
	{
	case 0:
		*p_spawned_result = spawn_type_38_object(object);
		break;
	case 4:
		*p_scenery_state = update_moving_scenery(*p_scenery_state, object);
		break;
	}
}

/* Loads type 38 parts from the ROM table into the object, sets its type to 0x80, configures direction
   based on game flags, and sets a position value. */
uint32_t spawn_type_38_object(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x42F2Au);
	data_pointer = type_38_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 0x80u);
	if ((unk_106009 & 1u) != 0u)
		io_write8(object + 0x13u, 1u);
	if (unk_1040F8 == 0u)
	{
		io_write8(object + 0x13u, 2u);
		if ((unk_106009 & 2u) != 0u)
			io_write8(object + 0x13u, 0u);
	}
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 0x32u, 0x1A0u);
	return d4;
}

/* Updates a moving scenery object, stepping its position along a scale table while it is active and not
   paused, and stopping when the object or its sub-timer expires. */
uint32_t update_moving_scenery(uint32_t return_value, uint32_t scenery)
{
	uint16_t d7 = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0;

	if (unk_104007 != 0u || unk_10432B != 0u || unk_1060AD != 0u || unk_104318 != 0u)
	{
		io_write16(scenery + 2u, 0u);
		return return_value;
	}
	t1 = io_read16(scenery + 0x32u);
	io_write16(scenery + 0x32u, t1 - 1u);
	if (t1 <= 1u)
	{
		io_write16(scenery + 2u, 0u);
		return return_value;
	}
	t2 = io_read8(scenery + 0x34u);
	io_write8(scenery + 0x34u, t2 - 1u);
	if (t2 <= 1u)
	{
		r84 = 0u;
		return_value = io_read8(scenery + 0x35u);
		r82 = return_value;
		d7 = scale_table[mem_read8(scale_step_table_04133c[io_read8(scenery + 0x30u)] + return_value)];
		io_write16(scenery + 0x10u, d7);
		io_write16(scenery + 0x14u, d7);
		io_write8(scenery + 0x35u, io_read8(scenery + 0x35u) + 1u);
		io_write8(scenery + 0x35u, io_read8(scenery + 0x35u) & 0x1Fu);
		io_write8(scenery + 0x34u, 1u);
	}
	return return_value;
}

/* On command 0 spawns the type 38 object as active; on command 4 it updates the moving scenery. */
void spawn_or_update_type_38(uint16_t command, uint32_t object, uint32_t *p_return_value, uint32_t *p_scenery_state)
{
	switch ((uint32_t)(int16_t)command)
	{
	case 4:
		*p_scenery_state = update_moving_scenery(*p_scenery_state, object);
		break;
	case 0:
		*p_return_value = spawn_type_38_active(object);
		break;
	}
}

/* Marks the object as active by setting its flag byte to 1 and spawns it as a type 38 object. */
uint32_t spawn_type_38_active(uint32_t object)
{
	io_write8(object + 0x30u, 1u);
	return spawn_type_38_object(object);
}

/* On command 0 sets up the type 38 object; on command 4 it updates the moving scenery. */
void setup_or_update_type_38(uint16_t command, uint32_t object, uint32_t *p_return_value, uint32_t *p_scenery_state)
{
	switch ((uint32_t)(int16_t)command)
	{
	case 4:
		*p_scenery_state = update_moving_scenery(*p_scenery_state, object);
		break;
	case 0:
		*p_return_value = setup_type_38_object(object);
		break;
	}
}

/* Sets the object's state byte to 2 and then configures it as a type 38 object. */
uint32_t setup_type_38_object(uint32_t object)
{
	io_write8(object + 0x30u, 2u);
	return spawn_type_38_object(object);
}

/* Dispatches a type 43 object's action by code, calling init, advance, aim or toggle, and merges the
   resulting direction and speed into the outputs. */
void dispatch_type_43_action(uint16_t action_code, uint32_t object, uint32_t *p_direction, uint32_t *p_count, uint32_t *p_speed, uint32_t *p_aim_result)
{
	uint32_t direction = *p_direction;
	uint32_t speed = *p_speed;

	switch ((uint32_t)(int16_t)action_code)
	{
	case 0:
		init_type_43_object(object, p_count, &speed, p_aim_result);
		break;
	case 4:
		advance_scenery_direction(object);
		break;
	case 8:
		advance_scenery_phase(object);
		break;
	case 12:
		aim_turret_at_target(object, &direction, &speed, p_aim_result);
		break;
	case 16:
		aim_type_43_at_self(object, &direction, &speed, p_aim_result);
		break;
	}
	*p_direction = (*p_direction & 0xFFFFFF00u) | (direction & 0xFFu);
	*p_speed = (*p_speed & 0xFFFF0000u) | (speed & 0xFFFFu);
}

/* Loads object data from the type 43 parts table and initialises the object's speed, direction, and
   animation fields. */
void init_type_43_object(uint32_t object, uint32_t *p_count, uint32_t *p_direction, uint32_t *p_speed)
{
	uint32_t d5 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write32(object + 0x4Cu, 0x42F9Au);
	data_pointer = type_43_parts_ADDRESS;
	load_object_data_from_table(object, p_count, &ignored, &data_pointer);
	io_write8(object + 6u, 0x80u);
	io_write8(object + 0x32u, 0u);
	io_write8(object + 0x34u, unk_104170);
	io_write8(object + 0x30u, 0x30u);
	io_write8(object + 0x29u, 4u);
	io_write16(object + 0x76u, 0x340u);
	io_write8(object + 0x26u, 0x60u);
	set_sprite_direction_from_speed(object, &d5, p_speed);
	*p_direction = (*p_direction & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

/* Decrements the scenery's direction counter and increments the sub-object index when the direction
   reaches one. */
void advance_scenery_direction(uint32_t scenery)
{
	uint8_t t1 = 0;

	t1 = io_read8(scenery + 0x30u);
	io_write8(scenery + 0x30u, t1 - 1u);
	if (t1 == 1u)
		io_write8(scenery + 0x31u, io_read8(scenery + 0x31u) + 1u);
}

/* Advances the scenery through its animation phases by checking a bitmask for the current phase, setting
   the facing direction and advancing to the next phase or stopping at the end. */
void advance_scenery_phase(uint32_t scenery)
{
	uint8_t d7 = 0;

	do
	{
		d7 = io_read8(scenery + 0x32u);
		if (d7 >= 4u)
		{
			io_write8(scenery + 0x27u, 0x20u);
			io_write8(scenery + 0x31u, 4u);
			return;
		}
		io_write8(scenery + 0x32u, io_read8(scenery + 0x32u) + 1u);
	} while ((io_read8(scenery + 0x34u) & shl32(1u, (int)(d7 & 7u))) == 0u);
	io_write8(scenery + 0x12u, d7 + 1u);
	io_write8(scenery + 0x31u, io_read8(scenery + 0x31u) + 1u);
}

/* Looks up the turret's target table and, when the target is active, aims the turret at it and computes
   the direction and speed toward the player. */
void aim_turret_at_target(uint32_t turret, uint32_t *p_direction, uint32_t *p_speed, uint32_t *p_return_value)
{
	uint8_t direction = (uint8_t)*p_direction;
	uint16_t speed = (uint16_t)*p_speed;
	uint32_t zero = 0;
	uint32_t a4 = 0, d3 = 0, d5 = 0, ignored = 0, lookup_result = 0;

	a4 = turret;
	lookup_sprite_table(a4, &ignored, &lookup_result, &zero);
	if (unk_104162 != 0u || (mem_read8(lookup_result + 2u) & 1u) == 0u)
	{
		io_write8(turret + 0x31u, io_read8(turret + 0x31u) - 1u);
		return;
	}
	aim_turret_at_object(turret, a4, lookup_result);
	aim_type_43_at_player(turret, a4, &d3, &d5, p_return_value);
	*p_direction = (*p_direction & 0xFFFFFF00u) | (d3 & 0xFFu);
	*p_speed = (*p_speed & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

/* Reads the target's facing and speed, clamps the angle, sets the direction vector, and stores the
   resulting direction and speed. */
void aim_type_43_at_player(uint32_t object, uint32_t target, uint32_t *p_direction, uint32_t *p_speed, uint32_t *p_return_value)
{
	uint8_t direction_2 = 0, target_2 = 0;
	uint16_t d5 = 0;
	uint32_t d0 = 0, d3 = 0;

	d0 = io_read8(target + 0x26u);
	target_2 = io_read8(target + 0x27u);
	r70 = (r70 & ~0xFFu) | io_read8(target + 0x29u);
	clamp_sprite_position_zero_range(target_2, &d0, &d3);
	io_write8(target + 0x26u, d0);
	io_write8(object + 0x16u, io_read8(object + 0x16u) | 1u);
	direction_2 = io_read8(target + 0x26u);
	d5 = io_read16(target + 0x76u);
	r79 = d5;
	*p_return_value = set_sprite_direction_vector(direction_2, d5, target);
	*p_direction = (*p_direction & 0xFFFFFF00u) | (d3 & 0xFFu);
	*p_speed = (*p_speed & 0xFFFF0000u) | d5;
}

/* Aims the object at itself using aim type 43, checks its group bounds, and merges the resulting
   direction and speed bytes into the outputs. */
void aim_type_43_at_self(uint32_t object, uint32_t *p_direction, uint32_t *p_speed, uint32_t *p_aim_result)
{
	uint32_t bounds = 0, d3 = 0, d5 = 0, target = 0;

	target = object;
	aim_type_43_at_player(object, target, &d3, &d5, p_aim_result);
	bounds = box_014486_ADDRESS;
	check_group_bounds(object, bounds);
	*p_direction = (*p_direction & 0xFFFFFF00u) | (d3 & 0xFFu);
	*p_speed = (*p_speed & 0xFFFF0000u) | (d5 & 0xFFFFu);
}
