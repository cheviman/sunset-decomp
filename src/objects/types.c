/**
 *    Name:        objects/types.c
 *    Description: the objects' kinds and their handlers
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Dispatches the horse rider's state handler from the state table, passing through the sound number or
   returning the result of initialization or phase advance. */
uint32_t dispatch_horse_rider_state(uint32_t sound_number, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_007a72, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case empty_object_handler_ADDRESS:
		empty_object_handler();
		return sound_number;
	case init_horse_rider_object_ADDRESS:
		return init_horse_rider_object(object);
	case advance_horse_rider_phase_ADDRESS:
		return advance_horse_rider_phase(sound_number, object);
	case start_horse_rider_walk_ADDRESS:
		start_horse_rider_walk(object);
		return sound_number;
	case stop_horse_rider_walk_ADDRESS:
		stop_horse_rider_walk(object);
		return sound_number;
	case start_footstep_sequence_ADDRESS:
		start_footstep_sequence(object);
		return sound_number;
	case clear_horse_rider_motion_ADDRESS:
		clear_horse_rider_motion(object);
		return sound_number;
	}
	unreachable();
}

/* Empty handler that is called for this object but performs no action and leaves it unchanged. */
void empty_object_handler(void)
{
}

/* Initializes a horse rider object: sets its animation table, clears its flags, loads sprite and frame
   data from tables and enables the facing bit. */
uint32_t init_horse_rider_object(uint32_t object)
{
	uint8_t d7 = 0;
	uint16_t d7_2 = 0;
	uint32_t d4 = 0;

	io_write32(object + 0x4Cu, animation_table_008144_ADDRESS + 0x4u);
	io_write8(object + 0x13u, 0u);
	io_write8(object + 0x16u, 0u);
	d4 = io_read8(object + 0x27u);
	d7 = data_007b42[d4];
	io_write8(object + 0x6Cu, d7);
	io_write8(object + 0xECu, d7);
	d4 = io_read8(object + 0x26u);
	d7 = data_007b46[d4];
	io_write8(object + 0x6Cu, io_read8(object + 0x6Cu) | d7);
	io_write8(object + 0xECu, io_read8(object + 0xECu) | d7);
	io_write8(object + 6u, data_007b4e[d4]);
	io_write8(object + 0x86u, data_007b4e[d4]);
	d7_2 = data_007b56[d4];
	io_write16(object + 0x22u, d7_2);
	io_write8(object + 0xFu, data_007b5e[d7_2]);
	io_write8(object + 0x8Fu, data_007b5e[d7_2]);
	d4 = (uint16_t)(d4 << 1);
	io_write16(object + 0x7Cu, data_007b64[d4 / 2u]);
	io_write8(object + 0x30u, 0x10u);
	d4 = (uint16_t)(d4 << 1);
	io_write16(object + 0x50u, data_007b74[d4 / 2u]);
	io_write16(object + 0x54u, rom_007B76[d4 / 2u]);
	io_write8(object + 2u, io_read8(object + 2u) | 0x80u);
	io_write8(object + 0x82u, io_read8(object + 0x82u) | 0x80u);
	io_write8(object + 0x32u, 0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	r76 = d4;
	return d4;
}

/* Decrements the horse rider's phase timer; when it expires, increments the phase counter, selects the
   next phase duration from a table, and sets the animation trigger flag when the phase reaches 4. */
uint32_t advance_horse_rider_phase(uint32_t default_result, uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x30u);
	io_write8(object + 0x30u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write16(object + 0x7Cu, 0u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
		default_result = io_read8(object + 0x27u);
		if (unk_10400B == 1u)
			default_result = 3u;
		io_write8(object + 0x30u, data_007bd4[default_result]);
		r76 = default_result;
		return default_result;
	}
	if (io_read8(object + 0x30u) == 4u)
		io_write8(object + 0x32u, 1u);
	return default_result;
}

/* Decrements the horse rider's timer and when it expires, increments the phase counter, clears the
   facing bit, sets a negative horizontal speed from a table, and resets the phase timer. */
void start_horse_rider_walk(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x30u);
	io_write8(object + 0x30u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		io_write16(object + 0x7Cu, 0u - data_007b64[io_read8(object + 0x26u)]);
		io_write8(object + 0x30u, 0x10u);
	}
}

/* Decrements the horse rider's timer; when it expires, clears the facing direction bit, resets the phase
   counter and horizontal speed, and clears the animation trigger flag. */
void stop_horse_rider_walk(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x30u);
	io_write8(object + 0x30u, t1 - 1u);
	if (t1 != 1u)
	{
		if (io_read8(object + 0x30u) == 4u)
			io_write8(object + 0x32u, 0u);
		return;
	}
	io_write8(object + 2u, io_read8(object + 2u) & 0x7Fu);
	io_write8(object + 0x82u, io_read8(object + 0x82u) & 0x7Fu);
	io_write16(object + 0x7Cu, 0u);
	io_write8(object + 0x31u, 0u);
	io_write16(object + 0x4Eu, 0u);
	io_write16(object + 0x4Cu, 0u);
}

/* Resets the object's footstep timer, clears its animation frame, and plays the footstep start sound. */
void start_footstep_sequence(uint32_t object)
{
	uint8_t sound_byte = 0;

	io_write8(object + 0x13u, 1u);
	io_write8(object + 0x16u, 0x40u);
	io_write16(object + 0x7Cu, 0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
	io_write8(object + 0x30u, 0x10u);
	io_write8(object + 0x32u, 0u);
	sound_byte = 0x6Fu;
	queue_or_play_sound(sound_byte, 0u);
}

/* Decrements the horse rider's timer and when it expires, clears the facing direction bit, resets the
   phase counter and horizontal speed, without touching the animation trigger. */
void clear_horse_rider_motion(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x30u);
	io_write8(object + 0x30u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 2u, io_read8(object + 2u) & 0x7Fu);
		io_write8(object + 0x82u, io_read8(object + 0x82u) & 0x7Fu);
		io_write8(object + 0x31u, 0u);
		io_write16(object + 0x4Eu, 0u);
		io_write16(object + 0x4Cu, 0u);
	}
}

/* Resets the object's motion state by clearing its movement counters and setting its animation frame. */
void reset_object_motion(uint32_t object)
{
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x75u, 0u);
	io_write8(object + 0x13u, 1u);
	io_write8(object + 0x16u, 0u);
}

/* Dispatches on the object's child state at offset 0x75 to clear its state, check a window advance, or
   trigger a wave spawn. */
