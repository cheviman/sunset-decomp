/**
 *    Name:        objects/types.c
 *    Description: the objects' kinds and their handlers
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    09-12-2026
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
	uint8_t angle_colour_bits = 0, colour_override = 0;
	uint16_t status = 0;
	uint32_t d4 = 0, table_index = 0;

	OBJECT(object)->animations = animation_table_008144_ADDRESS + 0x4u;
	OBJECT(object)->animation = 0u;
	OBJECT(object)->animation_flags = 0u;
	table_index = OBJECT(object)->target_angle;
	colour_override = data_007b42[table_index];
	OBJECT(object)->colour_override = colour_override;
	OBJECT(object + 0x80u)->colour_override = colour_override;
	d4 = OBJECT(object)->angle;
	angle_colour_bits = data_007b46[d4];
	OBJECT(object)->colour_override |= angle_colour_bits;
	OBJECT(object + 0x80u)->colour_override |= angle_colour_bits;
	OBJECT(object)->draw_order = data_007b4e[d4];
	OBJECT(object + 0x80u)->draw_order = data_007b4e[d4];
	status = data_007b56[d4];
	OBJECT(object)->status = status;
	OBJECT(object)->scale = data_007b5e[status];
	OBJECT(object + 0x80u)->scale = data_007b5e[status];
	d4 = (uint16_t)(d4 << 1);
	OBJECT(object)->y_speed = data_007b64[d4 / 2u];
	OBJECT(object)->timer = 0x10u;
	d4 = (uint16_t)(d4 << 1);
	OBJECT(object)->x = data_007b74[d4 / 2u];
	OBJECT(object)->y = rom_007B76[d4 / 2u];
	OBJECT(object)->flags |= 0x80u;
	OBJECT(object + 0x80u)->flags |= 0x80u;
	OBJECT(object)->countdown_byte = 0u;
	OBJECT(object)->state++;
	probe_tile_kind_0_15 = d4;
	return d4;
}

/* Decrements the horse rider's phase timer; when it expires, increments the phase counter, selects the
   next phase duration from a table, and sets the animation trigger flag when the phase reaches 4. */
uint32_t advance_horse_rider_phase(uint32_t default_result, uint32_t object)
{
	uint8_t timer = 0;

	timer = OBJECT(object)->timer;
	OBJECT(object)->timer = timer - 1u;
	if (timer == 1u)
	{
		OBJECT(object)->y_speed = 0;
		OBJECT(object)->state++;
		default_result = OBJECT(object)->target_angle;
		if (scene_subsubstep == 1u)
			default_result = 3u;
		OBJECT(object)->timer = data_007bd4[default_result];
		probe_tile_kind_0_15 = default_result;
		return default_result;
	}
	if (OBJECT(object)->timer == 4u)
		OBJECT(object)->countdown_byte = 1u;
	return default_result;
}

/* Decrements the horse rider's timer and when it expires, increments the phase counter, clears the
   facing bit, sets a negative horizontal speed from a table, and resets the phase timer. */
void start_horse_rider_walk(uint32_t object)
{
	uint8_t timer = 0;

	timer = OBJECT(object)->timer;
	OBJECT(object)->timer = timer - 1u;
	if (timer == 1u)
	{
		OBJECT(object)->state++;
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		OBJECT(object)->y_speed = 0u - data_007b64[OBJECT(object)->angle];
		OBJECT(object)->timer = 0x10u;
	}
}

/* Decrements the horse rider's timer; when it expires, clears the facing direction bit, resets the phase
   counter and horizontal speed, and clears the animation trigger flag. */
void stop_horse_rider_walk(uint32_t object)
{
	uint8_t timer = 0;

	timer = OBJECT(object)->timer;
	OBJECT(object)->timer = timer - 1u;
	if (timer != 1u)
	{
		if (OBJECT(object)->timer == 4u)
			OBJECT(object)->countdown_byte = 0u;
		return;
	}
	OBJECT(object)->flags &= 0x7Fu;
	OBJECT(object + 0x80u)->flags &= 0x7Fu;
	OBJECT(object)->y_speed = 0;
	OBJECT(object)->state = 0u;
	OBJECT(object)->animations &= 0xFFFF0000u;
	OBJECT(object)->animations &= 0xFFFFu;
}

/* Resets the object's footstep timer, clears its animation frame, and plays the footstep start sound. */
void start_footstep_sequence(uint32_t object)
{
	uint8_t sound_byte = 0;

	OBJECT(object)->animation = 1u;
	OBJECT(object)->animation_flags = 0x40u;
	OBJECT(object)->y_speed = 0;
	OBJECT(object)->state--;
	OBJECT(object)->timer = 0x10u;
	OBJECT(object)->countdown_byte = 0u;
	sound_byte = 0x6Fu;
	queue_or_play_sound(sound_byte, 0u);
}

/* Decrements the horse rider's timer and when it expires, clears the facing direction bit, resets the
   phase counter and horizontal speed, without touching the animation trigger. */
void clear_horse_rider_motion(uint32_t object)
{
	uint8_t timer = 0;

	timer = OBJECT(object)->timer;
	OBJECT(object)->timer = timer - 1u;
	if (timer == 1u)
	{
		OBJECT(object)->flags &= 0x7Fu;
		OBJECT(object + 0x80u)->flags &= 0x7Fu;
		OBJECT(object)->state = 0u;
		OBJECT(object)->animations &= 0xFFFF0000u;
		OBJECT(object)->animations &= 0xFFFFu;
	}
}

/* Resets the object's motion state by clearing its movement counters and setting its animation frame. */
void reset_object_motion(uint32_t object)
{
	OBJECT(object)->step++;
	OBJECT(object)->sub_step = 0u;
	OBJECT(object)->animation = 1u;
	OBJECT(object)->animation_flags = 0u;
}

/* Dispatches on the object's child state at offset 0x75 to clear its state, check a window advance, or
   trigger a wave spawn. */
void process_object_child_state(uint32_t object, uint32_t *p_spawn_result, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data_out)
{
	uint32_t y_position = *p_y_position;

	switch ((uint32_t)(int8_t)OBJECT(object)->sub_step)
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
	uint32_t inside_window = 0;
	uint32_t ignored = 0;

	check_group_in_window(group_object, &x_position, &ignored, &inside_window);
	if (inside_window == 0u)
		return x_position;
	OBJECT(group_object)->animation = 0x1Au;
	OBJECT(group_object)->animation_flags = 0u;
	OBJECT(group_object)->sub_step++;
	return x_position;
}

/* When the spawn flag is set, initialises the wave enemies and clears the spawn flag on the wave object
   and its sub-objects, then increments the wave counter. */
void trigger_wave_spawn(uint32_t wave_object, uint32_t *p_spawn_result, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data_out)
{
	uint32_t y_position = *p_y_position;

	if ((OBJECT(wave_object)->animation_flags & 4u) == 0u)
		return;
	initialise_wave_enemies(wave_object, p_spawn_result, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data_out);
	OBJECT(wave_object)->link &= 0xFFFF00FFu;
	OBJECT(wave_object)->animation_flags &= ~4u;
	OBJECT(wave_object + 0x80u)->animation_flags &= ~4u;
	OBJECT(wave_object + 0x100u)->animation_flags &= ~4u;
	OBJECT(wave_object)->sub_step++;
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
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, &ignored);
		switch ((uint32_t)(int8_t)OBJECT(rider)->step)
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
	uint32_t no_ledge_ahead = 0;
	uint32_t ignored = 0;

	check_ledge_ahead(x_position, tile_number, object, p_collision_tile, p_y_distance, &updated_y, &ignored, &no_ledge_ahead);
	if (no_ledge_ahead == 0u)
		OBJECT(object)->mirrored ^= 1u;
	set_object_state_and_advance_timer(object);
	*p_subpixel_pointer = update_object_subpixel_position(object);
	*p_updated_y = (*p_updated_y & 0xFFFF0000u) | (updated_y & 0xFFFFu);
}

/* Checks for a collision at the rider's position, then updates the object's sub-pixel position. */
void rider_collision_update_position(uint8_t tile_number, uint32_t speed, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_subpixel_position)
{
	uint32_t collision_tile = 0, ignored = 0;

	check_collision_apply_state(tile_number, speed, object, p_collision_tile, p_y_distance, &collision_tile, &ignored);
	*p_subpixel_position = update_object_subpixel_position(object);
	*p_target_slot = (*p_target_slot & 0xFFFF0000u) | (collision_tile & 0xFFFFu);
}

