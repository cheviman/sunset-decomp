/**
 *    Name:        game_09.c
 *    Description: the game's functions, part 09 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Handles the rider's platform landing state, clearing the landing flag and resetting velocity when the
   platform is reached or the landing times out. */
void rider_handle_platform_landing(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint8_t d7 = 0;
	uint16_t y_position = 0;
	uint32_t object = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_result, p_target_slot);
	if (io_read8(rider + 0x74u) == 0u)
	{
		if ((io_read8(rider + 0x16u) & 4u) == 0u)
		{
			return;
		}
		io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
		io_write8(rider + 0x16u, io_read8(rider + 0x16u) & ~4u);
		io_write8(rider + 0x96u, io_read8(rider + 0x96u) & ~4u);
		*p_collision_tile &= ~0xFFu;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x640u;
		r79 = *p_y_distance;
		io_write16(rider + 0x7Au, 0u);
		io_write16(rider + 0x7Eu, 0xFFC0u);
		object = rider;
		*p_x_position_result = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, object);
		return;
	}
	if ((uint8_t)(io_read16(rider + 0x50u) >> 4) != io_read8(rider + 0x74u))
	{
		return;
	}
	io_write8(rider + 0x74u, 0u);
	d7 = 1u;
	if (io_read16(rider + 0x50u) < 0x100u)
		d7 = 0u;
	io_write8(rider + 0x2Bu, d7);
	io_write8(rider + 0x16u, io_read8(rider + 0x16u) & ~4u);
	io_write8(rider + 0x96u, io_read8(rider + 0x96u) & ~4u);
	if ((io_read8(rider + 0x16u) & 4u) == 0u)
	{
		return;
	}
	io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
	io_write8(rider + 0x16u, io_read8(rider + 0x16u) & ~4u);
	io_write8(rider + 0x96u, io_read8(rider + 0x96u) & ~4u);
	*p_collision_tile &= ~0xFFu;
	*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x640u;
	r79 = *p_y_distance;
	io_write16(rider + 0x7Au, 0u);
	io_write16(rider + 0x7Eu, 0xFFC0u);
	object = rider;
	*p_x_position_result = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, object);
}

