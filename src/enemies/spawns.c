/**
 *    Name:        enemies/spawns.c
 *    Description: where and when the outlaws come in
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Iterates the sub-objects of a wave spawner, dispatching each to update or run the spawner state
   depending on its type. */
void update_wave_spawner_objects(uint32_t object, uint32_t *p_count, uint32_t *p_frame_countdown, uint32_t *p_spawn_direction, uint32_t *p_spawn_speed_x, uint32_t *p_spawn_speed_y, uint32_t *p_frame_table)
{
	uint32_t frame_countdown = *p_frame_countdown;
	uint32_t a4 = 0, count = 0, d0 = 0;
	uint16_t stack = 0;
	uint16_t t1 = 0;
	uint32_t jump_target = 0;

	count = io_read8(object + 0x21u);
	count = (uint16_t)(count - 1u);
	a4 = object;
	do
	{
		stack = count;
		if (io_read32(a4 + 0x48u) != 0u)
		{
			*p_frame_table = io_read32(a4 + 0x48u);
			jump_target = mem_read32(*p_frame_table - 4u);
			switch (jump_target)
			{
			case update_wave_object_ADDRESS:
				update_wave_object(object, a4, &frame_countdown, p_spawn_direction, p_spawn_speed_x, p_spawn_speed_y, p_frame_table);
				break;
			case run_wave_spawner_state_ADDRESS:
				run_wave_spawner_state(object, a4, &frame_countdown, p_spawn_direction, p_spawn_speed_x, p_spawn_speed_y, p_frame_table);
				break;
			}
		}
		d0 = stack;
		t1 = d0 - 1u;
		count = t1;
		a4 += 0x80u;
	} while (t1 != 0xFFFFu);
	r65 = count;
	*p_count = count;
	*p_frame_countdown = (*p_frame_countdown & 0xFFFF0000u) | (frame_countdown & 0xFFFFu);
}

/* Updates a wave spawner object when the player is active, loading frame data or running the wave
   spawner depending on the spawner's type. */
void update_wave_object(uint32_t player, uint32_t spawner, uint32_t *p_frame_countdown, uint32_t *p_spawn_direction, uint32_t *p_spawn_speed_x, uint32_t *p_spawn_speed_y, uint32_t *p_frame_table)
{
	uint32_t frame_countdown = *p_frame_countdown;

	if ((int8_t)io_read8(player + 0x31u) >= 0)
	{
		switch ((uint32_t)(int8_t)io_read8(spawner + 0x36u))
		{
		case 0:
			load_frame_data(spawner, *p_frame_table);
			break;
		case 1:
			update_wave_spawner(player, spawner, &frame_countdown, p_spawn_direction, p_spawn_speed_x, p_spawn_speed_y, p_frame_table);
			break;
		}
	}
	*p_frame_countdown = (*p_frame_countdown & 0xFFFF0000u) | (frame_countdown & 0xFFFFu);
}

/* Reads a byte from the frame table at the current frame index into the object's data byte, reads a
   second byte from the alternate table, and increments the object's frame counter. */
void load_frame_data(uint32_t object, uint32_t frame_table)
{
	uint16_t d7 = 0;

	d7 = (uint16_t)((uint32_t)(int8_t)unk_104310 << 1);
	io_write8(object + 0x37u, mem_read8(mem_read32(frame_table) + (int16_t)d7));
	io_write8(object + 0x38u, mem_read8(mem_read32(frame_table + 4u) + (int16_t)((int16_t)d7 >> 1)));
	io_write8(object + 0x36u, io_read8(object + 0x36u) + 1u);
}

/* Decrements the wave spawner's frame countdown and, when it reaches one, reads the wave data to spawn
   or defer sprites and advances the frame data accordingly. */
void update_wave_spawner(uint32_t player, uint32_t spawner, uint32_t *p_frame_countdown, uint32_t *p_spawn_direction, uint32_t *p_spawn_speed_x, uint32_t *p_spawn_speed_y, uint32_t *p_spawn_data)
{
	uint16_t frame_countdown = (uint16_t)*p_frame_countdown;
	uint32_t spawn_speed_y = *p_spawn_speed_y;
	uint32_t spawn_data = *p_spawn_data;
	uint8_t direction = 0;
	uint16_t d2 = 0, d7 = 0;
	uint32_t a6 = 0, spawn_result = 0, sprite_table = 0;
	uint8_t t1 = 0;

	if ((io_read8(spawner + 0x39u) & 0x10u) != 0u && io_read8(spawner + 0x37u) != 0xFFu)
	{
		t1 = io_read8(spawner + 0x37u);
		io_write8(spawner + 0x37u, t1 - 1u);
		if (t1 == 1u)
		{
			d7 = (uint16_t)((uint32_t)(int8_t)unk_104310 << 1);
			r67 = mem_read16(mem_read32(spawn_data + 8u) + (int16_t)d7);
			spawn_speed_y = (spawn_speed_y & ~0xFFFFu) | mem_read16(mem_read32(spawn_data + 0xCu) + (int16_t)d7);
			r82 = spawn_speed_y;
			if (io_read16(spawner + 0x5Eu) < (uint16_t)spawn_speed_y)
				decrement_sprite_timer(spawner);
			else
			{
				a6 = mem_read32(spawn_data + 0x10u);
				r84 = 0u;
				spawn_speed_y = io_read8(spawner + 0x28u);
				if (io_read8(player + 0x2Bu) != 0u)
					spawn_speed_y = (uint8_t)(0u - spawn_speed_y);
				spawn_speed_y = (uint8_t)(spawn_speed_y + 8u);
				spawn_speed_y = spawn_speed_y >> 4;
				spawn_speed_y = (uint16_t)(spawn_speed_y << 1);
				r82 = spawn_speed_y;
				d2 = (uint16_t)(int8_t)mem_read8(a6 + spawn_speed_y);
				frame_countdown = (uint16_t)(int8_t)mem_read8(a6 + 1u + spawn_speed_y);
				if (io_read8(player + 0x2Bu) != 0u)
					d2 = (uint16_t)(0u - d2);
				r70 = (uint16_t)(d2 + io_read16(player + 0x50u));
				frame_countdown += io_read16(player + 0x54u);
				r74 = frame_countdown;
				direction = io_read8(spawner + 0x28u);
				sprite_table = mem_read32(spawn_data + 0x14u);
				spawn_or_defer_wave(direction, (uint8_t)frame_countdown, spawner, sprite_table, p_spawn_direction, p_spawn_speed_x, &spawn_speed_y, &spawn_result, &spawn_data);
				switch ((uint16_t)(spawn_result << 2))
				{
				case 0:
					spawn_data = advance_frame_data(spawner, spawn_data);
					break;
				case 4:
					set_frame_byte(spawner);
					break;
				case 8:
					decrement_sprite_timer(spawner);
					break;
				case 12:
					reset_sprite_timer(spawner);
					break;
				}
			}
		}
	}
	*p_frame_countdown = (*p_frame_countdown & 0xFFFF0000u) | frame_countdown;
	*p_spawn_speed_y = spawn_speed_y;
	*p_spawn_data = spawn_data;
}

/* Decrements the object's frame countdown; while it is above one it sets a flag and loads the next frame
   byte from the current table, otherwise it resets the flag and decrements the frame counter. */