/* Reads the object's sub-pixel position pointer, adds the 16-bit velocity deltas to the 32-bit position
   fields, and returns the pointer. */
uint32_t update_object_subpixel_position(uint32_t object)
{
	uint32_t link = 0;
	uint32_t new_x_fraction = 0, new_y_fraction = 0;

	link = OBJECT(object + 0x80u)->link;
	new_x_fraction = OBJECT(object)->x_fixed + ((uint32_t)(int16_t)mem_read16(link + 0x40u) << 8);
	OBJECT(object)->x_fraction = new_x_fraction;
	OBJECT(object)->x = new_x_fraction >> 16;
	new_y_fraction = OBJECT(object)->y_fixed + ((uint32_t)(int16_t)mem_read16(link + 0x42u) << 8);
	OBJECT(object)->y_fraction = new_y_fraction;
	OBJECT(object)->y = new_y_fraction >> 16;
	return link;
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
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
		switch ((uint32_t)(int8_t)OBJECT(rider)->step)
		{
		case 0:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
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
	fetch_x_offset_0_7 = x_position_out;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, &tile_result, p_y_distance, &x_position_out, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = tile_result;
	if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
	{
		OBJECT(object)->action = 7u;
		OBJECT(object)->step = 0u;
	}
	else
	{
		OBJECT(object + 0x80u)->link = (OBJECT(object + 0x80u)->link & 0xFFFFFFu) | ((probe_tile_kind_0_15 & 0xFFu) << 24u);
		OBJECT(object)->sub_step = 0u;
		tile_result = (tile_result & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
		apply_offset_to_position((uint8_t)tile_result, object, *p_target_slot);
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		set_object_state_and_advance_timer(object);
	}
	*p_tile_result = tile_result;
	*p_x_position_out = (*p_x_position_out & 0xFFFF0000u) | (x_position_out & 0xFFFFu);
}

/* Increments the object's timer at offset 0x73, sets the object's state to 0x11, and clears the field at
   offset 0x16. */
void set_object_state_and_advance_timer(uint32_t object)
{
	OBJECT(object)->step++;
	OBJECT(object)->animation = 0x11u;
	OBJECT(object)->animation_flags = 0u;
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

	OBJECT(object)->state = 4u;
	table = part_records_020b20_ADDRESS;
	return spawn_object_with_table(object, table);
}

/* Loads an object from the given table, then sets its animation pointer and initial position offsets. */
uint32_t spawn_object_with_table(uint32_t object, uint32_t table)
{
	uint32_t ignored = 0, parts_remaining = 0;

	load_object_data_from_table(object, &parts_remaining, &ignored, &table);
	OBJECT(object)->animations = 0x2F568u;
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object + 0x80u)->draw_order = 0x40u;
	OBJECT(object)->delay = 0xA0u;
	return parts_remaining;
}

/* Checks sprite and map collisions for a rider, landing on a platform or ground, triggering a jump-off
   sound, or falling off the edge. */
void resolve_rider_action_landing(uint32_t object, uint8_t sr_system, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;
	uint32_t carry = 0, extend = 0;
	uint8_t draw_order = 0, sound_byte = 0;
	uint16_t reduced_x_speed = 0, upward_speed = 0, y_position_2 = 0;
	uint32_t ignored = 0, ignored_2 = 0, x_accel = 0, x_speed = 0, y_position = 0, y_position_3 = 0, y_speed = 0;
	uint16_t stack = 0, saved_probe_tile_kind_0 = 0;

	set_object_speeds(object, &x_speed, &y_speed, &x_accel, &tile_number);
	probe_y_0_15 = y_speed;
	second_probe_x_0_15 = x_accel;
	probe_tile_number_8_15 = tile_number;
	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
	if (OBJECT(object)->animation == 1u || (OBJECT(object)->y_speed < 0 && OBJECT(object)->y_speed <= -0x500))
	{
		y_position_2 = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_map_direction((uint16_t)x_speed, y_position_2, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	}
	else
		update_sprite_frame_counter(y_position, object);
	y_position = (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = y_position;
	y_position_3 = (uint16_t)((tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u));
	check_sprite_collision(tile_number, object, sr_system, p_collision_tile, p_y_distance, &y_position, &y_position_3, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry && (uint8_t)probe_tile_kind_0_15 == 3u)
		OBJECT(object)->x_speed = 0;
	if (OBJECT(object)->y_speed >= 0)
	{
		*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
		*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
		return;
	}
	y_position = (uint16_t)x_speed;
	fetch_x_offset_0_7 = y_position;
	y_position_3 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, object, sr_system, p_collision_tile, p_y_distance, &y_position, &y_position_3, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
	{
		*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
		*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 != 0xBu)
	{
		if ((uint8_t)probe_tile_kind_0_15 >= 8u)
		{
			*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
			*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
			return;
		}
		if ((uint8_t)probe_tile_kind_0_15 == 3u)
		{
			saved_probe_tile_kind_0 = probe_tile_kind_0_15;
			stack = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			y_position = (uint16_t)x_speed;
			fetch_x_offset_0_7 = y_position;
			y_position_3 = (uint16_t)(probe_y_0_15 - 8u);
			check_sprite_collision(tile_number, object, sr_system, p_collision_tile, p_y_distance, &y_position, &y_position_3, p_target_slot, &carry, &extend);
			if (carry && (uint8_t)*p_collision_tile == 3u)
			{
				*p_collision_tile = (int16_t)saved_probe_tile_kind_0;
				probe_tile_kind_0_15 = *p_collision_tile;
				*p_y_distance = (int16_t)stack;
				ground_distance_0_7 = *p_y_distance;
				*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
				*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
				return;
			}
			*p_collision_tile = (int16_t)saved_probe_tile_kind_0;
			probe_tile_kind_0_15 = *p_collision_tile;
			*p_y_distance = (int16_t)stack;
			ground_distance_0_7 = *p_y_distance;
		}
	}
	if ((uint8_t)probe_tile_kind_0_15 == 4u)
	{
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		OBJECT(object)->state = 5u;
		OBJECT(object)->animation = 2u;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object + 0x80u)->flags |= 0x80u;
		*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
		*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
		return;
	}
	if ((probe_tile_kind_0_15 & 0x400u) != 0u && OBJECT(object)->animation != 1u && OBJECT(object)->y_speed > -0x500)
	{
		*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
		*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
		return;
	}
	OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	if (OBJECT(object)->animation != 1u)
	{
		OBJECT(object)->animation = 1u;
		OBJECT(object)->animation_flags = 0u;
		sound_byte = 0x1Au;
		queue_or_play_sound(sound_byte, 0u);
	}
	reduced_x_speed = (uint16_t)((int16_t)OBJECT(object)->x_speed >> 2);
	fetch_x_offset_0_7 = reduced_x_speed;
	OBJECT(object)->x_speed = reduced_x_speed;
	upward_speed = (uint16_t)(0u - OBJECT(object)->y_speed);
	if (upward_speed >= 0x80u)
	{
		OBJECT(object)->y_speed = (int16_t)upward_speed >> 1;
		OBJECT(object)->y_acceleration = -0x40;
		*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
		*p_y_position = (*p_y_position & 0xFFFF0000u) | reduced_x_speed;
		return;
	}
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	OBJECT(object + 0x80u)->flags |= 0x80u;
	OBJECT(object)->combat |= 0x10u;
	OBJECT(object)->state++;
	y_position = (uint16_t)x_speed;
	fetch_x_offset_0_7 = y_position;
	y_position_3 = (uint16_t)probe_y_0_15;
	check_map_collision(tile_number, object, p_collision_tile, p_y_distance, &y_position, &y_position_3, p_target_slot);
	probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFF00u) | (*p_collision_tile & 0xFF00u);
	draw_order = 0x40u;
	if ((probe_tile_kind_0_15 & 0x800u) != 0u)
		draw_order = 0x10u;
	OBJECT(object)->draw_order = draw_order;
	OBJECT(object + 0x80u)->draw_order = draw_order;
	OBJECT(object + 0x80u)->colour = (OBJECT(object + 0x80u)->colour & 0x9Fu) | 0x20u;
	if (OBJECT(object)->delay > 0x50u)
	{
		*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
		*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
		return;
	}
	OBJECT(object)->animation = 3u;
	OBJECT(object)->animation_flags = 0u;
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
	if ((int8_t)OBJECT(object)->angle < 0)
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
	uint16_t delay = 0;

	if (OBJECT(object)->animation != 3u && OBJECT(object)->delay <= 0x50u)
	{
		OBJECT(object)->animation = 3u;
		OBJECT(object)->animation_flags = 0u;
	}
	delay = OBJECT(object)->delay;
	OBJECT(object)->delay = delay - 1u;
	if (delay == 1u)
	{
		OBJECT(object)->state = 8u;
		OBJECT(object)->combat &= 0xEFu;
	}
}

/* Sets the object's visibility flag and clears its animation state and frame counter. */
void set_object_visible(uint32_t object)
{
	OBJECT(object)->flags |= 0x80u;
	OBJECT(object + 0x80u)->flags &= 0x7Fu;
	OBJECT(object)->animation = 0u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->state = 1u;
}

/* An empty function body that does nothing. */
void skip_rider_action_step(void)
{
}

/* Resets the object's position and velocity fields to zero when the flag at offset 0x96 is set. */
void reset_sprite_position_if_flagged(uint32_t object)
{
	if ((OBJECT(object + 0x80u)->animation_flags & 4u) == 0u)
		return;
	OBJECT(object)->sprite_control = 0u;
	OBJECT(object)->flags = 0u;
	OBJECT(object)->contact_mask = 0u;
	OBJECT(object)->rest_y = 0u;
	OBJECT(object)->draw_order = 0u;
	OBJECT(object)->frame_extra = 0u;
	OBJECT(object)->status = 0u;
}

/* Sets the object's speeds and sprite frame, flags it as an explosion with fixed animation and position
   fields, and plays a sound. */
void enter_explosion_state(uint32_t object, uint32_t *p_y_speed, uint32_t *p_count)
{
	uint8_t sound_byte = 0;
	uint32_t count = 0, ignored = 0, tile_number = 0, x_accel = 0, y_speed = 0;

	set_object_speeds(object, &ignored, &y_speed, &x_accel, &tile_number);
	probe_y_0_15 = y_speed;
	second_probe_x_0_15 = x_accel;
	probe_tile_number_8_15 = tile_number;
	count = update_sprite_frame_counter(count, object);
	OBJECT(object)->flags |= 0x80u;
	OBJECT(object + 0x80u)->flags |= 0x80u;
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object + 0x80u)->draw_order = 0x40u;
	OBJECT(object)->contact_mask |= 0x30u;
	OBJECT(object)->animations = 0x309CCu;
	OBJECT(object)->animation = 0u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->state++;
	screen_flash_timer = 0x20u;
	sound_byte = 3u;
	queue_or_play_sound(sound_byte, 0u);
	if ((int8_t)shake_timer >= 0)
	{
		shake_timer = 0x30u;
		shake_phase = 1u;
	}
	*p_y_speed = (*p_y_speed & 0xFFFF0000u) | (tile_number & 0xFFFFu);
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
}