/* Checks vertical proximity with a timer, then checks for a platform fall collision for the rider. */
void rider_check_platform_fall_timed(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint32_t extend = 0;
	uint16_t y_position = 0;
	uint32_t d6 = 0, ignored = 0;

	check_vertical_proximity_with_timer(rider, &ignored, &extend);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	rider_check_platform_fall(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &d6, p_target_slot);
	*p_x_position_result = (*p_x_position_result & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Checks vertical proximity for entry, then checks for a platform fall collision for the rider. */
void rider_check_platform_fall_entry(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint32_t extend = 0;
	uint16_t y_position = 0;
	uint32_t d6 = 0, ignored = 0;

	check_vertical_proximity_entry(rider, &ignored, &extend);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	rider_check_platform_fall(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &d6, p_target_slot);
	*p_x_position_result = (*p_x_position_result & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Clamps the rider's vertical position and checks for a sprite collision when falling, adjusting the
   position and clearing velocities on a hit. */
void rider_check_platform_fall(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, y_position_2 = 0;

	clamp_object_y_position(rider);
	update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &d6, p_target_slot);
	if ((int8_t)io_read8(rider + 0x7Cu) < 0)
	{
		d6 = (uint16_t)x_position;
		r82 = d6;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &d6, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry && (uint8_t)r76 != 5u)
		{
			io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
			clear_object_velocities(rider);
			io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
			io_write8(rider + 6u, 8u);
			io_write8(rider + 0x86u, 8u);
			io_write8(rider + 0x106u, 8u);
		}
	}
	*p_x_position_result = (*p_x_position_result & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Checks for a state twenty transition, and otherwise updates the rider's map direction and handles
   platform landing or collision based on the jump counter. */
void rider_update_state_transitions(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint32_t x_position_result = *p_x_position_result;
	uint16_t height = 0, y_position = 0;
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
			height = (uint16_t)(r67 & 0xFFFFu);
			check_platform_landing_type18(x_position, height, tile_number, rider, p_collision_tile, p_y_distance, &x_position_result, p_target_slot);
			break;
		case 1:
			check_collision_and_clear_state(x_position, tile_number, rider, p_collision_tile, p_y_distance, &x_position_result, p_target_slot);
			break;
		}
	}
	*p_x_position_result = (*p_x_position_result & 0xFFFF0000u) | (x_position_result & 0xFFFFu);
}

/* Checks for a platform under the object, applying a position offset and playing a sound on a hit, or
   resetting the object to state seven on a miss. */
void check_platform_landing_type18(uint16_t y_position, uint16_t height, uint32_t tile_number, uint32_t object, uint32_t *p_tile_result, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t tile_result = *p_tile_result;
	uint32_t carry = 0, extend = 0;
	uint8_t sound_byte = 0;
	uint32_t x_position = 0, y_position_2 = 0;

	x_position = (uint16_t)y_position;
	r82 = x_position;
	y_position_2 = height;
	check_sprite_collision(tile_number, object, 0u, &tile_result, p_y_distance, &x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = tile_result;
	if (carry == 0u || (uint8_t)r76 == 5u)
	{
		io_write8(object + 0x2Au, 7u);
		io_write8(object + 0x73u, 0u);
	}
	else
	{
		tile_result = (tile_result & ~0xFFu) | (r76 & 0xFFu);
		apply_offset_to_position((uint8_t)tile_result, object, *p_target_slot);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(object + 0x13u, 0x12u);
		io_write8(object + 0x16u, 0u);
		sound_byte = 0x40u;
		queue_or_play_sound(sound_byte, 0u);
	}
	*p_tile_result = tile_result;
	*p_x_position = (*p_x_position & 0xFFFF0000u) | (x_position & 0xFFFFu);
}

/* Checks for a sprite collision with an offset, and if the object has a flag at offset 0x16, clears its
   state and velocities. */
void check_collision_and_clear_state(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t d6 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &d6, p_target_slot);
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write8(object + 0x2Au, 0u);
		clear_player_state_and_velocities(object);
	}
	*p_x_position_result = (*p_x_position_result & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Checks vertical proximity, updates map animations, then dispatches the rider's state transition or
   behaviour. */
void rider_dispatch_state_with_animations(uint32_t rider, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint32_t x_position = *p_x_position;
	uint32_t tile_number = *p_tile_number;
	uint16_t y_position = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (r65 & 0xFF00u);
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_animations((uint16_t)x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_result, &ignored, p_target_slot);
		switch ((uint32_t)(int8_t)io_read8(rider + 0x73u))
		{
		case 0:
			start_object_state_transition(rider);
			break;
		case 1:
			rider_dispatch_state(rider, &x_position, &tile_number, p_collision_tile, p_y_distance, p_x_position_result, p_target_slot);
			break;
		}
	}
	*p_x_position = x_position;
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Increments the object's state counter at offset 0x73, clears the sub-state at offset 0x75, and sets
   the action flags at offsets 0x13 and 0x16. */
void start_object_state_transition(uint32_t object)
{
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x75u, 0u);
	io_write8(object + 0x13u, 1u);
	io_write8(object + 0x16u, 0u);
}

/* Dispatches the rider's behaviour based on its state byte, checking for collisions, resetting if
   offscreen, or starting a wave batch. */
void rider_dispatch_state(uint32_t rider, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;

	switch ((uint32_t)(int8_t)io_read8(rider + 0x75u))
	{
	case 2:
		check_collision_and_clear_state((uint16_t)*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_result, p_target_slot);
		break;
	case 0:
		reset_object_if_offscreen(rider);
		break;
	case 1:
		start_wave_batch(rider, p_x_position, &tile_number, p_collision_tile, p_y_distance, p_x_position_result, p_target_slot);
		break;
	}
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Checks whether the object is within the visible screen area and resets its state and clears a movement
   flag if it is offscreen. */
void reset_object_if_offscreen(uint32_t object)
{
	uint32_t carry = 0;

	carry = check_object_screen_position(object);
	if (carry == 0u)
		return;
	io_write8(object + 0x13u, 0x1Au);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
}

/* Checks whether the object's screen position falls within the visible range and sets a status flag. */
uint32_t check_object_screen_position(uint32_t object)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint16_t d0 = 0;
	uint16_t t1 = 0;

	d0 = (uint16_t)(io_read16(object + 0x54u) - 0x10u);
	if (d0 < 0xD0u)
	{
		t1 = io_read16(object + 0x50u);
		d0 = (uint16_t)(t1 - 0x60u);
		if (t1 >= 0x60u)
		{
			carry = d0 < 0x148u;
			r65 = d0;
			return carry;
		}
	}
	carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	r65 = d0;
	return carry;
}

/* If the player's wave-pending flag is set, initialises the next wave batch of enemies with their speeds
   and wave data, then clears the flag and increments the wave counter. */
void start_wave_batch(uint32_t player, uint32_t *p_entity_result, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_extend)
{
	uint32_t y_position = *p_y_position;

	if ((io_read8(player + 0x16u) & 4u) == 0u)
		return;
	initialise_wave_batch_for_player(player, p_entity_result, &y_position, p_speed_x, p_speed_y, p_speed_z, p_extend);
	io_write8(player + 0x42u, 0u);
	io_write8(player + 0x16u, io_read8(player + 0x16u) & ~4u);
	io_write8(player + 0x96u, io_read8(player + 0x96u) & ~4u);
	io_write8(player + 0x116u, io_read8(player + 0x116u) & ~4u);
	io_write8(player + 0x75u, io_read8(player + 0x75u) + 1u);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Checks state twenty on the rider, then updates map direction and dispatches a platform or ground
   landing check by the rider's sub-state. */
void dispatch_rider_collision_check(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t updated_x_position = *p_updated_x_position;
	uint16_t height = 0, y_position = 0;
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
			height = (uint16_t)(r67 & 0xFFFFu);
			check_platform_landing_type17(x_position, height, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
			break;
		case 1:
			check_rider_landing_from_dispatch(x_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
			break;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks for a platform under the object, applying a position offset and playing a sound on a hit, or
   resetting the object to state seven on a miss. */
void check_platform_landing_type17(uint16_t y_position, uint16_t height, uint32_t tile_number, uint32_t object, uint32_t *p_tile_result, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t tile_result = *p_tile_result;
	uint32_t carry = 0, extend = 0;
	uint8_t sound_byte = 0;
	uint32_t x_position = 0, y_position_2 = 0;

	x_position = (uint16_t)y_position;
	r82 = x_position;
	y_position_2 = height;
	check_sprite_collision(tile_number, object, 0u, &tile_result, p_y_distance, &x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = tile_result;
	if (carry == 0u || (uint8_t)r76 == 5u)
	{
		io_write8(object + 0x2Au, 7u);
		io_write8(object + 0x73u, 0u);
	}
	else
	{
		tile_result = (tile_result & ~0xFFu) | (r76 & 0xFFu);
		apply_offset_to_position((uint8_t)tile_result, object, *p_target_slot);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(object + 0x13u, 0x11u);
		io_write8(object + 0x16u, 0u);
		sound_byte = 0x40u;
		queue_or_play_sound(sound_byte, 0u);
	}
	*p_tile_result = tile_result;
	*p_x_position = (*p_x_position & 0xFFFF0000u) | (x_position & 0xFFFFu);
}

/* Checks for a ground collision under the rider and sets state seven when no solid ground is found,
   otherwise applies the vertical offset. */
void check_rider_landing_from_dispatch(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t y_position = 0;
	uint32_t d6 = 0, ignored = 0, ignored_2 = 0, y_position_2 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	d6 = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = d6;
	y_position_2 = (uint16_t)r67;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &d6, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u || (uint8_t)r76 == 5u)
	{
		io_write8(object + 0x2Au, 7u);
		io_write8(object + 0x73u, 0u);
	}
	else
	{
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		check_collision_and_clear_state(x_position, tile_number, object, p_collision_tile, p_y_distance, &d6, p_target_slot);
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Handles the rider's mounted physics by checking map and sprite collisions, applying vertical offsets,
   and transitioning between ground and dismounted states based on the tile hit. */
void handle_rider_mounted_physics(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t first_y = 0, second_x = 0, y_position = 0;
	uint32_t ignored = 0, left_caller = 0, object_2 = 0, y_position_2 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, &ignored);
	if (io_read8(object + 0x73u) == 0u)
	{
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_updated_x_position;
		y_position_2 = (uint16_t)r67;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u || (uint8_t)r76 == 5u)
		{
			reset_rider_state_to_seven(object);
			return;
		}
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(object + 0x13u, 3u);
		io_write8(object + 0x16u, 0u);
		io_write8(object + 6u, 0x20u);
		io_write8(object + 0x86u, 0x20u);
		io_write8(object + 0x106u, 0x20u);
		io_write8(object + 3u, io_read8(object + 3u) | 0x30u);
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x40u;
		io_write8(object + 0x26u, *p_collision_tile);
		io_write8(object + 0xA6u, *p_collision_tile);
		io_write8(object + 0x126u, *p_collision_tile);
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | io_read16(*p_target_slot + 0x76u);
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | (uint16_t)(*p_y_distance - io_read16(object + 0x76u));
		r79 = *p_y_distance;
		object_2 = object;
		*p_updated_x_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, object_2);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)r70;
	r82 = *p_updated_x_position;
	y_position_2 = (uint16_t)((tile_number & ~0xFF00u) | (r74 & 0xFF00u));
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		io_write8(object + 0x2Au, 6u);
		clear_player_state_and_velocities(object);
		return;
	}
	if ((uint8_t)r76 == 3u)
	{
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		first_y = (uint16_t)(r67 & 0xFFFFu);
		second_x = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		check_player_double_jump_collision(x_position, first_y, second_x, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = *p_updated_x_position;
	y_position_2 = (uint16_t)r67;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		reset_rider_state_to_seven(object);
		return;
	}
	io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
	switch ((uint32_t)(int8_t)r76)
	{
	case 5:
		reset_rider_state_to_seven(object);
		return;
	case 3:
		*p_collision_tile = (*p_collision_tile & ~0xFF00u) | (r76 & 0xFF00u);
		set_object_state_by_bit((uint16_t)*p_collision_tile, object);
		return;
	case 1:
		toggle_object_state_four_three(object);
		return;
	case 2:
		toggle_object_state_three_four(object);
		return;
	case 4:
		reset_player_state_for_rider(object);
		return;
	case 6:
		clear_rider_state_fields();
		return;
	case 0:
	case 7:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		reset_rider_state_and_velocities(object);
		return;
	case 8:
		skip_rider_physics_step();
		return;
	}
}

/* Resets the state of the object to its initial values. */
void skip_rider_physics_step(void)
{
}

/* Reads the rider's sub-state and dispatches the matching collision or state handler, saving back the
   updated position and tile number. */
void dispatch_rider_main_state(uint32_t rider, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t x_position = *p_x_position;
	uint32_t tile_number = *p_tile_number;
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0, y_position = 0;

	d7 = (uint16_t)(int8_t)io_read8(rider + 0x73u);
	carry = (d7 >> 14) & 1u;
	extend = carry;
	switch ((uint32_t)(int16_t)((uint32_t)d7 << 2))
	{
	case 0:
		y_position = (uint16_t)(r67 & 0xFFFFu);
		process_rider_object_state(y_position, rider, &x_position, &tile_number, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		break;
	case 4:
		update_rider_after_hit((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		break;
	case 8:
		x_position = (x_position & ~0xFF00u) | (r65 & 0xFF00u);
		resolve_object_map_collision((uint16_t)x_position, tile_number, rider, extend, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		break;
	case 12:
		x_position = (x_position & ~0xFF00u) | (r65 & 0xFF00u);
		resolve_rider_landing_offset((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		break;
	case 16:
		check_rider_fire_collision((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		break;
	}
	*p_x_position = x_position;
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Checks the rider's map and sprite collisions, transitions its state based on the collision result and
   object flags, and plays sound effects. */
void process_rider_object_state(uint16_t y_position, uint32_t object, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t x_position = *p_x_position;
	uint32_t tile_number = *p_tile_number;
	uint32_t collision_tile = *p_collision_tile;
	uint32_t updated_x_position = *p_updated_x_position;
	uint32_t carry = 0, extend = 0;
	uint8_t d7 = 0, sound_byte = 0;
	uint16_t d7_3 = 0;
	uint32_t d7_2 = 0, ignored = 0, y_position_2 = 0;

	x_position = (x_position & ~0xFF00u) | (r65 & 0xFF00u);
	update_rider_map_direction((uint16_t)x_position, y_position, tile_number, object, &collision_tile, p_y_distance, &updated_x_position, &ignored);
	updated_x_position = (updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = collision_tile;
	r82 = m68k_shift(M68K_ROXR, (uint8_t)r82, 1u, extend, 8);
	if (io_read8(object + 0x42u) != 0u)
	{
		initialise_wave_batch_for_player(object, &x_position, &tile_number, &collision_tile, p_y_distance, &updated_x_position, p_target_slot);
		io_write8(object + 0x42u, 0u);
	}
	io_write8(object + 0x60u, io_read8(object + 0x60u) & 0x3Fu);
	d7 = io_read8(object + 0x6Fu) & 0xFu;
	if (d7 == 3u)
	{
		sound_byte = 0x3Fu;
		queue_or_play_sound(sound_byte, 0u);
		io_write8(object + 0x2Au, 0x22u);
		io_write8(object + 0x73u, 0u);
	}
	else if ((uint8_t)r82 == 0u || d7 != 4u)
	{
		if (d7 == 5u)
		{
			sound_byte = 0x3Fu;
			queue_or_play_sound(sound_byte, 0u);
			io_write8(object + 0x2Au, 0x24u);
			io_write8(object + 0x73u, 0u);
		}
		else
		{
			io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
			io_write8(object + 2u, io_read8(object + 2u) & ~8u);
			clear_object_velocities(object);
			d7 = 0u;
			if ((io_read8(object + 0x6Fu) & 0x80u) == 0u)
				d7++;
			io_write8(object + 0x2Bu, d7);
			io_write8(object + 0x75u, 0u);
			updated_x_position = (updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
			r82 = updated_x_position;
			d7_2 = y_position;
			check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &updated_x_position, &d7_2, p_target_slot, &carry, &extend);
			r76 = collision_tile;
			if (carry)
			{
				d7_2 = generate_random_seed(d7_2);
				if ((uint8_t)d7_2 >= 0x60u)
				{
					collision_tile = (collision_tile & ~0xFFFFu) | (r76 & 0x400u);
					collision_tile = (collision_tile & ~0xFFFFu) | ((uint16_t)collision_tile >> 8);
					r76 = collision_tile;
					io_write8(object + 0x75u, collision_tile);
					d7_3 = io_read16(object + 0x54u);
					carry = d7_3 < 0x18u;
					extend = carry;
					io_write8(object + 0x74u, m68k_shift(M68K_ROR, (uint16_t)(d7_3 - 0x18u), 4u, extend, 16));
				}
			}
			sound_byte = 0x3Fu;
			queue_or_play_sound(sound_byte, 0u);
			io_write8(object + 0x13u, 0x13u);
			io_write8(object + 0x16u, 0u);
		}
	}
	else
	{
		sound_byte = 0x3Fu;
		queue_or_play_sound(sound_byte, 0u);
		io_write8(object + 0x2Au, 0x23u);
		io_write8(object + 0x73u, 0u);
	}
	*p_x_position = x_position;
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
	*p_collision_tile = collision_tile;
	*p_updated_x_position = updated_x_position;
}

/* Updates the rider's map direction and, when the hit flag is set, clears it and either launches the
   object toward a direction or sets up a knockback velocity. */
void update_rider_after_hit(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t object_2 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
	if ((io_read8(object + 0x16u) & 4u) == 0u)
	{
		return;
	}
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
	if ((io_read8(object + 0x6Fu) & 0xFu) == 5u)
	{
		launch_object_toward_direction(object, p_y_distance, p_updated_x_position);
		return;
	}
	*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0xF0u;
	if (io_read8(object + 0x2Bu) != 0u)
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
	*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x300u;
	r79 = *p_y_distance;
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x7Eu, 0xFFC0u);
	object_2 = object;
	*p_updated_x_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, object_2);
}

/* Clears the object's state, computes a direction vector from its facing flag at speed, and stores the
   result. */
void launch_object_toward_direction(uint32_t object, uint32_t *p_speed, uint32_t *p_direction_vector)
{
	uint8_t d4 = 0;
	uint16_t speed = 0;
	uint32_t object_2 = 0;

	io_write8(object + 0x75u, 0u);
	d4 = 0xE0u;
	if (io_read8(object + 0x2Bu) != 0u)
		d4 = (uint8_t)(0u - d4);
	speed = 0x640u;
	r79 = 0x640u;
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x7Eu, 0xFFC0u);
	object_2 = object;
	*p_direction_vector = set_sprite_direction_vector(d4, speed, object_2);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Resolves the object's collision with the map and sprites, clamping its position and bouncing it off
   walls when it hits a solid tile. */
void resolve_object_map_collision(uint16_t direction, uint32_t tile_number, uint32_t object, uint32_t extend, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_distance, uint32_t *p_target_slot)
{
	uint32_t carry = 0;
	uint32_t object_2 = 0, y_position = 0;
	uint16_t stack = 0, saved_r76 = 0;

	clamp_object_y_position(object);
	if ((int8_t)io_read8(object + 0x7Cu) >= 0)
	{
		check_map_collision_direction(direction, tile_number, object, p_collision_tile, p_speed, p_distance, p_target_slot);
		return;
	}
	if (io_read8(object + 0x75u) != 0u && io_read8(object + 0x74u) <= (uint8_t)m68k_shift(M68K_ROR, io_read16(object + 0x54u), 4u, extend, 16))
	{
		*p_distance = update_sprite_frame_counter(*p_distance, object);
		return;
	}
	check_map_collision_direction(direction, tile_number, object, p_collision_tile, p_speed, p_distance, p_target_slot);
	if (unk_104300 == 4u && (int16_t)io_read16(object + 0x54u) < 0x10)
	{
		io_write16(object + 0x54u, 0x10u);
		clear_object_velocities(object);
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x7Eu, 0xFFC0u);
		*p_collision_tile &= ~0xFFu;
		*p_speed = (*p_speed & ~0xFFFFu) | 0x240u;
		r79 = *p_speed;
		object_2 = object;
		*p_distance = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_speed, object_2);
		return;
	}
	*p_distance = (*p_distance & ~0xFFFFu) | (uint16_t)direction;
	r82 = *p_distance;
	y_position = palettes_00fff0_ADDRESS;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_speed, p_distance, &y_position, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		return;
	}
	if ((uint8_t)r76 != 0xBu && (uint8_t)r76 != 0xCu)
	{
		if ((uint8_t)r76 >= 8u || (uint8_t)r76 == 5u)
		{
			return;
		}
		if ((uint8_t)r76 == 3u || (uint8_t)r76 == 6u)
		{
			io_write16(object + 0x78u, 0u);
			saved_r76 = r76;
			stack = (*p_speed & ~0xFFu) | (r79 & 0xFFu);
			*p_distance = (*p_distance & ~0xFFFFu) | (uint16_t)direction;
			r82 = *p_distance;
			y_position = 0xFFE8u;
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_speed, p_distance, &y_position, p_target_slot, &carry, &extend);
			if (carry && ((uint8_t)*p_collision_tile == 3u || (uint8_t)*p_collision_tile == 6u))
			{
				*p_collision_tile = (int16_t)saved_r76;
				r76 = *p_collision_tile;
				*p_speed = (int16_t)stack;
				r79 = *p_speed;
				return;
			}
			*p_collision_tile = (int16_t)saved_r76;
			r76 = *p_collision_tile;
			*p_speed = (int16_t)stack;
			r79 = *p_speed;
		}
		else if (io_read8(object + 0x75u) != 0u && (r76 & 0x400u) != 0u)
		{
			return;
		}
	}
	if ((uint8_t)r76 != 4u)
	{
		if (io_read8(object + 0x2Au) != 0x20u)
		{
			io_write8(object + 0x13u, 0x18u);
			io_write8(object + 0x16u, 0u);
		}
	}
	else
	{
		io_write8(object + 0x13u, 0x14u);
		io_write8(object + 0x16u, 0u);
	}
	io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_speed & ~0xFFu) | (r79 & 0xFFu)));
	clear_object_velocities(object);
	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write16(object + 0x7Eu, 0xFFC0u);
	*p_collision_tile &= ~0xFFu;
	*p_speed = (*p_speed & ~0xFFFFu) | 0x240u;
	r79 = *p_speed;
	object_2 = object;
	*p_distance = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_speed, object_2);
}

/* Checks for a map collision at the object's position and updates the facing direction bits based on the
   result. */
void check_map_collision_direction(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint16_t sprite_flags = 0;
	uint32_t d6 = 0;

	d6 = (uint16_t)x_position;
	r82 = d6;
	sprite_flags = 0xFFF0u;
	update_map_collision_direction(tile_number, sprite_flags, object, p_collision_tile, p_y_distance, &d6, p_target_slot);
	*p_x_position_result = (*p_x_position_result & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Checks the map collision, clamps the rider's height, and when the rider is below ground resolves a
   platform collision to adjust the landing offset and clear its velocities. */
void resolve_rider_landing_offset(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t y_distance = *p_y_distance;
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, y_position = 0;
	uint16_t stack = 0;

	check_map_collision_direction(x_position, tile_number, rider, p_collision_tile, &y_distance, &d6, p_target_slot);
	clamp_object_y_position(rider);
	if ((int8_t)io_read8(rider + 0x7Cu) < 0)
	{
		if (unk_104300 != 4u || (int16_t)io_read16(rider + 0x54u) >= 0x10)
		{
			d6 = (uint16_t)x_position;
			r82 = d6;
			y_position = palettes_00fff0_ADDRESS;
			check_sprite_collision(tile_number, rider, 0u, p_collision_tile, &y_distance, &d6, &y_position, p_target_slot, &carry, &extend);
			r76 = *p_collision_tile;
			if (carry)
			{
				if ((uint8_t)r76 == 0xBu || (uint8_t)r76 == 0xCu)
				{
					io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
					clear_object_velocities(rider);
					io_write8(rider + 0x16u, io_read8(rider + 0x16u) & ~4u);
					io_write8(rider + 0x96u, io_read8(rider + 0x96u) & ~4u);
					io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
					io_write16(rider + 0x74u, 0x3Fu);
				}
				else if ((uint8_t)r76 < 8u && (uint8_t)r76 != 5u)
				{
					if ((uint8_t)r76 == 3u || (uint8_t)r76 == 6u)
					{
						stack = (y_distance & ~0xFFu) | (r79 & 0xFFu);
						d6 = (uint16_t)x_position;
						r82 = d6;
						y_position = 0xFFE8u;
						check_sprite_collision(tile_number, rider, 0u, p_collision_tile, &y_distance, &d6, &y_position, p_target_slot, &carry, &extend);
						r76 = *p_collision_tile;
						if (carry == 0u || ((uint8_t)r76 != 3u && (uint8_t)r76 != 6u))
						{
							y_distance = (y_distance & ~0xFFFFu) | stack;
							r79 = y_distance;
							io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
							clear_object_velocities(rider);
							io_write8(rider + 0x16u, io_read8(rider + 0x16u) & ~4u);
							io_write8(rider + 0x96u, io_read8(rider + 0x96u) & ~4u);
							io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
							io_write16(rider + 0x74u, 0x3Fu);
						}
						else
						{
							y_distance = (y_distance & ~0xFFFFu) | stack;
							r79 = y_distance;
						}
					}
					else
					{
						io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
						clear_object_velocities(rider);
						io_write8(rider + 0x16u, io_read8(rider + 0x16u) & ~4u);
						io_write8(rider + 0x96u, io_read8(rider + 0x96u) & ~4u);
						io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
						io_write16(rider + 0x74u, 0x3Fu);
					}
				}
			}
		}
		else
		{
			io_write16(rider + 0x54u, 0x10u);
			clear_object_velocities(rider);
			io_write8(rider + 0x16u, io_read8(rider + 0x16u) & ~4u);
			io_write8(rider + 0x96u, io_read8(rider + 0x96u) & ~4u);
			io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
			io_write16(rider + 0x74u, 0x3Fu);
		}
	}
	*p_y_distance = y_distance;
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Merges the high byte of the x position from a saved register, checks the map collision for direction,
   then runs a fire-timer collision check to detect hits and decrement the fire countdown. */
void check_rider_fire_collision(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ignored = 0, ignored_2 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	check_map_collision_direction(x_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	*p_updated_x_position = r84 & ~0xFFFFu;
	check_collision_update_fire_timer(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
}

/* Checks for a collision, sets a visibility bit from a lookup table, decrements a timer, and clears the
   object when the timer reaches zero. */
void check_collision_update_fire_timer(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint32_t x_position_result = *p_x_position_result;
	uint8_t d7 = 0;
	uint16_t y_position = 0;
	uint16_t t1 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &x_position_result, p_target_slot);
	x_position_result = LINKED(x_position_result, io_read16(object + 0x74u));
	d7 = (uint8_t)(uint16_t)x_position_result;
	x_position_result = LINKED(x_position_result, (uint16_t)x_position_result >> 4);
	x_position_result = LINKED(x_position_result, (uint16_t)(x_position_result << 1));
	x_position_result = LINKED(x_position_result, bit_masks_01e57a[(uint16_t)x_position_result / 2u]);
	if ((x_position_result & shl32(1u, (int)(d7 & 0xFu))) != 0u)
	{
		io_write8(object + 2u, io_read8(object + 2u) | 0x80u);
		if (io_read8(object + 0x21u) != 1u)
			io_write8(object + 0x82u, io_read8(object + 0x82u) | 0x80u);
	}
	else
	{
		io_write8(object + 2u, io_read8(object + 2u) & 0x7Fu);
		if (io_read8(object + 0x21u) != 1u)
			io_write8(object + 0x82u, io_read8(object + 0x82u) & 0x7Fu);
	}
	t1 = io_read16(object + 0x74u);
	io_write16(object + 0x74u, t1 - 1u);
	if (t1 == 0u)
	{
		io_write16(object + 2u, 0u);
		io_write16(object + 0x60u, 0u);
		io_write16(object, 0u);
		io_write16(object + 6u, 0u);
	}
	r82 = x_position_result;
	*p_x_position_result = (*p_x_position_result & 0xFFFF0000u) | (x_position_result & 0xFFFFu);
}

/* Dispatches a sprite-hit, ground-landing, fall-sound, animation-offset or fire-timer handler based on
   the rider's sub-state byte. */
void dispatch_rider_hit_type_a(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	switch ((uint32_t)(int8_t)io_read8(rider + 0x73u))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		resolve_rider_hit_with_facing(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		resolve_hit_landing(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		trigger_rider_fall_sound(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 3:
		update_rider_animations_apply_offset(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 4:
		update_rider_animations_fire_timer(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Checks the map collision to update facing direction, clears a movement bit, enqueues a wave command,
   then resolves a sprite hit by applying its offset and adjusting the animation frame. */
void resolve_rider_hit_with_facing(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, rider, &collision_tile, p_y_distance, &ignored, &ignored_2);
	io_write8(rider + 2u, io_read8(rider + 2u) & ~8u);
	push_wave_command(0u, rider);
	updated_x_position = (uint16_t)x_position;
	r82 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, rider, 0u, &collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = collision_tile;
	if (carry)
	{
		collision_tile = (collision_tile & ~0xFFu) | (r76 & 0xFFu);
		apply_offset_to_position((uint8_t)collision_tile, rider, *p_target_slot);
		if ((uint8_t)r76 != 0xBu)
			io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 2u);
		io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		clear_object_velocities(rider);
	}
	else
	{
		io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
		io_write16(rider + 0x7Eu, 0xFFC0u);
	}
	*p_collision_tile = collision_tile;
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Updates the rider's map direction, clamps the vertical position, and when the rider is below ground
   checks a sprite collision to adjust the landing offset and clear velocities. */
void resolve_hit_landing(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t updated_x_position = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	clamp_object_y_position(rider);
	if ((int16_t)io_read16(rider + 0x7Cu) < 0)
	{
		updated_x_position = (uint16_t)x_position;
		r82 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry)
		{
			io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
			clear_object_velocities(rider);
			io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Sets the rider's state to falling, clears movement flags, advances the animation frame, plays a sound,
   then checks for a sprite collision and applies any positional offset from the hit. */
void trigger_rider_fall_sound(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint8_t sound_byte = 0;
	uint16_t y_position = 0;
	uint32_t d6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
	io_write8(rider + 0x13u, 0x15u);
	io_write8(rider + 0x16u, 0u);
	io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
	sound_byte = 0x20u;
	queue_or_play_sound(sound_byte, 0u);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	check_collision_apply_offset(x_position, y_position, tile_number, rider, 0u, p_collision_tile, p_y_distance, &d6, p_target_slot);
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Updates the rider's map animations, advances the animation timer when a flag is set, and applies a
   collision offset. */
void update_rider_animations_apply_offset(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_flags, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t d6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x74u, 0x3Fu);
	}
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &d6, p_target_slot);
	*p_result_flags = (*p_result_flags & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Updates the rider's map animations and checks for a collision to update a fire timer, clearing the
   object when the timer expires. */
void update_rider_animations_fire_timer(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_flags, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
	*p_result_flags = r84 & ~0xFFFFu;
	check_collision_update_fire_timer(x_position, tile_number, object, p_collision_tile, p_y_distance, p_result_flags, p_target_slot);
}

/* Like the sprite-hit dispatch but routes sub-state two to the animation set-state handler instead of
   the fall-sound handler. */
void dispatch_rider_hit_type_b(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	switch ((uint32_t)(int8_t)io_read8(rider + 0x73u))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		resolve_rider_hit_with_facing(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		resolve_hit_landing(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 3:
		update_rider_animations_apply_offset(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 4:
		update_rider_animations_fire_timer(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		update_rider_animations_set_state(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Updates the rider's map animations and sets the object's state bytes to a fixed value, advancing the
   animation timer. */
void update_rider_animations_set_state(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_flags, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t d6 = 0, ignored = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &d6, &ignored, p_target_slot);
	io_write8(object + 0x13u, 0x16u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 6u, 2u);
	io_write8(object + 0x86u, 2u);
	io_write8(object + 0x106u, 2u);
	*p_result_flags = (*p_result_flags & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Dispatches map collision, platform landing, fire collision, enemy shot response or direction launch
   based on the rider's sub-state byte. */
void dispatch_rider_shot_hit_types(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0, y_position = 0;

	d7 = (uint16_t)(int8_t)io_read8(rider + 0x73u);
	carry = (d7 >> 14) & 1u;
	extend = carry;
	switch ((uint32_t)(int16_t)((uint32_t)d7 << 2))
	{
	case 8:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		resolve_object_map_collision(x_position, tile_number, rider, extend, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 12:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		resolve_rider_landing_offset(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 16:
		check_rider_fire_collision(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		apply_rider_shot_knockback(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 4:
		update_rider_direction_launch_object(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Checks whether the enemy's shot hits something, and if so randomly assigns a knockback direction and
   speed to the enemy. */
void apply_rider_shot_knockback(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_hit_y, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t carry = 0, extend = 0;
	uint8_t d7 = 0;
	uint16_t d7_3 = 0;
	uint32_t d7_2 = 0, hit_y = 0;

	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	io_write8(enemy + 2u, io_read8(enemy + 2u) & ~8u);
	push_wave_command(0u, enemy);
	clear_object_velocities(enemy);
	d7 = 0u;
	if ((io_read8(enemy + 0x6Fu) & 0x80u) == 0u)
		d7++;
	io_write8(enemy + 0x2Bu, d7);
	io_write8(enemy + 0x75u, 0u);
	hit_y = (uint16_t)x_position;
	r82 = hit_y;
	d7_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, &collision_tile, p_y_distance, &hit_y, &d7_2, p_target_slot, &carry, &extend);
	r76 = collision_tile;
	if (carry)
	{
		d7_2 = generate_random_seed(d7_2);
		if ((uint8_t)d7_2 >= 0x60u)
		{
			collision_tile = (collision_tile & ~0xFFFFu) | (r76 & 0x400u);
			collision_tile = (collision_tile & ~0xFFFFu) | ((uint16_t)collision_tile >> 8);
			r76 = collision_tile;
			io_write8(enemy + 0x75u, collision_tile);
			d7_3 = io_read16(enemy + 0x54u);
			carry = d7_3 < 0x18u;
			extend = carry;
			io_write8(enemy + 0x74u, m68k_shift(M68K_ROR, (uint16_t)(d7_3 - 0x18u), 4u, extend, 16));
		}
	}
	io_write8(enemy + 0x13u, 0x17u);
	io_write8(enemy + 0x16u, 0u);
	*p_collision_tile = collision_tile;
	*p_hit_y = (*p_hit_y & 0xFFFF0000u) | (hit_y & 0xFFFFu);
}

/* Updates the rider's map direction and, when a flag is set, clears it and launches the object toward
   its facing direction. */
void update_rider_direction_launch_object(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_flags, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_result_flags, p_target_slot);
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		launch_object_toward_direction(object, p_y_distance, p_result_flags);
	}
}

/* Checks the ground tile beneath the enemy and clears its velocities if the enemy lands on a solid
   surface. */
void check_enemy_ground_collision(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t y_position = 0, y_position_2 = 0;

	y_position = x_position;
	r82 = y_position;
	y_position_2 = (uint16_t)tile_number;
	r74 = tile_number;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, &y_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry && (uint8_t)r76 == 3u)
		io_write16(enemy + 0x78u, 0u);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* While the proximity-check flag is set, checks vertical proximity against four sprite zones, clears the
   flag or enters a special state, and increments a timer byte. */
void check_vertical_proximity_with_timer(uint32_t object, uint32_t *p_vertical_distance, uint32_t *p_extend)
{
	uint32_t vertical_distance = *p_vertical_distance;
	uint32_t extend = *p_extend;
	uint32_t carry = 0;
	uint8_t t1 = 0;

	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		check_vertical_proximity_four_zones(object, &vertical_distance, &carry, &extend);
		if (carry == 0u)
		{
			io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
			io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		}
		else
		{
			io_write8(object + 0x13u, 0x1Bu);
			io_write8(object + 0x16u, 0u);
		}
		t1 = io_read8(object + 0x73u);
		carry = (uint8_t)(t1 + 1u) < t1;
		extend = carry;
		io_write8(object + 0x73u, t1 + 1u);
	}
	*p_vertical_distance = (*p_vertical_distance & 0xFFFF0000u) | (vertical_distance & 0xFFFFu);
	*p_extend = extend;
}

/* Checks vertical proximity against four sprite zones and enters the special state when the object is
   close enough vertically. */
void check_vertical_proximity_entry(uint32_t object, uint32_t *p_vertical_distance, uint32_t *p_extend)
{
	uint32_t vertical_distance = *p_vertical_distance;
	uint32_t extend = *p_extend;
	uint32_t carry = 0;

	if (io_read8(object + 0x13u) != 0x1Bu)
	{
		check_vertical_proximity_four_zones(object, &vertical_distance, &carry, &extend);
		if (carry)
		{
			io_write8(object + 0x13u, 0x1Bu);
			io_write8(object + 0x16u, 0u);
		}
	}
	*p_vertical_distance = (*p_vertical_distance & 0xFFFF0000u) | (vertical_distance & 0xFFFFu);
	*p_extend = extend;
}

/* Checks the object's vertical proximity against four sprite regions in sequence and returns the
   distance and carry flags. */
void check_vertical_proximity_four_zones(uint32_t object, uint32_t *p_vertical_distance, uint32_t *p_carry, uint32_t *p_extend)
{
	uint32_t vertical_distance = *p_vertical_distance;
	uint32_t carry = *p_carry;
	uint32_t extend = *p_extend;
	uint32_t other_object = 0;

	r49 = SPRITE_RAM + 0x1C80u;
	other_object = SPRITE_RAM + 0x1C80u;
	check_object_vertical_proximity(object, other_object, &vertical_distance, &carry, &extend);
	if (carry == 0u)
	{
		r49 = SPRITE_RAM + 0x1F80u;
		other_object = SPRITE_RAM + 0x1F80u;
		check_object_vertical_proximity(object, other_object, &vertical_distance, &carry, &extend);
		if (carry == 0u)
		{
			r49 = SPRITE_RAM + 0x2280u;
			other_object = SPRITE_RAM + 0x2280u;
			check_object_vertical_proximity(object, other_object, &vertical_distance, &carry, &extend);
			if (carry == 0u)
			{
				r49 = SPRITE_RAM + 0x2580u;
				other_object = SPRITE_RAM + 0x2580u;
				check_object_vertical_proximity(object, other_object, &vertical_distance, &carry, &extend);
			}
		}
	}
	*p_vertical_distance = (*p_vertical_distance & 0xFFFF0000u) | (vertical_distance & 0xFFFFu);
	*p_carry = carry;
	*p_extend = extend;
}

/* Computes the vertical distance between two objects and stores the distance and carry flags. */
void check_object_vertical_proximity(uint32_t object, uint32_t other_object, uint32_t *p_vertical_distance, uint32_t *p_carry, uint32_t *p_extend)
{
	uint16_t vertical_distance = (uint16_t)*p_vertical_distance;
	uint32_t carry = *p_carry;
	uint32_t extend = *p_extend;
	uint32_t zero = 0, negative = 0, overflow = 0;
	uint16_t t1 = 0;

	extend = (((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu) >> 4;
	carry = 0u;
	if (io_read8(other_object + 2u) != 0u)
	{
		vertical_distance = (uint16_t)(io_read16(object + 0x50u) - io_read16(other_object + 0x50u));
		carry = (uint16_t)(vertical_distance + 0x18u) < vertical_distance;
		extend = carry;
		vertical_distance += 0x18u;
		r82 = vertical_distance;
		carry = vertical_distance < 0x30u;
		if (vertical_distance < 0x30u)
		{
			vertical_distance = io_read16(object + 0x54u);
			t1 = io_read16(other_object + 0x54u);
			carry = vertical_distance < t1;
			extend = carry;
			vertical_distance -= t1;
			r82 = vertical_distance;
			carry = vertical_distance < 0x60u;
		}
	}
	*p_vertical_distance = (*p_vertical_distance & 0xFFFF0000u) | vertical_distance;
	*p_carry = carry;
	*p_extend = extend;
}

/* Checks the object's horizontal proximity against four sprite regions in sequence and returns the
   distance and carry flags. */
void check_horizontal_proximity_four_zones(uint32_t object, uint32_t *p_horizontal_distance, uint32_t *p_carry)
{
	uint32_t horizontal_distance = *p_horizontal_distance;
	uint32_t carry = *p_carry;
	uint32_t other_object = 0;

	carry = 0u;
	if (io_read16(object + 0xF4u) != 0u)
	{
		r49 = SPRITE_RAM + 0x1C80u;
		other_object = SPRITE_RAM + 0x1C80u;
		check_object_horizontal_proximity(object, other_object, &horizontal_distance, &carry);
		if (carry == 0u)
		{
			r49 = SPRITE_RAM + 0x1F80u;
			other_object = SPRITE_RAM + 0x1F80u;
			check_object_horizontal_proximity(object, other_object, &horizontal_distance, &carry);
			if (carry == 0u)
			{
				r49 = SPRITE_RAM + 0x2280u;
				other_object = SPRITE_RAM + 0x2280u;
				check_object_horizontal_proximity(object, other_object, &horizontal_distance, &carry);
				if (carry == 0u)
				{
					r49 = SPRITE_RAM + 0x2580u;
					other_object = SPRITE_RAM + 0x2580u;
					check_object_horizontal_proximity(object, other_object, &horizontal_distance, &carry);
				}
			}
		}
	}
	*p_horizontal_distance = (*p_horizontal_distance & 0xFFFF0000u) | (horizontal_distance & 0xFFFFu);
	*p_carry = carry;
}

/* Computes the horizontal distance between two nearby objects and sets the object's byte at offset 0x2B. */
void check_object_horizontal_proximity(uint32_t object, uint32_t other_object, uint32_t *p_horizontal_distance, uint32_t *p_carry)
{
	uint16_t horizontal_distance = (uint16_t)*p_horizontal_distance;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint8_t d7_2 = 0;
	uint16_t d7 = 0;

	carry = 0u;
	if (io_read8(other_object + 2u) != 0u && (io_read8(other_object + 0x60u) & 0x80u) != 0u)
	{
		horizontal_distance = (uint16_t)(io_read16(object + 0x50u) - io_read16(other_object + 0x50u) + 0x24u);
		r82 = horizontal_distance;
		carry = horizontal_distance < 0x48u;
		if (horizontal_distance < 0x48u)
		{
			d7 = (uint16_t)(io_read16(object + 0x54u) - io_read16(other_object + 0x54u) + 0x18u);
			carry = d7 < 0x30u;
			if (d7 < 0x30u)
			{
				d7_2 = 0u;
				if (horizontal_distance >= 0x24u)
					d7_2++;
				carry = 0u;
				io_write8(object + 0x2Bu, d7_2);
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			}
		}
	}
	*p_horizontal_distance = (*p_horizontal_distance & 0xFFFF0000u) | horizontal_distance;
	*p_carry = carry;
}

/* Finds a free sprite slot for the object, using a global flag or the object's field to decide whether
   to pick one directly or scan the four slots. */
void find_free_sprite_slot(uint32_t object, uint32_t *p_slot_index, uint32_t *p_slot_offset, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;

	if ((unk_104302 & 0x80u) != 0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	else
	{
		carry = 0u;
		if (io_read16(object + 0xF4u) == 0u)
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		else
			select_next_sprite_slot(p_slot_index, p_slot_offset, &carry);
	}
	*p_carry = carry;
}

/* Checks four sprite slots for a free one and picks the first available, returning its index and offset. */
void select_next_sprite_slot(uint32_t *p_slot_index, uint32_t *p_slot_offset, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint8_t flag_value = 0;
	uint32_t other_object = 0, slot_index = 0, slot_offset = 0;

	slot_index = 0u;
	r82 = 0u;
	r84 = 0u;
	flag_value = 1u;
	other_object = SPRITE_RAM + 0x1C80u;
	set_object_proximity_flag(flag_value, other_object);
	flag_value = 2u;
	other_object = SPRITE_RAM + 0x1F80u;
	set_object_proximity_flag(flag_value, other_object);
	flag_value = 4u;
	other_object = SPRITE_RAM + 0x2280u;
	set_object_proximity_flag(flag_value, other_object);
	slot_offset = 8u;
	r49 = SPRITE_RAM + 0x2580u;
	other_object = SPRITE_RAM + 0x2580u;
	set_object_proximity_flag((uint8_t)slot_offset, other_object);
	slot_offset = generate_random_seed(slot_offset);
	slot_offset = LINKED(slot_offset, (uint16_t)slot_offset >> 5);
	slot_offset = LINKED(slot_offset, slot_offset & 3u);
	if ((r82 & 0xFFu & shl32(1u, (int)((uint8_t)slot_offset))) != 0u)
	{
		carry = (uint16_t)slot_offset >> 14;
		slot_offset = LINKED(slot_offset, (uint16_t)(slot_offset << 2));
		r49 = ram_addresses_01e910[(uint16_t)slot_offset / 4u];
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	}
	else
	{
		slot_offset = 0u;
		carry = r82 & 1u;
		slot_index = (uint8_t)r82 >> 1;
		r82 = slot_index;
		if (carry)
		{
			carry = (uint16_t)slot_offset >> 14;
			slot_offset = LINKED(slot_offset, (uint16_t)(slot_offset << 2));
			r49 = ram_addresses_01e910[(uint16_t)slot_offset / 4u];
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		}
		else
		{
			slot_offset = (uint8_t)(slot_offset + 1u);
			carry = slot_index & 1u;
			slot_index = slot_index >> 1;
			r82 = slot_index;
			if (carry)
			{
				carry = (uint16_t)slot_offset >> 14;
				slot_offset = LINKED(slot_offset, (uint16_t)(slot_offset << 2));
				r49 = ram_addresses_01e910[(uint16_t)slot_offset / 4u];
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			}
			else
			{
				slot_offset = (uint8_t)(slot_offset + 1u);
				carry = slot_index & 1u;
				slot_index = slot_index >> 1;
				r82 = slot_index;
				if (carry)
				{
					carry = (uint16_t)slot_offset >> 14;
					slot_offset = LINKED(slot_offset, (uint16_t)(slot_offset << 2));
					r49 = ram_addresses_01e910[(uint16_t)slot_offset / 4u];
					carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				}
				else
				{
					slot_offset = (uint8_t)(slot_offset + 1u);
					carry = slot_index & 1u;
					r82 = slot_index >> 1;
					if (carry)
					{
						carry = (uint16_t)slot_offset >> 14;
						slot_offset = LINKED(slot_offset, (uint16_t)(slot_offset << 2));
						r49 = ram_addresses_01e910[(uint16_t)slot_offset / 4u];
						carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
					}
				}
			}
		}
	}
	*p_slot_index = slot_index;
	*p_slot_offset = slot_offset;
	*p_carry = carry;
}

/* Sets a flag on another object when it is active and within proximity. */
void set_object_proximity_flag(uint8_t flag_value, uint32_t other_object)
{
	if (io_read8(other_object + 2u) != 0u && (io_read8(other_object + 0x60u) & 0x80u) != 0u)
		r82 = (uint8_t)(r82 | flag_value);
}

/* Generates a random seed, masks it, and writes the result as the object's sprite attribute byte. */
uint32_t randomize_sprite_attribute(uint32_t seed, uint32_t object)
{
	seed = generate_random_seed(seed);
	seed = seed & ~0xCFu;
	seed = (seed & ~0xFFu) | (uint8_t)(seed + 0x10u);
	io_write8(object + 0x72u, seed);
	return seed;
}

/* Checks whether the screen scroll position is within the valid range for gameplay. */
uint32_t check_screen_scroll_position(void)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;

	if (unk_10430B != 0u || unk_104300 != 0u)
	{
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
		return carry;
	}
	carry = unk_106032 < 0x600u;
	return carry;
}

/* Selects a wave table based on the player's state and layer, then initialises the next batch of enemies
   with their speeds and wave data. */
void initialise_wave_batch_for_player(uint32_t player, uint32_t *p_entity_result, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_extend)
{
	uint32_t y_position = *p_y_position;
	uint32_t extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;

	table_address = 0x1E9AEu;
	if (io_read8(player + 0x42u) != 2u)
	{
		table_address = 0x1E9B6u;
		if (io_read8(player + 0x42u) != 3u)
		{
			table_address = 0x1E9BEu;
			if (unk_104300 != 2u)
			{
				table_address = 0x1E9A6u;
				if ((io_read8(player + 3u) & 0x20u) != 0u)
					table_address = child_script_01e99e_ADDRESS;
			}
		}
	}
	initialise_wave_batch(player, table_address, &ignored, &y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_extend, &extend);
	*p_entity_result = r64 & 0xFFu;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Decrements the rider's box timer, then runs the box handler with its table and code table for
   collision and movement. */
void rider_run_box_handler(uint32_t rider, uint32_t *p_speed, uint32_t *p_direction, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint32_t direction = *p_direction;
	uint32_t position_data = 0;

	if (io_read16(rider + 0xF4u) != 0u)
		io_write16(rider + 0xF4u, io_read16(rider + 0xF4u) - 1u);
	position_data = box_01e9f2_ADDRESS;
	*p_target_slot_out = code_table_01e9fa_ADDRESS;
	run_rider_state_dispatch(rider, position_data, p_speed, &direction, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
	*p_direction = (*p_direction & 0xFFFF0000u) | (direction & 0xFFFFu);
}

/* Reads the rider's position fields, then dispatches the matching collision or state handler from a
   lookup table indexed by the rider's state byte. */
void run_rider_state_dispatch(uint32_t rider, uint32_t position_data, uint32_t *p_x_position, uint32_t *p_tile_data, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_handler_table)
{
	uint32_t x_position = *p_x_position;
	uint32_t tile_data = *p_tile_data;
	uint16_t d2 = 0;
	uint32_t jump_target = 0;

	x_position = (x_position & ~0xFFFFu) | mem_read16(position_data);
	r65 = x_position;
	position_data += 2u;
	r67 = mem_read16(position_data);
	position_data += 2u;
	d2 = mem_read16(position_data);
	r70 = d2;
	tile_data = (tile_data & ~0xFFFFu) | mem_read16(position_data + 2u);
	r74 = tile_data;
	if (io_read8(rider + 0x2Bu) != 0u)
		r70 = (uint16_t)(0u - d2);
	jump_target = mem_read32(*p_handler_table + (uint16_t)((uint32_t)io_read8(rider + 0x2Au) << 2));
	switch (jump_target)
	{
	case update_rider_map_collisions_ADDRESS:
		update_rider_map_collisions((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case resolve_player_rider_collisions_ADDRESS:
		resolve_player_rider_collisions((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case handle_rider_downward_shooting_ADDRESS:
		handle_rider_downward_shooting((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case handle_rider_upward_shooting_ADDRESS:
		handle_rider_upward_shooting((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_collision_bounce_check_ADDRESS:
		rider_collision_bounce_check((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_collision_direction_check_ADDRESS:
		rider_collision_direction_check((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_collision_knockback_check_ADDRESS:
		rider_collision_knockback_check((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_platform_jump_collision_check_ADDRESS:
		rider_platform_jump_collision_check((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case process_rider_physics_ADDRESS:
		process_rider_physics(rider, &x_position, &tile_data, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case empty_placeholder_one_ADDRESS:
		empty_placeholder_one();
		break;
	case empty_placeholder_two_ADDRESS:
		empty_placeholder_two();
		break;
	case dispatch_rider_direction_action_ADDRESS:
		dispatch_rider_direction_action((uint8_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case dispatch_rider_collision_action_ADDRESS:
		dispatch_rider_collision_action((uint8_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case dispatch_rider_step_action_ADDRESS:
		dispatch_rider_step_action((uint8_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_step_normal_ADDRESS:
		rider_step_normal((uint8_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_step_knockback_check_ADDRESS:
		rider_step_knockback_check((uint8_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_step_recovery_ADDRESS:
		rider_step_recovery((uint8_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case dispatch_rider_post_step_action_ADDRESS:
		dispatch_rider_post_step_action((uint8_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case resolve_rider_map_sprite_hit_ADDRESS:
		resolve_rider_map_sprite_hit((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case resolve_rider_collision_state_ADDRESS:
		resolve_rider_collision_state(tile_data, rider, &x_position, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case update_rider_mounted_state_ADDRESS:
		update_rider_mounted_state(tile_data, rider, &x_position, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case update_rider_platform_state_ADDRESS:
		update_rider_platform_state(tile_data, rider, &x_position, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case check_rider_map_and_shoot_ADDRESS:
		check_rider_map_and_shoot(tile_data, rider, &x_position, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_step_jump_and_landing_ADDRESS:
		rider_step_jump_and_landing((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_dispatch_collision_substates_ADDRESS:
		rider_dispatch_collision_substates((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case enemy_state_collision_dispatch_ADDRESS:
		enemy_state_collision_dispatch((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_movement_and_bounce_ADDRESS:
		rider_movement_and_bounce((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_collision_dispatch_ADDRESS:
		rider_collision_dispatch((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_dispatch_platform_states_ADDRESS:
		rider_dispatch_platform_states((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_dispatch_jump_states_ADDRESS:
		rider_dispatch_jump_states((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_check_vertical_proximity_walk_ADDRESS:
		rider_check_vertical_proximity_walk((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_check_vertical_proximity_fall_ADDRESS:
		rider_check_vertical_proximity_fall((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_dispatch_platform_fall_ADDRESS:
		rider_dispatch_platform_fall((uint8_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_update_state_transitions_ADDRESS:
		rider_update_state_transitions((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_dispatch_state_with_animations_ADDRESS:
		rider_dispatch_state_with_animations(rider, &x_position, &tile_data, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case dispatch_rider_collision_check_ADDRESS:
		dispatch_rider_collision_check((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case handle_rider_mounted_physics_ADDRESS:
		handle_rider_mounted_physics((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case dispatch_rider_main_state_ADDRESS:
		dispatch_rider_main_state(rider, &x_position, &tile_data, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case dispatch_rider_hit_type_a_ADDRESS:
		dispatch_rider_hit_type_a((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case dispatch_rider_hit_type_b_ADDRESS:
		dispatch_rider_hit_type_b((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case dispatch_rider_shot_hit_types_ADDRESS:
		dispatch_rider_shot_hit_types((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case handle_rider_platform_landing_ADDRESS:
		handle_rider_platform_landing((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case resolve_rider_sprite_collisions_ADDRESS:
		resolve_rider_sprite_collisions(tile_data, rider, &x_position, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case update_rider_surface_state_ADDRESS:
		update_rider_surface_state(tile_data, rider, &x_position, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_check_platform_landing_ADDRESS:
		rider_check_platform_landing(tile_data, rider, &x_position, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case resolve_rider_platform_collision_ADDRESS:
		resolve_rider_platform_collision(tile_data, rider, &x_position, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case resolve_state_landing_ADDRESS:
		resolve_state_landing((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_ground_surface_check_ADDRESS:
		rider_ground_surface_check((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_map_bounce_check_ADDRESS:
		rider_map_bounce_check((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_map_stop_or_launch_ADDRESS:
		rider_map_stop_or_launch((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_collision_state_dispatch_ADDRESS:
		rider_collision_state_dispatch((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case dispatch_rider_state_update_ADDRESS:
		dispatch_rider_state_update((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_movement_state_dispatch_ADDRESS:
		rider_movement_state_dispatch((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case check_rider_mounted_hit_ADDRESS:
		check_rider_mounted_hit((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_dismount_on_platform_ADDRESS:
		rider_dismount_on_platform((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_map_animations_update_ADDRESS:
		rider_map_animations_update((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_landing_animations_ADDRESS:
		rider_landing_animations((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_dismount_handler_ADDRESS:
		rider_dismount_handler((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_landing_collision_check_ADDRESS:
		rider_landing_collision_check((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_state_twenty_update_ADDRESS:
		rider_state_twenty_update(rider, &x_position, &tile_data, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_walk_direction_check_ADDRESS:
		rider_walk_direction_check((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_walk_landing_direction_ADDRESS:
		rider_walk_landing_direction((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_multi_state_dispatch_ADDRESS:
		rider_multi_state_dispatch((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case dispatch_rider_collision_state_ADDRESS:
		dispatch_rider_collision_state((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case dispatch_rider_landing_state_ADDRESS:
		dispatch_rider_landing_state((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_map_anim_sprite_collision_ADDRESS:
		rider_map_anim_sprite_collision((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case check_rider_mounted_platform_ADDRESS:
		check_rider_mounted_platform((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case check_rider_platform_collision_alt_ADDRESS:
		check_rider_platform_collision_alt((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case resolve_rider_hit_dispatch_ADDRESS:
		resolve_rider_hit_dispatch((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_map_movement_response_ADDRESS:
		rider_map_movement_response((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	}
	*p_x_position = x_position;
	*p_tile_data = (*p_tile_data & 0xFFFF0000u) | (tile_data & 0xFFFFu);
}

/* Handles a rider's platform landing by checking map and sprite collisions, applying position offsets,
   and transitioning the rider to the appropriate state based on what it hits. */
void handle_rider_platform_landing(uint16_t x_position, uint32_t y_position, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_y, uint32_t *p_target_object)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t updated_y = *p_updated_y;
	uint32_t carry = 0, extend = 0;
	uint16_t recheck_y = 0, x_position_2 = 0, y_position_2 = 0;
	uint32_t d7 = 0, left_caller = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position_2 = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_animations(x_position, y_position_2, y_position, rider, &collision_tile, p_y_distance, &updated_y, &d7, p_target_object);
		if (io_read8(rider + 0x73u) != 0u)
		{
			updated_y = (uint16_t)r70;
			r82 = updated_y;
			y_position_3 = (uint16_t)((y_position & ~0xFF00u) | (r74 & 0xFF00u));
			check_sprite_collision(y_position, rider, 0u, &collision_tile, p_y_distance, &updated_y, &y_position_3, p_target_object, &carry, &extend);
			r76 = collision_tile;
			if (carry || (uint8_t)r76 == 1u || (uint8_t)r76 == 2u)
			{
				if ((uint8_t)r76 == 6u || (uint8_t)r76 == 3u)
				{
					io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
					x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
					recheck_y = (uint16_t)(r67 & 0xFFFFu);
					x_position_2 = (uint16_t)(r70 & 0xFFFFu);
					y_position = (y_position & ~0xFF00u) | (r74 & 0xFF00u);
					check_enemy_platform_landing(x_position, recheck_y, x_position_2, y_position, rider, &collision_tile, p_y_distance, &updated_y, p_target_object);
				}
				else
				{
					updated_y = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
					r82 = updated_y;
					y_position_3 = (uint16_t)r67;
					check_sprite_collision(y_position, rider, 0u, &collision_tile, p_y_distance, &updated_y, &y_position_3, p_target_object, &carry, &extend);
					r76 = collision_tile;
					if (carry == 0u)
						reset_object_state_to_seven(rider);
					else
					{
						collision_tile = (collision_tile & ~0xFFu) | (r76 & 0xFFu);
						apply_offset_to_position((uint8_t)collision_tile, rider, *p_target_object);
						io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
						check_horizontal_proximity_four_zones(rider, &updated_y, &carry);
						if (carry)
							check_ledge_and_set_state((uint8_t)x_position, y_position, rider, &collision_tile, p_y_distance, &updated_y, p_target_object);
						else
						{
							switch ((uint32_t)(int8_t)r76)
							{
							case 5:
								reset_object_state_to_seven(rider);
								break;
							case 3:
								x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
								recheck_y = (uint16_t)(r67 & 0xFFFFu);
								x_position_2 = (uint16_t)(r70 & 0xFFFFu);
								y_position = (y_position & ~0xFF00u) | (r74 & 0xFF00u);
								check_enemy_platform_landing(x_position, recheck_y, x_position_2, y_position, rider, &collision_tile, p_y_distance, &updated_y, p_target_object);
								break;
							case 1:
								set_player_state_from_flag_high(rider);
								break;
							case 2:
								set_player_state_from_flag_low(rider);
								break;
							case 4:
								reset_player_state_for_platform(rider);
								break;
							case 6:
								skip_rider_collision_step();
								break;
							case 0:
							case 7:
							case 9:
							case 11:
							case 12:
							case 13:
							case 14:
							case 15:
								reset_sprite_state_and_velocities(rider);
								break;
							case 8:
								set_player_state_38(rider);
								break;
							case 10:
								set_player_state_11(rider, *p_target_object);
								break;
							}
						}
					}
				}
			}
			else
				set_player_state_six(rider);
		}
		else
		{
			d7 = randomize_sprite_attribute(d7, rider);
			io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
			io_write8(rider + 0x13u, 2u);
			io_write8(rider + 0x16u, 0u);
			d7 = generate_random_seed(d7);
			io_write8(rider + 0x72u, ((uint8_t)d7 >> 4) + 8u);
		}
	}
	*p_collision_tile = collision_tile;
	*p_updated_y = (*p_updated_y & 0xFFFF0000u) | (updated_y & 0xFFFFu);
}

/* Checks for a ledge ahead and toggles the object's secondary state and sets state five if clear, or
   state twenty-four if a ledge is found. */
void check_ledge_and_set_state(uint8_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint32_t x_position_result = *p_x_position_result;
	uint32_t carry = 0;

	check_ledge_ahead(x_position, tile_number, object, p_collision_tile, p_y_distance, &x_position_result, p_target_slot, &carry);
	if (carry == 0u)
	{
		io_write8(object + 0x2Bu, io_read8(object + 0x2Bu) ^ 1u);
		io_write8(object + 0x2Au, 5u);
		clear_player_state_and_velocities(object);
	}
	else
	{
		io_write8(object + 0x2Au, 0x18u);
		clear_player_state_and_velocities(object);
	}
	*p_x_position_result = (*p_x_position_result & 0xFFFF0000u) | (x_position_result & 0xFFFFu);
}

/* Sets the object's state byte to seven and clears its state counter and all velocities. */
void reset_object_state_to_seven(uint32_t object)
{
	io_write8(object + 0x2Au, 7u);
	clear_player_state_and_velocities(object);
}

/* Sets the player's state byte to 6 and resets the state counter and velocities. */
void set_player_state_six(uint32_t player)
{
	io_write8(player + 0x2Au, 6u);
	clear_player_state_and_velocities(player);
}

/* Checks whether the enemy lands on a platform or wall, and transitions the enemy to the appropriate
   state based on what it hits. */
void check_enemy_platform_landing(uint16_t recheck_x, uint16_t recheck_y, uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_hit_y, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t hit_y = 0, y_position = 0;

	hit_y = x_position;
	r82 = hit_y;
	y_position = (uint16_t)(tile_number + 0x48u);
	r74 = tile_number;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, &hit_y, &y_position, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u || ((uint8_t)r76 != 6u && (uint8_t)r76 != 3u))
	{
		io_write8(enemy + 0x2Au, 5u);
		clear_player_state_and_velocities(enemy);
	}
	else
	{
		hit_y = (uint16_t)recheck_x;
		r82 = hit_y;
		y_position = recheck_y;
		r74 = tile_number;
		check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, &hit_y, &y_position, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u || (uint8_t)r76 == 5u)
			reset_object_state_to_seven(enemy);
		else
		{
			io_write8(enemy + 0x2Bu, io_read8(enemy + 0x2Bu) ^ 1u);
			reset_sprite_state_and_velocities(enemy);
		}
	}
	*p_hit_y = (*p_hit_y & 0xFFFF0000u) | (hit_y & 0xFFFFu);
}

/* Sets the player's state byte to 5 and resets the state counter and velocities. */
void set_player_state_five(uint32_t player)
{
	io_write8(player + 0x2Au, 5u);
	clear_player_state_and_velocities(player);
}

/* Sets the player's state to 4 when the flag byte is non-zero, otherwise to 3, then resets the state
   counter and velocities. */
void set_player_state_from_flag_high(uint32_t player)
{
	if (io_read8(player + 0x2Bu) != 0u)
	{
		io_write8(player + 0x2Au, 4u);
		clear_player_state_and_velocities(player);
		return;
	}
	io_write8(player + 0x2Au, 3u);
	clear_player_state_and_velocities(player);
}

/* Sets the player's state to 3 when the flag byte is non-zero, otherwise to 4, then resets the state
   counter and velocities. */
void set_player_state_from_flag_low(uint32_t player)
{
	if (io_read8(player + 0x2Bu) != 0u)
	{
		io_write8(player + 0x2Au, 3u);
		clear_player_state_and_velocities(player);
		return;
	}
	io_write8(player + 0x2Au, 4u);
	clear_player_state_and_velocities(player);
}

/* Sets the player's state byte to 2 and resets the state counter and velocities. */
void reset_player_state_for_platform(uint32_t player)
{
	io_write8(player + 0x2Au, 2u);
	clear_player_state_and_velocities(player);
}

/* An empty handler that does nothing. */
void skip_rider_collision_step(void)
{
}

/* Sets the player's state byte to 1 and resets the state counter and velocities. */
void reset_sprite_state_and_velocities(uint32_t player)
{
	io_write8(player + 0x2Au, 1u);
	clear_player_state_and_velocities(player);
}

/* Sets the player's state to 38 and clears its state counter and velocities. */
void set_player_state_38(uint32_t player)
{
	io_write8(player + 0x2Au, 0x26u);
	clear_player_state_and_velocities(player);
}

/* Copies fields from a source object into the player, sets the player's state to 11, and clears its
   state counter and velocities. */
void set_player_state_11(uint32_t player, uint32_t source)
{
	io_write32(player + 0xC0u, source);
	io_write16(player + 0x52u, io_read16(source + 0x52u));
	io_write16(player + 0x56u, io_read16(source + 0x56u));
	io_write8(player + 0x2Au, 0xBu);
	clear_player_state_and_velocities(player);
}

/* Checks for a ledge or obstacle ahead of the object based on its facing state and flips direction if
   needed. */
void check_ledge_ahead(uint8_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot, uint32_t *p_carry)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_position = *p_y_position;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint16_t d0 = 0, d1 = 0;
	uint32_t d7 = 0, y_position_2 = 0;

	if ((uint8_t)r76 == 1u)
	{
		y_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		d7 = (uint16_t)r67;
		d0 = 0x18u;
		r65 = 0x18u;
		d1 = 0x18u;
		r67 = 0x18u;
		if (io_read8(object + 0x2Bu) != 0u)
		{
			d0 = (uint16_t)(0u - d0);
			r65 = d0;
			d1 = (uint16_t)(0u - d1);
			r67 = d1;
		}
		y_position = (uint16_t)(y_position + d0);
		r82 = y_position;
		d7 = (uint16_t)(d7 + d1);
		check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &y_position, &d7, p_target_slot, &carry, &extend);
		r76 = collision_tile;
		if (carry)
		{
			carry = (uint8_t)r76 == 0u;
			if ((uint8_t)r76 == 1u)
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			else
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
		}
	}
	else if ((uint8_t)r76 == 2u)
	{
		y_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		d7 = (uint16_t)r67;
		d0 = 0x18u;
		r65 = 0x18u;
		d1 = 0xFFE8u;
		r67 = 0xFFE8u;
		if (io_read8(object + 0x2Bu) != 0u)
		{
			d0 = (uint16_t)(0u - d0);
			r65 = d0;
			d1 = (uint16_t)(0u - d1);
			r67 = d1;
		}
		y_position = (uint16_t)(y_position + d0);
		r82 = y_position;
		d7 = (uint16_t)(d7 + d1);
		check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &y_position, &d7, p_target_slot, &carry, &extend);
		r76 = collision_tile;
		if (carry)
		{
			carry = (uint8_t)r76 < 2u;
			if ((uint8_t)r76 != 2u)
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
			else
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		}
	}
	else if ((uint8_t)r76 == 4u || (uint8_t)r76 != 6u)
	{
		y_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position_2 = (uint16_t)r67;
		d0 = 0x18u;
		r65 = 0x18u;
		if (io_read8(object + 0x2Bu) != 0u)
		{
			d0 = (uint16_t)(0u - d0);
			r65 = d0;
		}
		y_position = (uint16_t)(y_position + d0);
		r82 = y_position;
		check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &y_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = collision_tile;
		if (carry)
		{
			carry = (uint8_t)r76 < 0u;
			if ((uint8_t)r76 == 0u)
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			else
			{
				carry = (uint8_t)r76 < 8u;
				if ((uint8_t)r76 >= 8u)
					carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				else
				{
					carry = (uint8_t)r76 < 4u;
					if ((uint8_t)r76 != 4u)
						carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
					else
						carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				}
			}
		}
	}
	else
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	*p_collision_tile = collision_tile;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
	*p_carry = carry;
}

/* Resolves the object's sprite and map collisions each frame, adjusting its state and position through
   platform landings, ledges, and state transitions. */
void resolve_rider_sprite_collisions(uint32_t tile_number, uint32_t object, uint32_t *p_updated_x_position, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0, recheck_y = 0, x_position = 0, y_position = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, left_caller = 0, y_position_2 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	*p_updated_x_position = (*p_updated_x_position & ~0xFF00u) | (r65 & 0xFF00u);
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations((uint16_t)*p_updated_x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_y_position, &ignored, &ignored_2);
	if (io_read8(object + 0x73u) == 0u)
	{
		if ((unk_104302 & 0x80u) != 0u)
			io_write8(object + 0x2Bu, 1u);
		else if (io_read16(object + 0xF4u) != 0u)
		{
			if ((int16_t)io_read16(object + 0x50u) < 0 || io_read16(object + 0x50u) < 0x61u)
				io_write8(object + 0x2Bu, 1u);
			else if (io_read16(object + 0x50u) < 0x70u)
				io_write8(object + 0x72u, 1u);
			else if (io_read16(object + 0x50u) >= 0x190u)
			{
				if (io_read16(object + 0x50u) >= 0x1C0u)
					io_write8(object + 0x2Bu, 0u);
				else
					io_write8(object + 0x72u, 1u);
			}
		}
		*p_updated_y_position = (*p_updated_y_position & ~0xFFFFu) | (uint16_t)((*p_updated_x_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_updated_y_position;
		y_position_2 = (uint16_t)r67;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_y_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u || (uint8_t)r76 == 5u)
		{
			reset_object_state_to_seven(object);
			return;
		}
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		if (io_read8(object + 0x13u) != 3u)
		{
			io_write8(object + 0x13u, 3u);
			io_write8(object + 0x16u, 0u);
		}
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | io_read8(object + 0x26u);
		if (io_read8(object + 0x2Bu) != 0u)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		a4 = object;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | io_read16(a4 + 0x76u);
		r79 = *p_y_distance;
		*p_updated_y_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, a4);
		return;
	}
	*p_updated_y_position = (*p_updated_y_position & ~0xFFFFu) | (uint16_t)r70;
	r82 = *p_updated_y_position;
	y_position_2 = (uint16_t)((tile_number & ~0xFF00u) | (r74 & 0xFF00u));
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_y_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u && (uint8_t)r76 != 1u && (uint8_t)r76 != 2u)
	{
		set_player_state_six(object);
		return;
	}
	if ((uint8_t)r76 == 6u || (uint8_t)r76 == 3u)
	{
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		*p_updated_x_position = (*p_updated_x_position & ~0xFF00u) | (r65 & 0xFF00u);
		recheck_y = (uint16_t)(r67 & 0xFFFFu);
		x_position = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		check_enemy_platform_landing((uint16_t)*p_updated_x_position, recheck_y, x_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_y_position, p_target_slot);
		return;
	}
	*p_updated_y_position = (*p_updated_y_position & ~0xFFFFu) | (uint16_t)((*p_updated_x_position & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = *p_updated_y_position;
	y_position_2 = (uint16_t)r67;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_y_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		reset_object_state_to_seven(object);
		return;
	}
	*p_collision_tile = (*p_collision_tile & ~0xFFu) | (r76 & 0xFFu);
	apply_offset_to_position((uint8_t)*p_collision_tile, object, *p_target_slot);
	io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
	check_horizontal_proximity_four_zones(object, p_updated_y_position, &carry);
	if (carry)
	{
		check_ledge_and_set_state((uint8_t)*p_updated_x_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_y_position, p_target_slot);
		return;
	}
	d7 = (uint16_t)(int8_t)r76;
	carry = (d7 >> 14) & 1u;
	d7 = (uint16_t)((uint32_t)d7 << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 20:
		set_player_state_six(object);
		return;
	case 12:
		set_player_state_five(object);
		return;
	case 4:
		set_player_state_from_flag_high(object);
		return;
	case 8:
		set_player_state_from_flag_low(object);
		return;
	case 16:
		reset_player_state_for_platform(object);
		return;
	case 24:
		skip_rider_collision_step();
		return;
	case 28:
	case 32:
	case 36:
	case 52:
	case 56:
	case 60:
		reset_sprite_state_and_velocities(object);
		return;
	case 40:
		set_player_state_11(object, *p_target_slot);
		return;
	case 0:
	case 44:
	case 48:
		check_enemy_layer_and_face(d7, object, carry, p_updated_x_position, p_updated_y_position);
		return;
	}
}

/* Finds a sprite slot, randomizes the enemy's attribute, and decides whether the enemy should face
   toward the player or go offscreen based on layer comparison. */
void check_enemy_layer_and_face(uint32_t slot_offset, uint32_t enemy, uint32_t carry, uint32_t *p_facing, uint32_t *p_sprite_attribute)
{
	uint32_t target_object = 0;
	uint8_t t1 = 0;

	find_free_sprite_slot(enemy, p_sprite_attribute, &slot_offset, &carry);
	if (carry == 0u)
	{
		return;
	}
	if (io_read8(enemy + 0x72u) != 0u)
	{
		t1 = io_read8(enemy + 0x72u);
		io_write8(enemy + 0x72u, t1 - 1u);
		if (t1 != 1u)
		{
			return;
		}
	}
	randomize_sprite_attribute(slot_offset, enemy);
	*p_sprite_attribute = (*p_sprite_attribute & ~0xFFu) | io_read8(r49 + 3u);
	*p_sprite_attribute = (*p_sprite_attribute & ~0xFFu) | ((uint8_t)*p_sprite_attribute >> 4);
	r82 = *p_sprite_attribute & 3u;
	target_object = r49;
	update_object_facing(enemy, target_object, p_facing, p_sprite_attribute);
}

/* Decides whether the object should face left or right toward a target, using the target's distance and
   a timer, and stores the facing direction. */
void update_object_facing(uint32_t object, uint32_t target_object, uint32_t *p_facing, uint32_t *p_distance)
{
	uint32_t facing = *p_facing;
	uint16_t distance = (uint16_t)*p_distance;

	if (io_read8(object + 0xF3u) == 0u)
	{
		facing = 0u;
		r65 = 0u;
		if ((unk_104302 & 0x80u) != 0u)
			facing = (uint8_t)(facing + 1u);
		else if (io_read16(object + 0xF4u) == 0u)
		{
			io_write8(object + 0xF3u, 1u);
			if (io_read16(object + 0x50u) < 0x120u)
				facing = (uint8_t)(facing + 1u);
		}
		else
		{
			distance = io_read16(target_object + 0x50u);
			r82 = distance;
			if (distance < io_read16(object + 0x50u))
				facing = (uint8_t)(facing + 1u);
		}
		io_write8(object + 0x2Bu, facing);
	}
	io_write8(object + 0x73u, 0u);
	*p_facing = facing;
	*p_distance = (*p_distance & 0xFFFF0000u) | distance;
}

/* Checks the collisions below and around the rider each frame and sets a new state from the surface it
   lands on. */
void update_rider_surface_state(uint32_t tile_number, uint32_t rider, uint32_t *p_x_position, uint32_t *p_surface_type, uint32_t *p_speed, uint32_t *p_y_position, uint32_t *p_source_object)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0, y_position = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, left_caller = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	*p_x_position = (*p_x_position & ~0xFF00u) | (r65 & 0xFF00u);
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations((uint16_t)*p_x_position, y_position, tile_number, rider, p_surface_type, p_speed, p_y_position, &ignored, &ignored_2);
	if (io_read8(rider + 0x73u) == 0u)
	{
		if ((unk_104302 & 0x80u) != 0u)
			io_write8(rider + 0x2Bu, 1u);
		else if (io_read16(rider + 0xF4u) != 0u)
		{
			if ((int16_t)io_read16(rider + 0x50u) < 0 || io_read16(rider + 0x50u) < 0x61u)
				io_write8(rider + 0x2Bu, 1u);
			else if (io_read16(rider + 0x50u) < 0x70u)
				io_write8(rider + 0x72u, 1u);
			else if (io_read16(rider + 0x50u) >= 0x190u)
			{
				if (io_read16(rider + 0x50u) >= 0x1C0u)
					io_write8(rider + 0x2Bu, 0u);
				else
					io_write8(rider + 0x72u, 1u);
			}
		}
		*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_y_position;
		y_position_3 = (uint16_t)r67;
		check_sprite_collision(tile_number, rider, 0u, p_surface_type, p_speed, p_y_position, &y_position_3, p_source_object, &carry, &extend);
		r76 = *p_surface_type;
		if (carry == 0u || (uint8_t)r76 == 5u)
		{
			reset_object_state_to_seven(rider);
			return;
		}
		io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
		io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_speed & ~0xFFu) | (r79 & 0xFFu)));
		if (io_read8(rider + 0x13u) != 4u)
		{
			io_write8(rider + 0x13u, 4u);
			io_write8(rider + 0x16u, 0u);
		}
		*p_surface_type = (*p_surface_type & ~0xFFu) | io_read8(rider + 0x26u);
		if (io_read8(rider + 0x2Bu) != 0u)
			*p_surface_type = (*p_surface_type & ~0xFFu) | (uint8_t)(0u - *p_surface_type);
		a4 = rider;
		*p_speed = (*p_speed & ~0xFFFFu) | io_read16(a4 + 0x76u);
		r79 = *p_speed;
		*p_y_position = set_sprite_direction_vector((uint8_t)*p_surface_type, (uint16_t)*p_speed, a4);
		return;
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)r70;
	r82 = *p_y_position;
	y_position_3 = (uint16_t)((tile_number & ~0xFF00u) | (r74 & 0xFF00u));
	check_sprite_collision(tile_number, rider, 0u, p_surface_type, p_speed, p_y_position, &y_position_3, p_source_object, &carry, &extend);
	r76 = *p_surface_type;
	if (carry == 0u && (uint8_t)r76 != 1u && (uint8_t)r76 != 2u)
	{
		io_write8(rider + 0x2Au, 6u);
		clear_player_state_and_velocities(rider);
		return;
	}
	if ((uint8_t)r76 == 6u || (uint8_t)r76 == 3u)
	{
		io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_speed & ~0xFFu) | (r79 & 0xFFu)));
		*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)r70;
		r82 = *p_y_position;
		y_position_3 = (uint16_t)(((tile_number & ~0xFF00u) | (r74 & 0xFF00u)) + 0x48u);
		check_sprite_collision(tile_number, rider, 0u, p_surface_type, p_speed, p_y_position, &y_position_3, p_source_object, &carry, &extend);
		r76 = *p_surface_type;
		if (carry == 0u || ((uint8_t)r76 != 6u && (uint8_t)r76 != 3u))
		{
			io_write8(rider + 0x2Au, 0x16u);
			clear_player_state_and_velocities(rider);
			return;
		}
		*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_y_position;
		y_position_3 = (uint16_t)r67;
		check_sprite_collision(tile_number, rider, 0u, p_surface_type, p_speed, p_y_position, &y_position_3, p_source_object, &carry, &extend);
		r76 = *p_surface_type;
		if (carry == 0u || (uint8_t)r76 == 5u)
		{
			reset_object_state_to_seven(rider);
			return;
		}
		io_write8(rider + 0x2Bu, io_read8(rider + 0x2Bu) ^ 1u);
		io_write8(rider + 0x2Au, 2u);
		clear_player_state_and_velocities(rider);
		return;
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = *p_y_position;
	y_position_3 = (uint16_t)r67;
	check_sprite_collision(tile_number, rider, 0u, p_surface_type, p_speed, p_y_position, &y_position_3, p_source_object, &carry, &extend);
	r76 = *p_surface_type;
	if (carry == 0u)
	{
		reset_object_state_to_seven(rider);
		return;
	}
	*p_surface_type = (*p_surface_type & ~0xFFu) | (r76 & 0xFFu);
	apply_offset_to_position((uint8_t)*p_surface_type, rider, *p_source_object);
	io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_speed & ~0xFFu) | (r79 & 0xFFu)));
	check_horizontal_proximity_four_zones(rider, p_y_position, &carry);
	if (carry)
	{
		check_ledge_and_set_state((uint8_t)*p_x_position, tile_number, rider, p_surface_type, p_speed, p_y_position, p_source_object);
		return;
	}
	d7 = (uint16_t)(int8_t)r76;
	carry = (d7 >> 14) & 1u;
	d7 = (uint16_t)((uint32_t)d7 << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 20:
		reset_object_state_to_seven(rider);
		return;
	case 4:
		set_player_state_from_flag_high(rider);
		return;
	case 8:
		set_player_state_from_flag_low(rider);
		return;
	case 0:
	case 28:
	case 36:
	case 44:
	case 48:
	case 52:
	case 56:
	case 60:
		reset_sprite_state_and_velocities(rider);
		return;
	case 32:
		set_player_state_38(rider);
		return;
	case 40:
		set_player_state_11(rider, *p_source_object);
		return;
	case 12:
	case 24:
		set_player_state_22(rider);
		return;
	case 16:
		spawn_from_parts_with_delay(d7, rider, carry, p_x_position, p_y_position);
		return;
	}
}

/* Sets the player's state to 22 and clears its state counter and velocities. */
void set_player_state_22(uint32_t player)
{
	io_write8(player + 0x2Au, 0x16u);
	clear_player_state_and_velocities(player);
}

/* Finds a free sprite slot for the object, optionally waits for a countdown at offset 0x72, then
   randomizes the sprite attribute and updates the object's facing. */
void spawn_from_parts_with_delay(uint32_t slot_offset, uint32_t object, uint32_t carry, uint32_t *p_facing, uint32_t *p_sprite_index)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t target_object = 0;
	uint8_t t1 = 0;

	find_free_sprite_slot(object, &sprite_index, &slot_offset, &carry);
	if (carry)
	{
		if (io_read8(object + 0x72u) == 0u)
		{
			randomize_sprite_attribute(slot_offset, object);
			sprite_index = (sprite_index & ~0xFFu) | io_read8(r49 + 3u);
			sprite_index = (sprite_index & ~0xFFu) | ((uint8_t)sprite_index >> 4);
			sprite_index = sprite_index & ~0xFCu;
			if ((uint8_t)sprite_index == ((io_read8(object + 3u) >> 4) & 3u))
			{
				target_object = r49;
				r82 = sprite_index;
				*p_sprite_index = sprite_index;
				update_object_facing(object, target_object, p_facing, p_sprite_index);
				return;
			}
			target_object = r49;
			r82 = sprite_index;
			*p_sprite_index = sprite_index;
			update_object_facing(object, target_object, p_facing, p_sprite_index);
			return;
		}
		t1 = io_read8(object + 0x72u);
		io_write8(object + 0x72u, t1 - 1u);
		if (t1 == 1u)
		{
			randomize_sprite_attribute(slot_offset, object);
			sprite_index = (sprite_index & ~0xFFu) | io_read8(r49 + 3u);
			sprite_index = (sprite_index & ~0xFFu) | ((uint8_t)sprite_index >> 4);
			sprite_index = sprite_index & ~0xFCu;
			if ((uint8_t)sprite_index == ((io_read8(object + 3u) >> 4) & 3u))
			{
				target_object = r49;
				r82 = sprite_index;
				*p_sprite_index = sprite_index;
				update_object_facing(object, target_object, p_facing, p_sprite_index);
				return;
			}
			target_object = r49;
			r82 = sprite_index;
			*p_sprite_index = sprite_index;
			update_object_facing(object, target_object, p_facing, p_sprite_index);
			return;
		}
	}
	*p_sprite_index = sprite_index;
}

/* Checks for a platform landing under a rider, updating its animation and position, and transitions it
   to the appropriate state based on what it hits. */
void rider_check_platform_landing(uint32_t tile_number, uint32_t rider, uint32_t *p_x_position, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0, recheck_y = 0, x_position = 0, y_position = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, left_caller = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	*p_x_position = (*p_x_position & ~0xFF00u) | (r65 & 0xFF00u);
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations((uint16_t)*p_x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, &ignored, &ignored_2);
	if (io_read8(rider + 0x73u) == 0u)
	{
		if ((unk_104302 & 0x80u) != 0u)
			io_write8(rider + 0x2Bu, 1u);
		else if (io_read16(rider + 0xF4u) != 0u)
		{
			if ((int16_t)io_read16(rider + 0x50u) < 0 || io_read16(rider + 0x50u) < 0x61u)
				io_write8(rider + 0x2Bu, 1u);
			else if (io_read16(rider + 0x50u) < 0x70u)
				io_write8(rider + 0x72u, 1u);
			else if (io_read16(rider + 0x50u) >= 0x190u)
			{
				if (io_read16(rider + 0x50u) >= 0x1C0u)
					io_write8(rider + 0x2Bu, 0u);
				else
					io_write8(rider + 0x72u, 1u);
			}
		}
		*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_y_position;
		y_position_3 = (uint16_t)r67;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u || (uint8_t)r76 == 5u)
		{
			reset_object_state_to_seven(rider);
			return;
		}
		io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
		io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		if (io_read8(rider + 0x13u) != 3u)
		{
			io_write8(rider + 0x13u, 3u);
			io_write8(rider + 0x16u, 0u);
		}
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x20u;
		if (io_read8(rider + 0x2Bu) != 0u)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		a4 = rider;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | io_read16(a4 + 0x76u);
		r79 = *p_y_distance;
		*p_y_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, a4);
		return;
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)r70;
	r82 = *p_y_position;
	y_position_3 = (uint16_t)((tile_number & ~0xFF00u) | (r74 & 0xFF00u));
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry)
	{
		check_horizontal_proximity_four_zones(rider, p_y_position, &carry);
		if (carry)
		{
			check_ledge_and_set_state((uint8_t)*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
			return;
		}
		if ((uint8_t)r76 == 3u)
		{
			*p_x_position = (*p_x_position & ~0xFF00u) | (r65 & 0xFF00u);
			recheck_y = (uint16_t)(r67 & 0xFFFFu);
			x_position = (uint16_t)(r70 & 0xFFFFu);
			tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
			check_enemy_platform_landing((uint16_t)*p_x_position, recheck_y, x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
			return;
		}
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = *p_y_position;
	y_position_3 = (uint16_t)r67;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		reset_object_state_to_seven(rider);
		return;
	}
	io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
	d7 = (uint16_t)((uint32_t)(int8_t)r76 << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 20:
		reset_object_state_to_seven(rider);
		return;
	case 12:
		set_player_state_five(rider);
		return;
	case 16:
		reset_player_state_for_platform(rider);
		return;
	case 24:
		skip_rider_collision_step();
		return;
	case 0:
	case 28:
	case 36:
	case 44:
	case 48:
	case 52:
	case 56:
	case 60:
		reset_sprite_state_and_velocities(rider);
		return;
	case 32:
		set_player_state_38(rider);
		return;
	case 40:
		set_player_state_11(rider, *p_target_slot);
		return;
	case 4:
		check_enemy_state_and_set_sprite(d7, rider, p_x_position, p_y_position);
		return;
	case 8:
		check_enemy_state_set_sprite_inv(d7, rider, p_x_position, p_y_position);
		return;
	}
}

/* Checks the enemy's state byte; if inactive it sets state 4 and resets, otherwise it resolves the
   enemy's layer priority and facing. */
void check_enemy_state_and_set_sprite(uint16_t sprite_attribute, uint32_t enemy, uint32_t *p_offscreen_flag, uint32_t *p_slot_offset)
{
	uint32_t carry = 0;

	carry = 0u;
	if (io_read8(enemy + 0x2Bu) == 0u)
	{
		check_enemy_layer_and_face(sprite_attribute, enemy, carry, p_offscreen_flag, p_slot_offset);
		return;
	}
	io_write8(enemy + 0x2Au, 4u);
	clear_player_state_and_velocities(enemy);
}

/* Checks the enemy's state byte inverted; if inactive it sets state 4 and resets, otherwise it resolves
   the enemy's layer priority and facing. */
void check_enemy_state_set_sprite_inv(uint16_t sprite_attribute, uint32_t enemy, uint32_t *p_offscreen_flag, uint32_t *p_slot_offset)
{
	uint32_t carry = 0;

	carry = 0u;
	if (io_read8(enemy + 0x2Bu) != 0u)
	{
		check_enemy_layer_and_face(sprite_attribute, enemy, carry, p_offscreen_flag, p_slot_offset);
		return;
	}
	io_write8(enemy + 0x2Au, 4u);
	clear_player_state_and_velocities(enemy);
}

/* Resolves the rider's collision with a platform or surface, updating animations and handling landing,
   bouncing, or state transitions based on the collision type. */
void resolve_rider_platform_collision(uint32_t tile_number, uint32_t rider, uint32_t *p_x_position, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0, recheck_y = 0, x_position = 0, y_position = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, left_caller = 0, y_position_2 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	*p_x_position = (*p_x_position & ~0xFF00u) | (r65 & 0xFF00u);
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations((uint16_t)*p_x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, &ignored_2, &ignored);
	if (io_read8(rider + 0x73u) == 0u)
	{
		if ((unk_104302 & 0x80u) != 0u)
			io_write8(rider + 0x2Bu, 1u);
		else if (io_read16(rider + 0xF4u) != 0u)
		{
			if ((int16_t)io_read16(rider + 0x50u) < 0 || io_read16(rider + 0x50u) < 0x61u)
				io_write8(rider + 0x2Bu, 1u);
			else if (io_read16(rider + 0x50u) < 0x70u)
				io_write8(rider + 0x72u, 1u);
			else if (io_read16(rider + 0x50u) >= 0x190u)
			{
				if (io_read16(rider + 0x50u) >= 0x1C0u)
					io_write8(rider + 0x2Bu, 0u);
				else
					io_write8(rider + 0x72u, 1u);
			}
		}
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_updated_x_position;
		y_position_2 = (uint16_t)r67;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u || (uint8_t)r76 == 5u)
		{
			reset_object_state_to_seven(rider);
			return;
		}
		io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
		io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		if (io_read8(rider + 0x13u) != 3u)
		{
			io_write8(rider + 0x13u, 3u);
			io_write8(rider + 0x16u, 0u);
		}
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x60u;
		if (io_read8(rider + 0x2Bu) != 0u)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		a4 = rider;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | io_read16(a4 + 0x76u);
		r79 = *p_y_distance;
		*p_updated_x_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, a4);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)r70;
	r82 = *p_updated_x_position;
	y_position_2 = (uint16_t)((tile_number & ~0xFF00u) | (r74 & 0xFF00u));
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, &ignored, &carry, &extend);
	if (carry && (uint8_t)*p_collision_tile == 3u)
	{
		*p_x_position = (*p_x_position & ~0xFF00u) | (r65 & 0xFF00u);
		recheck_y = (uint16_t)(r67 & 0xFFFFu);
		x_position = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		check_enemy_platform_landing((uint16_t)*p_x_position, recheck_y, x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = *p_updated_x_position;
	y_position_2 = (uint16_t)r67;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		reset_object_state_to_seven(rider);
		return;
	}
	io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
	check_horizontal_proximity_four_zones(rider, p_updated_x_position, &carry);
	if (carry)
	{
		check_ledge_and_set_state((uint8_t)*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
	d7 = (uint16_t)((uint32_t)(int8_t)r76 << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 20:
		reset_object_state_to_seven(rider);
		return;
	case 12:
		*p_x_position = (*p_x_position & ~0xFF00u) | (r65 & 0xFF00u);
		recheck_y = (uint16_t)(r67 & 0xFFFFu);
		x_position = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		check_enemy_platform_landing((uint16_t)*p_x_position, recheck_y, x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 16:
		reset_player_state_for_platform(rider);
		return;
	case 24:
		skip_rider_collision_step();
		return;
	case 0:
	case 28:
	case 36:
	case 44:
	case 48:
	case 52:
	case 56:
	case 60:
		reset_sprite_state_and_velocities(rider);
		return;
	case 32:
		set_player_state_38(rider);
		return;
	case 40:
		set_player_state_11(rider, *p_target_slot);
		return;
	case 4:
		check_enemy_layer_before_spawn(d7, rider, p_x_position, p_updated_x_position);
		return;
	case 8:
		spawn_enemy_with_layer_check(d7, rider, p_x_position, p_updated_x_position);
		return;
	}
}

/* Checks the enemy's layer flag and either clears its state or delegates to check_enemy_layer_and_face
   to set facing and sprite attribute. */
void check_enemy_layer_before_spawn(uint16_t layer_slot, uint32_t enemy, uint32_t *p_facing, uint32_t *p_sprite_attribute)
{
	uint32_t carry = 0;

	carry = 0u;
	if (io_read8(enemy + 0x2Bu) != 0u)
	{
		check_enemy_layer_and_face(layer_slot, enemy, carry, p_facing, p_sprite_attribute);
		return;
	}
	io_write8(enemy + 0x2Au, 3u);
	clear_player_state_and_velocities(enemy);
}

/* Inverse layer check to the previous function: clears the enemy's state when the layer flag is set,
   otherwise delegates to check_enemy_layer_and_face. */
void spawn_enemy_with_layer_check(uint16_t layer_slot, uint32_t enemy, uint32_t *p_facing, uint32_t *p_sprite_attribute)
{
	uint32_t carry = 0;

	carry = 0u;
	if (io_read8(enemy + 0x2Bu) != 0u)
	{
		io_write8(enemy + 0x2Au, 3u);
		clear_player_state_and_velocities(enemy);
		return;
	}
	check_enemy_layer_and_face(layer_slot, enemy, carry, p_facing, p_sprite_attribute);
}

/* Resolves the rider's ground landing based on a sub-state, updating map direction and dispatching to
   bounce, snap, or tile landing handlers accordingly. */
void resolve_state_landing(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
	switch ((uint32_t)(int8_t)io_read8(rider + 0x73u))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		check_sprite_bounce_ledge(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		snap_enemy_to_ground(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		check_object_tile_landing(x_position, y_position, tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Checks for a sprite collision, sets state seven if nothing or type five is hit, otherwise increments a
   counter and bounces the object off a ledge. */
void check_sprite_bounce_ledge(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t x_position_2 = 0;
	uint32_t y_position_2 = 0;

	*p_x_position_result = (*p_x_position_result & ~0xFFFFu) | (uint16_t)x_position;
	r82 = *p_x_position_result;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_x_position_result, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u || (uint8_t)r76 == 5u)
	{
		reset_object_state_to_seven(object);
		return;
	}
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
	io_write8(object + 0x13u, 7u);
	x_position_2 = (uint16_t)(r70 & 0xFFFFu);
	tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
	bounce_off_ledge(x_position_2, tile_number, object, p_collision_tile, p_y_distance, p_x_position_result, p_target_slot);
}

/* Detects a ledge ahead and bounces the object away by setting a new direction vector with high speed. */
void bounce_off_ledge(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_direction, uint32_t *p_collision_speed, uint32_t *p_result_vector, uint32_t *p_target_slot)
{
	uint32_t collision_direction = *p_collision_direction;
	uint32_t collision_speed = *p_collision_speed;
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, y_position = 0;

	io_write8(object + 0x16u, 0u);
	d6 = x_position;
	r82 = d6;
	y_position = (uint16_t)(tile_number + 0x28u);
	check_sprite_collision(tile_number, object, 0u, &collision_direction, &collision_speed, &d6, &y_position, p_target_slot, &carry, &extend);
	if (carry)
	{
		collision_direction = (collision_direction & ~0xFFu) | 8u;
		if (io_read8(object + 0x2Bu) != 0u)
			collision_direction = (collision_direction & ~0xFFu) | (uint8_t)(0u - collision_direction);
		collision_speed = (collision_speed & ~0xFFFFu) | 0x640u;
		r79 = collision_speed;
		d6 = set_object_direction_vector((uint8_t)collision_direction, (uint16_t)collision_speed, object);
	}
	else
	{
		collision_direction = (collision_direction & ~0xFFu) | 8u;
		if (io_read8(object + 0x2Bu) != 0u)
			collision_direction = (collision_direction & ~0xFFu) | (uint8_t)(0u - collision_direction);
		collision_speed = (collision_speed & ~0xFFFFu) | 0x540u;
		r79 = collision_speed;
		d6 = set_object_direction_vector((uint8_t)collision_direction, (uint16_t)collision_speed, object);
	}
	*p_collision_direction = collision_direction;
	*p_collision_speed = collision_speed;
	*p_result_vector = d6;
}

/* Clamps the enemy's vertical position, checks the ground tile beneath it, then checks for a sprite
   collision to snap it onto a surface and land it, or sets state 32. */
void snap_enemy_to_ground(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_screen_y, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_distance = *p_y_distance;
	uint32_t screen_y = *p_screen_y;
	uint32_t carry = 0, extend = 0;
	uint16_t x_position_2 = 0;
	uint32_t y_position_2 = 0;
	uint16_t stack = 0;

	clamp_object_y_position(enemy);
	if ((int16_t)io_read16(enemy + 0x7Cu) < 0)
	{
		x_position_2 = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		check_enemy_ground_collision(x_position_2, tile_number, enemy, &collision_tile, &y_distance, &screen_y, p_target_slot);
		if (unk_104300 != 4u || (int16_t)io_read16(enemy + 0x54u) >= 0x10)
		{
			screen_y = (uint16_t)x_position;
			r82 = screen_y;
			y_position_2 = y_position;
			check_sprite_collision(tile_number, enemy, 0u, &collision_tile, &y_distance, &screen_y, &y_position_2, p_target_slot, &carry, &extend);
			r76 = collision_tile;
			if (carry && (uint8_t)r76 != 5u)
			{
				if ((uint8_t)r76 == 6u || (uint8_t)r76 == 3u)
				{
					stack = (y_distance & ~0xFFu) | (r79 & 0xFFu);
					screen_y = (uint16_t)x_position;
					r82 = screen_y;
					y_position_2 = (uint16_t)(y_position - 8u);
					check_sprite_collision(tile_number, enemy, 0u, &collision_tile, &y_distance, &screen_y, &y_position_2, p_target_slot, &carry, &extend);
					r76 = collision_tile;
					if (carry == 0u || ((uint8_t)r76 != 6u && (uint8_t)r76 != 3u))
					{
						y_distance = (y_distance & ~0xFFFFu) | stack;
						r79 = y_distance;
						io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
						clear_object_velocities(enemy);
						io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
						io_write8(enemy + 0x102u, io_read8(enemy + 0x102u) | 0x40u);
					}
					else
					{
						y_distance = (y_distance & ~0xFFFFu) | stack;
						r79 = y_distance;
					}
				}
				else
				{
					io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
					clear_object_velocities(enemy);
					io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
					io_write8(enemy + 0x102u, io_read8(enemy + 0x102u) | 0x40u);
				}
			}
		}
		else
			set_player_state_32(enemy);
	}
	else if (io_read16(enemy + 0x7Cu) == 0u)
	{
		io_write8(enemy + 0x16u, io_read8(enemy + 0x16u) & ~4u);
		x_position_2 = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		check_enemy_ground_collision(x_position_2, tile_number, enemy, &collision_tile, &y_distance, &screen_y, p_target_slot);
		if (unk_104300 != 4u || (int16_t)io_read16(enemy + 0x54u) >= 0x10)
		{
			screen_y = (uint16_t)x_position;
			r82 = screen_y;
			y_position_2 = y_position;
			check_sprite_collision(tile_number, enemy, 0u, &collision_tile, &y_distance, &screen_y, &y_position_2, p_target_slot, &carry, &extend);
			r76 = collision_tile;
			if (carry && (uint8_t)r76 != 5u)
			{
				if ((uint8_t)r76 == 6u || (uint8_t)r76 == 3u)
				{
					stack = (y_distance & ~0xFFu) | (r79 & 0xFFu);
					screen_y = (uint16_t)x_position;
					r82 = screen_y;
					y_position_2 = (uint16_t)(y_position - 8u);
					check_sprite_collision(tile_number, enemy, 0u, &collision_tile, &y_distance, &screen_y, &y_position_2, p_target_slot, &carry, &extend);
					r76 = collision_tile;
					if (carry == 0u || ((uint8_t)r76 != 6u && (uint8_t)r76 != 3u))
					{
						y_distance = (y_distance & ~0xFFFFu) | stack;
						r79 = y_distance;
						io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
						clear_object_velocities(enemy);
						io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
						io_write8(enemy + 0x102u, io_read8(enemy + 0x102u) | 0x40u);
					}
					else
					{
						y_distance = (y_distance & ~0xFFFFu) | stack;
						r79 = y_distance;
					}
				}
				else
				{
					io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
					clear_object_velocities(enemy);
					io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
					io_write8(enemy + 0x102u, io_read8(enemy + 0x102u) | 0x40u);
				}
			}
		}
		else
			set_player_state_32(enemy);
	}
	*p_collision_tile = collision_tile;
	*p_y_distance = y_distance;
	*p_screen_y = (*p_screen_y & 0xFFFF0000u) | (screen_y & 0xFFFFu);
}

/* Sets up the player's facing direction, clears animation and flag bits, sets the state to 32, and
   clears velocities. */
void set_player_state_32(uint32_t player)
{
	uint8_t d7 = 0;

	io_write16(player + 0x54u, 0x10u);
	io_write8(player + 2u, io_read8(player + 2u) | 0x20u);
	io_write8(player + 0x60u, io_read8(player + 0x60u) & 0x3Fu);
	io_write8(player + 0x61u, io_read8(player + 0x61u) & ~0xFu);
	d7 = io_read8(player + 0x26u);
	if (io_read8(player + 0x2Bu) != 0u)
		d7 = (uint8_t)(0u - d7);
	io_write8(player + 0x6Fu, (d7 & ~0xFu) | 1u);
	io_write8(player + 0x2Au, 0x20u);
	clear_player_state_and_velocities(player);
}

/* Checks for a tile collision under the object and sets its state to match the surface type hit. */
void check_object_tile_landing(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint8_t sr_system, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t result_x_position = 0, y_position_2 = 0;

	result_x_position = (uint16_t)x_position;
	r82 = result_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, sr_system, p_collision_tile, p_y_distance, &result_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
		reset_object_state_to_seven(object);
	else
	{
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		switch ((uint32_t)(int8_t)r76)
		{
		case 5:
			reset_object_state_to_seven(object);
			break;
		case 8:
			set_player_state_38(object);
			break;
		case 10:
			set_player_state_11(object, *p_target_slot);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 6:
		case 7:
		case 9:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_player_state_14(object);
			break;
		case 4:
			set_player_state_15(object);
			break;
		}
	}
	*p_result_x_position = (*p_result_x_position & 0xFFFF0000u) | (result_x_position & 0xFFFFu);
}

/* Sets the player's state to 14 and clears its state counter and velocities. */
void set_player_state_14(uint32_t player)
{
	io_write8(player + 0x2Au, 0xEu);
	clear_player_state_and_velocities(player);
}

/* Sets the player's state to 15 and clears its state counter and velocities. */
void set_player_state_15(uint32_t player)
{
	io_write8(player + 0x2Au, 0xFu);
	clear_player_state_and_velocities(player);
}

/* Unused: Subtracts an amount from the object's word at offset 0x54. */
void unreached_01f4b8(uint16_t amount, uint32_t object)
{
	mem_write16(object + 0x54u, mem_read16(object + 0x54u) - amount);
}

/* Checks the rider's map direction and collision type, then dispatches to tile landing, surface bounce,
   or drift snap. */
void rider_ground_surface_check(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
	switch ((uint32_t)(int8_t)io_read8(rider + 0x73u))
	{
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		check_object_tile_landing(x_position, y_position, tile_number, rider, 0u, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
		return;
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		bounce_object_off_surface(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
		return;
	case 1:
		snap_enemy_drift_to_ground(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
		return;
	}
}

/* Bounces the object away from the surface it collided with, setting a new direction vector and
   velocity. */
void bounce_object_off_surface(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_x_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_distance = *p_y_distance;
	uint32_t result_x_position = *p_result_x_position;
	uint32_t carry = 0, extend = 0;
	uint32_t y_position_2 = 0;

	result_x_position = (result_x_position & ~0xFFFFu) | (uint16_t)x_position;
	r82 = result_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, &collision_tile, &y_distance, &result_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = collision_tile;
	if (carry == 0u || (uint8_t)r76 == 5u)
		reset_object_state_to_seven(object);
	else
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(object + 0x13u, 0xFu);
		io_write8(object + 0x16u, 0u);
		collision_tile = (collision_tile & ~0xFFu) | 8u;
		if (io_read8(object + 0x2Bu) != 0u)
			collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
		y_distance = (y_distance & ~0xFFFFu) | 0x640u;
		r79 = y_distance;
		result_x_position = set_object_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object);
	}
	*p_collision_tile = collision_tile;
	*p_y_distance = y_distance;
	*p_result_x_position = result_x_position;
}

/* Applies the object's drift, then snaps the enemy to the ground beneath it and updates the screen Y. */
void snap_enemy_drift_to_ground(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_screen_y, uint32_t *p_target_slot)
{
	uint32_t screen_y = *p_screen_y;
	uint16_t y_position = 0;

	update_object_drift(object);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	snap_enemy_to_ground(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &screen_y, p_target_slot);
	*p_screen_y = (*p_screen_y & 0xFFFF0000u) | (screen_y & 0xFFFFu);
}

/* Adds a velocity to the object's position each frame, choosing between two speed pairs based on a
   facing or state flag. */
void update_object_drift(uint32_t object)
{
	if ((io_read8(object + 0x102u) & 0x40u) != 0u)
		return;
	if ((io_read8(object + 3u) & 0x20u) == 0u)
	{
		io_write16(object + 0x108u, io_read16(object + 0x108u) + unk_104112);
		io_write16(object + 0x10Cu, io_read16(object + 0x10Cu) + (0u - unk_104110));
		return;
	}
	io_write16(object + 0x108u, io_read16(object + 0x108u) + unk_104116);
	io_write16(object + 0x10Cu, io_read16(object + 0x10Cu) + (0u - unk_104114));
}

/* Checks the rider's map direction, then bounces from a wall, checks tile landing, or checks vertical
   landing based on the surface type. */
void rider_map_bounce_check(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		check_object_tile_landing(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		bounce_object_from_wall(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		check_enemy_vertical_landing(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Bounces the object from a wall collision, choosing the bounce direction and speed based on the
   object's facing and a game state flag. */
void bounce_object_from_wall(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_x_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_distance = *p_y_distance;
	uint32_t result_x_position = *p_result_x_position;
	uint32_t carry = 0, extend = 0;
	uint32_t y_position_2 = 0;

	result_x_position = (result_x_position & ~0xFFFFu) | (uint16_t)x_position;
	r82 = result_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, &collision_tile, &y_distance, &result_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = collision_tile;
	if (carry == 0u || (uint8_t)r76 == 5u)
		reset_object_state_to_seven(object);
	else
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(object + 0x13u, 8u);
		io_write8(object + 0x16u, 0u);
		if (unk_104300 != 5u || unk_105856 == 0u)
		{
			collision_tile = (collision_tile & ~0xFFu) | 0xCu;
			if (io_read8(object + 0x2Bu) != 0u)
				collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
			y_distance = (y_distance & ~0xFFFFu) | 0x380u;
			r79 = y_distance;
			result_x_position = set_object_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object);
		}
		else
		{
			collision_tile = (collision_tile & ~0xFFu) | 0x10u;
			if (io_read8(object + 0x2Bu) != 0u)
				collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
			y_distance = (y_distance & ~0xFFFFu) | 0x640u;
			r79 = y_distance;
			result_x_position = set_object_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object);
		}
	}
	*p_collision_tile = collision_tile;
	*p_y_distance = y_distance;
	*p_result_x_position = result_x_position;
}

/* Clamps the enemy's vertical position, checks the ground below and the sprite at its position, and
   lands it by clearing velocities and advancing its state when no obstacle is found. */
void check_enemy_vertical_landing(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_target, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_distance = *p_y_distance;
	uint32_t y_target = *p_y_target;
	uint32_t carry = 0, extend = 0;
	uint16_t x_position_2 = 0;
	uint32_t y_position_2 = 0;
	uint16_t stack = 0;

	clamp_object_y_position(enemy);
	if ((int16_t)io_read16(enemy + 0x7Cu) < 0)
	{
		x_position_2 = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		check_enemy_ground_collision(x_position_2, tile_number, enemy, &collision_tile, &y_distance, &y_target, p_target_slot);
		if (unk_104300 != 4u || (int16_t)io_read16(enemy + 0x54u) >= 0x10)
		{
			y_target = (uint16_t)x_position;
			r82 = y_target;
			y_position_2 = y_position;
			check_sprite_collision(tile_number, enemy, 0u, &collision_tile, &y_distance, &y_target, &y_position_2, p_target_slot, &carry, &extend);
			r76 = collision_tile;
			if (carry && (uint8_t)r76 != 5u)
			{
				if ((uint8_t)r76 == 6u || (uint8_t)r76 == 3u)
				{
					stack = (y_distance & ~0xFFu) | (r79 & 0xFFu);
					y_target = (uint16_t)x_position;
					r82 = y_target;
					y_position_2 = (uint16_t)(y_position - 8u);
					check_sprite_collision(tile_number, enemy, 0u, &collision_tile, &y_distance, &y_target, &y_position_2, p_target_slot, &carry, &extend);
					r76 = collision_tile;
					if (carry == 0u || ((uint8_t)r76 != 6u && (uint8_t)r76 != 3u))
					{
						y_distance = (y_distance & ~0xFFFFu) | stack;
						r79 = y_distance;
						io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
						clear_object_velocities(enemy);
						io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
					}
					else
					{
						y_distance = (y_distance & ~0xFFFFu) | stack;
						r79 = y_distance;
					}
				}
				else
				{
					io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
					clear_object_velocities(enemy);
					io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
				}
			}
		}
		else
			set_player_state_32(enemy);
	}
	else if (io_read16(enemy + 0x7Cu) == 0u)
	{
		io_write8(enemy + 0x16u, io_read8(enemy + 0x16u) & ~4u);
		x_position_2 = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		check_enemy_ground_collision(x_position_2, tile_number, enemy, &collision_tile, &y_distance, &y_target, p_target_slot);
		if (unk_104300 != 4u || (int16_t)io_read16(enemy + 0x54u) >= 0x10)
		{
			y_target = (uint16_t)x_position;
			r82 = y_target;
			y_position_2 = y_position;
			check_sprite_collision(tile_number, enemy, 0u, &collision_tile, &y_distance, &y_target, &y_position_2, p_target_slot, &carry, &extend);
			r76 = collision_tile;
			if (carry && (uint8_t)r76 != 5u)
			{
				if ((uint8_t)r76 == 6u || (uint8_t)r76 == 3u)
				{
					stack = (y_distance & ~0xFFu) | (r79 & 0xFFu);
					y_target = (uint16_t)x_position;
					r82 = y_target;
					y_position_2 = (uint16_t)(y_position - 8u);
					check_sprite_collision(tile_number, enemy, 0u, &collision_tile, &y_distance, &y_target, &y_position_2, p_target_slot, &carry, &extend);
					r76 = collision_tile;
					if (carry == 0u || ((uint8_t)r76 != 6u && (uint8_t)r76 != 3u))
					{
						y_distance = (y_distance & ~0xFFFFu) | stack;
						r79 = y_distance;
						io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
						clear_object_velocities(enemy);
						io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
					}
					else
					{
						y_distance = (y_distance & ~0xFFFFu) | stack;
						r79 = y_distance;
					}
				}
				else
				{
					io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
					clear_object_velocities(enemy);
					io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
				}
			}
		}
		else
			set_player_state_32(enemy);
	}
	*p_collision_tile = collision_tile;
	*p_y_distance = y_distance;
	*p_y_target = (*p_y_target & 0xFFFF0000u) | (y_target & 0xFFFFu);
}

/* Checks the rider's map direction, then stops on ground, launches upward, or checks tile landing based
   on the surface type. */
void rider_map_stop_or_launch(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_screen_y, uint32_t *p_target_slot)
{
	uint32_t screen_y = *p_screen_y;
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &screen_y, p_target_slot);
		switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
		{
		case 2:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
			y_position = (uint16_t)(r67 & 0xFFFFu);
			check_object_tile_landing(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &screen_y, p_target_slot);
			break;
		case 0:
			launch_object_upward(object);
			break;
		case 1:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
			y_position = (uint16_t)(r67 & 0xFFFFu);
			check_object_ground_stop(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &screen_y, p_target_slot);
			break;
		}
	}
	*p_screen_y = (*p_screen_y & 0xFFFF0000u) | (screen_y & 0xFFFFu);
}

/* Launches the object upward by setting its state, clearing velocities, and giving it a negative
   vertical speed. */
void launch_object_upward(uint32_t object)
{
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x13u, 9u);
	io_write8(object + 0x16u, 0u);
	clear_object_velocities(object);
	io_write16(object + 0x7Eu, 0xFFC0u);
}

/* Checks for ground below the object and stops it by clearing velocities and advancing its animation
   counter. */
void check_object_ground_stop(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t result_x_position = 0, y_position_2 = 0;

	clamp_object_y_position(object);
	result_x_position = (uint16_t)x_position;
	r82 = result_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &result_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry && (uint8_t)r76 != 5u)
	{
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		clear_object_velocities(object);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	}
	*p_result_x_position = (*p_result_x_position & 0xFFFF0000u) | (result_x_position & 0xFFFFu);
}

/* Dispatches the rider's collision state to head bump, body bump, overhead obstacle, ceiling hit,
   vertical launch, fall, or map-sprite collision handling. */
void rider_collision_state_dispatch(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	switch ((uint32_t)(int8_t)io_read8(rider + 0x73u))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		rider_check_head_bump(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
		return;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		rider_check_body_bump(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
		return;
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		rider_check_overhead_obstacle(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
		return;
	case 3:
		*p_x_position_out = update_object_frame_direction(*p_x_position_out, rider);
		return;
	case 4:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		check_object_ceiling_hit(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
		return;
	case 5:
		launch_object_vertical(rider, p_y_distance, p_x_position_out);
		return;
	case 6:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_vertical_fall(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
		return;
	case 7:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_sprite_collision(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
		return;
	}
}

/* Checks for a sprite collision above the rider and either sets state seven or advances the rider's
   state and resets its animation. */
void rider_check_head_bump(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_screen_y, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, screen_y = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	screen_y = (uint16_t)x_position;
	r82 = screen_y;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &screen_y, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u || (uint8_t)r76 == 5u)
		reset_object_state_to_seven(object);
	else
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(object + 0x13u, 0xAu);
		io_write8(object + 0x16u, 0u);
		io_write8(object + 6u, 0x10u);
		io_write8(object + 0x86u, 0x10u);
		io_write8(object + 0x106u, 0x10u);
	}
	*p_screen_y = (*p_screen_y & 0xFFFF0000u) | (screen_y & 0xFFFFu);
}

/* Checks for a sprite collision on the rider's body and either kills it or deflects it upward with a new
   direction vector. */
void rider_check_body_bump(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, object_2 = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, &ignored);
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)x_position;
	r82 = *p_updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u || (uint8_t)r76 == 5u)
	{
		io_write8(object + 0x102u, io_read8(object + 0x102u) | 0x40u);
		io_write8(object + 0x2Au, 7u);
		clear_player_state_and_velocities(object);
		return;
	}
	io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
	if ((io_read8(object + 0x16u) & 4u) == 0u)
	{
		return;
	}
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
	*p_collision_tile &= ~0xFFu;
	clear_object_velocities(object);
	*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x480u;
	r79 = *p_y_distance;
	object_2 = object;
	*p_updated_x_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, object_2);
}

/* Checks for a sprite collision overhead at two heights and advances the rider's state with upward
   velocity when blocked. */
void rider_check_overhead_obstacle(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_screen_y, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, screen_y = 0, y_position_2 = 0;

	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	screen_y = (uint16_t)x_position;
	r82 = screen_y;
	y_position_2 = 0x38u;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &screen_y, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u || (uint8_t)r76 == 3u)
	{
		screen_y = (uint16_t)x_position;
		r82 = screen_y;
		y_position_2 = 0x18u;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &screen_y, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry && (uint8_t)r76 != 3u)
		{
			io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
			io_write16(object + 0x7Eu, 0xFFC0u);
		}
	}
	else
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x7Eu, 0xFFC0u);
	}
	*p_screen_y = (*p_screen_y & 0xFFFF0000u) | (screen_y & 0xFFFFu);
}

/* Counts down the object's frame counter and, when its direction is negative, advances the frame and
   clears a facing bit. */
uint32_t update_object_frame_direction(uint32_t count, uint32_t object)
{
	count = update_sprite_frame_counter(count, object);
	if ((int8_t)io_read8(object + 0x7Cu) < 0)
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
	}
	return count;
}

/* Checks for a ceiling collision above the object, stopping it and clearing a movement flag when hit. */
void check_object_ceiling_hit(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t result_x_position = 0, y_position = 0;

	result_x_position = (uint16_t)x_position;
	r82 = result_x_position;
	y_position = 0x18u;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &result_x_position, &y_position, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry)
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		clear_object_velocities(object);
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
	}
	*p_result_x_position = (*p_result_x_position & 0xFFFF0000u) | (result_x_position & 0xFFFFu);
}

/* Launches the object upward by setting its speed and direction vector when a flag is set, clearing that
   flag and incrementing a counter. */
void launch_object_vertical(uint32_t object, uint32_t *p_speed, uint32_t *p_direction_vector)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t direction = 0;

	if ((io_read8(object + 0x16u) & 4u) == 0u)
		return;
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
	direction = 0u;
	speed = 0x4C0u;
	r79 = 0x4C0u;
	*p_direction_vector = set_object_direction_vector(direction, speed, object);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Clamps the rider's vertical position, updates the sprite animation frame when above ground, otherwise
   checks for map and sprite collisions and handles landing or falling through. */
void update_rider_vertical_fall(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	clamp_object_y_position(object);
	if ((int8_t)io_read8(object + 0x7Cu) >= 0)
		updated_x_position = update_sprite_frame_counter(updated_x_position, object);
	else
	{
		update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
		io_write8(object + 6u, 8u);
		io_write8(object + 0x86u, 8u);
		io_write8(object + 0x106u, 8u);
		updated_x_position = (uint16_t)x_position;
		r82 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry && (uint8_t)r76 != 5u)
		{
			io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
			clear_object_velocities(object);
			io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
			io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
			io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks map and sprite collisions for the rider, sets state seven when no collision, and applies a
   state transition based on the collision tile type when the rider is in a special collision mode. */
void update_rider_map_sprite_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = (uint16_t)x_position;
	r82 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
		reset_object_state_to_seven(object);
	else if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		switch ((uint32_t)(int8_t)r76)
		{
		case 5:
			reset_object_state_to_seven(object);
			break;
		case 3:
			set_player_state_five(object);
			break;
		case 1:
			set_player_state_from_flag_high(object);
			break;
		case 2:
			set_player_state_from_flag_low(object);
			break;
		case 4:
			reset_player_state_for_platform(object);
			break;
		case 6:
			skip_rider_collision_step();
			break;
		case 0:
		case 7:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			reset_sprite_state_and_velocities(object);
			break;
		case 8:
			set_player_state_38(object);
			break;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks for state twenty on the rider, then dispatches to the handler for its current state (walk,
   fall, drift, ceiling, launch). */
void dispatch_rider_state_update(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_output_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	switch ((uint32_t)(int8_t)io_read8(rider + 0x73u))
	{
	case 6:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_vertical_fall(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_output_slot);
		return;
	case 7:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_sprite_collision(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_output_slot);
		return;
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_walk_on_collision(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_output_slot);
		return;
	case 1:
		rider_drift_body_bump(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_output_slot);
		return;
	case 2:
		rider_drift_overhead_check(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_output_slot);
		return;
	case 3:
		*p_target_slot = update_object_drift_and_direction(*p_target_slot, rider);
		return;
	case 4:
		check_object_ceiling_drift(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_output_slot);
		return;
	case 5:
		update_enemy_drift_and_launch(rider, p_y_distance, p_target_slot);
		return;
	}
}

/* Checks map and sprite collisions for the rider, sets state seven when no collision or the tile is type
   five, otherwise advances the counter, moves the rider, and sets the walk animation. */
void update_rider_walk_on_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = (uint16_t)x_position;
	r82 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u || (uint8_t)r76 == 5u)
		reset_object_state_to_seven(object);
	else
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(object + 0x13u, 0x10u);
		io_write8(object + 0x16u, 0u);
		io_write8(object + 6u, 0x10u);
		io_write8(object + 0x86u, 0x10u);
		io_write8(object + 0x106u, 0x10u);
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Applies the rider's drift then checks for a body collision at the updated position. */
void rider_drift_body_bump(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	update_object_drift(rider);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	rider_check_body_bump(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
}

/* Applies the rider's drift then checks for an overhead obstacle, updating the low word of the output
   position. */
void rider_drift_overhead_check(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	uint32_t d6 = 0;

	update_object_drift(rider);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	rider_check_overhead_obstacle(x_position, tile_number, rider, p_collision_tile, p_y_distance, &d6, p_target_slot);
	*p_x_position_out = (*p_x_position_out & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Applies drift to the object's position and then updates its frame direction. */
uint32_t update_object_drift_and_direction(uint32_t count, uint32_t object)
{
	update_object_drift(object);
	return update_object_frame_direction(count, object);
}

/* Applies the object's drift movement and then checks for a ceiling collision above it, returning the
   collision tile and distance. */
void check_object_ceiling_drift(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t d6 = 0;

	update_object_drift(object);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	check_object_ceiling_hit(x_position, tile_number, object, p_collision_tile, p_y_distance, &d6, p_target_slot);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Updates the enemy's drift position and then launches it vertically if the launch flag is set, carrying
   back the speed and direction. */
void update_enemy_drift_and_launch(uint32_t enemy, uint32_t *p_speed, uint32_t *p_direction_vector)
{
	uint32_t speed = *p_speed;

	update_object_drift(enemy);
	launch_object_vertical(enemy, &speed, p_direction_vector);
	*p_speed = (*p_speed & 0xFFFF0000u) | (speed & 0xFFFFu);
}

/* Dispatches the rider's movement state to run-on-collision, dismount landing, fall and landing, or
   platform landing. */
void rider_movement_state_dispatch(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0, y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	d7 = (uint16_t)(int8_t)io_read8(rider + 0x73u);
	carry = (d7 >> 14) & 1u;
	extend = carry;
	switch ((uint32_t)(int16_t)((uint32_t)d7 << 2))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_run_on_collision(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
		return;
	case 4:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		check_rider_dismount_landing(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
		return;
	case 8:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		check_rider_fall_and_landing(x_position, y_position, tile_number, rider, extend, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
		return;
	case 12:
		check_rider_surface_landing(x_position, tile_number, rider, 0u, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
		return;
	}
}

/* Checks map and sprite collisions for the rider, sets state seven when no collision or the tile is type
   five, otherwise advances the counter, moves the rider, and sets the run animation. */
void update_rider_run_on_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = (uint16_t)x_position;
	r82 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u || (uint8_t)r76 == 5u)
		reset_object_state_to_seven(object);
	else
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(object + 0x13u, 0xBu);
		io_write8(object + 0x16u, 0u);
		io_write8(object + 6u, 0x10u);
		io_write8(object + 0x86u, 0x10u);
		io_write8(object + 0x106u, 0x10u);
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks for a sprite collision at the rider's position and, on a hit, clears its state and begins a
   dismount animation. */
void check_rider_dismount_landing(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_carry_out)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0;
	uint32_t ignored = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, &ignored);
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)x_position;
	r82 = *p_updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_carry_out, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u || (uint8_t)r76 == 5u)
	{
		reset_object_state_to_seven(rider);
		return;
	}
	io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
	if ((io_read8(rider + 0x16u) & 4u) == 0u)
	{
		return;
	}
	io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
	io_write8(rider + 0x16u, io_read8(rider + 0x16u) & ~4u);
	io_write8(rider + 0x96u, io_read8(rider + 0x96u) & ~4u);
	d7 = io_read16(rider + 0x54u);
	carry = d7 < 0x10u;
	extend = carry;
	io_write8(rider + 0x74u, m68k_shift(M68K_ROR, (uint16_t)(d7 - 0x10u), 4u, extend, 16));
	*p_collision_tile &= ~0xFFu;
	*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x480u;
	r79 = *p_y_distance;
	*p_updated_x_position = set_object_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, rider);
}

/* Clamps the rider's vertical position and checks for a sprite or map collision, clearing velocities and
   starting a fall when one is found. */
void check_rider_fall_and_landing(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t extend, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_carry_out)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	clamp_object_y_position(rider);
	if ((int8_t)io_read8(rider + 0x7Cu) >= 0)
		update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, p_carry_out);
	else if (io_read8(rider + 0x74u) <= (uint8_t)m68k_shift(M68K_ROR, io_read16(rider + 0x54u), 4u, extend, 16))
		updated_x_position = update_sprite_frame_counter(updated_x_position, rider);
	else
	{
		update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
		updated_x_position = (uint16_t)x_position;
		r82 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_carry_out, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry && (uint8_t)r76 != 5u)
		{
			io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
			clear_object_velocities(rider);
			io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
			io_write8(rider + 6u, 0x20u);
			io_write8(rider + 0x86u, 0x20u);
			io_write8(rider + 0x106u, 0x20u);
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks for a tile landing under the rider and sets its state to match the surface type hit. */
void check_rider_surface_landing(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint8_t sr_system, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t d6 = 0, ignored = 0, ignored_2 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	check_object_tile_landing(x_position, y_position, tile_number, rider, sr_system, p_collision_tile, p_y_distance, &d6, p_target_slot);
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Checks whether the rider is hit while mounted, clearing the rider's state and velocities or beginning
   a dismount animation. */
void check_rider_mounted_hit(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0;
	uint32_t ignored = 0, left_caller = 0, object = 0, y_position = 0;

	d1 = 0x20u;
	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
	{
		r67 = d1;
		return;
	}
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	update_rider_map_animations(x_position, d1, tile_number, rider, p_collision_tile, p_speed, p_updated_x_position, &ignored, p_target_slot);
	if (io_read8(rider + 0x73u) != 0u)
	{
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_updated_x_position;
		y_position = d1;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_speed, p_updated_x_position, &y_position, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u)
		{
			r67 = d1;
			return;
		}
		io_write8(rider + 0x2Au, 0x10u);
		r67 = d1;
		clear_player_state_and_velocities(rider);
		return;
	}
	io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
	io_write8(rider + 0x13u, 0x1Bu);
	io_write8(rider + 0x16u, 0u);
	*p_collision_tile &= ~0xFFu;
	io_write16(rider + 0x7Au, 0u);
	io_write16(rider + 0x7Eu, 0u);
	io_write8(rider + 0x2Bu, 0u);
	io_write8(rider + 0x27u, *p_collision_tile);
	*p_speed = 0x140u;
	r79 = *p_speed;
	object = rider;
	r67 = d1;
	*p_updated_x_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_speed, object);
}