uint32_t advance_frame_data(uint32_t object, uint32_t fallback_table)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x38u);
	io_write8(object + 0x38u, t1 - 1u);
	if (t1 != 1u)
	{
		io_write8(object + 0x39u, io_read8(object + 0x39u) | 1u);
		fallback_table = io_read32(object + 0x48u);
		io_write8(object + 0x37u, mem_read8(mem_read32(fallback_table) + 1u + (int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		return fallback_table;
	}
	io_write8(object + 0x39u, 1u);
	io_write8(object + 0x36u, io_read8(object + 0x36u) - 1u);
	return fallback_table;
}

/* Sets the object's byte at offset 0x37 to one. */
void set_frame_byte(uint32_t object)
{
	io_write8(object + 0x37u, 1u);
}

/* Sets the object's sprite timer to 2 and decrements its count at offset 0x36. */
void decrement_sprite_timer(uint32_t object)
{
	io_write8(object + 0x39u, 2u);
	io_write8(object + 0x36u, io_read8(object + 0x36u) - 1u);
}

/* Sets the object's sprite timer to 2 and decrements its count at offset 0x36. */
void reset_sprite_timer(uint32_t object)
{
	io_write8(object + 0x39u, 2u);
	io_write8(object + 0x36u, io_read8(object + 0x36u) - 1u);
}

/* Runs the wave spawner's current state: either loads the next frame data or processes the spawner to
   emit the next batch of wave sprites. */
void run_wave_spawner_state(uint32_t spawner_object, uint32_t wave_data, uint32_t *p_y_position, uint32_t *p_sprite_direction, uint32_t *p_speed_x, uint32_t *p_y_speed, uint32_t *p_frame_table)
{
	uint32_t y_position = *p_y_position;

	switch ((uint32_t)(int8_t)io_read8(wave_data + 0x36u))
	{
	case 0:
		load_frame_data(wave_data, *p_frame_table);
		break;
	case 1:
		process_wave_spawner(spawner_object, wave_data, &y_position, p_sprite_direction, p_speed_x, p_y_speed, p_frame_table);
		break;
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Decrements the wave data frame counter, and when it reaches one, loads the y speed from the data table
   and spawns the next batch of wave sprites with direction and speed data. */
void process_wave_spawner(uint32_t object, uint32_t wave_data, uint32_t *p_y_position, uint32_t *p_sprite_direction, uint32_t *p_speed_x, uint32_t *p_y_speed, uint32_t *p_data_pointer)
{
	uint16_t y_position = (uint16_t)*p_y_position;
	uint32_t y_speed = *p_y_speed;
	uint32_t data_pointer = *p_data_pointer;
	uint8_t direction = 0;
	uint16_t d2 = 0, d7 = 0;
	uint32_t a6 = 0, sprite_full = 0, table_address = 0;
	uint8_t t1 = 0;

	if ((io_read8(wave_data + 0x39u) & 0x10u) != 0u && io_read8(wave_data + 0x37u) != 0xFFu)
	{
		t1 = io_read8(wave_data + 0x37u);
		io_write8(wave_data + 0x37u, t1 - 1u);
		if (t1 == 1u)
		{
			d7 = (uint16_t)((uint32_t)(int8_t)unk_104310 << 1);
			r67 = mem_read16(mem_read32(data_pointer + 8u) + (int16_t)d7);
			y_speed = (y_speed & ~0xFFFFu) | mem_read16(mem_read32(data_pointer + 0xCu) + (int16_t)d7);
			r82 = y_speed;
			if (io_read16(wave_data + 0x5Eu) < (uint16_t)y_speed)
				decrement_sprite_timer(wave_data);
			else
			{
				a6 = mem_read32(data_pointer + 0x10u);
				r84 = 0u;
				y_speed = io_read8(wave_data + 0x28u);
				if (io_read8(object + 0x2Bu) != 0u)
					y_speed = (uint8_t)(0u - y_speed);
				y_speed = (uint8_t)(y_speed + 8u);
				y_speed = y_speed >> 4;
				y_speed = (uint16_t)(y_speed << 1);
				d2 = (uint16_t)(int8_t)mem_read8(a6 + y_speed);
				y_position = (uint16_t)(int8_t)mem_read8(a6 + 1u + y_speed);
				if (io_read8(object + 0x2Bu) != 0u)
					d2 = (uint16_t)(0u - d2);
				r70 = (uint16_t)(d2 + io_read16(object + 0x50u));
				y_position += io_read16(object + 0x54u);
				r74 = y_position;
				direction = io_read8(wave_data + 0x28u);
				table_address = mem_read32(data_pointer + 0x14u);
				spawn_wave_sprites(direction, y_position, wave_data, table_address, p_sprite_direction, p_speed_x, &y_speed, &sprite_full, &data_pointer);
				switch ((uint16_t)(sprite_full << 2))
				{
				case 0:
					data_pointer = advance_frame_data(wave_data, data_pointer);
					break;
				case 4:
					set_frame_byte(wave_data);
					break;
				case 8:
					decrement_sprite_timer(wave_data);
					break;
				case 12:
					reset_sprite_timer(wave_data);
					break;
				}
			}
		}
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | y_position;
	*p_y_speed = y_speed;
	*p_data_pointer = data_pointer;
}

/* Spawns wave sprites immediately unless a global deferral flag or a pending-wave flag is set, in which
   case it records the deferral reason instead. */
void spawn_or_defer_wave(uint8_t direction, uint8_t y_position, uint32_t wave_data, uint32_t sprite_table, uint32_t *p_sprite_direction, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_spawn_result, uint32_t *p_data_pointer)
{
	if (unk_105C10 != 0u)
		*p_spawn_result = 1u;
	else if (unk_104308 != 0u || unk_104318 != 0u)
		*p_spawn_result = 2u;
	else
		spawn_wave_sprites(direction, y_position, wave_data, sprite_table, p_sprite_direction, p_speed_x, p_speed_y, p_spawn_result, p_data_pointer);
}

/* Loads the wave's sprite table and initialises each sprite record from it, stopping early when a sprite
   slot cannot be allocated. */
void spawn_wave_sprites(uint8_t direction, uint16_t y_position, uint32_t entity, uint32_t table_address, uint32_t *p_sprite_direction, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_sprite_full, uint32_t *p_data_pointer)
{
	uint32_t carry = 0;
	uint16_t count = 0, x_offset = 0, x_position = 0;
	uint32_t sprite_slot = 0;
	uint16_t t1 = 0;

	x_position = (uint16_t)(r67 & 0xFFFFu);
	x_offset = (uint16_t)(r70 & 0xFFFFu);
	y_position = (uint16_t)((y_position & ~0xFF00u) | (r74 & 0xFF00u));
	*p_sprite_direction = load_sprite_table(direction, x_position, x_offset, y_position, entity, table_address);
	sprite_slot = SPRITE_RAM + 0x3880u;
	*p_data_pointer = 0x105C20u;
	count = unk_105C12;
	do
	{
		init_sprite_from_data(*p_data_pointer, p_sprite_direction, p_speed_x, p_speed_y, &sprite_slot, &carry);
		if (carry)
		{
			*p_sprite_full = 3u;
			r67 = count;
			return;
		}
		*p_data_pointer += 8u;
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	*p_sprite_full = 0u;
	r67 = count;
}

/* Reads a sprite table from memory and writes 8-byte sprite records into a work buffer, applying
   position offsets and masking the direction. */
uint32_t load_sprite_table(uint8_t direction, uint16_t x_position, uint16_t x_offset, uint16_t y_offset, uint32_t object, uint32_t table)
{
	uint8_t d6 = 0, d7 = 0;
	uint32_t a5 = 0, count = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	unk_105C10 |= 1u;
	count = mem_read8(table);
	count = (uint16_t)(count - 1u);
	unk_105C12 = count;
	a5 = 0x105C20u;
	table++;
	do
	{
		mem_write8(a5, mem_read8(table));
		mem_write16(a5 + 6u, x_position);
		table++;
		mem_write16(a5 + 2u, (int8_t)mem_read8(table) + x_offset);
		table++;
		mem_write16(a5 + 4u, (int8_t)mem_read8(table) + y_offset);
		d6 = (uint8_t)direction;
		table++;
		t1 = mem_read8(table);
		table++;
		if (t1 != 0u)
			d6 = io_read8(object + 0x26u);
		d7 = mem_read8(table) & d6;
		table++;
		mem_write8(a5 + 1u, d7 + mem_read8(table));
		t2 = count - 1u;
		count = t2;
		table++;
		a5 += 8u;
	} while (t2 != 0xFFFFu);
	r76 = count;
	r82 = d6;
	return count;
}

/* Finds a free sprite slot, clears preceding entries, writes the sprite's attributes and velocity from
   the data record, and returns the slot and direction. */
void init_sprite_from_data(uint32_t data, uint32_t *p_direction, uint32_t *p_speed, uint32_t *p_x_component, uint32_t *p_sprite_slot, uint32_t *p_carry)
{
	uint32_t direction = *p_direction;
	uint32_t speed = *p_speed;
	uint32_t x_component = *p_x_component;
	uint32_t sprite_slot = *p_sprite_slot;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, y_component = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0, t20 = 0, t21 = 0, t22 = 0, t23 = 0, t24 = 0, t25 = 0, t26 = 0, t27 = 0, t28 = 0, t29 = 0, t30 = 0, t31 = 0, t32 = 0;

	for (;;)
	{
		if ((io_read8(sprite_slot + 2u) & 1u) != 0u)
		{
			sprite_slot += 0x80u;
			if (sprite_slot < SPRITE_RAM + 0x3F80u)
				continue;
			carry = 1u;
			break;
		}
		t1 = sprite_slot + 0x80u - 4u;
		io_write16(t1 + 2u, 0u);
		io_write16(t1, 0u);
		t2 = t1 - 4u;
		io_write16(t2 + 2u, 0u);
		io_write16(t2, 0u);
		t3 = t2 - 4u;
		io_write16(t3 + 2u, 0u);
		io_write16(t3, 0u);
		t4 = t3 - 4u;
		io_write16(t4 + 2u, 0u);
		io_write16(t4, 0u);
		t5 = t4 - 4u;
		io_write16(t5 + 2u, 0u);
		io_write16(t5, 0u);
		t6 = t5 - 4u;
		io_write16(t6 + 2u, 0u);
		io_write16(t6, 0u);
		t7 = t6 - 4u;
		io_write16(t7 + 2u, 0u);
		io_write16(t7, 0u);
		t8 = t7 - 4u;
		io_write16(t8 + 2u, 0u);
		io_write16(t8, 0u);
		t9 = t8 - 4u;
		io_write16(t9 + 2u, 0u);
		io_write16(t9, 0u);
		t10 = t9 - 4u;
		io_write16(t10 + 2u, 0u);
		io_write16(t10, 0u);
		t11 = t10 - 4u;
		io_write16(t11 + 2u, 0u);
		io_write16(t11, 0u);
		t12 = t11 - 4u;
		io_write16(t12 + 2u, 0u);
		io_write16(t12, 0u);
		t13 = t12 - 4u;
		io_write16(t13 + 2u, 0u);
		io_write16(t13, 0u);
		t14 = t13 - 4u;
		io_write16(t14 + 2u, 0u);
		io_write16(t14, 0u);
		t15 = t14 - 4u;
		io_write16(t15 + 2u, 0u);
		io_write16(t15, 0u);
		t16 = t15 - 4u;
		io_write16(t16 + 2u, 0u);
		io_write16(t16, 0u);
		t17 = t16 - 4u;
		io_write16(t17 + 2u, 0u);
		io_write16(t17, 0u);
		t18 = t17 - 4u;
		io_write16(t18 + 2u, 0u);
		io_write16(t18, 0u);
		t19 = t18 - 4u;
		io_write16(t19 + 2u, 0u);
		io_write16(t19, 0u);
		t20 = t19 - 4u;
		io_write16(t20 + 2u, 0u);
		io_write16(t20, 0u);
		t21 = t20 - 4u;
		io_write16(t21 + 2u, 0u);
		io_write16(t21, 0u);
		t22 = t21 - 4u;
		io_write16(t22 + 2u, 0u);
		io_write16(t22, 0u);
		t23 = t22 - 4u;
		io_write16(t23 + 2u, 0u);
		io_write16(t23, 0u);
		t24 = t23 - 4u;
		io_write16(t24 + 2u, 0u);
		io_write16(t24, 0u);
		t25 = t24 - 4u;
		io_write16(t25 + 2u, 0u);
		io_write16(t25, 0u);
		t26 = t25 - 4u;
		io_write16(t26 + 2u, 0u);
		io_write16(t26, 0u);
		t27 = t26 - 4u;
		io_write16(t27 + 2u, 0u);
		io_write16(t27, 0u);
		t28 = t27 - 4u;
		io_write16(t28 + 2u, 0u);
		io_write16(t28, 0u);
		t29 = t28 - 4u;
		io_write16(t29 + 2u, 0u);
		io_write16(t29, 0u);
		t30 = t29 - 4u;
		io_write16(t30 + 2u, 0u);
		io_write16(t30, 0u);
		t31 = t30 - 4u;
		io_write16(t31 + 2u, 0u);
		io_write16(t31, 0u);
		t32 = t31 - 4u;
		io_write16(t32 + 2u, 0u);
		io_write16(t32, 0u);
		io_write8(sprite_slot + 2u, 1u);
		io_write8(sprite_slot + 0x20u, mem_read8(data));
		io_write8(sprite_slot + 0x21u, 1u);
		speed = mem_read16(data + 6u);
		io_write16(sprite_slot + 0x76u, speed);
		direction = mem_read8(data + 1u);
		io_write8(sprite_slot + 0x26u, direction);
		compute_direction_vector((uint16_t)direction, (uint16_t)speed, &x_component, &y_component, &ignored);
		r82 = x_component;
		r84 = x_component;
		io_write16(sprite_slot + 0x78u, (x_component & ~0xFFu) | (r82 & 0xFFu));
		io_write16(sprite_slot + 0x7Cu, y_component);
		io_write16(sprite_slot + 0x50u, mem_read16(data + 2u));
		io_write16(sprite_slot + 0x54u, mem_read16(data + 4u));
		carry = 0u;
		r79 = speed;
		break;
	}
	*p_direction = direction;
	*p_speed = speed;
	*p_x_component = x_component;
	*p_sprite_slot = sprite_slot;
	*p_carry = carry;
}

/* Clears a block of sprite RAM entries by zeroing their coordinates, then zeroes the remaining sprite
   slots in the upper range. */
void clear_extra_sprite_slots(void)
{
	uint32_t a6 = 0;

	clear_sprite_ram_block();
	a6 = SPRITE_RAM + 0x2880u;
	do
	{
		io_write16(a6 + 2u, 0u);
		io_write16(a6 + 0x60u, 0u);
		io_write16(a6, 0u);
		io_write16(a6 + 6u, 0u);
		a6 += 0x80u;
	} while (a6 < SPRITE_RAM + 0x3880u);
}

/* Clears a block of sprite RAM entries by zeroing their coordinates. */
void clear_sprite_ram_block(void)
{
	uint32_t a6 = 0;

	a6 = SPRITE_RAM + 0x3880u;
	do
	{
		io_write16(a6 + 2u, 0u);
		io_write16(a6 + 0x60u, 0u);
		io_write16(a6, 0u);
		io_write16(a6 + 6u, 0u);
		a6 += 0x80u;
	} while (a6 < SPRITE_RAM + 0x3F80u);
}

/* Adds a velocity value to an entity's accumulated position when its velocity flag is set. */
void apply_entity_velocity(uint16_t velocity, uint32_t entity)
{
	uint16_t d7 = 0;
	uint16_t t1 = 0;
	uint32_t t2 = 0;

	if ((io_read8(entity + 0x61u) & 0x80u) != 0u)
	{
		t1 = io_read8(entity + 0x61u) & 0xFu;
		d7 = t1;
		if (t1 != 0u)
		{
			t2 = unk_10585A_ADDRESS + (uint16_t)((uint32_t)data_014132[d7] << 1);
			mem_write16(t2, mem_read16(t2) + velocity);
		}
	}
}

/* Resets the animation state of each entity in a group to frame zero. */
uint32_t reset_entity_animation(uint32_t entity_group)
{
	uint8_t d7 = 0;
	uint32_t a4 = 0, count = 0;
	uint16_t t1 = 0;

	a4 = entity_group;
	count = io_read8(entity_group + 0x21u);
	count = (uint16_t)(count - 1u);
	do
	{
		if ((io_read8(a4 + 0x61u) & 0x10u) == 0u && (io_read8(a4 + 3u) & 0x80u) == 0u)
		{
			d7 = io_read8(a4 + 0x19u);
			if (io_read8(entity_group + 0x2Fu) == 0u)
				io_write8(a4 + 0xEu, d7);
			io_write8(a4 + 0x19u, (d7 & 0xE0u) | 0x1Du);
		}
		t1 = count - 1u;
		count = t1;
		a4 += 0x80u;
	} while (t1 != 0xFFFFu);
	r65 = count;
	return count;
}

/* Decrements the entity's spawn timer and, when it reaches one, checks spawn readiness and starts each
   sub-entity's animation. */
void tick_entity_spawn_timer(uint32_t entity, uint32_t *p_count, uint32_t *p_spawn_ready, uint32_t *p_spawn_index, uint32_t *p_spawn_flags)
{
	uint32_t count = *p_count;
	uint32_t a4 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	if (io_read8(entity + 0x2Fu) == 0u)
		return;
	t1 = io_read8(entity + 0x2Fu);
	io_write8(entity + 0x2Fu, t1 - 1u);
	if (t1 != 1u)
		return;
	a4 = entity;
	count = io_read8(entity + 0x21u);
	count = (uint16_t)(count - 1u);
	*p_spawn_flags = (*p_spawn_flags & 0xFFFFu) | (r84 & ~0xFFFFu);
	check_entity_spawn_ready(entity, p_spawn_ready, p_spawn_index, p_spawn_flags);
	do
	{
		if ((io_read8(a4 + 0x61u) & 0x10u) == 0u && (io_read8(a4 + 3u) & 0x80u) == 0u)
		{
			io_write8(a4 + 0x19u, io_read8(a4 + 0xEu));
			*p_spawn_ready = r67 & 0xFFu;
			start_entity_animation((uint8_t)*p_spawn_ready, a4);
		}
		t2 = count - 1u;
		count = t2;
		r65 = count;
		a4 += 0x80u;
	} while (t2 != 0xFFFFu);
	*p_count = count;
}

/* Checks whether the entity's spawn timer has expired and the direction is non-negative, then sets the
   spawn-ready flag and computes the spawn bitmask from the entity's data. */
void check_entity_spawn_ready(uint32_t entity, uint32_t *p_spawn_ready, uint32_t *p_spawn_index, uint32_t *p_spawn_flags)
{
	uint32_t spawn_flags = *p_spawn_flags;
	uint32_t d7 = 0;
	uint16_t t1 = 0;

	*p_spawn_ready = 0u;
	r67 = 0u;
	if (io_read16(entity + 0x62u) != 0u && (int8_t)io_read8(entity + 0x31u) >= 0)
	{
		*p_spawn_index = 0u;
		r70 = 0u;
		d7 = (uint32_t)io_read16(entity + 0xAu) << 3;
		t1 = io_read16(entity + 0x62u);
		d7 = t1 == 0u ? d7 : m68k_divu(d7, t1);
		if (t1 == 0u)
			halt_forever();
		io_write8(entity + 0x2Fu, 1u);
		spawn_flags = (spawn_flags & ~0xFFFFu) | TABLE16(data_014214, (uint32_t)(int16_t)(d7 << 1));
		r82 = spawn_flags;
		if ((spawn_flags & shl32(1u, (int)((uint8_t)unk_104176 & 0xFu))) != 0u)
		{
			*p_spawn_ready = 1u;
			r67 = 1u;
		}
	}
	*p_spawn_flags = (*p_spawn_flags & 0xFFFF0000u) | (spawn_flags & 0xFFFFu);
}

/* Starts an entity's animation cycle when the enabled flag is set. */
void start_entity_animation(uint8_t enabled, uint32_t entity)
{
	if (enabled != 0u)
		io_write8(entity + 0x19u, (io_read8(entity + 0x19u) & 0xE0u) | 0x1Eu);
}

/* Steps a wave spawner entity's timer, clearing its state and respawning when the timer expires, or
   playing a sound and restarting its animation when the timer is still running. */
void update_spawner_timer(uint32_t entity)
{
	uint8_t sound_byte = 0;
	uint16_t t1 = 0;

	io_write8(entity + 0x60u, io_read8(entity + 0x60u) & ~2u);
	if (unk_104317 != 0u && (io_read8(entity + 0x61u) & 0x20u) == 0u && io_read16(entity + 0xAu) != 0xFFFFu && (io_read8(entity + 0x60u) & 0x40u) != 0u)
	{
		io_write8(entity + 0x60u, io_read8(entity + 0x60u) & 0x3Eu);
		io_write8(entity + 0x31u, 0xFFu);
		update_entity_animation_delay(entity);
		return;
	}
	if ((io_read8(entity + 0x60u) & 1u) == 0u)
	{
		update_entity_animation_delay(entity);
		return;
	}
	if (io_read16(entity + 0xAu) == 0xFFFFu)
	{
		io_write8(entity + 0x60u, io_read8(entity + 0x60u) & ~1u);
		io_write8(entity + 0x61u, io_read8(entity + 0x61u) & ~0xFu);
		if ((io_read8(entity + 0x60u) & 0x40u) == 0u)
			return;
		sound_byte = 0x4Fu;
		queue_or_play_sound(sound_byte, 0u);
		return;
	}
	io_write8(entity + 0x60u, io_read8(entity + 0x60u) & ~1u);
	t1 = io_read16(entity + 0xAu);
	io_write16(entity + 0xAu, t1 - 2u);
	if (t1 <= 2u)
	{
		reset_entity_and_enqueue(entity);
		return;
	}
	io_write8(entity + 0x60u, io_read8(entity + 0x60u) | 2u);
	play_sound_and_restart_entity(entity);
}

/* Unused: Decrements the entity's timer and either resets it with a respawn enqueue or plays a sound and
   restarts the entity's animation. */
void unreached_014282(uint32_t entity)
{
	uint16_t t1 = 0;

	t1 = mem_read16(entity + 0xAu);
	mem_write16(entity + 0xAu, t1 - 3u);
	if (t1 <= 3u)
	{
		reset_entity_and_enqueue(entity);
		return;
	}
	play_sound_and_restart_entity(entity);
}

/* Plays a sound when a flag is set, sends the entity's sprite attribute, and restarts its animation and
   resets its state when another flag is clear. */
void play_sound_and_restart_entity(uint32_t entity)
{
	uint8_t sound_byte = 0;

	if ((io_read8(entity + 0x61u) & 0x80u) != 0u)
	{
		sound_byte = 0x52u;
		queue_or_play_sound(sound_byte, 0u);
	}
	send_sprite_attribute_byte(entity);
	if ((io_read8(entity + 0x61u) & 0x10u) == 0u)
	{
		restart_entity_animation(entity);
		io_write8(entity + 0x2Fu, 2u);
	}
}

/* Clears the entity's spawn state, sets its direction to a default, and pushes a spawn command into the
   wave buffer. */
void reset_entity_and_enqueue(uint32_t entity)
{
	uint16_t d7 = 0, value = 0;
	uint16_t stack = 0;

	io_write8(entity + 0x60u, io_read8(entity + 0x60u) & 0x3Fu);
	io_write8(entity + 2u, io_read8(entity + 2u) | 8u);
	io_write8(entity + 0x31u, 0xFFu);
	update_entity_animation_delay(entity);
	d7 = 0x402u;
	stack = d7;
	value = (uint16_t)(((io_read8(entity + 0x61u) & 0xFu) << 4) | stack);
	advance_wave_buffer(value);
}

/* Restarts an entity's animation from the beginning frame. */
void restart_entity_animation(uint32_t entity)
{
	uint8_t d7 = 0;

	d7 = io_read8(entity + 0x19u);
	if (io_read8(entity + 0x2Fu) == 0u)
		io_write8(entity + 0xEu, d7);
	io_write8(entity + 0x19u, (d7 & 0xE0u) | 0x1Du);
}

/* Decrements an entity's animation delay counter and restarts its animation when the delay expires. */
void update_entity_animation_delay(uint32_t entity)
{
	uint8_t t1 = 0;

	if (io_read8(entity + 0x2Fu) != 0u)
	{
		t1 = io_read8(entity + 0x2Fu);
		io_write8(entity + 0x2Fu, t1 - 1u);
		if (t1 == 1u)
			io_write8(entity + 0x19u, io_read8(entity + 0xEu));
	}
}

/* Updates an entity's screen position by adding its scroll velocity to the accumulated sub-pixel
   offsets. */
uint32_t update_entity_scroll_position(uint32_t entity)
{
	uint32_t d7 = 0;
	uint32_t t1 = 0, t2 = 0;

	io_write16(entity + 0x78u, io_read16(entity + 0x78u) + io_read16(entity + 0x7Au));
	t1 = io_read32(entity + 0x50u) + ((uint32_t)(int16_t)io_read16(entity + 0x78u) << 8);
	io_write16(entity + 0x52u, t1);
	io_write16(entity + 0x50u, t1 >> 16);
	io_write16(entity + 0x7Cu, io_read16(entity + 0x7Cu) + io_read16(entity + 0x7Eu));
	d7 = (uint32_t)(int16_t)io_read16(entity + 0x7Cu) << 8;
	t2 = io_read32(entity + 0x54u) + d7;
	io_write16(entity + 0x56u, t2);
	io_write16(entity + 0x54u, t2 >> 16);
	return d7;
}

/* Adds the group's per-frame speed offset to the group position and writes the result back to the
   group's speed fields. */
uint32_t apply_group_speed_offset(uint32_t scroll_offset, uint32_t group)
{
	if ((io_read8(group + 2u) & 0x10u) == 0u)
		return scroll_offset;
	if ((io_read8(group + 2u) & 0x20u) != 0u)
	{
		scroll_offset = (scroll_offset & ~0xFFFFu) | unk_104116;
		io_write16(group + 0x54u, io_read16(group + 0x54u) + scroll_offset);
		scroll_offset = (scroll_offset & ~0xFFFFu) | unk_104114;
		scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)(0u - scroll_offset);
		io_write16(group + 0x50u, io_read16(group + 0x50u) + scroll_offset);
		return scroll_offset;
	}
	scroll_offset = (scroll_offset & ~0xFFFFu) | unk_104112;
	io_write16(group + 0x54u, io_read16(group + 0x54u) + scroll_offset);
	scroll_offset = (scroll_offset & ~0xFFFFu) | unk_104110;
	scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)(0u - scroll_offset);
	io_write16(group + 0x50u, io_read16(group + 0x50u) + scroll_offset);
	return scroll_offset;
}

/* Steps through each member of the group, updating screen positions from the group offset, clearing
   members whose group is inactive, and returning the end pointer and remaining count. */
void update_group_members(uint32_t *p_count, uint32_t *p_sprite_y, uint32_t *p_group_position, uint32_t *p_group)
{
	uint16_t sprite_y = (uint16_t)*p_sprite_y;
	uint32_t group_position = *p_group_position;
	uint32_t group = *p_group;
	uint32_t a4 = 0, a6 = 0, count = 0;
	uint16_t t1 = 0, t3 = 0;
	uint32_t t2 = 0;

	a4 = group;
	count = io_read8(group + 0x21u);
	count = (uint16_t)(count - 1u);
	if (io_read8(group + 2u) != 0u)
	{
		do
		{
			group_position = LINKED(group_position, io_read16(group + 0x50u));
			group_position = LINKED(group_position, (uint16_t)(group_position + io_read16(a4 + 0x68u)));
			io_write16(a4 + 0x3Cu, group_position);
			group_position = LINKED(group_position, io_read16(group + 0x54u));
			group_position = LINKED(group_position, (uint16_t)(group_position + io_read16(a4 + 0x6Au)));
			io_write16(a4 + 0x3Eu, group_position);
			if ((io_read8(a4 + 2u) & 0x40u) != 0u)
			{
				group_position = LINKED(group_position, io_read16(group + 0x50u));
				group_position = LINKED(group_position, (uint16_t)(group_position + io_read16(a4 + 0x58u)));
				group_position = LINKED(group_position, (uint16_t)(group_position + (int8_t)io_read8(a4 + 0x5Cu)));
				io_write16(a4 + 0xCu, group_position);
				group_position = LINKED(group_position, io_read16(group + 0x54u));
				group_position = LINKED(group_position, (uint16_t)(group_position + io_read16(a4 + 0x5Au)));
				sprite_y = (uint16_t)(int8_t)io_read8(a4 + 0x5Du);
				r82 = sprite_y;
				group_position = LINKED(group_position, (uint16_t)(group_position + sprite_y));
				io_write16(a4 + 8u, group_position);
			}
			io_write8(a4, io_read8(a4) & 0x7Fu);
			if ((io_read8(a4 + 2u) & 0x80u) != 0u && ((io_read8(a4 + 3u) & 0x80u) == 0u || (unk_104176 & 1u) == 0u))
				io_write8(a4, io_read8(a4) | 0x80u);
			t1 = count - 1u;
			count = t1;
			a4 += 0x80u;
		} while (t1 != 0xFFFFu);
		group = a4;
		r65 = count;
	}
	else
	{
		a6 = unk_105CA0_ADDRESS;
		group_position = io_read8(group + 0x2Cu);
		if (group_position <= 7u && unk_105CA0(group_position) != 0u)
		{
			t2 = a6 + group_position;
			mem_write8(t2, mem_read8(t2) - 1u);
		}
		do
		{
			io_write16(a4 + 2u, 0u);
			io_write16(a4 + 0x60u, 0u);
			io_write16(a4, 0u);
			io_write8(a4 + 7u, 0u);
			io_write8(a4 + 6u, 0u);
			t3 = count - 1u;
			count = t3;
			a4 += 0x80u;
		} while (t3 != 0xFFFFu);
		group = a4;
		r65 = count;
	}
	*p_count = count;
	*p_sprite_y = (*p_sprite_y & 0xFFFF0000u) | sprite_y;
	*p_group_position = group_position;
	*p_group = group;
}

/* Checks whether the entity lies outside the rectangular bounds defined by the group bounds table and
   clears it if so. */
void check_entity_group_bounds(uint32_t entity)
{
	uint32_t bounds = 0;

	bounds = box_014486_ADDRESS;
	check_group_bounds(entity, bounds);
}

/* Clears the group if its position lies outside the rectangular bounds given by the table. */
void check_group_bounds(uint32_t group, uint32_t bounds)
{
	uint16_t d7 = 0;

	d7 = io_read16(group + 0x50u);
	if ((int16_t)mem_read16(bounds) <= (int16_t)d7 && (int16_t)d7 < (int16_t)mem_read16(bounds + 2u))
	{
		d7 = io_read16(group + 0x54u);
		if ((int16_t)d7 < (int16_t)mem_read16(bounds + 4u) || (int16_t)mem_read16(bounds + 6u) <= (int16_t)d7)
		{
			io_write16(group + 2u, 0u);
			io_write16(group + 0x60u, 0u);
			io_write8(group, 0u);
			io_write8(group + 7u, 0u);
			io_write8(group + 6u, 0u);
		}
		return;
	}
	io_write16(group + 2u, 0u);
	io_write16(group + 0x60u, 0u);
	io_write8(group, 0u);
	io_write8(group + 7u, 0u);
	io_write8(group + 6u, 0u);
}

/* Steps the group's current animation frame toward the next frame, wrapping around and adjusting the
   step direction when the range is exceeded. */
uint32_t step_group_sprite_frame(uint32_t frame_index, uint32_t group)
{
	uint8_t d4 = 0, d5 = 0, d6 = 0;
	uint8_t t1 = 0;

	d4 = io_read8(group + 0x26u);
	d5 = io_read8(group + 0x27u);
	if (d4 == d5)
	{
		frame_index = (frame_index & ~0xFFu) | d4;
		r76 = d4;
		return frame_index;
	}
	d6 = io_read8(group + 0x29u);
	frame_index = (frame_index & ~0xFFu) | d5;
	t1 = frame_index - d4;
	frame_index = (frame_index & ~0xFFu) | t1;
	if ((int8_t)t1 < 0)
	{
		frame_index = (frame_index & ~0xFFu) | (uint8_t)(0u - frame_index);
		d6 = (uint8_t)(0u - d6);
	}
	if (io_read8(group + 0x29u) <= (uint8_t)frame_index)
		d4 += d6;
	else
		d4 = (uint8_t)d5;
	frame_index = (frame_index & ~0xFFu) | d4;
	r76 = d4;
	return frame_index;
}

/* Unused: Compares two frame values from the group and computes the absolute difference, but the result
   is never used. */
void unreached_014500(uint32_t group)
{
	uint8_t d4 = 0, d5 = 0, d7 = 0;
	uint8_t t1 = 0;

	d4 = mem_read8(group + 0x26u);
	d5 = mem_read8(group + 0x27u);
	if (d4 == d5)
		return;
	t1 = d5 - d4;
	d7 = t1;
	if ((int8_t)t1 < 0)
		d7 = (uint8_t)(0u - d7);
}

/* Sets the enemy's state byte to 0x1C, then increments the enemy counter and initializes the enemy. */
uint32_t spawn_enemy_type_0x1c(uint32_t count, uint32_t enemy)
{
	io_write8(enemy + 0x13u, 0x1Cu);
	return increment_enemy_counter_and_init(count, enemy);
}

/* Sets the enemy's state byte to 0x1B, then increments the enemy counter and initializes the enemy. */
uint32_t spawn_enemy_type_0x1b(uint32_t count, uint32_t enemy)
{
	io_write8(enemy + 0x13u, 0x1Bu);
	return increment_enemy_counter_and_init(count, enemy);
}

/* Increments the enemy's counter at offset 0x71 and resets the enemy's state through
   init_enemy_object_state. */
uint32_t increment_enemy_counter_and_init(uint32_t count, uint32_t enemy)
{
	io_write8(enemy + 0x71u, io_read8(enemy + 0x71u) + 1u);
	return init_enemy_object_state(count, enemy);
}

/* Resets the enemy's animation and movement fields to their initial values and updates the sprite frame
   counter. */
uint32_t init_enemy_object_state(uint32_t count, uint32_t enemy)
{
	io_write8(enemy + 3u, io_read8(enemy + 3u) & 0x7Fu);
	io_write8(enemy + 0x31u, 0xFDu);
	io_write8(enemy + 0xFu, 8u);
	io_write16(enemy + 0x7Cu, 0x80u);
	io_write8(enemy + 0x74u, 0x20u);
	io_write8(enemy + 0x16u, 0u);
	io_write8(enemy + 0x60u, 0u);
	io_write8(enemy + 0x6Cu, 0x3Fu);
	count = update_sprite_frame_counter(count, enemy);
	io_write8(enemy + 6u, 0x40u);
	return count;
}

/* Spawns a horse for the enemy by copying its direction, setting the gallop animation and speed, and
   advancing the enemy's animation timer. */
void spawn_enemy_horse(uint32_t enemy)
{
	io_write8(enemy + 0x6Eu, io_read8(enemy + 0x43u));
	io_write8(enemy + 0x60u, 0x80u);
	io_write8(enemy + 0x6Fu, 0u);
	io_write16(enemy + 0xAu, io_read16(enemy + 0x62u));
	io_write16(enemy + 0x32u, 0x1A4u);
	io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) + 1u);
	io_write8(enemy + 0x71u, io_read8(enemy + 0x71u) + 1u);
}

/* Searches through sprite slot ranges for a free direction slot and advances the enemy's sprite index by
   two. */
void advance_enemy_sprite_slot(uint32_t enemy)
{
	uint32_t carry = 0;
	uint8_t direction_bit = 0;
	uint32_t enemy_2 = 0;

	direction_bit = io_read8(enemy + 0x43u) & 1u;
	r49 = SPRITE_RAM + 0x1C80u;
	enemy_2 = SPRITE_RAM + 0x1C80u;
	carry = check_enemy_direction_bit(direction_bit, enemy_2);
	if (carry == 0u)
	{
		r49 = SPRITE_RAM + 0x1F80u;
		enemy_2 = SPRITE_RAM + 0x1F80u;
		carry = check_enemy_direction_bit(direction_bit, enemy_2);
		if (carry == 0u)
		{
			r49 = SPRITE_RAM + 0x2280u;
			enemy_2 = SPRITE_RAM + 0x2280u;
			carry = check_enemy_direction_bit(direction_bit, enemy_2);
			if (carry == 0u)
			{
				r49 = SPRITE_RAM + 0x2580u;
				enemy_2 = SPRITE_RAM + 0x2580u;
				carry = check_enemy_direction_bit(direction_bit, enemy_2);
				if (carry)
					io_write8(enemy + 0x71u, io_read8(enemy + 0x71u) + 1u);
				io_write8(enemy + 0x71u, io_read8(enemy + 0x71u) + 1u);
				return;
			}
		}
	}
	io_write8(enemy + 0x71u, io_read8(enemy + 0x71u) + 1u);
	io_write8(enemy + 0x71u, io_read8(enemy + 0x71u) + 1u);
}

/* Returns whether the enemy is active and the bit for the given direction index is clear in its
   direction mask. */
uint32_t check_enemy_direction_bit(uint8_t direction_bit, uint32_t enemy)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;

	carry = 0u;
	if (io_read8(enemy + 2u) != 0u && (io_read8(enemy + 0x27u) & shl32(1u, (int)(direction_bit))) == 0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	return carry;
}

/* Sets the enemy's speed to sixty and advances its animation timer by one. */
void set_enemy_speed(uint32_t enemy)
{
	io_write16(enemy + 0x32u, 0x3Cu);
	io_write8(enemy + 0x71u, io_read8(enemy + 0x71u) + 1u);
}

/* Resets the dying enemy's death state or advances its fall timer, transitioning to a ground landing
   when the timer expires. */
void update_dying_enemy_fall(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_output_slot)
{
	uint32_t x_position = *p_x_position;
	uint32_t y_position = *p_y_position;
	uint32_t target_slot = *p_target_slot;

	if ((int8_t)io_read8(enemy + 0x31u) < 0)
		reset_enemy_death_state(enemy);
	else
	{
		io_write16(enemy + 0x32u, io_read16(enemy + 0x32u) - 1u);
		x_position = (x_position & ~0xFFu) | io_read8(enemy + 0x2Au);
		x_position = (x_position & ~0xFFu) | (uint8_t)(x_position - 2u);
		if ((uint8_t)x_position >= 2u || (int16_t)io_read16(enemy + 0x32u) >= 0)
			run_rider_direction_handler(enemy, &x_position, &y_position, p_collision_tile, p_y_distance, &target_slot, p_output_slot);
		else
		{
			io_write8(enemy + 0x71u, io_read8(enemy + 0x71u) + 1u);
			io_write8(enemy + 0x2Au, 0u);
			io_write8(enemy + 0x75u, 0u);
			io_write16(enemy + 0x7Au, 0u);
			io_write16(enemy + 0x78u, 0u);
			io_write16(enemy + 0x7Eu, 0u);
			io_write16(enemy + 0x7Cu, 0u);
			target_slot = (target_slot & ~0xFFFFu) | 0x707u;
			if (io_read8(enemy + 0x43u) != 0xEu)
				target_slot = (target_slot & ~0xFFFFu) | ((uint16_t)target_slot >> 8);
			io_write8(enemy + 0x13u, target_slot);
			io_write8(enemy + 0x16u, 0u);
			r82 = target_slot;
		}
	}
	*p_x_position = x_position;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
	*p_target_slot = target_slot;
}

/* Resets the enemy's death state if it is dying, otherwise runs its normal movement and collision
   handler. */
void update_enemy_death_or_move(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_output_slot)
{
	uint32_t y_position = *p_y_position;

	if ((int8_t)io_read8(enemy + 0x31u) < 0)
		reset_enemy_death_state(enemy);
	else
		run_rider_direction_handler(enemy, p_x_position, &y_position, p_collision_tile, p_y_distance, p_target_slot, p_output_slot);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Resets the enemy's death state by clearing its timers and velocities, setting the sprite to frame 8,
   and playing a sound. */
void reset_enemy_death_state(uint32_t enemy)
{
	uint8_t sound_byte = 0;

	io_write8(enemy + 0x71u, 8u);
	io_write8(enemy + 0x60u, 0u);
	io_write8(enemy + 0x2Au, 8u);
	io_write8(enemy + 0x73u, 0u);
	io_write16(enemy + 0x7Au, 0u);
	io_write16(enemy + 0x78u, 0u);
	io_write16(enemy + 0x7Eu, 0u);
	io_write16(enemy + 0x7Cu, 0u);
	io_write8(enemy + 0x31u, 1u);
	sound_byte = 6u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Resets the enemy's death state when its timer has expired, otherwise increments a counter each frame
   while a bit is set. */
void update_enemy_death_timer(uint32_t enemy)
{
	if ((int8_t)io_read8(enemy + 0x31u) < 0)
	{
		reset_enemy_death_state(enemy);
		return;
	}
	if ((io_read8(enemy + 0x16u) & 4u) != 0u)
		io_write8(enemy + 0x71u, io_read8(enemy + 0x71u) + 1u);
}

/* Dispatches enemy type 0x0E through its state handler table and updates the sprite frame bounds. */
void dispatch_enemy_type_0x0e_state(uint16_t state_index, uint32_t enemy, uint32_t *p_spawn_count, uint32_t *p_spawn_result, uint32_t *p_frame_count)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_023b8a, 0x10u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case spawn_enemy_type_0x0e_ADDRESS:
		spawn_enemy_type_0x0e(enemy, p_spawn_count, p_spawn_result);
		break;
	case update_enemy_horse_timer_ADDRESS:
		update_enemy_horse_timer(enemy);
		break;
	case update_enemy_horse_position_ADDRESS:
		update_enemy_horse_position(enemy);
		break;
	case reset_enemy_horse_state_ADDRESS:
		reset_enemy_horse_state();
		break;
	case update_enemy_spawn_timer_ADDRESS:
		update_enemy_spawn_timer(enemy);
		break;
	case tick_enemy_spawn_timer_ADDRESS:
		tick_enemy_spawn_timer(enemy);
		break;
	case update_enemy_byte_timer_ADDRESS:
		update_enemy_byte_timer(enemy);
		break;
	}
	*p_frame_count = update_enemy_frame_bounds(*p_frame_count, enemy);
}

/* Dispatches enemy type 0x0F through its state handler table and updates the sprite frame bounds. */
void dispatch_enemy_type_0x0f_state(uint16_t state_index, uint32_t enemy, uint32_t *p_spawn_count, uint32_t *p_spawn_result, uint32_t *p_frame_count)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_023bbc, 0x10u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case spawn_enemy_type_0x0f_ADDRESS:
		spawn_enemy_type_0x0f(enemy, p_spawn_count, p_spawn_result);
		break;
	case update_enemy_horse_timer_ADDRESS:
		update_enemy_horse_timer(enemy);
		break;
	case update_enemy_horse_position_ADDRESS:
		update_enemy_horse_position(enemy);
		break;
	case reset_enemy_horse_state_ADDRESS:
		reset_enemy_horse_state();
		break;
	case update_enemy_spawn_timer_ADDRESS:
		update_enemy_spawn_timer(enemy);
		break;
	case tick_enemy_spawn_timer_ADDRESS:
		tick_enemy_spawn_timer(enemy);
		break;
	case update_enemy_byte_timer_ADDRESS:
		update_enemy_byte_timer(enemy);
		break;
	}
	*p_frame_count = update_enemy_frame_bounds(*p_frame_count, enemy);
}

