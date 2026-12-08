/**
 *    Name:        game_10.c
 *    Description: the game's functions, part 10 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Handles the rider dismounting: checks map and sprite collisions, and when a platform is found sets the
   rider to state 6 and clears its velocities. */
void rider_dismount_on_platform(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_sprite_direction, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint8_t d7 = 0;
	uint16_t d1 = 0;
	uint32_t ignored = 0, left_caller = 0, object = 0, y_position = 0;

	d1 = 0xFF90u;
	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
	{
		r67 = d1;
		return;
	}
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	update_rider_map_animations(x_position, d1, tile_number, rider, p_collision_tile, p_y_distance, p_sprite_direction, &ignored, p_target_slot);
	if (io_read8(rider + 0x73u) != 0u)
	{
		*p_sprite_direction = (*p_sprite_direction & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_sprite_direction;
		y_position = d1;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_sprite_direction, &y_position, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u)
		{
			r67 = d1;
			return;
		}
		d7 = 1u;
		if (io_read16(rider + 0x50u) < 0x100u)
			d7 = 0u;
		io_write8(rider + 0x2Bu, d7);
		io_write8(rider + 0x2Au, 6u);
		r67 = d1;
		clear_player_state_and_velocities(rider);
		return;
	}
	io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
	io_write8(rider + 0x13u, 0x1Cu);
	io_write8(rider + 0x16u, 0u);
	*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x80u;
	io_write16(rider + 0x7Au, 0u);
	io_write16(rider + 0x7Eu, 0u);
	io_write8(rider + 0x2Bu, 0u);
	io_write8(rider + 0x27u, *p_collision_tile);
	*p_y_distance = 0x140u;
	r79 = *p_y_distance;
	object = rider;
	r67 = d1;
	*p_sprite_direction = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, object);
}

/* Updates the rider's map animation flags then dispatches to land-object-state-seven or
   rider-collision-with-offset based on the collision state. */
void rider_map_animations_update(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	uint32_t x_position_out = *p_x_position_out;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
		switch ((uint32_t)(int8_t)io_read8(rider + 0x73u))
		{
		case 0:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
			y_position = (uint16_t)(r67 & 0xFFFFu);
			land_object_state_seven(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &x_position_out, p_target_slot);
			break;
		case 1:
			rider_collision_with_offset(x_position, tile_number, rider, p_collision_tile, p_y_distance, &x_position_out, p_target_slot);
			break;
		}
	}
	*p_x_position_out = (*p_x_position_out & 0xFFFF0000u) | (x_position_out & 0xFFFFu);
}

/* Clears the object's velocities, checks for a sprite collision at its position, and either sets state
   seven or applies the offset and advances the object. */
void land_object_state_seven(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_tile_result, uint32_t *p_y_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	uint32_t tile_result = *p_tile_result;
	uint32_t carry = 0, extend = 0;
	uint32_t x_position_out = 0, y_position_2 = 0;

	clear_object_velocities(object);
	x_position_out = (uint16_t)x_position;
	r82 = x_position_out;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, &tile_result, p_y_distance, &x_position_out, &y_position_2, p_target_slot, &carry, &extend);
	r76 = tile_result;
	if (carry == 0u || (uint8_t)r76 == 5u)
		reset_object_state_to_seven(object);
	else
	{
		tile_result = (tile_result & ~0xFFu) | (r76 & 0xFFu);
		apply_offset_to_position((uint8_t)tile_result, object, *p_target_slot);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(object + 0x13u, 0xCu);
		io_write8(object + 0x16u, 0u);
	}
	*p_tile_result = tile_result;
	*p_x_position_out = (*p_x_position_out & 0xFFFF0000u) | (x_position_out & 0xFFFFu);
}

/* Checks for a sprite collision with a positional offset on the rider, and when the collision flag is
   set resolves the collision and updates the object's state. */
