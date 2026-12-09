/**
 *    Name:        player/collision.c
 *    Description: the cowboys against the ground, floors, roofs and the surfaces they land on
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    09-12-2026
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
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
	switch ((uint32_t)(int8_t)OBJECT(rider)->step)
	{
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_object_tile_landing(x_position, y_position, tile_number, rider, 0u, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
		return;
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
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
	fetch_x_offset_0_7 = result_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, &collision_tile, &y_distance, &result_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = collision_tile;
	if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		reset_object_state_to_seven(object);
	else
	{
		OBJECT(object)->step++;
		OBJECT(object)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->animation = 0xFu;
		OBJECT(object)->animation_flags = 0u;
		collision_tile = (collision_tile & ~0xFFu) | 8u;
		if (OBJECT(object)->mirrored != 0u)
			collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
		y_distance = (y_distance & ~0xFFFFu) | 0x640u;
		ground_distance_0_7 = y_distance;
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
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	snap_enemy_to_ground(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &screen_y, p_target_slot);
	*p_screen_y = (*p_screen_y & 0xFFFF0000u) | (screen_y & 0xFFFFu);
}

/* Adds a velocity to the object's position each frame, choosing between two speed pairs based on a
   facing or state flag. */
void update_object_drift(uint32_t object)
{
	if ((OBJECT(object + 0x100u)->flags & 0x40u) != 0u)
		return;
	if ((OBJECT(object)->contact_mask & 0x20u) == 0u)
	{
		OBJECT(object + 0x100u)->sprite_y += layer_a_moved_y;
		OBJECT(object + 0x100u)->sprite_x += 0u - layer_a_moved_x;
		return;
	}
	OBJECT(object + 0x100u)->sprite_y += layer_b_moved_y;
	OBJECT(object + 0x100u)->sprite_x += 0u - layer_b_moved_x;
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
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
	switch ((uint32_t)(int8_t)OBJECT(object)->step)
	{
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_object_tile_landing(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		bounce_object_from_wall(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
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
	fetch_x_offset_0_7 = result_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, &collision_tile, &y_distance, &result_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = collision_tile;
	if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		reset_object_state_to_seven(object);
	else
	{
		OBJECT(object)->step++;
		OBJECT(object)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->animation = 8u;
		OBJECT(object)->animation_flags = 0u;
		if (stage_number != 5u || stage_target_matched == 0u)
		{
			collision_tile = (collision_tile & ~0xFFu) | 0xCu;
			if (OBJECT(object)->mirrored != 0u)
				collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
			y_distance = (y_distance & ~0xFFFFu) | 0x380u;
			ground_distance_0_7 = y_distance;
			result_x_position = set_object_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object);
		}
		else
		{
			collision_tile = (collision_tile & ~0xFFu) | 0x10u;
			if (OBJECT(object)->mirrored != 0u)
				collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
			y_distance = (y_distance & ~0xFFFFu) | 0x640u;
			ground_distance_0_7 = y_distance;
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
	if (OBJECT(enemy)->y_speed < 0)
	{
		x_position_2 = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_enemy_ground_collision(x_position_2, tile_number, enemy, &collision_tile, &y_distance, &y_target, p_target_slot);
		if (stage_number != 4u || (int16_t)OBJECT(enemy)->y >= 0x10)
		{
			y_target = (uint16_t)x_position;
			fetch_x_offset_0_7 = y_target;
			y_position_2 = y_position;
			check_sprite_collision(tile_number, enemy, 0u, &collision_tile, &y_distance, &y_target, &y_position_2, p_target_slot, &carry, &extend);
			probe_tile_kind_0_15 = collision_tile;
			if (carry && (uint8_t)probe_tile_kind_0_15 != 5u)
			{
				if ((uint8_t)probe_tile_kind_0_15 == 6u || (uint8_t)probe_tile_kind_0_15 == 3u)
				{
					stack = (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					y_target = (uint16_t)x_position;
					fetch_x_offset_0_7 = y_target;
					y_position_2 = (uint16_t)(y_position - 8u);
					check_sprite_collision(tile_number, enemy, 0u, &collision_tile, &y_distance, &y_target, &y_position_2, p_target_slot, &carry, &extend);
					probe_tile_kind_0_15 = collision_tile;
					if (carry == 0u || ((uint8_t)probe_tile_kind_0_15 != 6u && (uint8_t)probe_tile_kind_0_15 != 3u))
					{
						y_distance = (y_distance & ~0xFFFFu) | stack;
						ground_distance_0_7 = y_distance;
						OBJECT(enemy)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						clear_object_velocities(enemy);
						OBJECT(enemy)->step++;
					}
					else
					{
						y_distance = (y_distance & ~0xFFFFu) | stack;
						ground_distance_0_7 = y_distance;
					}
				}
				else
				{
					OBJECT(enemy)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					clear_object_velocities(enemy);
					OBJECT(enemy)->step++;
				}
			}
		}
		else
			set_player_state_32(enemy);
	}
	else if ((uint16_t)OBJECT(enemy)->y_speed == 0u)
	{
		OBJECT(enemy)->animation_flags &= ~4u;
		x_position_2 = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_enemy_ground_collision(x_position_2, tile_number, enemy, &collision_tile, &y_distance, &y_target, p_target_slot);
		if (stage_number != 4u || (int16_t)OBJECT(enemy)->y >= 0x10)
		{
			y_target = (uint16_t)x_position;
			fetch_x_offset_0_7 = y_target;
			y_position_2 = y_position;
			check_sprite_collision(tile_number, enemy, 0u, &collision_tile, &y_distance, &y_target, &y_position_2, p_target_slot, &carry, &extend);
			probe_tile_kind_0_15 = collision_tile;
			if (carry && (uint8_t)probe_tile_kind_0_15 != 5u)
			{
				if ((uint8_t)probe_tile_kind_0_15 == 6u || (uint8_t)probe_tile_kind_0_15 == 3u)
				{
					stack = (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					y_target = (uint16_t)x_position;
					fetch_x_offset_0_7 = y_target;
					y_position_2 = (uint16_t)(y_position - 8u);
					check_sprite_collision(tile_number, enemy, 0u, &collision_tile, &y_distance, &y_target, &y_position_2, p_target_slot, &carry, &extend);
					probe_tile_kind_0_15 = collision_tile;
					if (carry == 0u || ((uint8_t)probe_tile_kind_0_15 != 6u && (uint8_t)probe_tile_kind_0_15 != 3u))
					{
						y_distance = (y_distance & ~0xFFFFu) | stack;
						ground_distance_0_7 = y_distance;
						OBJECT(enemy)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						clear_object_velocities(enemy);
						OBJECT(enemy)->step++;
					}
					else
					{
						y_distance = (y_distance & ~0xFFFFu) | stack;
						ground_distance_0_7 = y_distance;
					}
				}
				else
				{
					OBJECT(enemy)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					clear_object_velocities(enemy);
					OBJECT(enemy)->step++;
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
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &screen_y, p_target_slot);
		switch ((uint32_t)(int8_t)OBJECT(object)->step)
		{
		case 2:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
			check_object_tile_landing(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &screen_y, p_target_slot);
			break;
		case 0:
			launch_object_upward(object);
			break;
		case 1:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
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
	OBJECT(object)->step++;
	OBJECT(object)->animation = 9u;
	OBJECT(object)->animation_flags = 0u;
	clear_object_velocities(object);
	OBJECT(object)->y_acceleration = -0x40;
}

/* Checks for ground below the object and stops it by clearing velocities and advancing its animation
   counter. */
void check_object_ground_stop(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t result_x_position = 0, y_position_2 = 0;

	clamp_object_y_position(object);
	result_x_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = result_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &result_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry && (uint8_t)probe_tile_kind_0_15 != 5u)
	{
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		clear_object_velocities(object);
		OBJECT(object)->step++;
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
	switch ((uint32_t)(int8_t)OBJECT(rider)->step)
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		rider_check_head_bump(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
		return;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		rider_check_body_bump(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
		return;
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		rider_check_overhead_obstacle(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
		return;
	case 3:
		*p_x_position_out = update_object_frame_direction(*p_x_position_out, rider);
		return;
	case 4:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		check_object_ceiling_hit(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
		return;
	case 5:
		launch_object_vertical(rider, p_y_distance, p_x_position_out);
		return;
	case 6:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_vertical_fall(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
		return;
	case 7:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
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
	fetch_x_offset_0_7 = screen_y;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &screen_y, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		reset_object_state_to_seven(object);
	else
	{
		OBJECT(object)->step++;
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->animation = 0xAu;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->draw_order = 0x10u;
		OBJECT(object + 0x80u)->draw_order = 0x10u;
		OBJECT(object + 0x100u)->draw_order = 0x10u;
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
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
	{
		OBJECT(object + 0x100u)->flags |= 0x40u;
		OBJECT(object)->action = 7u;
		clear_player_state_and_velocities(object);
		return;
	}
	OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	if ((OBJECT(object)->animation_flags & 4u) == 0u)
	{
		return;
	}
	OBJECT(object)->step++;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	*p_collision_tile &= ~0xFFu;
	clear_object_velocities(object);
	*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x480u;
	ground_distance_0_7 = *p_y_distance;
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

	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	screen_y = (uint16_t)x_position;
	fetch_x_offset_0_7 = screen_y;
	y_position_2 = 0x38u;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &screen_y, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 3u)
	{
		screen_y = (uint16_t)x_position;
		fetch_x_offset_0_7 = screen_y;
		y_position_2 = 0x18u;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &screen_y, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry && (uint8_t)probe_tile_kind_0_15 != 3u)
		{
			OBJECT(object)->step++;
			OBJECT(object)->y_acceleration = -0x40;
		}
	}
	else
	{
		OBJECT(object)->step++;
		OBJECT(object)->y_acceleration = -0x40;
	}
	*p_screen_y = (*p_screen_y & 0xFFFF0000u) | (screen_y & 0xFFFFu);
}

/* Counts down the object's frame counter and, when its direction is negative, advances the frame and
   clears a facing bit. */
uint32_t update_object_frame_direction(uint32_t count, uint32_t object)
{
	count = update_sprite_frame_counter(count, object);
	if ((int8_t)(uint8_t)(OBJECT(object)->y_speed >> 8u) < 0)
	{
		OBJECT(object)->step++;
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
	}
	return count;
}

/* Checks for a ceiling collision above the object, stopping it and clearing a movement flag when hit. */
void check_object_ceiling_hit(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t result_x_position = 0, y_position = 0;

	result_x_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = result_x_position;
	y_position = 0x18u;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &result_x_position, &y_position, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry)
	{
		OBJECT(object)->step++;
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		clear_object_velocities(object);
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
	}
	*p_result_x_position = (*p_result_x_position & 0xFFFF0000u) | (result_x_position & 0xFFFFu);
}

/* Launches the object upward by setting its speed and direction vector when a flag is set, clearing that
   flag and incrementing a counter. */
void launch_object_vertical(uint32_t object, uint32_t *p_speed, uint32_t *p_direction_vector)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t direction = 0;

	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	OBJECT(object)->step++;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	direction = 0u;
	speed = 0x4C0u;
	ground_distance_0_7 = 0x4C0u;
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
	if ((int8_t)(uint8_t)(OBJECT(object)->y_speed >> 8u) >= 0)
		updated_x_position = update_sprite_frame_counter(updated_x_position, object);
	else
	{
		update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
		OBJECT(object)->draw_order = 8u;
		OBJECT(object + 0x80u)->draw_order = 8u;
		OBJECT(object + 0x100u)->draw_order = 8u;
		updated_x_position = (uint16_t)x_position;
		fetch_x_offset_0_7 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry && (uint8_t)probe_tile_kind_0_15 != 5u)
		{
			OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			clear_object_velocities(object);
			OBJECT(object)->step++;
			OBJECT(object)->animation_flags &= ~4u;
			OBJECT(object + 0x80u)->animation_flags &= ~4u;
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
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
		reset_object_state_to_seven(object);
	else if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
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
	switch ((uint32_t)(int8_t)OBJECT(rider)->step)
	{
	case 6:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_vertical_fall(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_output_slot);
		return;
	case 7:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_map_sprite_collision(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_output_slot);
		return;
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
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
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		reset_object_state_to_seven(object);
	else
	{
		OBJECT(object)->step++;
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->animation = 0x10u;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->draw_order = 0x10u;
		OBJECT(object + 0x80u)->draw_order = 0x10u;
		OBJECT(object + 0x100u)->draw_order = 0x10u;
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Applies the rider's drift then checks for a body collision at the updated position. */
void rider_drift_body_bump(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	update_object_drift(rider);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	rider_check_body_bump(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
}

/* Applies the rider's drift then checks for an overhead obstacle, updating the low word of the output
   position. */
void rider_drift_overhead_check(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	uint32_t updated_x_position = 0;

	update_object_drift(rider);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	rider_check_overhead_obstacle(x_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	*p_x_position_out = (*p_x_position_out & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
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
	uint32_t ceiling_y_position = 0;

	update_object_drift(object);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	check_object_ceiling_hit(x_position, tile_number, object, p_collision_tile, p_y_distance, &ceiling_y_position, p_target_slot);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (ceiling_y_position & 0xFFFFu);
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
	uint16_t step = 0, y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	step = (uint16_t)(int8_t)OBJECT(rider)->step;
	carry = (step >> 14) & 1u;
	extend = carry;
	switch ((uint32_t)(int16_t)((uint32_t)step << 2))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_run_on_collision(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
		return;
	case 4:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_rider_dismount_landing(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
		return;
	case 8:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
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
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		reset_object_state_to_seven(object);
	else
	{
		OBJECT(object)->step++;
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->animation = 0xBu;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->draw_order = 0x10u;
		OBJECT(object + 0x80u)->draw_order = 0x10u;
		OBJECT(object + 0x100u)->draw_order = 0x10u;
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks for a sprite collision at the rider's position and, on a hit, clears its state and begins a
   dismount animation. */
void check_rider_dismount_landing(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_carry_out)
{
	uint32_t carry = 0, extend = 0;
	uint16_t y = 0;
	uint32_t ignored = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, &ignored);
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)x_position;
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_carry_out, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
	{
		reset_object_state_to_seven(rider);
		return;
	}
	OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	if ((OBJECT(rider)->animation_flags & 4u) == 0u)
	{
		return;
	}
	OBJECT(rider)->step++;
	OBJECT(rider)->animation_flags &= ~4u;
	OBJECT(rider + 0x80u)->animation_flags &= ~4u;
	y = OBJECT(rider)->y;
	carry = y < 0x10u;
	extend = carry;
	OBJECT(rider)->action_time_byte = m68k_shift(M68K_ROR, (uint16_t)(y - 0x10u), 4u, extend, 16);
	*p_collision_tile &= ~0xFFu;
	*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x480u;
	ground_distance_0_7 = *p_y_distance;
	*p_updated_x_position = set_object_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, rider);
}

/* Clamps the rider's vertical position and checks for a sprite or map collision, clearing velocities and
   starting a fall when one is found. */
void check_rider_fall_and_landing(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t extend, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_carry_out)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	clamp_object_y_position(rider);
	if ((int8_t)(uint8_t)(OBJECT(rider)->y_speed >> 8u) >= 0)
		update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, p_carry_out);
	else if (OBJECT(rider)->action_time_byte <= (uint8_t)m68k_shift(M68K_ROR, OBJECT(rider)->y, 4u, extend, 16))
		updated_x_position = update_sprite_frame_counter(updated_x_position, rider);
	else
	{
		update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
		updated_x_position = (uint16_t)x_position;
		fetch_x_offset_0_7 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_carry_out, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry && (uint8_t)probe_tile_kind_0_15 != 5u)
		{
			OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			clear_object_velocities(rider);
			OBJECT(rider)->step++;
			OBJECT(rider)->draw_order = 0x20u;
			OBJECT(rider + 0x80u)->draw_order = 0x20u;
			OBJECT(rider + 0x100u)->draw_order = 0x20u;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks for a tile landing under the rider and sets its state to match the surface type hit. */
void check_rider_surface_landing(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint8_t sr_system, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, object_tile_x_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	check_object_tile_landing(x_position, y_position, tile_number, rider, sr_system, p_collision_tile, p_y_distance, &object_tile_x_position, p_target_slot);
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (object_tile_x_position & 0xFFFFu);
}

/* Checks whether the rider is hit while mounted, clearing the rider's state and velocities or beginning
   a dismount animation. */
void check_rider_mounted_hit(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t dismount_slot = 0;
	uint32_t ignored = 0, left_caller = 0, object = 0, y_position = 0;

	dismount_slot = 0x20u;
	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
	{
		probe_y_0_15 = dismount_slot;
		return;
	}
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	update_rider_map_animations(x_position, dismount_slot, tile_number, rider, p_collision_tile, p_speed, p_updated_x_position, &ignored, p_target_slot);
	if (OBJECT(rider)->step != 0u)
	{
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = *p_updated_x_position;
		y_position = dismount_slot;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_speed, p_updated_x_position, &y_position, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u)
		{
			probe_y_0_15 = dismount_slot;
			return;
		}
		OBJECT(rider)->action = 0x10u;
		probe_y_0_15 = dismount_slot;
		clear_player_state_and_velocities(rider);
		return;
	}
	OBJECT(rider)->step++;
	OBJECT(rider)->animation = 0x1Bu;
	OBJECT(rider)->animation_flags = 0u;
	*p_collision_tile &= ~0xFFu;
	OBJECT(rider)->x_acceleration = 0;
	OBJECT(rider)->y_acceleration = 0;
	OBJECT(rider)->mirrored = 0u;
	OBJECT(rider)->target_angle = *p_collision_tile;
	*p_speed = 0x140u;
	ground_distance_0_7 = *p_speed;
	object = rider;
	probe_y_0_15 = dismount_slot;
	*p_updated_x_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_speed, object);
}

/* Handles the rider dismounting: checks map and sprite collisions, and when a platform is found sets the
   rider to state 6 and clears its velocities. */
void rider_dismount_on_platform(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_sprite_direction, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint8_t mirrored = 0;
	uint16_t rider_y_position = 0;
	uint32_t ignored = 0, left_caller = 0, object = 0, y_position = 0;

	rider_y_position = 0xFF90u;
	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
	{
		probe_y_0_15 = rider_y_position;
		return;
	}
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	update_rider_map_animations(x_position, rider_y_position, tile_number, rider, p_collision_tile, p_y_distance, p_sprite_direction, &ignored, p_target_slot);
	if (OBJECT(rider)->step != 0u)
	{
		*p_sprite_direction = (*p_sprite_direction & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = *p_sprite_direction;
		y_position = rider_y_position;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_sprite_direction, &y_position, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u)
		{
			probe_y_0_15 = rider_y_position;
			return;
		}
		mirrored = 1u;
		if (OBJECT(rider)->x < 0x100u)
			mirrored = 0u;
		OBJECT(rider)->mirrored = mirrored;
		OBJECT(rider)->action = 6u;
		probe_y_0_15 = rider_y_position;
		clear_player_state_and_velocities(rider);
		return;
	}
	OBJECT(rider)->step++;
	OBJECT(rider)->animation = 0x1Cu;
	OBJECT(rider)->animation_flags = 0u;
	*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x80u;
	OBJECT(rider)->x_acceleration = 0;
	OBJECT(rider)->y_acceleration = 0;
	OBJECT(rider)->mirrored = 0u;
	OBJECT(rider)->target_angle = *p_collision_tile;
	*p_y_distance = 0x140u;
	ground_distance_0_7 = *p_y_distance;
	object = rider;
	probe_y_0_15 = rider_y_position;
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
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
		switch ((uint32_t)(int8_t)OBJECT(rider)->step)
		{
		case 0:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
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
	fetch_x_offset_0_7 = x_position_out;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, &tile_result, p_y_distance, &x_position_out, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = tile_result;
	if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		reset_object_state_to_seven(object);
	else
	{
		tile_result = (tile_result & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
		apply_offset_to_position((uint8_t)tile_result, object, *p_target_slot);
		OBJECT(object)->step++;
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->animation = 0xCu;
		OBJECT(object)->animation_flags = 0u;
	}
	*p_tile_result = tile_result;
	*p_x_position_out = (*p_x_position_out & 0xFFFF0000u) | (x_position_out & 0xFFFFu);
}

/* Checks for a sprite collision with a positional offset on the rider, and when the collision flag is
   set resolves the collision and updates the object's state. */
void rider_collision_with_offset(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_sprite_direction, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t collision_direction = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	check_collision_apply_offset(x_position, y_position, tile_number, rider, 0u, p_collision_tile, p_y_distance, &collision_direction, p_target_slot);
	if ((OBJECT(rider)->animation_flags & 4u) != 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		resolve_object_collision_and_state(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &collision_direction, p_target_slot);
	}
	*p_sprite_direction = (*p_sprite_direction & 0xFFFF0000u) | (collision_direction & 0xFFFFu);
}

/* Checks for a sprite collision on the object, and when one is found adjusts its vertical position and
   sets its state according to the collision direction. */
void resolve_object_collision_and_state(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t x_position_2 = 0;
	uint32_t collision_adjusted_x = 0, y_position_2 = 0;

	collision_adjusted_x = (uint16_t)x_position;
	fetch_x_offset_0_7 = collision_adjusted_x;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &collision_adjusted_x, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
		reset_object_state_to_seven(object);
	else
	{
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
		{
		case 5:
			reset_object_state_to_seven(object);
			break;
		case 3:
			x_position_2 = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
			tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
			check_enemy_platform_landing(x_position, y_position, x_position_2, tile_number, object, p_collision_tile, p_y_distance, &collision_adjusted_x, p_target_slot);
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
	*p_updated_x = (*p_updated_x & 0xFFFF0000u) | (collision_adjusted_x & 0xFFFFu);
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
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, &ignored, p_target_slot);
		switch ((uint32_t)(int8_t)OBJECT(rider)->step)
		{
		case 0:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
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
	fetch_x_offset_0_7 = x_position_out;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_tile_result, p_y_distance, &x_position_out, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_tile_result;
	if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		reset_object_state_to_seven(object);
	else
	{
		OBJECT(object)->step++;
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->animation = 0xDu;
		OBJECT(object)->animation_flags = 0u;
	}
	*p_x_position_out = (*p_x_position_out & 0xFFFF0000u) | (x_position_out & 0xFFFFu);
}

/* Resolves a sprite collision on the rider when the secondary collision flag is set, updating the
   object's state accordingly. */
void rider_secondary_collision(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_sprite_direction, uint32_t *p_target_slot)
{
	uint16_t sprite_direction = (uint16_t)*p_sprite_direction;
	uint16_t y_position = 0;
	uint32_t resolved_direction = 0;

	if ((OBJECT(rider + 0x100u)->animation_flags & 4u) == 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	resolve_object_collision_and_state(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &resolved_direction, p_target_slot);
	*p_sprite_direction = (*p_sprite_direction & 0xFFFF0000u) | (resolved_direction & 0xFFFFu);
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
	switch ((uint32_t)(int8_t)OBJECT(rider)->step)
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
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		rider_dismount_clamp_and_check(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Updates the rider's facing direction on a map collision, increments the dismount timer, and sets
   sprite flags to the dismount animation. */
void rider_dismount_direction(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_sprite_direction, uint32_t *p_target_slot)
{
	uint8_t mirrored = 0;
	uint16_t y_position = 0;
	uint32_t map_direction = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &map_direction, p_target_slot);
	OBJECT(rider)->step++;
	OBJECT(rider)->animation = 0xEu;
	OBJECT(rider)->animation_flags = 0u;
	mirrored = 1u;
	if (OBJECT(rider)->x < 0x100u)
		mirrored = 0u;
	OBJECT(rider)->mirrored = mirrored;
	OBJECT(rider)->draw_order = 0x40u;
	OBJECT(rider + 0x80u)->draw_order = 0x40u;
	OBJECT(rider + 0x100u)->draw_order = 0x40u;
	*p_sprite_direction = (*p_sprite_direction & 0xFFFF0000u) | (map_direction & 0xFFFFu);
}

/* When the collision flag is set, resets the rider's dismount state, clears the collision flag, and sets
   the rider's direction vector to stand upright. */
void rider_dismount_reset(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_sprite_direction, uint32_t *p_target_slot)
{
	uint32_t y_distance = *p_y_distance;
	uint16_t y_position = 0;
	uint32_t ignored = 0;

	if ((OBJECT(rider)->animation_flags & 4u) == 0u)
		return;
	OBJECT(rider)->step++;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, &y_distance, &ignored, p_target_slot);
	OBJECT(rider)->animation_flags &= ~4u;
	OBJECT(rider + 0x80u)->animation_flags &= ~4u;
	*p_collision_tile &= ~0xFFu;
	y_distance = (y_distance & ~0xFFFFu) | 0x640u;
	ground_distance_0_7 = y_distance;
	*p_sprite_direction = set_object_direction_vector((uint8_t)*p_collision_tile, (uint16_t)y_distance, rider);
	*p_y_distance = y_distance;
}

/* Clamps the rider's vertical position, updates the facing direction, and when the rider is above ground
   checks for a sprite collision to adjust the landing position and clear velocities. */
void rider_dismount_clamp_and_check(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_sprite_direction, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t landing_x_position = 0, y_position_2 = 0;

	clamp_object_y_position(rider);
	update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &landing_x_position, p_target_slot);
	if ((int8_t)(uint8_t)(OBJECT(rider)->y_speed >> 8u) < 0)
	{
		landing_x_position = (uint16_t)x_position;
		fetch_x_offset_0_7 = landing_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &landing_x_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry && (uint8_t)probe_tile_kind_0_15 != 5u)
		{
			OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			clear_object_velocities(rider);
			OBJECT(rider)->step++;
			OBJECT(rider)->animation_flags &= ~4u;
			OBJECT(rider + 0x80u)->animation_flags &= ~4u;
			OBJECT(rider)->draw_order = 0x20u;
			OBJECT(rider + 0x80u)->draw_order = 0x20u;
			OBJECT(rider + 0x100u)->draw_order = 0x20u;
		}
	}
	*p_sprite_direction = (*p_sprite_direction & 0xFFFF0000u) | (landing_x_position & 0xFFFFu);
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
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
		switch ((uint32_t)(int8_t)OBJECT(object)->step)
		{
		case 0:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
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
		OBJECT(object)->step++;
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->animation = 0x12u;
		OBJECT(object)->animation_flags = 0u;
	}
	*p_tile_result = tile_result;
	*p_x_position_out = (*p_x_position_out & 0xFFFF0000u) | (x_position_out & 0xFFFFu);
}

/* Checks for a sprite collision at the object's position, applies any positional offset, then runs a
   state-dependent action based on the object's state byte. */
void check_collision_apply_state(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t offset_x_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &offset_x_position, p_target_slot);
	switch ((uint32_t)(int8_t)OBJECT(object)->sub_step)
	{
	case 0:
		apply_object_jump_push(object);
		break;
	case 1:
		clear_player_state_on_flag(object);
		break;
	}
	*p_updated_x = (*p_updated_x & 0xFFFF0000u) | (offset_x_position & 0xFFFFu);
}

/* Moves the object horizontally and adjusts its vertical position based on mount type when a jump-push
   flag is set, then clears the flag. */
void apply_object_jump_push(uint32_t object)
{
	uint8_t link = 0;
	uint16_t d0 = 0, horizontal_offset = 0;

	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	horizontal_offset = 0x18u;
	probe_x_8_15 = 0x18u;
	if (OBJECT(object)->mirrored != 0u)
	{
		horizontal_offset = (uint16_t)(0u - horizontal_offset);
		probe_x_8_15 = horizontal_offset;
	}
	OBJECT(object)->x += horizontal_offset;
	OBJECT(object)->sub_step++;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object + 0x100u)->animation_flags &= ~4u;
	link = (uint8_t)(OBJECT(object + 0x80u)->link >> 24u);
	probe_tile_kind_0_15 = link;
	if (link == 1u)
	{
		d0 = 0x18u;
		if (OBJECT(object)->mirrored != 0u)
			d0 = (uint16_t)(0u - d0);
		OBJECT(object)->y += d0;
		probe_x_8_15 = d0;
		return;
	}
	if (link != 2u)
		return;
	d0 = 0xFFE8u;
	if (OBJECT(object)->mirrored != 0u)
		d0 = (uint16_t)(0u - d0);
	OBJECT(object)->y += d0;
	probe_x_8_15 = d0;
}

/* If the object's flag at offset 0x16 has bit 2 set, clears its state byte and resets its velocities. */
void clear_player_state_on_flag(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	if (OBJECT(object)->action == 0xBu)
	{
		OBJECT(object)->step = 0u;
		return;
	}
	OBJECT(object)->action = 0u;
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
		spawn_result = (spawn_result & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position_2 = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_map_animations((uint16_t)spawn_result, y_position_2, y_position, object, p_collision_tile, p_y_distance, p_target_slot, &ignored, p_output_target_slot);
		switch ((uint32_t)(int8_t)OBJECT(object)->step)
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
	if (OBJECT(rider)->y_speed >= 0)
		return;
	*p_x_position = 0u;
	fetch_x_offset_0_7 = 0u;
	fetch_x_offset_16_31 = 0u;
	y_position = 0xFFDFu;
	check_sprite_collision(tile_number, rider, 0u, p_tile_line, p_y_distance, p_x_position, &y_position, p_carry_flag, &carry, &extend);
	probe_tile_kind_0_15 = *p_tile_line;
	if (carry == 0u)
	{
		return;
	}
	clear_object_velocities(rider);
	OBJECT(rider)->animation = 0x1Du;
	OBJECT(rider)->animation_flags = 0u;
	OBJECT(rider)->step++;
	OBJECT(rider)->attack = 0x60u;
	OBJECT(rider)->combat &= 0x7Fu;
	OBJECT(rider)->combat |= 0x10u;
}

/* Sets the enemy's direction to 0x60 and flags it as active, and increments its step counter when it is
   not in a special state. */
void enemy_set_direction(uint32_t enemy)
{
	OBJECT(enemy)->attack = 0x60u;
	OBJECT(enemy)->combat |= 0x10u;
	OBJECT(enemy)->state = 1u;
	if ((OBJECT(enemy)->animation_flags & 4u) == 0u)
	{
		OBJECT(enemy)->action_time_byte = 0xB4u;
		OBJECT(enemy)->step++;
	}
}

/* Decrements the enemy's step timer and when it expires resets it to 0x3F, increments the step counter,
   and clears the direction flag. */
void enemy_step_timer_update(uint32_t enemy)
{
	uint8_t action_time_byte = 0;

	OBJECT(enemy)->attack = 0x60u;
	OBJECT(enemy)->combat |= 0x10u;
	OBJECT(enemy)->state = 1u;
	action_time_byte = OBJECT(enemy)->action_time_byte;
	OBJECT(enemy)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte == 1u)
	{
		OBJECT(enemy)->action_time = 0x3Fu;
		OBJECT(enemy)->step++;
		OBJECT(enemy)->combat &= 0xEFu;
	}
}

/* Reads enemy data from a table, sets the enemy's direction and type, initialises its sub-objects, and
   returns the direction and count. */
void enemy_init_from_data(uint32_t enemy, uint32_t *p_direction, uint32_t *p_count)
{
	uint8_t draw_order = 0;
	uint32_t count = 0, direction = 0, mirrored = 0, object = 0, script_data_cursor = 0;
	uint16_t remaining_parts = 0;

	mirrored = 0u;
	probe_x_8_15 = 0u;
	if (OBJECT(enemy)->x >= 0x100u)
		mirrored = mirrored ^ 1u;
	script_data_cursor = script_arguments + 1u;
	OBJECT(enemy)->mirrored = mem_read8(script_arguments);
	OBJECT(enemy)->mirrored = mirrored;
	direction = mem_read8(script_data_cursor);
	script_data_cursor++;
	draw_order = mem_read8(script_data_cursor);
	script_data_cursor++;
	OBJECT(enemy)->action = mem_read8(script_data_cursor);
	script_data_cursor++;
	script_arguments = script_data_cursor + 2u;
	OBJECT(enemy)->speed = mem_read16(script_data_cursor);
	fetch_x_offset_16_31 = 0u;
	count = OBJECT(enemy)->parts;
	count = (uint16_t)(count - 1u);
	object = enemy;
	do
	{
		OBJECT(object)->angle = direction;
		OBJECT(object)->target_angle = direction;
		OBJECT(object)->aim_angle = direction;
		OBJECT(object)->draw_order = draw_order;
		remaining_parts = count - 1u;
		count = remaining_parts;
		object += 0x80u;
	} while (remaining_parts != 0xFFFFu);
	OBJECT(enemy)->script_position++;
	object_script_continue |= 1u;
	probe_y_0_15 = draw_order;
	fetch_x_offset_0_7 = count;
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
	uint32_t boss_appearance_delay = 0, boss_part_table = 0, ignored = 0;

	shared_object = boss;
	OBJECT(boss)->animations = 0x3E9D6u;
	shared_object = boss;
	boss_active = 1u;
	boss_part_table = chief_scalpem_parts_ADDRESS;
	load_object_data_from_table(boss, &boss_appearance_delay, &ignored, &boss_part_table);
	set_object_initial_direction(boss, boss_part_table);
	OBJECT(boss)->sub_step = 0u;
	OBJECT(boss)->state++;
	start_boss_appearance(boss);
	return boss_appearance_delay;
}

/* Triggers a Smith brother's death sequence by decrementing a counter, setting the death animation and
   state, queuing sound effects, and stepping the brother handler. */
void trigger_brother_death(uint32_t brother)
{
	uint8_t sound_byte = 0;
	uint32_t ignored = 0;

	OBJECT(brother)->state--;
	boss_death_cleanup = 1u;
	boss_defeated = 1u;
	scene_step++;
	OBJECT(brother)->action = 4u;
	OBJECT(brother)->step = 0u;
	OBJECT(brother)->link &= 0xFFFFFFu;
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

	if (OBJECT(brother)->action == 1u)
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
