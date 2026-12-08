/**
 *    Name:        game_21.c
 *    Description: the game's functions, part 21 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets the object's state byte to 32, sets a word field to 16, applies several bit-masking operations on
   its flags and colours, and clears its four 16-bit fields and the byte at offset 0x73. */
void set_object_state_32(uint32_t object)
{
	io_write16(object + 0x54u, 0x10u);
	io_write8(object + 2u, io_read8(object + 2u) | 0x20u);
	io_write8(object + 0x60u, io_read8(object + 0x60u) & 0x3Fu);
	io_write8(object + 0x61u, io_read8(object + 0x61u) & ~0xFu);
	io_write8(object + 0x6Fu, (io_read8(object + 0x26u) & ~0xFu) | 1u);
	io_write8(object + 0x2Au, 0x20u);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
}

/* Checks a sprite collision for the object and, on a hit, advances its timer and sets its state by the
   collision tile's low byte, resetting the script state on a miss. */
void check_collision_set_state(uint16_t angle, uint16_t speed, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t x_position = 0, y_position = 0;

	x_position = (uint16_t)angle;
	r82 = x_position;
	y_position = speed;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &x_position, &y_position, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
		reset_object_script_state(object);
	else
	{
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		switch ((uint32_t)(int8_t)r76)
		{
		case 5:
			reset_object_script_state(object);
			break;
		case 8:
			set_object_state_38(object);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 6:
		case 7:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_object_state_e(object);
			break;
		case 4:
			set_object_state_f(object);
			break;
		}
	}
	*p_x_position = (*p_x_position & 0xFFFF0000u) | (x_position & 0xFFFFu);
}

/* Sets the object's state byte to 14 and clears its timer, animation counter and speed fields. */
void set_object_state_e(uint32_t object)
{
	io_write8(object + 0x2Au, 0xEu);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
}

/* Sets the object's state byte to 15 and clears its timer, animation counter and speed fields. */
void set_object_state_f(uint32_t object)
{
	io_write8(object + 0x2Au, 0xFu);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
}

/* Checks rider map direction, then dispatches on the object's sub-state to check knock-back collision,
   window collision, or sprite collision. */
void rider_map_knock_move(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t speed = 0, y_position = 0;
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
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		speed = (uint16_t)(r67 & 0xFFFFu);
		check_collision_knock_back(x_position, speed, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		move_and_check_window_collision(x_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		move_and_check_sprite_collision(x_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Checks a sprite collision for the object and on a hit launches it backwards at speed 100 in the
   collision direction, mirroring the angle when the object faces left. */
void check_collision_knock_back(uint16_t angle, uint16_t speed, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_distance = *p_y_distance;
	uint32_t x_position = *p_x_position;
	uint32_t carry = 0, extend = 0;
	uint32_t object_2 = 0, y_position = 0;

	x_position = (x_position & ~0xFFFFu) | (uint16_t)angle;
	r82 = x_position;
	y_position = speed;
	check_sprite_collision(tile_number, object, 0u, &collision_tile, &y_distance, &x_position, &y_position, p_target_slot, &carry, &extend);
	r76 = collision_tile;
	if (carry == 0u)
		reset_object_script_state(object);
	else
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(object + 0x13u, 0x16u);
		io_write8(object + 0x16u, 0u);
		collision_tile = (collision_tile & ~0xFFu) | 8u;
		if ((int8_t)io_read8(object + 0x26u) < 0)
			collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x7Eu, 0xFFC0u);
		y_distance = (y_distance & ~0xFFFFu) | 0x640u;
		r79 = y_distance;
		object_2 = object;
		x_position = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object_2);
	}
	*p_collision_tile = collision_tile;
	*p_y_distance = y_distance;
	*p_x_position = x_position;
}

/* Moves the object by its velocity, then tests whether it is inside a window region and runs sprite
   collision checks to advance its state. */
void move_and_check_window_collision(uint16_t tile_low, uint32_t tile_high, uint32_t object, uint32_t *p_tile_result, uint32_t *p_distance_result, uint32_t *p_tile_high_result, uint32_t *p_target_slot)
{
	uint32_t tile_high_result = *p_tile_high_result;
	uint16_t distance = 0, tile_high_2 = 0;

	advance_position_from_speed_table(object);
	tile_low = (uint16_t)((tile_low & ~0xFF00u) | (r65 & 0xFF00u));
	distance = (uint16_t)(r67 & 0xFFFFu);
	tile_high_2 = (uint16_t)(r70 & 0xFFFFu);
	tile_high = (tile_high & ~0xFF00u) | (r74 & 0xFF00u);
	check_group_window_response(tile_low, distance, tile_high_2, tile_high, object, p_tile_result, p_distance_result, &tile_high_result, p_target_slot);
	*p_tile_high_result = (*p_tile_high_result & 0xFFFF0000u) | (tile_high_result & 0xFFFFu);
}

/* Adds the object's velocity values from a speed table to its position, choosing one table or another
   based on a direction flag. */
void advance_position_from_speed_table(uint32_t object)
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

/* Checks a sprite collision for the object using the tile bounds and advances its timer and state on a
   hit or resets the script state on a miss. */
void move_and_check_sprite_collision(uint16_t tile_low, uint32_t tile_high, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint16_t speed = 0;
	uint32_t d6 = 0;

	tile_low = (uint16_t)((tile_low & ~0xFF00u) | (r65 & 0xFF00u));
	speed = (uint16_t)(r67 & 0xFFFFu);
	check_collision_set_state(tile_low, speed, tile_high, object, p_collision_tile, p_y_distance, &d6, p_target_slot);
	*p_x_position = (*p_x_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Checks rider map direction, then dispatches on the object's sub-state to check aimed knock-back,
   ground ahead, or front collision. */
void rider_aimed_knock_ground(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t alternate_angle = 0, center_x_offset = 0, right_x_offset = 0, speed = 0, y_offset = 0, y_position = 0;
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
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		speed = (uint16_t)(r67 & 0xFFFFu);
		alternate_angle = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		check_collision_aimed_knock(x_position, speed, alternate_angle, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		right_x_offset = (uint16_t)(r67 & 0xFFFFu);
		center_x_offset = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		check_enemy_ground_ahead(x_position, right_x_offset, center_x_offset, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_offset = (uint16_t)(r67 & 0xFFFFu);
		check_enemy_front_collision(x_position, y_offset, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Checks a sprite collision for the object and on a hit either launches it backwards or, in a specific
   screen region, re-checks at an alternate angle to pick the knock-back direction. */
void check_collision_aimed_knock(uint16_t angle, uint16_t speed, uint16_t alternate_angle, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_distance = *p_y_distance;
	uint32_t x_position = *p_x_position;
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, object_2 = 0, y_position = 0;

	x_position = (x_position & ~0xFFFFu) | (uint16_t)angle;
	r82 = x_position;
	y_position = speed;
	r74 = tile_number;
	check_sprite_collision(tile_number, object, 0u, &collision_tile, &y_distance, &x_position, &y_position, p_target_slot, &carry, &extend);
	r76 = collision_tile;
	if (carry == 0u)
		reset_object_script_state(object);
	else
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(object + 0x13u, 6u);
		io_write8(object + 0x16u, 0u);
		if (unk_104300 != 4u || unk_106032 < 0x520u || (unk_106032 < 0x680u && unk_106032 >= 0x5C0u))
		{
			collision_tile = (collision_tile & ~0xFFu) | 0xCu;
			if ((int8_t)io_read8(object + 0x26u) < 0)
				collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
			io_write16(object + 0x7Au, 0u);
			io_write16(object + 0x7Eu, 0xFFC0u);
			y_distance = (y_distance & ~0xFFFFu) | 0x380u;
			r79 = y_distance;
			object_2 = object;
			x_position = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object_2);
		}
		else
		{
			d6 = alternate_angle;
			r82 = d6;
			y_position = (uint16_t)(tile_number - 0x20u);
			check_sprite_collision(tile_number, object, 0u, &collision_tile, &y_distance, &d6, &y_position, p_target_slot, &carry, &extend);
			if (carry == 0u)
			{
				collision_tile = (collision_tile & ~0xFFu) | 0x20u;
				if ((int8_t)io_read8(object + 0x26u) < 0)
					collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
				io_write16(object + 0x7Au, 0u);
				io_write16(object + 0x7Eu, 0xFFC0u);
				y_distance = (y_distance & ~0xFFFFu) | 0x4C0u;
				r79 = y_distance;
				object_2 = object;
				x_position = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object_2);
			}
			else
			{
				collision_tile = (collision_tile & ~0xFFu) | 0xCu;
				if ((int8_t)io_read8(object + 0x26u) < 0)
					collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
				io_write16(object + 0x7Au, 0u);
				io_write16(object + 0x7Eu, 0xFFC0u);
				y_distance = (y_distance & ~0xFFFFu) | 0x380u;
				r79 = y_distance;
				object_2 = object;
				x_position = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object_2);
			}
		}
	}
	*p_collision_tile = collision_tile;
	*p_y_distance = y_distance;
	*p_x_position = x_position;
}

/* Checks sprite collision ahead of the enemy to find safe ground, resets speed fields when no ground is
   found, and advances the object's counter on solid footing. */
void check_enemy_ground_ahead(uint16_t left_x_offset, uint16_t right_x_offset, uint16_t center_x_offset, uint32_t map_tile_base, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_tile_line, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t tile_line = *p_tile_line;
	uint32_t y_position = *p_y_position;
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, y_position_2 = 0;
	uint16_t stack = 0;

	check_group_in_window(object, &y_position, &ignored, &carry);
	if (carry && io_read8(object + 0x72u) != 0u)
		io_write8(object + 0x72u, io_read8(object + 0x72u) - 1u);
	if ((int16_t)io_read16(object + 0x7Cu) < -0x700)
	{
		io_write16(object + 0x7Cu, 0xF900u);
		io_write16(object + 0x7Eu, 0u);
	}
	if ((int16_t)io_read16(object + 0x7Cu) < 0)
	{
		y_position = (uint16_t)left_x_offset;
		r82 = y_position;
		y_position_2 = 0x25u;
		r74 = map_tile_base;
		check_sprite_collision(map_tile_base, object, 0u, &collision_tile, &tile_line, &y_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = collision_tile;
		if (carry == 0u || (uint8_t)r76 != 5u)
		{
			y_position = center_x_offset;
			r82 = y_position;
			y_position_2 = (uint16_t)map_tile_base;
			r74 = map_tile_base;
			check_sprite_collision(map_tile_base, object, 0u, &collision_tile, &tile_line, &y_position, &y_position_2, p_target_slot, &carry, &extend);
			r76 = collision_tile;
			if (carry && (uint8_t)r76 == 3u)
				io_write16(object + 0x78u, 0u);
			if (unk_104300 != 4u || (int16_t)io_read16(object + 0x54u) >= 0x10)
			{
				y_position = (uint16_t)left_x_offset;
				r82 = y_position;
				y_position_2 = right_x_offset;
				r74 = map_tile_base;
				check_sprite_collision(map_tile_base, object, 0u, &collision_tile, &tile_line, &y_position, &y_position_2, p_target_slot, &carry, &extend);
				r76 = collision_tile;
				if (carry && (uint8_t)r76 != 5u)
				{
					if ((uint8_t)r76 != 3u)
					{
						io_write16(object + 0x54u, io_read16(object + 0x54u) + ((tile_line & ~0xFFu) | (r79 & 0xFFu)));
						io_write16(object + 0x7Au, 0u);
						io_write16(object + 0x78u, 0u);
						io_write16(object + 0x7Eu, 0u);
						io_write16(object + 0x7Cu, 0u);
						io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
					}
					else
					{
						stack = (tile_line & ~0xFFu) | (r79 & 0xFFu);
						y_position = (uint16_t)left_x_offset;
						r82 = y_position;
						y_position_2 = (uint16_t)(right_x_offset - 8u);
						r74 = map_tile_base;
						check_sprite_collision(map_tile_base, object, 0u, &collision_tile, &tile_line, &y_position, &y_position_2, p_target_slot, &carry, &extend);
						r76 = collision_tile;
						if (carry == 0u || (uint8_t)r76 != 3u)
						{
							tile_line = (tile_line & ~0xFFFFu) | stack;
							r79 = tile_line;
							io_write16(object + 0x54u, io_read16(object + 0x54u) + ((tile_line & ~0xFFu) | (r79 & 0xFFu)));
							io_write16(object + 0x7Au, 0u);
							io_write16(object + 0x78u, 0u);
							io_write16(object + 0x7Eu, 0u);
							io_write16(object + 0x7Cu, 0u);
							io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
						}
						else
						{
							tile_line = (tile_line & ~0xFFFFu) | stack;
							r79 = tile_line;
						}
					}
				}
			}
			else
				set_object_state_32(object);
		}
		else
		{
			io_write16(object + 0x54u, io_read16(object + 0x54u) + ((tile_line & ~0xFFu) | (r79 & 0xFFu)));
			set_object_state_seventeen(object);
		}
	}
	*p_collision_tile = collision_tile;
	*p_tile_line = tile_line;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Checks for a sprite collision directly in front of the enemy and transitions the object to the
   appropriate state based on the collision tile type. */
void check_enemy_front_collision(uint16_t x_offset, uint16_t y_offset, uint32_t map_tile_base, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_tile_line, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t y_position = 0, y_position_2 = 0;

	y_position = (uint16_t)x_offset;
	r82 = y_position;
	y_position_2 = y_offset;
	check_sprite_collision(map_tile_base, object, 0u, p_collision_tile, p_tile_line, &y_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
		reset_object_script_state(object);
	else
	{
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_tile_line & ~0xFFu) | (r79 & 0xFFu)));
		switch ((uint32_t)(int8_t)r76)
		{
		case 5:
			reset_object_script_state(object);
			break;
		case 8:
			set_object_state_38(object);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 6:
		case 7:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_object_state_e(object);
			break;
		case 4:
			set_object_state_f(object);
			break;
		}
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Checks rider map direction, then dispatches on the object's sub-state to set left-facing, check
   landing from above, or check head collision. */
void rider_landing_head_check(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t updated_x_position = *p_updated_x_position;
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
		switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
		{
		case 0:
			init_object_facing_left(object);
			break;
		case 1:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
			y_position = (uint16_t)(r67 & 0xFFFFu);
			check_landing_from_above(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
			break;
		case 2:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
			y_position = (uint16_t)(r67 & 0xFFFFu);
			check_object_head_collision(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
			break;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Increments the object's timer, sets its facing direction and animation frame, and sets its vertical
   speed to negative for a leftward launch. */
void init_object_facing_left(uint32_t object)
{
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x13u, 7u);
	io_write8(object + 0x16u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Cu, 0u);
	io_write16(object + 0x7Eu, 0xFFC0u);
}

/* Checks for a sprite below the object, and on landing bumps the counter, clears the fall timers, and
   sets state seventeen. */
void check_landing_from_above(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_collision_x, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t collision_x = 0, y_position_2 = 0;

	if ((int16_t)io_read16(object + 0x7Cu) < -0x700)
	{
		io_write16(object + 0x7Cu, 0xF900u);
		io_write16(object + 0x7Eu, 0u);
	}
	collision_x = (uint16_t)x_position;
	r82 = collision_x;
	y_position_2 = 0x25u;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &collision_x, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u || (uint8_t)r76 != 5u)
	{
		collision_x = (uint16_t)x_position;
		r82 = collision_x;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &collision_x, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry && (uint8_t)r76 != 5u)
		{
			io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
			io_write16(object + 0x7Au, 0u);
			io_write16(object + 0x78u, 0u);
			io_write16(object + 0x7Eu, 0u);
			io_write16(object + 0x7Cu, 0u);
			io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		}
	}
	else
	{
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		set_object_state_seventeen(object);
	}
	*p_collision_x = (*p_collision_x & 0xFFFF0000u) | (collision_x & 0xFFFFu);
}

/* Checks for a sprite at the object's position and sets a new state based on the tile type hit, or
   resets the script if nothing is found. */
void check_object_head_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_collision_x, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t collision_x = 0, y_position_2 = 0;

	collision_x = (uint16_t)x_position;
	r82 = collision_x;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &collision_x, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
		reset_object_script_state(object);
	else
	{
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		switch ((uint32_t)(int8_t)r76)
		{
		case 5:
			reset_object_script_state(object);
			break;
		case 8:
			set_object_state_38(object);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 6:
		case 7:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_object_state_e(object);
			break;
		case 4:
			set_object_state_f(object);
			break;
		}
	}
	*p_collision_x = (*p_collision_x & 0xFFFF0000u) | (collision_x & 0xFFFFu);
}

/* Steps through the rider's script states zero to seven, checking collisions at each step, updating the
   sprite frame, launching upward, and checking dismount and ground landing. */
void run_rider_script_state_machine(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_direction_vector, uint32_t *p_target_slot)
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
		rider_script_collision_step(x_position, y_position, tile_number, rider, p_collision_tile, p_speed, p_direction_vector, p_target_slot);
		return;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		rider_directional_collision(x_position, y_position, tile_number, rider, p_collision_tile, p_speed, p_direction_vector, p_target_slot);
		return;
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		check_rider_landing(x_position, tile_number, rider, p_collision_tile, p_speed, p_direction_vector, p_target_slot);
		return;
	case 3:
		*p_direction_vector = update_group_sprite_frame(*p_direction_vector, rider);
		return;
	case 4:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		check_object_low_collision(x_position, tile_number, rider, p_collision_tile, p_speed, p_direction_vector, p_target_slot);
		return;
	case 5:
		launch_group_upward(rider, p_speed, p_direction_vector);
		return;
	case 6:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		check_rider_dismount(x_position, y_position, tile_number, rider, p_collision_tile, p_speed, p_direction_vector, p_target_slot);
		return;
	case 7:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		check_rider_landing_on_mount(x_position, y_position, tile_number, rider, p_collision_tile, p_speed, p_direction_vector, p_target_slot);
		return;
	}
}

/* Checks a sprite collision for the rider object, resets the script state on a miss, or advances the
   sub-state and launches it on a hit. */
void rider_script_collision_step(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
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
		reset_object_script_state(object);
	else
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(object + 0x13u, 8u);
		io_write8(object + 0x16u, 0u);
		io_write8(object + 6u, 0x10u);
		io_write8(object + 0x86u, 0x10u);
		io_write8(object + 0x106u, 0x10u);
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks a sprite collision for the rider, advances the sub-state and redirects on a hit with the right
   flag, or resets the object on a miss. */
void rider_directional_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, object_2 = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, &ignored);
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)x_position;
	r82 = *p_updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry)
	{
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		if ((io_read8(object + 0x16u) & 4u) == 0u)
		{
			return;
		}
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		*p_collision_tile &= ~0xFFu;
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x7Eu, 0u);
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x480u;
		r79 = *p_y_distance;
		object_2 = object;
		*p_updated_x_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, object_2);
		return;
	}
	io_write8(object + 0x102u, io_read8(object + 0x102u) | 0x40u);
	io_write8(object + 0x2Au, 7u);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
}