void process_object_child_state(uint32_t object, uint32_t *p_spawn_result, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data_out)
{
	uint32_t y_position = *p_y_position;

	switch ((uint32_t)(int8_t)io_read8(object + 0x75u))
	{
	case 2:
		clear_player_state_on_flag(object);
		break;
	case 0:
		*p_speed_z = check_group_window_advance(*p_speed_z, object);
		break;
	case 1:
		trigger_wave_spawn(object, p_spawn_result, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data_out);
		break;
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Checks whether the group object's position falls inside a window region and, if so, sets its state and
   increments a counter. */
uint32_t check_group_window_advance(uint32_t x_position, uint32_t group_object)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;

	check_group_in_window(group_object, &x_position, &ignored, &carry);
	if (carry == 0u)
		return x_position;
	io_write8(group_object + 0x13u, 0x1Au);
	io_write8(group_object + 0x16u, 0u);
	io_write8(group_object + 0x75u, io_read8(group_object + 0x75u) + 1u);
	return x_position;
}

/* When the spawn flag is set, initialises the wave enemies and clears the spawn flag on the wave object
   and its sub-objects, then increments the wave counter. */
void trigger_wave_spawn(uint32_t wave_object, uint32_t *p_spawn_result, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data_out)
{
	uint32_t y_position = *p_y_position;

	if ((io_read8(wave_object + 0x16u) & 4u) == 0u)
		return;
	initialise_wave_enemies(wave_object, p_spawn_result, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data_out);
	io_write8(wave_object + 0x42u, 0u);
	io_write8(wave_object + 0x16u, io_read8(wave_object + 0x16u) & ~4u);
	io_write8(wave_object + 0x96u, io_read8(wave_object + 0x96u) & ~4u);
	io_write8(wave_object + 0x116u, io_read8(wave_object + 0x116u) & ~4u);
	io_write8(wave_object + 0x75u, io_read8(wave_object + 0x75u) + 1u);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Unless the rider transitions to state 32, updates the map direction and then checks for a ledge to
   flip or updates the position based on the rider's state. */
void rider_walk_direction_check(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t updated_x_position = *p_updated_x_position;
	uint16_t y_position = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, &ignored);
		switch ((uint32_t)(int8_t)io_read8(rider + 0x73u))
		{
		case 0:
			check_ledge_and_flip((uint8_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
			break;
		case 1:
			rider_collision_update_position((uint8_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
			break;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks for a ledge ahead of the object, flips its facing direction when no ledge is found, advances
   its state timer, and updates its sub-pixel position. */
void check_ledge_and_flip(uint8_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_y, uint32_t *p_subpixel_pointer)
{
	uint32_t updated_y = *p_updated_y;
	uint32_t carry = 0;
	uint32_t ignored = 0;

	check_ledge_ahead(x_position, tile_number, object, p_collision_tile, p_y_distance, &updated_y, &ignored, &carry);
	if (carry == 0u)
		io_write8(object + 0x2Bu, io_read8(object + 0x2Bu) ^ 1u);
	set_object_state_and_advance_timer(object);
	*p_subpixel_pointer = update_object_subpixel_position(object);
	*p_updated_y = (*p_updated_y & 0xFFFF0000u) | (updated_y & 0xFFFFu);
}

/* Checks for a collision at the rider's position, then updates the object's sub-pixel position. */
void rider_collision_update_position(uint8_t tile_number, uint32_t speed, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_subpixel_position)
{
	uint32_t d6 = 0, ignored = 0;

	check_collision_apply_state(tile_number, speed, object, p_collision_tile, p_y_distance, &d6, &ignored);
	*p_subpixel_position = update_object_subpixel_position(object);
	*p_target_slot = (*p_target_slot & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Reads the object's sub-pixel position pointer, adds the 16-bit velocity deltas to the 32-bit position
   fields, and returns the pointer. */
uint32_t update_object_subpixel_position(uint32_t object)
{
	uint32_t a5 = 0;
	uint32_t t1 = 0, t2 = 0;

	a5 = io_read32(object + 0xC0u);
	t1 = io_read32(object + 0x50u) + ((uint32_t)(int16_t)mem_read16(a5 + 0x40u) << 8);
	io_write16(object + 0x52u, t1);
	io_write16(object + 0x50u, t1 >> 16);
	t2 = io_read32(object + 0x54u) + ((uint32_t)(int16_t)mem_read16(a5 + 0x42u) << 8);
	io_write16(object + 0x56u, t2);
	io_write16(object + 0x54u, t2 >> 16);
	return a5;
}

/* Unless the rider transitions to state 32, updates the map direction and then handles landing state
   nineteen or applies collision state based on the rider's state. */
void rider_walk_landing_direction(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t updated_x_position = *p_updated_x_position;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
		switch ((uint32_t)(int8_t)io_read8(rider + 0x73u))
		{
		case 0:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
			y_position = (uint16_t)(r67 & 0xFFFFu);
			land_object_state_nineteen(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
			break;
		case 1:
			rider_collision_apply_state((uint8_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
			break;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks for a sprite collision and either sets the object's state to seven or stores the collision
   tile, applies the offset, and advances the timer to state nineteen. */
void land_object_state_nineteen(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_tile_result, uint32_t *p_y_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	uint32_t tile_result = *p_tile_result;
	uint32_t carry = 0, extend = 0;
	uint32_t x_position_out = 0, y_position_2 = 0;

	x_position_out = (uint16_t)x_position;
	r82 = x_position_out;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, &tile_result, p_y_distance, &x_position_out, &y_position_2, p_target_slot, &carry, &extend);
	r76 = tile_result;
	if (carry == 0u || (uint8_t)r76 == 5u)
	{
		io_write8(object + 0x2Au, 7u);
		io_write8(object + 0x73u, 0u);
	}
	else
	{
		io_write8(object + 0xC0u, r76);
		io_write8(object + 0x75u, 0u);
		tile_result = (tile_result & ~0xFFu) | (r76 & 0xFFu);
		apply_offset_to_position((uint8_t)tile_result, object, *p_target_slot);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		set_object_state_and_advance_timer(object);
	}
	*p_tile_result = tile_result;
	*p_x_position_out = (*p_x_position_out & 0xFFFF0000u) | (x_position_out & 0xFFFFu);
}

/* Increments the object's timer at offset 0x73, sets the object's state to 0x11, and clears the field at
   offset 0x16. */
void set_object_state_and_advance_timer(uint32_t object)
{
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x13u, 0x11u);
	io_write8(object + 0x16u, 0u);
}

/* Dispatches rider actions based on a state index, handling object spawning, platform landing, timer
   updates, visibility, explosions, and sprite resets. */
void dispatch_wave_action_state(uint16_t state_index, uint32_t object, uint32_t *p_tile_number, uint32_t *p_result_value, uint32_t *p_collision_tile, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;
	uint32_t y_position = *p_y_position;

	switch ((uint32_t)(int16_t)state_index)
	{
	case 0:
		*p_result_value = spawn_type_4_object(object);
		break;
	case 4:
		resolve_rider_action_landing(object, 0u, &tile_number, p_result_value, p_collision_tile, &y_position, p_target_slot);
		break;
	case 8:
		update_object_timer(object);
		break;
	case 12:
		set_object_visible(object);
		break;
	case 16:
		skip_rider_action_step();
		break;
	case 20:
		reset_sprite_position_if_flagged(object);
		break;
	case 24:
	case 28:
	case 32:
		enter_explosion_state(object, &tile_number, &y_position);
		break;
	case 36:
		reset_sprite_position_if_state(object);
		break;
	}
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Sets the object's type byte to 4 and loads it from its part records table. */
uint32_t spawn_type_4_object(uint32_t object)
{
	uint32_t table = 0;

	io_write8(object + 0x31u, 4u);
	table = part_records_020b20_ADDRESS;
	return spawn_object_with_table(object, table);
}

/* Loads an object from the given table, then sets its animation pointer and initial position offsets. */
uint32_t spawn_object_with_table(uint32_t object, uint32_t table)
{
	uint32_t d4 = 0, ignored = 0;

	load_object_data_from_table(object, &d4, &ignored, &table);
	io_write32(object + 0x4Cu, 0x2F568u);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0x86u, 0x40u);
	io_write16(object + 0x34u, 0xA0u);
	return d4;
}

/* Checks sprite and map collisions for a rider, landing on a platform or ground, triggering a jump-off
   sound, or falling off the edge. */
void resolve_rider_action_landing(uint32_t object, uint8_t sr_system, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;
	uint32_t carry = 0, extend = 0;
	uint8_t d7_2 = 0, sound_byte = 0;
	uint16_t d6 = 0, d7 = 0, y_position_2 = 0;
	uint32_t ignored = 0, ignored_2 = 0, x_accel = 0, x_speed = 0, y_position = 0, y_position_3 = 0, y_speed = 0;
	uint16_t stack = 0, saved_r76 = 0;

	set_object_speeds(object, &x_speed, &y_speed, &x_accel, &tile_number);
	r67 = y_speed;
	r70 = x_accel;
	r74 = tile_number;
	if ((int16_t)io_read16(object + 0x7Cu) < -0x700)
	{
		io_write16(object + 0x7Cu, 0xF900u);
		io_write16(object + 0x7Eu, 0u);
	}
	if (io_read8(object + 0x13u) == 1u || ((int16_t)io_read16(object + 0x7Cu) < 0 && (int16_t)io_read16(object + 0x7Cu) <= -0x500))
	{
		y_position_2 = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_direction((uint16_t)x_speed, y_position_2, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	}
	else
		update_sprite_frame_counter(y_position, object);
	y_position = (uint16_t)r70;
	r82 = y_position;
	y_position_3 = (uint16_t)((tile_number & ~0xFF00u) | (r74 & 0xFF00u));
	check_sprite_collision(tile_number, object, sr_system, p_collision_tile, p_y_distance, &y_position, &y_position_3, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry && (uint8_t)r76 == 3u)
		io_write16(object + 0x78u, 0u);
	if ((int16_t)io_read16(object + 0x7Cu) >= 0)
	{
		*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
		*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
		return;
	}
	y_position = (uint16_t)x_speed;
	r82 = y_position;
	y_position_3 = (uint16_t)r67;
	check_sprite_collision(tile_number, object, sr_system, p_collision_tile, p_y_distance, &y_position, &y_position_3, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u || (uint8_t)r76 == 5u)
	{
		*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
		*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
		return;
	}
	if ((uint8_t)r76 != 0xBu)
	{
		if ((uint8_t)r76 >= 8u)
		{
			*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
			*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
			return;
		}
		if ((uint8_t)r76 == 3u)
		{
			saved_r76 = r76;
			stack = (*p_y_distance & ~0xFFu) | (r79 & 0xFFu);
			y_position = (uint16_t)x_speed;
			r82 = y_position;
			y_position_3 = (uint16_t)(r67 - 8u);
			check_sprite_collision(tile_number, object, sr_system, p_collision_tile, p_y_distance, &y_position, &y_position_3, p_target_slot, &carry, &extend);
			if (carry && (uint8_t)*p_collision_tile == 3u)
			{
				*p_collision_tile = (int16_t)saved_r76;
				r76 = *p_collision_tile;
				*p_y_distance = (int16_t)stack;
				r79 = *p_y_distance;
				*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
				*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
				return;
			}
			*p_collision_tile = (int16_t)saved_r76;
			r76 = *p_collision_tile;
			*p_y_distance = (int16_t)stack;
			r79 = *p_y_distance;
		}
	}
	if ((uint8_t)r76 == 4u)
	{
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		io_write8(object + 0x31u, 5u);
		io_write8(object + 0x13u, 2u);
		io_write8(object + 0x16u, 0u);
		io_write8(object + 0x82u, io_read8(object + 0x82u) | 0x80u);
		*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
		*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
		return;
	}
	if ((r76 & 0x400u) != 0u && io_read8(object + 0x13u) != 1u && (int16_t)io_read16(object + 0x7Cu) > -0x500)
	{
		*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
		*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
		return;
	}
	io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
	if (io_read8(object + 0x13u) != 1u)
	{
		io_write8(object + 0x13u, 1u);
		io_write8(object + 0x16u, 0u);
		sound_byte = 0x1Au;
		queue_or_play_sound(sound_byte, 0u);
	}
	d6 = (uint16_t)((int16_t)io_read16(object + 0x78u) >> 2);
	r82 = d6;
	io_write16(object + 0x78u, d6);
	d7 = (uint16_t)(0u - io_read16(object + 0x7Cu));
	if (d7 >= 0x80u)
	{
		io_write16(object + 0x7Cu, (int16_t)d7 >> 1);
		io_write16(object + 0x7Eu, 0xFFC0u);
		*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
		*p_y_position = (*p_y_position & 0xFFFF0000u) | d6;
		return;
	}
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
	io_write8(object + 0x82u, io_read8(object + 0x82u) | 0x80u);
	io_write8(object + 0x60u, io_read8(object + 0x60u) | 0x10u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	y_position = (uint16_t)x_speed;
	r82 = y_position;
	y_position_3 = (uint16_t)r67;
	check_map_collision(tile_number, object, p_collision_tile, p_y_distance, &y_position, &y_position_3, p_target_slot);
	r76 = (r76 & ~0xFF00u) | (*p_collision_tile & 0xFF00u);
	d7_2 = 0x40u;
	if ((r76 & 0x800u) != 0u)
		d7_2 = 0x10u;
	io_write8(object + 6u, d7_2);
	io_write8(object + 0x86u, d7_2);
	io_write8(object + 0x99u, (io_read8(object + 0x99u) & 0x9Fu) | 0x20u);
	if (io_read16(object + 0x34u) > 0x50u)
	{
		*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
		*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
		return;
	}
	io_write8(object + 0x13u, 3u);
	io_write8(object + 0x16u, 0u);
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Sets the object's horizontal and vertical speeds and accelerations to fixed defaults, flipping the
   horizontal acceleration when the facing byte is negative. */
void set_object_speeds(uint32_t object, uint32_t *p_x_speed, uint32_t *p_y_speed, uint32_t *p_x_accel, uint32_t *p_y_accel)
{
	uint16_t x_accel = 0, x_speed = 0, y_accel = 0, y_speed = 0;

	x_speed = 0u;
	y_speed = 0xFFFCu;
	x_accel = 8u;
	y_accel = 0xFFFCu;
	if ((int8_t)io_read8(object + 0x26u) < 0)
		x_accel = (uint16_t)(0u - x_accel);
	*p_x_speed = (*p_x_speed & 0xFFFF0000u) | x_speed;
	*p_y_speed = (*p_y_speed & 0xFFFF0000u) | y_speed;
	*p_x_accel = (*p_x_accel & 0xFFFF0000u) | x_accel;
	*p_y_accel = (*p_y_accel & 0xFFFF0000u) | y_accel;
}

/* Forces the object into state three and decrements its timer; when the timer reaches one it sets the
   animation to eight and clears a flag bit. */
void update_object_timer(uint32_t object)
{
	uint16_t t1 = 0;

	if (io_read8(object + 0x13u) != 3u && io_read16(object + 0x34u) <= 0x50u)
	{
		io_write8(object + 0x13u, 3u);
		io_write8(object + 0x16u, 0u);
	}
	t1 = io_read16(object + 0x34u);
	io_write16(object + 0x34u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x31u, 8u);
		io_write8(object + 0x60u, io_read8(object + 0x60u) & 0xEFu);
	}
}

/* Sets the object's visibility flag and clears its animation state and frame counter. */
void set_object_visible(uint32_t object)
{
	io_write8(object + 2u, io_read8(object + 2u) | 0x80u);
	io_write8(object + 0x82u, io_read8(object + 0x82u) & 0x7Fu);
	io_write8(object + 0x13u, 0u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x31u, 1u);
}

/* An empty function body that does nothing. */
void skip_rider_action_step(void)
{
}

/* Resets the object's position and velocity fields to zero when the flag at offset 0x96 is set. */
void reset_sprite_position_if_flagged(uint32_t object)
{
	if ((io_read8(object + 0x96u) & 4u) == 0u)
		return;
	io_write16(object, 0u);
	io_write16(object + 2u, 0u);
	io_write16(object + 0x60u, 0u);
	io_write16(object + 6u, 0u);
	io_write16(object + 0x22u, 0u);
}

/* Sets the object's speeds and sprite frame, flags it as an explosion with fixed animation and position
   fields, and plays a sound. */
void enter_explosion_state(uint32_t object, uint32_t *p_y_speed, uint32_t *p_count)
{
	uint8_t sound_byte = 0;
	uint32_t count = 0, d3 = 0, ignored = 0, x_accel = 0, y_speed = 0;

	set_object_speeds(object, &ignored, &y_speed, &x_accel, &d3);
	r67 = y_speed;
	r70 = x_accel;
	r74 = d3;
	count = update_sprite_frame_counter(count, object);
	io_write8(object + 2u, io_read8(object + 2u) | 0x80u);
	io_write8(object + 0x82u, io_read8(object + 0x82u) | 0x80u);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0x86u, 0x40u);
	io_write8(object + 3u, io_read8(object + 3u) | 0x30u);
	io_write32(object + 0x4Cu, 0x309CCu);
	io_write8(object + 0x13u, 0u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	unk_105801 = 0x20u;
	sound_byte = 3u;
	queue_or_play_sound(sound_byte, 0u);
	if ((int8_t)unk_10619D >= 0)
	{
		unk_10619D = 0x30u;
		unk_106184 = 1u;
	}
	*p_y_speed = (*p_y_speed & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
}

/* Resets the object's position and velocity fields to zero when the state flag at offset 0x16 is set. */
void reset_sprite_position_if_state(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write16(object, 0u);
		io_write16(object + 2u, 0u);
		io_write16(object + 0x60u, 0u);
		io_write16(object + 6u, 0u);
		io_write16(object + 0x22u, 0u);
	}
}

/* Unused: Dispatches rider actions based on a state index, handling platform landing, object spawning,
   countdowns, explosions, and proximity checks. */
void unreached_020d98(uint32_t tile_number, uint32_t collision_tile, uint32_t y_distance, uint16_t state_index, uint32_t object, uint8_t sr_system)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	switch ((uint32_t)(int16_t)state_index)
	{
	case 4:
		r79 = y_distance;
		resolve_rider_action_landing(object, sr_system, &tile_number, &collision_tile, &y_distance, &ignored_2, &ignored_3);
		return;
	case 12:
		set_object_visible(object);
		return;
	case 16:
		skip_rider_action_step();
		return;
	case 20:
		reset_sprite_position_if_flagged(object);
		return;
	case 24:
	case 28:
	case 32:
		enter_explosion_state(object, &ignored, &ignored_2);
		return;
	case 0:
		spawn_type_2_object(object);
		return;
	case 8:
		countdown_and_hide_sprite(object);
		return;
	case 36:
		check_platform_proximity(tile_number, collision_tile, y_distance, object, sr_system);
		return;
	}
}

/* Sets the object's type byte to 2 and a flag to 1, loads it from its part records table, and sets its
   word at offset 0x34 to 160. */
void spawn_type_2_object(uint32_t object)
{
	uint32_t table = 0;

	mem_write8(object + 0x31u, 2u);
	mem_write8(object + 0x13u, 1u);
	table = part_records_020dea_ADDRESS;
	spawn_object_with_table(object, table);
	mem_write16(object + 0x34u, 0xA0u);
}

/* Counts down a timer on the object and when it expires, clears the visible flag, sets the state to 8,
   and hides the sprite. */
void countdown_and_hide_sprite(uint32_t object)
{
	uint16_t t1 = 0;

	if ((int16_t)mem_read16(object + 0x50u) < 0x160)
	{
		mem_write8(object + 2u, mem_read8(object + 2u) & ~2u);
		t1 = mem_read16(object + 0x34u);
		mem_write16(object + 0x34u, t1 - 1u);
		if (t1 == 1u)
		{
			mem_write8(object + 0x31u, 8u);
			mem_write8(object + 0x60u, mem_read8(object + 0x60u) & 0xEFu);
		}
	}
}

/* Checks whether the object is near a specific sprite (tile 0xB) within range and in the correct facing
   state, clearing the object's movement fields when the check fails. */
void check_platform_proximity(uint32_t tile_number, uint32_t collision_tile, uint32_t y_distance, uint32_t object, uint8_t sr_system)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d6_2 = 0;
	uint32_t d6 = 0, ignored = 0, target_slot = 0, x_speed = 0, y_position = 0, y_speed = 0;
	uint16_t t1 = 0, t2 = 0;

	if ((mem_read8(object + 0x16u) & 4u) == 0u)
		return;
	set_object_speeds(object, &x_speed, &y_speed, &ignored, &tile_number);
	d6 = (uint16_t)x_speed;
	r82 = d6;
	y_position = (uint16_t)y_speed;
	check_sprite_collision(tile_number, object, sr_system, &collision_tile, &y_distance, &d6, &y_position, &target_slot, &carry, &extend);
	if (carry == 0u || (uint8_t)collision_tile != 0xBu)
	{
		mem_write16(object, 0u);
		mem_write16(object + 2u, 0u);
		mem_write16(object + 0x60u, 0u);
		mem_write16(object + 6u, 0u);
		mem_write16(object + 0x22u, 0u);
		return;
	}
	t1 = mem_read16(object + 0x50u);
	t2 = io_read16(target_slot + 0x50u) + 0x80u;
	d6_2 = (uint16_t)(t2 - t1);
	if (t2 < t1)
		d6_2 = (uint16_t)(0u - d6_2);
	if (d6_2 > 0x20u || io_read8(target_slot + 0x31u) != 1u)
	{
		mem_write16(object, 0u);
		mem_write16(object + 2u, 0u);
		mem_write16(object + 0x60u, 0u);
		mem_write16(object + 6u, 0u);
		mem_write16(object + 0x22u, 0u);
		return;
	}
	io_write8(target_slot + 0x31u, io_read8(target_slot + 0x31u) + 1u);
	mem_write16(object, 0u);
	mem_write16(object + 2u, 0u);
	mem_write16(object + 0x60u, 0u);
	mem_write16(object + 6u, 0u);
	mem_write16(object + 0x22u, 0u);
}

/* Dispatches on the type index: loads a type 14 object for index 0 or does nothing for index 4. */
uint32_t dispatch_load_type_14(uint32_t result, uint16_t type_index, uint32_t object)
{
	switch ((uint32_t)(int16_t)type_index)
	{
	case 0:
		return load_type_14_object(object);
	case 4:
		skip_stage_load_handler();
		return result;
	}
	unreachable();
}

/* Loads object data from the shared parts table, sets the object's animation speed to 0x80, and advances
   its part counter. */
uint32_t load_type_14_object(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x304E6u);
	data_pointer = part_records_021738_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 0x80u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* A placeholder routine with an empty body that does nothing. */
void skip_stage_load_handler(void)
{
}

/* Dispatches on the type index: loads a type 15 object for index 0 or does nothing for index 4. */
uint32_t dispatch_load_type_15(uint32_t result, uint16_t type_index, uint32_t object)
{
	switch ((uint32_t)(int16_t)type_index)
	{
	case 4:
		skip_stage_load_handler();
		return result;
	case 0:
		return load_type_15_object(object);
	}
	unreachable();
}

/* Loads object data from the shared parts table, sets the object's animation speed to 2, and advances
   its part counter. */
uint32_t load_type_15_object(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x30570u);
	data_pointer = part_records_021738_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 2u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Loads the boss object's parts when the command is zero or clears it when the command is four, then
   checks the object against the group bounds. */
uint32_t load_boss_and_check_bounds(uint32_t result, uint16_t command, uint32_t object)
{
	uint32_t bounds = 0;

	switch ((uint32_t)(int16_t)command)
	{
	case 0:
		result = load_boss_object_parts(object);
		break;
	case 4:
		clear_object_if_flagged(object);
		break;
	}
	bounds = box_01449e_ADDRESS;
	check_group_bounds(object, bounds);
	return result;
}

/* Sets the boss's parts-table pointer and loads its sprite and animation data from the parts table. */
uint32_t load_boss_object_parts(uint32_t boss)
{
	io_write32(boss + 0x4Cu, 0x30CCEu);
	return load_object_parts(boss);
}

/* Loads object data from the parts table, sets the object's position fields, updates a global counter,
   and plays a sound. */
uint32_t load_object_parts(uint32_t object)
{
	uint8_t sound_byte = 0;
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	a6 = part_records_0217cc_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &a6);
	io_write8(object + 6u, 0x80u);
	io_write8(object + 0x86u, 0x80u);
	unk_105801 = 0x20u;
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	sound_byte = 3u;
	queue_or_play_sound(sound_byte, a6);
	return d4;
}

/* Clears the object's position, speed and animation fields to zero when its flag bit is set. */
void clear_object_if_flagged(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write16(object, 0u);
		io_write16(object + 2u, 0u);
		io_write16(object + 0x60u, 0u);
		io_write16(object + 6u, 0u);
		io_write16(object + 0x22u, 0u);
	}
}

/* Spawns a simple object when the command is zero or clears it when the command is four, then checks the
   object against the group bounds. */
uint32_t spawn_object_and_check_bounds(uint32_t result, uint16_t command, uint32_t object)
{
	uint32_t bounds = 0;

	switch ((uint32_t)(int16_t)command)
	{
	case 0:
		result = spawn_simple_object(object);
		break;
	case 4:
		clear_object_if_flagged(object);
		break;
	}
	bounds = box_01449e_ADDRESS;
	check_group_bounds(object, bounds);
	return result;
}

/* Sets the object's parts table pointer and loads its parts with load_object_parts. */
uint32_t spawn_simple_object(uint32_t object)
{
	io_write32(object + 0x4Cu, 0x30FD0u);
	return load_object_parts(object);
}

/* Dispatches on the type index through a jump table: loads a type 16 object for one case or does nothing
   for the other, then checks the object's group bounds. */
uint32_t dispatch_load_type_16(uint32_t result, uint16_t type_index, uint32_t object)
{
	uint32_t bounds = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_021830, 0x8u + (uint32_t)(int16_t)type_index);
	switch (jump_target)
	{
	case load_type_16_object_ADDRESS:
		result = load_type_16_object(object);
		break;
	case idle_stub_ADDRESS:
		idle_stub();
		break;
	}
	bounds = box_01448e_ADDRESS;
	check_group_bounds(object, bounds);
	return result;
}

/* Loads object data from the type 16 parts table and advances the object's part counter. */
uint32_t load_type_16_object(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x312D2u);
	data_pointer = type_16_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* An empty function body that executes no instructions. */
void idle_stub(void)
{
}

/* Dispatches the object's state through a handler table for state set A, optionally changing its sprite
   set, and checks group bounds. */
uint32_t handle_state_a(uint32_t return_value, uint16_t state, uint32_t object)
{
	uint32_t bounds = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0218a4, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case idle_stub_ADDRESS:
		idle_stub();
		break;
	case set_object_sprite_set_a_ADDRESS:
		return_value = set_object_sprite_set_a(object);
		break;
	}
	bounds = box_01448e_ADDRESS;
	check_group_bounds(object, bounds);
	return return_value;
}

/* Writes sprite set values 0x29 and 0x31 to the object's sprite slots and loads its data from the parts
   table. */
uint32_t set_object_sprite_set_a(uint32_t object)
{
	io_write8(object + 0x6Cu, 0x29u);
	io_write8(object + 0x16Cu, 0x2Cu);
	io_write8(object + 0x1ECu, 0x29u);
	io_write8(object + 0x26Cu, 0x29u);
	io_write8(object + 0xECu, 0x31u);
	return load_type_16_object(object);
}

/* Dispatches the object's state through a handler table for state set B, optionally changing its sprite
   set, and checks group bounds. */
uint32_t handle_state_b(uint32_t return_value, uint16_t state, uint32_t object)
{
	uint32_t bounds = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0218ee, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case idle_stub_ADDRESS:
		idle_stub();
		break;
	case set_object_sprite_set_b_ADDRESS:
		return_value = set_object_sprite_set_b(object);
		break;
	}
	bounds = box_01448e_ADDRESS;
	check_group_bounds(object, bounds);
	return return_value;
}

/* Writes sprite set values 0x2A and 0x31 to the object's sprite slots and loads its data from the parts
   table. */
uint32_t set_object_sprite_set_b(uint32_t object)
{
	io_write8(object + 0x6Cu, 0x2Au);
	io_write8(object + 0x16Cu, 0x2Cu);
	io_write8(object + 0x1ECu, 0x2Au);
	io_write8(object + 0x26Cu, 0x2Au);
	io_write8(object + 0xECu, 0x31u);
	return load_type_16_object(object);
}

/* Advances the object's part counter for variant 0 or calls a stub for variant 4. */
void set_object_by_variant(uint16_t variant, uint32_t object)
{
	switch ((uint32_t)(int16_t)variant)
	{
	case 0:
		increment_object_byte_31(object);
		return;
	case 4:
		void_stub();
		return;
	}
}

/* Increments the byte at offset 0x31 of the object by one. */
void increment_object_byte_31(uint32_t object)
{
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
}

/* A routine with no body that returns immediately. */
void void_stub(void)
{
}

/* Dispatches the Dark Horse boss to the handler for its current state: spawn, wave spawner update, or
   idle. */
uint32_t dark_horse_state_dispatch(uint32_t return_value, uint16_t state, uint32_t boss)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_021954, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_dark_horse_boss_ADDRESS:
		return spawn_dark_horse_boss(boss);
	case update_boss_spawners_and_timer_ADDRESS:
		update_boss_spawners_and_timer(boss);
		return return_value;
	case enemy_idle_handler_ADDRESS:
		enemy_idle_handler();
		return return_value;
	case enemy_idle_handler_alt_ADDRESS:
		enemy_idle_handler_alt();
		return return_value;
	}
	unreachable();
}

/* Loads the Dark Horse boss parts from the table, sets its initial direction, increments its wave
   counter, and starts its boss appearance sequence. */
uint32_t spawn_dark_horse_boss(uint32_t object)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x321FAu);
	a6 = dark_horse_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &a6);
	set_object_initial_direction(object, a6);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	start_boss_appearance(object);
	return d4;
}

/* Steps the timers of the boss's three wave spawner slots and ticks the boss entry timer with sound
   eighty-eight. */
void update_boss_spawners_and_timer(uint32_t boss)
{
	uint8_t sound_number = 0;
	uint32_t entity = 0;

	entity = boss + 0x180u;
	update_spawner_timer(entity);
	entity = boss + 0x200u;
	update_spawner_timer(entity);
	entity = boss + 0x280u;
	update_spawner_timer(entity);
	sound_number = 0x88u;
	tick_boss_entry_timer(sound_number, boss);
}

/* Empty handler for an enemy state. */
void enemy_idle_handler(void)
{
}

/* Empty handler for another enemy state. */
void enemy_idle_handler_alt(void)
{
}

/* Runs the type 45 parts handler for the object's state: loads parts, decays its timer, or clamps its
   vertical speed. */
uint32_t type_45_physics_update(uint32_t count, uint16_t state, uint32_t object)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		return load_type_45_parts(object);
	case 4:
		handle_object_timer_decay(object);
		return count;
	case 8:
		clamp_object_vertical_speed(object);
		return count;
	}
	unreachable();
}