/* Updates the sprite frame counter and checks the enemy against its group bounds. */
uint32_t update_enemy_frame_bounds(uint32_t count, uint32_t enemy)
{
	uint32_t bounds = 0;

	count = update_sprite_frame_counter(count, enemy);
	bounds = box_01448e_ADDRESS;
	check_group_bounds(enemy, bounds);
	return count;
}

/* Sets the enemy's type to 0x0E and its sprite identifiers, then spawns it from the ROM table. */
void spawn_enemy_type_0x0e(uint32_t enemy, uint32_t *p_spawn_count, uint32_t *p_spawn_result)
{
	io_write8(enemy + 0x43u, 0xEu);
	io_write8(enemy + 0xECu, 0x52u);
	io_write8(enemy + 0x16Cu, 0x52u);
	spawn_enemy_from_table(enemy, p_spawn_count, p_spawn_result);
}

/* Sets the enemy's type to 0x0F and its sprite identifiers, then spawns it from the ROM table. */
void spawn_enemy_type_0x0f(uint32_t enemy, uint32_t *p_spawn_count, uint32_t *p_spawn_result)
{
	io_write8(enemy + 0x43u, 0xFu);
	io_write8(enemy + 0xECu, 0x53u);
	io_write8(enemy + 0x16Cu, 0x53u);
	spawn_enemy_from_table(enemy, p_spawn_count, p_spawn_result);
}