void rider_collision_with_offset(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_sprite_direction, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t d6 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	check_collision_apply_offset(x_position, y_position, tile_number, rider, 0u, p_collision_tile, p_y_distance, &d6, p_target_slot);
	if ((io_read8(rider + 0x16u) & 4u) != 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		resolve_object_collision_and_state(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &d6, p_target_slot);
	}
	*p_sprite_direction = (*p_sprite_direction & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Checks for a sprite collision on the object, and when one is found adjusts its vertical position and
   sets its state according to the collision direction. */
void resolve_object_collision_and_state(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t x_position_2 = 0;
	uint32_t d6 = 0, y_position_2 = 0;

	d6 = (uint16_t)x_position;
	r82 = d6;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &d6, &y_position_2, p_target_slot, &carry, &extend);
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
		case 3:
			x_position_2 = (uint16_t)(r70 & 0xFFFFu);
			tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
			check_enemy_platform_landing(x_position, y_position, x_position_2, tile_number, object, p_collision_tile, p_y_distance, &d6, p_target_slot);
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
		case 10:
			set_player_state_11(object, *p_target_slot);
			break;
		}
	}
	*p_updated_x = (*p_updated_x & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Unless the rider transitions to state 32, updates its map animations and then handles landing or
   secondary collision based on the rider's state. */
void rider_landing_animations(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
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
		update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, &ignored, p_target_slot);
		switch ((uint32_t)(int8_t)io_read8(rider + 0x73u))
		{
		case 0:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
			y_position = (uint16_t)(r67 & 0xFFFFu);
			land_object_state_d(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
			break;
		case 1:
			rider_secondary_collision(x_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
			break;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Clears the object's velocities, checks for a sprite collision, and either sets state seven or advances
   the timer and sets state thirteen on the object. */
void land_object_state_d(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_tile_result, uint32_t *p_y_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t x_position_out = 0, y_position_2 = 0;

	clear_object_velocities(object);
	x_position_out = (uint16_t)x_position;
	r82 = x_position_out;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_tile_result, p_y_distance, &x_position_out, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_tile_result;
	if (carry == 0u || (uint8_t)r76 == 5u)
		reset_object_state_to_seven(object);
	else
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(object + 0x13u, 0xDu);
		io_write8(object + 0x16u, 0u);
	}
	*p_x_position_out = (*p_x_position_out & 0xFFFF0000u) | (x_position_out & 0xFFFFu);
}

/* Resolves a sprite collision on the rider when the secondary collision flag is set, updating the
   object's state accordingly. */
void rider_secondary_collision(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_sprite_direction, uint32_t *p_target_slot)
{
	uint16_t sprite_direction = (uint16_t)*p_sprite_direction;
	uint16_t y_position = 0;
	uint32_t d6 = 0;

	if ((io_read8(rider + 0x116u) & 4u) == 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	resolve_object_collision_and_state(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &d6, p_target_slot);
	*p_sprite_direction = (*p_sprite_direction & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Handles the rider's dismount sequence by checking platform landing, updating facing direction,
   resetting state, or clamping position based on the rider's sub-state. */
void rider_dismount_handler(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	switch ((uint32_t)(int8_t)io_read8(rider + 0x73u))
	{
	case 3:
		check_rider_surface_landing(x_position, tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 0:
		rider_dismount_direction(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		rider_dismount_reset(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		rider_dismount_clamp_and_check(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Updates the rider's facing direction on a map collision, increments the dismount timer, and sets
   sprite flags to the dismount animation. */
void rider_dismount_direction(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_sprite_direction, uint32_t *p_target_slot)
{
	uint8_t d7 = 0;
	uint16_t y_position = 0;
	uint32_t d6 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &d6, p_target_slot);
	io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
	io_write8(rider + 0x13u, 0xEu);
	io_write8(rider + 0x16u, 0u);
	d7 = 1u;
	if (io_read16(rider + 0x50u) < 0x100u)
		d7 = 0u;
	io_write8(rider + 0x2Bu, d7);
	io_write8(rider + 6u, 0x40u);
	io_write8(rider + 0x86u, 0x40u);
	io_write8(rider + 0x106u, 0x40u);
	*p_sprite_direction = (*p_sprite_direction & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* When the collision flag is set, resets the rider's dismount state, clears the collision flag, and sets
   the rider's direction vector to stand upright. */
void rider_dismount_reset(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_sprite_direction, uint32_t *p_target_slot)
{
	uint32_t y_distance = *p_y_distance;
	uint16_t y_position = 0;
	uint32_t ignored = 0;

	if ((io_read8(rider + 0x16u) & 4u) == 0u)
		return;
	io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, &y_distance, &ignored, p_target_slot);
	io_write8(rider + 0x16u, io_read8(rider + 0x16u) & ~4u);
	io_write8(rider + 0x96u, io_read8(rider + 0x96u) & ~4u);
	*p_collision_tile &= ~0xFFu;
	y_distance = (y_distance & ~0xFFFFu) | 0x640u;
	r79 = y_distance;
	*p_sprite_direction = set_object_direction_vector((uint8_t)*p_collision_tile, (uint16_t)y_distance, rider);
	*p_y_distance = y_distance;
}

/* Clamps the rider's vertical position, updates the facing direction, and when the rider is above ground
   checks for a sprite collision to adjust the landing position and clear velocities. */
void rider_dismount_clamp_and_check(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_sprite_direction, uint32_t *p_target_slot)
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
			io_write8(rider + 0x16u, io_read8(rider + 0x16u) & ~4u);
			io_write8(rider + 0x96u, io_read8(rider + 0x96u) & ~4u);
			io_write8(rider + 6u, 0x20u);
			io_write8(rider + 0x86u, 0x20u);
			io_write8(rider + 0x106u, 0x20u);
		}
	}
	*p_sprite_direction = (*p_sprite_direction & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Unused: Checks a flag on the rider and calls check_rider_platform_landing with the system byte if the
   flag is set. */
void unreached_01fdd2(uint8_t x_position, uint32_t tile_number, uint32_t collision_tile, uint32_t y_distance, uint32_t rider, uint8_t sr_system)
{
	uint32_t ignored = 0, ignored_2 = 0;

	if ((mem_read8(rider + 0x16u) & 4u) == 0u)
		return;
	check_rider_surface_landing(x_position, tile_number, rider, sr_system, &collision_tile, &y_distance, &ignored, &ignored_2);
}

/* If the rider has not left state twenty, checks map collisions for facing, then runs a landing or
   collision state action. */
void rider_landing_collision_check(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_output_target_slot)
{
	uint32_t target_slot = *p_target_slot;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
		switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
		{
		case 0:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
			y_position = (uint16_t)(r67 & 0xFFFFu);
			land_object_state_twelve(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &target_slot, p_output_target_slot);
			break;
		case 1:
			check_collision_apply_state(x_position, tile_number, object, p_collision_tile, p_y_distance, &target_slot, p_output_target_slot);
			break;
		}
	}
	*p_target_slot = (*p_target_slot & 0xFFFF0000u) | (target_slot & 0xFFFFu);
}

/* Checks for a sprite collision and either sets the object's state to seven or stores the collision
   tile, applies the offset, and sets state eighteen. */
void land_object_state_twelve(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_tile_result, uint32_t *p_y_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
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
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(object + 0x13u, 0x12u);
		io_write8(object + 0x16u, 0u);
	}
	*p_tile_result = tile_result;
	*p_x_position_out = (*p_x_position_out & 0xFFFF0000u) | (x_position_out & 0xFFFFu);
}

/* Checks for a sprite collision at the object's position, applies any positional offset, then runs a
   state-dependent action based on the object's state byte. */
void check_collision_apply_state(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t d6 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &d6, p_target_slot);
	switch ((uint32_t)(int8_t)io_read8(object + 0x75u))
	{
	case 0:
		apply_object_jump_push(object);
		break;
	case 1:
		clear_player_state_on_flag(object);
		break;
	}
	*p_updated_x = (*p_updated_x & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Moves the object horizontally and adjusts its vertical position based on mount type when a jump-push
   flag is set, then clears the flag. */
void apply_object_jump_push(uint32_t object)
{
	uint8_t d4 = 0;
	uint16_t d0 = 0;

	if ((io_read8(object + 0x16u) & 4u) == 0u)
		return;
	d0 = 0x18u;
	r65 = 0x18u;
	if (io_read8(object + 0x2Bu) != 0u)
	{
		d0 = (uint16_t)(0u - d0);
		r65 = d0;
	}
	io_write16(object + 0x50u, io_read16(object + 0x50u) + d0);
	io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
	io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
	d4 = io_read8(object + 0xC0u);
	r76 = d4;
	if (d4 == 1u)
	{
		d0 = 0x18u;
		if (io_read8(object + 0x2Bu) != 0u)
			d0 = (uint16_t)(0u - d0);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + d0);
		r65 = d0;
		return;
	}
	if (d4 != 2u)
		return;
	d0 = 0xFFE8u;
	if (io_read8(object + 0x2Bu) != 0u)
		d0 = (uint16_t)(0u - d0);
	io_write16(object + 0x54u, io_read16(object + 0x54u) + d0);
	r65 = d0;
}

/* If the object's flag at offset 0x16 has bit 2 set, clears its state byte and resets its velocities. */
void clear_player_state_on_flag(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) == 0u)
		return;
	if (io_read8(object + 0x2Au) == 0xBu)
	{
		io_write8(object + 0x73u, 0u);
		return;
	}
	io_write8(object + 0x2Au, 0u);
	clear_player_state_and_velocities(object);
}

/* If the rider has not left state twenty, updates map animations, then resets motion or processes the
   child state. */
void rider_state_twenty_update(uint32_t object, uint32_t *p_spawn_result, uint32_t *p_y_position, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_output_target_slot)
{
	uint32_t spawn_result = *p_spawn_result;
	uint32_t y_position = *p_y_position;
	uint16_t y_position_2 = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		spawn_result = (spawn_result & ~0xFF00u) | (r65 & 0xFF00u);
		y_position_2 = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_animations((uint16_t)spawn_result, y_position_2, y_position, object, p_collision_tile, p_y_distance, p_target_slot, &ignored, p_output_target_slot);
		switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
		{
		case 0:
			reset_object_motion(object);
			break;
		case 1:
			process_object_child_state(object, &spawn_result, &y_position, p_collision_tile, p_y_distance, p_target_slot, p_output_target_slot);
			break;
		}
	}
	*p_spawn_result = spawn_result;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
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

/* Checks for a collision at the rider's position and applies a state-dependent action. */
void rider_collision_apply_state(uint8_t tile_number, uint32_t speed, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_output_target_slot)
{
	uint32_t d6 = 0;

	check_collision_apply_state(tile_number, speed, object, p_collision_tile, p_y_distance, &d6, p_output_target_slot);
	*p_target_slot = (*p_target_slot & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Dispatches to dismount landing, projectile launch, object landing, platform landing, or direction map
   check based on the rider's state byte shifted left by two. */
void rider_multi_state_dispatch(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0, y_position = 0;

	d7 = (uint16_t)(int8_t)io_read8(rider + 0x73u);
	carry = (d7 >> 14) & 1u;
	extend = carry;
	switch ((uint32_t)(int16_t)((uint32_t)d7 << 2))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		rider_dismount_landing(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 4:
		rider_state_projectile_launch(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 8:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		check_object_landing_collision(x_position, tile_number, rider, extend, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 12:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		check_rider_negative_y_landing(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 16:
		check_object_direction_map(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Checks map and sprite collisions at the rider's position, then either forces a dismount or sets the
   landing state, plays a sound, and optionally spawns a child. */
void rider_dismount_landing(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_output_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t carry = 0, extend = 0;
	uint8_t d7 = 0, sound_byte = 0;
	uint16_t d7_3 = 0;
	uint32_t d7_2 = 0, ignored = 0, ignored_2 = 0, target_slot = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, &collision_tile, p_y_distance, &ignored, &ignored_2);
	target_slot = (uint16_t)x_position;
	r82 = target_slot;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &target_slot, &y_position_2, p_output_target_slot, &carry, &extend);
	r76 = collision_tile;
	r82 = m68k_shift(M68K_ROXR, (uint8_t)r82, 1u, extend, 8);
	io_write8(object + 0x60u, io_read8(object + 0x60u) & 0x3Fu);
	if ((io_read8(object + 0x6Fu) & 0xFu) == 3u)
	{
		io_write8(object + 0x2Au, 0x22u);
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
		target_slot = (uint16_t)x_position;
		r82 = target_slot;
		d7_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &target_slot, &d7_2, p_output_target_slot, &carry, &extend);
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
	*p_collision_tile = collision_tile;
	*p_target_slot = (*p_target_slot & 0xFFFF0000u) | (target_slot & 0xFFFFu);
}

/* Unused: Sets the object's state byte to 0x23 and resets its timer to zero. */
void unreached_020100(uint32_t object)
{
	mem_write8(object + 0x2Au, 0x23u);
	mem_write8(object + 0x73u, 0u);
}

/* Unused: Sets the object's state byte to 0x24 and resets its timer to zero. */
void unreached_02010c(uint32_t object)
{
	mem_write8(object + 0x2Au, 0x24u);
	mem_write8(object + 0x73u, 0u);
}

/* Updates map collisions for the rider, and when a launch flag is set, clears it and sets a direction
   vector to throw the rider's projectile. */
void rider_state_projectile_launch(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_speed, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_distance = *p_y_distance;
	uint16_t y_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, &collision_tile, &y_distance, p_speed, p_target_slot);
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		if ((io_read8(object + 0x6Fu) & 0xFu) == 5u)
		{
			push_wave_command(0u, object);
			io_write8(object + 0x75u, 0u);
			collision_tile = (collision_tile & ~0xFFu) | 0xE0u;
			if (io_read8(object + 0x2Bu) != 0u)
				collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
			y_distance = (y_distance & ~0xFFFFu) | 0x640u;
			r79 = y_distance;
			*p_speed = set_object_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object);
		}
		else
		{
			collision_tile = (collision_tile & ~0xFFu) | 0xF0u;
			if (io_read8(object + 0x2Bu) != 0u)
				collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
			y_distance = (y_distance & ~0xFFFFu) | 0x300u;
			r79 = y_distance;
			*p_speed = set_object_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object);
		}
	}
	*p_collision_tile = collision_tile;
	*p_y_distance = y_distance;
}

/* Clears the object's velocity fields and sets its direction vector from the given angle and speed. */
uint32_t set_object_direction_vector(uint8_t direction, uint16_t speed, uint32_t object)
{
	uint32_t object_2 = 0;

	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x7Eu, 0xFFC0u);
	object_2 = object;
	return set_sprite_direction_vector(direction, speed, object_2);
}

/* Clamps the object's vertical position, checks for map and sprite collisions, and when it lands stops
   the object, clears its velocities, and sets its facing direction. */
void check_object_landing_collision(uint16_t direction, uint32_t tile_number, uint32_t object, uint32_t extend, uint32_t *p_collision_tile, uint32_t *p_collision_speed, uint32_t *p_facing_direction, uint32_t *p_target_slot)
{
	uint32_t carry = 0;
	uint32_t object_2 = 0, y_position = 0;
	uint16_t stack = 0, saved_r76 = 0;

	clamp_object_y_position(object);
	if ((int8_t)io_read8(object + 0x7Cu) >= 0)
	{
		update_map_facing_direction(direction, tile_number, object, p_collision_tile, p_collision_speed, p_facing_direction, p_target_slot);
		return;
	}
	if (io_read8(object + 0x75u) != 0u && io_read8(object + 0x74u) <= (uint8_t)m68k_shift(M68K_ROR, io_read16(object + 0x54u), 4u, extend, 16))
	{
		*p_facing_direction = update_sprite_frame_counter(*p_facing_direction, object);
		return;
	}
	update_map_facing_direction(direction, tile_number, object, p_collision_tile, p_collision_speed, p_facing_direction, p_target_slot);
	if (unk_104300 == 4u && (int16_t)io_read16(object + 0x54u) < 0x10)
	{
		io_write16(object + 0x54u, 0x10u);
		clear_object_velocities(object);
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x7Eu, 0xFFC0u);
		*p_collision_tile &= ~0xFFu;
		*p_collision_speed = (*p_collision_speed & ~0xFFFFu) | 0x240u;
		r79 = *p_collision_speed;
		object_2 = object;
		*p_facing_direction = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_collision_speed, object_2);
		return;
	}
	*p_facing_direction = (*p_facing_direction & ~0xFFFFu) | (uint16_t)direction;
	r82 = *p_facing_direction;
	y_position = palettes_00fff0_ADDRESS;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_collision_speed, p_facing_direction, &y_position, p_target_slot, &carry, &extend);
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
			stack = (*p_collision_speed & ~0xFFu) | (r79 & 0xFFu);
			*p_facing_direction = (*p_facing_direction & ~0xFFFFu) | (uint16_t)direction;
			r82 = *p_facing_direction;
			y_position = 0xFFE8u;
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_collision_speed, p_facing_direction, &y_position, p_target_slot, &carry, &extend);
			if (carry && ((uint8_t)*p_collision_tile == 3u || (uint8_t)*p_collision_tile == 6u))
			{
				*p_collision_tile = (int16_t)saved_r76;
				r76 = *p_collision_tile;
				*p_collision_speed = (int16_t)stack;
				r79 = *p_collision_speed;
				return;
			}
			*p_collision_tile = (int16_t)saved_r76;
			r76 = *p_collision_tile;
			*p_collision_speed = (int16_t)stack;
			r79 = *p_collision_speed;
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
	io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_collision_speed & ~0xFFu) | (r79 & 0xFFu)));
	clear_object_velocities(object);
	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write16(object + 0x7Eu, 0xFFC0u);
	*p_collision_tile &= ~0xFFu;
	*p_collision_speed = (*p_collision_speed & ~0xFFFFu) | 0x240u;
	r79 = *p_collision_speed;
	object_2 = object;
	*p_facing_direction = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_collision_speed, object_2);
}