/* Sets the object's state to 7, loads sprite and position data from the type 45 parts table, increments
   the parts counter, and sets initial horizontal and vertical speeds. */
uint32_t load_type_45_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x33F12u);
	io_write8(object + 0x13u, 7u);
	io_write8(object + 0xFu, 0x30u);
	data_pointer = type_45_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 0x78u, 0xFF00u);
	io_write16(object + 0x7Cu, 0xE0u);
	return d4;
}

/* Decrements a timer byte at offset 0x0F when a flag is set, and triggers a state transition by
   resetting position and velocity values when the timer expires. */
void handle_object_timer_decay(uint32_t object)
{
	if ((unk_104176 & 1u) != 0u)
	{
		io_write8(object + 0x16u, io_read8(object + 0x16u) | 1u);
		io_write8(object + 0xFu, io_read8(object + 0xFu) - 1u);
		if (io_read8(object + 0xFu) <= 0x20u)
		{
			io_write16(object + 0x7Au, 0xFFF8u);
			io_write16(object + 0x7Cu, 0x20u);
			io_write8(object + 6u, 8u);
			io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
		}
	}
}

/* Clamps the object's vertical speed at offset 0x78 to a minimum threshold and resets its velocity at
   offset 0x7A when the limit is reached. */
void clamp_object_vertical_speed(uint32_t object)
{
	if ((int16_t)io_read16(object + 0x78u) < -0x200)
	{
		io_write16(object + 0x78u, 0xFE00u);
		io_write16(object + 0x7Au, 0u);
	}
}

/* Runs the type 46 parts handler for the object's state: loads parts, checks the enemy's facing flip, or
   clamps its position bounds. */