/* Resets the object's position and velocity fields to zero when the state flag at offset 0x16 is set. */
void reset_sprite_position_if_state(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->sprite_control = 0u;
		OBJECT(object)->flags = 0u;
		OBJECT(object)->contact_mask = 0u;
		OBJECT(object)->rest_y = 0u;
		OBJECT(object)->draw_order = 0u;
		OBJECT(object)->frame_extra = 0u;
		OBJECT(object)->status = 0u;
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
		ground_distance_0_7 = y_distance;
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
	uint16_t frame_countdown = 0;

	if ((int16_t)mem_read16(object + 0x50u) < 0x160)
	{
		mem_write8(object + 2u, mem_read8(object + 2u) & ~2u);
		frame_countdown = mem_read16(object + 0x34u);
		mem_write16(object + 0x34u, frame_countdown - 1u);
		if (frame_countdown == 1u)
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
	uint16_t frame_distance = 0;
	uint32_t ignored = 0, object_x_speed = 0, target_slot = 0, x_speed = 0, y_position = 0, y_speed = 0;
	uint16_t object_frame = 0, target_frame = 0;

	if ((mem_read8(object + 0x16u) & 4u) == 0u)
		return;
	set_object_speeds(object, &x_speed, &y_speed, &ignored, &tile_number);
	object_x_speed = (uint16_t)x_speed;
	fetch_x_offset_0_7 = object_x_speed;
	y_position = (uint16_t)y_speed;
	check_sprite_collision(tile_number, object, sr_system, &collision_tile, &y_distance, &object_x_speed, &y_position, &target_slot, &carry, &extend);
	if (carry == 0u || (uint8_t)collision_tile != 0xBu)
	{
		mem_write16(object, 0u);
		mem_write16(object + 2u, 0u);
		mem_write16(object + 0x60u, 0u);
		mem_write16(object + 6u, 0u);
		mem_write16(object + 0x22u, 0u);
		return;
	}
	object_frame = mem_read16(object + 0x50u);
	target_frame = mem_read16(target_slot + 0x50u) + 0x80u;
	frame_distance = (uint16_t)(target_frame - object_frame);
	if (target_frame < object_frame)
		frame_distance = (uint16_t)(0u - frame_distance);
	if (frame_distance > 0x20u || mem_read8(target_slot + 0x31u) != 1u)
	{
		mem_write16(object, 0u);
		mem_write16(object + 2u, 0u);
		mem_write16(object + 0x60u, 0u);
		mem_write16(object + 6u, 0u);
		mem_write16(object + 0x22u, 0u);
		return;
	}
	mem_write8(target_slot + 0x31u, mem_read8(target_slot + 0x31u) + 1u);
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
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = 0x304E6u;
	data_pointer = part_records_021738_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 0x80u;
	OBJECT(object)->state++;
	return parts_remaining;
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
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = 0x30570u;
	data_pointer = part_records_021738_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 2u;
	OBJECT(object)->state++;
	return parts_remaining;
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
	OBJECT(boss)->animations = 0x30CCEu;
	return load_object_parts(boss);
}

/* Loads object data from the parts table, sets the object's position fields, updates a global counter,
   and plays a sound. */
uint32_t load_object_parts(uint32_t object)
{
	uint8_t sound_byte = 0;
	uint32_t ignored = 0, parts_remaining = 0, table_pointer = 0;

	table_pointer = part_records_0217cc_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &table_pointer);
	OBJECT(object)->draw_order = 0x80u;
	OBJECT(object + 0x80u)->draw_order = 0x80u;
	screen_flash_timer = 0x20u;
	OBJECT(object)->state++;
	sound_byte = 3u;
	queue_or_play_sound(sound_byte, table_pointer);
	return parts_remaining;
}

/* Clears the object's position, speed and animation fields to zero when its flag bit is set. */
void clear_object_if_flagged(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->sprite_control = 0u;
		OBJECT(object)->flags = 0u;
		OBJECT(object)->contact_mask = 0u;
		OBJECT(object)->rest_y = 0u;
		OBJECT(object)->draw_order = 0u;
		OBJECT(object)->frame_extra = 0u;
		OBJECT(object)->status = 0u;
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
	OBJECT(object)->animations = 0x30FD0u;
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
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = 0x312D2u;
	data_pointer = type_16_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->state++;
	return parts_remaining;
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
	OBJECT(object)->colour_override = 0x29u;
	OBJECT(object + 0x100u)->colour_override = 0x2Cu;
	OBJECT(object + 0x180u)->colour_override = 0x29u;
	OBJECT(object + 0x200u)->colour_override = 0x29u;
	OBJECT(object + 0x80u)->colour_override = 0x31u;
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
	OBJECT(object)->colour_override = 0x2Au;
	OBJECT(object + 0x100u)->colour_override = 0x2Cu;
	OBJECT(object + 0x180u)->colour_override = 0x2Au;
	OBJECT(object + 0x200u)->colour_override = 0x2Au;
	OBJECT(object + 0x80u)->colour_override = 0x31u;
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
	OBJECT(object)->state++;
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
	uint32_t ignored = 0, parts_remaining = 0, table_pointer = 0;

	OBJECT(object)->animations = 0x321FAu;
	table_pointer = dark_horse_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &table_pointer);
	set_object_initial_direction(object, table_pointer);
	OBJECT(object)->state++;
	start_boss_appearance(object);
	return parts_remaining;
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
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = 0x33F12u;
	OBJECT(object)->animation = 7u;
	OBJECT(object)->scale = 0x30u;
	data_pointer = type_45_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object)->state++;
	OBJECT(object)->x_speed = -0x100;
	OBJECT(object)->y_speed = 0xE0;
	return parts_remaining;
}

/* Decrements a timer byte at offset 0x0F when a flag is set, and triggers a state transition by
   resetting position and velocity values when the timer expires. */