/* Checks for a map collision at the object's position and updates the facing direction bits of the
   object's sprite group members. */
void update_map_facing_direction(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x, uint32_t *p_target_slot)
{
	uint16_t sprite_flags = 0;
	uint32_t d6 = 0;

	d6 = (uint16_t)x_position;
	r82 = d6;
	sprite_flags = 0xFFF0u;
	update_map_collision_direction(tile_number, sprite_flags, object, p_collision_tile, p_y_distance, &d6, p_target_slot);
	*p_updated_x = (*p_updated_x & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Checks for a sprite collision below a rider whose y position is negative, and when one is found
   applies the offset, clears the object's velocities, and increments its counter. */
void check_rider_negative_y_landing(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t y_distance = *p_y_distance;
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, y_position = 0;
	uint16_t stack = 0;

	update_map_facing_direction(x_position, tile_number, object, p_collision_tile, &y_distance, &d6, p_target_slot);
	clamp_object_y_position(object);
	if ((int8_t)io_read8(object + 0x7Cu) < 0)
	{
		if (unk_104300 != 4u || (int16_t)io_read16(object + 0x54u) >= 0x10)
		{
			d6 = (uint16_t)x_position;
			r82 = d6;
			y_position = palettes_00fff0_ADDRESS;
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, &y_distance, &d6, &y_position, p_target_slot, &carry, &extend);
			r76 = *p_collision_tile;
			if (carry)
			{
				if ((uint8_t)r76 == 0xBu || (uint8_t)r76 == 0xCu)
				{
					io_write16(object + 0x54u, io_read16(object + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
					clear_object_velocities(object);
					io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
					io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
					io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
					io_write16(object + 0x74u, 0x3Fu);
				}
				else if ((uint8_t)r76 < 8u && (uint8_t)r76 != 5u)
				{
					if ((uint8_t)r76 == 3u || (uint8_t)r76 == 6u)
					{
						stack = (y_distance & ~0xFFu) | (r79 & 0xFFu);
						d6 = (uint16_t)x_position;
						r82 = d6;
						y_position = 0xFFE8u;
						check_sprite_collision(tile_number, object, 0u, p_collision_tile, &y_distance, &d6, &y_position, p_target_slot, &carry, &extend);
						r76 = *p_collision_tile;
						if (carry == 0u || ((uint8_t)r76 != 3u && (uint8_t)r76 != 6u))
						{
							y_distance = (y_distance & ~0xFFFFu) | stack;
							r79 = y_distance;
							io_write16(object + 0x54u, io_read16(object + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
							clear_object_velocities(object);
							io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
							io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
							io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
							io_write16(object + 0x74u, 0x3Fu);
						}
						else
						{
							y_distance = (y_distance & ~0xFFFFu) | stack;
							r79 = y_distance;
						}
					}
					else
					{
						io_write16(object + 0x54u, io_read16(object + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
						clear_object_velocities(object);
						io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
						io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
						io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
						io_write16(object + 0x74u, 0x3Fu);
					}
				}
			}
		}
		else
		{
			io_write16(object + 0x54u, 0x10u);
			clear_object_velocities(object);
			io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
			io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
			io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
			io_write16(object + 0x74u, 0x3Fu);
		}
	}
	*p_y_distance = y_distance;
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Updates the map facing direction and then checks for a collision to set or clear the object's
   direction mask. */
void check_object_direction_map(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ignored = 0, ignored_2 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	update_map_facing_direction(x_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	*p_updated_x_position = r84 & ~0xFFFFu;
	update_object_direction_mask(x_position, tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
}

/* Checks for a collision, updates the object's direction mask from a lookup table to set or clear a
   facing bit, and decrements a timer that clears the object's position fields when it reaches zero. */
void update_object_direction_mask(uint16_t x_position, uint32_t tile_number, uint32_t object, uint8_t sr_system, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x, uint32_t *p_target_slot)
{
	uint32_t updated_x = *p_updated_x;
	uint8_t d7 = 0;
	uint16_t y_position = 0;
	uint16_t t1 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	check_collision_apply_offset(x_position, y_position, tile_number, object, sr_system, p_collision_tile, p_y_distance, &updated_x, p_target_slot);
	updated_x = LINKED(updated_x, io_read16(object + 0x74u));
	d7 = (uint8_t)(uint16_t)updated_x;
	updated_x = LINKED(updated_x, (uint16_t)updated_x >> 4);
	updated_x = LINKED(updated_x, (uint16_t)(updated_x << 1));
	updated_x = LINKED(updated_x, data_0203a2[(uint16_t)updated_x / 2u]);
	if ((updated_x & shl32(1u, (int)(d7 & 0xFu))) != 0u)
	{
		io_write8(object + 2u, io_read8(object + 2u) | 0x80u);
		io_write8(object + 0x82u, io_read8(object + 0x82u) | 0x80u);
	}
	else
	{
		io_write8(object + 2u, io_read8(object + 2u) & 0x7Fu);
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
	r82 = updated_x;
	*p_updated_x = (*p_updated_x & 0xFFFF0000u) | (updated_x & 0xFFFFu);
}

/* Dispatches a rider's collision routine based on the state byte at offset 0x73, handling sprite
   collision, platform checks, and map animation updates. */
void dispatch_rider_collision_state(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		check_rider_sprite_for_wave(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		check_rider_below_platform(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		check_rider_landing_with_sound(x_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 3:
		rider_map_anim_collision_offset(x_position, tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 4:
		rider_map_anim_direction_mask(x_position, tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Checks for a sprite collision at the rider's position, applies an offset and clears velocities on a
   hit, or increments the object's counter and resets its y velocity on a miss. */
void check_rider_sprite_for_wave(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint8_t sr_system, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, &collision_tile, p_y_distance, &ignored, &ignored_2);
	io_write8(object + 2u, io_read8(object + 2u) & ~8u);
	push_wave_command(0u, object);
	updated_x_position = (uint16_t)x_position;
	r82 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, sr_system, &collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = collision_tile;
	if (carry)
	{
		collision_tile = (collision_tile & ~0xFFu) | (r76 & 0xFFu);
		apply_offset_to_position((uint8_t)collision_tile, object, *p_target_slot);
		if ((uint8_t)r76 != 0xBu)
			io_write8(object + 0x73u, io_read8(object + 0x73u) + 2u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		clear_object_velocities(object);
	}
	else
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x7Eu, 0xFFC0u);
	}
	*p_collision_tile = collision_tile;
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* When the rider's y position is negative, checks for a sprite collision and applies the offset and
   clears velocities if one is found. */
void check_rider_below_platform(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint8_t sr_system, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t updated_x_position = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	clamp_object_y_position(object);
	if ((int16_t)io_read16(object + 0x7Cu) < 0)
	{
		updated_x_position = (uint16_t)x_position;
		r82 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, sr_system, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry)
		{
			io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
			clear_object_velocities(object);
			io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Updates rider map animations, sets the object's state and animation fields, plays a sound, and checks
   for a collision to apply an offset. */
void check_rider_landing_with_sound(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint8_t sound_byte = 0;
	uint16_t y_position = 0;
	uint32_t d6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
	io_write8(object + 0x13u, 0x15u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	sound_byte = 0x20u;
	queue_or_play_sound(sound_byte, 0u);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &d6, p_target_slot);
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Updates the rider's map animations and sprite visibility, then applies a collision offset and returns
   the updated x position. */
void rider_map_anim_collision_offset(uint16_t x_position, uint32_t tile_number, uint32_t object, uint8_t sr_system, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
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
	check_collision_apply_offset(x_position, y_position, tile_number, object, sr_system, p_collision_tile, p_y_distance, &d6, p_target_slot);
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Updates the rider's map animations and sprite visibility, then updates the object's direction mask
   from the collision result. */
void rider_map_anim_direction_mask(uint16_t x_position, uint32_t tile_number, uint32_t object, uint8_t sr_system, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
	*p_updated_x_position = r84 & ~0xFFFFu;
	update_object_direction_mask(x_position, tile_number, object, sr_system, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
}

/* Unused: Dispatches rider collision logic based on the state at offset 0x73, handling sprite checks,
   platform landing, and map animation updates. */
void unreached_020494(uint16_t x_position, uint32_t tile_number, uint32_t collision_tile, uint32_t y_distance, uint32_t object, uint8_t sr_system)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	switch ((uint32_t)(int8_t)mem_read8(object + 0x73u))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		check_rider_sprite_for_wave(x_position, y_position, tile_number, object, sr_system, &collision_tile, &y_distance, &ignored, &ignored_2);
		return;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		check_rider_below_platform(x_position, y_position, tile_number, object, sr_system, &collision_tile, &y_distance, &ignored, &ignored_2);
		return;
	case 3:
		rider_map_anim_collision_offset(x_position, tile_number, object, sr_system, &collision_tile, &y_distance, &ignored, &ignored_2);
		return;
	case 4:
		rider_map_anim_direction_mask(x_position, tile_number, object, sr_system, &collision_tile, &y_distance, &ignored, &ignored_2);
		return;
	case 2:
		rider_map_anim_reset_state(x_position, tile_number, collision_tile, y_distance, object);
		return;
	}
}

/* Updates the rider's map animations then writes fixed values to several object fields and increments
   the counter at offset 0x73. */
void rider_map_anim_reset_state(uint16_t x_position, uint32_t tile_number, uint32_t collision_tile, uint32_t y_distance, uint32_t object)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, &collision_tile, &y_distance, &ignored, &ignored_2, &ignored_3);
	mem_write8(object + 0x13u, 0x16u);
	mem_write8(object + 0x16u, 0u);
	mem_write8(object + 0x73u, mem_read8(object + 0x73u) + 1u);
	mem_write8(object + 6u, 2u);
	mem_write8(object + 0x86u, 2u);
	mem_write8(object + 0x106u, 2u);
}

/* Dispatches rider landing and collision logic based on the state at offset 0x73, handling platform
   landing, direction map updates, and effect spawning. */
void dispatch_rider_landing_state(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_collision_speed, uint32_t *p_facing_direction, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0, y_position = 0;

	d7 = (uint16_t)(int8_t)io_read8(object + 0x73u);
	carry = (d7 >> 14) & 1u;
	extend = carry;
	switch ((uint32_t)(int16_t)((uint32_t)d7 << 2))
	{
	case 8:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		check_object_landing_collision(x_position, tile_number, object, extend, p_collision_tile, p_collision_speed, p_facing_direction, p_target_slot);
		return;
	case 12:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		check_rider_negative_y_landing(x_position, tile_number, object, p_collision_tile, p_collision_speed, p_facing_direction, p_target_slot);
		return;
	case 16:
		check_object_direction_map(x_position, tile_number, object, p_collision_tile, p_collision_speed, p_facing_direction, p_target_slot);
		return;
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		spawn_effect_at_sprite(x_position, y_position, tile_number, object, p_collision_tile, p_collision_speed, p_facing_direction, p_target_slot);
		return;
	case 4:
		rider_map_direction_launch(x_position, tile_number, object, p_collision_tile, p_collision_speed, p_facing_direction, p_target_slot);
		return;
	}
}

/* Checks for a sprite collision at the object's position and, when found, sets the object's effect state
   and spawns a random effect variant. */
void spawn_effect_at_sprite(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_output_y_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t carry = 0, extend = 0;
	uint8_t d7 = 0;
	uint16_t d7_3 = 0;
	uint32_t d7_2 = 0, output_y_position = 0;

	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 2u, io_read8(object + 2u) & ~8u);
	io_write8(object + 0x2Bu, 0u);
	clear_object_velocities(object);
	push_wave_command(0u, object);
	d7 = 0u;
	if ((io_read8(object + 0x6Fu) & 0x80u) == 0u)
		d7 ^= 1u;
	io_write8(object + 0x2Bu, d7);
	io_write8(object + 0x75u, 0u);
	output_y_position = (uint16_t)x_position;
	r82 = output_y_position;
	d7_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &output_y_position, &d7_2, p_target_slot, &carry, &extend);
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
	io_write8(object + 0x13u, 0x17u);
	io_write8(object + 0x16u, 0u);
	*p_collision_tile = collision_tile;
	*p_output_y_position = (*p_output_y_position & 0xFFFF0000u) | (output_y_position & 0xFFFFu);
}

/* Updates the rider's map direction, and when the object's flag is set, launches it with a fixed
   direction vector and enqueues a wave command. */
void rider_map_direction_launch(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_distance = *p_y_distance;
	uint16_t y_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, &collision_tile, &y_distance, p_updated_x_position, p_target_slot);
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		push_wave_command(0u, object);
		io_write8(object + 0x75u, 0u);
		collision_tile = (collision_tile & ~0xFFu) | 0xE0u;
		if (io_read8(object + 0x2Bu) != 0u)
			collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
		y_distance = (y_distance & ~0xFFFFu) | 0x640u;
		r79 = y_distance;
		*p_updated_x_position = set_object_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object);
	}
	*p_collision_tile = collision_tile;
	*p_y_distance = y_distance;
}

/* Selects a wave script based on the layer flag, then calls initialise_wave_batch to spawn the next
   batch of enemies with their speeds and positions. */
void initialise_wave_enemies(uint32_t wave_data, uint32_t *p_entity_count, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data_out)
{
	uint32_t y_position = *p_y_position;
	uint32_t extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;

	table_address = child_script_0205b6_ADDRESS;
	if (io_read8(wave_data + 0x2Bu) != 0u)
		table_address = 0x205BEu;
	initialise_wave_batch(wave_data, table_address, &ignored, &y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_wave_data_out, &extend);
	*p_entity_count = r64 & 0xFFu;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Runs the type B group part handler by loading a box table and a code table, then calling the shared
   dispatch routine. */
void run_group_part_type_b_handler(uint32_t object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_output_slot)
{
	uint32_t y_position = *p_y_position;
	uint32_t position_data = 0;

	position_data = box_0205d8_ADDRESS;
	*p_output_slot = code_table_0205e0_ADDRESS;
	run_rider_state_logic(object, position_data, p_x_position, &y_position, p_collision_tile, p_y_distance, p_target_slot, p_output_slot);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Updates the rider's map animations then checks for a sprite collision and sets the object's state
   based on the collision direction. */
void rider_map_anim_sprite_collision(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, updated_x_position = 0, y_position_2 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
	updated_x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = updated_x_position;
	y_position_2 = (uint16_t)r67;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
		set_state_four_clear(object);
	else
	{
		switch ((uint32_t)(int8_t)r76)
		{
		case 3:
			stop_object_and_set_state(object);
			break;
		case 1:
			set_object_state_by_facing(object);
			break;
		case 2:
			set_state_from_facing(object);
			break;
		case 5:
			set_state_four_clear(object);
			break;
		case 0:
		case 4:
		case 6:
		case 7:
		case 8:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_state_one_clear(object);
			break;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Sets the object's state byte to four and clears all its velocities. */
void stop_object_and_set_state(uint32_t object)
{
	io_write8(object + 0x2Au, 4u);
	clear_player_state_and_velocities(object);
}

/* Sets the object's state to three or two depending on whether its facing byte is negative, then clears
   its velocities. */
void set_object_state_by_facing(uint32_t object)
{
	if ((int8_t)io_read8(object + 0x26u) < 0)
	{
		io_write8(object + 0x2Au, 3u);
		clear_player_state_and_velocities(object);
		return;
	}
	io_write8(object + 0x2Au, 2u);
	clear_player_state_and_velocities(object);
}

/* Sets the player's state byte to 2 or 3 depending on the sign of the facing byte, then clears
   velocities. */
void set_state_from_facing(uint32_t player)
{
	if ((int8_t)io_read8(player + 0x26u) < 0)
	{
		io_write8(player + 0x2Au, 2u);
		clear_player_state_and_velocities(player);
		return;
	}
	io_write8(player + 0x2Au, 3u);
	clear_player_state_and_velocities(player);
}

/* Sets the player's state byte to 4 and clears all velocities. */
void set_state_four_clear(uint32_t player)
{
	io_write8(player + 0x2Au, 4u);
	clear_player_state_and_velocities(player);
}

/* Sets the player's state byte to 1 and clears all velocities. */
void set_state_one_clear(uint32_t player)
{
	io_write8(player + 0x2Au, 1u);
	clear_player_state_and_velocities(player);
}

/* Checks map and sprite collisions for a rider, stopping it when no platform is found or mounting it
   when one is. */
void check_rider_mounted_platform(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t y_position = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, y_position_2 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, &ignored, &ignored_2);
	if (io_read8(rider + 0x73u) == 0u)
	{
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_updated_x_position;
		y_position_2 = (uint16_t)r67;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u)
		{
			set_state_four_clear(rider);
			return;
		}
		io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
		io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | io_read8(rider + 0x26u);
		a4 = rider;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | io_read16(a4 + 0x76u);
		r79 = *p_y_distance;
		*p_updated_x_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, a4);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = *p_updated_x_position;
	y_position_2 = (uint16_t)r67;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		set_state_four_clear(rider);
		return;
	}
	*p_collision_tile = (*p_collision_tile & ~0xFFu) | (r76 & 0xFFu);
	apply_offset_to_position((uint8_t)*p_collision_tile, rider, *p_target_slot);
	io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
	switch ((uint32_t)(int8_t)r76)
	{
	case 3:
		stop_object_and_set_state(rider);
		return;
	case 1:
		set_object_state_by_facing(rider);
		return;
	case 2:
		set_state_from_facing(rider);
		return;
	case 5:
		*p_y_distance = (*p_y_distance & ~0xFFu) | (r79 & 0xFFu);
		adjust_object_timer((uint16_t)*p_y_distance, rider);
		return;
	case 0:
	case 4:
	case 6:
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		skip_platform_collision_step();
		return;
	}
}

/* Subtracts a value from the object's timer field at offset 0x54. */
void adjust_object_timer(uint16_t amount, uint32_t object)
{
	io_write16(object + 0x54u, io_read16(object + 0x54u) - amount);
	skip_platform_collision_step();
}

/* An empty function that does nothing, likely a placeholder or unused handler in the object's state
   table. */
void skip_platform_collision_step(void)
{
}

/* Checks map and sprite collisions for a rider in an alternate mode, stopping it when no platform is
   found or applying the platform offset and adjusting its state. */
void check_rider_platform_collision_alt(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t y_position = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, y_position_2 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, &ignored, &ignored_2);
	if (io_read8(rider + 0x73u) == 0u)
	{
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_updated_x_position;
		y_position_2 = (uint16_t)r67;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u || (uint8_t)r76 == 5u)
		{
			set_state_four_clear(rider);
			return;
		}
		io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
		io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x20u;
		if ((int8_t)io_read8(rider + 0x26u) < 0)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		a4 = rider;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | io_read16(a4 + 0x76u);
		r79 = *p_y_distance;
		*p_updated_x_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, a4);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = *p_updated_x_position;
	y_position_2 = (uint16_t)r67;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		set_state_four_clear(rider);
		return;
	}
	io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
	switch ((uint32_t)(int8_t)r76)
	{
	case 3:
		stop_object_and_set_state(rider);
		return;
	case 0:
	case 4:
	case 6:
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		set_state_one_clear(rider);
		return;
	case 5:
		*p_y_distance = (*p_y_distance & ~0xFFu) | (r79 & 0xFFu);
		adjust_object_timer((uint16_t)*p_y_distance, rider);
		return;
	case 1:
		set_state_three_if_facing_neg(rider);
		return;
	case 2:
		set_state_three_if_facing_pos(rider);
		return;
	}
}

/* Sets the player's state byte to 3 and clears velocities only when the facing byte is negative. */
void set_state_three_if_facing_neg(uint32_t player)
{
	if ((int8_t)io_read8(player + 0x26u) >= 0)
		return;
	io_write8(player + 0x2Au, 3u);
	clear_player_state_and_velocities(player);
}

/* Sets the player's state byte to 3 and clears velocities only when the facing byte is non-negative. */
void set_state_three_if_facing_pos(uint32_t player)
{
	if ((int8_t)io_read8(player + 0x26u) >= 0)
	{
		io_write8(player + 0x2Au, 3u);
		clear_player_state_and_velocities(player);
		return;
	}
}

/* Updates the rider's map animations, checks for a sprite collision, and either stops the object or
   bounces it off the hit sprite's surface direction. */
void resolve_rider_hit_dispatch(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t y_position = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, y_position_3 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_y_position, &ignored, &ignored_2);
	if (io_read8(object + 0x73u) == 0u)
	{
		*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_y_position;
		y_position_3 = (uint16_t)r67;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u || (uint8_t)r76 == 5u)
		{
			set_state_four_clear(object);
			return;
		}
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x60u;
		if ((int8_t)io_read8(object + 0x26u) < 0)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		a4 = object;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | io_read16(a4 + 0x76u);
		r79 = *p_y_distance;
		*p_y_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, a4);
		return;
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = *p_y_position;
	y_position_3 = (uint16_t)r67;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		set_state_four_clear(object);
		return;
	}
	io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
	switch ((uint32_t)(int8_t)r76)
	{
	case 3:
		stop_object_and_set_state(object);
		return;
	case 0:
	case 4:
	case 6:
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		set_state_one_clear(object);
		return;
	case 5:
		*p_y_distance = (*p_y_distance & ~0xFFu) | (r79 & 0xFFu);
		adjust_object_timer((uint16_t)*p_y_distance, object);
		return;
	case 1:
		set_state_two_if_facing_pos(object);
		return;
	case 2:
		check_object_facing_reverse(object);
		return;
	}
}

/* Sets the player's state byte to 2 and clears velocities only when the facing byte is non-negative. */
void set_state_two_if_facing_pos(uint32_t player)
{
	if ((int8_t)io_read8(player + 0x26u) < 0)
		return;
	io_write8(player + 0x2Au, 2u);
	clear_player_state_and_velocities(player);
}

/* If the object's byte at 0x26 is negative (facing the wrong way), sets its state at 0x2A to 2 and
   clears its velocities. */
void check_object_facing_reverse(uint32_t object)
{
	if ((int8_t)io_read8(object + 0x26u) < 0)
	{
		io_write8(object + 0x2Au, 2u);
		clear_player_state_and_velocities(object);
		return;
	}
}

/* Updates the rider's map direction and then responds based on the object's state: checks for ground
   below, resets the fall, or checks a sprite hit response. */
void rider_map_movement_response(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint16_t distance = 0, y_position = 0;
	uint32_t d6 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &d6, p_target_slot);
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		distance = (uint16_t)(r67 & 0xFFFFu);
		collide_check_below(x_position, distance, tile_number, object, p_collision_tile, p_y_distance, &d6, p_target_slot);
		break;
	case 0:
		reset_object_fall(object);
		break;
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		check_sprite_hit_response(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &d6, p_target_slot);
		break;
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Resets the object's frame counter, clears its velocities, and sets a negative vertical speed to make
   it fall. */
void reset_object_fall(uint32_t object)
{
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	clear_object_velocities(object);
	io_write16(object + 0x7Eu, 0xFFC0u);
}

/* Checks for a sprite collision and adjusts the object's timer or resets its state and velocities
   depending on the collision result. */
void check_sprite_hit_response(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_output_y_position, uint32_t *p_target_slot)
{
	uint32_t y_distance = *p_y_distance;
	uint32_t carry = 0, extend = 0;
	uint32_t output_y_position = 0, y_position_2 = 0;

	output_y_position = (uint16_t)x_position;
	r82 = output_y_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, &y_distance, &output_y_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
		set_state_four_clear(object);
	else
	{
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
		switch ((uint32_t)(int8_t)r76)
		{
		case 5:
			y_distance = (y_distance & ~0xFFu) | (r79 & 0xFFu);
			adjust_object_timer((uint16_t)y_distance, object);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 4:
		case 6:
		case 7:
		case 8:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			reset_object_state_and_velocities(object);
			break;
		}
	}
	*p_y_distance = y_distance;
	*p_output_y_position = (*p_output_y_position & 0xFFFF0000u) | (output_y_position & 0xFFFFu);
}

/* Resets the object's state at 0x2A to zero and clears all its velocity fields. */
void reset_object_state_and_velocities(uint32_t object)
{
	io_write8(object + 0x2Au, 0u);
	clear_player_state_and_velocities(object);
}

/* Looks up the handler for the given state index in the state table and dispatches to it, either
   spawning the object from parts or calling an empty stub. */
uint32_t run_object_state_handler(uint32_t result, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_02093a, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_object_from_parts_ADDRESS:
		return spawn_object_from_parts(object);
	case skip_object_state_handler_ADDRESS:
		skip_object_state_handler();
		return result;
	}
	unreachable();
}

/* Loads an object from the parts table, sets its animation pointer, and increments its part index. */
uint32_t spawn_object_from_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x2B3C8u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	data_pointer = part_records_020964_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	return d4;
}

/* An empty function that does nothing, likely a placeholder or unused handler in the object's state
   table. */
void skip_object_state_handler(void)
{
}

/* Dispatches the object's state through a jump table, calling the empty stub or setting the sprite to
   nine. */
uint32_t dispatch_state_table(uint32_t return_value, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_020988, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case skip_object_state_handler_ADDRESS:
		skip_object_state_handler();
		return return_value;
	case set_object_sprite_to_nine_ADDRESS:
		return set_object_sprite_to_nine(object);
	}
	unreachable();
}

/* Sets the object's three sprite animation fields (at offsets 0x6C, 0xEC, 0x16C) to 9 and then spawns
   the object from parts. */
uint32_t set_object_sprite_to_nine(uint32_t object)
{
	io_write8(object + 0x6Cu, 9u);
	io_write8(object + 0xECu, 9u);
	io_write8(object + 0x16Cu, 9u);
	return spawn_object_from_parts(object);
}

/* Dispatches the object's state through a second jump table, calling the empty stub or setting the
   sprite to ten. */
uint32_t dispatch_state_variant(uint32_t return_value, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0209b8, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case skip_object_state_handler_ADDRESS:
		skip_object_state_handler();
		return return_value;
	case set_object_sprite_to_ten_ADDRESS:
		return set_object_sprite_to_ten(object);
	}
	unreachable();
}

/* Sets the object's three sprite animation fields (at offsets 0x6C, 0xEC, 0x16C) to 10 and then spawns
   the object from parts. */
uint32_t set_object_sprite_to_ten(uint32_t object)
{
	io_write8(object + 0x6Cu, 0xAu);
	io_write8(object + 0xECu, 0xAu);
	io_write8(object + 0x16Cu, 0xAu);
	return spawn_object_from_parts(object);
}

/* Dispatches the object's state through a third jump table, calling the empty stub or setting the sprite
   to six. */
uint32_t dispatch_state_alt(uint32_t return_value, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0209ea, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case skip_object_state_handler_ADDRESS:
		skip_object_state_handler();
		return return_value;
	case set_object_sprite_to_six_ADDRESS:
		return set_object_sprite_to_six(object);
	}
	unreachable();
}

/* Sets the object's three sprite animation fields (at offsets 0x6C, 0xEC, 0x16C) to 6 and then spawns
   the object from parts. */
uint32_t set_object_sprite_to_six(uint32_t object)
{
	io_write8(object + 0x6Cu, 6u);
	io_write8(object + 0xECu, 6u);
	io_write8(object + 0x16Cu, 6u);
	return spawn_object_from_parts(object);
}

/* Dispatches the wave phase through a jump table, handling multi-part boss wave spawning and stub cases. */
void dispatch_wave_phase(uint16_t wave_step, uint32_t wave_object, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data_out)
{
	uint32_t y_position = *p_y_position;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_020a1c, 0x8u + (uint32_t)(int16_t)wave_step);
	switch (jump_target)
	{
	case spawn_multi_part_boss_wave_ADDRESS:
		spawn_multi_part_boss_wave(wave_object, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data_out);
		break;
	case skip_wave_phase_step_ADDRESS:
		skip_wave_phase_step();
		break;
	case empty_stub_2_ADDRESS:
		empty_stub_2();
		break;
	case empty_stub_3_ADDRESS:
		empty_stub_3();
		break;
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Loads multi-part boss data from a table, initialises the wave batch, and either clears the boss object
   or copies its facing attribute when the entity count is one. */
void spawn_multi_part_boss_wave(uint32_t wave_data, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data_out)
{
	uint32_t y_position = *p_y_position;
	uint32_t extend = 0;
	uint8_t d7 = 0;
	uint32_t data_pointer = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, table_address = 0;

	io_write32(wave_data + 0x4Cu, 0x2DDDEu);
	data_pointer = type_10_parts_ADDRESS;
	load_object_data_from_table(wave_data, p_speed_x, &ignored, &data_pointer);
	io_write8(wave_data + 0x31u, io_read8(wave_data + 0x31u) + 1u);
	table_address = child_script_020a98_ADDRESS;
	initialise_wave_batch(wave_data, table_address, &ignored_2, &y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_3, &ignored_4, p_wave_data_out, &extend);
	if ((r64 & 0xFFu) != 1u)
	{
		io_write16(wave_data, 0u);
		io_write16(wave_data + 2u, 0u);
		io_write16(wave_data + 0x60u, 0u);
		io_write16(wave_data + 6u, 0u);
		io_write16(wave_data + 0x22u, 0u);
	}
	else
	{
		io_write32(wave_data + 0x40u, r50);
		d7 = io_read8(wave_data + 0x26u);
		io_write8(r50 + 0x26u, d7);
		io_write8(r50 + 0xA6u, d7);
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Empty stub that does nothing. */
void skip_wave_phase_step(void)
{
}

/* Empty stub that does nothing. */
void empty_stub_2(void)
{
}

/* Unused: Clears several word fields of the object (offsets 0, 2, 6, 0x22 and 0x60) to zero. */
void unreached_020aa6(uint32_t object)
{
	mem_write16(object, 0u);
	mem_write16(object + 2u, 0u);
	mem_write16(object + 0x60u, 0u);
	mem_write16(object + 6u, 0u);
	mem_write16(object + 0x22u, 0u);
}

/* Empty stub that does nothing. */
void empty_stub_3(void)
{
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

/* Dispatches the boss phase through a jump table, handling Simon Greedwell spawning, boss entry sound,
   and sprite death. */
uint32_t dispatch_boss_phase(uint32_t return_value, uint16_t boss_step, uint32_t boss_object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_020e80, 0x8u + (uint32_t)(int16_t)boss_step);
	switch (jump_target)
	{
	case spawn_boss_simon_greedwell_ADDRESS:
		return spawn_boss_simon_greedwell(boss_object);
	case play_boss_entry_sound_ADDRESS:
		play_boss_entry_sound(boss_object);
		return return_value;
	case trigger_sprite_death_ADDRESS:
		trigger_sprite_death(boss_object);
		return return_value;
	case skip_boss_phase_step_ADDRESS:
		skip_boss_phase_step();
		return return_value;
	}
	unreachable();
}

/* Loads Simon Greedwell's parts from the ROM table, sets his initial direction, increments the part
   counter, and triggers the boss appearance sequence. */
uint32_t spawn_boss_simon_greedwell(uint32_t wave_data)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(wave_data + 0x4Cu, 0x2F98Eu);
	a6 = simon_greedwell_parts_ADDRESS;
	load_object_data_from_table(wave_data, &d4, &ignored, &a6);
	set_object_initial_direction(wave_data, a6);
	io_write8(wave_data + 0x31u, io_read8(wave_data + 0x31u) + 1u);
	start_boss_appearance(wave_data);
	return d4;
}

/* Sets the boss's entry timer, stores the appearance sound number, and plays the boss entrance sound. */
void start_boss_appearance(uint32_t boss)
{
	uint8_t sound_byte = 0;

	io_write8(boss + 0x6Du, 0x80u);
	unk_104305 = 0u;
	sound_byte = 0xFDu;
	queue_or_play_sound(sound_byte, 0u);
}

/* Counts down the boss's entry timer each frame and plays the stored sound when the timer reaches one. */
void tick_boss_entry_timer(uint8_t sound_number, uint32_t boss)
{
	uint8_t t1 = 0;

	if (io_read8(boss + 0x6Du) != 0u)
	{
		t1 = io_read8(boss + 0x6Du);
		io_write8(boss + 0x6Du, t1 - 1u);
		if (t1 == 1u)
		{
			unk_104305 = sound_number;
			queue_or_play_sound(sound_number, 0u);
			return;
		}
	}
}

/* Plays sound 131 to accompany the boss's entry. */
void play_boss_entry_sound(uint32_t boss)
{
	uint8_t sound_number = 0;

	sound_number = 0x83u;
	tick_boss_entry_timer(sound_number, boss);
}

/* Decrements the object's state counter, sets its state to 3, clears a sub-field, and increments a
   global counter. */
void trigger_sprite_death(uint32_t object)
{
	io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
	unk_104317 = 1u;
	unk_104308 = 1u;
	unk_104007++;
	io_write8(object + 0x2Au, 3u);
	io_write8(object + 0x73u, 0u);
}

/* An empty function body that performs no operations on any object or board state. */
void skip_boss_phase_step(void)
{
}

/* Dispatches the boss's per-frame step by its state byte to the boss state machine, state step, wave
   phase, or step dispatch handler. */
void dispatch_boss_step_state(uint32_t boss, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_speed_flag, uint32_t *p_wave_data, uint32_t *p_tile_pointer)
{
	switch (io_read8(boss + 0x2Au))
	{
	case 0:
		run_boss_state_machine(boss, p_speed_y, p_speed_flag, p_wave_data, p_tile_pointer);
		return;
	case 1:
		run_boss_state_step(boss, p_speed_x, p_speed_y, p_speed_z, p_speed_flag, p_wave_data);
		return;
	case 2:
		dispatch_boss_wave_phase(boss, p_speed_x, p_speed_y, p_speed_z, p_speed_flag, p_wave_data, p_tile_pointer);
		return;
	case 3:
		boss_step_dispatch(boss, p_speed_x, p_speed_y, p_speed_z, p_speed_flag, p_wave_data, p_tile_pointer);
		return;
	}
}

/* Dispatches on the boss's state byte to advance the timer, update the fade palette, copy sprite carry,
   start the walk cycle, or trigger death. */
void run_boss_state_machine(uint32_t boss, uint32_t *p_count, uint32_t *p_speed, uint32_t *p_last_palette_word, uint32_t *p_tile_pointer)
{
	uint32_t count = *p_count;
	uint32_t speed = *p_speed;
	uint32_t last_palette_word = *p_last_palette_word;

	switch ((uint32_t)(int8_t)io_read8(boss + 0x73u))
	{
	case 0:
		advance_timer_state(boss);
		break;
	case 1:
		update_fade_palette(boss, &count, &speed, &last_palette_word, p_tile_pointer);
		break;
	case 2:
		update_object_sprite_carry(boss, &count, &last_palette_word, p_tile_pointer);
		break;
	case 3:
		speed = begin_boss_walk_cycle(speed, boss);
		break;
	case 4:
		speed = trigger_object_death(speed, boss);
		break;
	}
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
	*p_speed = speed;
	*p_last_palette_word = (*p_last_palette_word & 0xFFFF0000u) | (last_palette_word & 0xFFFFu);
}

/* Advances the object's timer state and increments its step counter when the timer is at or below a
   threshold. */
void advance_timer_state(uint32_t object)
{
	if (io_read16(object + 0x50u) <= 0x10Au)
	{
		io_write8(object + 0x72u, 0x10u);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	}
}

/* Decrements the object's countdown at offset 0x72 and, when it reaches one, decodes the fade palette
   entries into the video RAM buffer and updates the output counters and pointer. */
void update_fade_palette(uint32_t object, uint32_t *p_count, uint32_t *p_last_palette_word, uint32_t *p_last_shifted_word, uint32_t *p_tile_pointer)
{
	uint32_t count = *p_count;
	uint32_t last_palette_word = *p_last_palette_word;
	uint16_t last_shifted_word = (uint16_t)*p_last_shifted_word;
	uint32_t d6 = 0, entry_list = 0;
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write16(object + 0x7Cu, 0u - io_read16(object + 0x76u));
	entry_list = fade_00e542_ADDRESS;
	decode_palette_entries(entry_list, &count, &last_palette_word, &d6, p_tile_pointer);
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
	*p_last_palette_word = (*p_last_palette_word & 0xFFFF0000u) | (last_palette_word & 0xFFFFu);
	*p_last_shifted_word = (*p_last_shifted_word & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Copies packed sprite RAM words into video RAM and increments the object's carry counter when the
   update wraps. */
void update_object_sprite_carry(uint32_t object, uint32_t *p_count, uint32_t *p_packed_nybbles, uint32_t *p_next_write_ptr)
{
	uint32_t count = *p_count;
	uint32_t packed_nybbles = *p_packed_nybbles;
	uint32_t carry = 0;

	update_sprite_ram_words(&count, &packed_nybbles, p_next_write_ptr, &carry);
	if (carry)
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
	*p_packed_nybbles = (*p_packed_nybbles & 0xFFFF0000u) | (packed_nybbles & 0xFFFFu);
}

/* Resets the boss's walk-cycle limbs and starts the walk animation and sound, skipping if the boss is
   already past a threshold. */
uint32_t begin_boss_walk_cycle(uint32_t return_value, uint32_t boss)
{
	uint8_t sound_byte = 0;
	uint32_t d5 = 0;

	if (io_read16(boss + 0x54u) > 0xC0u)
		return return_value;
	io_write16(boss + 0x7Au, 0u);
	io_write16(boss + 0x78u, 0u);
	io_write16(boss + 0x7Eu, 0u);
	io_write16(boss + 0x7Cu, 0u);
	io_write8(boss + 0x73u, io_read8(boss + 0x73u) + 1u);
	io_write8(boss + 0x13u, 1u);
	io_write8(boss + 0x16u, 0u);
	io_write8(boss + 0x72u, 0x6Cu);
	d5 = reset_sprite_write_position();
	sound_byte = 0x26u;
	queue_or_play_sound(sound_byte, 0u);
	return d5;
}

/* Decrements the object's death timer and when it expires, sets the death state, clears the animation
   frame, and resets the sprite write position. */
uint32_t trigger_object_death(uint32_t result, uint32_t object)
{
	uint16_t d7 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 != 1u)
		return result;
	io_write8(object + 0x60u, io_read8(object + 0x60u) | 0x40u);
	io_write8(object + 0x2Au, 2u);
	io_write8(object + 0x73u, 0u);
	unk_105CA1 = 0u;
	unk_105CA2 = 0u;
	io_write8(object + 0x26u, 0x80u);
	io_write8(object + 0xA6u, 0x80u);
	io_write8(object + 0x126u, 0x80u);
	d7 = unk_1041A1;
	if (unk_10430B != 0u)
		d7 = 4u;
	io_write8(object + 0x75u, data_0210a0[d7]);
	io_write32(object + 0x48u, 0x15774u);
	io_write8(object + 0x72u, TABLE8(rank_pairs_01593c, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
	io_write8(object + 6u, 8u);
	io_write8(object + 0x86u, 0x20u);
	io_write8(object + 0x106u, 0x20u);
	unk_104318 = 0u;
	result = set_sprite_write_position_max();
	return result;
}

/* Reads the boss's animation state and dispatches to the matching handler to update its sprite frame,
   walk, attack, timer, delay, or jump. */
void run_boss_state_step(uint32_t boss, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_facing_angle, uint32_t *p_facing_vector)
{
	uint32_t facing_angle = *p_facing_angle;
	uint32_t facing_vector = *p_facing_vector;
	uint16_t d7 = 0;

	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(boss + 0x73u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		update_boss_sprite_frame(d7, boss, p_x_position, p_y_position, p_speed_flag, &facing_angle, &facing_vector);
		break;
	case 4:
		update_boss_walk_frame(boss, &facing_angle, &facing_vector);
		break;
	case 8:
		handle_boss_attack_transition(boss);
		break;
	case 12:
		set_timer_step_on_flag(boss);
		break;
	case 16:
		reset_timer_step_on_flag(boss);
		break;
	case 20:
		update_boss_delay_timer(d7, boss, p_x_position, p_y_position, p_speed_flag, &facing_angle, &facing_vector);
		break;
	case 24:
		start_boss_jump_attack(boss, &facing_angle, &facing_vector);
		break;
	}
	*p_facing_angle = (*p_facing_angle & 0xFFFF0000u) | (facing_angle & 0xFFFFu);
	*p_facing_vector = (*p_facing_vector & 0xFFFF0000u) | (facing_vector & 0xFFFFu);
}

/* Computes entity sprite speeds for the boss; when the sprite is active, increments the boss animation
   frame, otherwise resets it to state two. */
void update_boss_sprite_frame(uint32_t speed_z, uint32_t boss_object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint32_t sprite = 0;

	if (io_read8(boss_object + 0x75u) == 0u || (unk_105CA1 != 0u && unk_105CA2 != 0u))
	{
		compute_entity_sprite_speeds(boss_object, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &speed_z, &sprite);
		if (io_read8(sprite + 0x12u) != 0u)
			io_write8(boss_object + 0x73u, io_read8(boss_object + 0x73u) + 1u);
	}
	else
	{
		io_write8(boss_object + 0x2Au, 2u);
		io_write8(boss_object + 0x73u, 0u);
	}
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}