/* Loads enemy data from a ROM table, looks up the spawn entry, and sets the enemy's vertical position
   based on its screen coordinates. */
void spawn_enemy_from_table(uint32_t enemy, uint32_t *p_count, uint32_t *p_spawn_result)
{
	uint16_t d0 = 0;
	uint32_t data_pointer = 0, ignored = 0;

	io_write32(enemy + 0x4Cu, 0x37416u);
	data_pointer = part_records_023c52_ADDRESS;
	load_object_data_from_table(enemy, p_count, &ignored, &data_pointer);
	*p_spawn_result = lookup_spawn_table_entry(enemy);
	d0 = 0x380u;
	if ((int16_t)io_read16(enemy + 0x50u) < 0 || io_read16(enemy + 0x50u) < 0x100u)
		d0 = 0x480u;
	io_write16(enemy + 0x78u, d0);
	io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) + 1u);
}

/* Counts down the enemy's horse timer and resets the horse state each cycle, advancing the enemy's state
   when the timer expires. */
void update_enemy_horse_timer(uint32_t enemy)
{
	uint16_t t1 = 0;

	if ((unk_104302 & 0x80u) != 0u)
	{
		io_write16(enemy + 0x78u, 0x100u);
		return;
	}
	t1 = io_read16(enemy + 0x32u);
	io_write16(enemy + 0x32u, t1 - 1u);
	if (t1 != 1u)
	{
		reset_enemy_horse_state();
		return;
	}
	io_write8(enemy + 0x83u, io_read8(enemy + 0x83u) | 0x80u);
	io_write16(enemy + 0x32u, 0x3Cu);
	io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) + 1u);
}

