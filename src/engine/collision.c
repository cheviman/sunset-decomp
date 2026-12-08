/**
 *    Name:        engine/collision.c
 *    Description: the collisions between objects' boxes
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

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