void handle_object_timer_decay(uint32_t object)
{
	if ((vblank_count & 1u) != 0u)
	{
		OBJECT(object)->animation_flags |= 1u;
		OBJECT(object)->scale--;
		if (OBJECT(object)->scale <= 0x20u)
		{
			OBJECT(object)->x_acceleration = -8;
			OBJECT(object)->y_speed = 0x20;
			OBJECT(object)->draw_order = 8u;
			OBJECT(object)->state++;
		}
	}
}

/* Clamps the object's vertical speed at offset 0x78 to a minimum threshold and resets its velocity at
   offset 0x7A when the limit is reached. */
void clamp_object_vertical_speed(uint32_t object)
{
	if (OBJECT(object)->x_speed < -0x200)
	{
		OBJECT(object)->x_speed = -0x200;
		OBJECT(object)->x_acceleration = 0;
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
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = 0x33F12u;
	OBJECT(object)->animation = 8u;
	data_pointer = type_46_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 0x80u;
	OBJECT(object)->state++;
	OBJECT(object)->y_acceleration = -0x40;
	return parts_remaining;
}

/* Checks the enemy's facing and position; resets the facing and walk state when the enemy goes too far
   off screen or needs to turn around. */
void check_enemy_facing_flip(uint32_t enemy)
{
	if (OBJECT(enemy)->y_speed < -0x700)
	{
		OBJECT(enemy)->y_speed = -0x700;
		OBJECT(enemy)->y_acceleration = 0;
	}
	if ((int16_t)OBJECT(enemy)->y < 0x10)
	{
		OBJECT(enemy)->flags |= 0x20u;
		clear_object_walk_flags(enemy);
		OBJECT(enemy)->y = 0x10u;
		OBJECT(enemy)->y_speed = 0x300;
		OBJECT(enemy)->y_acceleration = -0x40;
		OBJECT(enemy)->state++;
	}
}

/* Clamps the object's vertical position at offset 0x7C and resets its velocity when below a limit, and
   zeroes a value at offset 0x02 when the value at offset 0x54 becomes negative. */
void clamp_physics_vertical_bounds(uint32_t object)
{
	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
	if ((int16_t)OBJECT(object)->y < 0)
	{
		OBJECT(object)->flags = 0u;
		OBJECT(object)->contact_mask = 0u;
	}
}

/* Plays a heavy pain sound when the enemy's state is a specific value, otherwise plays a normal pain
   sound. */
void enemy_pain_sound(uint32_t enemy)
{
	uint8_t sound_byte = 0;

	if (OBJECT(enemy)->kind == 0xCEu)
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
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->draw_order = 8u;
	OBJECT(object)->animation = 0x1Cu;
	OBJECT(object)->animations = 0x38F64u;
	data_pointer = type_minus_62_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->state++;
	return parts_remaining;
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
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = 0x38F64u;
	OBJECT(object)->animation = 0x12u;
	data_pointer = type_minus_46_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 2u;
	OBJECT(object + 0x80u)->draw_order = 2u;
	OBJECT(object + 0x100u)->draw_order = 2u;
	OBJECT(object + 0x180u)->draw_order = 2u;
	OBJECT(object)->x -= 6u;
	shared_object = object;
	OBJECT(object)->state++;
	return parts_remaining;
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
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = 0x38F64u;
	OBJECT(object)->animation = 0x1Du;
	data_pointer = type_minus_67_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 8u;
	OBJECT(object)->state++;
	return parts_remaining;
}

/* Steps the object's animation back one frame, clears specific animation and state flags, and clears the
   object's data. */
void reset_object_parts(uint32_t object)
{
	OBJECT(object)->state--;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object)->combat &= 0xDFu;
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
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = 0x38F64u;
	OBJECT(object)->animation = 0x20u;
	data_pointer = type_minus_73_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->state++;
	return parts_remaining;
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
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = 0x42C02u;
	data_pointer = type_2_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->state++;
	return parts_remaining;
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
	OBJECT(object)->colour_override = 0xA5u;
	OBJECT(object + 0x80u)->colour_override = 0xA5u;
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
	OBJECT(object)->colour_override = 0xA6u;
	OBJECT(object + 0x80u)->colour_override = 0xA6u;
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
	OBJECT(object)->colour_override = 0xA7u;
	OBJECT(object + 0x80u)->colour_override = 0xA7u;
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
	uint32_t ignored = 0, parts_remaining = 0, table_pointer = 0;

	OBJECT(object)->animations = 0x42D66u;
	table_pointer = type_9_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &table_pointer);
	OBJECT(object)->state++;
	sound_byte = 0x11u;
	queue_or_play_sound(sound_byte, table_pointer);
	return parts_remaining;
}

/* When the object's random timer has expired, clears it, generates a new seed, and sets a random
   direction value. */
