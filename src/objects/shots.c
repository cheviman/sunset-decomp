/**
 *    Name:        objects/shots.c
 *    Description: the bullets, dynamite and other shots
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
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
	y_position = (uint16_t)((y_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position_2 = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(y_position, y_position_2, tile_number, shot, p_collision_tile, p_collision_distance, p_new_y_position, p_target_slot);
	switch ((uint32_t)(int8_t)io_read8(shot + 0x73u))
	{
	case 0:
		y_position = (uint16_t)((y_position & ~0xFF00u) | (r65 & 0xFF00u));
		speed = (uint16_t)(r67 & 0xFFFFu);
		check_shot_ground_hit(y_position, speed, tile_number, shot, p_collision_tile, p_collision_distance, p_new_y_position, p_target_slot);
		return;
	case 1:
		y_position = (uint16_t)((y_position & ~0xFF00u) | (r65 & 0xFF00u));
		speed = (uint16_t)(r67 & 0xFFFFu);
		vertical_speed = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		check_shot_platform_collision(y_position, speed, vertical_speed, tile_number, shot, p_collision_tile, p_collision_distance, p_new_y_position, p_target_slot);
		return;
	case 2:
		y_position = (uint16_t)((y_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position_2 = (uint16_t)(r67 & 0xFFFFu);
		check_explosion_hit_enemy(y_position, y_position_2, tile_number, shot, p_collision_tile, p_collision_distance, p_new_y_position, p_target_slot);
		return;
	}
}

/* Checks if the shot hits the ground and resets its velocity or bounces it upward using
   set_sprite_direction_vector. */
