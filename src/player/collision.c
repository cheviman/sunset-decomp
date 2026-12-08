/**
 *    Name:        player/collision.c
 *    Description: the cowboys against the ground, floors, roofs and the surfaces they land on
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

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

/* Clamps the rider's vertical position, checks for a ground sprite collision when below the threshold,
   and on a hit clears velocities and advances the rider's state. */
void check_rider_ground_collision(uint32_t tile_number, uint32_t rider, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_carry_flag)
{
	uint32_t carry = 0, extend = 0;
	uint32_t y_position = 0;

	clamp_object_y_position(rider);
	if ((int16_t)io_read16(rider + 0x7Cu) >= 0)
		return;
	*p_x_position = 0u;
	r82 = 0u;
	r84 = 0u;
	y_position = 0xFFDFu;
	check_sprite_collision(tile_number, rider, 0u, p_tile_line, p_y_distance, p_x_position, &y_position, p_carry_flag, &carry, &extend);
	r76 = *p_tile_line;
	if (carry == 0u)
	{
		return;
	}
	clear_object_velocities(rider);
	io_write8(rider + 0x13u, 0x1Du);
	io_write8(rider + 0x16u, 0u);
	io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
	io_write8(rider + 0x6Eu, 0x60u);
	io_write8(rider + 0x60u, io_read8(rider + 0x60u) & 0x7Fu);
	io_write8(rider + 0x60u, io_read8(rider + 0x60u) | 0x10u);
}

/* Sets the enemy's direction to 0x60 and flags it as active, and increments its step counter when it is
   not in a special state. */
void enemy_set_direction(uint32_t enemy)
{
	io_write8(enemy + 0x6Eu, 0x60u);
	io_write8(enemy + 0x60u, io_read8(enemy + 0x60u) | 0x10u);
	io_write8(enemy + 0x31u, 1u);
	if ((io_read8(enemy + 0x16u) & 4u) == 0u)
	{
		io_write8(enemy + 0x74u, 0xB4u);
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	}
}

/* Decrements the enemy's step timer and when it expires resets it to 0x3F, increments the step counter,
   and clears the direction flag. */
void enemy_step_timer_update(uint32_t enemy)
{
	uint8_t t1 = 0;

	io_write8(enemy + 0x6Eu, 0x60u);
	io_write8(enemy + 0x60u, io_read8(enemy + 0x60u) | 0x10u);
	io_write8(enemy + 0x31u, 1u);
	t1 = io_read8(enemy + 0x74u);
	io_write8(enemy + 0x74u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write16(enemy + 0x74u, 0x3Fu);
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		io_write8(enemy + 0x60u, io_read8(enemy + 0x60u) & 0xEFu);
	}
}

/* Reads enemy data from a table, sets the enemy's direction and type, initialises its sub-objects, and
   returns the direction and count. */
void enemy_init_from_data(uint32_t enemy, uint32_t *p_direction, uint32_t *p_count)
{
	uint8_t d1 = 0;
	uint32_t a2 = 0, a4 = 0, count = 0, d0 = 0, direction = 0;
	uint16_t t1 = 0;

	d0 = 0u;
	r65 = 0u;
	if (io_read16(enemy + 0x50u) >= 0x100u)
		d0 = d0 ^ 1u;
	a2 = r50 + 1u;
	io_write8(enemy + 0x2Bu, mem_read8(r50));
	io_write8(enemy + 0x2Bu, d0);
	direction = mem_read8(a2);
	a2++;
	d1 = mem_read8(a2);
	a2++;
	io_write8(enemy + 0x2Au, mem_read8(a2));
	a2++;
	r50 = a2 + 2u;
	io_write16(enemy + 0x76u, mem_read16(a2));
	r84 = 0u;
	count = io_read8(enemy + 0x21u);
	count = (uint16_t)(count - 1u);
	a4 = enemy;
	do
	{
		io_write8(a4 + 0x26u, direction);
		io_write8(a4 + 0x27u, direction);
		io_write8(a4 + 0x28u, direction);
		io_write8(a4 + 6u, d1);
		t1 = count - 1u;
		count = t1;
		a4 += 0x80u;
	} while (t1 != 0xFFFFu);
	io_write8(enemy + 0x71u, io_read8(enemy + 0x71u) + 1u);
	unk_105804 |= 1u;
	r67 = d1;
	r82 = count;
	*p_direction = direction;
	*p_count = count;
}

/* Dispatches the object's step handler by index to Chief Scalpem init, brother death, brother handler,
   or the empty handler. */
uint32_t dispatch_step_handler(uint32_t return_value, uint16_t handler_index, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0291c2, 0x8u + (uint32_t)(int16_t)handler_index);
	switch (jump_target)
	{
	case initialise_chief_scalpem_boss_ADDRESS:
		return initialise_chief_scalpem_boss(object);
	case trigger_brother_death_ADDRESS:
		trigger_brother_death(object);
		return return_value;
	case step_brother_handler_ADDRESS:
		step_brother_handler(object);
		return return_value;
	case enemy_step_handler_empty_ADDRESS:
		enemy_step_handler_empty();
		return return_value;
	}
	unreachable();
}

/* Initialises Chief Scalpem as the boss by loading his object data, setting his direction, and starting
   his appearance sequence. */
uint32_t initialise_chief_scalpem_boss(uint32_t boss)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	unk_10615C = boss;
	io_write32(boss + 0x4Cu, 0x3E9D6u);
	unk_10615C = boss;
	unk_104318 = 1u;
	a6 = chief_scalpem_parts_ADDRESS;
	load_object_data_from_table(boss, &d4, &ignored, &a6);
	set_object_initial_direction(boss, a6);
	io_write8(boss + 0x75u, 0u);
	io_write8(boss + 0x31u, io_read8(boss + 0x31u) + 1u);
	start_boss_appearance(boss);
	return d4;
}

/* Triggers a Smith brother's death sequence by decrementing a counter, setting the death animation and
   state, queuing sound effects, and stepping the brother handler. */
void trigger_brother_death(uint32_t brother)
{
	uint8_t sound_byte = 0;
	uint32_t ignored = 0;

	io_write8(brother + 0x31u, io_read8(brother + 0x31u) - 1u);
	unk_104317 = 1u;
	unk_104308 = 1u;
	unk_104007++;
	io_write8(brother + 0x2Au, 4u);
	io_write8(brother + 0x73u, 0u);
	io_write8(brother + 0x40u, 0u);
	sound_byte = 0xFEu;
	queue_or_play_sound(sound_byte, 0u);
	sound_byte = 9u;
	queue_or_play_sound(sound_byte, ignored);
	step_brother_handler(brother);
}

/* Steps the Smith brothers' main handler, updating the spawner timer when active, ticking the entry
   timer, and running the empty step handler. */
void step_brother_handler(uint32_t brother)
{
	uint8_t sound_number = 0;
	uint32_t entity = 0;

	if (io_read8(brother + 0x2Au) == 1u)
	{
		entity = brother + 0x80u;
		update_spawner_timer(entity);
	}
	sound_number = 0x90u;
	tick_boss_entry_timer(sound_number, brother);
	enemy_step_handler_empty();
}

/* A handler for the enemy step state that does nothing. */
void enemy_step_handler_empty(void)
{
}