/* Updates the enemy horse's position, resetting its state if the flag is set or the position is below
   the threshold, otherwise moving it forward. */
void update_enemy_horse_position(uint32_t object)
{
	if ((unk_104302 & 0x80u) != 0u)
	{
		io_write16(object + 0x78u, 0x100u);
		return;
	}
	if (io_read16(object + 0x50u) < 0x180u)
	{
		reset_enemy_horse_state();
		return;
	}
	io_write16(object + 0x78u, 0x380u);
	reset_enemy_horse_state();
}

/* Resets the enemy's horse state to its initial values for the next animation cycle. */
void reset_enemy_horse_state(void)
{
}

/* Decrements the enemy spawn timer and initializes the spawn object when the timer reaches zero,
   resetting position if the flag is set. */
void update_enemy_spawn_timer(uint32_t object)
{
	uint16_t t1 = 0;

	if ((unk_104302 & 0x80u) != 0u)
		io_write16(object + 0x78u, 0x100u);
	t1 = io_read16(object + 0x32u);
	io_write16(object + 0x32u, t1 - 1u);
	if (t1 != 1u)
		return;
	init_enemy_spawn_object(object);
}

/* Initializes the enemy spawn object, setting its animation state, timer, and spawn direction. */
void init_enemy_spawn_object(uint32_t object)
{
	io_write16(object + 0x78u, 0x100u);
	io_write8(object + 0x60u, 0u);
	io_write8(object + 0x31u, 4u);
	io_write8(object + 0x13u, 0xFu);
	io_write8(object + 0x16u, 0u);
}

/* Ticks the enemy spawn timer and decrements the spawn counter when the timer expires. */
void tick_enemy_spawn_timer(uint32_t object)
{
	uint8_t t1 = 0;

	if ((io_read8(object + 0x74u) & 1u) == 0u)
		io_write16(object + 0x88u, io_read16(object + 0x88u) + 1u);
	io_write8(object + 0x8Fu, io_read8(object + 0x8Fu) + 1u);
	io_write8(object + 0x96u, io_read8(object + 0x96u) | 1u);
	t1 = io_read8(object + 0x74u);
	io_write8(object + 0x74u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x74u, 0x10u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
	}
}

/* Decrements the byte timer at offset 0x74 and initializes the spawn object when the timer reaches zero. */
void update_enemy_byte_timer(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x74u);
	io_write8(object + 0x74u, t1 - 1u);
	if (t1 == 1u)
	{
		init_enemy_spawn_object(object);
		return;
	}
}

/* Reads the current map scroll direction and updates the enemy spawn direction accordingly. */
void update_enemy_spawn_direction(uint32_t object)
{
	uint8_t d7 = 0;

	d7 = (uint8_t)mem_read16(r50);
	if (io_read8(object + 0x43u) != 0xEu)
		d7++;
	io_write8(object + 0x13u, d7);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
}

/* Initialises the rider's wave entry by reading its position, clamping it, and spawning a batch of
   enemies if the position is below a threshold. */
void initialise_rider_wave_entry(uint32_t rider, uint32_t *p_screen_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_object_pointer, uint32_t *p_wave_data)
{
	uint32_t screen_position = *p_screen_position;
	uint32_t speed_x = *p_speed_x;
	uint32_t extend = 0;
	uint8_t sound_byte = 0;
	uint32_t ignored = 0, ignored_3 = 0, ignored_4 = 0, table_address = 0;

	screen_position = (screen_position & ~0xFFFFu) | io_read16(rider + 0x54u);
	r65 = screen_position;
	if ((uint16_t)screen_position < 0x61u)
	{
		io_write16(rider + 0x54u, 0x60u);
		io_write16(rider + 0x7Eu, 0u);
		io_write16(rider + 0x7Cu, 0u);
		sound_byte = 0x4Eu;
		queue_or_play_sound(sound_byte, 0u);
		table_address = child_script_028b66_ADDRESS;
		initialise_wave_batch(rider, table_address, &ignored, &speed_x, p_speed_y, p_speed_z, p_object_pointer, &ignored_3, &ignored_4, p_wave_data, &extend);
		screen_position = r64 & 0xFFu;
		io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
		io_write8(rider + 0x32u, 0x28u);
	}
	*p_screen_position = screen_position;
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
}

/* Advances the Smith brothers' wave spawner, clears direction bits, and sets a fixed scroll speed when
   direction reaches fifteen. */
