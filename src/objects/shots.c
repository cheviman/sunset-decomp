/**
 *    Name:        objects/shots.c
 *    Description: the bullets, dynamite and other shots
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    09-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Dispatches the shot's environment collision by its sub-state: ground hit, platform collision, or
   explosion hit on an enemy. */
void shot_environment_collision_check(uint16_t y_position, uint32_t tile_number, uint32_t shot, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_new_y_position, uint32_t *p_target_slot)
{
	uint16_t speed = 0, vertical_speed = 0, y_position_2 = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(shot, left_caller);
	if (left_caller != 0u)
		return;
	y_position = (uint16_t)((y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position_2 = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	set_rider_part_priorities_from_map(y_position, y_position_2, tile_number, shot, p_collision_tile, p_collision_distance, p_new_y_position, p_target_slot);
	switch ((uint32_t)(int8_t)OBJECT(shot)->step)
	{
	case 0:
		y_position = (uint16_t)((y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		speed = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_shot_ground_hit(y_position, speed, tile_number, shot, p_collision_tile, p_collision_distance, p_new_y_position, p_target_slot);
		return;
	case 1:
		y_position = (uint16_t)((y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		speed = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		vertical_speed = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_shot_platform_collision(y_position, speed, vertical_speed, tile_number, shot, p_collision_tile, p_collision_distance, p_new_y_position, p_target_slot);
		return;
	case 2:
		y_position = (uint16_t)((y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position_2 = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_explosion_hit_enemy(y_position, y_position_2, tile_number, shot, p_collision_tile, p_collision_distance, p_new_y_position, p_target_slot);
		return;
	}
}

/* Checks the shot against the ground: with none it sets action 7 and stops it, otherwise it snaps it to
   the surface, advances its step, starts animation 5 and bounces it up at speed 0x640 in direction 8
   (mirrored when its angle is negative). */
void check_shot_ground_hit(uint16_t direction, uint16_t speed, uint32_t tile_number, uint32_t shot, uint32_t *p_tile_result, uint32_t *p_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t tile_result = *p_tile_result;
	uint32_t distance = *p_distance;
	uint32_t y_position = *p_y_position;
	uint32_t carry = 0, extend = 0;
	uint32_t object = 0, y_position_2 = 0;

	y_position = (y_position & ~0xFFFFu) | (uint16_t)direction;
	fetch_x_offset_0_7 = y_position;
	y_position_2 = speed;
	check_sprite_collision(tile_number, shot, 0u, &tile_result, &distance, &y_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = tile_result;
	if (carry == 0u)
	{
		OBJECT(shot)->action = 7u;
		OBJECT(shot)->step = 0u;
		OBJECT(shot)->x_acceleration = 0;
		OBJECT(shot)->x_speed = 0;
		OBJECT(shot)->y_acceleration = 0;
		OBJECT(shot)->y_speed = 0;
	}
	else
	{
		OBJECT(shot)->step++;
		OBJECT(shot)->y += (distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(shot)->animation = 5u;
		OBJECT(shot)->animation_flags = 0u;
		tile_result = (tile_result & ~0xFFu) | 8u;
		if ((int8_t)OBJECT(shot)->angle < 0)
			tile_result = (tile_result & ~0xFFu) | (uint8_t)(0u - tile_result);
		OBJECT(shot)->x_acceleration = 0;
		OBJECT(shot)->y_acceleration = -0x40;
		distance = (distance & ~0xFFFFu) | 0x640u;
		ground_distance_0_7 = distance;
		object = shot;
		y_position = set_sprite_direction_vector((uint8_t)tile_result, (uint16_t)distance, object);
	}
	*p_tile_result = tile_result;
	*p_distance = distance;
	*p_y_position = y_position;
}

/* While the shot is falling (y_speed negative, capped at minus 0x700), checks the ground at its
   position: a wall tile of kind 3 stops its x_speed, and on landing it snaps to the surface, stops all
   movement, advances its step and sets flag 0x40 (stop drifting) on the part two slots on. */
void check_shot_platform_collision(uint16_t direction, uint16_t speed, uint16_t vertical_speed, uint32_t tile_number, uint32_t shot, uint32_t *p_tile_result, uint32_t *p_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t tile_result = *p_tile_result;
	uint32_t distance = *p_distance;
	uint32_t y_position = *p_y_position;
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, vertical_speed_snapshot = 0, y_position_2 = 0;
	uint16_t stack = 0;

	if (OBJECT(shot)->y_speed < -0x700)
	{
		OBJECT(shot)->y_speed = -0x700;
		OBJECT(shot)->y_acceleration = 0;
	}
	if (OBJECT(shot)->y_speed < 0)
	{
		vertical_speed_snapshot = vertical_speed;
		fetch_x_offset_0_7 = vertical_speed_snapshot;
		y_position_2 = (uint16_t)tile_number;
		check_sprite_collision(tile_number, shot, 0u, &tile_result, &distance, &vertical_speed_snapshot, &y_position_2, &ignored, &carry, &extend);
		if (carry && (uint8_t)tile_result == 3u)
			OBJECT(shot)->x_speed = 0;
		y_position = (uint16_t)direction;
		fetch_x_offset_0_7 = y_position;
		y_position_2 = speed;
		probe_tile_number_8_15 = tile_number;
		check_sprite_collision(tile_number, shot, 0u, &tile_result, &distance, &y_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = tile_result;
		if (carry)
		{
			if ((uint8_t)probe_tile_kind_0_15 != 3u)
			{
				OBJECT(shot)->y += (distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				OBJECT(shot)->x_acceleration = 0;
				OBJECT(shot)->x_speed = 0;
				OBJECT(shot)->y_acceleration = 0;
				OBJECT(shot)->y_speed = 0;
				OBJECT(shot)->step++;
				OBJECT(shot + 0x100u)->flags |= 0x40u;
			}
			else
			{
				stack = (distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				y_position = (uint16_t)direction;
				fetch_x_offset_0_7 = y_position;
				y_position_2 = (uint16_t)(speed - 8u);
				probe_tile_number_8_15 = tile_number;
				check_sprite_collision(tile_number, shot, 0u, &tile_result, &distance, &y_position, &y_position_2, p_target_slot, &carry, &extend);
				probe_tile_kind_0_15 = tile_result;
				if (carry == 0u || (uint8_t)probe_tile_kind_0_15 != 3u)
				{
					distance = (distance & ~0xFFFFu) | stack;
					ground_distance_0_7 = distance;
					OBJECT(shot)->y += (distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					OBJECT(shot)->x_acceleration = 0;
					OBJECT(shot)->x_speed = 0;
					OBJECT(shot)->y_acceleration = 0;
					OBJECT(shot)->y_speed = 0;
					OBJECT(shot)->step++;
					OBJECT(shot + 0x100u)->flags |= 0x40u;
				}
				else
				{
					distance = (distance & ~0xFFFFu) | stack;
					ground_distance_0_7 = distance;
				}
			}
		}
	}
	*p_tile_result = tile_result;
	*p_distance = distance;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Checks the enemy against the ground; with none it sets action 7 and stops it, otherwise it snaps it to
   the surface and sets its action by the tile kind: the special state for kind 8, action 0xF for kind 4
   and action 0xE for the rest. */
void check_explosion_hit_enemy(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_result_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t result_y_position = 0, y_position_2 = 0;

	result_y_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = result_y_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_collision_distance, &result_y_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		OBJECT(enemy)->action = 7u;
		OBJECT(enemy)->step = 0u;
		OBJECT(enemy)->x_acceleration = 0;
		OBJECT(enemy)->x_speed = 0;
		OBJECT(enemy)->y_acceleration = 0;
		OBJECT(enemy)->y_speed = 0;
	}
	else
	{
		OBJECT(enemy)->y += (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
		{
		case 8:
			enemy_set_special_state(enemy);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 5:
		case 6:
		case 7:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_enemy_action_fourteen(enemy);
			break;
		case 4:
			set_enemy_type_fifteen(enemy);
			break;
		}
	}
	*p_result_y_position = (*p_result_y_position & 0xFFFF0000u) | (result_y_position & 0xFFFFu);
}

/* Sets the object's action to 0xE, resets its step to 0 and stops all its movement. */
void set_enemy_action_fourteen(uint32_t object)
{
	OBJECT(object)->action = 0xEu;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Sets the object's action to 0xF, resets its step to 0 and stops all its movement. */
void set_enemy_type_fifteen(uint32_t object)
{
	OBJECT(object)->action = 0xFu;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Checks for a light explosion's map collision then dispatches to the light hit, platform drift, or
   damage check based on the enemy's hit phase. */
void check_light_explosion_hit(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_result_y_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_result_y_position, p_target_slot);
	switch ((uint32_t)(int8_t)OBJECT(enemy)->step)
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_explosion_hit_enemy_light(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_result_y_position, p_target_slot);
		return;
	case 1:
		check_shot_platform_drift(x_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_result_y_position, p_target_slot);
		return;
	case 2:
		check_explosion_damage(x_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_result_y_position, p_target_slot);
		return;
	}
}

/* Checks for a sprite collision and on a hit launches the enemy upward at speed 0x640 in a direction
   derived from the collision tile, facing left or right. */
void check_explosion_hit_enemy_light(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_result_y_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t collision_distance = *p_collision_distance;
	uint32_t result_y_position = *p_result_y_position;
	uint32_t carry = 0, extend = 0;
	uint32_t object = 0, y_position_2 = 0;

	result_y_position = (result_y_position & ~0xFFFFu) | (uint16_t)x_position;
	fetch_x_offset_0_7 = result_y_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, &collision_tile, &collision_distance, &result_y_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = collision_tile;
	if (carry == 0u)
	{
		OBJECT(enemy)->action = 7u;
		OBJECT(enemy)->step = 0u;
		OBJECT(enemy)->x_acceleration = 0;
		OBJECT(enemy)->x_speed = 0;
		OBJECT(enemy)->y_acceleration = 0;
		OBJECT(enemy)->y_speed = 0;
	}
	else
	{
		OBJECT(enemy)->step++;
		OBJECT(enemy)->y += (collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(enemy)->animation = 0x16u;
		OBJECT(enemy)->animation_flags = 0u;
		collision_tile = (collision_tile & ~0xFFu) | 8u;
		if ((int8_t)OBJECT(enemy)->angle < 0)
			collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
		OBJECT(enemy)->x_acceleration = 0;
		OBJECT(enemy)->y_acceleration = -0x40;
		collision_distance = (collision_distance & ~0xFFFFu) | 0x640u;
		ground_distance_0_7 = collision_distance;
		object = enemy;
		result_y_position = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)collision_distance, object);
	}
	*p_collision_tile = collision_tile;
	*p_collision_distance = collision_distance;
	*p_result_y_position = result_y_position;
}

/* Applies enemy drift then checks whether the shot collides with a platform or solid tile and adjusts
   its position accordingly. */
void check_shot_platform_drift(uint16_t direction, uint32_t tile_number, uint32_t shot, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t y_position = *p_y_position;
	uint16_t speed = 0, vertical_speed = 0;

	update_enemy_drift(shot);
	direction = (uint16_t)((direction & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	speed = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	vertical_speed = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
	tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	check_shot_platform_collision(direction, speed, vertical_speed, tile_number, shot, p_collision_tile, p_collision_distance, &y_position, p_target_slot);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Unless flag 0x40 of the part two slots on blocks it, moves that part's sprite_x and sprite_y by minus
   the scroll movement of layer A, or of layer B when the object's contact_mask bit 0x20 is set, so the
   enemy's sprite follows the scrolling layer. */
void update_enemy_drift(uint32_t object)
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

/* Checks whether an explosion at the given position hits an enemy, updating the enemy's hit state or
   resetting its animation fields. */
void check_explosion_damage(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_result_y_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t collision_y_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	check_explosion_hit_enemy(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, &collision_y_position, p_target_slot);
	*p_result_y_position = (*p_result_y_position & 0xFFFF0000u) | (collision_y_position & 0xFFFFu);
}

/* Checks for a heavy explosion's map collision then dispatches to the heavy hit, foot ground, or body
   hit check based on the enemy's hit phase. */
void check_heavy_explosion_hit(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_result_y_position, uint32_t *p_target_slot)
{
	uint16_t new_y = 0, old_x = 0, y = 0, y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_result_y_position, p_target_slot);
	switch ((uint32_t)(int8_t)OBJECT(enemy)->step)
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_explosion_hit_enemy_heavy(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_result_y_position, p_target_slot);
		return;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		new_y = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		old_x = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_enemy_foot_ground(x_position, new_y, old_x, tile_number, enemy, p_collision_tile, p_collision_distance, p_result_y_position, p_target_slot);
		return;
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_enemy_body_hit(x_position, y, tile_number, enemy, p_collision_tile, p_collision_distance, p_result_y_position, p_target_slot);
		return;
	}
}

/* Checks for a sprite collision and on a hit launches the enemy upward at speed 0x480 in a direction
   derived from the collision tile, facing left or right. */
void check_explosion_hit_enemy_heavy(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_result_y_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t collision_distance = *p_collision_distance;
	uint32_t result_y_position = *p_result_y_position;
	uint32_t carry = 0, extend = 0;
	uint32_t object = 0, y_position_2 = 0;

	result_y_position = (result_y_position & ~0xFFFFu) | (uint16_t)x_position;
	fetch_x_offset_0_7 = result_y_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, &collision_tile, &collision_distance, &result_y_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = collision_tile;
	if (carry == 0u)
	{
		OBJECT(enemy)->action = 7u;
		OBJECT(enemy)->step = 0u;
		OBJECT(enemy)->x_acceleration = 0;
		OBJECT(enemy)->x_speed = 0;
		OBJECT(enemy)->y_acceleration = 0;
		OBJECT(enemy)->y_speed = 0;
	}
	else
	{
		OBJECT(enemy)->step++;
		OBJECT(enemy)->y += (collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(enemy)->animation = 6u;
		OBJECT(enemy)->animation_flags = 0u;
		collision_tile = (collision_tile & ~0xFFu) | 0xCu;
		if ((int8_t)OBJECT(enemy)->angle < 0)
			collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
		OBJECT(enemy)->x_acceleration = 0;
		OBJECT(enemy)->y_acceleration = -0x40;
		collision_distance = (collision_distance & ~0xFFFFu) | 0x480u;
		ground_distance_0_7 = collision_distance;
		object = enemy;
		result_y_position = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)collision_distance, object);
	}
	*p_collision_tile = collision_tile;
	*p_collision_distance = collision_distance;
	*p_result_y_position = result_y_position;
}

/* While the enemy is falling (y_speed negative, capped at minus 0x700), checks the ground at its feet: a
   wall tile of kind 3 stops its x_speed, and on landing it snaps to the surface, stops all movement and
   advances its step. */
void check_enemy_foot_ground(uint16_t new_x, uint16_t new_y, uint16_t old_x, uint32_t tile_number, uint32_t enemy, uint32_t *p_tile, uint32_t *p_distance, uint32_t *p_final_y, uint32_t *p_target_slot)
{
	uint32_t tile = *p_tile;
	uint32_t distance = *p_distance;
	uint32_t final_y = *p_final_y;
	uint32_t carry = 0, extend = 0;
	uint32_t horizontal_offset_snapshot = 0, ignored = 0, y_position = 0;
	uint16_t stack = 0;

	if (OBJECT(enemy)->y_speed < -0x700)
	{
		OBJECT(enemy)->y_speed = -0x700;
		OBJECT(enemy)->y_acceleration = 0;
	}
	if (OBJECT(enemy)->y_speed < 0)
	{
		horizontal_offset_snapshot = old_x;
		fetch_x_offset_0_7 = horizontal_offset_snapshot;
		y_position = (uint16_t)tile_number;
		check_sprite_collision(tile_number, enemy, 0u, &tile, &distance, &horizontal_offset_snapshot, &y_position, &ignored, &carry, &extend);
		if (carry && (uint8_t)tile == 3u)
			OBJECT(enemy)->x_speed = 0;
		final_y = (uint16_t)new_x;
		fetch_x_offset_0_7 = final_y;
		y_position = new_y;
		probe_tile_number_8_15 = tile_number;
		check_sprite_collision(tile_number, enemy, 0u, &tile, &distance, &final_y, &y_position, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = tile;
		if (carry)
		{
			if ((uint8_t)probe_tile_kind_0_15 != 3u)
			{
				OBJECT(enemy)->y += (distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				OBJECT(enemy)->x_acceleration = 0;
				OBJECT(enemy)->x_speed = 0;
				OBJECT(enemy)->y_acceleration = 0;
				OBJECT(enemy)->y_speed = 0;
				OBJECT(enemy)->step++;
			}
			else
			{
				stack = (distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				final_y = (uint16_t)new_x;
				fetch_x_offset_0_7 = final_y;
				y_position = (uint16_t)(new_y - 8u);
				probe_tile_number_8_15 = tile_number;
				check_sprite_collision(tile_number, enemy, 0u, &tile, &distance, &final_y, &y_position, p_target_slot, &carry, &extend);
				probe_tile_kind_0_15 = tile;
				if (carry == 0u || (uint8_t)probe_tile_kind_0_15 != 3u)
				{
					distance = (distance & ~0xFFFFu) | stack;
					ground_distance_0_7 = distance;
					OBJECT(enemy)->y += (distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					OBJECT(enemy)->x_acceleration = 0;
					OBJECT(enemy)->x_speed = 0;
					OBJECT(enemy)->y_acceleration = 0;
					OBJECT(enemy)->y_speed = 0;
					OBJECT(enemy)->step++;
				}
				else
				{
					distance = (distance & ~0xFFFFu) | stack;
					ground_distance_0_7 = distance;
				}
			}
		}
	}
	*p_tile = tile;
	*p_distance = distance;
	*p_final_y = (*p_final_y & 0xFFFF0000u) | (final_y & 0xFFFFu);
}

/* Checks the enemy's body for a surface hit, resets its state when no hit is found, or changes its type
   based on the tile. */
void check_enemy_body_hit(uint16_t x, uint16_t y, uint32_t tile_number, uint32_t enemy, uint32_t *p_tile, uint32_t *p_distance, uint32_t *p_final_y, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t final_y = 0, y_position = 0;

	final_y = (uint16_t)x;
	fetch_x_offset_0_7 = final_y;
	y_position = y;
	check_sprite_collision(tile_number, enemy, 0u, p_tile, p_distance, &final_y, &y_position, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_tile;
	if (carry == 0u)
	{
		OBJECT(enemy)->action = 7u;
		OBJECT(enemy)->step = 0u;
		OBJECT(enemy)->x_acceleration = 0;
		OBJECT(enemy)->x_speed = 0;
		OBJECT(enemy)->y_acceleration = 0;
		OBJECT(enemy)->y_speed = 0;
	}
	else
	{
		OBJECT(enemy)->y += (*p_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
		{
		case 8:
			enemy_set_special_state(enemy);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 5:
		case 6:
		case 7:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_enemy_action_fourteen(enemy);
			break;
		case 4:
			set_enemy_type_fifteen(enemy);
			break;
		}
	}
	*p_final_y = (*p_final_y & 0xFFFF0000u) | (final_y & 0xFFFFu);
}

/* Disables the object five slots on (offset 0x280) from the boss when it holds part_animation 6 and is
   active: its part_animation, flags and contact_mask are cleared. */
void clear_boss_projectile_type_a(uint32_t object)
{
	uint32_t object_2 = 0;

	object_2 = object + 0x280u;
	if (OBJECT(object_2)->part_animation == 6u)
	{
		if (OBJECT(object_2)->flags != 0u)
		{
			OBJECT(object_2)->part_animation = 0u;
			OBJECT(object_2)->flags = 0u;
			OBJECT(object_2)->contact_mask = 0u;
		}
	}
}

/* Disables the object three slots on (offset 0x180) from the boss when it holds part_animation 8 and is
   active: its part_animation, flags and contact_mask are cleared. */
void clear_boss_projectile_type_b(uint32_t object)
{
	uint32_t object_2 = 0;

	object_2 = object + 0x180u;
	if (OBJECT(object_2)->part_animation == 8u && OBJECT(object_2)->flags != 0u)
	{
		OBJECT(object_2)->part_animation = 0u;
		OBJECT(object_2)->flags = 0u;
		OBJECT(object_2)->contact_mask = 0u;
	}
}

/* Finds a free slot in the boss's projectile group, loads sprite data into it, positions it relative to
   the boss with a directional offset, and initialises its state as a new projectile. */
void spawn_boss_projectile_attack(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count, uint32_t *p_projectile)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t no_free_slot = 0;
	uint16_t facing_offset = 0, x = 0, y = 0;
	uint32_t boss_object = 0, object = 0, object_2 = 0, sprite_data_source = 0;
	uint32_t stack = 0;

	find_free_boss_part_slot(boss, p_count, &object, &no_free_slot);
	if (no_free_slot == 0u)
	{
		clear_object_block(object);
		stack = boss;
		boss_object = object;
		sprite_data_source = sprite_stream_0674da_ADDRESS;
		load_boss_sprite_data(boss_object, sprite_data_source, &sprite_index, p_sprite_flags);
		object_2 = stack;
		x = OBJECT(object_2)->x;
		y = OBJECT(object_2)->y;
		facing_offset = 8u;
		second_probe_x_0_15 = 8u;
		if ((OBJECT(object_2)->health & 0x10u) == 0u)
		{
			facing_offset = (uint16_t)(0u - facing_offset);
			second_probe_x_0_15 = facing_offset;
		}
		OBJECT(object)->x = x + facing_offset;
		OBJECT(object)->y = y;
		OBJECT(object)->flags = 0x91u;
		OBJECT(object)->sprite_zoom_y = 0x40u;
		OBJECT(object)->sprite_zoom_x = 0x40u;
		OBJECT(object)->part_animation = 1u;
		OBJECT(object)->parts = 1u;
		OBJECT(object)->draw_order = OBJECT(object_2)->draw_order;
	}
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
	*p_projectile = object;
}

/* When the boss state is below six, clears a projectile slot, checks the screen boundary, and positions
   a boss projectile relative to the boss. */
void spawn_boss_projectile_type_a(uint32_t boss, uint32_t *p_tile_value, uint32_t *p_sprite_flags, uint32_t *p_threshold, uint32_t *p_screen_y, uint32_t *p_offset, uint32_t *p_projectile)
{
	uint32_t tile_value = *p_tile_value;
	uint32_t threshold = *p_threshold;
	uint32_t screen_y = *p_screen_y;
	uint32_t offset = *p_offset;
	uint32_t projectile = *p_projectile;
	uint32_t carry = 0;
	uint32_t sprite_data = 0;

	if (OBJECT(boss)->parts < 6u)
	{
		projectile = boss + 0x280u;
		clear_object_block(projectile);
		OBJECT(projectile)->sprite_zoom_y = 0x40u;
		OBJECT(projectile)->sprite_zoom_x = 0x40u;
		OBJECT(projectile)->part_animation = 6u;
		screen_y = 0u;
		fetch_x_offset_0_7 = 0u;
		offset = OBJECT(boss + 0x80u)->tile_position;
		check_screen_boundary(boss, &tile_value, &threshold, &screen_y, &offset, &carry);
		probe_tile_number_8_15 = tile_value;
		if (carry)
		{
			OBJECT(boss + 0x80u)->box_offset_y = (tile_value & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
			OBJECT(boss)->terrain_flags = (tile_value & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
			OBJECT(projectile)->link &= 0xFFFFu;
			OBJECT(projectile)->link = (OBJECT(projectile)->link & 0xFFFF0000u) | 0x18u;
			sprite_data = sprite_stream_0678a8_ADDRESS;
			position_boss_projectile_relative(boss, sprite_data, projectile, &tile_value, p_sprite_flags);
		}
		else
		{
			OBJECT(projectile)->link = (OBJECT(projectile)->link & 0xFFFFu) | 0x280000u;
			OBJECT(projectile)->link = (OBJECT(projectile)->link & 0xFFFF0000u) | 0x18u;
			sprite_data = sprite_stream_0676cc_ADDRESS;
			position_boss_projectile_relative(boss, sprite_data, projectile, &tile_value, p_sprite_flags);
		}
	}
	*p_tile_value = tile_value;
	*p_threshold = (*p_threshold & 0xFFFF0000u) | (threshold & 0xFFFFu);
	*p_screen_y = (*p_screen_y & 0xFFFF0000u) | (screen_y & 0xFFFFu);
	*p_offset = (*p_offset & 0xFFFF0000u) | (offset & 0xFFFFu);
	*p_projectile = projectile;
}

/* When the boss state is below four, clears a projectile slot with larger dimensions, checks the screen
   boundary, and positions a boss projectile relative to the boss. */
void spawn_boss_projectile_type_b(uint32_t boss, uint32_t *p_tile_value, uint32_t *p_sprite_flags, uint32_t *p_threshold, uint32_t *p_screen_y, uint32_t *p_offset, uint32_t *p_projectile)
{
	uint32_t threshold = *p_threshold;
	uint32_t screen_y = *p_screen_y;
	uint32_t offset = *p_offset;
	uint32_t projectile = *p_projectile;
	uint32_t carry = 0;
	uint32_t sprite_data = 0;

	if (OBJECT(boss)->parts < 4u)
	{
		projectile = boss + 0x180u;
		clear_object_block(projectile);
		OBJECT(projectile)->part_animation = 8u;
		screen_y = 0u;
		fetch_x_offset_0_7 = 0u;
		offset = 0xFFE7u;
		check_screen_boundary(boss, p_tile_value, &threshold, &screen_y, &offset, &carry);
		probe_tile_number_8_15 = *p_tile_value;
		if (carry)
		{
			OBJECT(projectile)->link &= 0xFFFFu;
			OBJECT(projectile)->link = (OBJECT(projectile)->link & 0xFFFF0000u) | 0xBu;
			OBJECT(projectile)->sprite_zoom_y = 0x50u;
			OBJECT(projectile)->sprite_zoom_x = 0x50u;
			sprite_data = sprite_stream_0678a8_ADDRESS;
			position_boss_projectile_relative(boss, sprite_data, projectile, p_tile_value, p_sprite_flags);
		}
		else
		{
			OBJECT(projectile)->link = (OBJECT(projectile)->link & 0xFFFFu) | 0x40000u;
			OBJECT(projectile)->link = (OBJECT(projectile)->link & 0xFFFF0000u) | 0xBu;
			OBJECT(projectile)->sprite_zoom_y = 0x40u;
			OBJECT(projectile)->sprite_zoom_x = 0x40u;
			sprite_data = sprite_stream_0676cc_ADDRESS;
			position_boss_projectile_relative(boss, sprite_data, projectile, p_tile_value, p_sprite_flags);
		}
	}
	*p_threshold = (*p_threshold & 0xFFFF0000u) | (threshold & 0xFFFFu);
	*p_screen_y = (*p_screen_y & 0xFFFF0000u) | (screen_y & 0xFFFFu);
	*p_offset = (*p_offset & 0xFFFF0000u) | (offset & 0xFFFFu);
	*p_projectile = projectile;
}

/* Loads sprite data into a projectile slot and positions it relative to the boss's current coordinates,
   then sets its state and links it back to the boss object. */
void position_boss_projectile_relative(uint32_t boss, uint32_t sprite_data, uint32_t projectile, uint32_t *p_sprite_index, uint32_t *p_sprite_flags)
{
	uint32_t sprite_index = *p_sprite_index;
	uint16_t x = 0, y = 0;
	uint32_t boss_object = 0, object = 0;
	uint32_t stack = 0;

	stack = boss;
	boss_object = projectile;
	load_boss_sprite_data(boss_object, sprite_data, &sprite_index, p_sprite_flags);
	object = stack;
	x = (uint16_t)(OBJECT(object)->x - (uint16_t)(OBJECT(projectile)->link >> 16u));
	y = (uint16_t)(OBJECT(object)->y - (uint16_t)OBJECT(projectile)->link);
	OBJECT(projectile)->x = x;
	OBJECT(projectile)->y = y;
	OBJECT(projectile)->flags = 0x81u;
	OBJECT(projectile)->parts = 1u;
	OBJECT(projectile)->draw_order = OBJECT(object)->draw_order;
	OBJECT(projectile)->source = object;
	probe_x_8_15 = x;
	probe_y_0_15 = y & 0xFFu;
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
}

/* Spawns a boss projectile at the boss's position, loads its sprite data, offsets its position by the
   facing direction, and sets it active. */
void spawn_boss_projectile(uint8_t x_high_byte, uint16_t y_high_byte, uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count, uint32_t *p_projectile_slot)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t no_free_slot = 0;
	uint16_t facing_offset = 0, vertical_position_offset = 0, x = 0;
	uint32_t boss_object = 0, object = 0, object_2 = 0, sprite_data_source = 0;
	uint32_t stack = 0;

	find_free_boss_part_slot(boss, p_count, &object, &no_free_slot);
	if (no_free_slot == 0u)
	{
		clear_object_block(object);
		OBJECT(object)->y = (y_high_byte & ~0xFFu) | (probe_y_0_15 & 0xFFu);
		OBJECT(object)->sprite_zoom_y = x_high_byte | (probe_x_8_15 & 0xFF00u);
		OBJECT(object)->sprite_zoom_x = x_high_byte | (probe_x_8_15 & 0xFF00u);
		stack = boss;
		boss_object = object;
		sprite_data_source = sprite_stream_0674fc_ADDRESS;
		load_boss_sprite_data(boss_object, sprite_data_source, &sprite_index, p_sprite_flags);
		object_2 = stack;
		x = OBJECT(object_2)->x;
		vertical_position_offset = OBJECT(object_2)->y;
		facing_offset = 4u;
		second_probe_x_0_15 = 4u;
		if ((OBJECT(object_2)->health & 0x10u) == 0u)
		{
			facing_offset = (uint16_t)(0u - facing_offset);
			second_probe_x_0_15 = facing_offset;
		}
		x += facing_offset;
		probe_x_8_15 = x;
		OBJECT(object)->x = x;
		vertical_position_offset += OBJECT(object_2 + 0x80u)->tile_position;
		probe_y_0_15 = vertical_position_offset;
		OBJECT(object)->y += vertical_position_offset;
		OBJECT(object)->flags = 0x91u;
		OBJECT(object)->part_animation = 2u;
		OBJECT(object)->parts = 1u;
		OBJECT(object)->draw_order = OBJECT(object_2)->draw_order;
	}
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
	*p_projectile_slot = object;
}

/* Spawns a second type of boss projectile, copying the boss's direction byte, loading its sprite data,
   and offsetting its position by the facing direction. */
void spawn_boss_projectile_type2(uint8_t x_high_byte, uint16_t y_high_byte, uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count, uint32_t *p_projectile_slot)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t no_free_slot = 0;
	uint16_t facing_offset = 0, x = 0, y = 0;
	uint32_t boss_object = 0, object = 0, object_2 = 0, sprite_data_source = 0;
	uint32_t stack = 0;

	find_free_boss_part_slot(boss, p_count, &object, &no_free_slot);
	if (no_free_slot == 0u)
	{
		clear_object_block(object);
		OBJECT(object)->sprite_flags = (uint8_t)OBJECT(boss)->health;
		OBJECT(object)->y = y_high_byte;
		OBJECT(object)->sprite_zoom_y = x_high_byte | (probe_x_8_15 & 0xFF00u);
		OBJECT(object)->sprite_zoom_x = x_high_byte | (probe_x_8_15 & 0xFF00u);
		stack = boss;
		boss_object = object;
		sprite_data_source = boss_projectile_type_two_stream_ADDRESS;
		load_boss_sprite_data(boss_object, sprite_data_source, &sprite_index, p_sprite_flags);
		object_2 = stack;
		x = OBJECT(object_2)->x;
		y = OBJECT(object_2)->y;
		facing_offset = 0xCu;
		second_probe_x_0_15 = 0xCu;
		if ((OBJECT(object_2)->health & 0x10u) == 0u)
		{
			facing_offset = (uint16_t)(0u - facing_offset);
			second_probe_x_0_15 = facing_offset;
		}
		x += facing_offset;
		probe_x_8_15 = x;
		OBJECT(object)->x = x;
		OBJECT(object)->y += y + OBJECT(object_2 + 0x80u)->tile_position;
		OBJECT(object)->flags = 0x91u;
		OBJECT(object)->part_animation = 3u;
		OBJECT(object)->parts = 1u;
		OBJECT(object)->draw_order = OBJECT(object_2)->draw_order;
	}
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
	*p_projectile_slot = object;
}

/* Scans the boss's three part slots (offsets 0x280, 0x200 and 0x180) for one whose flags are zero,
   returning its address and the remaining count, and sets no_free_slot when none is free. */
void find_free_boss_part_slot(uint32_t group, uint32_t *p_count, uint32_t *p_found_slot, uint32_t *p_no_free_slot)
{
	uint32_t no_free_slot = *p_no_free_slot;
	uint32_t count = 0, object = 0;
	uint16_t slots_remaining = 0;

	count = 2u;
	object = group + 0x280u;
	for (;;)
	{
		no_free_slot = 0u;
		if (OBJECT(object)->flags == 0u)
			break;
		object -= 0x80u;
		slots_remaining = count - 1u;
		count = slots_remaining;
		if (slots_remaining == 0xFFFFu)
		{
			no_free_slot = 1u;
			break;
		}
	}
	*p_count = count;
	*p_found_slot = object;
	*p_no_free_slot = no_free_slot;
}

/* Spawns a boss explosion effect at the boss's position, choosing the sprite stream by the boss's facing
   direction, and sets its velocity and position offsets. */
void spawn_boss_explosion(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_explosion_slot)
{
	uint16_t sprite_index = (uint16_t)*p_sprite_index;
	uint32_t no_free_slot = 0;
	uint16_t facing_offset = 0, x = 0, y = 0;
	uint32_t boss_object = 0, ignored = 0, ignored_2 = 0, object = 0, object_2 = 0, sprite_data_source = 0;
	uint32_t stack = 0;

	find_free_boss_part_slot(boss, &ignored, &object, &no_free_slot);
	if (no_free_slot == 0u)
	{
		clear_object_block(object);
		stack = boss;
		sprite_data_source = boss_explosion_stream_ADDRESS;
		if ((OBJECT(boss)->health & 0x10u) != 0u)
			sprite_data_source = boss_explosion_stream_mid_loop_entry_ADDRESS;
		boss_object = object;
		load_boss_sprite_data(boss_object, sprite_data_source, &ignored_2, p_sprite_flags);
		object_2 = stack;
		x = OBJECT(object_2)->x;
		y = OBJECT(object_2)->y;
		facing_offset = 0x14u;
		second_probe_x_0_15 = 0x14u;
		sprite_index = 0xFC00u;
		probe_tile_number_8_15 = 0xFC00u;
		if ((OBJECT(object_2)->health & 0x10u) == 0u)
		{
			facing_offset = (uint16_t)(0u - facing_offset);
			second_probe_x_0_15 = facing_offset;
			sprite_index = (uint16_t)(0u - sprite_index);
			probe_tile_number_8_15 = sprite_index;
		}
		OBJECT(object)->x = x + facing_offset;
		OBJECT(object)->y = y + 0x17u;
		OBJECT(object)->flags = 0x91u;
		OBJECT(object)->sprite_zoom_y = 0x40u;
		OBJECT(object)->sprite_zoom_x = 0x40u;
		OBJECT(object)->part_animation = 4u;
		OBJECT(object)->parts = 1u;
		OBJECT(object)->draw_order = 8u;
		OBJECT(object)->x_speed = sprite_index;
		OBJECT(object)->y_acceleration = -0x40;
		OBJECT(object)->y_speed = 0x200;
		OBJECT(object)->start_health = OBJECT(object_2)->y - 0x21u;
	}
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | sprite_index;
	*p_explosion_slot = object;
}

/* Finds a free projectile slot in the boss group, loads the boss sprite data into it, sets its position
   below the boss, plays a sound, and returns the slot. */
void spawn_boss_projectile_slot(uint32_t boss_object, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_projectile_slot, uint32_t *p_no_free_slot)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t no_free_slot = *p_no_free_slot;
	uint8_t sound_byte = 0;
	uint16_t y = 0;
	uint32_t ignored = 0, object = 0, object_2 = 0, sprite_data_source = 0;
	uint32_t stack = 0, stack_8 = 0;

	find_free_boss_part_slot(boss_object, &ignored, &object, &no_free_slot);
	if (no_free_slot == 0u)
	{
		clear_object_block(object);
		stack_8 = boss_object;
		stack = object;
		sprite_data_source = boss_projectile_slot_stream_ADDRESS;
		boss_object = object;
		load_boss_sprite_data(boss_object, sprite_data_source, &sprite_index, p_sprite_flags);
		sound_byte = 0x3Bu;
		queue_or_play_sound(sound_byte, object);
		object_2 = stack_8;
		object = stack;
		y = OBJECT(object_2)->y;
		OBJECT(object)->x = OBJECT(object_2)->x;
		OBJECT(object)->y = y + 0x18u;
		OBJECT(object)->flags = 0x91u;
		OBJECT(object)->sprite_zoom_y = 0x40u;
		OBJECT(object)->sprite_zoom_x = 0x40u;
		OBJECT(object)->part_animation = 4u;
		OBJECT(object)->parts = 1u;
		OBJECT(object)->draw_order = 8u;
		OBJECT(object)->state = 1u;
		no_free_slot = 0u;
	}
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
	*p_projectile_slot = object;
	*p_no_free_slot = no_free_slot;
}