uint32_t type_46_physics_update(uint32_t count, uint16_t state, uint32_t object)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		return load_type_46_parts(object);
	case 4:
		check_enemy_facing_flip(object);
		return count;
	case 8:
		clamp_physics_vertical_bounds(object);
		return count;
	}
	unreachable();
}

/* Sets the object's state to 8, loads sprite and position data from the type 46 parts table, increments
   the parts counter, and sets the initial vertical speed. */
uint32_t load_type_46_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x33F12u);
	io_write8(object + 0x13u, 8u);
	data_pointer = type_46_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 0x80u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 0x7Eu, 0xFFC0u);
	return d4;
}

/* Checks the enemy's facing and position; resets the facing and walk state when the enemy goes too far
   off screen or needs to turn around. */
void check_enemy_facing_flip(uint32_t enemy)
{
	if ((int16_t)io_read16(enemy + 0x7Cu) < -0x700)
	{
		io_write16(enemy + 0x7Cu, 0xF900u);
		io_write16(enemy + 0x7Eu, 0u);
	}
	if ((int16_t)io_read16(enemy + 0x54u) < 0x10)
	{
		io_write8(enemy + 2u, io_read8(enemy + 2u) | 0x20u);
		clear_object_walk_flags(enemy);
		io_write16(enemy + 0x54u, 0x10u);
		io_write16(enemy + 0x7Cu, 0x300u);
		io_write16(enemy + 0x7Eu, 0xFFC0u);
		io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) + 1u);
	}
}

/* Clamps the object's vertical position at offset 0x7C and resets its velocity when below a limit, and
   zeroes a value at offset 0x02 when the value at offset 0x54 becomes negative. */
void clamp_physics_vertical_bounds(uint32_t object)
{
	if ((int16_t)io_read16(object + 0x7Cu) < -0x700)
	{
		io_write16(object + 0x7Cu, 0xF900u);
		io_write16(object + 0x7Eu, 0u);
	}
	if ((int16_t)io_read16(object + 0x54u) < 0)
		io_write16(object + 2u, 0u);
}

/* Plays a heavy pain sound when the enemy's state is a specific value, otherwise plays a normal pain
   sound. */
void enemy_pain_sound(uint32_t enemy)
{
	uint8_t sound_byte = 0;

	if (io_read8(enemy + 0x20u) == 0xCEu)
	{
		sound_byte = 0x50u;
		queue_or_play_sound(sound_byte, 0u);
		return;
	}
	sound_byte = 0x23u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Dispatches a type-minus-62 object's state, loading its sprite parts for the first state or returning
   the value unchanged for the second. */
uint32_t dispatch_type_minus_62_state(uint32_t pass_through_value, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_024b8e, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case load_type_minus_62_parts_ADDRESS:
		return load_type_minus_62_parts(object);
	case clear_object_data_b_ADDRESS:
		clear_object_data_b();
		return pass_through_value;
	}
	unreachable();
}

/* Sets the object's state and animation, loads its sprite parts from the type-minus-62 table, and
   advances its animation frame. */
uint32_t load_type_minus_62_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 6u, 8u);
	io_write8(object + 0x13u, 0x1Cu);
	io_write32(object + 0x4Cu, 0x38F64u);
	data_pointer = type_minus_62_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* This function is called by the game but has an empty body, so it performs no operations on the object. */
void clear_object_data_b(void)
{
}

/* Dispatches a type-minus-46 object's state, loading its sprite parts for state zero or returning the
   value unchanged for state four. */
uint32_t dispatch_type_minus_46_state(uint32_t pass_through_value, uint16_t state, uint32_t object)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		return load_type_minus_46_parts(object);
	case 4:
		clear_object_data_c();
		return pass_through_value;
	}
	unreachable();
}

/* Sets the object's state and animation, loads its sprite parts from the type-minus-46 table, sets
   several sub-object fields, and stores the object as the current active entity. */
uint32_t load_type_minus_46_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x38F64u);
	io_write8(object + 0x13u, 0x12u);
	data_pointer = type_minus_46_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 2u);
	io_write8(object + 0x86u, 2u);
	io_write8(object + 0x106u, 2u);
	io_write8(object + 0x186u, 2u);
	io_write16(object + 0x50u, io_read16(object + 0x50u) - 6u);
	unk_10615C = object;
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* This function is called by the game but has an empty body, so it performs no operations on the object. */
void clear_object_data_c(void)
{
}

/* Dispatches a type-minus-67 object's state, loading its sprite parts, resetting its animation, or
   clearing its data depending on the state index. */
uint32_t dispatch_type_minus_67_state(uint32_t pass_through_value, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_024c4e, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case load_type_minus_67_parts_ADDRESS:
		return load_type_minus_67_parts(object);
	case reset_object_parts_ADDRESS:
		reset_object_parts(object);
		return pass_through_value;
	case clear_object_data_d_ADDRESS:
		clear_object_data_d();
		return pass_through_value;
	}
	unreachable();
}

/* Sets the object's state and animation, loads its sprite parts from the type-minus-67 table, and
   advances its animation frame. */
uint32_t load_type_minus_67_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x38F64u);
	io_write8(object + 0x13u, 0x1Du);
	data_pointer = type_minus_67_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 8u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Steps the object's animation back one frame, clears specific animation and state flags, and clears the
   object's data. */
void reset_object_parts(uint32_t object)
{
	io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	io_write8(object + 0x60u, io_read8(object + 0x60u) & 0xDFu);
	clear_object_data_d();
}

/* This function is called by the game but has an empty body, so it performs no operations on the object. */
void clear_object_data_d(void)
{
}

/* Dispatches a type-minus-73 object's state by looking up the handler table and calling the matching
   routine. */
uint32_t dispatch_type_minus_73_state(uint32_t return_value, uint16_t state_index, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_024caa, 0x4u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case load_type_minus_73_parts_ADDRESS:
		return load_type_minus_73_parts(object);
	case no_op_placeholder_ADDRESS:
		no_op_placeholder();
		return return_value;
	}
	unreachable();
}

/* Sets the object's state and animation, loads its sprite parts from the type-minus-73 table, and
   advances its animation frame. */
uint32_t load_type_minus_73_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x38F64u);
	io_write8(object + 0x13u, 0x20u);
	data_pointer = type_minus_73_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Empty function that does nothing. */
void no_op_placeholder(void)
{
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

/* Sets the object's state bytes to 0xA5 and initializes it from the type 2 parts table. */
uint32_t spawn_type_35_variant_a5(uint32_t object)
{
	io_write8(object + 0x6Cu, 0xA5u);
	io_write8(object + 0xECu, 0xA5u);
	return init_type_2_parts(object);
}

/* Dispatches the type 35 object's state, optionally spawning variant 0xA6, then checks the object
   against the group bounds. */
uint32_t dispatch_type_35_state_b(uint32_t return_value, uint16_t state, uint32_t object)
{
	uint32_t bounds = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_041078, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case return_zero_ADDRESS:
		return_zero();
		break;
	case return_zero_alt_ADDRESS:
		return_zero_alt();
		break;
	case spawn_type_35_variant_a6_ADDRESS:
		return_value = spawn_type_35_variant_a6(object);
		break;
	}
	bounds = box_01448e_ADDRESS;
	check_group_bounds(object, bounds);
	return return_value;
}

/* Sets the object's state bytes to 0xA6 and initializes it from the type 2 parts table. */
uint32_t spawn_type_35_variant_a6(uint32_t object)
{
	io_write8(object + 0x6Cu, 0xA6u);
	io_write8(object + 0xECu, 0xA6u);
	return init_type_2_parts(object);
}

/* Dispatches the type 35 object's state, optionally spawning variant 0xA7, then checks the object
   against the group bounds. */
uint32_t dispatch_type_35_state_c(uint32_t return_value, uint16_t state, uint32_t object)
{
	uint32_t bounds = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0410b0, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case return_zero_ADDRESS:
		return_zero();
		break;
	case return_zero_alt_ADDRESS:
		return_zero_alt();
		break;
	case spawn_type_35_variant_a7_ADDRESS:
		return_value = spawn_type_35_variant_a7(object);
		break;
	}
	bounds = box_01448e_ADDRESS;
	check_group_bounds(object, bounds);
	return return_value;
}

/* Sets the object's state bytes to 0xA7 and initializes it from the type 2 parts table. */
uint32_t spawn_type_35_variant_a7(uint32_t object)
{
	io_write8(object + 0x6Cu, 0xA7u);
	io_write8(object + 0xECu, 0xA7u);
	return init_type_2_parts(object);
}

/* Dispatches a type 9 object's sub-state to spawn a type 9 object, reset its random timer, or return
   zero. */
uint32_t dispatch_type_9_handler(uint32_t return_value, uint16_t sub_state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0410e8, 0x8u + (uint32_t)(int16_t)sub_state);
	switch (jump_target)
	{
	case spawn_type_9_object_ADDRESS:
		return spawn_type_9_object(object);
	case reset_object_random_timer_ADDRESS:
		reset_object_random_timer(sub_state, object);
		return return_value;
	case return_zero_check_ADDRESS:
		return_zero_check();
		return return_value;
	}
	unreachable();
}

/* Initializes a type 9 object from its parts table, increments its spawn counter, and plays sound 0x11. */
uint32_t spawn_type_9_object(uint32_t object)
{
	uint8_t sound_byte = 0;
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x42D66u);
	a6 = type_9_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &a6);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	sound_byte = 0x11u;
	queue_or_play_sound(sound_byte, a6);
	return d4;
}

/* When the object's random timer has expired, clears it, generates a new seed, and sets a random
   direction value. */
void reset_object_random_timer(uint32_t seed, uint32_t object)
{
	if (io_read8(object + 0x1Bu) != 0u)
	{
		io_write8(object + 0x1Bu, 0u);
		seed = generate_random_seed(seed);
		io_write8(object + 0x17u, (seed & 3u) + 1u);
	}
}

/* Returns zero without performing any action. */
void return_zero_check(void)
{
}

/* Dispatches the boss's current action by indexing a handler table, resetting the random timer,
   returning zero, or spawning a type 9 object. */
uint32_t dispatch_boss_action(uint32_t return_value, uint16_t action_index, uint32_t boss)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_04114e, 0x8u + (uint32_t)(int16_t)action_index);
	switch (jump_target)
	{
	case reset_object_random_timer_ADDRESS:
		reset_object_random_timer(action_index, boss);
		return return_value;
	case return_zero_check_ADDRESS:
		return_zero_check();
		return return_value;
	case set_type_and_spawn_9_ADDRESS:
		return set_type_and_spawn_9(boss);
	}
	unreachable();
}

/* Sets the object's action byte to 0x3B and spawns a type 9 object from it. */
uint32_t set_type_and_spawn_9(uint32_t object)
{
	io_write8(object + 0x6Cu, 0x3Bu);
	return spawn_type_9_object(object);
}

/* Dispatches a type 31 object's sub-state to spawn a type 31 object, trigger an explosion, update its
   delay timer, or decrement its timer. */
uint32_t dispatch_type_31_handler(uint32_t return_value, uint16_t sub_state, uint32_t object)
{
	switch ((uint32_t)(int16_t)sub_state)
	{
	case 0:
		return spawn_type_31_object(object);
	case 4:
		trigger_type_38_explosion(object);
		return return_value;
	case 8:
		update_object_delay_timer(sub_state, object);
		return return_value;
	case 12:
		type_31_tick_timer(object);
		return return_value;
	}
	unreachable();
}

/* Loads type 31 parts from the ROM table into the object, sets its type to 2, and increments its
   counter. */
uint32_t spawn_type_31_object(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x42E3Cu);
	data_pointer = type_31_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 2u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Increments the object's timer, sets its action byte to 0x48 and state to 1, then plays the explosion
   sound. */
void trigger_type_38_explosion(uint32_t object)
{
	uint8_t sound_byte = 0;

	if (unk_1060AD == 0u)
		return;
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write8(object + 0x30u, 0x48u);
	io_write8(object + 0x13u, 1u);
	io_write8(object + 0x16u, 0u);
	sound_byte = 0x13u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Decrements the object's delay counter; when it expires, increments the part counter, generates a new
   random delay, and resets state flags. */
void update_object_delay_timer(uint32_t seed, uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x30u);
	io_write8(object + 0x30u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
		seed = generate_random_seed(seed);
		io_write8(object + 0x30u, (seed & 0x3Fu) + 0x40u);
		io_write8(object + 0x13u, 0u);
		io_write8(object + 0x16u, 0u);
	}
}

/* Decrements the object's timer byte at offset 0x30 and sets a flag at offset 0x31 when the timer
   reaches one. */
void type_31_tick_timer(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x30u);
	io_write8(object + 0x30u, t1 - 1u);
	if (t1 == 1u)
		io_write8(object + 0x31u, 1u);
}

/* Initializes a spawned object by its type, spawning a type 35 object or setting up a scenery object. */
uint32_t init_spawned_object(uint32_t return_value, uint16_t spawn_type, uint32_t object)
{
	switch ((uint32_t)(int16_t)spawn_type)
	{
	case 0:
		return spawn_type_35_object(object);
	case 4:
		init_scenery_object();
		return return_value;
	}
	unreachable();
}