/* Checks for a rider map collision and then a sprite collision at two vertical offsets, advancing the
   object's sub-state when one is found. */
void check_rider_landing(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = (uint16_t)x_position;
	r82 = updated_x_position;
	y_position_2 = 0x38u;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u || (uint8_t)r76 == 3u)
	{
		updated_x_position = (uint16_t)x_position;
		r82 = updated_x_position;
		y_position_2 = 0x18u;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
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
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Updates the group's sprite frame counter and advances the animation timer when the sprite is facing
   left. */
uint32_t update_group_sprite_frame(uint32_t count, uint32_t group_object)
{
	count = update_sprite_frame_counter(count, group_object);
	if ((int8_t)io_read8(group_object + 0x7Cu) < 0)
	{
		io_write8(group_object + 0x73u, io_read8(group_object + 0x73u) + 1u);
		io_write8(group_object + 0x16u, io_read8(group_object + 0x16u) & ~4u);
		io_write8(group_object + 0x96u, io_read8(group_object + 0x96u) & ~4u);
	}
	return count;
}

/* Checks for a sprite at a low offset from the object and bumps the counter or sets state seventeen on
   hit. */
void check_object_low_collision(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_collision_x, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t collision_x = 0, y_position = 0;

	collision_x = (uint16_t)x_position;
	r82 = collision_x;
	y_position = 0x18u;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &collision_x, &y_position, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry)
	{
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		if ((uint8_t)r76 == 5u)
			set_object_state_seventeen(object);
		else
		{
			io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
			io_write16(object + 0x7Au, 0u);
			io_write16(object + 0x78u, 0u);
			io_write16(object + 0x7Eu, 0u);
			io_write16(object + 0x7Cu, 0u);
			io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
			io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		}
	}
	*p_collision_x = (*p_collision_x & 0xFFFF0000u) | (collision_x & 0xFFFFu);
}

/* If the group object has the upward-launch flag set, increments its frame counter, sets a fast upward
   speed, and computes its direction vector. */
void launch_group_upward(uint32_t group_object, uint32_t *p_speed, uint32_t *p_result)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t direction = 0;
	uint32_t object = 0;

	if ((io_read8(group_object + 0x16u) & 4u) == 0u)
		return;
	io_write8(group_object + 0x73u, io_read8(group_object + 0x73u) + 1u);
	direction = 0u;
	io_write16(group_object + 0x7Au, 0u);
	io_write16(group_object + 0x7Eu, 0xFFC0u);
	speed = 0x4C0u;
	r79 = 0x4C0u;
	object = group_object;
	*p_result = set_sprite_direction_vector(direction, speed, object);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Checks whether the rider has fallen off the platform or collided with a surface, resetting the
   object's movement and clearing the mounted flag when landing. */