void update_brother_wave_motion(uint32_t brother, uint32_t *p_direction, uint32_t *p_spawn_data, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t spawn_data = *p_spawn_data;
	uint32_t ignored = 0;

	clear_entity_direction_bits(brother);
	advance_wave_spawner_direct(brother, &ignored, &spawn_data, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
	*p_direction = r64 & 0xFFu;
	if (*p_direction == 0xFu)
	{
		io_write16(brother + 0x34u, 0x28u);
		io_write8(brother + 0x73u, io_read8(brother + 0x73u) + 1u);
	}
	*p_spawn_data = (*p_spawn_data & 0xFFFF0000u) | (spawn_data & 0xFFFFu);
}

/* Counts down the entity's timer at offset 0x32 and, when it expires, clears the high bit of four
   direction or facing fields. */
void clear_entity_direction_bits(uint32_t entity)
{
	uint8_t t1 = 0;

	t1 = io_read8(entity + 0x32u);
	io_write8(entity + 0x32u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(entity + 2u, io_read8(entity + 2u) & 0x7Fu);
		io_write8(entity + 0x82u, io_read8(entity + 0x82u) & 0x7Fu);
		io_write8(entity + 0x102u, io_read8(entity + 0x102u) & 0x7Fu);
		io_write8(entity + 0x182u, io_read8(entity + 0x182u) & 0x7Fu);
	}
}

/* Counts down a 16-bit timer at offset 0x34 and, when it expires, reloads it with a default value,
   increments the animation frame, and sets a global flag. */
void reset_entity_long_timer(uint32_t entity)
{
	uint16_t t1 = 0;

	t1 = io_read16(entity + 0x34u);
	io_write16(entity + 0x34u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write16(entity + 0x34u, 0x12Cu);
		io_write8(entity + 0x73u, io_read8(entity + 0x73u) + 1u);
		unk_105830 = 1u;
	}
}

/* Decrements the object's 16-bit countdown at offset 0x34, increments the sub-state at offset 0x73 and a
   global counter when it reaches 1, then resets the entity's action state. */
void advance_brother_state_timer(uint32_t object)
{
	uint16_t t1 = 0;

	t1 = io_read16(object + 0x34u);
	io_write16(object + 0x34u, t1 - 1u);
	if (t1 != 1u)
	{
		reset_entity_action_state();
		return;
	}
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	unk_104007++;
	reset_entity_action_state();
}

/* Resets the entity's action state bytes at offsets 0x13 and 0x16. */
void reset_entity_action_state(void)
{
}

/* Spawns a batch of enemies for the rider using one of two wave tables depending on a flag in the
   rider's data. */
void spawn_rider_wave_batch(uint32_t rider, uint32_t *p_screen_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_object_pointer, uint32_t *p_wave_data)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, table_address = 0;

	if (io_read8(rider + 0x43u) == 0u)
	{
		table_address = 0x28BC8u;
		initialise_wave_batch(rider, table_address, p_screen_position, &speed_x, p_speed_y, p_speed_z, p_object_pointer, &ignored, &ignored_2, p_wave_data, &extend);
	}
	else
	{
		table_address = child_script_028bc0_ADDRESS;
		initialise_wave_batch(rider, table_address, p_screen_position, &speed_x, p_speed_y, p_speed_z, p_object_pointer, &ignored, &ignored_2, p_wave_data, &extend);
	}
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
}

/* Decrements the object's 16-bit value at offset 0x54 by 17 and then delegates to the stream handler
   that sets control and speed fields. */
uint32_t stream_handler_028bd0(uint32_t stream_data, uint32_t object)
{
	io_write16(object + 0x54u, io_read16(object + 0x54u) - 0x11u);
	return stream_handler_028bd6(stream_data, object);
}

/* Reads the entity's control byte, clears its upper bits, sets a fixed value, and writes the result to
   four control fields and four speed fields. */
uint32_t stream_handler_028bd6(uint32_t stream_data, uint32_t entity)
{
	stream_data = (stream_data & ~0xFFu) | io_read8(entity + 0x6Cu);
	stream_data = stream_data & ~0xE0u;
	stream_data = stream_data | 0x20u;
	io_write8(entity + 0x6Cu, stream_data);
	io_write8(entity + 0xECu, stream_data);
	io_write8(entity + 0x16Cu, stream_data);
	io_write8(entity + 0x1ECu, stream_data);
	io_write8(entity + 6u, 0x10u);
	io_write8(entity + 0x86u, 0x10u);
	io_write8(entity + 0x106u, 0x10u);
	io_write8(entity + 0x186u, 0x10u);
	return stream_data;
}

/* Handles the boss object's current state by spawning an explosion object or clearing its motion fields. */
uint32_t handle_boss_phase(uint32_t return_value, uint16_t index, uint32_t object)
{
	switch ((uint32_t)(int16_t)index)
	{
	case 0:
		return spawn_explosion_object(object);
	case 4:
		clear_motion_on_flag(object);
		return return_value;
	}
	unreachable();
}

/* Loads object data from a table, sets the object's type and offset 0x86 to 0x20, starts the explosion
   animation, and returns the loaded count. */
uint32_t spawn_explosion_object(uint32_t table_base)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	data_pointer = part_records_028cac_ADDRESS;
	load_object_data_from_table(table_base, &d4, &ignored, &data_pointer);
	io_write8(table_base + 6u, 0x20u);
	io_write8(table_base + 0x86u, 0x20u);
	set_explosion_sequence(table_base);
	return d4;
}

/* Dispatches the Smith brothers' state handler and clears the motion fields when the scroll offset
   exceeds the threshold. */
void dispatch_brother_state_handler(uint32_t tile_number, uint16_t state_index, uint32_t brother_object, uint32_t *p_count, uint32_t *p_scroll_x, uint32_t *p_scroll_tile, uint32_t *p_x_position)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_028c46, 0x4u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case load_brother_group_data_ADDRESS:
		load_brother_group_data(brother_object, p_count, p_scroll_x, p_scroll_tile);
		break;
	case check_rider_fall_death_ADDRESS:
		check_rider_fall_death(tile_number, brother_object, p_count, p_scroll_x, p_scroll_tile, p_x_position);
		break;
	case clear_motion_on_flag_ADDRESS:
		clear_motion_on_flag(brother_object);
		break;
	}
	if (io_read16(brother_object + 0x54u) >= 0x200u)
		clear_object_motion_fields(brother_object);
}

/* Loads the Smith brothers' group data from a ROM table, sets their scroll offset, animation state and
   spawn position. */
void load_brother_group_data(uint32_t brother, uint32_t *p_count, uint32_t *p_scroll_x, uint32_t *p_scroll_tile)
{
	uint8_t d1 = 0;
	uint32_t a1 = 0, d0 = 0, d7 = 0, data_pointer = 0;
	uint32_t t1 = 0;

	io_write32(brother + 0x4Cu, 0x3D4AAu);
	data_pointer = part_records_028cac_ADDRESS;
	load_object_data_from_table(brother, p_count, &d7, &data_pointer);
	compute_sprite_scroll_offset_swapped(d7, brother, p_scroll_x, p_scroll_tile);
	r82 = *p_scroll_tile;
	io_write16(brother + 0x78u, (*p_scroll_tile & ~0xFFu) | (r82 & 0xFFu));
	d1 = 0x10u;
	t1 = io_read32(brother + 0x40u);
	d0 = t1;
	if (t1 != 0u)
	{
		a1 = d0;
		r49 = a1;
		if ((mem_read8(a1 + 3u) & 0x20u) != 0u)
			d1 = 0x20u;
	}
	io_write8(brother + 0x40u, d1);
	io_write8(brother + 0x13u, 6u);
	io_write8(brother + 6u, 0x40u);
	io_write8(brother + 0x86u, 0x40u);
	io_write8(brother + 0x31u, io_read8(brother + 0x31u) + 1u);
	r67 = d1;
}

/* Generates a random seed, masks and adjusts it into a speed or direction value, and stores the result
   in the object's byte at offset 0x32. */
uint32_t generate_random_object_speed(uint32_t seed, uint32_t object)
{
	seed = generate_random_seed(seed);
	seed = seed & ~0xE0u;
	io_write8(object + 0x32u, seed);
	seed = (seed & ~0xFFu) | unk_104310;
	seed = seed & ~0xF0u;
	seed = (seed & ~0xFFu) | (uint8_t)(seed - 0xFu);
	seed = (seed & ~0xFFu) | (uint8_t)(0u - seed);
	seed = (seed & ~0xFFFFu) | (uint16_t)(seed + 8u);
	io_write8(object + 0x32u, seed);
	return seed;
}

/* Updates the rider's map animations and dispatches behaviour based on the state byte and a visibility
   flag. */