/* Loads type 35 parts from the ROM table into the object, sets its type to 2 and a secondary field to 2,
   and increments its counter. */
uint32_t spawn_type_35_object(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x42EB6u);
	data_pointer = type_35_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 2u);
	io_write8(object + 0x86u, 2u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Initializes the scenery object's state fields, setting up its initial timers and flags before it
   begins moving. */
void init_scenery_object(void)
{
}

/* Dispatches a type 4 object's state: sets it up as a part record on state 0, or updates its scenery
   sound on state 4. */
void dispatch_type_4_handler(uint16_t state, uint32_t object, uint32_t *p_result, uint32_t *p_sound_timer)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		*p_result = spawn_type_four_part_object(object);
		break;
	case 4:
		*p_sound_timer = update_scenery_sound(*p_sound_timer, object);
		break;
	}
}

/* Loads part records from a fixed table into the object, sets its type to 4, positions it, and
   increments its counter. */
uint32_t spawn_type_four_part_object(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x4302Cu);
	io_write16(object + 0x10u, 0x40u);
	io_write16(object + 0x14u, 0x40u);
	data_pointer = part_records_041528_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 4u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Plays a sound effect from the scenery's sound table when the scenery's sound timer expires, advancing
   the sound index and resetting the timer. */
uint32_t update_scenery_sound(uint32_t return_value, uint32_t scenery)
{
	uint16_t d7 = 0;
	uint8_t t1 = 0;

	if (unk_1060AD == 0u)
	{
		io_write16(scenery + 2u, 0u);
		return return_value;
	}
	t1 = io_read8(scenery + 0x34u);
	io_write8(scenery + 0x34u, t1 - 1u);
	if (t1 <= 1u)
	{
		r84 = 0u;
		return_value = io_read8(scenery + 0x35u);
		r82 = return_value;
		d7 = scale_table[scale_steps_041348[return_value]];
		io_write16(scenery + 0x10u, 0x40u);
		io_write16(scenery + 0x14u, d7);
		io_write8(scenery + 0x35u, io_read8(scenery + 0x35u) + 1u);
		io_write8(scenery + 0x35u, io_read8(scenery + 0x35u) & 0x1Fu);
		io_write8(scenery + 0x34u, 2u);
	}
	return return_value;
}

/* Dispatches a type 17 object's state: sets it up on state 0, or updates its scenery position and sound
   timers on state 4. */
void dispatch_type_17_handler(uint16_t state, uint32_t object, uint32_t *p_result, uint32_t *p_timer)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		*p_result = setup_type_17_object(object);
		break;
	case 4:
		*p_timer = update_scenery_position_timer(*p_timer, object);
		break;
	}
}

/* Sets up a type 17 object by loading its parts from a ROM table, setting its sprite to 4 and its
   animation frame to 1. */
uint32_t setup_type_17_object(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x4304Eu);
	io_write16(object + 0x10u, 0x40u);
	io_write16(object + 0x14u, 0x40u);
	data_pointer = part_records_041528_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 4u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write8(object + 0x30u, 0x80u);
	return d4;
}

/* Decrements the scenery's position and sound timers, playing a sound and resetting the sound timer when
   it expires, and stopping the scenery when either timer reaches zero. */
uint32_t update_scenery_position_timer(uint32_t return_value, uint32_t scenery)
{
	uint16_t d7 = 0;
	uint8_t t1 = 0, t2 = 0;

	if ((int16_t)io_read16(scenery + 0x50u) < 0x80)
	{
		io_write16(scenery + 2u, 0u);
		return return_value;
	}
	t1 = io_read8(scenery + 0x30u);
	io_write8(scenery + 0x30u, t1 - 1u);
	if (t1 == 1u)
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
		d7 = scale_table[scale_steps_041348[return_value]];
		io_write16(scenery + 0x10u, 0x40u);
		io_write16(scenery + 0x14u, d7);
		io_write8(scenery + 0x35u, io_read8(scenery + 0x35u) + 1u);
		io_write8(scenery + 0x35u, io_read8(scenery + 0x35u) & 0x1Fu);
		io_write8(scenery + 0x34u, 2u);
	}
	return return_value;
}

/* Dispatches a type 18 object's state, then checks whether the object has moved outside the group
   bounds. */
uint32_t dispatch_type_18_handler(uint32_t result, uint16_t state, uint32_t object)
{
	uint32_t bounds = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_041622, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case setup_type_18_object_ADDRESS:
		result = setup_type_18_object(object);
		break;
	case skip_type_18_handler_ADDRESS:
		skip_type_18_handler();
		break;
	case skip_type_eighteen_handler_ADDRESS:
		skip_type_eighteen_handler();
		break;
	}
	bounds = box_014496_ADDRESS;
	check_group_bounds(object, bounds);
	return result;
}

/* Sets up a type 18 object by loading its parts from a ROM table and incrementing its animation frame. */
uint32_t setup_type_18_object(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x43070u);
	data_pointer = type_17_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Does nothing; an empty handler that leaves the object untouched. */
void skip_type_18_handler(void)
{
}

/* Does nothing; an empty handler that leaves the object untouched. */
void skip_type_eighteen_handler(void)
{
}

/* Dispatches a type 21 variant A command: sets up the object's parts on command zero or updates its
   position on command four. */
void dispatch_type_21_variant_a(uint16_t command, uint32_t object, uint32_t *p_count, uint32_t *p_child_result)
{
	switch ((uint32_t)(int16_t)command)
	{
	case 0:
		setup_type_21_object_a(object, p_count, p_child_result);
		break;
	case 4:
		*p_child_result = update_type_21_object_position(object);
		break;
	}
}

/* Sets the object's part table to type 21 and then calls setup_type_21_object with four child positions. */
void setup_type_21_object_a(uint32_t object, uint32_t *p_count, uint32_t *p_child_result)
{
	io_write32(object + 0x4Cu, 0x43660u);
	setup_type_21_object(object, p_count, p_child_result);
}

/* Sets up a type 21 object with four child positions, loads its parts, and updates child object
   positions. */
void setup_type_21_object(uint32_t object, uint32_t *p_count, uint32_t *p_child_result)
{
	uint32_t data_pointer = 0, ignored = 0;

	data_pointer = part_records_041b40_ADDRESS;
	load_object_data_from_table(object, p_count, &ignored, &data_pointer);
	io_write8(object + 6u, 1u);
	io_write8(object + 0x86u, 1u);
	io_write8(object + 0x106u, 1u);
	io_write8(object + 0x186u, 1u);
	io_write16(object + 0x58u, 0xFF40u);
	io_write16(object + 0xD8u, 0xFFC0u);
	io_write16(object + 0x158u, 0x40u);
	io_write16(object + 0x1D8u, 0xC0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	*p_child_result = update_child_object_positions(object);
}

/* Updates a type 21 object's position by adding a velocity offset, wrapping horizontally, and updating
   its children. */
uint32_t update_type_21_object_position(uint32_t object)
{
	uint32_t d7 = 0;
	uint32_t t1 = 0;

	io_write16(object + 0x54u, io_read16(object + 0x54u) + unk_104112);
	d7 = unk_104110;
	t1 = io_read32(object + 0x50u) + (0u - ((int32_t)((d7 << 16) | (d7 >> 16)) >> 6));
	io_write16(object + 0x52u, t1);
	io_write16(object + 0x50u, t1 >> 16);
	io_write16(object + 0x50u, io_read16(object + 0x50u) & 0x1FFu);
	return update_child_object_positions(object);
}

/* Iterates over child objects starting at offset 0x21, setting each one's position to the parent's
   position plus a per-child offset, stepping by 0x80 bytes per child. */
uint32_t update_child_object_positions(uint32_t object)
{
	uint32_t a4 = 0, count = 0;
	uint16_t t1 = 0;

	a4 = object;
	r84 = 0u;
	count = io_read8(a4 + 0x21u);
	count = (uint16_t)(count - 1u);
	do
	{
		io_write16(a4 + 0xCu, (io_read16(object + 0x50u) + io_read16(a4 + 0x58u)) & 0x1FFu);
		io_write16(a4 + 8u, io_read16(object + 0x54u) + io_read16(a4 + 0x5Au));
		t1 = count - 1u;
		count = t1;
		a4 += 0x80u;
	} while (t1 != 0xFFFFu);
	r82 = count;
	return count;
}

/* Dispatches a type 21 variant B command: sets up the object's parts on command zero or updates its
   scroll offset on command four. */
void dispatch_type_21_variant_b(uint16_t command, uint32_t object, uint32_t *p_count, uint32_t *p_child_result)
{
	switch ((uint32_t)(int16_t)command)
	{
	case 0:
		setup_type_21_object_b(object, p_count, p_child_result);
		break;
	case 4:
		*p_child_result = update_object_scroll_offset(object);
		break;
	}
}

/* Sets the object's part table to a different type 21 variant and then calls setup_type_21_object with
   four child positions. */
void setup_type_21_object_b(uint32_t object, uint32_t *p_count, uint32_t *p_child_result)
{
	io_write32(object + 0x4Cu, 0x43688u);
	setup_type_21_object(object, p_count, p_child_result);
}

/* Advances the object's scroll offset by the global delta and wraps its horizontal position, then
   updates child object positions. */
uint32_t update_object_scroll_offset(uint32_t object)
{
	uint32_t d7 = 0;
	uint32_t t1 = 0;

	io_write16(object + 0x54u, io_read16(object + 0x54u) + unk_104116);
	d7 = unk_104114;
	t1 = io_read32(object + 0x50u) + (0u - ((int32_t)((d7 << 16) | (d7 >> 16)) >> 7));
	io_write16(object + 0x52u, t1);
	io_write16(object + 0x50u, t1 >> 16);
	io_write16(object + 0x50u, io_read16(object + 0x50u) & 0x1FFu);
	return update_child_object_positions(object);
}

/* Loads type 22 parts for the object when the part index is zero, then checks the object against the box
   bounds. */
uint32_t update_type_22_object(uint32_t result, uint16_t part_index, uint32_t object)
{
	uint32_t bounds = 0;

	switch ((uint32_t)(int16_t)part_index)
	{
	case 0:
		result = load_type_22_object_parts(object);
		break;
	case 4:
		no_op_handler();
		break;
	}
	bounds = box_0144a6_ADDRESS;
	check_group_bounds(object, bounds);
	return result;
}

/* Loads type 22 parts from the ROM table into the object, sets sprite priorities to 128, and advances
   the part counter. */
uint32_t load_type_22_object_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x434E4u);
	data_pointer = type_22_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 0x80u);
	io_write8(object + 0x86u, 0x80u);
	io_write8(object + 0x106u, 0x80u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 0x78u, 0xFA00u);
	return d4;
}

/* An empty function body, likely a placeholder or a handler that performs no action. */
void no_op_handler(void)
{
}

/* Loads type 23 parts for the object when the part index is zero, then checks the object against the box
   bounds. */
uint32_t update_type_23_object(uint32_t result, uint16_t part_index, uint32_t object)
{
	uint32_t bounds = 0;

	switch ((uint32_t)(int16_t)part_index)
	{
	case 0:
		result = load_type_23_object_parts(object);
		break;
	case 4:
		no_op_handler();
		break;
	}
	bounds = box_0144a6_ADDRESS;
	check_group_bounds(object, bounds);
	return result;
}

/* Loads type 23 parts from the ROM table into the object, sets sprite priorities to 128, and advances
   the part counter. */
uint32_t load_type_23_object_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x434E4u);
	data_pointer = type_23_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 0x80u);
	io_write8(object + 0x86u, 0x80u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 0x78u, 0xFA00u);
	return d4;
}

/* Loads type 24 parts for the object when the part index is zero, then checks the object against a
   second box bounds table. */
uint32_t update_type_24_object(uint32_t result, uint16_t part_index, uint32_t object)
{
	uint32_t bounds = 0;

	switch ((uint32_t)(int16_t)part_index)
	{
	case 0:
		result = load_type_24_object_parts(object);
		break;
	case 4:
		blank_handler();
		break;
	}
	bounds = box_0144ae_ADDRESS;
	check_group_bounds(object, bounds);
	return result;
}

/* Loads type 24 parts from the ROM table, sets sprite priorities based on scroll position and game mode,
   and advances the part counter. */
uint32_t load_type_24_object_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x4353Eu);
	io_write8(object + 0x18u, 1u);
	data_pointer = type_24_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 2u);
	io_write8(object + 0x86u, 2u);
	io_write8(object + 0x106u, 2u);
	if (io_read16(object + 0x54u) <= 0x90u)
	{
		io_write8(object + 6u, 0x20u);
		io_write8(object + 0x86u, 0x20u);
		io_write8(object + 0x106u, 0x20u);
		if (unk_104300 == 4u)
		{
			io_write8(object + 6u, 0x40u);
			io_write8(object + 0x86u, 0x40u);
			io_write8(object + 0x106u, 0x40u);
			io_write8(object + 2u, io_read8(object + 2u) & 0xDFu);
		}
	}
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* An empty function body, likely a placeholder or a handler that performs no action. */
void blank_handler(void)
{
}