void reset_object_random_timer(uint32_t seed, uint32_t object)
{
	if (OBJECT(object)->script_end != 0u)
	{
		OBJECT(object)->script_end = 0u;
		seed = generate_random_seed(seed);
		OBJECT(object)->frame_time = (seed & 3u) + 1u;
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
	OBJECT(object)->colour_override = 0x3Bu;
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
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = 0x42E3Cu;
	data_pointer = type_31_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 2u;
	OBJECT(object)->state++;
	return parts_remaining;
}

/* Increments the object's timer, sets its action byte to 0x48 and state to 1, then plays the explosion
   sound. */
void trigger_type_38_explosion(uint32_t object)
{
	uint8_t sound_byte = 0;

	if (camera_stopped == 0u)
		return;
	OBJECT(object)->state++;
	OBJECT(object)->timer = 0x48u;
	OBJECT(object)->animation = 1u;
	OBJECT(object)->animation_flags = 0u;
	sound_byte = 0x13u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Decrements the object's delay counter; when it expires, increments the part counter, generates a new
   random delay, and resets state flags. */
void update_object_delay_timer(uint32_t seed, uint32_t object)
{
	uint8_t timer = 0;

	timer = OBJECT(object)->timer;
	OBJECT(object)->timer = timer - 1u;
	if (timer == 1u)
	{
		OBJECT(object)->state++;
		seed = generate_random_seed(seed);
		OBJECT(object)->timer = (seed & 0x3Fu) + 0x40u;
		OBJECT(object)->animation = 0u;
		OBJECT(object)->animation_flags = 0u;
	}
}

/* Decrements the object's timer byte at offset 0x30 and sets a flag at offset 0x31 when the timer
   reaches one. */
void type_31_tick_timer(uint32_t object)
{
	uint8_t timer = 0;

	timer = OBJECT(object)->timer;
	OBJECT(object)->timer = timer - 1u;
	if (timer == 1u)
		OBJECT(object)->state = 1u;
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
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = 0x42EB6u;
	data_pointer = type_35_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 2u;
	OBJECT(object + 0x80u)->draw_order = 2u;
	OBJECT(object)->state++;
	return parts_remaining;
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
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = 0x4302Cu;
	OBJECT(object)->sprite_zoom_y = 0x40u;
	OBJECT(object)->sprite_zoom_x = 0x40u;
	data_pointer = part_records_041528_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 4u;
	OBJECT(object)->state++;
	return parts_remaining;
}

/* Plays a sound effect from the scenery's sound table when the scenery's sound timer expires, advancing
   the sound index and resetting the timer. */
uint32_t update_scenery_sound(uint32_t return_value, uint32_t scenery)
{
	uint16_t sprite_zoom_x = 0;
	uint8_t delay_byte = 0;

	if (camera_stopped == 0u)
	{
		OBJECT(scenery)->flags = 0u;
		OBJECT(scenery)->contact_mask = 0u;
		return return_value;
	}
	delay_byte = OBJECT(scenery)->delay_byte;
	OBJECT(scenery)->delay_byte = delay_byte - 1u;
	if (delay_byte <= 1u)
	{
		fetch_x_offset_16_31 = 0u;
		return_value = OBJECT(scenery)->counter;
		fetch_x_offset_0_7 = return_value;
		sprite_zoom_x = scale_table[scale_steps_041348[return_value]];
		OBJECT(scenery)->sprite_zoom_y = 0x40u;
		OBJECT(scenery)->sprite_zoom_x = sprite_zoom_x;
		OBJECT(scenery)->counter++;
		OBJECT(scenery)->counter &= 0x1Fu;
		OBJECT(scenery)->delay_byte = 2u;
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
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = 0x4304Eu;
	OBJECT(object)->sprite_zoom_y = 0x40u;
	OBJECT(object)->sprite_zoom_x = 0x40u;
	data_pointer = part_records_041528_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 4u;
	OBJECT(object)->state++;
	OBJECT(object)->timer = 0x80u;
	return parts_remaining;
}

/* Decrements the scenery's position and sound timers, playing a sound and resetting the sound timer when
   it expires, and stopping the scenery when either timer reaches zero. */
uint32_t update_scenery_position_timer(uint32_t return_value, uint32_t scenery)
{
	uint16_t sprite_zoom_x = 0;
	uint8_t timer = 0, delay_byte = 0;

	if ((int16_t)OBJECT(scenery)->x < 0x80)
	{
		OBJECT(scenery)->flags = 0u;
		OBJECT(scenery)->contact_mask = 0u;
		return return_value;
	}
	timer = OBJECT(scenery)->timer;
	OBJECT(scenery)->timer = timer - 1u;
	if (timer == 1u)
	{
		OBJECT(scenery)->flags = 0u;
		OBJECT(scenery)->contact_mask = 0u;
		return return_value;
	}
	delay_byte = OBJECT(scenery)->delay_byte;
	OBJECT(scenery)->delay_byte = delay_byte - 1u;
	if (delay_byte <= 1u)
	{
		fetch_x_offset_16_31 = 0u;
		return_value = OBJECT(scenery)->counter;
		fetch_x_offset_0_7 = return_value;
		sprite_zoom_x = scale_table[scale_steps_041348[return_value]];
		OBJECT(scenery)->sprite_zoom_y = 0x40u;
		OBJECT(scenery)->sprite_zoom_x = sprite_zoom_x;
		OBJECT(scenery)->counter++;
		OBJECT(scenery)->counter &= 0x1Fu;
		OBJECT(scenery)->delay_byte = 2u;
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
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = 0x43070u;
	data_pointer = type_17_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->state++;
	return parts_remaining;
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
	OBJECT(object)->animations = 0x43660u;
	setup_type_21_object(object, p_count, p_child_result);
}

/* Sets up a type 21 object with four child positions, loads its parts, and updates child object
   positions. */
void setup_type_21_object(uint32_t object, uint32_t *p_count, uint32_t *p_child_result)
{
	uint32_t data_pointer = 0, ignored = 0;

	data_pointer = part_records_041b40_ADDRESS;
	load_object_data_from_table(object, p_count, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 1u;
	OBJECT(object + 0x80u)->draw_order = 1u;
	OBJECT(object + 0x100u)->draw_order = 1u;
	OBJECT(object + 0x180u)->draw_order = 1u;
	OBJECT(object)->sprite_offset_x = -0xC0;
	OBJECT(object + 0x80u)->sprite_offset_x = -0x40;
	OBJECT(object + 0x100u)->sprite_offset_x = 0x40;
	OBJECT(object + 0x180u)->sprite_offset_x = 0xC0;
	OBJECT(object)->state++;
	*p_child_result = update_child_object_positions(object);
}

/* Updates a type 21 object's position by adding a velocity offset, wrapping horizontally, and updating
   its children. */
uint32_t update_type_21_object_position(uint32_t object)
{
	uint32_t scroll_offset_x = 0;
	uint32_t new_x_fixed = 0;

	OBJECT(object)->y += layer_a_moved_y;
	scroll_offset_x = (uint16_t)layer_a_moved_x;
	new_x_fixed = OBJECT(object)->x_fixed + (0u - ((int32_t)((scroll_offset_x << 16) | (scroll_offset_x >> 16)) >> 6));
	OBJECT(object)->x_fraction = new_x_fixed;
	OBJECT(object)->x = new_x_fixed >> 16;
	OBJECT(object)->x &= 0x1FFu;
	return update_child_object_positions(object);
}

/* Iterates over child objects starting at offset 0x21, setting each one's position to the parent's
   position plus a per-child offset, stepping by 0x80 bytes per child. */
uint32_t update_child_object_positions(uint32_t object)
{
	uint32_t count = 0, object_2 = 0;
	uint16_t parts_remaining = 0;

	object_2 = object;
	fetch_x_offset_16_31 = 0u;
	count = OBJECT(object_2)->parts;
	count = (uint16_t)(count - 1u);
	do
	{
		OBJECT(object_2)->sprite_x = (OBJECT(object)->x + OBJECT(object_2)->sprite_offset_x) & 0x1FFu;
		OBJECT(object_2)->sprite_y = OBJECT(object)->y + OBJECT(object_2)->sprite_offset_y;
		parts_remaining = count - 1u;
		count = parts_remaining;
		object_2 += 0x80u;
	} while (parts_remaining != 0xFFFFu);
	fetch_x_offset_0_7 = count;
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
	OBJECT(object)->animations = 0x43688u;
	setup_type_21_object(object, p_count, p_child_result);
}

/* Advances the object's scroll offset by the global delta and wraps its horizontal position, then
   updates child object positions. */
uint32_t update_object_scroll_offset(uint32_t object)
{
	uint32_t scroll_offset_x = 0;
	uint32_t new_x_fixed = 0;

	OBJECT(object)->y += layer_b_moved_y;
	scroll_offset_x = layer_b_moved_x;
	new_x_fixed = OBJECT(object)->x_fixed + (0u - ((int32_t)((scroll_offset_x << 16) | (scroll_offset_x >> 16)) >> 7));
	OBJECT(object)->x_fraction = new_x_fixed;
	OBJECT(object)->x = new_x_fixed >> 16;
	OBJECT(object)->x &= 0x1FFu;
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
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = 0x434E4u;
	data_pointer = type_22_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 0x80u;
	OBJECT(object + 0x80u)->draw_order = 0x80u;
	OBJECT(object + 0x100u)->draw_order = 0x80u;
	OBJECT(object)->state++;
	OBJECT(object)->x_speed = -0x600;
	return parts_remaining;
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
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = 0x434E4u;
	data_pointer = type_23_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 0x80u;
	OBJECT(object + 0x80u)->draw_order = 0x80u;
	OBJECT(object)->state++;
	OBJECT(object)->x_speed = -0x600;
	return parts_remaining;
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
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = 0x4353Eu;
	OBJECT(object)->sprite_mirror = 1u;
	data_pointer = type_24_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 2u;
	OBJECT(object + 0x80u)->draw_order = 2u;
	OBJECT(object + 0x100u)->draw_order = 2u;
	if (OBJECT(object)->y <= 0x90u)
	{
		OBJECT(object)->draw_order = 0x20u;
		OBJECT(object + 0x80u)->draw_order = 0x20u;
		OBJECT(object + 0x100u)->draw_order = 0x20u;
		if (stage_number == 4u)
		{
			OBJECT(object)->draw_order = 0x40u;
			OBJECT(object + 0x80u)->draw_order = 0x40u;
			OBJECT(object + 0x100u)->draw_order = 0x40u;
			OBJECT(object)->flags &= 0xDFu;
		}
	}
	OBJECT(object)->state++;
	return parts_remaining;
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

	OBJECT(object)->animations = 0x43598u;
	data_pointer = type_25_parts_ADDRESS;
	load_object_data_from_table(object, p_speed_x, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 2u;
	if (stage_number == 4u)
		OBJECT(object)->flags &= 0xDFu;
	OBJECT(object)->state++;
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
	uint8_t countdown_byte = 0;

	if ((uint8_t)OBJECT(object)->countdown < 2u)
	{
		countdown_byte = OBJECT(object)->countdown_byte;
		OBJECT(object)->countdown_byte = countdown_byte - 1u;
		if (countdown_byte <= 1u)
		{
			OBJECT(object)->countdown = (OBJECT(object)->countdown & 0xFF00u) | ((uint8_t)OBJECT(object)->countdown + 1u & 0xFFu);
			OBJECT(object)->countdown_byte = 0x38u;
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
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = 0x435A8u;
	data_pointer = type_26_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 2u;
	OBJECT(object)->x_speed = -0x200;
	if (stage_number == 4u)
	{
		OBJECT(object)->x_speed = -0x200;
		OBJECT(object)->flags &= 0xDFu;
	}
	OBJECT(object)->state++;
	return parts_remaining;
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
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = 0x436C8u;
	OBJECT(object)->sprite_mirror = 1u;
	data_pointer = type_30_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 8u;
	OBJECT(object + 0x80u)->draw_order = 8u;
	OBJECT(object + 0x100u)->draw_order = 8u;
	OBJECT(object + 0x180u)->draw_order = 8u;
	OBJECT(object + 0x200u)->draw_order = 8u;
	OBJECT(object + 0x280u)->draw_order = 8u;
	OBJECT(object + 0x300u)->draw_order = 8u;
	OBJECT(object + 0x380u)->draw_order = 8u;
	OBJECT(object)->state++;
	return parts_remaining;
}

/* When the clear flag is set, increments the object's timer and clears bit 4 from several animation
   fields, then computes the camera scroll position. */
void update_camera_clear_anim_flag(uint32_t flags, uint32_t *p_value, uint32_t *p_extra, uint32_t *p_extra_two, uint32_t *p_extra_three, uint32_t *p_extra_four, uint32_t *p_y_position, uint32_t *p_object, uint32_t *p_extra_six)
{
	uint32_t object = *p_object;

	if (boss_active == 0u)
	{
		OBJECT(object)->state++;
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		OBJECT(object + 0x100u)->animation_flags &= ~4u;
		OBJECT(object + 0x180u)->animation_flags &= ~4u;
		OBJECT(object + 0x200u)->animation_flags &= ~4u;
		OBJECT(object + 0x280u)->animation_flags &= ~4u;
		OBJECT(object + 0x300u)->animation_flags &= ~4u;
		OBJECT(object + 0x380u)->animation_flags &= ~4u;
	}
	*p_object = object;
	compute_camera_scroll_position(flags, p_value, p_extra, p_extra_two, p_extra_three, p_extra_four, p_y_position, p_object, p_extra_six);
}

/* When the rider dismount flag is active, increments the object's timer, sets its facing and clears its
   animation, then computes the camera scroll position. */
void update_camera_rider_dismount(uint32_t flags, uint32_t *p_value, uint32_t *p_extra, uint32_t *p_extra_two, uint32_t *p_extra_three, uint32_t *p_extra_four, uint32_t *p_y_position, uint32_t *p_object, uint32_t *p_extra_six)
{
	uint32_t object = *p_object;

	if (scene_step != 0u && OBJECT(object)->part_animation == 0x48u && OBJECT(object)->frame_time == 1u)
	{
		OBJECT(object)->state++;
		OBJECT(object)->animation = 2u;
		OBJECT(object)->animation_flags = 0u;
	}
	*p_object = object;
	compute_camera_scroll_position(flags, p_value, p_extra, p_extra_two, p_extra_three, p_extra_four, p_y_position, p_object, p_extra_six);
}

/* When the object's mount flag is set, increments its timer and sets its animation speed, then computes
   the camera scroll position. */
void update_camera_rider_mount(uint32_t flags, uint32_t *p_value, uint32_t *p_extra, uint32_t *p_extra_two, uint32_t *p_extra_three, uint32_t *p_extra_four, uint32_t *p_y_position, uint32_t *p_object, uint32_t *p_extra_six)
{
	if ((OBJECT(*p_object)->animation_flags & 4u) == 0u)
	{
		compute_camera_scroll_position(flags, p_value, p_extra, p_extra_two, p_extra_three, p_extra_four, p_y_position, p_object, p_extra_six);
		return;
	}
	OBJECT(*p_object)->state++;
	OBJECT(*p_object)->y_speed = 0x80;
	compute_camera_scroll_position(flags, p_value, p_extra, p_extra_two, p_extra_three, p_extra_four, p_y_position, p_object, p_extra_six);
}

/* Computes the camera scroll position for the object, incrementing a counter and clearing a word field
   when the object's field at 0x54 has reached 0x180. */
void scroll_object_or_compute_camera(uint32_t flags, uint32_t *p_scroll_x, uint32_t *p_scroll_extra, uint32_t *p_scroll_extra_two, uint32_t *p_scroll_extra_three, uint32_t *p_scroll_extra_four, uint32_t *p_y_position, uint32_t *p_object, uint32_t *p_extra)
{
	if (OBJECT(*p_object)->y < 0x180u)
	{
		compute_camera_scroll_position(flags, p_scroll_x, p_scroll_extra, p_scroll_extra_two, p_scroll_extra_three, p_scroll_extra_four, p_y_position, p_object, p_extra);
		return;
	}
	OBJECT(*p_object)->state++;
	OBJECT(*p_object)->y_speed = 0;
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

	OBJECT(object)->animations = 0x436C8u;
	apply_object_frame(&flags, p_value, p_extra, p_extra_two, p_extra_three, p_extra_four, &y_position, &object, &ignored, &ignored_2, p_extra_six, &ignored_3);
	y_position = (y_position & ~0xFFFFu) | OBJECT(object)->x;
	y_position = (y_position & ~0xFFFFu) | (uint16_t)(y_position + OBJECT(object)->box_offset_x);
	y_position = (y_position & ~0xFFFFu) | (uint16_t)(y_position + layer_a_moved_x);
	y_position = (y_position & ~0xFFFFu) | (uint16_t)(y_position - OBJECT(object)->box_x);
	y_position = (y_position & ~0xFFFFu) | (uint16_t)(y_position << 8);
	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFu) | ((y_position & 0xFFFFu) << 16u);
	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFF0000u) | ((uint32_t)(OBJECT(object)->y + OBJECT(object)->box_offset_y - layer_a_moved_y - OBJECT(object)->box_y) << 8 & 0xFFFFu);
	OBJECT(object)->animations &= 0xFFFF0000u;
	OBJECT(object)->animations &= 0xFFFFu;
	fetch_x_offset_0_7 = y_position;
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
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = 0x43FACu;
	data_pointer = type_39_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 4u;
	OBJECT(object + 0x80u)->draw_order = 4u;
	OBJECT(object + 0x100u)->draw_order = 4u;
	OBJECT(object + 0x180u)->draw_order = 4u;
	OBJECT(object + 0x200u)->draw_order = 4u;
	OBJECT(object + 0x280u)->draw_order = 0x40u;
	OBJECT(object + 0x300u)->draw_order = 0x40u;
	OBJECT(object + 0x380u)->draw_order = 0x40u;
	OBJECT(object + 0x400u)->draw_order = 0x40u;
	OBJECT(object + 0x480u)->draw_order = 0x40u;
	OBJECT(object + 0x100u)->sprite_mirror = 1u;
	OBJECT(object + 0x300u)->sprite_mirror = 1u;
	OBJECT(object)->state++;
	update_scroll_from_offsets(object);
	return parts_remaining;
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

	OBJECT(object)->state++;
	OBJECT(object)->x_acceleration = -2;
	table_address = child_script_0420f4_ADDRESS;
	initialise_wave_batch(object, table_address, &ignored, &y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_wave_data, &extend);
	if ((probe_x_0_7 & 0xFFu) != 0u)
	{
		OBJECT(script_arguments)->x = 0x100u;
		OBJECT(script_arguments)->y = 0xA0u;
	}
	update_scroll_from_offsets(object);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Wraps the type 39 object's scroll position back when it exceeds the threshold, then updates the
   scroll. */
void wrap_type_39_scroll(uint32_t object)
{
	if (OBJECT(object)->x_speed >= -0x200)
	{
		update_scroll_from_offsets(object);
		return;
	}
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = -0x200;
	update_scroll_from_offsets(object);
}

/* Updates the object's scroll position from accumulated offsets, resetting it when the scroll value
   drops below a threshold. */
void update_scroll_from_offsets(uint32_t object)
{
	if ((int16_t)OBJECT(object)->x <= -0x30)
	{
		OBJECT(object)->flags = 0u;
		OBJECT(object)->contact_mask = 0u;
	}
	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFu) | ((OBJECT(object)->x_acceleration + OBJECT(object)->x_speed & 0xFFFFu) << 16u);
	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFF0000u) | (OBJECT(object)->y_acceleration + OBJECT(object)->y_speed & 0xFFFFu);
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
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	data_pointer = type_40_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 0x20u;
	OBJECT(object + 0x80u)->draw_order = 0x20u;
	OBJECT(object)->animations = 0x440D6u;
	OBJECT(object)->delay = 4u;
	OBJECT(object)->state++;
	return parts_remaining;
}

/* Clears a scroll flag and increments a counter on the object while its scroll value is below a
   threshold. */
void reset_scroll_flag(uint32_t object)
{
	if ((int16_t)OBJECT(object)->x < 0x160)
	{
		OBJECT(object)->flags &= ~2u;
		OBJECT(object)->state++;
	}
}

/* Decrements the enemy's frame timer and advances its frame counter when the timer reaches one. */
void tick_enemy_frame_timer(uint32_t enemy)
{
	uint16_t delay = 0;

	delay = OBJECT(enemy)->delay;
	OBJECT(enemy)->delay = delay - 1u;
	if (delay == 1u)
		OBJECT(enemy)->state++;
}

/* Sets up a type 41 object's flags and counters, plays a sound, and starts a timed counter used by the
   game state. */
void spawn_type_41_object_init(uint32_t object)
{
	uint8_t sound_byte = 0;

	OBJECT(object)->contact_mask |= 0x30u;
	OBJECT(object)->animations = 0x309CCu;
	OBJECT(object)->animation = 0u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object + 0x80u)->draw_order = 0x40u;
	OBJECT(object)->state++;
	screen_flash_timer = 0x20u;
	sound_byte = 3u;
	queue_or_play_sound(sound_byte, 0u);
	if ((int8_t)shake_timer >= 0)
	{
		shake_timer = 0x30u;
		shake_phase = 1u;
	}
}

/* Checks sprite collision for the object when its state flag is set, clears its motion fields, and
   returns the hit tile, position, and target slot. */
void check_object_sprite_collision(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint16_t x_position = (uint16_t)*p_x_position;
	uint32_t target_slot = *p_target_slot;
	uint32_t carry = 0, extend = 0;
	uint32_t collision_offset_x = 0, y_position = 0;

	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	collision_offset_x = 0u;
	fetch_x_offset_0_7 = 0u;
	y_position = 0xFFF6u;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &collision_offset_x, &y_position, &target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry && (uint8_t)probe_tile_kind_0_15 == 0xCu && mem_read8(target_slot + 0x31u) == 1u)
		mem_write8(target_slot + 0x31u, mem_read8(target_slot + 0x31u) + 1u);
	OBJECT(object)->sprite_control = 0u;
	OBJECT(object)->flags = 0u;
	OBJECT(object)->contact_mask = 0u;
	OBJECT(object)->rest_y = 0u;
	OBJECT(object)->draw_order = 0u;
	OBJECT(object)->frame_extra = 0u;
	OBJECT(object)->status = 0u;
	*p_x_position = (*p_x_position & 0xFFFF0000u) | (collision_offset_x & 0xFFFFu);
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
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = 0x4412Au;
	data_pointer = type_41_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 0x80u;
	OBJECT(object + 0x80u)->draw_order = 0x80u;
	OBJECT(object + 0x100u)->draw_order = 2u;
	OBJECT(object)->sprite_mirror = 2u;
	OBJECT(object)->x_speed = -0x200;
	OBJECT(object)->state++;
	return parts_remaining;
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
	OBJECT(object)->animation = 1u;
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
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = 0x441D2u;
	data_pointer = type_50_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object)->scale = 8u;
	OBJECT(object)->state++;
	return parts_remaining;
}

/* Increments the enemy's frame counter, sets its animation flag, and when the counter reaches 0x20
   advances the frame and resets the sub-frame counter. */
void advance_enemy_frame(uint32_t enemy)
{
	OBJECT(enemy)->scale++;
	OBJECT(enemy)->animation_flags |= 1u;
	if (OBJECT(enemy)->scale == 0x20u)
	{
		OBJECT(enemy)->state++;
		OBJECT(enemy)->timer = 0x28u;
	}
}

/* Decrements the enemy's sub-frame counter and advances its frame counter when the counter reaches one. */
void tick_enemy_subframe_timer(uint32_t enemy)
{
	uint8_t timer = 0;

	timer = OBJECT(enemy)->timer;
	OBJECT(enemy)->timer = timer - 1u;
	if (timer == 1u)
		OBJECT(enemy)->state++;
}

/* Decrements the enemy's frame counter, sets its animation flag, and zeroes its position when the
   counter drops below eight. */
void reverse_enemy_frame(uint32_t enemy)
{
	OBJECT(enemy)->scale--;
	OBJECT(enemy)->animation_flags |= 1u;
	if (OBJECT(enemy)->scale < 8u)
	{
		OBJECT(enemy)->flags = 0u;
		OBJECT(enemy)->contact_mask = 0u;
	}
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
	OBJECT(object)->draw_order = 0x80u;
	return spawn_type_51_parts(object);
}

/* Spawns a type 51 enemy, loading its parts from the type table and advancing the object's part counter. */
uint32_t spawn_type_51_parts(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = 0x4423Eu;
	data_pointer = type_51_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->state++;
	enemy_handler_stub_two();
	return parts_remaining;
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
	OBJECT(object)->animation = 1u;
	OBJECT(object)->draw_order = 4u;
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
	uint32_t part_count = 0;

	OBJECT(object)->animation = 2u;
	OBJECT(object)->draw_order = 2u;
	OBJECT(object + 0x80u)->draw_order = 2u;
	part_count = spawn_type_51_parts(object);
	OBJECT(object)->contact_mask = 0x80u;
	OBJECT(object + 0x80u)->contact_mask = 0x80u;
	return part_count;
}

/* Plays sound 0x55 when the frame counter is zero, otherwise does nothing. */
void play_idle_sound(void)
{
	uint8_t sound_byte = 0;

	if ((vblank_count & 0x3Fu) != 0u)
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
	uint8_t combat_detail = 0;
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->state++;
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object)->animations = 0x454EAu;
	combat_detail = OBJECT(object)->combat_detail;
	data_pointer = type_60_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->combat_detail |= combat_detail;
	return parts_remaining;
}

/* Fires a projectile from the object by computing a direction vector at speed 0x400, writing the
   resulting position and motion, and playing sound 10. */
void fire_projectile(uint32_t object, uint32_t *p_speed_and_flags, uint32_t *p_direction_vector)
{
	uint16_t speed_and_flags = (uint16_t)*p_speed_and_flags;
	uint32_t direction_vector = *p_direction_vector;
	uint8_t angle = 0, sound_byte = 0;
	uint16_t projectile_speed = 0;
	uint32_t ignored = 0, x_component = 0, y_component = 0;

	if (OBJECT(object)->animation == 0u)
		return;
	OBJECT(object)->state++;
	angle = OBJECT(object)->angle;
	projectile_speed = 0x400u;
	OBJECT(object)->speed = 0x400u;
	compute_direction_vector(angle, projectile_speed, &x_component, &y_component, &ignored);
	fetch_x_offset_0_7 = x_component;
	fetch_x_offset_16_31 = x_component;
	OBJECT(object)->x_speed = (x_component & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
	OBJECT(object)->y_speed = y_component;
	sound_byte = 0xAu;
	ground_distance_0_7 = fill_000400_ADDRESS;
	queue_or_play_sound(sound_byte, ignored);
	*p_speed_and_flags = (*p_speed_and_flags & 0xFFFF0000u) | projectile_speed;
	*p_direction_vector = x_component;
}

/* When the object is in state one, fetches the scroll tile line and transitions the object to state two,
   three, or five depending on the tile type found. */
void check_scroll_tile_state(uint32_t object, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_scroll_offset, uint32_t *p_tile_data_table)
{
	uint32_t carry = 0;
	uint8_t scroll_flags = 0;
	uint16_t tile_position = 0;

	if (OBJECT(object)->animation != 1u)
		return;
	if ((uint8_t)OBJECT(object)->countdown == 0xFFu)
	{
		OBJECT(object)->combat &= 0x7Fu;
		OBJECT(object)->animation = 5u;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		return;
	}
	scroll_flags = 0u;
	*p_scroll_offset = 0u;
	fetch_x_offset_16_31 = 0u;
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
			OBJECT(object)->combat &= 0x7Fu;
			OBJECT(object)->animation = 5u;
			OBJECT(object)->animation_flags = 0u;
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->x_speed = 0;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
			return;
		}
		OBJECT(object)->combat &= 0x7Fu;
		OBJECT(object)->animation = 2u;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		return;
	}
	OBJECT(object)->combat &= 0x7Fu;
	OBJECT(object)->animation = 3u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Clears the object's animation frame word to zero. */
void clear_object_animation_frame(uint32_t object)
{
	OBJECT(object)->flags = 0u;
	OBJECT(object)->contact_mask = 0u;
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
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->state++;
	OBJECT(object)->draw_order = 4u;
	OBJECT(object)->animations = 0x44812u;
	data_pointer = part_records_042a94_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	return parts_remaining;
}

/* Clears the object's animation frame word to zero only when the global active flag is set. */
void clear_object_frame_if_active(uint32_t object)
{
	if (boss_death_cleanup != 0u)
	{
		OBJECT(object)->flags = 0u;
		OBJECT(object)->contact_mask = 0u;
	}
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
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->state++;
	OBJECT(object)->draw_order = 0x10u;
	OBJECT(object + 0x80u)->draw_order = 0x10u;
	OBJECT(object + 0x100u)->draw_order = 0x10u;
	OBJECT(object + 0x180u)->draw_order = 0x10u;
	OBJECT(object + 0x200u)->draw_order = 0x10u;
	OBJECT(object + 0x280u)->draw_order = 0x10u;
	OBJECT(object)->animations = 0x4483Eu;
	data_pointer = part_records_042b06_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	return parts_remaining;
}

/* Sets up the group's formation offsets and heading, clears the bullet-active flags, and returns the new
   direction and speed. */
void set_group_formation(uint32_t group_object, uint32_t *p_speed, uint32_t *p_direction)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint32_t direction = *p_direction;
	uint8_t angle = 0;
	uint16_t formation_x_offset = 0;
	uint32_t formation_y_offset = 0, ignored = 0;
	uint8_t timer = 0;

	OBJECT(group_object + 0x200u)->box_width = 0x38u;
	OBJECT(group_object + 0x200u)->box_height = 8u;
	OBJECT(group_object + 0x280u)->box_width = 0x38u;
	OBJECT(group_object + 0x280u)->box_height = 8u;
	OBJECT(group_object + 0x200u)->link = (OBJECT(group_object + 0x200u)->link & 0xFFFFu) | ((OBJECT(group_object + 0x200u)->sprite_offset_x & 0xFFFFu) << 16u);
	OBJECT(group_object + 0x200u)->link = (OBJECT(group_object + 0x200u)->link & 0xFFFF0000u) | (OBJECT(group_object + 0x200u)->sprite_offset_y & 0xFFFFu);
	OBJECT(group_object + 0x280u)->link = (OBJECT(group_object + 0x280u)->link & 0xFFFFu) | ((OBJECT(group_object + 0x280u)->sprite_offset_x & 0xFFFFu) << 16u);
	OBJECT(group_object + 0x280u)->link = (OBJECT(group_object + 0x280u)->link & 0xFFFF0000u) | (OBJECT(group_object + 0x280u)->sprite_offset_y & 0xFFFFu);
	timer = OBJECT(group_object)->timer;
	OBJECT(group_object)->timer = timer - 1u;
	if (timer > 1u)
		return;
	OBJECT(group_object)->angle++;
	if ((OBJECT(group_object)->angle & 3u) == 0u)
	{
		angle = OBJECT(group_object)->angle;
		speed = 0x3800u;
		compute_direction_vector(angle, speed, &direction, &formation_y_offset, &ignored);
		direction = (int32_t)direction >> 8;
		fetch_x_offset_16_31 = direction;
		formation_y_offset = (int32_t)formation_y_offset >> 8;
		formation_x_offset = (uint16_t)direction;
		speed = (uint16_t)formation_y_offset;
		formation_y_offset = (uint16_t)(formation_y_offset - 0x10u);
		OBJECT(group_object + 0x200u)->box_offset_x = direction;
		OBJECT(group_object + 0x200u)->box_offset_y = formation_y_offset;
		formation_y_offset = (uint16_t)(formation_y_offset + 8u);
		OBJECT(group_object + 0x200u)->sprite_offset_x = direction;
		OBJECT(group_object + 0x200u)->sprite_offset_y = formation_y_offset;
		direction = (direction & ~0xFFFFu) | (uint16_t)(direction - (uint16_t)(OBJECT(group_object + 0x200u)->link >> 16u));
		direction = (direction & ~0xFFFFu) | (uint16_t)(direction << 8);
		fetch_x_offset_0_7 = direction;
		OBJECT(group_object + 0x200u)->link = (OBJECT(group_object + 0x200u)->link & 0xFFFFu) | ((direction & 0xFFFFu) << 16u);
		OBJECT(group_object + 0x200u)->link = (OBJECT(group_object + 0x200u)->link & 0xFFFF0000u) | ((formation_y_offset - (uint16_t)OBJECT(group_object + 0x200u)->link) << 8 & 0xFFFFu);
		formation_x_offset = (uint16_t)(0u - formation_x_offset);
		speed = (uint16_t)(0u - speed - 0x10u);
		OBJECT(group_object + 0x280u)->box_offset_x = formation_x_offset;
		OBJECT(group_object + 0x280u)->box_offset_y = speed;
		speed += 8u;
		OBJECT(group_object + 0x280u)->sprite_offset_x = formation_x_offset;
		OBJECT(group_object + 0x280u)->sprite_offset_y = speed;
		formation_x_offset = (uint16_t)((uint32_t)(formation_x_offset - (uint16_t)(OBJECT(group_object + 0x280u)->link >> 16u)) << 8);
		probe_tile_kind_0_15 = formation_x_offset;
		OBJECT(group_object + 0x280u)->link = (OBJECT(group_object + 0x280u)->link & 0xFFFFu) | ((formation_x_offset & 0xFFFFu) << 16u);
		speed = (uint16_t)((uint32_t)(speed - (uint16_t)OBJECT(group_object + 0x280u)->link) << 8);
		ground_distance_0_7 = speed;
		OBJECT(group_object + 0x280u)->link = (OBJECT(group_object + 0x280u)->link & 0xFFFF0000u) | (speed & 0xFFFFu);
		clear_group_bullet_active(group_object);
	}
	OBJECT(group_object)->timer = 2u;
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
	OBJECT(object)->animations = 0x44DF0u;
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object)->state++;
	OBJECT(object)->flags = (uint8_t)(start_values_044a2e >> 8u);
	OBJECT(object)->contact_mask = (uint8_t)start_values_044a2e;
	OBJECT(object)->rest_y = rom_044A30;
	OBJECT(object)->attack = rom_044A32;
}

