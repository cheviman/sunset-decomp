/**
 *    Name:        engine/streams.c
 *    Description: the command streams the objects and scenes run
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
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
	io_write16(object + 0xDCu, TABLE16(data_023d54, (uint32_t)(int16_t)stream_value));
	io_write16(object + 0x15Cu, TABLE16(data_023d54, (uint32_t)(int16_t)stream_value));
	r82 = stream_value;
	*p_stream_pointer += 2u;
	*p_stream_value = (*p_stream_value & 0xFFFF0000u) | stream_value;
}

/* Searches the spawn table for the entry matching the object's position and stores the result. */
uint32_t lookup_spawn_table_entry(uint32_t object)
{
	uint8_t d7 = 0;
	uint16_t count = 0, d4 = 0;
	uint32_t d5 = 0;
	uint16_t t1 = 0;

	d4 = io_read16(object + 0x54u);
	d5 = 0u;
	count = 5u;
	r84 = 5u;
	do
	{
		if ((int16_t)TABLE16(data_023d94, 0x2u + (uint32_t)(int16_t)d5) <= (int16_t)d4)
			break;
		d5 = (uint16_t)(d5 + 4u);
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	d7 = (uint8_t)TABLE16(data_023d94, (uint32_t)(int16_t)d5);
	io_write8(object + 6u, d7);
	io_write8(object + 0x86u, d7);
	io_write8(object + 0x106u, d7);
	io_write8(object + 0x186u, d7);
	r76 = d4;
	r79 = d5;
	return d5;
}

/* Clears the byte at offset 0x2B and increments the stream handler's counter by two. */
void stream_handler_023db0(uint32_t object, uint32_t stream_data)
{
	io_write8(object + 0x2Bu, 0u);
	stream_handler_023db4(stream_data);
}

/* Increments the enemy spawn counter by two. */
void stream_handler_023db4(uint32_t object)
{
	io_write8(object + 0x6Cu, io_read8(object + 0x6Cu) + 2u);
}

/* Decreases the object's byte at offset 0x6C by two, used as a stream handler for a timed or animated
   object. */
void stream_handler_023dba(uint32_t object)
{
	io_write8(object + 0x6Cu, io_read8(object + 0x6Cu) - 2u);
}

/* Sets the object's word at offset 0x78 to a position based on whether it is below a threshold,
   increments a counter at offset 0x71, and stores the high byte of the position. */
void update_stream_position(uint32_t object)
{
	uint16_t d0 = 0;

	d0 = 0x480u;
	if (io_read16(object + 0x78u) < 0x400u)
		d0 = 0x380u;
	io_write16(object + 0x78u, d0);
	io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
	r65 = d0;
}

/* Reads the source object's position, offsets the x by twenty and the y by minus one, and writes the
   result as the destination's target coordinates. */
uint32_t stream_handler_028506(uint32_t target_position, uint32_t source, uint32_t destination)
{
	target_position = (target_position & ~0xFFFFu) | io_read16(source + 0x50u);
	target_position = (target_position & ~0xFFFFu) | (uint16_t)(target_position + 0x14u);
	io_write16(destination + 0xCu, target_position);
	target_position = (target_position & ~0xFFFFu) | io_read16(source + 0x54u);
	target_position = (target_position & ~0xFFFFu) | (uint16_t)(target_position - 1u);
	io_write16(destination + 8u, target_position);
	io_write16(destination + 0x54u, target_position);
	r65 = target_position;
	stream_handler_0136ca(destination);
	return target_position;
}

/* Checks whether any active sprite in the sprite RAM is within a short distance of the rider's position
   on screen. */
uint32_t check_rider_screen_proximity(uint32_t rider)
{
	uint32_t carry = 0;
	uint16_t d0 = 0;
	uint32_t a1 = 0;

	carry = 0u;
	if (io_read8(rider + 0xF3u) != 0u)
		return carry;
	a1 = SPRITE_RAM + 0x2880u;
	r49 = SPRITE_RAM + 0x2880u;
	do
	{
		if (io_read8(a1 + 2u) != 0u)
		{
			d0 = (uint16_t)(io_read16(a1 + 0x50u) - io_read16(rider + 0x3Cu) + 0x28u);
			r65 = d0;
			if (d0 < 0x50u)
			{
				d0 = (uint16_t)(io_read16(a1 + 0x54u) - io_read16(rider + 0x3Eu) + 0x28u);
				r65 = d0;
				carry = d0 < 0x50u;
				if (d0 < 0x50u)
					break;
			}
		}
		a1 += 0x80u;
		r49 = a1;
		carry = a1 < SPRITE_RAM + 0x3880u;
	} while (a1 < SPRITE_RAM + 0x3880u);
	return carry;
}

/* Tests whether the rider's position is below a distance threshold, using a tighter limit when a
   secondary flag is set. */
uint32_t check_rider_position_threshold(uint32_t rider)
{
	uint32_t carry = 0;

	if (io_read8(rider + 0x75u) != 0u)
	{
		carry = io_read16(rider + 0xAu) < 0x50u;
		return carry;
	}
	carry = io_read16(rider + 0xAu) < 0x100u;
	return carry;
}

/* Checks whether the destination's facing direction is in the expected range; if not, copies state from
   the source, otherwise sets the destination's direction byte. */
void stream_handler_028580(uint32_t source, uint32_t destination)
{
	if ((uint8_t)(((uint8_t)(io_read8(destination + 0x26u) - 0x38u) >> 4) - 3u) >= 3u)
	{
		stream_handler_02859a(source, destination);
		return;
	}
	io_write8(destination + 6u, 0x10u);
}

/* Copies one byte of state from the source to the destination at offset six. */
void stream_handler_02859a(uint32_t source, uint32_t destination)
{
	io_write8(destination + 6u, io_read8(source + 6u));
}