void check_shot_ground_hit(uint16_t direction, uint16_t speed, uint32_t tile_number, uint32_t shot, uint32_t *p_tile_result, uint32_t *p_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t tile_result = *p_tile_result;
	uint32_t distance = *p_distance;
	uint32_t y_position = *p_y_position;
	uint32_t carry = 0, extend = 0;
	uint32_t object = 0, y_position_2 = 0;

	y_position = (y_position & ~0xFFFFu) | (uint16_t)direction;
	r82 = y_position;
	y_position_2 = speed;
	check_sprite_collision(tile_number, shot, 0u, &tile_result, &distance, &y_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = tile_result;
	if (carry == 0u)
	{
		io_write8(shot + 0x2Au, 7u);
		io_write8(shot + 0x73u, 0u);
		io_write16(shot + 0x7Au, 0u);
		io_write16(shot + 0x78u, 0u);
		io_write16(shot + 0x7Eu, 0u);
		io_write16(shot + 0x7Cu, 0u);
	}
	else
	{
		io_write8(shot + 0x73u, io_read8(shot + 0x73u) + 1u);
		io_write16(shot + 0x54u, io_read16(shot + 0x54u) + ((distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(shot + 0x13u, 5u);
		io_write8(shot + 0x16u, 0u);
		tile_result = (tile_result & ~0xFFu) | 8u;
		if ((int8_t)io_read8(shot + 0x26u) < 0)
			tile_result = (tile_result & ~0xFFu) | (uint8_t)(0u - tile_result);
		io_write16(shot + 0x7Au, 0u);
		io_write16(shot + 0x7Eu, 0xFFC0u);
		distance = (distance & ~0xFFFFu) | 0x640u;
		r79 = distance;
		object = shot;
		y_position = set_sprite_direction_vector((uint8_t)tile_result, (uint16_t)distance, object);
	}
	*p_tile_result = tile_result;
	*p_distance = distance;
	*p_y_position = y_position;
}

/* Checks if the shot collides with a platform or solid tile and adjusts its velocity or bounces it
   upward. */
void check_shot_platform_collision(uint16_t direction, uint16_t speed, uint16_t vertical_speed, uint32_t tile_number, uint32_t shot, uint32_t *p_tile_result, uint32_t *p_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t tile_result = *p_tile_result;
	uint32_t distance = *p_distance;
	uint32_t y_position = *p_y_position;
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, ignored = 0, y_position_2 = 0;
	uint16_t stack = 0;

	if ((int16_t)io_read16(shot + 0x7Cu) < -0x700)
	{
		io_write16(shot + 0x7Cu, 0xF900u);
		io_write16(shot + 0x7Eu, 0u);
	}
	if ((int16_t)io_read16(shot + 0x7Cu) < 0)
	{
		d6 = vertical_speed;
		r82 = d6;
		y_position_2 = (uint16_t)tile_number;
		check_sprite_collision(tile_number, shot, 0u, &tile_result, &distance, &d6, &y_position_2, &ignored, &carry, &extend);
		if (carry && (uint8_t)tile_result == 3u)
			io_write16(shot + 0x78u, 0u);
		y_position = (uint16_t)direction;
		r82 = y_position;
		y_position_2 = speed;
		r74 = tile_number;
		check_sprite_collision(tile_number, shot, 0u, &tile_result, &distance, &y_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = tile_result;
		if (carry)
		{
			if ((uint8_t)r76 != 3u)
			{
				io_write16(shot + 0x54u, io_read16(shot + 0x54u) + ((distance & ~0xFFu) | (r79 & 0xFFu)));
				io_write16(shot + 0x7Au, 0u);
				io_write16(shot + 0x78u, 0u);
				io_write16(shot + 0x7Eu, 0u);
				io_write16(shot + 0x7Cu, 0u);
				io_write8(shot + 0x73u, io_read8(shot + 0x73u) + 1u);
				io_write8(shot + 0x102u, io_read8(shot + 0x102u) | 0x40u);
			}
			else
			{
				stack = (distance & ~0xFFu) | (r79 & 0xFFu);
				y_position = (uint16_t)direction;
				r82 = y_position;
				y_position_2 = (uint16_t)(speed - 8u);
				r74 = tile_number;
				check_sprite_collision(tile_number, shot, 0u, &tile_result, &distance, &y_position, &y_position_2, p_target_slot, &carry, &extend);
				r76 = tile_result;
				if (carry == 0u || (uint8_t)r76 != 3u)
				{
					distance = (distance & ~0xFFFFu) | stack;
					r79 = distance;
					io_write16(shot + 0x54u, io_read16(shot + 0x54u) + ((distance & ~0xFFu) | (r79 & 0xFFu)));
					io_write16(shot + 0x7Au, 0u);
					io_write16(shot + 0x78u, 0u);
					io_write16(shot + 0x7Eu, 0u);
					io_write16(shot + 0x7Cu, 0u);
					io_write8(shot + 0x73u, io_read8(shot + 0x73u) + 1u);
					io_write8(shot + 0x102u, io_read8(shot + 0x102u) | 0x40u);
				}
				else
				{
					distance = (distance & ~0xFFFFu) | stack;
					r79 = distance;
				}
			}
		}
	}
	*p_tile_result = tile_result;
	*p_distance = distance;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Checks for a sprite collision against the enemy, sets its type to ten or fifteen on a hit, or resets
   its animation fields on a miss. */
void check_explosion_hit_enemy(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_result_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t result_y_position = 0, y_position_2 = 0;

	result_y_position = (uint16_t)x_position;
	r82 = result_y_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_collision_distance, &result_y_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		io_write8(enemy + 0x2Au, 7u);
		io_write8(enemy + 0x73u, 0u);
		io_write16(enemy + 0x7Au, 0u);
		io_write16(enemy + 0x78u, 0u);
		io_write16(enemy + 0x7Eu, 0u);
		io_write16(enemy + 0x7Cu, 0u);
	}
	else
	{
		io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((*p_collision_distance & ~0xFFu) | (r79 & 0xFFu)));
		switch ((uint32_t)(int8_t)r76)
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
			set_enemy_type_ten(enemy);
			break;
		case 4:
			set_enemy_type_fifteen(enemy);
			break;
		}
	}
	*p_result_y_position = (*p_result_y_position & 0xFFFF0000u) | (result_y_position & 0xFFFFu);
}

/* Sets the object's type byte to 10 and clears its animation and movement fields. */
void set_enemy_type_ten(uint32_t object)
{
	io_write8(object + 0x2Au, 0xEu);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
}

/* Sets the object's type byte to 15 and clears its animation and movement fields. */
void set_enemy_type_fifteen(uint32_t object)
{
	io_write8(object + 0x2Au, 0xFu);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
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
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_result_y_position, p_target_slot);
	switch ((uint32_t)(int8_t)io_read8(enemy + 0x73u))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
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
	r82 = result_y_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, &collision_tile, &collision_distance, &result_y_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = collision_tile;
	if (carry == 0u)
	{
		io_write8(enemy + 0x2Au, 7u);
		io_write8(enemy + 0x73u, 0u);
		io_write16(enemy + 0x7Au, 0u);
		io_write16(enemy + 0x78u, 0u);
		io_write16(enemy + 0x7Eu, 0u);
		io_write16(enemy + 0x7Cu, 0u);
	}
	else
	{
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((collision_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(enemy + 0x13u, 0x16u);
		io_write8(enemy + 0x16u, 0u);
		collision_tile = (collision_tile & ~0xFFu) | 8u;
		if ((int8_t)io_read8(enemy + 0x26u) < 0)
			collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
		io_write16(enemy + 0x7Au, 0u);
		io_write16(enemy + 0x7Eu, 0xFFC0u);
		collision_distance = (collision_distance & ~0xFFFFu) | 0x640u;
		r79 = collision_distance;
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
	direction = (uint16_t)((direction & ~0xFF00u) | (r65 & 0xFF00u));
	speed = (uint16_t)(r67 & 0xFFFFu);
	vertical_speed = (uint16_t)(r70 & 0xFFFFu);
	tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
	check_shot_platform_collision(direction, speed, vertical_speed, tile_number, shot, p_collision_tile, p_collision_distance, &y_position, p_target_slot);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Moves the enemy's position by a direction-dependent drift speed, unless a flag at offset 0x102 blocks
   it. */
void update_enemy_drift(uint32_t object)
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

/* Checks whether an explosion at the given position hits an enemy, updating the enemy's hit state or
   resetting its animation fields. */
void check_explosion_damage(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_result_y_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t d6 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	check_explosion_hit_enemy(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, &d6, p_target_slot);
	*p_result_y_position = (*p_result_y_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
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
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_result_y_position, p_target_slot);
	switch ((uint32_t)(int8_t)io_read8(enemy + 0x73u))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		check_explosion_hit_enemy_heavy(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_result_y_position, p_target_slot);
		return;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		new_y = (uint16_t)(r67 & 0xFFFFu);
		old_x = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		check_enemy_foot_ground(x_position, new_y, old_x, tile_number, enemy, p_collision_tile, p_collision_distance, p_result_y_position, p_target_slot);
		return;
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y = (uint16_t)(r67 & 0xFFFFu);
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
	r82 = result_y_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, &collision_tile, &collision_distance, &result_y_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = collision_tile;
	if (carry == 0u)
	{
		io_write8(enemy + 0x2Au, 7u);
		io_write8(enemy + 0x73u, 0u);
		io_write16(enemy + 0x7Au, 0u);
		io_write16(enemy + 0x78u, 0u);
		io_write16(enemy + 0x7Eu, 0u);
		io_write16(enemy + 0x7Cu, 0u);
	}
	else
	{
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((collision_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(enemy + 0x13u, 6u);
		io_write8(enemy + 0x16u, 0u);
		collision_tile = (collision_tile & ~0xFFu) | 0xCu;
		if ((int8_t)io_read8(enemy + 0x26u) < 0)
			collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
		io_write16(enemy + 0x7Au, 0u);
		io_write16(enemy + 0x7Eu, 0xFFC0u);
		collision_distance = (collision_distance & ~0xFFFFu) | 0x480u;
		r79 = collision_distance;
		object = enemy;
		result_y_position = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)collision_distance, object);
	}
	*p_collision_tile = collision_tile;
	*p_collision_distance = collision_distance;
	*p_result_y_position = result_y_position;
}

/* Checks the enemy's foot position for ground, adjusts it when no floor is found, and returns the tile
   and distance. */
void check_enemy_foot_ground(uint16_t new_x, uint16_t new_y, uint16_t old_x, uint32_t tile_number, uint32_t enemy, uint32_t *p_tile, uint32_t *p_distance, uint32_t *p_final_y, uint32_t *p_target_slot)
{
	uint32_t tile = *p_tile;
	uint32_t distance = *p_distance;
	uint32_t final_y = *p_final_y;
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, ignored = 0, y_position = 0;
	uint16_t stack = 0;

	if ((int16_t)io_read16(enemy + 0x7Cu) < -0x700)
	{
		io_write16(enemy + 0x7Cu, 0xF900u);
		io_write16(enemy + 0x7Eu, 0u);
	}
	if ((int16_t)io_read16(enemy + 0x7Cu) < 0)
	{
		d6 = old_x;
		r82 = d6;
		y_position = (uint16_t)tile_number;
		check_sprite_collision(tile_number, enemy, 0u, &tile, &distance, &d6, &y_position, &ignored, &carry, &extend);
		if (carry && (uint8_t)tile == 3u)
			io_write16(enemy + 0x78u, 0u);
		final_y = (uint16_t)new_x;
		r82 = final_y;
		y_position = new_y;
		r74 = tile_number;
		check_sprite_collision(tile_number, enemy, 0u, &tile, &distance, &final_y, &y_position, p_target_slot, &carry, &extend);
		r76 = tile;
		if (carry)
		{
			if ((uint8_t)r76 != 3u)
			{
				io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((distance & ~0xFFu) | (r79 & 0xFFu)));
				io_write16(enemy + 0x7Au, 0u);
				io_write16(enemy + 0x78u, 0u);
				io_write16(enemy + 0x7Eu, 0u);
				io_write16(enemy + 0x7Cu, 0u);
				io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
			}
			else
			{
				stack = (distance & ~0xFFu) | (r79 & 0xFFu);
				final_y = (uint16_t)new_x;
				r82 = final_y;
				y_position = (uint16_t)(new_y - 8u);
				r74 = tile_number;
				check_sprite_collision(tile_number, enemy, 0u, &tile, &distance, &final_y, &y_position, p_target_slot, &carry, &extend);
				r76 = tile;
				if (carry == 0u || (uint8_t)r76 != 3u)
				{
					distance = (distance & ~0xFFFFu) | stack;
					r79 = distance;
					io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((distance & ~0xFFu) | (r79 & 0xFFu)));
					io_write16(enemy + 0x7Au, 0u);
					io_write16(enemy + 0x78u, 0u);
					io_write16(enemy + 0x7Eu, 0u);
					io_write16(enemy + 0x7Cu, 0u);
					io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
				}
				else
				{
					distance = (distance & ~0xFFFFu) | stack;
					r79 = distance;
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
	r82 = final_y;
	y_position = y;
	check_sprite_collision(tile_number, enemy, 0u, p_tile, p_distance, &final_y, &y_position, p_target_slot, &carry, &extend);
	r76 = *p_tile;
	if (carry == 0u)
	{
		io_write8(enemy + 0x2Au, 7u);
		io_write8(enemy + 0x73u, 0u);
		io_write16(enemy + 0x7Au, 0u);
		io_write16(enemy + 0x78u, 0u);
		io_write16(enemy + 0x7Eu, 0u);
		io_write16(enemy + 0x7Cu, 0u);
	}
	else
	{
		io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((*p_distance & ~0xFFu) | (r79 & 0xFFu)));
		switch ((uint32_t)(int8_t)r76)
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
			set_enemy_type_ten(enemy);
			break;
		case 4:
			set_enemy_type_fifteen(enemy);
			break;
		}
	}
	*p_final_y = (*p_final_y & 0xFFFF0000u) | (final_y & 0xFFFFu);
}

/* Clears the explosion object at offset 0x280 from the player by resetting its state and sprite data
   when it is in the explosion state. */
void clear_explosion_object(uint32_t object)
{
	uint32_t a1 = 0;

	a1 = object + 0x280u;
	if (io_read8(a1 + 0x1Au) == 6u)
	{
		if (io_read8(a1 + 2u) != 0u)
		{
			io_write8(a1 + 0x1Au, 0u);
			io_write16(a1 + 2u, 0u);
		}
	}
}

/* Clears the projectile object at offset 0x180 from the player by resetting its state and sprite data
   when it is in the active projectile state. */
void clear_projectile_object(uint32_t object)
{
	uint32_t a1 = 0;

	a1 = object + 0x180u;
	if (io_read8(a1 + 0x1Au) == 8u && io_read8(a1 + 2u) != 0u)
	{
		io_write8(a1 + 0x1Au, 0u);
		io_write16(a1 + 2u, 0u);
	}
}

/* Finds a free slot in the boss's projectile group, loads sprite data into it, positions it relative to
   the boss with a directional offset, and initialises its state as a new projectile. */
void spawn_boss_projectile_attack(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count, uint32_t *p_projectile)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t carry = 0;
	uint16_t d0 = 0, d1 = 0, d2 = 0;
	uint32_t a0 = 0, a6 = 0, boss_object = 0, sprite_data_source = 0;
	uint32_t stack = 0;

	find_active_slot_in_group(boss, p_count, &a6, &carry);
	if (carry == 0u)
	{
		clear_word_array(a6);
		stack = boss;
		boss_object = a6;
		sprite_data_source = sprite_stream_0674da_ADDRESS;
		load_boss_sprite_data(boss_object, sprite_data_source, &sprite_index, p_sprite_flags);
		a0 = stack;
		d0 = io_read16(a0 + 0x50u);
		d1 = io_read16(a0 + 0x54u);
		d2 = 8u;
		r70 = 8u;
		if ((io_read8(a0 + 0xBu) & 0x10u) == 0u)
		{
			d2 = (uint16_t)(0u - d2);
			r70 = d2;
		}
		io_write16(a6 + 0x50u, d0 + d2);
		io_write16(a6 + 0x54u, d1);
		io_write8(a6 + 2u, 0x91u);
		io_write16(a6 + 0x10u, 0x40u);
		io_write16(a6 + 0x14u, 0x40u);
		io_write8(a6 + 0x1Au, 1u);
		io_write8(a6 + 0x21u, 1u);
		io_write8(a6 + 6u, io_read8(a0 + 6u));
	}
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
	*p_projectile = a6;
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

	if (io_read8(boss + 0x21u) < 6u)
	{
		projectile = boss + 0x280u;
		clear_word_array(projectile);
		io_write16(projectile + 0x10u, 0x40u);
		io_write16(projectile + 0x14u, 0x40u);
		io_write8(projectile + 0x1Au, 6u);
		screen_y = 0u;
		r82 = 0u;
		offset = io_read16(boss + 0xAEu);
		check_screen_boundary(boss, &tile_value, &threshold, &screen_y, &offset, &carry);
		r74 = tile_value;
		if (carry)
		{
			io_write16(boss + 0xEAu, (tile_value & ~0xFF00u) | (r74 & 0xFF00u));
			io_write16(boss + 0x36u, (tile_value & ~0xFF00u) | (r74 & 0xFF00u));
			io_write16(projectile + 0x40u, 0u);
			io_write16(projectile + 0x42u, 0x18u);
			sprite_data = sprite_stream_0678a8_ADDRESS;
			position_boss_projectile_relative(boss, sprite_data, projectile, &tile_value, p_sprite_flags);
		}
		else
		{
			io_write16(projectile + 0x40u, 0x28u);
			io_write16(projectile + 0x42u, 0x18u);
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

	if (io_read8(boss + 0x21u) < 4u)
	{
		projectile = boss + 0x180u;
		clear_word_array(projectile);
		io_write8(projectile + 0x1Au, 8u);
		screen_y = 0u;
		r82 = 0u;
		offset = 0xFFE7u;
		check_screen_boundary(boss, p_tile_value, &threshold, &screen_y, &offset, &carry);
		r74 = *p_tile_value;
		if (carry)
		{
			io_write16(projectile + 0x40u, 0u);
			io_write16(projectile + 0x42u, 0xBu);
			io_write16(projectile + 0x10u, 0x50u);
			io_write16(projectile + 0x14u, 0x50u);
			sprite_data = sprite_stream_0678a8_ADDRESS;
			position_boss_projectile_relative(boss, sprite_data, projectile, p_tile_value, p_sprite_flags);
		}
		else
		{
			io_write16(projectile + 0x40u, 4u);
			io_write16(projectile + 0x42u, 0xBu);
			io_write16(projectile + 0x10u, 0x40u);
			io_write16(projectile + 0x14u, 0x40u);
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
	uint16_t d0 = 0, d1 = 0;
	uint32_t a0 = 0, boss_object = 0;
	uint32_t stack = 0;

	stack = boss;
	boss_object = projectile;
	load_boss_sprite_data(boss_object, sprite_data, &sprite_index, p_sprite_flags);
	a0 = stack;
	d0 = (uint16_t)(io_read16(a0 + 0x50u) - io_read16(projectile + 0x40u));
	d1 = (uint16_t)(io_read16(a0 + 0x54u) - io_read16(projectile + 0x42u));
	io_write16(projectile + 0x50u, d0);
	io_write16(projectile + 0x54u, d1);
	io_write8(projectile + 2u, 0x81u);
	io_write8(projectile + 0x21u, 1u);
	io_write8(projectile + 6u, io_read8(a0 + 6u));
	io_write32(projectile + 0x44u, a0);
	r65 = d0;
	r67 = d1 & 0xFFu;
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
}

/* Spawns a boss projectile at the boss's position, loads its sprite data, offsets its position by the
   facing direction, and sets it active. */
void spawn_boss_projectile(uint8_t x_high_byte, uint16_t y_high_byte, uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count, uint32_t *p_projectile_slot)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t carry = 0;
	uint16_t d0 = 0, d1 = 0, d2 = 0;
	uint32_t a0 = 0, a6 = 0, boss_object = 0, sprite_data_source = 0;
	uint32_t stack = 0;

	find_active_slot_in_group(boss, p_count, &a6, &carry);
	if (carry == 0u)
	{
		clear_word_array(a6);
		io_write16(a6 + 0x54u, (y_high_byte & ~0xFFu) | (r67 & 0xFFu));
		io_write16(a6 + 0x10u, x_high_byte | (r65 & 0xFF00u));
		io_write16(a6 + 0x14u, x_high_byte | (r65 & 0xFF00u));
		stack = boss;
		boss_object = a6;
		sprite_data_source = sprite_stream_0674fc_ADDRESS;
		load_boss_sprite_data(boss_object, sprite_data_source, &sprite_index, p_sprite_flags);
		a0 = stack;
		d0 = io_read16(a0 + 0x50u);
		d1 = io_read16(a0 + 0x54u);
		d2 = 4u;
		r70 = 4u;
		if ((io_read8(a0 + 0xBu) & 0x10u) == 0u)
		{
			d2 = (uint16_t)(0u - d2);
			r70 = d2;
		}
		d0 += d2;
		r65 = d0;
		io_write16(a6 + 0x50u, d0);
		d1 += io_read16(a0 + 0xAEu);
		r67 = d1;
		io_write16(a6 + 0x54u, io_read16(a6 + 0x54u) + d1);
		io_write8(a6 + 2u, 0x91u);
		io_write8(a6 + 0x1Au, 2u);
		io_write8(a6 + 0x21u, 1u);
		io_write8(a6 + 6u, io_read8(a0 + 6u));
	}
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
	*p_projectile_slot = a6;
}

/* Spawns a second type of boss projectile, copying the boss's direction byte, loading its sprite data,
   and offsetting its position by the facing direction. */
void spawn_boss_projectile_type2(uint8_t x_high_byte, uint16_t y_high_byte, uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count, uint32_t *p_projectile_slot)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t carry = 0;
	uint16_t d0 = 0, d1 = 0, d2 = 0;
	uint32_t a0 = 0, a6 = 0, boss_object = 0, sprite_data_source = 0;
	uint32_t stack = 0;

	find_active_slot_in_group(boss, p_count, &a6, &carry);
	if (carry == 0u)
	{
		clear_word_array(a6);
		io_write8(a6, io_read8(boss + 0xBu));
		io_write16(a6 + 0x54u, y_high_byte);
		io_write16(a6 + 0x10u, x_high_byte | (r65 & 0xFF00u));
		io_write16(a6 + 0x14u, x_high_byte | (r65 & 0xFF00u));
		stack = boss;
		boss_object = a6;
		sprite_data_source = sprite_stream_067546_ADDRESS;
		load_boss_sprite_data(boss_object, sprite_data_source, &sprite_index, p_sprite_flags);
		a0 = stack;
		d0 = io_read16(a0 + 0x50u);
		d1 = io_read16(a0 + 0x54u);
		d2 = 0xCu;
		r70 = 0xCu;
		if ((io_read8(a0 + 0xBu) & 0x10u) == 0u)
		{
			d2 = (uint16_t)(0u - d2);
			r70 = d2;
		}
		d0 += d2;
		r65 = d0;
		io_write16(a6 + 0x50u, d0);
		io_write16(a6 + 0x54u, io_read16(a6 + 0x54u) + (d1 + io_read16(a0 + 0xAEu)));
		io_write8(a6 + 2u, 0x91u);
		io_write8(a6 + 0x1Au, 3u);
		io_write8(a6 + 0x21u, 1u);
		io_write8(a6 + 6u, io_read8(a0 + 6u));
	}
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
	*p_projectile_slot = a6;
}

/* Scans a group of 2 slots for one with a non-zero flag byte, returning the slot address and remaining
   count. */
void find_active_slot_in_group(uint32_t group, uint32_t *p_count, uint32_t *p_found_slot, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t count = 0, found_slot = 0;
	uint16_t t1 = 0;

	count = 2u;
	found_slot = group + 0x280u;
	for (;;)
	{
		carry = 0u;
		if (io_read8(found_slot + 2u) == 0u)
			break;
		found_slot -= 0x80u;
		t1 = count - 1u;
		count = t1;
		if (t1 == 0xFFFFu)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			break;
		}
	}
	*p_count = count;
	*p_found_slot = found_slot;
	*p_carry = carry;
}

/* Spawns a boss explosion effect at the boss's position, choosing the sprite stream by the boss's facing
   direction, and sets its velocity and position offsets. */
void spawn_boss_explosion(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_explosion_slot)
{
	uint16_t sprite_index = (uint16_t)*p_sprite_index;
	uint32_t carry = 0;
	uint16_t d0 = 0, d1 = 0, d2 = 0;
	uint32_t a0 = 0, a6 = 0, boss_object = 0, ignored = 0, ignored_2 = 0, sprite_data_source = 0;
	uint32_t stack = 0;

	find_active_slot_in_group(boss, &ignored, &a6, &carry);
	if (carry == 0u)
	{
		clear_word_array(a6);
		stack = boss;
		sprite_data_source = sprite_stream_067568_ADDRESS;
		if ((io_read8(boss + 0xBu) & 0x10u) != 0u)
			sprite_data_source = 0x67598u;
		boss_object = a6;
		load_boss_sprite_data(boss_object, sprite_data_source, &ignored_2, p_sprite_flags);
		a0 = stack;
		d0 = io_read16(a0 + 0x50u);
		d1 = io_read16(a0 + 0x54u);
		d2 = 0x14u;
		r70 = 0x14u;
		sprite_index = 0xFC00u;
		r74 = 0xFC00u;
		if ((io_read8(a0 + 0xBu) & 0x10u) == 0u)
		{
			d2 = (uint16_t)(0u - d2);
			r70 = d2;
			sprite_index = (uint16_t)(0u - sprite_index);
			r74 = sprite_index;
		}
		io_write16(a6 + 0x50u, d0 + d2);
		io_write16(a6 + 0x54u, d1 + 0x17u);
		io_write8(a6 + 2u, 0x91u);
		io_write16(a6 + 0x10u, 0x40u);
		io_write16(a6 + 0x14u, 0x40u);
		io_write8(a6 + 0x1Au, 4u);
		io_write8(a6 + 0x21u, 1u);
		io_write8(a6 + 6u, 8u);
		io_write16(a6 + 0x78u, sprite_index);
		io_write16(a6 + 0x7Eu, 0xFFC0u);
		io_write16(a6 + 0x7Cu, 0x200u);
		io_write16(a6 + 0x62u, io_read16(a0 + 0x54u) - 0x21u);
	}
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | sprite_index;
	*p_explosion_slot = a6;
}

/* Finds a free projectile slot in the boss group, loads the boss sprite data into it, sets its position
   below the boss, plays a sound, and returns the slot. */
void spawn_boss_projectile_slot(uint32_t boss_object, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_projectile_slot, uint32_t *p_carry)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint8_t sound_byte = 0;
	uint16_t d1 = 0;
	uint32_t a0 = 0, a6 = 0, ignored = 0, sprite_data_source = 0;
	uint32_t stack = 0, stack_8 = 0;

	find_active_slot_in_group(boss_object, &ignored, &a6, &carry);
	if (carry == 0u)
	{
		clear_word_array(a6);
		stack_8 = boss_object;
		stack = a6;
		sprite_data_source = sprite_stream_067878_ADDRESS;
		boss_object = a6;
		load_boss_sprite_data(boss_object, sprite_data_source, &sprite_index, p_sprite_flags);
		sound_byte = 0x3Bu;
		queue_or_play_sound(sound_byte, a6);
		a0 = stack_8;
		a6 = stack;
		d1 = io_read16(a0 + 0x54u);
		io_write16(a6 + 0x50u, io_read16(a0 + 0x50u));
		io_write16(a6 + 0x54u, d1 + 0x18u);
		io_write8(a6 + 2u, 0x91u);
		io_write16(a6 + 0x10u, 0x40u);
		io_write16(a6 + 0x14u, 0x40u);
		io_write8(a6 + 0x1Au, 4u);
		io_write8(a6 + 0x21u, 1u);
		io_write8(a6 + 6u, 8u);
		io_write8(a6 + 0x31u, 1u);
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	}
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
	*p_projectile_slot = a6;
	*p_carry = carry;
}