/* When the object is in state one, searches for a nearby active sprite and fetches the scroll tile line,
   then transitions the object based on the tile type found. */
void check_sprite_scroll_state(uint32_t object, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_tile_data_table)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint16_t search_sprite_slot = 0;
	uint32_t search_sprite_index = 0;

	if (OBJECT(object)->animation != 1u)
		return;
	*p_scroll_flags = 0u;
	probe_x_8_15 = 0u;
	search_sprite_index = 0u;
	search_sprite_slot = 0u;
	find_nearest_active_sprite((uint16_t)search_sprite_index, search_sprite_slot, object, p_tile_index, p_tile_line, p_tile_data_table, &zero, &negative, &overflow, &carry, &extend);
	if (carry && (uint8_t)*p_tile_index != 0xBu && (uint8_t)*p_tile_index != 0xFu)
	{
		OBJECT(object)->combat &= 0x7Fu;
		OBJECT(object)->animation = 2u;
		OBJECT(object)->animation_flags = 0u;
		return;
	}
	fetch_scroll_line_simple((uint8_t)*p_scroll_flags, search_sprite_slot, object, p_map_base, p_tile_index, p_tile_offset, p_tile_line, &search_sprite_index, p_tile_data_table, &carry);
	if (carry == 0u)
	{
		return;
	}
	if ((uint8_t)*p_tile_index == 4u)
	{
		OBJECT(object)->combat &= 0x7Fu;
		OBJECT(object)->animation = 3u;
		OBJECT(object)->animation_flags = 0u;
		return;
	}
	if ((uint8_t)*p_tile_index == 3u)
	{
		OBJECT(object)->combat &= 0x7Fu;
		OBJECT(object)->animation = 5u;
		OBJECT(object)->animation_flags = 0u;
		return;
	}
	OBJECT(object)->combat &= 0x7Fu;
	OBJECT(object)->animation = 2u;
	OBJECT(object)->animation_flags = 0u;
}

/* Sets the object's animation phase to four, clears its sub-counter, and decrements its phase counter. */
void advance_object_phase(uint32_t object)
{
	OBJECT(object)->animation = 4u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->state--;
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
	OBJECT(object)->animations = 0x44DF0u;
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object)->state++;
	OBJECT(object)->flags = (uint8_t)(data_044af6 >> 8u);
	OBJECT(object)->contact_mask = (uint8_t)data_044af6;
	OBJECT(object)->rest_y = rom_044AF8;
	OBJECT(object)->attack = rom_044AFA;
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
	OBJECT(object)->animations = 0x44DF0u;
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object)->state++;
	OBJECT(object)->flags = (uint8_t)(start_values_044a2e >> 8u);
	OBJECT(object)->contact_mask = (uint8_t)start_values_044a2e;
	OBJECT(object)->rest_y = rom_044A30;
	OBJECT(object)->attack = rom_044A32;
}