void check_rider_dismount(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	if ((int16_t)io_read16(object + 0x7Cu) < -0x700)
	{
		io_write16(object + 0x7Cu, 0xF900u);
		io_write16(object + 0x7Eu, 0u);
	}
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
		if (carry)
		{
			io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
			io_write16(object + 0x7Au, 0u);
			io_write16(object + 0x78u, 0u);
			io_write16(object + 0x7Eu, 0u);
			io_write16(object + 0x7Cu, 0u);
			io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
			io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
			io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks for a rider ground collision and transitions the object to the appropriate state based on the
   collision tile type when the mounted flag is set. */
void check_rider_landing_on_mount(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, &collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = (uint16_t)x_position;
	r82 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = collision_tile;
	if (carry == 0u)
		reset_object_script_state(object);
	else if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		switch ((uint32_t)(int8_t)r76)
		{
		case 5:
			reset_object_script_state(object);
			break;
		case 3:
			collision_tile = (collision_tile & ~0xFF00u) | (r76 & 0xFF00u);
			set_object_state_from_direction((uint16_t)collision_tile, object);
			break;
		case 1:
			set_object_state_facing_right(object);
			break;
		case 2:
			set_object_state_facing_left(object);
			break;
		case 4:
			set_object_state_two(object);
			break;
		case 6:
			clear_object_data();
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
			set_object_state_one(object);
			break;
		case 8:
			set_object_state_38(object);
			break;
		}
	}
	*p_collision_tile = collision_tile;
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Dispatches the rider object's phase-a sub-state to move, check collision, or animate the group. */
void dispatch_rider_phase_a(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_animation_frame, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 6:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		check_rider_dismount(x_position, y_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 7:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		check_rider_landing_on_mount(x_position, y_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		check_rider_phase_platform(x_position, y_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 1:
		move_rider_and_check_collision(x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 2:
		update_rider_movement_step(x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 3:
		*p_animation_frame = move_and_animate_group(*p_animation_frame, object);
		return;
	case 4:
		move_and_check_low_collision(x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 5:
		move_group_launching_upward(object, p_speed, p_animation_frame);
		return;
	}
}

/* Checks for a rider platform collision, resetting the object on no collision or advancing its sub-state
   and clearing the mounted flag on contact. */
void check_rider_phase_platform(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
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
		reset_object_script_state(object);
	else
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(object + 0x13u, 0x17u);
		io_write8(object + 0x16u, 0u);
		io_write8(object + 6u, 0x10u);
		io_write8(object + 0x86u, 0x10u);
		io_write8(object + 0x106u, 0x10u);
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Moves the rider by its current velocity and then checks for a directional collision. */
void move_rider_and_check_collision(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_direction_vector, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	advance_position_from_speed_table(rider);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	rider_directional_collision(x_position, y_position, tile_number, rider, p_collision_tile, p_speed, p_direction_vector, p_target_slot);
}

/* Moves the rider by its velocity and checks for landing, merging the resulting y position back into the
   caller's value. */
void update_rider_movement_step(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t d6 = 0;

	advance_position_from_speed_table(rider);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	check_rider_landing(x_position, tile_number, rider, p_collision_tile, p_y_distance, &d6, p_target_slot);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Moves the group object by its current velocity and then updates its sprite animation frame. */
uint32_t move_and_animate_group(uint32_t count, uint32_t group_object)
{
	advance_position_from_speed_table(group_object);
	return update_group_sprite_frame(count, group_object);
}

/* Moves the object by its velocity, then checks for a sprite at a low offset and bumps the counter or
   sets state seventeen on hit. */
void move_and_check_low_collision(uint16_t tile_low, uint32_t tile_high, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_collision_x, uint32_t *p_target_slot)
{
	uint32_t d6 = 0;

	advance_position_from_speed_table(object);
	tile_low = (uint16_t)((tile_low & ~0xFF00u) | (r65 & 0xFF00u));
	check_object_low_collision(tile_low, tile_high, object, p_collision_tile, p_y_distance, &d6, p_target_slot);
	*p_collision_x = (*p_collision_x & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Moves the group object by its velocity and attempts to launch it upward, writing back the updated
   speed. */
void move_group_launching_upward(uint32_t group_object, uint32_t *p_speed, uint32_t *p_direction_result)
{
	uint32_t speed = *p_speed;

	advance_position_from_speed_table(group_object);
	launch_group_upward(group_object, &speed, p_direction_result);
	*p_speed = (*p_speed & 0xFFFF0000u) | (speed & 0xFFFFu);
}

/* Checks whether the rider has transitioned to a new state and dispatches to the appropriate handler
   (map-and-sprite hit, direction set, climb progress, or state switch). */
void dispatch_rider_contact_state(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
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
		check_rider_map_and_sprite_hit(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 4:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		check_rider_hit_and_set_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 8:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		check_rider_climb_progress(x_position, y_position, tile_number, rider, extend, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 12:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		check_rider_hit_and_switch_state(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	}
}

/* Checks the map and sprites at the rider's position, resets the object's script when nothing is hit, or
   advances its step and sets its animation when a collision is found. */
void check_rider_map_and_sprite_hit(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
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
		reset_object_script_state(object);
	else
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(object + 0x13u, 9u);
		io_write8(object + 0x16u, 0u);
		io_write8(object + 6u, 0x10u);
		io_write8(object + 0x86u, 0x10u);
		io_write8(object + 0x106u, 0x10u);
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks for a collision at the rider's position and when a flag is set, sets the object's direction
   vector and clears its speed fields. */
void check_rider_hit_and_set_direction(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0;
	uint32_t ignored = 0, object_2 = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, &ignored);
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)x_position;
	r82 = *p_updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		reset_object_script_state(object);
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
	d7 = io_read16(object + 0x54u);
	carry = d7 < 0x10u;
	extend = carry;
	io_write8(object + 0x74u, m68k_shift(M68K_ROR, (uint16_t)(d7 - 0x10u), 4u, extend, 16));
	*p_collision_tile &= ~0xFFu;
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x7Eu, 0xFFC0u);
	*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x480u;
	r79 = *p_y_distance;
	object_2 = object;
	*p_updated_x_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, object_2);
}

/* Checks the rider's vertical speed and climb progress, advancing the animation frame counter or
   checking for a map collision to advance the step counter and set the animation. */
void check_rider_climb_progress(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t extend, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	if ((int16_t)io_read16(object + 0x7Cu) < -0x700)
	{
		io_write16(object + 0x7Cu, 0xF900u);
		io_write16(object + 0x7Eu, 0u);
	}
	if ((int8_t)io_read8(object + 0x7Cu) >= 0)
		update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	else if (io_read8(object + 0x74u) <= (uint8_t)m68k_shift(M68K_ROR, io_read16(object + 0x54u), 4u, extend, 16))
		updated_x_position = update_sprite_frame_counter(updated_x_position, object);
	else
	{
		update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
		updated_x_position = (uint16_t)x_position;
		r82 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry && (uint8_t)r76 != 5u)
		{
			io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
			io_write16(object + 0x7Au, 0u);
			io_write16(object + 0x78u, 0u);
			io_write16(object + 0x7Eu, 0u);
			io_write16(object + 0x7Cu, 0u);
			io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
			io_write8(object + 6u, 0x20u);
			io_write8(object + 0x86u, 0x20u);
			io_write8(object + 0x106u, 0x20u);
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks for a collision at the rider's position and transitions the object to a new state based on the
   collision tile type. */
void check_rider_hit_and_switch_state(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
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
		reset_object_script_state(object);
	else
	{
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		switch ((uint32_t)(int8_t)r76)
		{
		case 5:
			reset_object_script_state(object);
			break;
		case 8:
			set_object_state_38(object);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 6:
		case 7:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_object_state_e(object);
			break;
		case 4:
			set_object_state_f(object);
			break;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks map animations and ground or script collisions for a rider, advancing the collision counter on
   hit. */
void update_rider_ground_check(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_collision_x, uint32_t *p_target_slot)
{
	uint32_t collision_x = *p_collision_x;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
		switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
		{
		case 0:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
			y_position = (uint16_t)(r67 & 0xFFFFu);
			check_object_ground_collision(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &collision_x, p_target_slot);
			break;
		case 1:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
			y_position = (uint16_t)(r67 & 0xFFFFu);
			check_rider_script_collision(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &collision_x, p_target_slot);
			break;
		}
	}
	*p_collision_x = (*p_collision_x & 0xFFFF0000u) | (collision_x & 0xFFFFu);
}

/* Clears fall timers, checks for a sprite at the object's position, and on hit applies an offset to the
   position and resets the animation. */
void check_object_ground_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_collision_x, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t carry = 0, extend = 0;
	uint32_t collision_x = 0, y_position_2 = 0;

	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
	collision_x = (uint16_t)x_position;
	r82 = collision_x;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &collision_x, &y_position_2, p_target_slot, &carry, &extend);
	r76 = collision_tile;
	if (carry == 0u)
		reset_object_script_state(object);
	else
	{
		collision_tile = (collision_tile & ~0xFFu) | (r76 & 0xFFu);
		apply_offset_to_position((uint8_t)collision_tile, object, *p_target_slot);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(object + 0x13u, 0xEu);
		io_write8(object + 0x16u, 0u);
	}
	*p_collision_tile = collision_tile;
	*p_collision_x = (*p_collision_x & 0xFFFF0000u) | (collision_x & 0xFFFFu);
}

/* Checks for a collision at the rider's position when the script flag is set, applies the offset, and
   transitions the object to the state given by the collision result. */
void check_rider_script_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t y_low = 0;
	uint32_t d6 = 0, y_position_2 = 0;

	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &d6, p_target_slot);
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		d6 = (uint16_t)x_position;
		r82 = d6;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &d6, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u)
			reset_object_script_state(object);
		else
		{
			io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
			switch ((uint32_t)(int8_t)r76)
			{
			case 5:
				reset_object_script_state(object);
				break;
			case 3:
				y_low = (uint16_t)(r70 & 0xFFFFu);
				tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
				check_rider_landing_surface(x_position, y_position, y_low, tile_number, object, p_collision_tile, p_y_distance, &d6, p_target_slot);
				break;
			case 1:
				set_object_state_facing_right(object);
				break;
			case 2:
				set_object_state_facing_left(object);
				break;
			case 4:
				set_object_state_two(object);
				break;
			case 6:
				clear_object_data();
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
				set_object_state_one(object);
				break;
			case 8:
				set_object_state_38(object);
				break;
			}
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Checks map animations and ground ahead or secondary script collisions for a rider, advancing the
   collision counter on hit. */
void update_rider_ground_ahead(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_collision_x, uint32_t *p_target_slot)
{
	uint32_t collision_x = *p_collision_x;
	uint16_t y_position = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &collision_x, &ignored, p_target_slot);
		switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
		{
		case 0:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
			y_position = (uint16_t)(r67 & 0xFFFFu);
			check_ground_ahead_for_enemy(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &collision_x, p_target_slot);
			break;
		case 1:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
			y_position = (uint16_t)(r67 & 0xFFFFu);
			check_rider_secondary_collision(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &collision_x, p_target_slot);
			break;
		}
	}
	*p_collision_x = (*p_collision_x & 0xFFFF0000u) | (collision_x & 0xFFFFu);
}

/* Checks for ground ahead of an enemy using a sprite collision check, resets the enemy's script state
   when no ground is found or advances its position and animation counter when ground exists. */
void check_ground_ahead_for_enemy(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t target_x_position = 0, y_position_2 = 0;

	io_write16(enemy + 0x7Au, 0u);
	io_write16(enemy + 0x78u, 0u);
	io_write16(enemy + 0x7Eu, 0u);
	io_write16(enemy + 0x7Cu, 0u);
	target_x_position = (uint16_t)x_position;
	r82 = target_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, &target_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
		reset_object_script_state(enemy);
	else
	{
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(enemy + 0x13u, 0xFu);
		io_write8(enemy + 0x16u, 0u);
	}
	*p_target_x_position = (*p_target_x_position & 0xFFFF0000u) | (target_x_position & 0xFFFFu);
}

/* Checks for a collision at the rider's position using the secondary script flag at offset 0x116, and
   transitions the object to the state given by the collision result. */
void check_rider_secondary_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t updated_x_position = *p_updated_x_position;
	uint32_t carry = 0, extend = 0;
	uint16_t y_low = 0;
	uint32_t y_position_2 = 0;

	if ((io_read8(object + 0x116u) & 4u) != 0u)
	{
		updated_x_position = (uint16_t)x_position;
		r82 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u)
			reset_object_script_state(object);
		else
		{
			io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
			switch ((uint32_t)(int8_t)r76)
			{
			case 5:
				reset_object_script_state(object);
				break;
			case 3:
				y_low = (uint16_t)(r70 & 0xFFFFu);
				tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
				check_rider_landing_surface(x_position, y_position, y_low, tile_number, object, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
				break;
			case 1:
				set_object_state_facing_right(object);
				break;
			case 2:
				set_object_state_facing_left(object);
				break;
			case 4:
				set_object_state_two(object);
				break;
			case 6:
				clear_object_data();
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
				set_object_state_one(object);
				break;
			case 8:
				set_object_state_38(object);
				break;
			}
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Dispatches the rider object's phase-b sub-state to randomize direction, launch, or resolve landing. */
void dispatch_rider_phase_b(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_animation_frame, uint32_t *p_target_slot)
{
	uint16_t d7 = 0, y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(object + 0x73u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		randomize_rider_direction((uint8_t)x_position, tile_number, d7, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 4:
		update_rider_direction_launch_check(x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 8:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_speed_and_landing(x_position, y_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 12:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_collision_transition(x_position, y_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	}
}

/* Generates a random seed, writes a direction value to the rider, and updates the map direction and
   step. */
void randomize_rider_direction(uint8_t x_position, uint32_t tile_number, uint32_t random_seed, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t d6 = 0;

	random_seed = generate_random_seed(random_seed);
	io_write8(rider + 0x74u, (uint16_t)((random_seed & 0x70u) + 0xC0u) >> 4);
	update_rider_map_direction_step(x_position, tile_number, rider, p_collision_tile, p_y_distance, &d6, p_target_slot);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Updates the rider's map direction, increments the collision counter, and resets several animation and
   speed fields. */
void update_rider_map_direction_step(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_collision_x, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t d6 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &d6, p_target_slot);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x13u, 0x10u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 6u, 4u);
	io_write8(object + 0x86u, 4u);
	io_write8(object + 0x106u, 4u);
	*p_collision_x = (*p_collision_x & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Updates the rider's map direction and attempts to launch the group downward when the launch condition
   is met. */
void update_rider_direction_launch_check(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_collision_x, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_speed, p_collision_x, p_target_slot);
	if (io_read8(object + 0x74u) == 0u)
		launch_group_downward(object, p_speed, p_collision_x);
	else if ((uint8_t)(io_read16(object + 0x50u) >> 4) == io_read8(object + 0x74u))
		move_group_launching_downward(object, p_speed, p_collision_x);
}

/* Resets the group object's facing flags, clears its facing bit, and attempts to launch it downward. */
void move_group_launching_downward(uint32_t group_object, uint32_t *p_speed, uint32_t *p_direction_result)
{
	uint32_t speed = *p_speed;
	uint8_t d7 = 0;

	io_write8(group_object + 0x74u, 0u);
	d7 = 0xC0u;
	if (io_read16(group_object + 0x50u) < 0x100u)
		d7 = 0x40u;
	io_write8(group_object + 0x26u, d7);
	io_write8(group_object + 0xA6u, d7);
	io_write8(group_object + 0x126u, d7);
	io_write8(group_object + 0x16u, io_read8(group_object + 0x16u) & ~4u);
	io_write8(group_object + 0x96u, io_read8(group_object + 0x96u) & ~4u);
	launch_group_downward(group_object, &speed, p_direction_result);
	*p_speed = (*p_speed & 0xFFFF0000u) | (speed & 0xFFFFu);
}

/* If the group object has the downward-launch flag set, clears the flag, increments its frame counter,
   sets a fast downward speed, and computes its direction vector. */
void launch_group_downward(uint32_t group_object, uint32_t *p_speed, uint32_t *p_result)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t direction = 0;
	uint32_t object = 0;

	if ((io_read8(group_object + 0x16u) & 4u) == 0u)
		return;
	io_write8(group_object + 0x73u, io_read8(group_object + 0x73u) + 1u);
	io_write8(group_object + 0x16u, io_read8(group_object + 0x16u) & ~4u);
	io_write8(group_object + 0x96u, io_read8(group_object + 0x96u) & ~4u);
	direction = 0u;
	io_write16(group_object + 0x7Au, 0u);
	io_write16(group_object + 0x7Eu, 0xFFC0u);
	speed = 0x640u;
	r79 = 0x640u;
	object = group_object;
	*p_result = set_sprite_direction_vector(direction, speed, object);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Clamps the rider's speed, updates map direction, and checks for ground contact to advance the
   collision counter and reset speeds on landing. */
void update_rider_speed_and_landing(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_collision_x, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, y_position_2 = 0;

	if ((int16_t)io_read16(object + 0x7Cu) < -0x700)
	{
		io_write16(object + 0x7Cu, 0xF900u);
		io_write16(object + 0x7Eu, 0u);
	}
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_speed, &d6, p_target_slot);
	if ((int8_t)io_read8(object + 0x7Cu) < 0 && io_read16(object + 0x54u) <= 0xD0u)
	{
		d6 = (uint16_t)x_position;
		r82 = d6;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_speed, &d6, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry)
		{
			io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_speed & ~0xFFu) | (r79 & 0xFFu)));
			io_write16(object + 0x7Au, 0u);
			io_write16(object + 0x78u, 0u);
			io_write16(object + 0x7Eu, 0u);
			io_write16(object + 0x7Cu, 0u);
			io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
			io_write8(object + 6u, 8u);
			io_write8(object + 0x86u, 8u);
			io_write8(object + 0x106u, 8u);
		}
	}
	*p_collision_x = (*p_collision_x & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Checks for a sprite collision at the rider's position and transitions the object to the appropriate
   state based on the collision tile type. */
void update_rider_collision_transition(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_collision_x, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t collision_x = 0, ignored = 0, ignored_2 = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_speed, &ignored, &ignored_2);
	collision_x = (uint16_t)x_position;
	r82 = collision_x;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_speed, &collision_x, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
		reset_object_script_state(object);
	else
	{
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_speed & ~0xFFu) | (r79 & 0xFFu)));
		switch ((uint32_t)(int8_t)r76)
		{
		case 5:
			reset_object_script_state(object);
			break;
		case 8:
			set_object_state_38(object);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 6:
		case 7:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_object_state_e(object);
			break;
		case 4:
			set_object_state_f(object);
			break;
		}
	}
	*p_collision_x = (*p_collision_x & 0xFFFF0000u) | (collision_x & 0xFFFFu);
}

/* Dispatches the rider object's phase-c sub-state to force direction, launch, or resolve collision. */
void dispatch_rider_phase_c(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_animation_frame, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_speed_and_landing(x_position, y_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 3:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_collision_transition(x_position, y_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 0:
		force_rider_direction_reset((uint8_t)x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 1:
		update_rider_map_and_launch(x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	}
}

/* Forces the rider's direction field to a fixed value and updates the map direction and step. */
void force_rider_direction_reset(uint8_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t d6 = 0;

	io_write8(rider + 0x74u, 1u);
	update_rider_map_direction_step(x_position, tile_number, rider, p_collision_tile, p_y_distance, &d6, p_target_slot);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Checks the map at the rider's position for a collision and then launches the group downward. */
void update_rider_map_and_launch(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
	if (io_read8(object + 0x74u) == 0u)
		launch_group_downward(object, p_y_distance, p_updated_x_position);
	else
		move_group_launching_downward(object, p_y_distance, p_updated_x_position);
}

/* Steps the rider's map collision and animation, resetting the script state or advancing the group when
   a collision is found. */
void update_rider_map_animations_step(uint16_t x_position, uint32_t object, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_distance = *p_y_distance;
	uint32_t updated_x_position = *p_updated_x_position;
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, object_2 = 0, y_position = 0;
	uint8_t t1 = 0;

	d1 = 0x25u;
	tile_number = (tile_number & ~0xFFFFu) | 0x25u;
	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
	{
		r67 = d1;
		r74 = tile_number;
	}
	else
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		update_rider_map_animations(x_position, d1, tile_number, object, &collision_tile, &y_distance, &updated_x_position, &ignored, &ignored_2);
		if (io_read8(object + 0x73u) != 0u)
		{
			updated_x_position = (updated_x_position & ~0xFFFFu) | (uint16_t)r70;
			r82 = updated_x_position;
			y_position = (uint16_t)tile_number;
			r74 = tile_number;
			check_sprite_collision(tile_number, object, 0u, &collision_tile, &y_distance, &updated_x_position, &y_position, p_target_slot, &carry, &extend);
			r76 = collision_tile;
			if (carry == 0u || (uint8_t)r76 != 5u)
			{
				io_write16(object + 0x54u, io_read16(object + 0x54u) - 8u);
				r67 = d1;
				r74 = tile_number;
				reset_object_script_state(object);
			}
			else
			{
				updated_x_position = (updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
				r82 = updated_x_position;
				y_position = d1;
				r74 = tile_number;
				check_sprite_collision(tile_number, object, 0u, &collision_tile, &y_distance, &updated_x_position, &y_position, p_target_slot, &carry, &extend);
				r76 = collision_tile;
				if (carry == 0u)
				{
					r67 = d1;
					r74 = tile_number;
					reset_object_script_state(object);
				}
				else
				{
					io_write16(object + 0x54u, io_read16(object + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
					if ((uint8_t)r76 != 5u)
					{
						r67 = d1;
						r74 = tile_number;
						reset_object_script_state(object);
					}
					else
					{
						check_group_in_window(object, &updated_x_position, &ignored, &carry);
						if (carry)
						{
							if (io_read8(object + 0x72u) == 0u)
							{
								io_write8(object + 0x2Au, 0x2Bu);
								io_write8(object + 0x73u, 0u);
								io_write16(object + 0x7Au, 0u);
								io_write16(object + 0x78u, 0u);
								io_write16(object + 0x7Eu, 0u);
								io_write16(object + 0x7Cu, 0u);
							}
							else
							{
								t1 = io_read8(object + 0x72u);
								io_write8(object + 0x72u, t1 - 1u);
								if (t1 == 1u)
								{
									io_write8(object + 0x2Au, 0x2Bu);
									io_write8(object + 0x73u, 0u);
									io_write16(object + 0x7Au, 0u);
									io_write16(object + 0x78u, 0u);
									io_write16(object + 0x7Eu, 0u);
									io_write16(object + 0x7Cu, 0u);
								}
							}
						}
						r67 = d1;
						r74 = tile_number;
					}
				}
			}
		}
		else
		{
			updated_x_position = (updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
			r82 = updated_x_position;
			y_position = d1;
			r74 = tile_number;
			check_sprite_collision(tile_number, object, 0u, &collision_tile, &y_distance, &updated_x_position, &y_position, p_target_slot, &carry, &extend);
			r76 = collision_tile;
			if (carry == 0u)
			{
				r67 = d1;
				r74 = tile_number;
				reset_object_script_state(object);
			}
			else
			{
				io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
				io_write16(object + 0x54u, io_read16(object + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
				io_write8(object + 0x13u, 0x11u);
				io_write8(object + 0x16u, 0u);
				collision_tile = (collision_tile & ~0xFFu) | io_read8(object + 0x26u);
				y_distance = (y_distance & ~0xFFFFu) | 0x100u;
				r79 = y_distance;
				object_2 = object;
				r67 = d1;
				r74 = tile_number;
				updated_x_position = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object_2);
			}
		}
	}
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
	*p_collision_tile = collision_tile;
	*p_y_distance = y_distance;
	*p_updated_x_position = updated_x_position;
}

/* Checks for a sprite collision at the object's position and applies a positional offset from the
   colliding target when a hit is detected. */
void check_collision_apply_offset(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint8_t sr_system, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_x_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t carry = 0, extend = 0;
	uint32_t target_x_position = 0, y_position_2 = 0;

	target_x_position = (uint16_t)x_position;
	r82 = target_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, sr_system, &collision_tile, p_y_distance, &target_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = collision_tile;
	if (carry)
	{
		collision_tile = (collision_tile & ~0xFFu) | (r76 & 0xFFu);
		apply_offset_to_position((uint8_t)collision_tile, object, *p_target_slot);
	}
	*p_collision_tile = collision_tile;
	*p_target_x_position = (*p_target_x_position & 0xFFFF0000u) | (target_x_position & 0xFFFFu);
}

/* For types 11 or 12, adds a 16-bit signed offset from the source object's fields to the target object's
   position as a fixed-point value. */
void apply_offset_to_position(uint8_t type, uint32_t object, uint32_t source)
{
	uint32_t t1 = 0, t2 = 0;

	if ((uint8_t)type != 0xBu && (uint8_t)type != 0xCu)
		return;
	t1 = io_read32(object + 0x50u) + ((uint32_t)(int16_t)io_read16(source + 0x40u) << 8);
	io_write16(object + 0x52u, t1);
	io_write16(object + 0x50u, t1 >> 16);
	t2 = io_read32(object + 0x54u) + ((uint32_t)(int16_t)io_read16(source + 0x42u) << 8);
	io_write16(object + 0x56u, t2);
	io_write16(object + 0x54u, t2 >> 16);
}

/* If the object's flag bit is set, transitions it to state 32, clears its timer and speed fields, sets
   activation flags, and returns true. */
uint32_t enter_state_20(uint32_t object, uint32_t left_caller)
{
	uint32_t left_caller_2 = 0;

	if ((io_read8(object + 2u) & 8u) == 0u)
		return left_caller;
	io_write8(object + 0x2Au, 0x20u);
	io_write8(object + 0x73u, 0u);
	io_write8(object + 0x75u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
	io_write8(object + 2u, io_read8(object + 2u) | 0x40u);
	io_write8(object + 0x82u, io_read8(object + 0x82u) | 0x40u);
	io_write8(object + 0x102u, io_read8(object + 0x102u) | 0x40u);
	left_caller_2 = 1u;
	return left_caller_2;
}

/* Clears a sprite flag and restores the visible bit when the sprite's attribute byte says so. */
void refresh_sprite_visibility(uint32_t object)
{
	io_write8(object + 2u, io_read8(object + 2u) & 0xDFu);
	if ((io_read8(object + 3u) & 0x40u) != 0u)
		io_write8(object + 2u, io_read8(object + 2u) | 0x20u);
}

/* Checks for a map collision at the rider's position and updates the animation and visibility flags of
   the object's sprite group members. */
void update_rider_map_animations(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_sprite_flags, uint32_t *p_target_slot)
{
	uint32_t d6 = 0, sprite_flags = 0;

	d6 = (uint16_t)x_position;
	r82 = d6;
	sprite_flags = y_position;
	update_map_collision_animations(tile_number, object, p_collision_tile, p_y_distance, &d6, &sprite_flags, p_target_slot);
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_sprite_flags = (*p_sprite_flags & 0xFFFF0000u) | (sprite_flags & 0xFFFFu);
}

/* Checks for a map collision and updates the animation and visibility flags of the object's sprite group
   members based on the collision result. */
void update_map_collision_animations(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_count, uint32_t *p_sprite_flags, uint32_t *p_target_slot)
{
	uint32_t y_distance = *p_y_distance;
	uint32_t count = *p_count;
	uint32_t sprite_flags = *p_sprite_flags;
	uint16_t d6 = 0;
	uint32_t a6 = 0;
	uint16_t t1 = 0;

	check_map_collision(tile_number, object, p_collision_tile, &y_distance, &count, &sprite_flags, p_target_slot);
	r76 = (r76 & ~0xFF00u) | (*p_collision_tile & 0xFF00u);
	d6 = (uint16_t)((int8_t)io_read8(object + 0x21u) - 1u);
	a6 = object;
	do
	{
		if ((io_read8(a6 + 2u) & 4u) != 0u)
		{
			sprite_flags = (sprite_flags & ~0xFFu) | io_read8(a6 + 0x19u);
			sprite_flags = sprite_flags & ~0x60u;
			if ((r76 & 0x100u) == 0u)
				sprite_flags = sprite_flags | 0x20u;
			else
				sprite_flags = sprite_flags | 0x40u;
			io_write8(a6 + 0x19u, sprite_flags);
		}
		io_write8(a6 + 3u, io_read8(a6 + 3u) & 0xCFu);
		sprite_flags = (sprite_flags & ~0xFFu) | 1u;
		y_distance = 0u;
		if ((io_read8(object + 2u) & 0x20u) == 0u)
		{
			sprite_flags = (sprite_flags & ~0xFFu) | 0x20u;
			y_distance = 0x10u;
			if ((r76 & 0x800u) != 0u)
			{
				sprite_flags = (sprite_flags & ~0xFFu) | 8u;
				y_distance = 0x20u;
			}
		}
		io_write8(a6 + 6u, sprite_flags);
		io_write8(a6 + 3u, io_read8(a6 + 3u) | y_distance);
		t1 = d6 - 1u;
		d6 = t1;
		a6 += 0x80u;
	} while (t1 != 0xFFFFu);
	r79 = y_distance;
	r82 = d6;
	*p_y_distance = y_distance;
	*p_count = (*p_count & 0xFFFF0000u) | d6;
	*p_sprite_flags = (*p_sprite_flags & 0xFFFF0000u) | (sprite_flags & 0xFFFFu);
}

/* Checks for a map collision at the rider's position and updates the facing direction bits of the
   object's sprite group members. */
void update_rider_map_direction(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t sprite_flags = 0;
	uint32_t d6 = 0;

	d6 = (uint16_t)x_position;
	r82 = d6;
	sprite_flags = (uint16_t)y_position;
	update_map_collision_direction(tile_number, sprite_flags, object, p_collision_tile, p_y_distance, &d6, p_target_slot);
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Checks for a map collision and updates the facing direction bits of the object's sprite group members
   based on the collision result. */
void update_map_collision_direction(uint32_t tile_number, uint32_t sprite_flags, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_count, uint32_t *p_target_slot)
{
	uint32_t count = *p_count;
	uint8_t d7 = 0;
	uint16_t d6 = 0;
	uint32_t a6 = 0;
	uint16_t t1 = 0;

	check_map_collision(tile_number, object, p_collision_tile, p_y_distance, &count, &sprite_flags, p_target_slot);
	r76 = (r76 & ~0xFF00u) | (*p_collision_tile & 0xFF00u);
	d6 = (uint16_t)((int8_t)io_read8(object + 0x21u) - 1u);
	a6 = object;
	do
	{
		if ((io_read8(a6 + 2u) & 4u) != 0u)
		{
			d7 = io_read8(a6 + 0x19u) & 0x9Fu;
			if ((r76 & 0x100u) == 0u)
				d7 |= 0x20u;
			else
				d7 |= 0x40u;
			io_write8(a6 + 0x19u, d7);
		}
		a6 += 0x80u;
		t1 = d6 - 1u;
		d6 = t1;
	} while (t1 != 0xFFFFu);
	r82 = d6;
	*p_count = (*p_count & 0xFFFF0000u) | d6;
}

/* Counts frames down from the object's frame number and flips a sprite flag when the object's attribute
   byte has the animation bit set. */
uint32_t update_sprite_frame_counter(uint32_t count, uint32_t object)
{
	uint32_t a6 = 0;
	uint16_t t1 = 0;

	count = (count & ~0xFFu) | io_read8(object + 0x21u);
	count = (count & ~0xFFFFu) | (uint16_t)(int8_t)count;
	count = (count & ~0xFFFFu) | (uint16_t)(count - 1u);
	a6 = object;
	do
	{
		if ((io_read8(a6 + 2u) & 4u) != 0u)
			io_write8(a6 + 0x19u, (io_read8(a6 + 0x19u) & 0x9Fu) | 0x20u);
		a6 += 0x80u;
		t1 = count - 1u;
		count = (count & ~0xFFFFu) | t1;
	} while (t1 != 0xFFFFu);
	r82 = count;
	return count;
}

/* Tests whether the group object's position falls inside a rectangular window region and reports the
   result through the carry flag. */
void check_group_in_window(uint32_t group_object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_carry)
{
	uint32_t x_position = *p_x_position;
	uint32_t y_position = *p_y_position;
	uint32_t carry = *p_carry;
	uint32_t region = 0;

	region = box_04720e_ADDRESS;
	check_sprite_in_window(group_object, region, &x_position, &y_position, &carry);
	*p_x_position = (*p_x_position & 0xFFFF0000u) | (x_position & 0xFFFFu);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
	*p_carry = carry;
}

/* Tests whether the object's position falls inside a specific window region and updates the x position
   and carry flag accordingly. */
void check_window_bounds(uint32_t object, uint32_t *p_x_position, uint32_t *p_carry)
{
	uint32_t x_position = *p_x_position;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, region = 0;

	region = box_047216_ADDRESS;
	check_sprite_in_window(object, region, &x_position, &ignored, &carry);
	*p_x_position = (*p_x_position & 0xFFFF0000u) | (x_position & 0xFFFFu);
	*p_carry = carry;
}

/* Tests whether the object's position falls inside a second window region and updates the x position and
   carry flag accordingly. */
void check_second_window_bounds(uint32_t object, uint32_t *p_x_position, uint32_t *p_carry)
{
	uint32_t x_position = *p_x_position;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, region = 0;

	region = box_04721e_ADDRESS;
	check_sprite_in_window(object, region, &x_position, &ignored, &carry);
	*p_x_position = (*p_x_position & 0xFFFF0000u) | (x_position & 0xFFFFu);
	*p_carry = carry;
}

/* Tests whether a sprite's position falls inside a rectangular region and reports the result through the
   carry flag. */
void check_sprite_in_window(uint32_t object, uint32_t region, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_carry)
{
	uint16_t x_position = (uint16_t)*p_x_position;
	uint16_t y_position = (uint16_t)*p_y_position;
	uint32_t carry = *p_carry;

	if (unk_104318 != 0u)
		carry = 0u;
	else
	{
		x_position = io_read16(object + 0x50u);
		r82 = x_position;
		if (mem_read16(region + 2u) <= x_position || x_position < mem_read16(region))
			carry = 0u;
		else
		{
			y_position = io_read16(object + 0x54u);
			if (mem_read16(region + 6u) <= y_position || (int16_t)y_position < (int16_t)mem_read16(region + 4u))
				carry = 0u;
			else
				carry = 1u;
		}
	}
	*p_x_position = (*p_x_position & 0xFFFF0000u) | x_position;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | y_position;
	*p_carry = carry;
}

/* Searches for the nearest active sprite at the object's position, falls back to a map layer check when
   none is found, and returns the collision tile and distance. */
void check_sprite_collision(uint32_t tile_number, uint32_t object, uint8_t sr_system, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_target_slot, uint32_t *p_carry, uint32_t *p_extend)
{
	uint32_t y_distance = *p_y_distance;
	uint32_t x_position = *p_x_position;
	uint32_t y_position = *p_y_position;
	uint32_t carry = *p_carry;
	uint32_t extend = *p_extend;
	uint32_t zero = 0, negative = 0, overflow = 0;
	uint8_t d0 = 0;
	uint32_t ignored = 0;
	uint16_t stack = 0;
	uint32_t saved_r74 = 0, saved_r70 = 0, saved_r67 = 0, saved_r50 = 0;

	saved_r74 = r74;
	saved_r70 = r70;
	saved_r67 = r67;
	saved_r50 = r50;
	x_position = (x_position & ~0xFFu) | (r82 & 0xFFu);
	find_nearest_active_sprite((uint16_t)x_position, (uint16_t)y_position, object, &tile_number, &y_distance, p_target_slot, &zero, &negative, &overflow, &carry, &extend);
	stack = sr_system | (uint8_t)((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry);
	if (carry == 0u)
	{
		d0 = 0u;
		if ((io_read8(object + 2u) & 0x20u) != 0u)
			d0++;
		fetch_scroll_line_full_map_layer(d0, object, &ignored, &tile_number, p_tile_line, &y_distance, &x_position, &y_position, p_target_slot, &zero, &negative, &overflow, &carry, &extend);
		stack = sr_system | (uint8_t)((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry);
		y_distance = (y_distance & ~0xFFu) | (uint8_t)y_position;
		y_distance = (y_distance & ~0xFFFFu) | (uint16_t)(int8_t)y_distance;
		r79 = y_distance;
	}
	*p_tile_line = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
	extend = (stack >> 4) & 1u;
	carry = stack & 1u;
	r50 = saved_r50;
	r67 = saved_r67;
	r70 = saved_r70;
	r74 = saved_r74;
	*p_y_distance = y_distance;
	*p_x_position = (*p_x_position & 0xFFFF0000u) | (x_position & 0xFFFFu);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
	*p_carry = carry;
	*p_extend = extend;
}

/* Checks the map layer for a tile hit at the object's position and returns the tile number and Y
   distance for collision resolution. */
void check_map_collision(uint32_t tile_number, uint32_t object, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t y_distance = *p_y_distance;
	uint32_t x_position = *p_x_position;
	uint32_t y_position = *p_y_position;
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint8_t d0 = 0;
	uint32_t ignored = 0;
	uint32_t saved_r74 = 0, saved_r70 = 0, saved_r67 = 0, saved_r50 = 0;

	saved_r74 = r74;
	saved_r70 = r70;
	saved_r67 = r67;
	saved_r50 = r50;
	d0 = 0u;
	if ((io_read8(object + 2u) & 0x20u) != 0u)
		d0++;
	fetch_scroll_line_full_map_layer(d0, object, &ignored, &tile_number, p_tile_line, &y_distance, &x_position, &y_position, p_target_slot, &zero, &negative, &overflow, &carry, &extend);
	tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
	y_distance = (y_distance & ~0xFFu) | (uint8_t)y_position;
	y_distance = (y_distance & ~0xFFFFu) | (uint16_t)(int8_t)y_distance;
	r79 = y_distance;
	*p_tile_line = tile_number;
	r76 = *p_tile_line;
	r50 = saved_r50;
	r67 = saved_r67;
	r70 = saved_r70;
	r74 = saved_r74;
	*p_y_distance = y_distance;
	*p_x_position = (*p_x_position & 0xFFFF0000u) | (x_position & 0xFFFFu);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Updates the mounted enemy's map animations then dispatches its sub-state to check ground ahead or run
   the idle state machine. */
void mounted_ground_walk_handler(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t x_position = *p_x_position;
	uint32_t y_position = *p_y_position;
	uint16_t y_position_2 = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (r65 & 0xFF00u);
		y_position_2 = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_animations((uint16_t)x_position, y_position_2, *p_tile_number, enemy, p_collision_tile, p_y_distance, &y_position, &ignored, p_target_slot);
		switch ((uint32_t)(int8_t)io_read8(enemy + 0x73u))
		{
		case 0:
			x_position = (x_position & ~0xFF00u) | (r65 & 0xFF00u);
			y_position_2 = (uint16_t)(r67 & 0xFFFFu);
			check_ground_ahead_for_flip_enemy((uint16_t)x_position, y_position_2, *p_tile_number, enemy, p_collision_tile, p_y_distance, &y_position, p_target_slot);
			break;
		case 1:
			mounted_idle_state_dispatch(enemy, &x_position, p_tile_number, p_collision_tile, p_y_distance, &y_position);
			break;
		}
	}
	*p_x_position = x_position;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Checks for ground ahead of an enemy, flips the enemy's facing direction when no ground is found or
   advances its position and animation counter when ground exists. */
void check_ground_ahead_for_flip_enemy(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t target_x_position = 0, y_position_2 = 0;

	target_x_position = (uint16_t)x_position;
	r82 = target_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, &target_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
		enemy_set_flip_direction(enemy);
	else
	{
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		io_write8(enemy + 0x75u, 0u);
		io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(enemy + 0x13u, 0xAu);
		io_write8(enemy + 0x16u, 0u);
	}
	*p_target_x_position = (*p_target_x_position & 0xFFFF0000u) | (target_x_position & 0xFFFFu);
}

/* Dispatches the mounted enemy's idle state by reading its state byte, calling the appropriate reset,
   shoot, window-facing, or hurt handler. */
void mounted_idle_state_dispatch(uint32_t enemy, uint32_t *p_player_x, uint32_t *p_tile_number, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_direction)
{
	uint32_t y_distance = *p_y_distance;
	uint32_t direction = *p_direction;
	uint16_t d7 = 0;

	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(enemy + 0x75u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		reset_sprite_after_rank_change(enemy);
		break;
	case 4:
		mounted_shoot_advance(d7, enemy, p_player_x, p_tile_number, p_tile_line, &y_distance, &direction);
		break;
	case 8:
		update_group_window_facing_on_tick(enemy, &y_distance, &direction);
		break;
	case 12:
		tick_mounted_shoot_anim(enemy);
		break;
	case 16:
		handle_sprite_state_transitions(enemy);
		break;
	case 20:
		transition_to_wanted_state(enemy);
		break;
	case 24:
		enemy_clear_hurt_state(enemy);
		break;
	case 28:
		mounted_aim_step(d7, enemy, p_player_x, p_tile_number, p_tile_line, &y_distance, &direction);
		break;
	case 32:
		set_group_window_facing_state(enemy, &y_distance, &direction);
		break;
	}
	*p_y_distance = (*p_y_distance & 0xFFFF0000u) | (y_distance & 0xFFFFu);
	*p_direction = (*p_direction & 0xFFFF0000u) | (direction & 0xFFFFu);
}

/* Resets the object's timer, sets its rank-pair sprite, and advances the frame counter. */
void reset_sprite_after_rank_change(uint32_t object)
{
	io_write32(object + 0x48u, 0x156CCu);
	io_write8(object + 0x36u, 0u);
	io_write8(object + 0x74u, TABLE8(rank_pairs_01595c, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
	io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
}

/* Counts down the mounted enemy's shoot timer and on expiry advances its shooting animation, or resets
   the frame if the sprite is gone. */
void mounted_shoot_advance(uint32_t flags, uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint8_t d7 = 0;
	uint32_t sprite = 0;
	uint8_t t1 = 0;

	t1 = io_read8(enemy + 0x74u);
	io_write8(enemy + 0x74u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(enemy + 0x75u, io_read8(enemy + 0x75u) + 1u);
		compute_entity_sprite_speeds(enemy, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &flags, &sprite);
		if (io_read8(sprite + 0x12u) == 0u)
			io_write8(enemy + 0x75u, 0u);
		else
		{
			d7 = (uint8_t)((io_read8(enemy + 0x26u) & 0x80u) + 0x40u);
			io_write8(enemy + 0x26u, d7);
			io_write8(enemy + 0xA6u, d7);
			io_write8(enemy + 0x126u, d7);
			io_write8(enemy + 0x13u, 0x19u);
			io_write8(enemy + 0x16u, 0u);
			io_write8(enemy + 0x74u, 0x10u);
		}
	}
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* Decrements the group's window timer and when it reaches one, looks up the sprite facing toward the
   target and either clears the window counter or enters the window-facing state. */
void update_group_window_facing_on_tick(uint32_t group_object, uint32_t *p_speed, uint32_t *p_direction_result)
{
	uint32_t speed = *p_speed;
	uint32_t direction_result = *p_direction_result;
	uint32_t zero = 0, carry = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, ignored = 0;
	uint8_t t1 = 0;

	t1 = io_read8(group_object + 0x74u);
	io_write8(group_object + 0x74u, t1 - 1u);
	if (t1 == 1u)
	{
		a4 = group_object;
		lookup_sprite_table(a4, &ignored, &a6, &zero);
		compute_sprite_facing_from_offset(group_object, a4, a6, &speed, &direction_result, &ignored);
		check_group_in_window(group_object, &direction_result, &ignored, &carry);
		if (carry == 0u)
			io_write8(group_object + 0x75u, 0u);
		else
		{
			io_write8(group_object + 0x75u, io_read8(group_object + 0x75u) + 1u);
			d7 = io_read8(group_object + 0x28u);
			io_write8(group_object + 0x26u, d7);
			io_write8(group_object + 0xA6u, d7);
			io_write8(group_object + 0x126u, d7);
			io_write8(group_object + 0x13u, 0x19u);
			io_write8(group_object + 0x16u, 0u);
		}
	}
	*p_speed = (*p_speed & 0xFFFF0000u) | (speed & 0xFFFFu);
	*p_direction_result = (*p_direction_result & 0xFFFF0000u) | (direction_result & 0xFFFFu);
}

/* Advances the mounted-shooting animation frame and keeps the shooting flag set for this object. */
void tick_mounted_shoot_anim(uint32_t object)
{
	advance_mounted_shoot_timer(object);
}

/* Steps the object through its state machine, transitioning to the wanted-poster state or advancing to
   the next frame. */
void handle_sprite_state_transitions(uint32_t object)
{
	uint8_t t1 = 0, t2 = 0, t3 = 0;

	t1 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t1 & ~2u);
	if ((t1 & 2u) != 0u)
	{
		io_write8(object + 0x75u, 6u);
		io_write8(object + 0x13u, 0xAu);
		io_write8(object + 0x16u, 0u);
		return;
	}
	t2 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t2 & ~1u);
	if ((t2 & 1u) == 0u)
		return;
	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
	io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
	t3 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t3 & 0xEFu);
	if ((t3 & 0x10u) != 0u)
	{
		io_write8(object + 0x75u, 7u);
		io_write8(object + 0x74u, TABLE8(rank_pairs_01595c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		return;
	}
	io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
}

/* Switches the object to the wanted-poster state when the wanted-poster flag is already set. */
void transition_to_wanted_state(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write8(object + 0x75u, 6u);
		io_write8(object + 0x13u, 0xAu);
		io_write8(object + 0x16u, 0u);
	}
}

/* Clears the enemy's hurt or knocked-down state when the corresponding flag is set. */
void enemy_clear_hurt_state(uint32_t enemy)
{
	if ((io_read8(enemy + 0x16u) & 4u) != 0u)
		io_write8(enemy + 0x75u, 0u);
}

/* Counts down the mounted enemy's aim timer and on expiry resets the frame to state six with action type
   ten. */
void mounted_aim_step(uint32_t flags, uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint32_t sprite = 0;
	uint8_t t1 = 0;

	t1 = io_read8(enemy + 0x74u);
	io_write8(enemy + 0x74u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(enemy + 0x75u, io_read8(enemy + 0x75u) + 1u);
		compute_entity_sprite_speeds(enemy, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &flags, &sprite);
		if (io_read8(sprite + 0x12u) == 0u)
		{
			io_write8(enemy + 0x75u, 6u);
			io_write8(enemy + 0x13u, 0xAu);
			io_write8(enemy + 0x16u, 0u);
		}
	}
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* Looks up the sprite facing toward the target and sets the group's window-facing state, either exiting
   or entering the window-facing animation. */
void set_group_window_facing_state(uint32_t group_object, uint32_t *p_speed, uint32_t *p_direction_result)
{
	uint32_t zero = 0, carry = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, d5 = 0, d6 = 0, ignored = 0;

	a4 = group_object;
	lookup_sprite_table(a4, &ignored, &a6, &zero);
	compute_sprite_facing_from_offset(group_object, a4, a6, &d5, &d6, &ignored);
	check_group_in_window(group_object, &d6, &ignored, &carry);
	if (carry == 0u)
	{
		io_write8(group_object + 0x75u, 6u);
		io_write8(group_object + 0x13u, 0xAu);
		io_write8(group_object + 0x16u, 0u);
	}
	else
	{
		d7 = io_read8(group_object + 0x28u);
		io_write8(group_object + 0x26u, d7);
		io_write8(group_object + 0xA6u, d7);
		io_write8(group_object + 0x126u, d7);
		io_write8(group_object + 0x13u, 0x19u);
		io_write8(group_object + 0x16u, 0u);
		io_write8(group_object + 0x75u, 3u);
	}
	*p_speed = (*p_speed & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_direction_result = (*p_direction_result & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Checks whether the mounted enemy has transitioned and dispatches to the platform snap, active step, or
   spawn init handler based on its state byte. */
void update_mounted_state(uint32_t mounted_enemy, uint32_t *p_x_position, uint32_t *p_tile_line, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t y_position = *p_y_position;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(mounted_enemy, left_caller);
	if (left_caller == 0u)
	{
		switch ((uint32_t)(int8_t)io_read8(mounted_enemy + 0x73u))
		{
		case 0:
			mounted_platform_snap_handler((uint16_t)*p_x_position, *p_tile_line, mounted_enemy, p_collision_tile, p_y_distance, &y_position, p_target_slot);
			break;
		case 1:
			mounted_step_active_state(mounted_enemy, p_x_position, p_tile_line, p_collision_tile, p_y_distance, &y_position, p_target_slot);
			break;
		case 2:
			mounted_init_spawn_state((uint16_t)*p_x_position, *p_tile_line, mounted_enemy, p_collision_tile, p_y_distance, &y_position, p_target_slot);
			break;
		}
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Refreshes sprite visibility, advances the enemy's sub-state, resets its state and animation fields,
   then checks for a ground platform to snap onto. */
void mounted_platform_snap_handler(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t d6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	refresh_sprite_visibility(enemy);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, enemy, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	io_write8(enemy + 0x75u, 0u);
	io_write8(enemy + 0x13u, 0x18u);
	io_write8(enemy + 0x16u, 0u);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	mounted_check_ground_platform(x_position, y_position, tile_number, enemy, p_collision_tile, p_y_distance, &d6, p_target_slot);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Checks for a sprite collision at the mounted enemy's position and, on hitting tile type eleven or
   twelve, snaps the enemy onto the platform and adjusts its facing flags. */
void mounted_check_ground_platform(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_adjusted_x, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t adjusted_x = 0, target_slot = 0, y_position_2 = 0;
	uint32_t t1 = 0, t2 = 0;

	adjusted_x = (uint16_t)x_position;
	r82 = adjusted_x;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_tile_line, p_y_distance, &adjusted_x, &y_position_2, &target_slot, &carry, &extend);
	r76 = *p_tile_line;
	if (carry)
	{
		if ((uint8_t)r76 == 0xBu)
		{
			io_write8(enemy + 3u, io_read8(enemy + 3u) & 0xCFu);
			io_write8(enemy + 3u, io_read8(enemy + 3u) | 0x20u);
			io_write8(enemy + 6u, 8u);
			io_write8(enemy + 0x86u, 8u);
			io_write8(enemy + 0x106u, 8u);
			t1 = io_read32(enemy + 0x50u) + ((uint32_t)(int16_t)io_read16(target_slot + 0x40u) << 8);
			io_write16(enemy + 0x52u, t1);
			io_write16(enemy + 0x50u, t1 >> 16);
			t2 = io_read32(enemy + 0x54u) + ((uint32_t)(int16_t)io_read16(target_slot + 0x42u) << 8);
			io_write16(enemy + 0x56u, t2);
			io_write16(enemy + 0x54u, t2 >> 16);
		}
		else if ((uint8_t)r76 == 0xCu)
		{
			io_write8(enemy + 3u, io_read8(enemy + 3u) & 0xCFu);
			io_write8(enemy + 3u, io_read8(enemy + 3u) | 0x10u);
			io_write8(enemy + 6u, 0x20u);
			io_write8(enemy + 0x86u, 0x20u);
			io_write8(enemy + 0x106u, 0x20u);
			t1 = io_read32(enemy + 0x50u) + ((uint32_t)(int16_t)io_read16(target_slot + 0x40u) << 8);
			io_write16(enemy + 0x52u, t1);
			io_write16(enemy + 0x50u, t1 >> 16);
			t2 = io_read32(enemy + 0x54u) + ((uint32_t)(int16_t)io_read16(target_slot + 0x42u) << 8);
			io_write16(enemy + 0x56u, t2);
			io_write16(enemy + 0x54u, t2 >> 16);
		}
	}
	*p_adjusted_x = (*p_adjusted_x & 0xFFFF0000u) | (adjusted_x & 0xFFFFu);
	*p_target_slot = target_slot;
}

/* Checks the ground platform, then dispatches the mounted enemy's active sub-state (shoot, walk, hurt,
   or facing) and returns the adjusted x position. */
void mounted_step_active_state(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_adjusted_x, uint32_t *p_target_slot)
{
	uint32_t x_position = *p_x_position;
	uint16_t d7 = 0, y_position = 0;
	uint32_t d6 = 0;

	x_position = (x_position & ~0xFF00u) | (r65 & 0xFF00u);
	y_position = (uint16_t)(r67 & 0xFFFFu);
	mounted_check_ground_platform((uint16_t)x_position, y_position, *p_y_position, enemy, p_tile_line, p_y_distance, &d6, p_target_slot);
	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(enemy + 0x75u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		d6 = enter_mounted_shoot_state(d6, enemy);
		break;
	case 4:
		mounted_walk_cycle(d7, enemy, &x_position, p_y_position, p_tile_line, p_y_distance, &d6);
		break;
	case 8:
		mounted_walk_step(enemy, p_y_distance, &d6);
		break;
	case 12:
		advance_shoot_timer(enemy);
		break;
	case 16:
		enemy_update_hurt_timer(enemy);
		break;
	case 20:
		enemy_force_hurt_state(enemy);
		break;
	case 24:
		enemy_set_facing_right(enemy);
		break;
	}
	*p_x_position = x_position;
	*p_adjusted_x = (*p_adjusted_x & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Checks the ground platform for a spawning mounted enemy, sets its sound and sub-state to one, and
   returns the adjusted x position. */
void mounted_init_spawn_state(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_adjusted_x, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t adjusted_x = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	mounted_check_ground_platform(x_position, y_position, tile_number, enemy, p_tile_line, p_y_distance, &adjusted_x, p_target_slot);
	io_write8(enemy + 0x74u, TABLE8(rank_pairs_01595c, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
	io_write8(enemy + 0x73u, 1u);
	io_write8(enemy + 0x75u, 1u);
	io_write8(enemy + 0x72u, 0u);
	*p_adjusted_x = (*p_adjusted_x & 0xFFFF0000u) | (adjusted_x & 0xFFFFu);
}

/* When the object is in the shoot window, enters the mounted-shooting state by selecting the animation
   table and clearing the shooting flag. */
uint32_t enter_mounted_shoot_state(uint32_t x_position, uint32_t object)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;

	check_group_in_window(object, &x_position, &ignored, &carry);
	if (carry == 0u)
		return x_position;
	if (unk_10430B != 0u || unk_104300 != 0u || unk_106032 > 0x600u)
	{
		io_write32(object + 0x48u, 0x15694u);
		if ((io_read8(object + 2u) & 0x20u) != 0u)
			io_write32(object + 0x48u, 0x156B0u);
	}
	else
		io_write32(object + 0x48u, 0x156E8u);
	io_write8(object + 0x36u, 0u);
	io_write8(object + 0x74u, TABLE8(rank_pairs_01595c, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
	io_write8(object + 0x72u, 0u);
	io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
	io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
	return x_position;
}

/* Steps the mounted enemy's walk animation on a two-phase timer, setting facing right and resetting the
   state counter when the sprite disappears. */
void mounted_walk_cycle(uint32_t flags, uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint32_t sprite = 0;
	uint8_t t1 = 0;

	if (io_read8(enemy + 0x72u) == 0u)
	{
		io_write8(enemy + 0x74u, io_read8(enemy + 0x74u) - 1u);
		compute_entity_sprite_speeds(enemy, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &flags, &sprite);
		if (io_read8(sprite + 0x12u) == 0u)
			enemy_set_facing_right(enemy);
		else
			io_write8(enemy + 0x75u, io_read8(enemy + 0x75u) + 1u);
	}
	else
	{
		t1 = io_read8(enemy + 0x72u);
		io_write8(enemy + 0x72u, t1 - 1u);
		if (t1 == 1u)
		{
			io_write8(enemy + 0x74u, io_read8(enemy + 0x74u) - 1u);
			compute_entity_sprite_speeds(enemy, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &flags, &sprite);
			if (io_read8(sprite + 0x12u) == 0u)
				enemy_set_facing_right(enemy);
			else
				io_write8(enemy + 0x75u, io_read8(enemy + 0x75u) + 1u);
		}
	}
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* Steps the mounted enemy's walk animation, turning to face the player when outside the shoot window. */
void mounted_walk_step(uint32_t enemy, uint32_t *p_angle_x, uint32_t *p_angle_y)
{
	uint32_t zero = 0, carry = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, d5 = 0, d6 = 0, ignored = 0;
	uint8_t t1 = 0;

	a4 = enemy;
	lookup_sprite_table(a4, &ignored, &a6, &zero);
	compute_sprite_facing_from_offset(enemy, a4, a6, &d5, &d6, &ignored);
	d7 = io_read8(enemy + 0x28u);
	io_write8(enemy + 0x26u, d7);
	io_write8(enemy + 0xA6u, d7);
	io_write8(enemy + 0x126u, d7);
	io_write8(enemy + 0x13u, 0x19u);
	io_write8(enemy + 0x16u, 0u);
	t1 = io_read8(enemy + 0x74u);
	io_write8(enemy + 0x74u, t1 - 1u);
	if (t1 > 1u)
		io_write8(enemy + 0x75u, io_read8(enemy + 0x75u) - 1u);
	else
	{
		check_group_in_window(enemy, &d6, &ignored, &carry);
		if (carry == 0u)
			enemy_set_facing_right(enemy);
		else
			io_write8(enemy + 0x75u, io_read8(enemy + 0x75u) + 1u);
	}
	*p_angle_x = (*p_angle_x & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_angle_y = (*p_angle_y & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Advances the mounted-shooting animation frame and keeps the shooting flag set for this object. */
void advance_shoot_timer(uint32_t object)
{
	advance_mounted_shoot_timer(object);
}

/* Counts down the enemy's hurt timer, clearing knockdown and invisible flags when it expires, and may
   trigger a rank-pair sound and state transition. */
void enemy_update_hurt_timer(uint32_t enemy)
{
	uint8_t t1 = 0, t2 = 0, t3 = 0;

	t1 = io_read8(enemy + 0x39u);
	io_write8(enemy + 0x39u, t1 & ~2u);
	if ((t1 & 2u) != 0u)
	{
		io_write8(enemy + 0x75u, 6u);
		return;
	}
	t2 = io_read8(enemy + 0x39u);
	io_write8(enemy + 0x39u, t2 & ~1u);
	if ((t2 & 1u) == 0u)
		return;
	io_write8(enemy + 0x16u, io_read8(enemy + 0x16u) & ~4u);
	io_write8(enemy + 0x96u, io_read8(enemy + 0x96u) & ~4u);
	io_write8(enemy + 0x116u, io_read8(enemy + 0x116u) & ~4u);
	t3 = io_read8(enemy + 0x39u);
	io_write8(enemy + 0x39u, t3 & 0xEFu);
	if ((t3 & 0x10u) != 0u)
	{
		io_write8(enemy + 0x75u, 1u);
		io_write8(enemy + 0x72u, 0x10u);
		io_write8(enemy + 0x74u, TABLE8(rank_pairs_01593c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		return;
	}
	io_write8(enemy + 0x75u, io_read8(enemy + 0x75u) + 1u);
}

/* Forces the enemy into the knocked-down hurt state when the flag at offset 0x16 is set. */
void enemy_force_hurt_state(uint32_t enemy)
{
	if ((io_read8(enemy + 0x16u) & 4u) != 0u)
		io_write8(enemy + 0x75u, 6u);
}

/* Sets the enemy's facing direction to right and resets its state counter to zero. */
void enemy_set_facing_right(uint32_t enemy)
{
	io_write8(enemy + 0x73u, 2u);
	io_write8(enemy + 0x75u, 0u);
}

/* Updates the mounted enemy's map animations and dispatches to the platform snap, walk state, or shoot
   state handler based on its state byte. */
void update_mounted_walk_cycle(uint32_t mounted_enemy, uint32_t *p_x_position, uint32_t *p_tile_line, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t x_position = *p_x_position;
	uint32_t y_position = *p_y_position;
	uint16_t d7 = 0, y_position_2 = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(mounted_enemy, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (r65 & 0xFF00u);
		y_position_2 = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_animations((uint16_t)x_position, y_position_2, *p_tile_line, mounted_enemy, p_collision_tile, p_y_distance, &y_position, &ignored, p_target_slot);
		d7 = (uint16_t)((uint32_t)(int8_t)io_read8(mounted_enemy + 0x73u) << 2);
		switch ((uint32_t)(int16_t)d7)
		{
		case 0:
			mounted_platform_snap_handler((uint16_t)x_position, *p_tile_line, mounted_enemy, p_collision_tile, p_y_distance, &y_position, p_target_slot);
			break;
		case 4:
			mounted_walk_state_dispatch(mounted_enemy, &x_position, p_tile_line, p_collision_tile, p_y_distance, &y_position);
			break;
		case 8:
			init_mounted_shoot_state(d7, mounted_enemy);
			break;
		}
	}
	*p_x_position = x_position;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Dispatches the mounted enemy's walk state by reading its state byte, calling the appropriate
   walk-cycle, shoot, hurt, or facing-right handler. */
void mounted_walk_state_dispatch(uint32_t enemy, uint32_t *p_player_x, uint32_t *p_tile_number, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_direction)
{
	uint32_t y_distance = *p_y_distance;
	uint32_t direction = *p_direction;
	uint16_t d7 = 0;

	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(enemy + 0x75u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 4:
		mounted_walk_cycle(d7, enemy, p_player_x, p_tile_number, p_tile_line, &y_distance, &direction);
		break;
	case 8:
		mounted_walk_step(enemy, &y_distance, &direction);
		break;
	case 12:
		advance_shoot_timer(enemy);
		break;
	case 16:
		enemy_update_hurt_timer(enemy);
		break;
	case 20:
		enemy_force_hurt_state(enemy);
		break;
	case 24:
		enemy_set_facing_right(enemy);
		break;
	case 0:
		direction = mounted_enter_shoot_state(direction, enemy);
		break;
	}
	*p_y_distance = (*p_y_distance & 0xFFFF0000u) | (y_distance & 0xFFFFu);
	*p_direction = (*p_direction & 0xFFFF0000u) | (direction & 0xFFFFu);
}

/* Initializes the mounted-shooting state by setting direction, clearing timers, and generating a random
   animation frame delay. */
void init_mounted_shoot_state(uint32_t flags, uint32_t object)
{
	flags = (flags & ~0xFFu) | 0x40u;
	if ((int8_t)io_read8(object + 0x26u) < 0)
		flags = (flags & ~0xFFu) | (uint8_t)(0u - flags);
	io_write8(object + 0x26u, flags);
	io_write8(object + 0xA6u, flags);
	io_write8(object + 0x126u, flags);
	flags = generate_random_seed(flags);
	io_write8(object + 0x72u, ((uint8_t)flags >> 2) + 0x40u);
	io_write8(object + 0x2Au, 1u);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x74u, 0u);
}

/* Sets the facing direction based on the player's position and enters the mounted shooting state. */
uint32_t mounted_enter_shoot_state(uint32_t x_position, uint32_t enemy)
{
	uint8_t d7 = 0;

	d7 = 0x40u;
	if (io_read16(enemy + 0x50u) >= 0x100u)
		d7 = (uint8_t)(0u - d7);
	io_write8(enemy + 0x26u, d7);
	io_write8(enemy + 0xA6u, d7);
	io_write8(enemy + 0x126u, d7);
	io_write8(enemy + 0x16u, io_read8(enemy + 0x16u) | 1u);
	io_write8(enemy + 0x96u, io_read8(enemy + 0x96u) | 1u);
	io_write8(enemy + 0x116u, io_read8(enemy + 0x116u) | 1u);
	return enter_mounted_shoot_state(x_position, enemy);
}

/* Updates the mounted enemy's map animations then dispatches its sub-state to walk with collision, shoot
   with collision stepping, or check sprite collision. */
void mounted_walk_shoot_handler(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t x_position = *p_x_position;
	uint32_t tile_number = *p_tile_number;
	uint32_t y_position = *p_y_position;
	uint16_t y_position_2 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (r65 & 0xFF00u);
		y_position_2 = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_animations((uint16_t)x_position, y_position_2, tile_number, enemy, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
		switch ((uint32_t)(int8_t)io_read8(enemy + 0x73u))
		{
		case 0:
			x_position = (x_position & ~0xFF00u) | (r65 & 0xFF00u);
			y_position_2 = (uint16_t)(r67 & 0xFFFFu);
			mounted_walk_collision_check((uint16_t)x_position, y_position_2, tile_number, enemy, p_collision_tile, p_y_distance, &y_position, p_target_slot);
			break;
		case 1:
			mounted_check_collision_and_step(enemy, &x_position, &tile_number, p_collision_tile, p_y_distance, &y_position, p_target_slot);
			break;
		case 2:
			x_position = (x_position & ~0xFF00u) | (r65 & 0xFF00u);
			y_position_2 = (uint16_t)(r67 & 0xFFFFu);
			mounted_check_sprite_collision((uint16_t)x_position, y_position_2, tile_number, enemy, p_collision_tile, p_y_distance, &y_position, p_target_slot);
			break;
		}
	}
	*p_x_position = x_position;
	*p_tile_number = tile_number;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Checks for a sprite collision during the mounted enemy's walk, flipping direction when nothing is
   found or applying the platform offset and resetting to idle state on contact. */
void mounted_walk_collision_check(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_adjusted_x, uint32_t *p_target_slot)
{
	uint32_t tile_line = *p_tile_line;
	uint32_t carry = 0, extend = 0;
	uint32_t adjusted_x = 0, y_position_2 = 0;

	adjusted_x = (uint16_t)x_position;
	r82 = adjusted_x;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, &tile_line, p_y_distance, &adjusted_x, &y_position_2, p_target_slot, &carry, &extend);
	r76 = tile_line;
	if (carry == 0u)
		enemy_set_flip_direction(enemy);
	else
	{
		tile_line = (tile_line & ~0xFFu) | (r76 & 0xFFu);
		apply_offset_to_position((uint8_t)tile_line, enemy, *p_target_slot);
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		io_write8(enemy + 0x75u, 0u);
		io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(enemy + 0x13u, 0x18u);
		io_write8(enemy + 0x16u, 0u);
	}
	*p_tile_line = tile_line;
	*p_adjusted_x = (*p_adjusted_x & 0xFFFF0000u) | (adjusted_x & 0xFFFFu);
}

/* Checks the mounted enemy for a sprite collision, flips it away when clear or applies the offset and
   steps its mounted-shoot state machine when hit. */
void mounted_check_collision_and_step(uint32_t enemy, uint32_t *p_position_flags, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0;
	uint32_t d6 = 0, y_position = 0;

	d6 = (uint16_t)((*p_position_flags & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = d6;
	y_position = (uint16_t)r67;
	check_sprite_collision(*p_tile_number, enemy, 0u, &collision_tile, p_y_distance, &d6, &y_position, p_target_slot, &carry, &extend);
	r76 = collision_tile;
	if (carry == 0u)
		enemy_set_flip_direction(enemy);
	else
	{
		collision_tile = (collision_tile & ~0xFFu) | (r76 & 0xFFu);
		apply_offset_to_position((uint8_t)collision_tile, enemy, *p_target_slot);
		io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		d7 = (uint16_t)((uint32_t)(int8_t)io_read8(enemy + 0x75u) << 2);
		switch ((uint32_t)(int16_t)d7)
		{
		case 0:
			enemy_set_sound_and_advance(enemy);
			break;
		case 4:
			mounted_shoot_cycle_step(d7, enemy, p_position_flags, p_tile_number, &collision_tile, p_y_distance, &d6);
			break;
		case 8:
			mounted_shoot_step(enemy, p_y_distance, &d6);
			break;
		case 12:
			advance_mounted_shoot_timer(enemy);
			break;
		case 16:
			handle_mounted_shoot_release(enemy);
			break;
		case 20:
			force_mounted_shoot_cancel(enemy);
			break;
		case 24:
			advance_mounted_shoot_frame(d7, enemy);
			break;
		case 28:
			mounted_aim_cycle_step(d7, enemy, p_position_flags, p_tile_number, &collision_tile, p_y_distance, &d6);
			break;
		case 32:
			mounted_draw_weapon_step(enemy, p_y_distance, &d6);
			break;
		}
	}
	*p_collision_tile = collision_tile;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Checks for a sprite collision at the mounted enemy's position, flips its facing on a miss, or applies
   the offset and transitions its state on a hit. */
void mounted_check_sprite_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_adjusted_x, uint32_t *p_target_slot)
{
	uint32_t tile_line = *p_tile_line;
	uint32_t carry = 0, extend = 0;
	uint16_t y_low = 0;
	uint32_t d6 = 0, y_position_2 = 0;

	d6 = (uint16_t)x_position;
	r82 = d6;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, &tile_line, p_y_distance, &d6, &y_position_2, p_target_slot, &carry, &extend);
	r76 = tile_line;
	if (carry == 0u)
		enemy_set_flip_direction(enemy);
	else
	{
		tile_line = (tile_line & ~0xFFu) | (r76 & 0xFFu);
		apply_offset_to_position((uint8_t)tile_line, enemy, *p_target_slot);
		switch ((uint32_t)(int8_t)r76)
		{
		case 3:
			y_low = (uint16_t)(r70 & 0xFFFFu);
			tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
			check_rider_landing_surface(x_position, y_position, y_low, tile_number, enemy, &tile_line, p_y_distance, &d6, p_target_slot);
			break;
		case 1:
			set_object_state_facing_right(enemy);
			break;
		case 2:
			set_object_state_facing_left(enemy);
			break;
		case 4:
			set_object_state_two(enemy);
			break;
		case 5:
			set_object_state_seventeen(enemy);
			break;
		case 6:
			clear_object_data();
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
			set_object_state_one(enemy);
			break;
		case 8:
			set_object_state_38(enemy);
			break;
		}
	}
	*p_tile_line = tile_line;
	*p_adjusted_x = (*p_adjusted_x & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Sets the enemy's object type to 7 and flips the facing direction of the enemy and its shadow sprites. */
void enemy_set_flip_direction(uint32_t enemy)
{
	uint8_t d7 = 0;

	io_write8(enemy + 0x2Au, 7u);
	io_write8(enemy + 0x73u, 0u);
	d7 = (uint8_t)((io_read8(enemy + 0x26u) & 0x80u) + 0x40u);
	io_write8(enemy + 0x26u, d7);
	io_write8(enemy + 0xA6u, d7);
	io_write8(enemy + 0x126u, d7);
}

/* Selects a sound command based on game state and enemy position, plays it, and advances the enemy's
   state counter. */
void enemy_set_sound_and_advance(uint32_t enemy)
{
	if (unk_10430B != 0u || unk_104300 != 0u || unk_106032 > 0x600u)
	{
		io_write32(enemy + 0x48u, 0x15694u);
		if (io_read8(enemy + 0x20u) != 6u)
			io_write32(enemy + 0x48u, 0x156CCu);
	}
	else
		io_write32(enemy + 0x48u, 0x15704u);
	io_write8(enemy + 0x36u, 0u);
	io_write8(enemy + 0x74u, TABLE8(rank_pairs_01593c, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
	io_write8(enemy + 0x75u, io_read8(enemy + 0x75u) + 1u);
}

/* Counts down the mounted enemy's shoot-cycle timer and on expiry cycles to the next shooting frame. */
void mounted_shoot_cycle_step(uint32_t flags, uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint32_t sprite = 0;
	uint8_t t1 = 0;

	t1 = io_read8(enemy + 0x74u);
	io_write8(enemy + 0x74u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(enemy + 0x75u, io_read8(enemy + 0x75u) + 1u);
		compute_entity_sprite_speeds(enemy, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &flags, &sprite);
		if (io_read8(sprite + 0x12u) == 0u)
			cycle_mounted_shoot_frame(flags, enemy);
	}
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* Steps the mounted shooting animation, cycling frames or turning to face the player when outside the
   shoot window. */
void mounted_shoot_step(uint32_t enemy, uint32_t *p_angle_x, uint32_t *p_angle_y)
{
	uint32_t zero = 0, carry = 0;
	uint8_t d7_2 = 0;
	uint32_t a4 = 0, a6 = 0, d5 = 0, d6 = 0, d7 = 0, ignored = 0;

	a4 = enemy;
	lookup_sprite_table(a4, &ignored, &a6, &zero);
	compute_sprite_facing_from_offset(enemy, a4, a6, &d5, &d6, &d7);
	check_group_in_window(enemy, &d6, &d7, &carry);
	if (carry == 0u)
		cycle_mounted_shoot_frame(d7, enemy);
	else
	{
		io_write8(enemy + 0x75u, io_read8(enemy + 0x75u) + 1u);
		d7_2 = io_read8(enemy + 0x28u);
		io_write8(enemy + 0x26u, d7_2);
		io_write8(enemy + 0xA6u, d7_2);
		io_write8(enemy + 0x126u, d7_2);
		io_write8(enemy + 0x16u, io_read8(enemy + 0x16u) & ~4u);
		io_write8(enemy + 0x96u, io_read8(enemy + 0x96u) & ~4u);
		io_write8(enemy + 0x116u, io_read8(enemy + 0x116u) & ~4u);
	}
	*p_angle_x = (*p_angle_x & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_angle_y = (*p_angle_y & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* While the object is in mounted-shooting state, advances its animation frame and keeps the shooting
   flag set. */
void advance_mounted_shoot_timer(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
		io_write8(object + 0x39u, io_read8(object + 0x39u) | 0x10u);
	}
}

/* Handles the mounted shooting release: if the shoot-hold bit is set, enters the dismount state;
   otherwise clears the shooting flag and advances the animation frame or enters the next state. */
void handle_mounted_shoot_release(uint32_t object)
{
	uint8_t t1 = 0, t2 = 0, t3 = 0;

	t1 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t1 & ~2u);
	if ((t1 & 2u) != 0u)
	{
		io_write8(object + 0x75u, 6u);
		io_write8(object + 0x13u, 0x1Au);
		io_write8(object + 0x16u, 0u);
		return;
	}
	t2 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t2 & ~1u);
	if ((t2 & 1u) == 0u)
		return;
	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
	io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
	t3 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t3 & 0xEFu);
	if ((t3 & 0x10u) != 0u)
	{
		io_write8(object + 0x75u, 7u);
		io_write8(object + 0x74u, TABLE8(rank_pairs_01593c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		return;
	}
	io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
}

/* Forces the mounted shooting state to cancel immediately, entering the dismount state and clearing the
   shooting flag. */
void force_mounted_shoot_cancel(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write8(object + 0x75u, 6u);
		io_write8(object + 0x13u, 0x1Au);
		io_write8(object + 0x16u, 0u);
	}
}

/* Advances the mounted-shooting animation frame when the object's shooting flag is set. */
void advance_mounted_shoot_frame(uint16_t direction, uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) == 0u)
		return;
	cycle_mounted_shoot_frame(direction, object);
}

/* Advances the mounted-shooting animation to the next frame by cycling the direction byte and generating
   a new random delay. */
void cycle_mounted_shoot_frame(uint32_t flags, uint32_t object)
{
	flags = (flags & ~0xFFu) | io_read8(object + 0x26u);
	flags = flags & ~0x7Fu;
	flags = (flags & ~0xFFu) | (uint8_t)(flags + 0x40u);
	io_write8(object + 0x26u, flags);
	io_write8(object + 0xA6u, flags);
	io_write8(object + 0x126u, flags);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x75u, 0u);
	flags = generate_random_seed(flags);
	io_write8(object + 0x72u, ((uint8_t)flags >> 2) + 0x20u);
}

/* Counts down the mounted enemy's aim-cycle timer and on expiry resets the frame to state six with
   action type twenty-six. */
void mounted_aim_cycle_step(uint32_t flags, uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint32_t sprite = 0;
	uint8_t t1 = 0;

	t1 = io_read8(enemy + 0x74u);
	io_write8(enemy + 0x74u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(enemy + 0x75u, io_read8(enemy + 0x75u) + 1u);
		compute_entity_sprite_speeds(enemy, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &flags, &sprite);
		if (io_read8(sprite + 0x12u) == 0u)
		{
			io_write8(enemy + 0x75u, 6u);
			io_write8(enemy + 0x13u, 0x1Au);
			io_write8(enemy + 0x16u, 0u);
		}
	}
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* Steps the mounted draw-weapon animation, switching between forward and backward facing states based on
   the shoot window. */
void mounted_draw_weapon_step(uint32_t enemy, uint32_t *p_angle_x, uint32_t *p_angle_y)
{
	uint32_t zero = 0, carry = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, d5 = 0, d6 = 0, ignored = 0;

	a4 = enemy;
	lookup_sprite_table(a4, &ignored, &a6, &zero);
	compute_sprite_facing_from_offset(enemy, a4, a6, &d5, &d6, &ignored);
	check_group_in_window(enemy, &d6, &ignored, &carry);
	if (carry == 0u)
	{
		io_write8(enemy + 0x75u, 6u);
		io_write8(enemy + 0x13u, 0x1Au);
		io_write8(enemy + 0x16u, 0u);
	}
	else
	{
		d7 = io_read8(enemy + 0x28u);
		io_write8(enemy + 0x26u, d7);
		io_write8(enemy + 0xA6u, d7);
		io_write8(enemy + 0x126u, d7);
		io_write8(enemy + 0x13u, 0x19u);
		io_write8(enemy + 0x16u, 0u);
		io_write8(enemy + 0x75u, 3u);
	}
	*p_angle_x = (*p_angle_x & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_angle_y = (*p_angle_y & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Updates the first mounted horse enemy by checking for state twenty, then dispatching its sub-state to
   initialise, step the first state machine, or count down the shoot timer. */
void mounted_horse_update_first(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_tile_line, uint32_t *p_adjusted_x, uint32_t *p_y_distance)
{
	uint32_t adjusted_x = *p_adjusted_x;
	uint32_t y_distance = *p_y_distance;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller == 0u)
	{
		switch ((uint32_t)(int8_t)io_read8(enemy + 0x73u))
		{
		case 0:
			init_enemy_appearance(enemy);
			break;
		case 1:
			mounted_horse_state_step_first(enemy, p_x_position, p_y_position, p_tile_line, &adjusted_x, &y_distance);
			break;
		case 2:
			update_mounted_shoot_countdown(enemy);
			break;
		}
	}
	*p_adjusted_x = (*p_adjusted_x & 0xFFFF0000u) | (adjusted_x & 0xFFFFu);
	*p_y_distance = (*p_y_distance & 0xFFFF0000u) | (y_distance & 0xFFFFu);
}

/* Sets the enemy's animation frame, facing direction, and sprite visibility flags, and resets its state
   to the initial spawn configuration. */
void init_enemy_appearance(uint32_t enemy)
{
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	io_write8(enemy + 0x75u, 0u);
	io_write8(enemy + 3u, io_read8(enemy + 3u) | 0x10u);
	io_write8(enemy + 0x19u, 0x40u);
	io_write8(enemy + 0x99u, 0x40u);
	io_write8(enemy + 0x119u, 0x20u);
	if (unk_104300 == 4u)
	{
		io_write8(enemy + 0x19u, 0x20u);
		io_write8(enemy + 0x99u, 0x20u);
	}
	refresh_sprite_visibility(enemy);
	if ((io_read8(enemy + 2u) & 0x20u) != 0u)
	{
		io_write8(enemy + 6u, 1u);
		io_write8(enemy + 0x86u, 1u);
		io_write8(enemy + 0x106u, 1u);
		io_write8(enemy + 0x19u, 0x20u);
		io_write8(enemy + 0x99u, 0x20u);
		io_write8(enemy + 0x119u, 0x20u);
	}
	io_write8(enemy + 0x13u, 0x1Bu);
	io_write8(enemy + 0x16u, 0u);
}

/* Steps the mounted horse enemy through its first state machine, dispatching on the sub-state byte to
   shoot, crouch, jump, lean back, or transition. */
void mounted_horse_state_step_first(uint32_t enemy, uint32_t *p_position_flags, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_x_position, uint32_t *p_y_position)
{
	uint32_t x_position = *p_x_position;
	uint32_t y_position = *p_y_position;
	uint16_t d7 = 0;

	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(enemy + 0x75u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		y_position = start_shoot_in_window(y_position, enemy);
		break;
	case 4:
		update_horse_wave_rider_state(d7, enemy, p_position_flags, p_tile_number, p_collision_tile, &x_position, &y_position);
		break;
	case 8:
		mounted_crouch_step(enemy, &x_position, &y_position);
		break;
	case 12:
		update_mounted_shoot_state(enemy);
		break;
	case 16:
		handle_walk_up_shoot_release(enemy);
		break;
	case 20:
		enemy_transition_to_next_state(enemy);
		break;
	case 24:
		reset_mounted_shoot_timer(enemy, &x_position, &y_position);
		break;
	case 28:
		update_horse_jump_timer(d7, enemy, p_position_flags, p_tile_number, p_collision_tile, &x_position, &y_position);
		break;
	case 32:
		mounted_lean_back_step(enemy, &x_position, &y_position);
		break;
	}
	*p_x_position = (*p_x_position & 0xFFFF0000u) | (x_position & 0xFFFFu);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Counts down the mounted shooting timer each frame; when it reaches zero or the countdown is disabled,
   resets the state to begin dismounting. */
void update_mounted_shoot_countdown(uint32_t object)
{
	uint8_t t1 = 0;

	if (unk_104317 == 0u)
	{
		t1 = io_read8(object + 0x74u);
		io_write8(object + 0x74u, t1 - 1u);
		if (t1 == 1u)
		{
			io_write8(object + 0x73u, 1u);
			io_write8(object + 0x75u, 0u);
		}
		return;
	}
	io_write8(object + 0x73u, 1u);
	io_write8(object + 0x75u, 0u);
}

/* Sets the mounted-shoot animation when the object's position falls inside the shoot window. */
uint32_t start_shoot_in_window(uint32_t x_position, uint32_t object)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;

	check_group_in_window(object, &x_position, &ignored, &carry);
	if (carry == 0u)
		return x_position;
	set_mounted_shoot_animation(object);
	return x_position;
}

/* Selects the animation table for the mounted shooting state based on game mode and player position,
   then clears the shooting flag and advances the animation frame. */
void set_mounted_shoot_animation(uint32_t object)
{
	if (unk_10430B != 0u || unk_104300 != 0u)
	{
		io_write32(object + 0x48u, 0x1565Cu);
		if (io_read8(object + 0x20u) == 6u)
			io_write32(object + 0x48u, 0x15624u);
	}
	else
	{
		if (unk_106032 > 0x900u)
		{
			io_write32(object + 0x48u, 0x15624u);
			if ((io_read8(object + 2u) & 0x20u) != 0u)
				io_write32(object + 0x48u, 0x15640u);
			io_write8(object + 0x36u, 0u);
			io_write8(object + 0x74u, TABLE8(rank_pairs_01593c, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
			io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
			io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
			io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
			io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
			return;
		}
		io_write32(object + 0x48u, 0x15678u);
	}
	if ((io_read8(object + 2u) & 0x20u) != 0u)
		io_write32(object + 0x48u, 0x15640u);
	io_write8(object + 0x36u, 0u);
	io_write8(object + 0x74u, TABLE8(rank_pairs_01593c, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
	io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
	io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
}