/* Processes one phase of an enemy wave object, spawning parts and a child wave or advancing the wave
   spawner with its timer. */
void process_enemy_wave_step(uint16_t step_code, uint32_t object, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;

	switch ((uint32_t)(int16_t)step_code)
	{
	case 0:
		spawn_parts_and_child_wave(object, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		break;
	case 4:
		advance_wave_spawner_with_timer(object, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		break;
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Loads type-25 parts from a table into the object, sets the object's state, optionally clears a flag
   bit, advances the step counter, and initialises a child wave batch. */
void spawn_parts_and_child_wave(uint32_t object, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;
	uint32_t extend = 0;
	uint32_t data_pointer = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, table_address = 0;

	io_write32(object + 0x4Cu, 0x43598u);
	data_pointer = type_25_parts_ADDRESS;
	load_object_data_from_table(object, p_speed_x, &ignored, &data_pointer);
	io_write8(object + 6u, 2u);
	if (unk_104300 == 4u)
		io_write8(object + 2u, io_read8(object + 2u) & 0xDFu);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	table_address = child_script_041dbc_ADDRESS;
	initialise_wave_batch(object, table_address, &ignored_2, &y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_3, &ignored_4, p_wave_data, &extend);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Counts down the object's timer and plays a sound when it runs out, then advances the wave spawner for
   the object. */
void advance_wave_spawner_with_timer(uint32_t object, uint32_t *p_spawn_data, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data_pointer)
{
	uint32_t spawn_data = *p_spawn_data;
	uint8_t sound_byte = 0;
	uint32_t ignored = 0;
	uint8_t t1 = 0;

	if (io_read8(object + 0x33u) < 2u)
	{
		t1 = io_read8(object + 0x32u);
		io_write8(object + 0x32u, t1 - 1u);
		if (t1 <= 1u)
		{
			io_write8(object + 0x33u, io_read8(object + 0x33u) + 1u);
			io_write8(object + 0x32u, 0x38u);
			sound_byte = 0xCu;
			queue_or_play_sound(sound_byte, 0u);
		}
	}
	advance_wave_spawner_direct(object, &ignored, &spawn_data, p_speed_x, p_speed_y, p_speed_z, p_wave_data_pointer);
	*p_spawn_data = (*p_spawn_data & 0xFFFF0000u) | (spawn_data & 0xFFFFu);
}

/* Loads type 26 parts for the object when the part index is zero, otherwise falls through to a stub
   handler. */
uint32_t update_type_26_object(uint32_t result, uint16_t part_index, uint32_t object)
{
	switch ((uint32_t)(int16_t)part_index)
	{
	case 0:
		return load_type_26_object_parts(object);
	case 4:
		stub_handler();
		return result;
	}
	unreachable();
}

/* Loads type 26 parts from the ROM table, sets sprite priority and a scroll flag that may be cleared in
   hard mode, and advances the part counter. */
uint32_t load_type_26_object_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x435A8u);
	data_pointer = type_26_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 2u);
	io_write16(object + 0x78u, 0xFE00u);
	if (unk_104300 == 4u)
	{
		io_write16(object + 0x78u, 0xFE00u);
		io_write8(object + 2u, io_read8(object + 2u) & 0xDFu);
	}
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* An empty function body, likely a placeholder or a handler that performs no action. */
void stub_handler(void)
{
}

/* Dispatches on the state to load type 30 parts, update camera animation flags, handle rider dismount or
   mount, compute camera scroll, or idle. */
void dispatch_type_30_state(uint32_t flags, uint16_t state, uint32_t *p_value, uint32_t *p_extra, uint32_t *p_extra_two, uint32_t *p_extra_three, uint32_t *p_extra_four, uint32_t *p_y_position, uint32_t *p_object, uint32_t *p_extra_six)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		*p_extra_three = load_type_30_object_parts(*p_object);
		return;
	case 4:
		update_camera_clear_anim_flag(flags, p_value, p_extra, p_extra_two, p_extra_three, p_extra_four, p_y_position, p_object, p_extra_six);
		return;
	case 8:
		update_camera_rider_dismount(flags, p_value, p_extra, p_extra_two, p_extra_three, p_extra_four, p_y_position, p_object, p_extra_six);
		return;
	case 12:
		update_camera_rider_mount(flags, p_value, p_extra, p_extra_two, p_extra_three, p_extra_four, p_y_position, p_object, p_extra_six);
		return;
	case 16:
		scroll_object_or_compute_camera(flags, p_value, p_extra, p_extra_two, p_extra_three, p_extra_four, p_y_position, p_object, p_extra_six);
		return;
	case 20:
		idle_handler();
		return;
	}
}

/* Loads type 30 parts from the ROM table into the object, sets sprite priorities to 8 across all eight
   sprite slots, and advances the part counter. */
uint32_t load_type_30_object_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x436C8u);
	io_write8(object + 0x18u, 1u);
	data_pointer = type_30_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 8u);
	io_write8(object + 0x86u, 8u);
	io_write8(object + 0x106u, 8u);
	io_write8(object + 0x186u, 8u);
	io_write8(object + 0x206u, 8u);
	io_write8(object + 0x286u, 8u);
	io_write8(object + 0x306u, 8u);
	io_write8(object + 0x386u, 8u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* When the clear flag is set, increments the object's timer and clears bit 4 from several animation
   fields, then computes the camera scroll position. */
void update_camera_clear_anim_flag(uint32_t flags, uint32_t *p_value, uint32_t *p_extra, uint32_t *p_extra_two, uint32_t *p_extra_three, uint32_t *p_extra_four, uint32_t *p_y_position, uint32_t *p_object, uint32_t *p_extra_six)
{
	uint32_t object = *p_object;

	if (unk_104318 == 0u)
	{
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
		io_write8(object + 0x196u, io_read8(object + 0x196u) & ~4u);
		io_write8(object + 0x216u, io_read8(object + 0x216u) & ~4u);
		io_write8(object + 0x296u, io_read8(object + 0x296u) & ~4u);
		io_write8(object + 0x316u, io_read8(object + 0x316u) & ~4u);
		io_write8(object + 0x396u, io_read8(object + 0x396u) & ~4u);
	}
	*p_object = object;
	compute_camera_scroll_position(flags, p_value, p_extra, p_extra_two, p_extra_three, p_extra_four, p_y_position, p_object, p_extra_six);
}

/* When the rider dismount flag is active, increments the object's timer, sets its facing and clears its
   animation, then computes the camera scroll position. */
void update_camera_rider_dismount(uint32_t flags, uint32_t *p_value, uint32_t *p_extra, uint32_t *p_extra_two, uint32_t *p_extra_three, uint32_t *p_extra_four, uint32_t *p_y_position, uint32_t *p_object, uint32_t *p_extra_six)
{
	uint32_t object = *p_object;

	if (unk_104007 != 0u && io_read8(object + 0x1Au) == 0x48u && io_read8(object + 0x17u) == 1u)
	{
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
		io_write8(object + 0x13u, 2u);
		io_write8(object + 0x16u, 0u);
	}
	*p_object = object;
	compute_camera_scroll_position(flags, p_value, p_extra, p_extra_two, p_extra_three, p_extra_four, p_y_position, p_object, p_extra_six);
}

/* When the object's mount flag is set, increments its timer and sets its animation speed, then computes
   the camera scroll position. */
void update_camera_rider_mount(uint32_t flags, uint32_t *p_value, uint32_t *p_extra, uint32_t *p_extra_two, uint32_t *p_extra_three, uint32_t *p_extra_four, uint32_t *p_y_position, uint32_t *p_object, uint32_t *p_extra_six)
{
	if ((io_read8(*p_object + 0x16u) & 4u) == 0u)
	{
		compute_camera_scroll_position(flags, p_value, p_extra, p_extra_two, p_extra_three, p_extra_four, p_y_position, p_object, p_extra_six);
		return;
	}
	io_write8(*p_object + 0x31u, io_read8(*p_object + 0x31u) + 1u);
	io_write16(*p_object + 0x7Cu, 0x80u);
	compute_camera_scroll_position(flags, p_value, p_extra, p_extra_two, p_extra_three, p_extra_four, p_y_position, p_object, p_extra_six);
}

/* Computes the camera scroll position for the object, incrementing a counter and clearing a word field
   when the object's field at 0x54 has reached 0x180. */
void scroll_object_or_compute_camera(uint32_t flags, uint32_t *p_scroll_x, uint32_t *p_scroll_extra, uint32_t *p_scroll_extra_two, uint32_t *p_scroll_extra_three, uint32_t *p_scroll_extra_four, uint32_t *p_y_position, uint32_t *p_object, uint32_t *p_extra)
{
	if (io_read16(*p_object + 0x54u) < 0x180u)
	{
		compute_camera_scroll_position(flags, p_scroll_x, p_scroll_extra, p_scroll_extra_two, p_scroll_extra_three, p_scroll_extra_four, p_y_position, p_object, p_extra);
		return;
	}
	io_write8(*p_object + 0x31u, io_read8(*p_object + 0x31u) + 1u);
	io_write16(*p_object + 0x7Cu, 0u);
	compute_camera_scroll_position(flags, p_scroll_x, p_scroll_extra, p_scroll_extra_two, p_scroll_extra_three, p_scroll_extra_four, p_y_position, p_object, p_extra);
}

/* An empty function body, likely a placeholder or a handler that performs no action. */
void idle_handler(void)
{
}

/* Applies the object's frame data and computes the camera scroll position by combining the object's
   screen position with its scroll offset and zoom factor. */
void compute_camera_scroll_position(uint32_t flags, uint32_t *p_value, uint32_t *p_extra, uint32_t *p_extra_two, uint32_t *p_extra_three, uint32_t *p_extra_four, uint32_t *p_y_position, uint32_t *p_object, uint32_t *p_extra_six)
{
	uint32_t y_position = *p_y_position;
	uint32_t object = *p_object;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	io_write32(object + 0x4Cu, 0x436C8u);
	apply_object_frame(&flags, p_value, p_extra, p_extra_two, p_extra_three, p_extra_four, &y_position, &object, &ignored, &ignored_2, p_extra_six, &ignored_3);
	y_position = (y_position & ~0xFFFFu) | io_read16(object + 0x50u);
	y_position = (y_position & ~0xFFFFu) | (uint16_t)(y_position + io_read16(object + 0x68u));
	y_position = (y_position & ~0xFFFFu) | (uint16_t)(y_position + unk_104110);
	y_position = (y_position & ~0xFFFFu) | (uint16_t)(y_position - io_read16(object + 0x3Cu));
	y_position = (y_position & ~0xFFFFu) | (uint16_t)(y_position << 8);
	io_write16(object + 0x40u, y_position);
	io_write16(object + 0x42u, (uint32_t)(io_read16(object + 0x54u) + io_read16(object + 0x6Au) - unk_104112 - io_read16(object + 0x3Eu)) << 8);
	io_write16(object + 0x4Eu, 0u);
	io_write16(object + 0x4Cu, 0u);
	r82 = y_position;
	*p_y_position = y_position;
	*p_object = object;
}

/* Processes one phase of a type-39 object, initialising parts, updating or wrapping the scroll, and
   spawning a child wave with scroll. */
void process_type_39_step(uint16_t step_code, uint32_t object, uint32_t *p_y_position, uint32_t *p_result, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;

	switch ((uint32_t)(int16_t)step_code)
	{
	case 0:
		*p_result = init_type_39_parts(object);
		break;
	case 4:
		update_type_39_scroll(object);
		break;
	case 8:
		spawn_child_wave_and_scroll(object, &y_position, p_result, p_speed_y, p_speed_z, p_wave_data);
		break;
	case 12:
		wrap_type_39_scroll(object);
		break;
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Loads type 39 part definitions from a ROM table into the object, sets layer priorities, and updates
   scroll position. */
uint32_t init_type_39_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x43FACu);
	data_pointer = type_39_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 4u);
	io_write8(object + 0x86u, 4u);
	io_write8(object + 0x106u, 4u);
	io_write8(object + 0x186u, 4u);
	io_write8(object + 0x206u, 4u);
	io_write8(object + 0x286u, 0x40u);
	io_write8(object + 0x306u, 0x40u);
	io_write8(object + 0x386u, 0x40u);
	io_write8(object + 0x406u, 0x40u);
	io_write8(object + 0x486u, 0x40u);
	io_write8(object + 0x118u, 1u);
	io_write8(object + 0x318u, 1u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	update_scroll_from_offsets(object);
	return d4;
}

/* Updates the scroll position for the type 39 object. */
void update_type_39_scroll(uint32_t object)
{
	update_scroll_from_offsets(object);
}

/* Advances the object's step counter, sets a flag, initialises a child wave batch, optionally
   repositions the camera when the spawn succeeds, and updates the scroll position. */
void spawn_child_wave_and_scroll(uint32_t object, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;
	uint32_t extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;

	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 0x7Au, 0xFFFEu);
	table_address = child_script_0420f4_ADDRESS;
	initialise_wave_batch(object, table_address, &ignored, &y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_wave_data, &extend);
	if ((r64 & 0xFFu) != 0u)
	{
		io_write16(r50 + 0x50u, 0x100u);
		io_write16(r50 + 0x54u, 0xA0u);
	}
	update_scroll_from_offsets(object);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Wraps the type 39 object's scroll position back when it exceeds the threshold, then updates the
   scroll. */
void wrap_type_39_scroll(uint32_t object)
{
	if ((int16_t)io_read16(object + 0x78u) >= -0x200)
	{
		update_scroll_from_offsets(object);
		return;
	}
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0xFE00u);
	update_scroll_from_offsets(object);
}