void update_rider_behaviour(uint32_t object, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_state_value, uint32_t *p_target_slot)
{
	uint32_t x_position = *p_x_position;
	uint16_t d7 = 0, y_position = 0;
	uint32_t d6 = 0, ignored = 0;

	x_position |= r65 & 0xFF00u;
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations((uint16_t)x_position, y_position, *p_tile_number, object, p_collision_tile, p_y_distance, &d6, &ignored, p_target_slot);
	if ((io_read8(object + 3u) & 0x20u) == 0u)
	{
		d7 = (uint16_t)((uint32_t)(int8_t)io_read8(object + 0x73u) << 2);
		switch ((uint32_t)(int16_t)d7)
		{
		case 0:
			update_npc_random_action(d7, object, &x_position, p_tile_number, p_collision_tile, p_y_distance, &d6);
			break;
		case 4:
			x_position = boss_enter_screen(x_position, d7, object);
			break;
		case 8:
			d6 = compute_bullet_direction(d6, object);
			break;
		}
	}
	else
	{
		d7 = (uint16_t)((uint32_t)(int8_t)io_read8(object + 0x73u) << 2);
		switch ((uint32_t)(int16_t)d7)
		{
		case 0:
			update_enemy_spawn_behaviour(d7, object, &x_position, p_tile_number, p_collision_tile, p_y_distance, &d6);
			break;
		case 4:
			entity_check_screen_and_respond(d7, object, &x_position, p_tile_number, p_collision_tile, p_y_distance, &d6, p_target_slot);
			break;
		}
	}
	*p_x_position = x_position;
	*p_state_value = (*p_state_value & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Updates the enemy's spawn behaviour: sets facing, despawns when off-screen or timed out, checks screen
   proximity and nearby sprite slots to decide whether to randomize state or begin active movement. */
void update_enemy_spawn_behaviour(uint32_t seed, uint32_t enemy, uint32_t *p_timer, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_angle, uint32_t *p_facing_offset)
{
	uint32_t timer = *p_timer;
	uint32_t angle = *p_angle;
	uint32_t facing_offset = *p_facing_offset;
	uint32_t zero = 0, carry = 0;
	uint32_t lookup_result = 0, object = 0, sprite = 0;
	uint16_t t1 = 0;

	if (io_read8(enemy + 0x41u) == 0u)
		set_object_facing(enemy);
	else if (io_read8(enemy + 0x41u) == 1u)
	{
		io_write8(enemy + 0x2Bu, 0u);
		io_write8(enemy + 0x2Au, 9u);
		clear_player_state_and_velocities(enemy);
	}
	else
	{
		timer = (timer & ~0xFFFFu) | io_read16(enemy + 0x50u);
		t1 = timer;
		timer = (timer & ~0xFFFFu) | (uint16_t)(t1 - 0x60u);
		r65 = timer;
		if (t1 < 0x60u)
		{
			io_write8(enemy + 0x2Bu, 0u);
			io_write8(enemy + 0x2Au, 9u);
			clear_player_state_and_velocities(enemy);
		}
		else
		{
			timer = (timer & ~0xFFFFu) | (uint16_t)(timer - 0x20u);
			r65 = timer;
			if ((uint16_t)timer >= 0x100u)
			{
				io_write8(enemy + 0x2Bu, 0u);
				io_write8(enemy + 0x2Au, 9u);
				clear_player_state_and_velocities(enemy);
			}
			else
			{
				carry = check_screen_proximity_four(enemy);
				if (carry)
					randomize_object_state(seed, enemy);
				else
				{
					carry = find_nearby_sprite_slot(enemy);
					if (carry)
					{
						if (io_read8(enemy + 0x40u) == 0u)
							randomize_object_state(seed, enemy);
						else
						{
							compute_entity_sprite_speeds(enemy, &timer, p_speed_x, p_speed_y, &angle, &facing_offset, &seed, &sprite);
							if (io_read8(sprite + 0x12u) == 0u)
								randomize_object_state(seed, enemy);
							else
							{
								object = enemy;
								lookup_sprite_table(object, &seed, &lookup_result, &zero);
								if ((mem_read8(lookup_result + 3u) & 0x20u) == 0u)
									randomize_object_state(seed, enemy);
								else
								{
									io_write8(enemy + 0x2Au, 3u);
									clear_player_state_and_velocities(enemy);
								}
							}
						}
					}
					else if (io_read8(enemy + 0x74u) == 0u)
						set_object_facing(enemy);
					else
						timer = set_object_direction_by_position(enemy);
				}
			}
		}
	}
	*p_timer = timer;
	*p_angle = (*p_angle & 0xFFFF0000u) | (angle & 0xFFFFu);
	*p_facing_offset = (*p_facing_offset & 0xFFFF0000u) | (facing_offset & 0xFFFFu);
}

/* Sets the object's facing direction to right or left based on whether its horizontal position exceeds
   256, increments the animation frame counter, and resets the direction timers. */
uint32_t set_object_direction_by_position(uint32_t object)
{
	uint32_t d0 = 0;

	d0 = 0u;
	r65 = 0u;
	if (io_read16(object + 0x50u) >= 0x100u)
		d0 = (uint8_t)(d0 + 1u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	set_object_direction((uint8_t)d0, object);
	return d0;
}

/* Sets the object's direction and resets eight sub-object animation timers to their initial value. */
void set_object_direction(uint8_t direction, uint32_t object)
{
	io_write8(object + 0x2Bu, direction);
	io_write8(object + 0x26u, 0x40u);
	io_write8(object + 0xA6u, 0x40u);
	io_write8(object + 0x126u, 0x40u);
	io_write8(object + 0x1A6u, 0x40u);
	io_write8(object + 0x226u, 0x40u);
	io_write8(object + 0x2A6u, 0x40u);
	io_write8(object + 0x326u, 0x40u);
	io_write8(object + 0x3A6u, 0x40u);
}

/* Generates a random seed and uses it to pick one of two states for the object, setting the state byte
   and clearing velocities. */
void randomize_object_state(uint32_t seed, uint32_t object)
{
	seed = generate_random_seed(seed);
	seed = seed & ~0xF0u;
	if ((uint8_t)seed < 8u)
	{
		io_write8(object + 0x2Bu, 0u);
		io_write8(object + 0x2Au, 9u);
		clear_player_state_and_velocities(object);
		return;
	}
	generate_random_object_speed(seed, object);
	io_write8(object + 0x2Au, 4u);
	clear_player_state_and_velocities(object);
}

/* Sets the object to state 2, writes a facing value (positive or negated) into eight offset fields, and
   clears the direction flag. */
void set_object_facing(uint32_t object)
{
	uint16_t d0 = 0;

	io_write8(object + 0x2Au, 2u);
	clear_player_state_and_velocities(object);
	io_write8(object + 0x13u, 3u);
	io_write8(object + 0x16u, 0u);
	d0 = 0x40u;
	if (0x40u != io_read8(object + 0x26u))
	{
		io_write8(object + 0x2Bu, 0u);
		return;
	}
	if (io_read8(object + 0x2Bu) != 0u)
	{
		d0 = (uint16_t)(0u - (d0 | (r65 & 0xFF00u)));
		r65 = d0;
	}
	io_write8(object + 0x26u, (uint8_t)d0);
	io_write8(object + 0xA6u, (uint8_t)d0);
	io_write8(object + 0x126u, (uint8_t)d0);
	io_write8(object + 0x1A6u, (uint8_t)d0);
	io_write8(object + 0x226u, (uint8_t)d0);
	io_write8(object + 0x2A6u, (uint8_t)d0);
	io_write8(object + 0x326u, (uint8_t)d0);
	io_write8(object + 0x3A6u, (uint8_t)d0);
	io_write8(object + 0x2Bu, 0u);
}

/* Checks whether the entity is near a screen edge to randomize its state, otherwise tests for a sprite
   collision and clears state, generates a random speed, or enters a follow state based on the result. */
void entity_check_screen_and_respond(uint32_t seed, uint32_t entity, uint32_t *p_speed_x, uint32_t *p_screen_x, uint32_t *p_screen_y, uint32_t *p_y_distance, uint32_t *p_facing_offset, uint32_t *p_target_slot)
{
	uint32_t screen_x = *p_screen_x;
	uint32_t facing_offset = *p_facing_offset;
	uint32_t zero = 0, carry = 0, extend = 0;
	uint32_t lookup_result = 0, object = 0, sprite = 0;

	carry = check_screen_proximity_four(entity);
	if (carry)
		randomize_object_state(seed, entity);
	else if (io_read8(entity + 0x74u) == 0u)
		set_object_facing(entity);
	else
	{
		facing_offset = (uint16_t)r70;
		r82 = facing_offset;
		seed = (uint16_t)((screen_x & ~0xFF00u) | (r74 & 0xFF00u));
		check_sprite_collision(screen_x, entity, 0u, p_screen_y, p_y_distance, &facing_offset, &seed, p_target_slot, &carry, &extend);
		r76 = *p_screen_y;
		if (carry == 0u)
		{
			io_write8(entity + 0x2Bu, 0u);
			io_write8(entity + 0x2Au, 9u);
			clear_player_state_and_velocities(entity);
		}
		else if ((uint8_t)screen_x != 3u)
		{
			generate_random_object_speed(seed, entity);
			io_write8(entity + 0x2Au, 4u);
			clear_player_state_and_velocities(entity);
		}
		else
		{
			compute_entity_sprite_speeds(entity, p_speed_x, &screen_x, p_screen_y, p_y_distance, &facing_offset, &seed, &sprite);
			if (io_read8(sprite + 0x12u) == 0u)
				randomize_object_state(seed, entity);
			else
			{
				object = entity;
				lookup_sprite_table(object, &seed, &lookup_result, &zero);
				if ((mem_read8(lookup_result + 3u) & 0x20u) == 0u)
					randomize_object_state(seed, entity);
				else
				{
					io_write8(entity + 0x2Au, 6u);
					clear_player_state_and_velocities(entity);
				}
			}
		}
	}
	*p_screen_x = screen_x;
	*p_facing_offset = (*p_facing_offset & 0xFFFF0000u) | (facing_offset & 0xFFFFu);
}

/* Unused: Empty function that does nothing. */
void unreached_029fa6(void)
{
}

/* Advances an NPC's timer and, when it expires, picks a random action such as facing, walking, or
   jumping, checking screen proximity and sprite availability. */
void update_npc_random_action(uint32_t seed, uint32_t npc, uint32_t *p_timer_value, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_sprite)
{
	uint32_t timer_value = *p_timer_value;
	uint32_t speed_z = *p_speed_z;
	uint32_t sprite = *p_sprite;
	uint32_t zero = 0, carry = 0;
	uint32_t lookup_result = 0, object = 0, sprite_2 = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0;

	timer_value = (timer_value & ~0xFFFFu) | io_read16(npc + 0x50u);
	t1 = timer_value;
	timer_value = (timer_value & ~0xFFFFu) | (uint16_t)(t1 - 0x60u);
	r65 = timer_value;
	if (t1 < 0x60u)
		io_write8(npc + 0x73u, io_read8(npc + 0x73u) + 1u);
	else
	{
		timer_value = (timer_value & ~0xFFFFu) | (uint16_t)(timer_value - 0x20u);
		r65 = timer_value;
		if ((uint16_t)timer_value >= 0x100u)
			io_write8(npc + 0x73u, io_read8(npc + 0x73u) + 1u);
		else
		{
			carry = check_screen_proximity_four(npc);
			if (carry)
				pick_random_player_action(seed, npc);
			else
			{
				compute_entity_sprite_speeds(npc, &timer_value, p_speed_x, p_speed_y, &speed_z, &sprite, &seed, &sprite_2);
				if (io_read8(sprite_2 + 0x12u) == 0u)
				{
					carry = find_nearby_sprite_slot(npc);
					if (carry)
					{
						seed = generate_random_seed(seed);
						seed = seed & ~0xF8u;
						if ((uint8_t)seed < 5u)
							set_object_facing(npc);
						else
						{
							generate_random_object_speed(seed, npc);
							io_write8(npc + 0x2Au, 5u);
							clear_player_state_and_velocities(npc);
						}
					}
					else if (io_read8(npc + 0x74u) == 0u)
						set_object_facing(npc);
					else if (io_read8(npc + 0x32u) != 0u)
						io_write8(npc + 0x73u, 2u);
					else
					{
						generate_random_object_speed(seed, npc);
						io_write8(npc + 0x2Au, 4u);
						clear_player_state_and_velocities(npc);
					}
				}
				else
				{
					object = npc;
					lookup_sprite_table(object, &seed, &lookup_result, &zero);
					if ((mem_read8(lookup_result + 3u) & 0x20u) != 0u)
					{
						carry = find_nearby_sprite_slot(npc);
						if (carry)
						{
							seed = generate_random_seed(seed);
							seed = seed & ~0xF8u;
							if ((uint8_t)seed < 5u)
								set_object_facing(npc);
							else
							{
								generate_random_object_speed(seed, npc);
								io_write8(npc + 0x2Au, 5u);
								clear_player_state_and_velocities(npc);
							}
						}
						else if (io_read8(npc + 0x74u) == 0u)
							set_object_facing(npc);
						else if (io_read8(npc + 0x32u) != 0u)
							io_write8(npc + 0x73u, 2u);
						else
						{
							generate_random_object_speed(seed, npc);
							io_write8(npc + 0x2Au, 4u);
							clear_player_state_and_velocities(npc);
						}
					}
					else
					{
						carry = find_nearby_sprite_slot(npc);
						if (carry == 0u)
						{
							if (io_read8(npc + 0x74u) == 0u)
								set_object_facing(npc);
							else if (io_read8(npc + 0x32u) != 0u)
							{
								seed = generate_random_seed(seed);
								if ((seed & 0x10u) == 0u)
								{
									io_write8(npc + 0x2Au, 5u);
									clear_player_state_and_velocities(npc);
								}
								else
									io_write8(npc + 0x73u, io_read8(npc + 0x73u) + 1u);
							}
							else
							{
								seed = generate_random_object_speed(seed, npc);
								seed = generate_random_seed(seed);
								t2 = seed & 4u;
								seed = (seed & ~0xFFu) | t2;
								if (t2 == 0u)
									io_write8(npc + 0x73u, 2u);
								else
								{
									generate_random_object_speed(seed, npc);
									io_write8(npc + 0x2Au, 4u);
									clear_player_state_and_velocities(npc);
								}
							}
						}
						else if (io_read8(npc + 0x40u) == 0u)
						{
							if (io_read8(npc + 0x32u) != 0u)
								io_write8(npc + 0x73u, 2u);
							else
							{
								generate_random_object_speed(seed, npc);
								io_write8(npc + 0x73u, io_read8(npc + 0x73u) + 1u);
							}
						}
						else if (io_read8(npc + 0x74u) == 0u)
						{
							io_write8(npc + 0x2Au, 3u);
							clear_player_state_and_velocities(npc);
						}
						else if (io_read8(npc + 0x32u) != 0u)
							io_write8(npc + 0x73u, 2u);
						else
						{
							generate_random_object_speed(seed, npc);
							io_write8(npc + 0x73u, io_read8(npc + 0x73u) + 1u);
						}
					}
				}
			}
		}
	}
	*p_timer_value = timer_value;
	*p_speed_z = (*p_speed_z & 0xFFFF0000u) | (speed_z & 0xFFFFu);
	*p_sprite = (*p_sprite & 0xFFFF0000u) | (sprite & 0xFFFFu);
}

/* Clamps and stops the enemy, then when its timer fires, clears the facing flags and spawns four rider
   groups via init_rider_spawn. */
void init_rider_wave(uint32_t enemy, uint32_t *p_sprite_index, uint32_t *p_sprite_count, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_source_data, uint32_t *p_object_slot)
{
	uint32_t a1 = 0, rider = 0;
	uint32_t stack = 0;
	uint8_t t1 = 0;

	clamp_object_y_position(enemy);
	stop_enemy_at_screen_edge(enemy);
	t1 = io_read8(enemy + 0x32u);
	io_write8(enemy + 0x32u, t1 - 1u);
	if (t1 != 1u)
		return;
	unk_1061A2 = 1u;
	io_write8(enemy + 0x43u, 1u);
	io_write8(enemy + 2u, io_read8(enemy + 2u) & 0x7Fu);
	io_write8(enemy + 0x82u, io_read8(enemy + 0x82u) & 0x7Fu);
	io_write8(enemy + 0x102u, io_read8(enemy + 0x102u) & 0x7Fu);
	io_write8(enemy + 0x182u, io_read8(enemy + 0x182u) & 0x7Fu);
	io_write8(enemy + 0x202u, io_read8(enemy + 0x202u) & 0x7Fu);
	io_write8(enemy + 0x282u, io_read8(enemy + 0x282u) & 0x7Fu);
	io_write8(enemy + 0x302u, io_read8(enemy + 0x302u) & 0x7Fu);
	io_write8(enemy + 0x382u, io_read8(enemy + 0x382u) & 0x7Fu);
	a1 = unk_10615C;
	r49 = a1;
	mem_write8(a1 + 2u, mem_read8(a1 + 2u) & 0x7Fu);
	mem_write8(a1 + 0x82u, mem_read8(a1 + 0x82u) & 0x7Fu);
	unk_104211 = 0u;
	unk_104212 = 4u;
	unk_104251 = 0u;
	unk_104252 = 4u;
	unk_104291 = 0u;
	unk_104292 = 4u;
	unk_1042D1 = 0u;
	unk_1042D2 = 4u;
	stack = enemy;
	rider = SPRITE_RAM + 0x1C80u;
	init_rider_spawn(rider, p_sprite_index, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_source_data, p_object_slot);
	rider = SPRITE_RAM + 0x1F80u;
	init_rider_spawn(rider, p_sprite_index, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_source_data, p_object_slot);
	rider = SPRITE_RAM + 0x2280u;
	init_rider_spawn(rider, p_sprite_index, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_source_data, p_object_slot);
	rider = SPRITE_RAM + 0x2580u;
	init_rider_spawn(rider, p_sprite_index, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_source_data, p_object_slot);
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x3Fu);
	io_write8(stack + 0x73u, io_read8(stack + 0x73u) + 1u);
}

/* Activates the rider's sub-objects, spawns its follow-up and boss groups, and sets up its animation
   link and facing direction. */
void init_rider_spawn(uint32_t rider, uint32_t *p_sprite_index, uint32_t *p_count, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_source_data, uint32_t *p_object_slot)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t carry = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;

	if (io_read8(rider + 2u) == 0u)
		return;
	io_write8(rider + 2u, io_read8(rider + 2u) & 0x7Fu);
	io_write8(rider + 0x82u, io_read8(rider + 0x82u) & 0x7Fu);
	io_write8(rider + 0x102u, io_read8(rider + 0x102u) & 0x7Fu);
	io_write8(rider + 0x182u, io_read8(rider + 0x182u) & 0x7Fu);
	io_write8(rider + 0x202u, io_read8(rider + 0x202u) & 0x7Fu);
	io_write8(rider + 0x282u, io_read8(rider + 0x282u) & 0x7Fu);
	io_write16(rider + 0x22u, 0x8100u);
	io_write8(rider + 0xCDu, 4u);
	horse_rider_spawn_followup_group(rider, &ignored, &ignored_2, &ignored_3, p_sprite_attributes, p_source_data, &ignored_4, &ignored_5);
	io_write8(rider + 0x75u, 0u);
	io_write8(rider + 0x31u, 3u);
	io_write8(rider + 0x35u, 0u);
	io_write8(rider + 0x2Cu, 0u);
	count = 0x153u;
	r65 = 0x153u;
	spawn_boss_group_plain(rider, &count, p_count, &ignored_3, p_sprite_attributes, p_source_data, &ignored_6, &ignored_7, &ignored_4, &ignored_5);
	boss_group_spawn_facing_right(rider, &sprite_index, p_sprite_flags, p_sprite_attributes, p_source_data, &ignored_6, &ignored_7, p_object_slot, &ignored_5, &carry);
	sprite_index = IN_PAGE(sprite_index, io_read8(rider + 0x20u));
	sprite_index = LINKED(sprite_index, sprite_index & 3u);
	sprite_index = LINKED(sprite_index, (uint16_t)(sprite_index << 1));
	r65 = sprite_index;
	r49 = data_0586b4_ADDRESS;
	io_write16(rider + 0x50u, data_0586b4[(uint16_t)sprite_index / 2u]);
	io_write16(rider + 0x54u, 0x38u);
	io_write8(rider + 3u, io_read8(rider + 3u) & 0xCFu);
	io_write8(rider + 3u, io_read8(rider + 3u) | 0x10u);
	*p_sprite_index = sprite_index;
}

/* Stops the enemy at the edge and fills two tile RAM regions with alternating 0 and 0x31 byte patterns. */
void fill_tile_ram_pattern(uint32_t enemy)
{
	uint8_t d0 = 0, d1 = 0;
	uint32_t a1 = 0, a2 = 0;
	uint32_t t1 = 0, t2 = 0;

	stop_enemy_at_edge(enemy);
	d0 = 0u;
	d1 = 0x31u;
	a1 = TILE_RAM + 0x2000u;
	a2 = TILE_RAM + 0x1000u;
	do
	{
		io_write8(a1, d0);
		t1 = a2;
		a2++;
		io_write8(t1, d0);
		a1++;
		io_write8(a1, d1);
		t2 = a2;
		a2++;
		io_write8(t2, d1);
		a1++;
	} while (a1 != TILE_RAM + 0x3000u);
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	r49 = a1;
	r50 = a2;
	r67 = d1;
}

/* Stops the enemy's horizontal movement at the screen edge and clears its velocities when it is moving
   left and its vertical position is above a threshold. */
void stop_enemy_at_edge(uint32_t enemy)
{
	stop_enemy_at_screen_edge(enemy);
	if ((int16_t)io_read16(enemy + 0x7Cu) < 0 && io_read16(enemy + 0x54u) < 0x38u)
		clear_object_velocities(enemy);
}

/* Stops the enemy at the screen edge, copies a palette bank, spawns a wave from the enemy's script, and
   sets its action byte and counter. */
void spawn_wave_with_palette(uint32_t enemy, uint32_t *p_sub_state, uint32_t *p_spawn_data, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data_pointer)
{
	uint32_t spawn_data = *p_spawn_data;
	uint32_t extend = 0;
	uint32_t entity = 0, ignored = 0, ignored_2 = 0, record = 0, table_address = 0;

	stop_enemy_at_edge(enemy);
	record = palette_record_06f120_ADDRESS;
	copy_palette_from_record(record, p_speed_y, &ignored, p_wave_data_pointer);
	entity = enemy;
	table_address = child_script_02ae20_ADDRESS;
	spawn_wave_from_entity(entity, p_sub_state, &spawn_data, p_speed_x, p_speed_y, p_speed_z, &ignored, &ignored_2, p_wave_data_pointer, &table_address, &extend);
	io_write8(enemy + 0x32u, 0x60u);
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	io_write8(enemy + 0x33u, 0u);
	*p_spawn_data = (*p_spawn_data & 0xFFFF0000u) | (spawn_data & 0xFFFFu);
}

/* Counts down the enemy's timer, stopping it at the edge, and on expiry plays a sound and resets the
   timer to either 0x68 or 0x48 depending on which tick it reached. */
void update_type_minus_77_timer(uint32_t enemy)
{
	uint8_t sound_byte = 0;
	uint8_t t1 = 0;

	stop_enemy_at_edge(enemy);
	t1 = io_read8(enemy + 0x32u);
	io_write8(enemy + 0x32u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(enemy + 0x33u, io_read8(enemy + 0x33u) + 1u);
	if (io_read8(enemy + 0x33u) == 1u)
	{
		sound_byte = 0x37u;
		queue_or_play_sound(sound_byte, 0u);
		io_write8(enemy + 0x32u, 0x68u);
		return;
	}
	sound_byte = 0x38u;
	queue_or_play_sound(sound_byte, 0u);
	io_write8(enemy + 0x32u, 0x48u);
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
}

/* Stops the enemy at the screen edge, then when the rider's sub-object is inactive, runs the scroll
   phases for the group. */
void update_rider_group(uint32_t enemy, uint32_t *p_sprite_index, uint32_t *p_result_flags, uint32_t *p_scroll_base, uint32_t *p_x_speed, uint32_t *p_y_speed, uint32_t *p_speed_flags, uint32_t *p_extra_flags, uint32_t *p_handler_type)
{
	uint32_t a1 = 0;

	stop_enemy_at_edge(enemy);
	a1 = unk_106158;
	r49 = a1;
	if (mem_read8(a1 + 2u) != 0u)
		return;
	render_rider_scroll(p_sprite_index, p_result_flags, p_scroll_base, p_x_speed, p_y_speed, p_speed_flags, p_extra_flags, p_handler_type);
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
}

/* Activates the rider's sub-objects, copies the palette from a record, sets the facing flags on all
   sprite layers, and activates four rider groups. */
void enable_rider_group(uint32_t enemy, uint32_t *p_sprite_index, uint32_t *p_sprite_count, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_fill_mask, uint32_t *p_source_data, uint32_t *p_first_entry)
{
	uint32_t a1 = 0, ignored = 0, record = 0;

	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	io_write8(enemy + 0x13u, 0xBu);
	io_write8(enemy + 0x16u, 0u);
	io_write16(enemy + 0x54u, 0x38u);
	record = palette_record_010d9e_ADDRESS;
	copy_palette_from_record(record, p_fill_mask, &ignored, p_first_entry);
	io_write8(enemy + 2u, io_read8(enemy + 2u) | 0x80u);
	io_write8(enemy + 0x82u, io_read8(enemy + 0x82u) | 0x80u);
	io_write8(enemy + 0x102u, io_read8(enemy + 0x102u) | 0x80u);
	io_write8(enemy + 0x182u, io_read8(enemy + 0x182u) | 0x80u);
	io_write8(enemy + 0x202u, io_read8(enemy + 0x202u) | 0x80u);
	io_write8(enemy + 0x282u, io_read8(enemy + 0x282u) | 0x80u);
	io_write8(enemy + 0x302u, io_read8(enemy + 0x302u) | 0x80u);
	io_write8(enemy + 0x382u, io_read8(enemy + 0x382u) | 0x80u);
	a1 = unk_10615C;
	mem_write8(a1 + 2u, mem_read8(a1 + 2u) | 0x80u);
	mem_write8(a1 + 0x82u, mem_read8(a1 + 0x82u) | 0x80u);
	r49 = SPRITE_RAM + 0x1C80u;
	activate_rider_group(p_sprite_index, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_source_data, p_first_entry);
	r49 = SPRITE_RAM + 0x1F80u;
	activate_rider_group(p_sprite_index, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_source_data, p_first_entry);
	r49 = SPRITE_RAM + 0x2280u;
	activate_rider_group(p_sprite_index, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_source_data, p_first_entry);
	r49 = SPRITE_RAM + 0x2580u;
	activate_rider_group(p_sprite_index, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_source_data, p_first_entry);
	unk_105805 = 0u;
	unk_1061A2 = 0u;
	unk_105830 = 1u;
	io_write8(enemy + 0x34u, 0x18u);
}
