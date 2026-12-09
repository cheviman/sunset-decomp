/**
 *    Name:        engine/streams.c
 *    Description: the command streams the objects and scenes run
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    09-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Reads a signed offset from the level data stream and stores it in the object's spawn position fields. */
void stream_handler_023d3c(uint32_t object, uint32_t *p_stream_value, uint32_t *p_table_pointer, uint32_t *p_stream_pointer)
{
	uint16_t stream_value = 0;

	*p_table_pointer = data_023d54_ADDRESS;
	stream_value = (uint16_t)((uint32_t)mem_read16(*p_stream_pointer) << 1);
	OBJECT(object + 0x80u)->base_offset_x = TABLE16(data_023d54, (uint32_t)(int16_t)stream_value);
	OBJECT(object + 0x100u)->base_offset_x = TABLE16(data_023d54, (uint32_t)(int16_t)stream_value);
	fetch_x_offset_0_7 = stream_value;
	*p_stream_pointer += 2u;
	*p_stream_value = (*p_stream_value & 0xFFFF0000u) | stream_value;
}

/* Searches the spawn table for the entry matching the object's position and stores the result. */
uint32_t lookup_spawn_table_entry(uint32_t object)
{
	uint8_t draw_order = 0;
	uint16_t count = 0, y = 0;
	uint32_t table_offset = 0;
	uint16_t rows_left = 0;

	y = OBJECT(object)->y;
	table_offset = 0u;
	count = 5u;
	fetch_x_offset_16_31 = 5u;
	do
	{
		if ((int16_t)TABLE16(data_023d94, 0x2u + (uint32_t)(int16_t)table_offset) <= (int16_t)y)
			break;
		table_offset = (uint16_t)(table_offset + 4u);
		rows_left = count - 1u;
		count = rows_left;
	} while (rows_left != 0xFFFFu);
	draw_order = (uint8_t)TABLE16(data_023d94, (uint32_t)(int16_t)table_offset);
	OBJECT(object)->draw_order = draw_order;
	OBJECT(object + 0x80u)->draw_order = draw_order;
	OBJECT(object + 0x100u)->draw_order = draw_order;
	OBJECT(object + 0x180u)->draw_order = draw_order;
	probe_tile_kind_0_15 = y;
	ground_distance_0_7 = table_offset;
	return table_offset;
}

/* Clears the byte at offset 0x2B and increments the stream handler's counter by two. */
void stream_handler_023db0(uint32_t object, uint32_t stream_data)
{
	OBJECT(object)->mirrored = 0u;
	stream_handler_023db4(stream_data);
}

/* Increments the enemy spawn counter by two. */
void stream_handler_023db4(uint32_t object)
{
	OBJECT(object)->colour_override += 2u;
}

/* Decreases the object's byte at offset 0x6C by two, used as a stream handler for a timed or animated
   object. */
void stream_handler_023dba(uint32_t object)
{
	OBJECT(object)->colour_override -= 2u;
}

/* Sets the object's word at offset 0x78 to a position based on whether it is below a threshold,
   increments a counter at offset 0x71, and stores the high byte of the position. */
void update_stream_position(uint32_t object)
{
	uint16_t x_speed = 0;

	x_speed = 0x480u;
	if ((uint16_t)OBJECT(object)->x_speed < 0x400u)
		x_speed = 0x380u;
	OBJECT(object)->x_speed = x_speed;
	OBJECT(object)->script_position++;
	probe_x_8_15 = x_speed;
}

/* Reads the source object's position, offsets the x by twenty and the y by minus one, and writes the
   result as the destination's target coordinates. */
uint32_t stream_handler_028506(uint32_t target_position, uint32_t source, uint32_t destination)
{
	target_position = (target_position & ~0xFFFFu) | OBJECT(source)->x;
	target_position = (target_position & ~0xFFFFu) | (uint16_t)(target_position + 0x14u);
	OBJECT(destination)->sprite_x = target_position;
	target_position = (target_position & ~0xFFFFu) | OBJECT(source)->y;
	target_position = (target_position & ~0xFFFFu) | (uint16_t)(target_position - 1u);
	OBJECT(destination)->sprite_y = target_position;
	OBJECT(destination)->y = target_position;
	probe_x_8_15 = target_position;
	stream_handler_0136ca(destination);
	return target_position;
}

/* Checks whether any active sprite in the sprite RAM is within a short distance of the rider's position
   on screen. */
uint32_t check_rider_screen_proximity(uint32_t rider)
{
	uint32_t sprite_nearby = 0;
	uint16_t d0 = 0, x_distance = 0;
	uint32_t object = 0;

	sprite_nearby = 0u;
	if (OBJECT(rider + 0x80u)->step != 0u)
		return sprite_nearby;
	object = SPRITE_RAM + 0x2880u;
	nearby_player = SPRITE_RAM + 0x2880u;
	do
	{
		if (OBJECT(object)->flags != 0u)
		{
			x_distance = (uint16_t)(OBJECT(object)->x - OBJECT(rider)->box_x + 0x28u);
			probe_x_8_15 = x_distance;
			if (x_distance < 0x50u)
			{
				d0 = (uint16_t)(OBJECT(object)->y - OBJECT(rider)->box_y + 0x28u);
				probe_x_8_15 = d0;
				sprite_nearby = d0 < 0x50u;
				if (d0 < 0x50u)
					break;
			}
		}
		object += 0x80u;
		nearby_player = object;
		sprite_nearby = object < SPRITE_RAM + 0x3880u;
	} while (object < SPRITE_RAM + 0x3880u);
	return sprite_nearby;
}

/* Tests whether the rider's position is below a distance threshold, using a tighter limit when a
   secondary flag is set. */
uint32_t check_rider_position_threshold(uint32_t rider)
{
	uint32_t carry = 0;

	if (OBJECT(rider)->sub_step != 0u)
	{
		carry = OBJECT(rider)->health < 0x50u;
		return carry;
	}
	carry = OBJECT(rider)->health < 0x100u;
	return carry;
}

/* Checks whether the destination's facing direction is in the expected range; if not, copies state from
   the source, otherwise sets the destination's direction byte. */
void stream_handler_028580(uint32_t source, uint32_t destination)
{
	if ((uint8_t)(((uint8_t)(OBJECT(destination)->angle - 0x38u) >> 4) - 3u) >= 3u)
	{
		stream_handler_02859a(source, destination);
		return;
	}
	OBJECT(destination)->draw_order = 0x10u;
}

/* Copies one byte of state from the source to the destination at offset six. */
void stream_handler_02859a(uint32_t source, uint32_t destination)
{
	OBJECT(destination)->draw_order = OBJECT(source)->draw_order;
}