/* Updates the object's scroll position from accumulated offsets, resetting it when the scroll value
   drops below a threshold. */
void update_scroll_from_offsets(uint32_t object)
{
	if ((int16_t)io_read16(object + 0x50u) <= -0x30)
		io_write16(object + 2u, 0u);
	io_write16(object + 0x40u, io_read16(object + 0x7Au) + io_read16(object + 0x78u));
	io_write16(object + 0x42u, io_read16(object + 0x7Eu) + io_read16(object + 0x7Cu));
}

/* Dispatches one script step for a type 40 object, running part init, scroll reset, frame tick, spawn,
   or collision based on the step value. */
void dispatch_type_40_script_step(uint32_t tile_number, uint16_t script_step, uint32_t object, uint32_t *p_result, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot)
{
	uint32_t y_distance = *p_y_distance;

	switch ((uint32_t)(int16_t)script_step)
	{
	case 0:
		*p_result = init_type_40_parts(object);
		break;
	case 4:
		reset_scroll_flag(object);
		break;
	case 8:
		tick_enemy_frame_timer(object);
		break;
	case 12:
		spawn_type_41_object_init(object);
		break;
	case 16:
		check_object_sprite_collision(tile_number, object, p_result, p_collision_tile, &y_distance, p_target_slot);
		break;
	}
	*p_y_distance = (*p_y_distance & 0xFFFF0000u) | (y_distance & 0xFFFFu);
}

/* Loads type 40 part definitions from a ROM table into the object and sets its layer priorities and
   speed. */
uint32_t init_type_40_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	data_pointer = type_40_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 0x20u);
	io_write8(object + 0x86u, 0x20u);
	io_write32(object + 0x4Cu, 0x440D6u);
	io_write16(object + 0x34u, 4u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Clears a scroll flag and increments a counter on the object while its scroll value is below a
   threshold. */
void reset_scroll_flag(uint32_t object)
{
	if ((int16_t)io_read16(object + 0x50u) < 0x160)
	{
		io_write8(object + 2u, io_read8(object + 2u) & ~2u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	}
}

/* Decrements the enemy's frame timer and advances its frame counter when the timer reaches one. */
void tick_enemy_frame_timer(uint32_t enemy)
{
	uint16_t t1 = 0;

	t1 = io_read16(enemy + 0x34u);
	io_write16(enemy + 0x34u, t1 - 1u);
	if (t1 == 1u)
		io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) + 1u);
}

/* Sets up a type 41 object's flags and counters, plays a sound, and starts a timed counter used by the
   game state. */
void spawn_type_41_object_init(uint32_t object)
{
	uint8_t sound_byte = 0;

	io_write8(object + 3u, io_read8(object + 3u) | 0x30u);
	io_write32(object + 0x4Cu, 0x309CCu);
	io_write8(object + 0x13u, 0u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0x86u, 0x40u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	unk_105801 = 0x20u;
	sound_byte = 3u;
	queue_or_play_sound(sound_byte, 0u);
	if ((int8_t)unk_10619D >= 0)
	{
		unk_10619D = 0x30u;
		unk_106184 = 1u;
	}
}

/* Checks sprite collision for the object when its state flag is set, clears its motion fields, and
   returns the hit tile, position, and target slot. */
void check_object_sprite_collision(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint16_t x_position = (uint16_t)*p_x_position;
	uint32_t target_slot = *p_target_slot;
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, y_position = 0;

	if ((io_read8(object + 0x16u) & 4u) == 0u)
		return;
	d6 = 0u;
	r82 = 0u;
	y_position = 0xFFF6u;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &d6, &y_position, &target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry && (uint8_t)r76 == 0xCu && io_read8(target_slot + 0x31u) == 1u)
		io_write8(target_slot + 0x31u, io_read8(target_slot + 0x31u) + 1u);
	io_write16(object, 0u);
	io_write16(object + 2u, 0u);
	io_write16(object + 0x60u, 0u);
	io_write16(object + 6u, 0u);
	io_write16(object + 0x22u, 0u);
	*p_x_position = (*p_x_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_target_slot = target_slot;
}

/* Dispatches on the object's state to either load its type 41 parts or run the empty enemy handler stub. */
uint32_t init_or_update_type_41(uint32_t return_value, uint16_t state, uint32_t object)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		return init_type_41_parts(object);
	case 4:
		skip_enemy_update_step();
		return return_value;
	}
	unreachable();
}

/* Loads type 41 part definitions from a ROM table into the object, sets layer priorities and initial
   scroll offset. */
uint32_t init_type_41_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x4412Au);
	data_pointer = type_41_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 0x80u);
	io_write8(object + 0x86u, 0x80u);
	io_write8(object + 0x106u, 2u);
	io_write8(object + 0x18u, 2u);
	io_write16(object + 0x78u, 0xFE00u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Empty stub function called during the enemy update loop, performs no operation. */
void skip_enemy_update_step(void)
{
}

/* Dispatches a type 41 command: spawns the object on command zero or returns the speed unchanged on
   command four. */
uint32_t dispatch_type_41_command(uint32_t speed, uint16_t command, uint32_t object)
{
	switch ((uint32_t)(int16_t)command)
	{
	case 4:
		skip_enemy_update_step();
		return speed;
	case 0:
		return spawn_type_41_object(object);
	}
	unreachable();
}

/* Sets the object's state byte to one and loads its type 41 parts to spawn it. */
uint32_t spawn_type_41_object(uint32_t object)
{
	io_write8(object + 0x13u, 1u);
	return init_type_41_parts(object);
}

/* Dispatches on the object's state to load its type 50 parts, advance its frame, tick its sub-frame
   timer, or reverse its frame. */
uint32_t init_or_update_type_50(uint32_t return_value, uint16_t state, uint32_t object)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		return init_type_50_parts(object);
	case 4:
		advance_enemy_frame(object);
		return return_value;
	case 8:
		tick_enemy_subframe_timer(object);
		return return_value;
	case 12:
		reverse_enemy_frame(object);
		return return_value;
	}
	unreachable();
}

/* Loads type 50 part definitions from a ROM table into the object and sets its layer priority and speed. */
uint32_t init_type_50_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x441D2u);
	data_pointer = type_50_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0xFu, 8u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Increments the enemy's frame counter, sets its animation flag, and when the counter reaches 0x20
   advances the frame and resets the sub-frame counter. */
void advance_enemy_frame(uint32_t enemy)
{
	io_write8(enemy + 0xFu, io_read8(enemy + 0xFu) + 1u);
	io_write8(enemy + 0x16u, io_read8(enemy + 0x16u) | 1u);
	if (io_read8(enemy + 0xFu) == 0x20u)
	{
		io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) + 1u);
		io_write8(enemy + 0x30u, 0x28u);
	}
}

/* Decrements the enemy's sub-frame counter and advances its frame counter when the counter reaches one. */
void tick_enemy_subframe_timer(uint32_t enemy)
{
	uint8_t t1 = 0;

	t1 = io_read8(enemy + 0x30u);
	io_write8(enemy + 0x30u, t1 - 1u);
	if (t1 == 1u)
		io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) + 1u);
}

/* Decrements the enemy's frame counter, sets its animation flag, and zeroes its position when the
   counter drops below eight. */
void reverse_enemy_frame(uint32_t enemy)
{
	io_write8(enemy + 0xFu, io_read8(enemy + 0xFu) - 1u);
	io_write8(enemy + 0x16u, io_read8(enemy + 0x16u) | 1u);
	if (io_read8(enemy + 0xFu) < 8u)
		io_write16(enemy + 2u, 0u);
}

/* Dispatches on the object's state to spawn its type 51 parts or call the enemy handler stub, then
   checks the group in bounds. */
uint32_t handle_type_51_state(uint32_t result, uint16_t state, uint32_t object)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		result = spawn_type_51_object(object);
		break;
	case 4:
		enemy_handler_stub_two();
		break;
	}
	check_group_in_bounds(object);
	return result;
}

/* Checks whether the group's position lies inside the rectangular bounds from the fixed table. */
void check_group_in_bounds(uint32_t group)
{
	uint32_t bounds = 0;

	bounds = box_0144b6_ADDRESS;
	check_group_bounds(group, bounds);
}

/* Sets the object's byte at offset six to 0x80 and spawns its type 51 parts. */
uint32_t spawn_type_51_object(uint32_t object)
{
	io_write8(object + 6u, 0x80u);
	return spawn_type_51_parts(object);
}

/* Spawns a type 51 enemy, loading its parts from the type table and advancing the object's part counter. */
uint32_t spawn_type_51_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x4423Eu);
	data_pointer = type_51_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	enemy_handler_stub_two();
	return d4;
}

/* Empty stub function called during the enemy update loop, performs no operation. */
void enemy_handler_stub_two(void)
{
}

/* Dispatches on the object's state to spawn its type 51 parts via the alternate spawner or call the
   enemy handler stub, then checks the group in bounds. */
uint32_t handle_type_51_alt_state(uint32_t result, uint16_t state, uint32_t object)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		result = spawn_type_51_alt(object);
		break;
	case 4:
		enemy_handler_stub_two();
		break;
	}
	check_group_in_bounds(object);
	return result;
}

/* Sets the object's state byte to one and its byte at offset six to four, then spawns its type 51 parts. */
uint32_t spawn_type_51_alt(uint32_t object)
{
	io_write8(object + 0x13u, 1u);
	io_write8(object + 6u, 4u);
	return spawn_type_51_parts(object);
}

/* Runs a group's script step, spawning reversed type 51 parts on step zero or playing an idle sound on
   step four, then checks the group is still in bounds. */
uint32_t run_group_spawn_or_idle(uint32_t result, uint16_t script_step, uint32_t group)
{
	switch ((uint32_t)(int16_t)script_step)
	{
	case 0:
		result = spawn_type_51_reversed(group);
		break;
	case 4:
		play_idle_sound();
		break;
	}
	check_group_in_bounds(group);
	return result;
}

/* Sets the object's state, direction, and animation bytes for a reversed or mirrored spawn, then spawns
   its type 51 parts. */
uint32_t spawn_type_51_reversed(uint32_t object)
{
	uint32_t d4 = 0;

	io_write8(object + 0x13u, 2u);
	io_write8(object + 6u, 2u);
	io_write8(object + 0x86u, 2u);
	d4 = spawn_type_51_parts(object);
	io_write8(object + 3u, 0x80u);
	io_write8(object + 0x83u, 0x80u);
	return d4;
}

/* Plays sound 0x55 when the frame counter is zero, otherwise does nothing. */
void play_idle_sound(void)
{
	uint8_t sound_byte = 0;

	if ((unk_104176 & 0x3Fu) != 0u)
		return;
	sound_byte = 0x55u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Dispatches to the correct state handler for the object by looking up the state index in a jump table. */
void dispatch_state_handler_a(uint16_t state, uint32_t object, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_scroll_offset, uint32_t *p_tile_data_table)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_042972, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case init_object_with_preserved_flags_ADDRESS:
		*p_tile_offset = init_object_with_preserved_flags(object);
		return;
	case fire_projectile_ADDRESS:
		fire_projectile(object, p_tile_line, p_scroll_offset);
		return;
	case check_scroll_tile_state_ADDRESS:
		check_scroll_tile_state(object, p_map_base, p_tile_index, p_tile_offset, p_tile_line, p_scroll_offset, p_tile_data_table);
		return;
	case clear_object_animation_frame_ADDRESS:
		clear_object_animation_frame(object);
		return;
	}
}

/* Initializes an object by loading part data from a table and preserving a specific byte's flags from
   the original object. */
uint32_t init_object_with_preserved_flags(uint32_t object)
{
	uint8_t d0 = 0;
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write8(object + 6u, 0x40u);
	io_write32(object + 0x4Cu, 0x454EAu);
	d0 = io_read8(object + 0x61u);
	data_pointer = type_60_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x61u, io_read8(object + 0x61u) | d0);
	return d4;
}

/* Fires a projectile from the object by computing a direction vector at speed 0x400, writing the
   resulting position and motion, and playing sound 10. */
void fire_projectile(uint32_t object, uint32_t *p_speed_and_flags, uint32_t *p_direction_vector)
{
	uint16_t speed_and_flags = (uint16_t)*p_speed_and_flags;
	uint32_t direction_vector = *p_direction_vector;
	uint8_t direction = 0, sound_byte = 0;
	uint16_t d5 = 0;
	uint32_t ignored = 0, x_component = 0, y_component = 0;

	if (io_read8(object + 0x13u) == 0u)
		return;
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	direction = io_read8(object + 0x26u);
	d5 = 0x400u;
	io_write16(object + 0x76u, 0x400u);
	compute_direction_vector(direction, d5, &x_component, &y_component, &ignored);
	r82 = x_component;
	r84 = x_component;
	io_write16(object + 0x78u, (x_component & ~0xFFu) | (r82 & 0xFFu));
	io_write16(object + 0x7Cu, y_component);
	sound_byte = 0xAu;
	r79 = fill_000400_ADDRESS;
	queue_or_play_sound(sound_byte, ignored);
	*p_speed_and_flags = (*p_speed_and_flags & 0xFFFF0000u) | d5;
	*p_direction_vector = x_component;
}

/* When the object is in state one, fetches the scroll tile line and transitions the object to state two,
   three, or five depending on the tile type found. */
void check_scroll_tile_state(uint32_t object, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_scroll_offset, uint32_t *p_tile_data_table)
{
	uint32_t carry = 0;
	uint8_t scroll_flags = 0;
	uint16_t tile_position = 0;

	if (io_read8(object + 0x13u) != 1u)
		return;
	if (io_read8(object + 0x33u) == 0xFFu)
	{
		io_write8(object + 0x60u, io_read8(object + 0x60u) & 0x7Fu);
		io_write8(object + 0x13u, 5u);
		io_write8(object + 0x16u, 0u);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		return;
	}
	scroll_flags = 0u;
	*p_scroll_offset = 0u;
	r84 = 0u;
	tile_position = 0u;
	fetch_scroll_line_simple(scroll_flags, tile_position, object, p_map_base, p_tile_index, p_tile_offset, p_tile_line, p_scroll_offset, p_tile_data_table, &carry);
	if (carry == 0u)
	{
		return;
	}
	if ((uint8_t)*p_tile_index != 4u)
	{
		if ((uint8_t)*p_tile_index == 3u)
		{
			io_write8(object + 0x60u, io_read8(object + 0x60u) & 0x7Fu);
			io_write8(object + 0x13u, 5u);
			io_write8(object + 0x16u, 0u);
			io_write16(object + 0x7Au, 0u);
			io_write16(object + 0x78u, 0u);
			io_write16(object + 0x7Eu, 0u);
			io_write16(object + 0x7Cu, 0u);
			return;
		}
		io_write8(object + 0x60u, io_read8(object + 0x60u) & 0x7Fu);
		io_write8(object + 0x13u, 2u);
		io_write8(object + 0x16u, 0u);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		return;
	}
	io_write8(object + 0x60u, io_read8(object + 0x60u) & 0x7Fu);
	io_write8(object + 0x13u, 3u);
	io_write8(object + 0x16u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
}

/* Clears the object's animation frame word to zero. */
void clear_object_animation_frame(uint32_t object)
{
	io_write16(object + 2u, 0u);
}

/* Initializes a four-segment object on entry or clears its animation frame when active, used for
   multi-part scenery or effects. */
uint32_t update_four_segment_object(uint32_t speed, uint16_t state, uint32_t object)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		return init_four_segment_object(object);
	case 4:
		clear_object_frame_if_active(object);
		return speed;
	}
	unreachable();
}

/* Initializes a four-segment object by setting its sprite size and loading part data from a ROM table. */
uint32_t init_four_segment_object(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write8(object + 6u, 4u);
	io_write32(object + 0x4Cu, 0x44812u);
	data_pointer = part_records_042a94_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	return d4;
}

/* Clears the object's animation frame word to zero only when the global active flag is set. */
void clear_object_frame_if_active(uint32_t object)
{
	if (unk_104317 != 0u)
		io_write16(object + 2u, 0u);
}

/* Initializes a seven-segment object or sets its group formation with spacing and heading, then checks
   the group bounds. */
void update_seven_segment_group(uint16_t state, uint32_t group, uint32_t *p_speed, uint32_t *p_direction, uint32_t *p_formation)
{
	uint32_t direction = *p_direction;
	uint32_t bounds = 0;

	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		*p_speed = init_seven_segment_object(group);
		break;
	case 4:
		set_group_formation(group, &direction, p_formation);
		break;
	}
	bounds = box_0144ce_ADDRESS;
	check_group_bounds(group, bounds);
	*p_direction = (*p_direction & 0xFFFF0000u) | (direction & 0xFFFFu);
}

/* Initializes a seven-segment object by setting sprite sizes and offsets for each segment and loading
   part data from a table. */
uint32_t init_seven_segment_object(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write8(object + 6u, 0x10u);
	io_write8(object + 0x86u, 0x10u);
	io_write8(object + 0x106u, 0x10u);
	io_write8(object + 0x186u, 0x10u);
	io_write8(object + 0x206u, 0x10u);
	io_write8(object + 0x286u, 0x10u);
	io_write32(object + 0x4Cu, 0x4483Eu);
	data_pointer = part_records_042b06_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	return d4;
}

/* Sets up the group's formation offsets and heading, clears the bullet-active flags, and returns the new
   direction and speed. */
void set_group_formation(uint32_t group_object, uint32_t *p_speed, uint32_t *p_direction)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint32_t direction = *p_direction;
	uint8_t direction_2 = 0;
	uint16_t d4 = 0;
	uint32_t d7 = 0, ignored = 0;
	uint8_t t1 = 0;

	io_write16(group_object + 0x264u, 0x38u);
	io_write16(group_object + 0x266u, 8u);
	io_write16(group_object + 0x2E4u, 0x38u);
	io_write16(group_object + 0x2E6u, 8u);
	io_write16(group_object + 0x240u, io_read16(group_object + 0x258u));
	io_write16(group_object + 0x242u, io_read16(group_object + 0x25Au));
	io_write16(group_object + 0x2C0u, io_read16(group_object + 0x2D8u));
	io_write16(group_object + 0x2C2u, io_read16(group_object + 0x2DAu));
	t1 = io_read8(group_object + 0x30u);
	io_write8(group_object + 0x30u, t1 - 1u);
	if (t1 > 1u)
		return;
	io_write8(group_object + 0x26u, io_read8(group_object + 0x26u) + 1u);
	if ((io_read8(group_object + 0x26u) & 3u) == 0u)
	{
		direction_2 = io_read8(group_object + 0x26u);
		speed = 0x3800u;
		compute_direction_vector(direction_2, speed, &direction, &d7, &ignored);
		direction = (int32_t)direction >> 8;
		r84 = direction;
		d7 = (int32_t)d7 >> 8;
		d4 = (uint16_t)direction;
		speed = (uint16_t)d7;
		d7 = (uint16_t)(d7 - 0x10u);
		io_write16(group_object + 0x268u, direction);
		io_write16(group_object + 0x26Au, d7);
		d7 = (uint16_t)(d7 + 8u);
		io_write16(group_object + 0x258u, direction);
		io_write16(group_object + 0x25Au, d7);
		direction = (direction & ~0xFFFFu) | (uint16_t)(direction - io_read16(group_object + 0x240u));
		direction = (direction & ~0xFFFFu) | (uint16_t)(direction << 8);
		r82 = direction;
		io_write16(group_object + 0x240u, direction);
		io_write16(group_object + 0x242u, (d7 - io_read16(group_object + 0x242u)) << 8);
		d4 = (uint16_t)(0u - d4);
		speed = (uint16_t)(0u - speed - 0x10u);
		io_write16(group_object + 0x2E8u, d4);
		io_write16(group_object + 0x2EAu, speed);
		speed += 8u;
		io_write16(group_object + 0x2D8u, d4);
		io_write16(group_object + 0x2DAu, speed);
		d4 = (uint16_t)((uint32_t)(d4 - io_read16(group_object + 0x2C0u)) << 8);
		r76 = d4;
		io_write16(group_object + 0x2C0u, d4);
		speed = (uint16_t)((uint32_t)(speed - io_read16(group_object + 0x2C2u)) << 8);
		r79 = speed;
		io_write16(group_object + 0x2C2u, speed);
		clear_group_bullet_active(group_object);
	}
	io_write8(group_object + 0x30u, 2u);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
	*p_direction = direction;
}

/* Dispatches to the correct state handler for the object by looking up the state index in a jump table. */
void dispatch_object_state_handler_b(uint16_t state, uint32_t object, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_tile_data_table)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0449f6, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case init_object_from_table_ADDRESS:
		init_object_from_table(object);
		return;
	case check_sprite_scroll_state_ADDRESS:
		check_sprite_scroll_state(object, p_scroll_flags, p_map_base, p_tile_index, p_tile_offset, p_tile_line, p_tile_data_table);
		return;
	case advance_object_phase_ADDRESS:
		advance_object_phase(object);
		return;
	case skip_object_state_step_ADDRESS:
		skip_object_state_step();
		return;
	}
}

/* Initializes an object by writing a default state value, setting its animation data and properties from
   a lookup table. */
void init_object_from_table(uint32_t object)
{
	io_write32(object + 0x4Cu, 0x44DF0u);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 2u, start_values_044a2e);
	io_write16(object + 0x60u, rom_044A30);
	io_write8(object + 0x6Eu, rom_044A32);
}

/* When the object is in state one, searches for a nearby active sprite and fetches the scroll tile line,
   then transitions the object based on the tile type found. */
void check_sprite_scroll_state(uint32_t object, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_tile_data_table)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint16_t d7 = 0;
	uint32_t d6 = 0;

	if (io_read8(object + 0x13u) != 1u)
		return;
	*p_scroll_flags = 0u;
	r65 = 0u;
	d6 = 0u;
	d7 = 0u;
	find_nearest_active_sprite((uint16_t)d6, d7, object, p_tile_index, p_tile_line, p_tile_data_table, &zero, &negative, &overflow, &carry, &extend);
	if (carry && (uint8_t)*p_tile_index != 0xBu && (uint8_t)*p_tile_index != 0xFu)
	{
		io_write8(object + 0x60u, io_read8(object + 0x60u) & 0x7Fu);
		io_write8(object + 0x13u, 2u);
		io_write8(object + 0x16u, 0u);
		return;
	}
	fetch_scroll_line_simple((uint8_t)*p_scroll_flags, d7, object, p_map_base, p_tile_index, p_tile_offset, p_tile_line, &d6, p_tile_data_table, &carry);
	if (carry == 0u)
	{
		return;
	}
	if ((uint8_t)*p_tile_index == 4u)
	{
		io_write8(object + 0x60u, io_read8(object + 0x60u) & 0x7Fu);
		io_write8(object + 0x13u, 3u);
		io_write8(object + 0x16u, 0u);
		return;
	}
	if ((uint8_t)*p_tile_index == 3u)
	{
		io_write8(object + 0x60u, io_read8(object + 0x60u) & 0x7Fu);
		io_write8(object + 0x13u, 5u);
		io_write8(object + 0x16u, 0u);
		return;
	}
	io_write8(object + 0x60u, io_read8(object + 0x60u) & 0x7Fu);
	io_write8(object + 0x13u, 2u);
	io_write8(object + 0x16u, 0u);
}

/* Sets the object's animation phase to four, clears its sub-counter, and decrements its phase counter. */
void advance_object_phase(uint32_t object)
{
	io_write8(object + 0x13u, 4u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
}

/* An empty function that does nothing. */
void skip_object_state_step(void)
{
}

/* Dispatches to the correct state handler for the object by looking up the state index in a jump table. */
void dispatch_object_state_handler_c(uint16_t state, uint32_t object, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_tile_data_table)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_044abe, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case check_sprite_scroll_state_ADDRESS:
		check_sprite_scroll_state(object, p_scroll_flags, p_map_base, p_tile_index, p_tile_offset, p_tile_line, p_tile_data_table);
		return;
	case advance_object_phase_ADDRESS:
		advance_object_phase(object);
		return;
	case skip_object_state_step_ADDRESS:
		skip_object_state_step();
		return;
	case setup_object_with_data_table_ADDRESS:
		setup_object_with_data_table(object);
		return;
	}
}

/* Sets up an object by writing a data table address and configuration values into its fields. */
void setup_object_with_data_table(uint32_t object)
{
	io_write32(object + 0x4Cu, 0x44DF0u);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 2u, data_044af6);
	io_write16(object + 0x60u, rom_044AF8);
	io_write8(object + 0x6Eu, rom_044AFA);
}

/* Dispatches a rider object's state to its handler, advancing the phase, setting up start values, or
   checking a simple rider terrain transition. */
void dispatch_rider_state_handler(uint16_t state, uint32_t object, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_number, uint32_t *p_y_distance, uint32_t *p_tile_index, uint32_t *p_tile_data_table)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_044b06, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case advance_object_phase_ADDRESS:
		advance_object_phase(object);
		return;
	case skip_object_state_step_ADDRESS:
		skip_object_state_step();
		return;
	case setup_object_with_start_values_ADDRESS:
		setup_object_with_start_values(object);
		return;
	case check_simple_rider_transition_ADDRESS:
		check_simple_rider_transition(object, p_scroll_flags, p_map_base, p_tile_number, p_y_distance, p_tile_index, p_tile_data_table);
		return;
	}
}

/* Sets up an object using start_values as its data table and writes matching configuration bytes. */
void setup_object_with_start_values(uint32_t object)
{
	io_write32(object + 0x4Cu, 0x44DF0u);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 2u, start_values_044a2e);
	io_write16(object + 0x60u, rom_044A30);
	io_write8(object + 0x6Eu, rom_044A32);
}
