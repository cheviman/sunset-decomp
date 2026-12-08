/**
 *    Name:        engine/objects.c
 *    Description: the objects' lists and slots, their states and the dispatch to their handlers
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Ticks all game objects with the given scroll and map parameters, then clears the frame counter flag. */
void tick_game_objects_and_clear_flag(uint32_t scroll_flags, uint32_t map_base, uint32_t *p_frame_value, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_sprite_position, uint32_t *p_tile_data_table)
{
	tick_all_game_objects(scroll_flags, map_base, p_frame_value, p_tile_index, p_tile_offset, p_tile_line, p_sprite_position, p_tile_data_table);
	unk_105C10 = 0u;
}

/* Loops over every game object slot, dispatches each active one's state handler by type, applies its
   frame data, moves it by velocity, checks screen bounds, and computes sprite positions. */
void tick_all_game_objects(uint32_t scroll_flags, uint32_t map_base, uint32_t *p_frame_value, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_sprite_position, uint32_t *p_tile_data_table)
{
	uint32_t sprite_position = *p_sprite_position;
	uint32_t a0 = 0, a6 = 0, extra_five = 0, ignored = 0, ignored_2 = 0;

	a0 = SPRITE_RAM + 0x3880u;
	do
	{
		if (io_read8(a0 + 2u) != 0u)
		{
			sprite_position = apply_group_speed_offset(sprite_position, a0);
			reset_object_timer(a0);
			sprite_position = IN_PAGE(sprite_position, io_read8(a0 + 0x20u));
			sprite_position = LINKED(sprite_position, (uint16_t)(int8_t)sprite_position);
			sprite_position = LINKED(sprite_position, (uint16_t)(sprite_position << 2));
			a6 = TABLE32(code_table_015608, (uint32_t)(int16_t)sprite_position);
			sprite_position = IN_PAGE(sprite_position, io_read8(a0 + 0x31u));
			sprite_position = LINKED(sprite_position, (uint16_t)(int8_t)sprite_position);
			sprite_position = LINKED(sprite_position, (uint16_t)(sprite_position << 2));
			switch (a6)
			{
			case dispatch_object_state_ADDRESS:
				dispatch_object_state((uint16_t)sprite_position, a0);
				break;
			case dispatch_object_state_handler_b_ADDRESS:
				dispatch_object_state_handler_b((uint16_t)sprite_position, a0, &scroll_flags, &map_base, p_tile_index, p_tile_offset, p_tile_line, p_tile_data_table);
				break;
			case dispatch_object_state_handler_c_ADDRESS:
				dispatch_object_state_handler_c((uint16_t)sprite_position, a0, &scroll_flags, &map_base, p_tile_index, p_tile_offset, p_tile_line, p_tile_data_table);
				break;
			case dispatch_rider_state_handler_ADDRESS:
				dispatch_rider_state_handler((uint16_t)sprite_position, a0, &scroll_flags, &map_base, p_tile_index, p_tile_offset, p_tile_line, p_tile_data_table);
				break;
			case dispatch_type_51_state_handler_ADDRESS:
				dispatch_type_51_state_handler((uint16_t)sprite_position, a0, &scroll_flags, &map_base, p_tile_index, p_tile_offset, p_tile_line, p_tile_data_table);
				break;
			case dispatch_projectile_state_handler_ADDRESS:
				dispatch_projectile_state_handler((uint16_t)sprite_position, a0, &scroll_flags, &map_base, p_tile_index, p_tile_offset, p_tile_line, p_tile_data_table);
				break;
			}
			apply_object_frame(&scroll_flags, p_frame_value, &map_base, p_tile_index, p_tile_offset, p_tile_line, &extra_five, &a0, &ignored, &ignored_2, p_tile_data_table, &a6);
			apply_subpixel_drift(a0);
			check_object_screen_bounds(a0);
			sprite_position = compute_sprite_positions(sprite_position, a0);
		}
		a0 += 0x80u;
	} while (a0 < SPRITE_RAM + 0x3F80u);
	*p_sprite_position = sprite_position;
}

/* Clears bit 0 of the object's flag byte at offset 0x60 and resets the byte at offset 0x31 to 255 when
   that bit is set. */
void reset_object_timer(uint32_t object)
{
	if ((io_read8(object + 0x60u) & 1u) != 0u)
	{
		io_write8(object + 0x60u, io_read8(object + 0x60u) & 0x7Eu);
		io_write8(object + 0x31u, 0xFFu);
	}
}

/* Computes two 16-bit sprite positions by adding base offsets from the object to the screen coordinates
   at offsets 0x50 and 0x54. */
uint32_t compute_sprite_positions(uint32_t combined_position, uint32_t object)
{
	io_write16(object + 0xCu, io_read16(object + 0x50u) + io_read16(object + 0x58u));
	combined_position = (combined_position & ~0xFFFFu) | io_read16(object + 0x54u);
	combined_position = (combined_position & ~0xFFFFu) | (uint16_t)(combined_position + io_read16(object + 0x5Au));
	io_write16(object + 8u, combined_position);
	io_write16(object + 0x3Cu, io_read16(object + 0x50u) + io_read16(object + 0x68u));
	combined_position = (combined_position & ~0xFFFFu) | io_read16(object + 0x54u);
	combined_position = (combined_position & ~0xFFFFu) | (uint16_t)(combined_position + io_read16(object + 0x6Au));
	io_write16(object + 0x3Eu, combined_position);
	return combined_position;
}

/* Moves the object by its velocity when active, accumulating sub-pixel remainders for smooth scrolling. */
void apply_subpixel_drift(uint32_t object)
{
	uint32_t t1 = 0, t2 = 0;

	if (io_read8(object + 0x13u) == 1u)
	{
		io_write16(object + 0x78u, io_read16(object + 0x78u) + io_read16(object + 0x7Au));
		t1 = io_read32(object + 0x50u) + ((uint32_t)(int16_t)io_read16(object + 0x78u) << 8);
		io_write16(object + 0x52u, t1);
		io_write16(object + 0x50u, t1 >> 16);
		io_write16(object + 0x7Cu, io_read16(object + 0x7Cu) + io_read16(object + 0x7Eu));
		t2 = io_read32(object + 0x54u) + ((uint32_t)(int16_t)io_read16(object + 0x7Cu) << 8);
		io_write16(object + 0x56u, t2);
		io_write16(object + 0x54u, t2 >> 16);
	}
}

/* Resets the object's position and speed to zero when it moves outside the visible screen area. */
void check_object_screen_bounds(uint32_t object)
{
	uint16_t d7 = 0;

	d7 = io_read16(object + 0x50u);
	if (d7 < 0x60u || d7 >= 0x1A0u || io_read16(object + 0x54u) >= 0x100u)
	{
		io_write16(object + 2u, 0u);
		io_write16(object + 0x60u, 0u);
		io_write16(object, 0u);
		io_write16(object + 6u, 0u);
	}
}

/* Reads enemy or object definitions from a ROM table, loading sprite, position, and behaviour data into
   the work RAM object array. */
void load_object_data_from_table(uint32_t table_base, uint32_t *p_count, uint32_t *p_flags, uint32_t *p_data_pointer)
{
	uint32_t data_pointer = *p_data_pointer;
	uint16_t flags = 0;
	uint32_t a4 = 0, count = 0;
	uint16_t t1 = 0;

	count = io_read8(table_base + 0x21u);
	count = (uint16_t)(count - 1u);
	a4 = table_base;
	do
	{
		flags = mem_read16(data_pointer);
		io_write16(a4 + 2u, io_read16(a4 + 2u) | flags);
		data_pointer += 2u;
		io_write16(a4 + 0x60u, mem_read16(data_pointer));
		data_pointer += 2u;
		io_write16(a4 + 0xAu, mem_read16(data_pointer));
		io_write16(a4 + 0x62u, mem_read16(data_pointer));
		data_pointer += 2u;
		io_write8(a4 + 0x6Eu, mem_read8(data_pointer));
		data_pointer++;
		flags = (uint16_t)((flags & ~0xFFu) | mem_read8(data_pointer));
		t1 = count - 1u;
		count = t1;
		data_pointer++;
		a4 += 0x80u;
	} while (t1 != 0xFFFFu);
	r76 = count;
	*p_count = count;
	*p_flags = (*p_flags & 0xFFFF0000u) | flags;
	*p_data_pointer = data_pointer;
}

/* Sets the object's facing direction from a table entry selected by a global index, and clears global
   state when a specific flag combination is set. */
void set_object_initial_direction(uint32_t object, uint32_t table)
{
	uint16_t d7 = 0;
	uint8_t t1 = 0;

	t1 = unk_1041A1;
	d7 = t1;
	if (t1 != 0u)
		d7--;
	d7 = mem_read16(table + (int16_t)((uint32_t)d7 << 1));
	io_write16(object + 0xAu, d7);
	io_write16(object + 0x62u, d7);
	if ((io_read8(object + 0x61u) & 0x40u) != 0u && (io_read8(object + 0x61u) & 0x80u) != 0u)
	{
		unk_10585A = 0u;
		unk_10585C = 0u;
		unk_10585E = 0u;
		unk_105860 = 0u;
	}
}

/* Stores the entity reference and delegates to the wave spawner to initialise the next batch of enemies
   with their speeds and wave data. */
void initialise_wave_batch(uint32_t entity, uint32_t table_address, uint32_t *p_sub_state, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_object_pointer, uint32_t *p_entity_out, uint32_t *p_wave_data_pointer, uint32_t *p_extend)
{
	uint32_t y_position = *p_y_position;
	uint32_t extend = *p_extend;
	uint32_t a5 = 0, ignored = 0;

	*p_entity_out = entity;
	spawn_wave_from_entity(*p_entity_out, p_sub_state, &y_position, p_speed_x, p_speed_y, p_speed_z, &ignored, p_object_pointer, &a5, &table_address, &extend);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
	*p_wave_data_pointer = a5;
	*p_extend = extend;
}

/* Writes the entity's table pointer and direction byte, then advances the wave spawner to spawn the next
   batch of enemies. */
void spawn_wave_from_entity(uint32_t entity, uint32_t *p_sub_state, uint32_t *p_spawn_data, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_index, uint32_t *p_object_pointer, uint32_t *p_wave_data_pointer, uint32_t *p_table_address, uint32_t *p_extend)
{
	uint32_t spawn_data = *p_spawn_data;
	uint32_t extend = *p_extend;

	io_write32(entity + 0x44u, *p_table_address);
	io_write8(entity + 0x3Au, mem_read8(*p_table_address + 1u));
	advance_wave_spawner(entity, p_sub_state, &spawn_data, p_speed_x, p_speed_y, p_speed_z, p_wave_index, p_object_pointer, p_wave_data_pointer, p_table_address, &extend);
	*p_spawn_data = (*p_spawn_data & 0xFFFF0000u) | (spawn_data & 0xFFFFu);
	*p_extend = extend;
}

/* Advances the wave spawner for an entity without writing the entity's table pointer first. */
void advance_wave_spawner_direct(uint32_t entity, uint32_t *p_sub_state, uint32_t *p_spawn_data, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data_pointer)
{
	uint32_t spawn_data = *p_spawn_data;
	uint32_t extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, wave_controller = 0;

	wave_controller = entity;
	advance_wave_spawner(wave_controller, p_sub_state, &spawn_data, p_speed_x, p_speed_y, p_speed_z, &ignored, &ignored_2, p_wave_data_pointer, &ignored_3, &extend);
	*p_spawn_data = (*p_spawn_data & 0xFFFF0000u) | (spawn_data & 0xFFFFu);
}

/* Steps the wave spawner's delay counter and, when it expires, reads the wave record to spawn enemies
   and advance the data pointer. */
void advance_wave_spawner(uint32_t wave_controller, uint32_t *p_sub_state, uint32_t *p_spawn_data, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_index, uint32_t *p_object_pointer, uint32_t *p_wave_data_pointer, uint32_t *p_table_address, uint32_t *p_extend)
{
	uint32_t spawn_data = *p_spawn_data;
	uint32_t extend = *p_extend;
	uint32_t carry = 0;
	uint32_t sub_state = 0, wave_data_pointer = 0;
	uint8_t t1 = 0;

	sub_state = 0u;
	r65 = 0u;
	wave_data_pointer = io_read32(wave_controller + 0x44u);
	if (io_read8(wave_controller + 0x3Au) != 0u)
	{
		t1 = io_read8(wave_controller + 0x3Au);
		carry = t1 == 0u;
		extend = carry;
		io_write8(wave_controller + 0x3Au, t1 - 1u);
		if (t1 == 1u)
		{
			sub_state = mem_read8(wave_data_pointer);
			r64 = sub_state & 0xFu;
			if ((mem_read8(wave_data_pointer) & 0x80u) == 0u)
			{
				if ((mem_read8(wave_data_pointer) & 0x40u) != 0u)
					wave_data_pointer = mem_read32(wave_data_pointer + 2u);
				if ((mem_read8(wave_data_pointer) & 0x10u) != 0u)
					spawn_wave_backward(wave_controller, wave_data_pointer, &spawn_data, p_speed_x, p_speed_y, p_speed_z, p_wave_index, p_object_pointer, p_table_address, &carry, &extend);
				else
					spawn_wave_forward(wave_controller, wave_data_pointer, &spawn_data, p_speed_x, p_speed_y, p_speed_z, p_wave_index, p_object_pointer, p_table_address, &carry, &extend);
				if (carry == 0u)
					r64 = 0u;
				wave_data_pointer += 8u;
				io_write8(wave_controller + 0x3Au, mem_read8(wave_data_pointer + 1u));
				io_write32(wave_controller + 0x44u, wave_data_pointer);
			}
		}
		else
		{
			sub_state = 0u;
			r64 = 0u;
			r65 = 0u;
		}
	}
	else
		r64 = 0xFu;
	*p_sub_state = sub_state;
	*p_spawn_data = (*p_spawn_data & 0xFFFF0000u) | (spawn_data & 0xFFFFu);
	*p_wave_data_pointer = wave_data_pointer;
	*p_extend = extend;
}

/* Spawns a wave of enemies from a wave record, copying each enemy's data into a new object slot and
   setting their initial speeds. */
void spawn_wave_forward(uint32_t enemy_table, uint32_t wave_record, uint32_t *p_enemy_count, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_index, uint32_t *p_object_end, uint32_t *p_last_object, uint32_t *p_carry, uint32_t *p_extend)
{
	uint16_t enemy_count = (uint16_t)*p_enemy_count;
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint32_t speed_z = *p_speed_z;
	uint32_t wave_index = *p_wave_index;
	uint32_t carry = *p_carry;
	uint32_t extend = *p_extend;
	uint16_t d2 = 0;
	uint32_t d7 = 0, last_object = 0, object_end = 0;
	uint32_t stack = 0;
	uint8_t t1 = 0, t35 = 0;
	uint32_t t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0, t20 = 0, t21 = 0, t22 = 0, t23 = 0, t24 = 0, t25 = 0, t26 = 0, t27 = 0, t28 = 0, t29 = 0, t30 = 0, t31 = 0, t32 = 0, t33 = 0, t34 = 0;

	wave_index = IN_PAGE(wave_index, mem_read8(wave_record + 2u));
	wave_index = LINKED(wave_index, wave_index & 0xFu);
	wave_index = LINKED(wave_index, (uint16_t)(wave_index << 3));
	object_end = rom_013FB8[(uint16_t)wave_index / 4u] - 0x80u;
	stack = object_slots[(uint16_t)wave_index / 4u] - 0x80u;
	last_object = 0x15128u;
	d2 = DATA8(0x15128u + (int16_t)(int8_t)mem_read8(wave_record + 3u));
	wave_index = LINKED(wave_index, d2);
	for (;;)
	{
		if ((mem_read8(object_end + 2u) & 1u) != 0u)
		{
			wave_index = LINKED(wave_index, d2);
			object_end -= 0x80u;
			if (stack < object_end)
				continue;
			extend = 0u;
			carry = 0u;
			r51 = object_end;
			r70 = d2;
			break;
		}
		t1 = wave_index;
		wave_index = IN_PAGE(wave_index, (uint8_t)(t1 - 1u));
		if (t1 != 1u)
		{
			object_end -= 0x80u;
			if (stack < object_end)
				continue;
			extend = 0u;
			carry = 0u;
			r51 = object_end;
			r70 = d2;
			break;
		}
		r50 = object_end;
		enemy_count = (uint16_t)d2;
		r74 = enemy_count;
		speed_z = 0u;
		speed_y = 0u;
		speed_x = 0u;
		do
		{
			wave_index = speed_x;
			t2 = object_end + 0x80u - 4u;
			mem_write16(t2 + 2u, wave_index);
			mem_write16(t2, wave_index >> 16);
			t3 = t2 - 4u;
			mem_write16(t3 + 2u, speed_z);
			mem_write16(t3, speed_z >> 16);
			t4 = t3 - 4u;
			mem_write16(t4 + 2u, speed_y);
			mem_write16(t4, speed_y >> 16);
			t5 = t4 - 4u;
			mem_write16(t5 + 2u, speed_x);
			mem_write16(t5, speed_x >> 16);
			t6 = t5 - 4u;
			mem_write16(t6 + 2u, wave_index);
			mem_write16(t6, wave_index >> 16);
			t7 = t6 - 4u;
			mem_write16(t7 + 2u, speed_z);
			mem_write16(t7, speed_z >> 16);
			t8 = t7 - 4u;
			mem_write16(t8 + 2u, speed_y);
			mem_write16(t8, speed_y >> 16);
			t9 = t8 - 4u;
			mem_write16(t9 + 2u, speed_x);
			mem_write16(t9, speed_x >> 16);
			t10 = t9 - 4u;
			mem_write16(t10 + 2u, wave_index);
			mem_write16(t10, wave_index >> 16);
			t11 = t10 - 4u;
			mem_write16(t11 + 2u, speed_z);
			mem_write16(t11, speed_z >> 16);
			t12 = t11 - 4u;
			mem_write16(t12 + 2u, speed_y);
			mem_write16(t12, speed_y >> 16);
			t13 = t12 - 4u;
			mem_write16(t13 + 2u, speed_x);
			mem_write16(t13, speed_x >> 16);
			t14 = t13 - 4u;
			mem_write16(t14 + 2u, wave_index);
			mem_write16(t14, wave_index >> 16);
			t15 = t14 - 4u;
			mem_write16(t15 + 2u, speed_z);
			mem_write16(t15, speed_z >> 16);
			t16 = t15 - 4u;
			mem_write16(t16 + 2u, speed_y);
			mem_write16(t16, speed_y >> 16);
			t17 = t16 - 4u;
			mem_write16(t17 + 2u, speed_x);
			mem_write16(t17, speed_x >> 16);
			t18 = t17 - 4u;
			mem_write16(t18 + 2u, wave_index);
			mem_write16(t18, wave_index >> 16);
			t19 = t18 - 4u;
			mem_write16(t19 + 2u, speed_z);
			mem_write16(t19, speed_z >> 16);
			t20 = t19 - 4u;
			mem_write16(t20 + 2u, speed_y);
			mem_write16(t20, speed_y >> 16);
			t21 = t20 - 4u;
			mem_write16(t21 + 2u, speed_x);
			mem_write16(t21, speed_x >> 16);
			t22 = t21 - 4u;
			mem_write16(t22 + 2u, wave_index);
			mem_write16(t22, wave_index >> 16);
			t23 = t22 - 4u;
			mem_write16(t23 + 2u, speed_z);
			mem_write16(t23, speed_z >> 16);
			t24 = t23 - 4u;
			mem_write16(t24 + 2u, speed_y);
			mem_write16(t24, speed_y >> 16);
			t25 = t24 - 4u;
			mem_write16(t25 + 2u, speed_x);
			mem_write16(t25, speed_x >> 16);
			t26 = t25 - 4u;
			mem_write16(t26 + 2u, wave_index);
			mem_write16(t26, wave_index >> 16);
			t27 = t26 - 4u;
			mem_write16(t27 + 2u, speed_z);
			mem_write16(t27, speed_z >> 16);
			t28 = t27 - 4u;
			mem_write16(t28 + 2u, speed_y);
			mem_write16(t28, speed_y >> 16);
			t29 = t28 - 4u;
			mem_write16(t29 + 2u, speed_x);
			mem_write16(t29, speed_x >> 16);
			t30 = t29 - 4u;
			mem_write16(t30 + 2u, wave_index);
			mem_write16(t30, wave_index >> 16);
			t31 = t30 - 4u;
			mem_write16(t31 + 2u, speed_z);
			mem_write16(t31, speed_z >> 16);
			t32 = t31 - 4u;
			mem_write16(t32 + 2u, speed_y);
			mem_write16(t32, speed_y >> 16);
			t33 = t32 - 4u;
			mem_write16(t33 + 2u, speed_x);
			mem_write16(t33, speed_x >> 16);
			last_object = t33;
			mem_write8(object_end + 2u, 1u);
			mem_write8(object_end + 0x20u, mem_read8(wave_record + 3u));
			mem_write16(object_end + 0x22u, mem_read16(wave_record + 4u));
			mem_write8(object_end + 0x21u, (uint8_t)d2);
			if (enemy_count == d2)
			{
				d7 = mem_read8(wave_record + 6u);
				d7 = (uint16_t)(int8_t)d7;
				mem_write32(object_end + 0x50u, ((d7 << 16) | (d7 >> 16)) + io_read32(enemy_table + 0x50u));
				wave_index = mem_read8(wave_record + 7u);
				wave_index = (uint16_t)(int8_t)wave_index;
				wave_index = ((wave_index << 16) | (wave_index >> 16)) + io_read32(enemy_table + 0x54u);
				mem_write32(object_end + 0x54u, wave_index);
				last_object = unk_105CA0_ADDRESS;
				wave_index = IN_PAGE(wave_index, mem_read8(wave_record + 2u));
				wave_index = LINKED(wave_index, wave_index & 0xF0u);
				wave_index = (wave_index & ~0xFFu) | ((uint8_t)wave_index >> 4);
				mem_write8(object_end + 0x2Cu, wave_index);
				if (unk_105CA0((uint16_t)wave_index) != 0xFFu)
				{
					t34 = last_object + (uint16_t)wave_index;
					mem_write8(t34, mem_read8(t34) + 1u);
				}
			}
			t35 = (uint8_t)enemy_count;
			enemy_count = (uint8_t)(t35 - 1u);
			object_end += 0x80u;
		} while (t35 != 1u);
		extend = 0u;
		carry = 1u;
		r51 = object_end;
		r70 = d2;
		r76 = speed_x;
		r79 = speed_y;
		r82 = speed_z;
		r84 = speed_z;
		break;
	}
	*p_enemy_count = (*p_enemy_count & 0xFFFF0000u) | enemy_count;
	*p_speed_x = speed_x;
	*p_speed_y = speed_y;
	*p_speed_z = speed_z;
	*p_wave_index = wave_index;
	*p_object_end = object_end;
	*p_last_object = last_object;
	*p_carry = carry;
	*p_extend = extend;
}

/* Spawns a wave of enemies by walking a linked list of pages, filling object slots with enemy data from
   the wave record, and tracking spawn progress. */
void spawn_wave_backward(uint32_t base, uint32_t wave_data, uint32_t *p_count, uint32_t *p_fill_word_first, uint32_t *p_fill_word_second, uint32_t *p_fill_word_third, uint32_t *p_fill_word_fourth, uint32_t *p_object_pointer, uint32_t *p_table_address, uint32_t *p_carry, uint32_t *p_extend)
{
	uint16_t count = (uint16_t)*p_count;
	uint32_t fill_word_first = *p_fill_word_first;
	uint32_t fill_word_second = *p_fill_word_second;
	uint32_t fill_word_third = *p_fill_word_third;
	uint32_t fill_word_fourth = *p_fill_word_fourth;
	uint32_t carry = *p_carry;
	uint32_t extend = *p_extend;
	uint16_t d2 = 0;
	uint32_t d7 = 0, object_pointer = 0, table_address = 0;
	uint32_t stack = 0;
	uint8_t t1 = 0;
	uint16_t t35 = 0;
	uint32_t t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0, t20 = 0, t21 = 0, t22 = 0, t23 = 0, t24 = 0, t25 = 0, t26 = 0, t27 = 0, t28 = 0, t29 = 0, t30 = 0, t31 = 0, t32 = 0, t33 = 0, t34 = 0;

	fill_word_fourth = IN_PAGE(fill_word_fourth, mem_read8(wave_data + 2u));
	fill_word_fourth = LINKED(fill_word_fourth, fill_word_fourth & 0xFu);
	fill_word_fourth = LINKED(fill_word_fourth, (uint16_t)(fill_word_fourth << 3));
	object_pointer = object_slots[(uint16_t)fill_word_fourth / 4u];
	stack = rom_013FB8[(uint16_t)fill_word_fourth / 4u];
	table_address = 0x15128u;
	d2 = DATA8(0x15128u + (int16_t)(int8_t)mem_read8(wave_data + 3u));
	fill_word_fourth = LINKED(fill_word_fourth, d2);
	for (;;)
	{
		if ((mem_read8(object_pointer + 2u) & 1u) != 0u)
		{
			fill_word_fourth = LINKED(fill_word_fourth, d2);
			object_pointer += 0x80u;
			if (object_pointer < stack)
				continue;
			extend = 0u;
			carry = 0u;
			r51 = object_pointer;
			r70 = d2;
			break;
		}
		t1 = fill_word_fourth;
		fill_word_fourth = IN_PAGE(fill_word_fourth, (uint8_t)(t1 - 1u));
		if (t1 != 1u)
		{
			object_pointer += 0x80u;
			if (object_pointer < stack)
				continue;
			extend = 0u;
			carry = 0u;
			r51 = object_pointer;
			r70 = d2;
			break;
		}
		count = (uint16_t)(d2 - 1u);
		fill_word_third = 0u;
		fill_word_second = 0u;
		fill_word_first = 0u;
		do
		{
			fill_word_fourth = fill_word_first;
			t2 = object_pointer + 0x80u - 4u;
			mem_write16(t2 + 2u, fill_word_fourth);
			mem_write16(t2, fill_word_fourth >> 16);
			t3 = t2 - 4u;
			mem_write16(t3 + 2u, fill_word_third);
			mem_write16(t3, fill_word_third >> 16);
			t4 = t3 - 4u;
			mem_write16(t4 + 2u, fill_word_second);
			mem_write16(t4, fill_word_second >> 16);
			t5 = t4 - 4u;
			mem_write16(t5 + 2u, fill_word_first);
			mem_write16(t5, fill_word_first >> 16);
			t6 = t5 - 4u;
			mem_write16(t6 + 2u, fill_word_fourth);
			mem_write16(t6, fill_word_fourth >> 16);
			t7 = t6 - 4u;
			mem_write16(t7 + 2u, fill_word_third);
			mem_write16(t7, fill_word_third >> 16);
			t8 = t7 - 4u;
			mem_write16(t8 + 2u, fill_word_second);
			mem_write16(t8, fill_word_second >> 16);
			t9 = t8 - 4u;
			mem_write16(t9 + 2u, fill_word_first);
			mem_write16(t9, fill_word_first >> 16);
			t10 = t9 - 4u;
			mem_write16(t10 + 2u, fill_word_fourth);
			mem_write16(t10, fill_word_fourth >> 16);
			t11 = t10 - 4u;
			mem_write16(t11 + 2u, fill_word_third);
			mem_write16(t11, fill_word_third >> 16);
			t12 = t11 - 4u;
			mem_write16(t12 + 2u, fill_word_second);
			mem_write16(t12, fill_word_second >> 16);
			t13 = t12 - 4u;
			mem_write16(t13 + 2u, fill_word_first);
			mem_write16(t13, fill_word_first >> 16);
			t14 = t13 - 4u;
			mem_write16(t14 + 2u, fill_word_fourth);
			mem_write16(t14, fill_word_fourth >> 16);
			t15 = t14 - 4u;
			mem_write16(t15 + 2u, fill_word_third);
			mem_write16(t15, fill_word_third >> 16);
			t16 = t15 - 4u;
			mem_write16(t16 + 2u, fill_word_second);
			mem_write16(t16, fill_word_second >> 16);
			t17 = t16 - 4u;
			mem_write16(t17 + 2u, fill_word_first);
			mem_write16(t17, fill_word_first >> 16);
			t18 = t17 - 4u;
			mem_write16(t18 + 2u, fill_word_fourth);
			mem_write16(t18, fill_word_fourth >> 16);
			t19 = t18 - 4u;
			mem_write16(t19 + 2u, fill_word_third);
			mem_write16(t19, fill_word_third >> 16);
			t20 = t19 - 4u;
			mem_write16(t20 + 2u, fill_word_second);
			mem_write16(t20, fill_word_second >> 16);
			t21 = t20 - 4u;
			mem_write16(t21 + 2u, fill_word_first);
			mem_write16(t21, fill_word_first >> 16);
			t22 = t21 - 4u;
			mem_write16(t22 + 2u, fill_word_fourth);
			mem_write16(t22, fill_word_fourth >> 16);
			t23 = t22 - 4u;
			mem_write16(t23 + 2u, fill_word_third);
			mem_write16(t23, fill_word_third >> 16);
			t24 = t23 - 4u;
			mem_write16(t24 + 2u, fill_word_second);
			mem_write16(t24, fill_word_second >> 16);
			t25 = t24 - 4u;
			mem_write16(t25 + 2u, fill_word_first);
			mem_write16(t25, fill_word_first >> 16);
			t26 = t25 - 4u;
			mem_write16(t26 + 2u, fill_word_fourth);
			mem_write16(t26, fill_word_fourth >> 16);
			t27 = t26 - 4u;
			mem_write16(t27 + 2u, fill_word_third);
			mem_write16(t27, fill_word_third >> 16);
			t28 = t27 - 4u;
			mem_write16(t28 + 2u, fill_word_second);
			mem_write16(t28, fill_word_second >> 16);
			t29 = t28 - 4u;
			mem_write16(t29 + 2u, fill_word_first);
			mem_write16(t29, fill_word_first >> 16);
			t30 = t29 - 4u;
			mem_write16(t30 + 2u, fill_word_fourth);
			mem_write16(t30, fill_word_fourth >> 16);
			t31 = t30 - 4u;
			mem_write16(t31 + 2u, fill_word_third);
			mem_write16(t31, fill_word_third >> 16);
			t32 = t31 - 4u;
			mem_write16(t32 + 2u, fill_word_second);
			mem_write16(t32, fill_word_second >> 16);
			t33 = t32 - 4u;
			mem_write16(t33 + 2u, fill_word_first);
			mem_write16(t33, fill_word_first >> 16);
			table_address = t33;
			mem_write8(object_pointer + 2u, 1u);
			mem_write8(object_pointer + 0x20u, mem_read8(wave_data + 3u));
			mem_write16(object_pointer + 0x22u, mem_read16(wave_data + 4u));
			mem_write8(object_pointer + 0x21u, (uint8_t)d2);
			if ((uint8_t)count == 0u)
			{
				d7 = mem_read8(wave_data + 6u);
				d7 = (uint16_t)(int8_t)d7;
				mem_write32(object_pointer + 0x50u, ((d7 << 16) | (d7 >> 16)) + io_read32(base + 0x50u));
				fill_word_fourth = mem_read8(wave_data + 7u);
				fill_word_fourth = (uint16_t)(int8_t)fill_word_fourth;
				fill_word_fourth = ((fill_word_fourth << 16) | (fill_word_fourth >> 16)) + io_read32(base + 0x54u);
				mem_write32(object_pointer + 0x54u, fill_word_fourth);
				table_address = unk_105CA0_ADDRESS;
				fill_word_fourth = IN_PAGE(fill_word_fourth, mem_read8(wave_data + 2u));
				fill_word_fourth = LINKED(fill_word_fourth, fill_word_fourth & 0xF0u);
				fill_word_fourth = (fill_word_fourth & ~0xFFu) | ((uint8_t)fill_word_fourth >> 4);
				mem_write8(object_pointer + 0x2Cu, fill_word_fourth);
				if (unk_105CA0((uint16_t)fill_word_fourth) != 0xFFu)
				{
					t34 = table_address + (uint16_t)fill_word_fourth;
					mem_write8(t34, mem_read8(t34) + 1u);
				}
			}
			t35 = count - 1u;
			count = t35;
			object_pointer -= 0x80u;
		} while (t35 != 0xFFFFu);
		r50 = object_pointer + 0x80u;
		extend = 0u;
		carry = 1u;
		r51 = object_pointer;
		r70 = d2;
		r74 = count;
		r76 = fill_word_first;
		r79 = fill_word_second;
		r82 = fill_word_third;
		r84 = fill_word_third;
		break;
	}
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_fill_word_first = fill_word_first;
	*p_fill_word_second = fill_word_second;
	*p_fill_word_third = fill_word_third;
	*p_fill_word_fourth = fill_word_fourth;
	*p_object_pointer = object_pointer;
	*p_table_address = table_address;
	*p_carry = carry;
	*p_extend = extend;
}

/* Updates a wave entity each frame, ticking its spawn timer, moving it by a difficulty-based velocity,
   and finishing it when it reaches its end. */
void update_wave_entity(uint32_t entity, uint32_t *p_timer_count, uint32_t *p_spawn_ready, uint32_t *p_spawn_index, uint32_t *p_sub_entity_flags)
{
	uint32_t timer_count = *p_timer_count;
	uint32_t sub_entity_flags = *p_sub_entity_flags;
	uint8_t sound_byte = 0;
	uint32_t object = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	io_write8(entity + 0x60u, io_read8(entity + 0x60u) & ~2u);
	if (unk_104317 == 0u || (io_read8(entity + 0x61u) & 0x20u) != 0u || io_read16(entity + 0xAu) == 0xFFFFu || (io_read8(entity + 0x60u) & 0x40u) == 0u)
	{
		if ((io_read8(entity + 0x60u) & 1u) == 0u)
			tick_entity_spawn_timer(entity, &timer_count, p_spawn_ready, p_spawn_index, &sub_entity_flags);
		else if (io_read16(entity + 0xAu) == 0xFFFFu)
		{
			io_write8(entity + 0x60u, io_read8(entity + 0x60u) & ~1u);
			if ((io_read8(entity + 0x60u) & 0x40u) != 0u)
			{
				sound_byte = 0x4Fu;
				queue_or_play_sound(sound_byte, 0u);
			}
		}
		else
		{
			io_write8(entity + 0x60u, io_read8(entity + 0x60u) & ~1u);
			if ((io_read8(entity + 0x61u) & 0x40u) != 0u)
			{
				if (unk_1041A1 >= 4u)
				{
					sub_entity_flags = (sub_entity_flags & ~0xFFFFu) | 0xAu;
					r82 = sub_entity_flags;
					sub_entity_flags = (sub_entity_flags & ~0xFFu) | (r82 & 0xFFu);
					apply_entity_velocity((uint16_t)sub_entity_flags, entity);
					t1 = io_read16(entity + 0xAu);
					io_write16(entity + 0xAu, t1 - sub_entity_flags);
					if (t1 <= (uint16_t)sub_entity_flags)
					{
						io_write8(entity + 0x60u, io_read8(entity + 0x60u) & 0x3Fu);
						io_write8(entity + 2u, io_read8(entity + 2u) | 8u);
						io_write8(entity + 0x31u, 0xFFu);
						tick_entity_spawn_timer(entity, &timer_count, p_spawn_ready, p_spawn_index, &sub_entity_flags);
						push_wave_command(0u, entity);
					}
					else
					{
						io_write8(entity + 0x60u, io_read8(entity + 0x60u) | 2u);
						if ((io_read8(entity + 0x61u) & 0x80u) != 0u)
						{
							sound_byte = 0x52u;
							queue_or_play_sound(sound_byte, 0u);
						}
						object = entity;
						send_sprite_attribute_byte(object);
						if ((io_read8(entity + 0x61u) & 0x10u) == 0u)
						{
							timer_count = reset_entity_animation(entity);
							io_write8(entity + 0x2Fu, 2u);
						}
					}
				}
				else if (unk_1041A1 >= 3u)
				{
					sub_entity_flags = (sub_entity_flags & ~0xFFFFu) | 0xBu;
					r82 = sub_entity_flags;
					sub_entity_flags = (sub_entity_flags & ~0xFFu) | (r82 & 0xFFu);
					apply_entity_velocity((uint16_t)sub_entity_flags, entity);
					t2 = io_read16(entity + 0xAu);
					io_write16(entity + 0xAu, t2 - sub_entity_flags);
					if (t2 <= (uint16_t)sub_entity_flags)
					{
						io_write8(entity + 0x60u, io_read8(entity + 0x60u) & 0x3Fu);
						io_write8(entity + 2u, io_read8(entity + 2u) | 8u);
						io_write8(entity + 0x31u, 0xFFu);
						tick_entity_spawn_timer(entity, &timer_count, p_spawn_ready, p_spawn_index, &sub_entity_flags);
						push_wave_command(0u, entity);
					}
					else
					{
						io_write8(entity + 0x60u, io_read8(entity + 0x60u) | 2u);
						if ((io_read8(entity + 0x61u) & 0x80u) != 0u)
						{
							sound_byte = 0x52u;
							queue_or_play_sound(sound_byte, 0u);
						}
						object = entity;
						send_sprite_attribute_byte(object);
						if ((io_read8(entity + 0x61u) & 0x10u) == 0u)
						{
							timer_count = reset_entity_animation(entity);
							io_write8(entity + 0x2Fu, 2u);
						}
					}
				}
				else if (unk_1041A1 >= 2u)
				{
					sub_entity_flags = (sub_entity_flags & ~0xFFFFu) | 0xCu;
					r82 = sub_entity_flags;
					sub_entity_flags = (sub_entity_flags & ~0xFFu) | (r82 & 0xFFu);
					apply_entity_velocity((uint16_t)sub_entity_flags, entity);
					t3 = io_read16(entity + 0xAu);
					io_write16(entity + 0xAu, t3 - sub_entity_flags);
					if (t3 <= (uint16_t)sub_entity_flags)
					{
						io_write8(entity + 0x60u, io_read8(entity + 0x60u) & 0x3Fu);
						io_write8(entity + 2u, io_read8(entity + 2u) | 8u);
						io_write8(entity + 0x31u, 0xFFu);
						tick_entity_spawn_timer(entity, &timer_count, p_spawn_ready, p_spawn_index, &sub_entity_flags);
						push_wave_command(0u, entity);
					}
					else
					{
						io_write8(entity + 0x60u, io_read8(entity + 0x60u) | 2u);
						if ((io_read8(entity + 0x61u) & 0x80u) != 0u)
						{
							sound_byte = 0x52u;
							queue_or_play_sound(sound_byte, 0u);
						}
						object = entity;
						send_sprite_attribute_byte(object);
						if ((io_read8(entity + 0x61u) & 0x10u) == 0u)
						{
							timer_count = reset_entity_animation(entity);
							io_write8(entity + 0x2Fu, 2u);
						}
					}
				}
				else
				{
					sub_entity_flags = (sub_entity_flags & ~0xFFFFu) | 0x10u;
					r82 = sub_entity_flags;
					sub_entity_flags = (sub_entity_flags & ~0xFFu) | (r82 & 0xFFu);
					apply_entity_velocity((uint16_t)sub_entity_flags, entity);
					t4 = io_read16(entity + 0xAu);
					io_write16(entity + 0xAu, t4 - sub_entity_flags);
					if (t4 <= (uint16_t)sub_entity_flags)
					{
						io_write8(entity + 0x60u, io_read8(entity + 0x60u) & 0x3Fu);
						io_write8(entity + 2u, io_read8(entity + 2u) | 8u);
						io_write8(entity + 0x31u, 0xFFu);
						tick_entity_spawn_timer(entity, &timer_count, p_spawn_ready, p_spawn_index, &sub_entity_flags);
						push_wave_command(0u, entity);
					}
					else
					{
						io_write8(entity + 0x60u, io_read8(entity + 0x60u) | 2u);
						if ((io_read8(entity + 0x61u) & 0x80u) != 0u)
						{
							sound_byte = 0x52u;
							queue_or_play_sound(sound_byte, 0u);
						}
						object = entity;
						send_sprite_attribute_byte(object);
						if ((io_read8(entity + 0x61u) & 0x10u) == 0u)
						{
							timer_count = reset_entity_animation(entity);
							io_write8(entity + 0x2Fu, 2u);
						}
					}
				}
			}
			else
			{
				t5 = io_read16(entity + 0xAu);
				io_write16(entity + 0xAu, t5 - 2u);
				if (t5 <= 2u)
				{
					io_write8(entity + 0x60u, io_read8(entity + 0x60u) & 0x3Fu);
					io_write8(entity + 2u, io_read8(entity + 2u) | 8u);
					io_write8(entity + 0x31u, 0xFFu);
					tick_entity_spawn_timer(entity, &timer_count, p_spawn_ready, p_spawn_index, &sub_entity_flags);
					push_wave_command(0u, entity);
				}
				else
				{
					io_write8(entity + 0x60u, io_read8(entity + 0x60u) | 2u);
					if ((io_read8(entity + 0x61u) & 0x80u) != 0u)
					{
						sound_byte = 0x52u;
						queue_or_play_sound(sound_byte, 0u);
					}
					object = entity;
					send_sprite_attribute_byte(object);
					if ((io_read8(entity + 0x61u) & 0x10u) == 0u)
					{
						timer_count = reset_entity_animation(entity);
						io_write8(entity + 0x2Fu, 2u);
					}
				}
			}
		}
	}
	else
	{
		io_write8(entity + 0x60u, io_read8(entity + 0x60u) & 0x3Eu);
		io_write8(entity + 2u, io_read8(entity + 2u) | 8u);
		io_write8(entity + 0x31u, 0xFFu);
		tick_entity_spawn_timer(entity, &timer_count, p_spawn_ready, p_spawn_index, &sub_entity_flags);
	}
	*p_timer_count = timer_count;
	*p_sub_entity_flags = sub_entity_flags;
}

/* Checks the ground tile beneath the enemy and clears its velocities if the enemy lands on a solid
   surface. */
void check_enemy_ground_collision(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t y_position = 0, y_position_2 = 0;

	y_position = x_position;
	r82 = y_position;
	y_position_2 = (uint16_t)tile_number;
	r74 = tile_number;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, &y_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry && (uint8_t)r76 == 3u)
		io_write16(enemy + 0x78u, 0u);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* While the proximity-check flag is set, checks vertical proximity against four sprite zones, clears the
   flag or enters a special state, and increments a timer byte. */
void check_vertical_proximity_with_timer(uint32_t object, uint32_t *p_vertical_distance, uint32_t *p_extend)
{
	uint32_t vertical_distance = *p_vertical_distance;
	uint32_t extend = *p_extend;
	uint32_t carry = 0;
	uint8_t t1 = 0;

	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		check_vertical_proximity_four_zones(object, &vertical_distance, &carry, &extend);
		if (carry == 0u)
		{
			io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
			io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		}
		else
		{
			io_write8(object + 0x13u, 0x1Bu);
			io_write8(object + 0x16u, 0u);
		}
		t1 = io_read8(object + 0x73u);
		carry = (uint8_t)(t1 + 1u) < t1;
		extend = carry;
		io_write8(object + 0x73u, t1 + 1u);
	}
	*p_vertical_distance = (*p_vertical_distance & 0xFFFF0000u) | (vertical_distance & 0xFFFFu);
	*p_extend = extend;
}

/* Checks vertical proximity against four sprite zones and enters the special state when the object is
   close enough vertically. */
void check_vertical_proximity_entry(uint32_t object, uint32_t *p_vertical_distance, uint32_t *p_extend)
{
	uint32_t vertical_distance = *p_vertical_distance;
	uint32_t extend = *p_extend;
	uint32_t carry = 0;

	if (io_read8(object + 0x13u) != 0x1Bu)
	{
		check_vertical_proximity_four_zones(object, &vertical_distance, &carry, &extend);
		if (carry)
		{
			io_write8(object + 0x13u, 0x1Bu);
			io_write8(object + 0x16u, 0u);
		}
	}
	*p_vertical_distance = (*p_vertical_distance & 0xFFFF0000u) | (vertical_distance & 0xFFFFu);
	*p_extend = extend;
}

/* Checks the object's vertical proximity against four sprite regions in sequence and returns the
   distance and carry flags. */
void check_vertical_proximity_four_zones(uint32_t object, uint32_t *p_vertical_distance, uint32_t *p_carry, uint32_t *p_extend)
{
	uint32_t vertical_distance = *p_vertical_distance;
	uint32_t carry = *p_carry;
	uint32_t extend = *p_extend;
	uint32_t other_object = 0;

	r49 = SPRITE_RAM + 0x1C80u;
	other_object = SPRITE_RAM + 0x1C80u;
	check_object_vertical_proximity(object, other_object, &vertical_distance, &carry, &extend);
	if (carry == 0u)
	{
		r49 = SPRITE_RAM + 0x1F80u;
		other_object = SPRITE_RAM + 0x1F80u;
		check_object_vertical_proximity(object, other_object, &vertical_distance, &carry, &extend);
		if (carry == 0u)
		{
			r49 = SPRITE_RAM + 0x2280u;
			other_object = SPRITE_RAM + 0x2280u;
			check_object_vertical_proximity(object, other_object, &vertical_distance, &carry, &extend);
			if (carry == 0u)
			{
				r49 = SPRITE_RAM + 0x2580u;
				other_object = SPRITE_RAM + 0x2580u;
				check_object_vertical_proximity(object, other_object, &vertical_distance, &carry, &extend);
			}
		}
	}
	*p_vertical_distance = (*p_vertical_distance & 0xFFFF0000u) | (vertical_distance & 0xFFFFu);
	*p_carry = carry;
	*p_extend = extend;
}

/* Computes the vertical distance between two objects and stores the distance and carry flags. */
void check_object_vertical_proximity(uint32_t object, uint32_t other_object, uint32_t *p_vertical_distance, uint32_t *p_carry, uint32_t *p_extend)
{
	uint16_t vertical_distance = (uint16_t)*p_vertical_distance;
	uint32_t carry = *p_carry;
	uint32_t extend = *p_extend;
	uint32_t zero = 0, negative = 0, overflow = 0;
	uint16_t t1 = 0;

	extend = (((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu) >> 4;
	carry = 0u;
	if (io_read8(other_object + 2u) != 0u)
	{
		vertical_distance = (uint16_t)(io_read16(object + 0x50u) - io_read16(other_object + 0x50u));
		carry = (uint16_t)(vertical_distance + 0x18u) < vertical_distance;
		extend = carry;
		vertical_distance += 0x18u;
		r82 = vertical_distance;
		carry = vertical_distance < 0x30u;
		if (vertical_distance < 0x30u)
		{
			vertical_distance = io_read16(object + 0x54u);
			t1 = io_read16(other_object + 0x54u);
			carry = vertical_distance < t1;
			extend = carry;
			vertical_distance -= t1;
			r82 = vertical_distance;
			carry = vertical_distance < 0x60u;
		}
	}
	*p_vertical_distance = (*p_vertical_distance & 0xFFFF0000u) | vertical_distance;
	*p_carry = carry;
	*p_extend = extend;
}

/* Checks the object's horizontal proximity against four sprite regions in sequence and returns the
   distance and carry flags. */
void check_horizontal_proximity_four_zones(uint32_t object, uint32_t *p_horizontal_distance, uint32_t *p_carry)
{
	uint32_t horizontal_distance = *p_horizontal_distance;
	uint32_t carry = *p_carry;
	uint32_t other_object = 0;

	carry = 0u;
	if (io_read16(object + 0xF4u) != 0u)
	{
		r49 = SPRITE_RAM + 0x1C80u;
		other_object = SPRITE_RAM + 0x1C80u;
		check_object_horizontal_proximity(object, other_object, &horizontal_distance, &carry);
		if (carry == 0u)
		{
			r49 = SPRITE_RAM + 0x1F80u;
			other_object = SPRITE_RAM + 0x1F80u;
			check_object_horizontal_proximity(object, other_object, &horizontal_distance, &carry);
			if (carry == 0u)
			{
				r49 = SPRITE_RAM + 0x2280u;
				other_object = SPRITE_RAM + 0x2280u;
				check_object_horizontal_proximity(object, other_object, &horizontal_distance, &carry);
				if (carry == 0u)
				{
					r49 = SPRITE_RAM + 0x2580u;
					other_object = SPRITE_RAM + 0x2580u;
					check_object_horizontal_proximity(object, other_object, &horizontal_distance, &carry);
				}
			}
		}
	}
	*p_horizontal_distance = (*p_horizontal_distance & 0xFFFF0000u) | (horizontal_distance & 0xFFFFu);
	*p_carry = carry;
}

/* Computes the horizontal distance between two nearby objects and sets the object's byte at offset 0x2B. */
void check_object_horizontal_proximity(uint32_t object, uint32_t other_object, uint32_t *p_horizontal_distance, uint32_t *p_carry)
{
	uint16_t horizontal_distance = (uint16_t)*p_horizontal_distance;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint8_t d7_2 = 0;
	uint16_t d7 = 0;

	carry = 0u;
	if (io_read8(other_object + 2u) != 0u && (io_read8(other_object + 0x60u) & 0x80u) != 0u)
	{
		horizontal_distance = (uint16_t)(io_read16(object + 0x50u) - io_read16(other_object + 0x50u) + 0x24u);
		r82 = horizontal_distance;
		carry = horizontal_distance < 0x48u;
		if (horizontal_distance < 0x48u)
		{
			d7 = (uint16_t)(io_read16(object + 0x54u) - io_read16(other_object + 0x54u) + 0x18u);
			carry = d7 < 0x30u;
			if (d7 < 0x30u)
			{
				d7_2 = 0u;
				if (horizontal_distance >= 0x24u)
					d7_2++;
				carry = 0u;
				io_write8(object + 0x2Bu, d7_2);
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			}
		}
	}
	*p_horizontal_distance = (*p_horizontal_distance & 0xFFFF0000u) | horizontal_distance;
	*p_carry = carry;
}

/* Finds a free sprite slot for the object, using a global flag or the object's field to decide whether
   to pick one directly or scan the four slots. */
void find_free_sprite_slot(uint32_t object, uint32_t *p_slot_index, uint32_t *p_slot_offset, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;

	if ((unk_104302 & 0x80u) != 0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	else
	{
		carry = 0u;
		if (io_read16(object + 0xF4u) == 0u)
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		else
			select_next_sprite_slot(p_slot_index, p_slot_offset, &carry);
	}
	*p_carry = carry;
}

/* Checks four sprite slots for a free one and picks the first available, returning its index and offset. */
void select_next_sprite_slot(uint32_t *p_slot_index, uint32_t *p_slot_offset, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint8_t flag_value = 0;
	uint32_t other_object = 0, slot_index = 0, slot_offset = 0;

	slot_index = 0u;
	r82 = 0u;
	r84 = 0u;
	flag_value = 1u;
	other_object = SPRITE_RAM + 0x1C80u;
	set_object_proximity_flag(flag_value, other_object);
	flag_value = 2u;
	other_object = SPRITE_RAM + 0x1F80u;
	set_object_proximity_flag(flag_value, other_object);
	flag_value = 4u;
	other_object = SPRITE_RAM + 0x2280u;
	set_object_proximity_flag(flag_value, other_object);
	slot_offset = 8u;
	r49 = SPRITE_RAM + 0x2580u;
	other_object = SPRITE_RAM + 0x2580u;
	set_object_proximity_flag((uint8_t)slot_offset, other_object);
	slot_offset = generate_random_seed(slot_offset);
	slot_offset = LINKED(slot_offset, (uint16_t)slot_offset >> 5);
	slot_offset = LINKED(slot_offset, slot_offset & 3u);
	if ((r82 & 0xFFu & shl32(1u, (int)((uint8_t)slot_offset))) != 0u)
	{
		carry = (uint16_t)slot_offset >> 14;
		slot_offset = LINKED(slot_offset, (uint16_t)(slot_offset << 2));
		r49 = ram_addresses_01e910[(uint16_t)slot_offset / 4u];
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	}
	else
	{
		slot_offset = 0u;
		carry = r82 & 1u;
		slot_index = (uint8_t)r82 >> 1;
		r82 = slot_index;
		if (carry)
		{
			carry = (uint16_t)slot_offset >> 14;
			slot_offset = LINKED(slot_offset, (uint16_t)(slot_offset << 2));
			r49 = ram_addresses_01e910[(uint16_t)slot_offset / 4u];
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		}
		else
		{
			slot_offset = (uint8_t)(slot_offset + 1u);
			carry = slot_index & 1u;
			slot_index = slot_index >> 1;
			r82 = slot_index;
			if (carry)
			{
				carry = (uint16_t)slot_offset >> 14;
				slot_offset = LINKED(slot_offset, (uint16_t)(slot_offset << 2));
				r49 = ram_addresses_01e910[(uint16_t)slot_offset / 4u];
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			}
			else
			{
				slot_offset = (uint8_t)(slot_offset + 1u);
				carry = slot_index & 1u;
				slot_index = slot_index >> 1;
				r82 = slot_index;
				if (carry)
				{
					carry = (uint16_t)slot_offset >> 14;
					slot_offset = LINKED(slot_offset, (uint16_t)(slot_offset << 2));
					r49 = ram_addresses_01e910[(uint16_t)slot_offset / 4u];
					carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				}
				else
				{
					slot_offset = (uint8_t)(slot_offset + 1u);
					carry = slot_index & 1u;
					r82 = slot_index >> 1;
					if (carry)
					{
						carry = (uint16_t)slot_offset >> 14;
						slot_offset = LINKED(slot_offset, (uint16_t)(slot_offset << 2));
						r49 = ram_addresses_01e910[(uint16_t)slot_offset / 4u];
						carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
					}
				}
			}
		}
	}
	*p_slot_index = slot_index;
	*p_slot_offset = slot_offset;
	*p_carry = carry;
}

/* Sets a flag on another object when it is active and within proximity. */
void set_object_proximity_flag(uint8_t flag_value, uint32_t other_object)
{
	if (io_read8(other_object + 2u) != 0u && (io_read8(other_object + 0x60u) & 0x80u) != 0u)
		r82 = (uint8_t)(r82 | flag_value);
}

/* Generates a random seed, masks it, and writes the result as the object's sprite attribute byte. */
uint32_t randomize_sprite_attribute(uint32_t seed, uint32_t object)
{
	seed = generate_random_seed(seed);
	seed = seed & ~0xCFu;
	seed = (seed & ~0xFFu) | (uint8_t)(seed + 0x10u);
	io_write8(object + 0x72u, seed);
	return seed;
}

/* Checks whether the screen scroll position is within the valid range for gameplay. */
uint32_t check_screen_scroll_position(void)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;

	if (unk_10430B != 0u || unk_104300 != 0u)
	{
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
		return carry;
	}
	carry = unk_106032 < 0x600u;
	return carry;
}

/* Selects a wave table based on the player's state and layer, then initialises the next batch of enemies
   with their speeds and wave data. */
void initialise_wave_batch_for_player(uint32_t player, uint32_t *p_entity_result, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_extend)
{
	uint32_t y_position = *p_y_position;
	uint32_t extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;

	table_address = 0x1E9AEu;
	if (io_read8(player + 0x42u) != 2u)
	{
		table_address = 0x1E9B6u;
		if (io_read8(player + 0x42u) != 3u)
		{
			table_address = 0x1E9BEu;
			if (unk_104300 != 2u)
			{
				table_address = 0x1E9A6u;
				if ((io_read8(player + 3u) & 0x20u) != 0u)
					table_address = child_script_01e99e_ADDRESS;
			}
		}
	}
	initialise_wave_batch(player, table_address, &ignored, &y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_extend, &extend);
	*p_entity_result = r64 & 0xFFu;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Decrements the rider's box timer, then runs the box handler with its table and code table for
   collision and movement. */
void rider_run_box_handler(uint32_t rider, uint32_t *p_speed, uint32_t *p_direction, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint32_t direction = *p_direction;
	uint32_t position_data = 0;

	if (io_read16(rider + 0xF4u) != 0u)
		io_write16(rider + 0xF4u, io_read16(rider + 0xF4u) - 1u);
	position_data = box_01e9f2_ADDRESS;
	*p_target_slot_out = code_table_01e9fa_ADDRESS;
	run_rider_state_dispatch(rider, position_data, p_speed, &direction, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
	*p_direction = (*p_direction & 0xFFFF0000u) | (direction & 0xFFFFu);
}

/* Reads the rider's position fields, then dispatches the matching collision or state handler from a
   lookup table indexed by the rider's state byte. */
void run_rider_state_dispatch(uint32_t rider, uint32_t position_data, uint32_t *p_x_position, uint32_t *p_tile_data, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_handler_table)
{
	uint32_t x_position = *p_x_position;
	uint32_t tile_data = *p_tile_data;
	uint16_t d2 = 0;
	uint32_t jump_target = 0;

	x_position = (x_position & ~0xFFFFu) | mem_read16(position_data);
	r65 = x_position;
	position_data += 2u;
	r67 = mem_read16(position_data);
	position_data += 2u;
	d2 = mem_read16(position_data);
	r70 = d2;
	tile_data = (tile_data & ~0xFFFFu) | mem_read16(position_data + 2u);
	r74 = tile_data;
	if (io_read8(rider + 0x2Bu) != 0u)
		r70 = (uint16_t)(0u - d2);
	jump_target = mem_read32(*p_handler_table + (uint16_t)((uint32_t)io_read8(rider + 0x2Au) << 2));
	switch (jump_target)
	{
	case update_rider_map_collisions_ADDRESS:
		update_rider_map_collisions((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case resolve_player_rider_collisions_ADDRESS:
		resolve_player_rider_collisions((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case handle_rider_downward_shooting_ADDRESS:
		handle_rider_downward_shooting((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case handle_rider_upward_shooting_ADDRESS:
		handle_rider_upward_shooting((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_collision_bounce_check_ADDRESS:
		rider_collision_bounce_check((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_collision_direction_check_ADDRESS:
		rider_collision_direction_check((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_collision_knockback_check_ADDRESS:
		rider_collision_knockback_check((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_platform_jump_collision_check_ADDRESS:
		rider_platform_jump_collision_check((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case process_rider_physics_ADDRESS:
		process_rider_physics(rider, &x_position, &tile_data, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case empty_placeholder_one_ADDRESS:
		empty_placeholder_one();
		break;
	case empty_placeholder_two_ADDRESS:
		empty_placeholder_two();
		break;
	case dispatch_rider_direction_action_ADDRESS:
		dispatch_rider_direction_action((uint8_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case dispatch_rider_collision_action_ADDRESS:
		dispatch_rider_collision_action((uint8_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case dispatch_rider_step_action_ADDRESS:
		dispatch_rider_step_action((uint8_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_step_normal_ADDRESS:
		rider_step_normal((uint8_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_step_knockback_check_ADDRESS:
		rider_step_knockback_check((uint8_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_step_recovery_ADDRESS:
		rider_step_recovery((uint8_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case dispatch_rider_post_step_action_ADDRESS:
		dispatch_rider_post_step_action((uint8_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case resolve_rider_map_sprite_hit_ADDRESS:
		resolve_rider_map_sprite_hit((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case resolve_rider_collision_state_ADDRESS:
		resolve_rider_collision_state(tile_data, rider, &x_position, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case update_rider_mounted_state_ADDRESS:
		update_rider_mounted_state(tile_data, rider, &x_position, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case update_rider_platform_state_ADDRESS:
		update_rider_platform_state(tile_data, rider, &x_position, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case check_rider_map_and_shoot_ADDRESS:
		check_rider_map_and_shoot(tile_data, rider, &x_position, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_step_jump_and_landing_ADDRESS:
		rider_step_jump_and_landing((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_dispatch_collision_substates_ADDRESS:
		rider_dispatch_collision_substates((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case enemy_state_collision_dispatch_ADDRESS:
		enemy_state_collision_dispatch((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_movement_and_bounce_ADDRESS:
		rider_movement_and_bounce((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_collision_dispatch_ADDRESS:
		rider_collision_dispatch((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_dispatch_platform_states_ADDRESS:
		rider_dispatch_platform_states((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_dispatch_jump_states_ADDRESS:
		rider_dispatch_jump_states((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_check_vertical_proximity_walk_ADDRESS:
		rider_check_vertical_proximity_walk((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_check_vertical_proximity_fall_ADDRESS:
		rider_check_vertical_proximity_fall((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_dispatch_platform_fall_ADDRESS:
		rider_dispatch_platform_fall((uint8_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_update_state_transitions_ADDRESS:
		rider_update_state_transitions((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_dispatch_state_with_animations_ADDRESS:
		rider_dispatch_state_with_animations(rider, &x_position, &tile_data, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case dispatch_rider_collision_check_ADDRESS:
		dispatch_rider_collision_check((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case handle_rider_mounted_physics_ADDRESS:
		handle_rider_mounted_physics((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case dispatch_rider_main_state_ADDRESS:
		dispatch_rider_main_state(rider, &x_position, &tile_data, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case dispatch_rider_hit_type_a_ADDRESS:
		dispatch_rider_hit_type_a((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case dispatch_rider_hit_type_b_ADDRESS:
		dispatch_rider_hit_type_b((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case dispatch_rider_shot_hit_types_ADDRESS:
		dispatch_rider_shot_hit_types((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case handle_rider_platform_landing_ADDRESS:
		handle_rider_platform_landing((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case resolve_rider_sprite_collisions_ADDRESS:
		resolve_rider_sprite_collisions(tile_data, rider, &x_position, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case update_rider_surface_state_ADDRESS:
		update_rider_surface_state(tile_data, rider, &x_position, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_check_platform_landing_ADDRESS:
		rider_check_platform_landing(tile_data, rider, &x_position, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case resolve_rider_platform_collision_ADDRESS:
		resolve_rider_platform_collision(tile_data, rider, &x_position, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case resolve_state_landing_ADDRESS:
		resolve_state_landing((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_ground_surface_check_ADDRESS:
		rider_ground_surface_check((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_map_bounce_check_ADDRESS:
		rider_map_bounce_check((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_map_stop_or_launch_ADDRESS:
		rider_map_stop_or_launch((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_collision_state_dispatch_ADDRESS:
		rider_collision_state_dispatch((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case dispatch_rider_state_update_ADDRESS:
		dispatch_rider_state_update((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_movement_state_dispatch_ADDRESS:
		rider_movement_state_dispatch((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case check_rider_mounted_hit_ADDRESS:
		check_rider_mounted_hit((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_dismount_on_platform_ADDRESS:
		rider_dismount_on_platform((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_map_animations_update_ADDRESS:
		rider_map_animations_update((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_landing_animations_ADDRESS:
		rider_landing_animations((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_dismount_handler_ADDRESS:
		rider_dismount_handler((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_landing_collision_check_ADDRESS:
		rider_landing_collision_check((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_state_twenty_update_ADDRESS:
		rider_state_twenty_update(rider, &x_position, &tile_data, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_walk_direction_check_ADDRESS:
		rider_walk_direction_check((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_walk_landing_direction_ADDRESS:
		rider_walk_landing_direction((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_multi_state_dispatch_ADDRESS:
		rider_multi_state_dispatch((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case dispatch_rider_collision_state_ADDRESS:
		dispatch_rider_collision_state((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case dispatch_rider_landing_state_ADDRESS:
		dispatch_rider_landing_state((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_map_anim_sprite_collision_ADDRESS:
		rider_map_anim_sprite_collision((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case check_rider_mounted_platform_ADDRESS:
		check_rider_mounted_platform((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case check_rider_platform_collision_alt_ADDRESS:
		check_rider_platform_collision_alt((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case resolve_rider_hit_dispatch_ADDRESS:
		resolve_rider_hit_dispatch((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_map_movement_response_ADDRESS:
		rider_map_movement_response((uint16_t)x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	}
	*p_x_position = x_position;
	*p_tile_data = (*p_tile_data & 0xFFFF0000u) | (tile_data & 0xFFFFu);
}

/* Handles a rider's platform landing by checking map and sprite collisions, applying position offsets,
   and transitioning the rider to the appropriate state based on what it hits. */
void handle_rider_platform_landing(uint16_t x_position, uint32_t y_position, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_y, uint32_t *p_target_object)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t updated_y = *p_updated_y;
	uint32_t carry = 0, extend = 0;
	uint16_t recheck_y = 0, x_position_2 = 0, y_position_2 = 0;
	uint32_t d7 = 0, left_caller = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position_2 = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_animations(x_position, y_position_2, y_position, rider, &collision_tile, p_y_distance, &updated_y, &d7, p_target_object);
		if (io_read8(rider + 0x73u) != 0u)
		{
			updated_y = (uint16_t)r70;
			r82 = updated_y;
			y_position_3 = (uint16_t)((y_position & ~0xFF00u) | (r74 & 0xFF00u));
			check_sprite_collision(y_position, rider, 0u, &collision_tile, p_y_distance, &updated_y, &y_position_3, p_target_object, &carry, &extend);
			r76 = collision_tile;
			if (carry || (uint8_t)r76 == 1u || (uint8_t)r76 == 2u)
			{
				if ((uint8_t)r76 == 6u || (uint8_t)r76 == 3u)
				{
					io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
					x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
					recheck_y = (uint16_t)(r67 & 0xFFFFu);
					x_position_2 = (uint16_t)(r70 & 0xFFFFu);
					y_position = (y_position & ~0xFF00u) | (r74 & 0xFF00u);
					check_enemy_platform_landing(x_position, recheck_y, x_position_2, y_position, rider, &collision_tile, p_y_distance, &updated_y, p_target_object);
				}
				else
				{
					updated_y = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
					r82 = updated_y;
					y_position_3 = (uint16_t)r67;
					check_sprite_collision(y_position, rider, 0u, &collision_tile, p_y_distance, &updated_y, &y_position_3, p_target_object, &carry, &extend);
					r76 = collision_tile;
					if (carry == 0u)
						reset_object_state_to_seven(rider);
					else
					{
						collision_tile = (collision_tile & ~0xFFu) | (r76 & 0xFFu);
						apply_offset_to_position((uint8_t)collision_tile, rider, *p_target_object);
						io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
						check_horizontal_proximity_four_zones(rider, &updated_y, &carry);
						if (carry)
							check_ledge_and_set_state((uint8_t)x_position, y_position, rider, &collision_tile, p_y_distance, &updated_y, p_target_object);
						else
						{
							switch ((uint32_t)(int8_t)r76)
							{
							case 5:
								reset_object_state_to_seven(rider);
								break;
							case 3:
								x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
								recheck_y = (uint16_t)(r67 & 0xFFFFu);
								x_position_2 = (uint16_t)(r70 & 0xFFFFu);
								y_position = (y_position & ~0xFF00u) | (r74 & 0xFF00u);
								check_enemy_platform_landing(x_position, recheck_y, x_position_2, y_position, rider, &collision_tile, p_y_distance, &updated_y, p_target_object);
								break;
							case 1:
								set_player_state_from_flag_high(rider);
								break;
							case 2:
								set_player_state_from_flag_low(rider);
								break;
							case 4:
								reset_player_state_for_platform(rider);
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
								reset_sprite_state_and_velocities(rider);
								break;
							case 8:
								set_player_state_38(rider);
								break;
							case 10:
								set_player_state_11(rider, *p_target_object);
								break;
							}
						}
					}
				}
			}
			else
				set_player_state_six(rider);
		}
		else
		{
			d7 = randomize_sprite_attribute(d7, rider);
			io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
			io_write8(rider + 0x13u, 2u);
			io_write8(rider + 0x16u, 0u);
			d7 = generate_random_seed(d7);
			io_write8(rider + 0x72u, ((uint8_t)d7 >> 4) + 8u);
		}
	}
	*p_collision_tile = collision_tile;
	*p_updated_y = (*p_updated_y & 0xFFFF0000u) | (updated_y & 0xFFFFu);
}

/* Checks for a ledge ahead and toggles the object's secondary state and sets state five if clear, or
   state twenty-four if a ledge is found. */
void check_ledge_and_set_state(uint8_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint32_t x_position_result = *p_x_position_result;
	uint32_t carry = 0;

	check_ledge_ahead(x_position, tile_number, object, p_collision_tile, p_y_distance, &x_position_result, p_target_slot, &carry);
	if (carry == 0u)
	{
		io_write8(object + 0x2Bu, io_read8(object + 0x2Bu) ^ 1u);
		io_write8(object + 0x2Au, 5u);
		clear_player_state_and_velocities(object);
	}
	else
	{
		io_write8(object + 0x2Au, 0x18u);
		clear_player_state_and_velocities(object);
	}
	*p_x_position_result = (*p_x_position_result & 0xFFFF0000u) | (x_position_result & 0xFFFFu);
}

/* Sets the object's state byte to seven and clears its state counter and all velocities. */
void reset_object_state_to_seven(uint32_t object)
{
	io_write8(object + 0x2Au, 7u);
	clear_player_state_and_velocities(object);
}

/* Sets the player's state byte to 6 and resets the state counter and velocities. */
void set_player_state_six(uint32_t player)
{
	io_write8(player + 0x2Au, 6u);
	clear_player_state_and_velocities(player);
}

/* Checks whether the enemy lands on a platform or wall, and transitions the enemy to the appropriate
   state based on what it hits. */
void check_enemy_platform_landing(uint16_t recheck_x, uint16_t recheck_y, uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_hit_y, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t hit_y = 0, y_position = 0;

	hit_y = x_position;
	r82 = hit_y;
	y_position = (uint16_t)(tile_number + 0x48u);
	r74 = tile_number;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, &hit_y, &y_position, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u || ((uint8_t)r76 != 6u && (uint8_t)r76 != 3u))
	{
		io_write8(enemy + 0x2Au, 5u);
		clear_player_state_and_velocities(enemy);
	}
	else
	{
		hit_y = (uint16_t)recheck_x;
		r82 = hit_y;
		y_position = recheck_y;
		r74 = tile_number;
		check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, &hit_y, &y_position, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u || (uint8_t)r76 == 5u)
			reset_object_state_to_seven(enemy);
		else
		{
			io_write8(enemy + 0x2Bu, io_read8(enemy + 0x2Bu) ^ 1u);
			reset_sprite_state_and_velocities(enemy);
		}
	}
	*p_hit_y = (*p_hit_y & 0xFFFF0000u) | (hit_y & 0xFFFFu);
}

/* Sets the player's state byte to 5 and resets the state counter and velocities. */
void set_player_state_five(uint32_t player)
{
	io_write8(player + 0x2Au, 5u);
	clear_player_state_and_velocities(player);
}

/* Sets the player's state to 4 when the flag byte is non-zero, otherwise to 3, then resets the state
   counter and velocities. */
void set_player_state_from_flag_high(uint32_t player)
{
	if (io_read8(player + 0x2Bu) != 0u)
	{
		io_write8(player + 0x2Au, 4u);
		clear_player_state_and_velocities(player);
		return;
	}
	io_write8(player + 0x2Au, 3u);
	clear_player_state_and_velocities(player);
}

/* Sets the player's state to 3 when the flag byte is non-zero, otherwise to 4, then resets the state
   counter and velocities. */
void set_player_state_from_flag_low(uint32_t player)
{
	if (io_read8(player + 0x2Bu) != 0u)
	{
		io_write8(player + 0x2Au, 3u);
		clear_player_state_and_velocities(player);
		return;
	}
	io_write8(player + 0x2Au, 4u);
	clear_player_state_and_velocities(player);
}

/* Sets the player's state byte to 2 and resets the state counter and velocities. */
void reset_player_state_for_platform(uint32_t player)
{
	io_write8(player + 0x2Au, 2u);
	clear_player_state_and_velocities(player);
}

/* An empty handler that does nothing. */
void skip_rider_collision_step(void)
{
}

/* Sets the player's state byte to 1 and resets the state counter and velocities. */
void reset_sprite_state_and_velocities(uint32_t player)
{
	io_write8(player + 0x2Au, 1u);
	clear_player_state_and_velocities(player);
}

/* Sets the player's state to 38 and clears its state counter and velocities. */
void set_player_state_38(uint32_t player)
{
	io_write8(player + 0x2Au, 0x26u);
	clear_player_state_and_velocities(player);
}

/* Copies fields from a source object into the player, sets the player's state to 11, and clears its
   state counter and velocities. */
void set_player_state_11(uint32_t player, uint32_t source)
{
	io_write32(player + 0xC0u, source);
	io_write16(player + 0x52u, io_read16(source + 0x52u));
	io_write16(player + 0x56u, io_read16(source + 0x56u));
	io_write8(player + 0x2Au, 0xBu);
	clear_player_state_and_velocities(player);
}

/* Checks for a ledge or obstacle ahead of the object based on its facing state and flips direction if
   needed. */
void check_ledge_ahead(uint8_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot, uint32_t *p_carry)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_position = *p_y_position;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint16_t d0 = 0, d1 = 0;
	uint32_t d7 = 0, y_position_2 = 0;

	if ((uint8_t)r76 == 1u)
	{
		y_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		d7 = (uint16_t)r67;
		d0 = 0x18u;
		r65 = 0x18u;
		d1 = 0x18u;
		r67 = 0x18u;
		if (io_read8(object + 0x2Bu) != 0u)
		{
			d0 = (uint16_t)(0u - d0);
			r65 = d0;
			d1 = (uint16_t)(0u - d1);
			r67 = d1;
		}
		y_position = (uint16_t)(y_position + d0);
		r82 = y_position;
		d7 = (uint16_t)(d7 + d1);
		check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &y_position, &d7, p_target_slot, &carry, &extend);
		r76 = collision_tile;
		if (carry)
		{
			carry = (uint8_t)r76 == 0u;
			if ((uint8_t)r76 == 1u)
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			else
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
		}
	}
	else if ((uint8_t)r76 == 2u)
	{
		y_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		d7 = (uint16_t)r67;
		d0 = 0x18u;
		r65 = 0x18u;
		d1 = 0xFFE8u;
		r67 = 0xFFE8u;
		if (io_read8(object + 0x2Bu) != 0u)
		{
			d0 = (uint16_t)(0u - d0);
			r65 = d0;
			d1 = (uint16_t)(0u - d1);
			r67 = d1;
		}
		y_position = (uint16_t)(y_position + d0);
		r82 = y_position;
		d7 = (uint16_t)(d7 + d1);
		check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &y_position, &d7, p_target_slot, &carry, &extend);
		r76 = collision_tile;
		if (carry)
		{
			carry = (uint8_t)r76 < 2u;
			if ((uint8_t)r76 != 2u)
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
			else
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		}
	}
	else if ((uint8_t)r76 == 4u || (uint8_t)r76 != 6u)
	{
		y_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position_2 = (uint16_t)r67;
		d0 = 0x18u;
		r65 = 0x18u;
		if (io_read8(object + 0x2Bu) != 0u)
		{
			d0 = (uint16_t)(0u - d0);
			r65 = d0;
		}
		y_position = (uint16_t)(y_position + d0);
		r82 = y_position;
		check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &y_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = collision_tile;
		if (carry)
		{
			carry = (uint8_t)r76 < 0u;
			if ((uint8_t)r76 == 0u)
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			else
			{
				carry = (uint8_t)r76 < 8u;
				if ((uint8_t)r76 >= 8u)
					carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				else
				{
					carry = (uint8_t)r76 < 4u;
					if ((uint8_t)r76 != 4u)
						carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
					else
						carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				}
			}
		}
	}
	else
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	*p_collision_tile = collision_tile;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
	*p_carry = carry;
}

/* Resolves the object's sprite and map collisions each frame, adjusting its state and position through
   platform landings, ledges, and state transitions. */
void resolve_rider_sprite_collisions(uint32_t tile_number, uint32_t object, uint32_t *p_updated_x_position, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0, recheck_y = 0, x_position = 0, y_position = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, left_caller = 0, y_position_2 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	*p_updated_x_position = (*p_updated_x_position & ~0xFF00u) | (r65 & 0xFF00u);
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations((uint16_t)*p_updated_x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_y_position, &ignored, &ignored_2);
	if (io_read8(object + 0x73u) == 0u)
	{
		if ((unk_104302 & 0x80u) != 0u)
			io_write8(object + 0x2Bu, 1u);
		else if (io_read16(object + 0xF4u) != 0u)
		{
			if ((int16_t)io_read16(object + 0x50u) < 0 || io_read16(object + 0x50u) < 0x61u)
				io_write8(object + 0x2Bu, 1u);
			else if (io_read16(object + 0x50u) < 0x70u)
				io_write8(object + 0x72u, 1u);
			else if (io_read16(object + 0x50u) >= 0x190u)
			{
				if (io_read16(object + 0x50u) >= 0x1C0u)
					io_write8(object + 0x2Bu, 0u);
				else
					io_write8(object + 0x72u, 1u);
			}
		}
		*p_updated_y_position = (*p_updated_y_position & ~0xFFFFu) | (uint16_t)((*p_updated_x_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_updated_y_position;
		y_position_2 = (uint16_t)r67;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_y_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u || (uint8_t)r76 == 5u)
		{
			reset_object_state_to_seven(object);
			return;
		}
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		if (io_read8(object + 0x13u) != 3u)
		{
			io_write8(object + 0x13u, 3u);
			io_write8(object + 0x16u, 0u);
		}
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | io_read8(object + 0x26u);
		if (io_read8(object + 0x2Bu) != 0u)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		a4 = object;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | io_read16(a4 + 0x76u);
		r79 = *p_y_distance;
		*p_updated_y_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, a4);
		return;
	}
	*p_updated_y_position = (*p_updated_y_position & ~0xFFFFu) | (uint16_t)r70;
	r82 = *p_updated_y_position;
	y_position_2 = (uint16_t)((tile_number & ~0xFF00u) | (r74 & 0xFF00u));
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_y_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u && (uint8_t)r76 != 1u && (uint8_t)r76 != 2u)
	{
		set_player_state_six(object);
		return;
	}
	if ((uint8_t)r76 == 6u || (uint8_t)r76 == 3u)
	{
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		*p_updated_x_position = (*p_updated_x_position & ~0xFF00u) | (r65 & 0xFF00u);
		recheck_y = (uint16_t)(r67 & 0xFFFFu);
		x_position = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		check_enemy_platform_landing((uint16_t)*p_updated_x_position, recheck_y, x_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_y_position, p_target_slot);
		return;
	}
	*p_updated_y_position = (*p_updated_y_position & ~0xFFFFu) | (uint16_t)((*p_updated_x_position & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = *p_updated_y_position;
	y_position_2 = (uint16_t)r67;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_y_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		reset_object_state_to_seven(object);
		return;
	}
	*p_collision_tile = (*p_collision_tile & ~0xFFu) | (r76 & 0xFFu);
	apply_offset_to_position((uint8_t)*p_collision_tile, object, *p_target_slot);
	io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
	check_horizontal_proximity_four_zones(object, p_updated_y_position, &carry);
	if (carry)
	{
		check_ledge_and_set_state((uint8_t)*p_updated_x_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_y_position, p_target_slot);
		return;
	}
	d7 = (uint16_t)(int8_t)r76;
	carry = (d7 >> 14) & 1u;
	d7 = (uint16_t)((uint32_t)d7 << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 20:
		set_player_state_six(object);
		return;
	case 12:
		set_player_state_five(object);
		return;
	case 4:
		set_player_state_from_flag_high(object);
		return;
	case 8:
		set_player_state_from_flag_low(object);
		return;
	case 16:
		reset_player_state_for_platform(object);
		return;
	case 24:
		skip_rider_collision_step();
		return;
	case 28:
	case 32:
	case 36:
	case 52:
	case 56:
	case 60:
		reset_sprite_state_and_velocities(object);
		return;
	case 40:
		set_player_state_11(object, *p_target_slot);
		return;
	case 0:
	case 44:
	case 48:
		check_enemy_layer_and_face(d7, object, carry, p_updated_x_position, p_updated_y_position);
		return;
	}
}

/* Finds a sprite slot, randomizes the enemy's attribute, and decides whether the enemy should face
   toward the player or go offscreen based on layer comparison. */
void check_enemy_layer_and_face(uint32_t slot_offset, uint32_t enemy, uint32_t carry, uint32_t *p_facing, uint32_t *p_sprite_attribute)
{
	uint32_t target_object = 0;
	uint8_t t1 = 0;

	find_free_sprite_slot(enemy, p_sprite_attribute, &slot_offset, &carry);
	if (carry == 0u)
	{
		return;
	}
	if (io_read8(enemy + 0x72u) != 0u)
	{
		t1 = io_read8(enemy + 0x72u);
		io_write8(enemy + 0x72u, t1 - 1u);
		if (t1 != 1u)
		{
			return;
		}
	}
	randomize_sprite_attribute(slot_offset, enemy);
	*p_sprite_attribute = (*p_sprite_attribute & ~0xFFu) | io_read8(r49 + 3u);
	*p_sprite_attribute = (*p_sprite_attribute & ~0xFFu) | ((uint8_t)*p_sprite_attribute >> 4);
	r82 = *p_sprite_attribute & 3u;
	target_object = r49;
	update_object_facing(enemy, target_object, p_facing, p_sprite_attribute);
}

/* Decides whether the object should face left or right toward a target, using the target's distance and
   a timer, and stores the facing direction. */
void update_object_facing(uint32_t object, uint32_t target_object, uint32_t *p_facing, uint32_t *p_distance)
{
	uint32_t facing = *p_facing;
	uint16_t distance = (uint16_t)*p_distance;

	if (io_read8(object + 0xF3u) == 0u)
	{
		facing = 0u;
		r65 = 0u;
		if ((unk_104302 & 0x80u) != 0u)
			facing = (uint8_t)(facing + 1u);
		else if (io_read16(object + 0xF4u) == 0u)
		{
			io_write8(object + 0xF3u, 1u);
			if (io_read16(object + 0x50u) < 0x120u)
				facing = (uint8_t)(facing + 1u);
		}
		else
		{
			distance = io_read16(target_object + 0x50u);
			r82 = distance;
			if (distance < io_read16(object + 0x50u))
				facing = (uint8_t)(facing + 1u);
		}
		io_write8(object + 0x2Bu, facing);
	}
	io_write8(object + 0x73u, 0u);
	*p_facing = facing;
	*p_distance = (*p_distance & 0xFFFF0000u) | distance;
}

/* Checks the collisions below and around the rider each frame and sets a new state from the surface it
   lands on. */
void update_rider_surface_state(uint32_t tile_number, uint32_t rider, uint32_t *p_x_position, uint32_t *p_surface_type, uint32_t *p_speed, uint32_t *p_y_position, uint32_t *p_source_object)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0, y_position = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, left_caller = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	*p_x_position = (*p_x_position & ~0xFF00u) | (r65 & 0xFF00u);
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations((uint16_t)*p_x_position, y_position, tile_number, rider, p_surface_type, p_speed, p_y_position, &ignored, &ignored_2);
	if (io_read8(rider + 0x73u) == 0u)
	{
		if ((unk_104302 & 0x80u) != 0u)
			io_write8(rider + 0x2Bu, 1u);
		else if (io_read16(rider + 0xF4u) != 0u)
		{
			if ((int16_t)io_read16(rider + 0x50u) < 0 || io_read16(rider + 0x50u) < 0x61u)
				io_write8(rider + 0x2Bu, 1u);
			else if (io_read16(rider + 0x50u) < 0x70u)
				io_write8(rider + 0x72u, 1u);
			else if (io_read16(rider + 0x50u) >= 0x190u)
			{
				if (io_read16(rider + 0x50u) >= 0x1C0u)
					io_write8(rider + 0x2Bu, 0u);
				else
					io_write8(rider + 0x72u, 1u);
			}
		}
		*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_y_position;
		y_position_3 = (uint16_t)r67;
		check_sprite_collision(tile_number, rider, 0u, p_surface_type, p_speed, p_y_position, &y_position_3, p_source_object, &carry, &extend);
		r76 = *p_surface_type;
		if (carry == 0u || (uint8_t)r76 == 5u)
		{
			reset_object_state_to_seven(rider);
			return;
		}
		io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
		io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_speed & ~0xFFu) | (r79 & 0xFFu)));
		if (io_read8(rider + 0x13u) != 4u)
		{
			io_write8(rider + 0x13u, 4u);
			io_write8(rider + 0x16u, 0u);
		}
		*p_surface_type = (*p_surface_type & ~0xFFu) | io_read8(rider + 0x26u);
		if (io_read8(rider + 0x2Bu) != 0u)
			*p_surface_type = (*p_surface_type & ~0xFFu) | (uint8_t)(0u - *p_surface_type);
		a4 = rider;
		*p_speed = (*p_speed & ~0xFFFFu) | io_read16(a4 + 0x76u);
		r79 = *p_speed;
		*p_y_position = set_sprite_direction_vector((uint8_t)*p_surface_type, (uint16_t)*p_speed, a4);
		return;
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)r70;
	r82 = *p_y_position;
	y_position_3 = (uint16_t)((tile_number & ~0xFF00u) | (r74 & 0xFF00u));
	check_sprite_collision(tile_number, rider, 0u, p_surface_type, p_speed, p_y_position, &y_position_3, p_source_object, &carry, &extend);
	r76 = *p_surface_type;
	if (carry == 0u && (uint8_t)r76 != 1u && (uint8_t)r76 != 2u)
	{
		io_write8(rider + 0x2Au, 6u);
		clear_player_state_and_velocities(rider);
		return;
	}
	if ((uint8_t)r76 == 6u || (uint8_t)r76 == 3u)
	{
		io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_speed & ~0xFFu) | (r79 & 0xFFu)));
		*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)r70;
		r82 = *p_y_position;
		y_position_3 = (uint16_t)(((tile_number & ~0xFF00u) | (r74 & 0xFF00u)) + 0x48u);
		check_sprite_collision(tile_number, rider, 0u, p_surface_type, p_speed, p_y_position, &y_position_3, p_source_object, &carry, &extend);
		r76 = *p_surface_type;
		if (carry == 0u || ((uint8_t)r76 != 6u && (uint8_t)r76 != 3u))
		{
			io_write8(rider + 0x2Au, 0x16u);
			clear_player_state_and_velocities(rider);
			return;
		}
		*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_y_position;
		y_position_3 = (uint16_t)r67;
		check_sprite_collision(tile_number, rider, 0u, p_surface_type, p_speed, p_y_position, &y_position_3, p_source_object, &carry, &extend);
		r76 = *p_surface_type;
		if (carry == 0u || (uint8_t)r76 == 5u)
		{
			reset_object_state_to_seven(rider);
			return;
		}
		io_write8(rider + 0x2Bu, io_read8(rider + 0x2Bu) ^ 1u);
		io_write8(rider + 0x2Au, 2u);
		clear_player_state_and_velocities(rider);
		return;
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = *p_y_position;
	y_position_3 = (uint16_t)r67;
	check_sprite_collision(tile_number, rider, 0u, p_surface_type, p_speed, p_y_position, &y_position_3, p_source_object, &carry, &extend);
	r76 = *p_surface_type;
	if (carry == 0u)
	{
		reset_object_state_to_seven(rider);
		return;
	}
	*p_surface_type = (*p_surface_type & ~0xFFu) | (r76 & 0xFFu);
	apply_offset_to_position((uint8_t)*p_surface_type, rider, *p_source_object);
	io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_speed & ~0xFFu) | (r79 & 0xFFu)));
	check_horizontal_proximity_four_zones(rider, p_y_position, &carry);
	if (carry)
	{
		check_ledge_and_set_state((uint8_t)*p_x_position, tile_number, rider, p_surface_type, p_speed, p_y_position, p_source_object);
		return;
	}
	d7 = (uint16_t)(int8_t)r76;
	carry = (d7 >> 14) & 1u;
	d7 = (uint16_t)((uint32_t)d7 << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 20:
		reset_object_state_to_seven(rider);
		return;
	case 4:
		set_player_state_from_flag_high(rider);
		return;
	case 8:
		set_player_state_from_flag_low(rider);
		return;
	case 0:
	case 28:
	case 36:
	case 44:
	case 48:
	case 52:
	case 56:
	case 60:
		reset_sprite_state_and_velocities(rider);
		return;
	case 32:
		set_player_state_38(rider);
		return;
	case 40:
		set_player_state_11(rider, *p_source_object);
		return;
	case 12:
	case 24:
		set_player_state_22(rider);
		return;
	case 16:
		spawn_from_parts_with_delay(d7, rider, carry, p_x_position, p_y_position);
		return;
	}
}

/* Sets the player's state to 22 and clears its state counter and velocities. */
void set_player_state_22(uint32_t player)
{
	io_write8(player + 0x2Au, 0x16u);
	clear_player_state_and_velocities(player);
}

/* Finds a free sprite slot for the object, optionally waits for a countdown at offset 0x72, then
   randomizes the sprite attribute and updates the object's facing. */
void spawn_from_parts_with_delay(uint32_t slot_offset, uint32_t object, uint32_t carry, uint32_t *p_facing, uint32_t *p_sprite_index)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t target_object = 0;
	uint8_t t1 = 0;

	find_free_sprite_slot(object, &sprite_index, &slot_offset, &carry);
	if (carry)
	{
		if (io_read8(object + 0x72u) == 0u)
		{
			randomize_sprite_attribute(slot_offset, object);
			sprite_index = (sprite_index & ~0xFFu) | io_read8(r49 + 3u);
			sprite_index = (sprite_index & ~0xFFu) | ((uint8_t)sprite_index >> 4);
			sprite_index = sprite_index & ~0xFCu;
			if ((uint8_t)sprite_index == ((io_read8(object + 3u) >> 4) & 3u))
			{
				target_object = r49;
				r82 = sprite_index;
				*p_sprite_index = sprite_index;
				update_object_facing(object, target_object, p_facing, p_sprite_index);
				return;
			}
			target_object = r49;
			r82 = sprite_index;
			*p_sprite_index = sprite_index;
			update_object_facing(object, target_object, p_facing, p_sprite_index);
			return;
		}
		t1 = io_read8(object + 0x72u);
		io_write8(object + 0x72u, t1 - 1u);
		if (t1 == 1u)
		{
			randomize_sprite_attribute(slot_offset, object);
			sprite_index = (sprite_index & ~0xFFu) | io_read8(r49 + 3u);
			sprite_index = (sprite_index & ~0xFFu) | ((uint8_t)sprite_index >> 4);
			sprite_index = sprite_index & ~0xFCu;
			if ((uint8_t)sprite_index == ((io_read8(object + 3u) >> 4) & 3u))
			{
				target_object = r49;
				r82 = sprite_index;
				*p_sprite_index = sprite_index;
				update_object_facing(object, target_object, p_facing, p_sprite_index);
				return;
			}
			target_object = r49;
			r82 = sprite_index;
			*p_sprite_index = sprite_index;
			update_object_facing(object, target_object, p_facing, p_sprite_index);
			return;
		}
	}
	*p_sprite_index = sprite_index;
}

/* Checks for a platform landing under a rider, updating its animation and position, and transitions it
   to the appropriate state based on what it hits. */
void rider_check_platform_landing(uint32_t tile_number, uint32_t rider, uint32_t *p_x_position, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0, recheck_y = 0, x_position = 0, y_position = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, left_caller = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	*p_x_position = (*p_x_position & ~0xFF00u) | (r65 & 0xFF00u);
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations((uint16_t)*p_x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, &ignored, &ignored_2);
	if (io_read8(rider + 0x73u) == 0u)
	{
		if ((unk_104302 & 0x80u) != 0u)
			io_write8(rider + 0x2Bu, 1u);
		else if (io_read16(rider + 0xF4u) != 0u)
		{
			if ((int16_t)io_read16(rider + 0x50u) < 0 || io_read16(rider + 0x50u) < 0x61u)
				io_write8(rider + 0x2Bu, 1u);
			else if (io_read16(rider + 0x50u) < 0x70u)
				io_write8(rider + 0x72u, 1u);
			else if (io_read16(rider + 0x50u) >= 0x190u)
			{
				if (io_read16(rider + 0x50u) >= 0x1C0u)
					io_write8(rider + 0x2Bu, 0u);
				else
					io_write8(rider + 0x72u, 1u);
			}
		}
		*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_y_position;
		y_position_3 = (uint16_t)r67;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u || (uint8_t)r76 == 5u)
		{
			reset_object_state_to_seven(rider);
			return;
		}
		io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
		io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		if (io_read8(rider + 0x13u) != 3u)
		{
			io_write8(rider + 0x13u, 3u);
			io_write8(rider + 0x16u, 0u);
		}
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x20u;
		if (io_read8(rider + 0x2Bu) != 0u)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		a4 = rider;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | io_read16(a4 + 0x76u);
		r79 = *p_y_distance;
		*p_y_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, a4);
		return;
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)r70;
	r82 = *p_y_position;
	y_position_3 = (uint16_t)((tile_number & ~0xFF00u) | (r74 & 0xFF00u));
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry)
	{
		check_horizontal_proximity_four_zones(rider, p_y_position, &carry);
		if (carry)
		{
			check_ledge_and_set_state((uint8_t)*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
			return;
		}
		if ((uint8_t)r76 == 3u)
		{
			*p_x_position = (*p_x_position & ~0xFF00u) | (r65 & 0xFF00u);
			recheck_y = (uint16_t)(r67 & 0xFFFFu);
			x_position = (uint16_t)(r70 & 0xFFFFu);
			tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
			check_enemy_platform_landing((uint16_t)*p_x_position, recheck_y, x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
			return;
		}
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = *p_y_position;
	y_position_3 = (uint16_t)r67;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		reset_object_state_to_seven(rider);
		return;
	}
	io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
	d7 = (uint16_t)((uint32_t)(int8_t)r76 << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 20:
		reset_object_state_to_seven(rider);
		return;
	case 12:
		set_player_state_five(rider);
		return;
	case 16:
		reset_player_state_for_platform(rider);
		return;
	case 24:
		skip_rider_collision_step();
		return;
	case 0:
	case 28:
	case 36:
	case 44:
	case 48:
	case 52:
	case 56:
	case 60:
		reset_sprite_state_and_velocities(rider);
		return;
	case 32:
		set_player_state_38(rider);
		return;
	case 40:
		set_player_state_11(rider, *p_target_slot);
		return;
	case 4:
		check_enemy_state_and_set_sprite(d7, rider, p_x_position, p_y_position);
		return;
	case 8:
		check_enemy_state_set_sprite_inv(d7, rider, p_x_position, p_y_position);
		return;
	}
}

/* Checks the enemy's state byte; if inactive it sets state 4 and resets, otherwise it resolves the
   enemy's layer priority and facing. */
void check_enemy_state_and_set_sprite(uint16_t sprite_attribute, uint32_t enemy, uint32_t *p_offscreen_flag, uint32_t *p_slot_offset)
{
	uint32_t carry = 0;

	carry = 0u;
	if (io_read8(enemy + 0x2Bu) == 0u)
	{
		check_enemy_layer_and_face(sprite_attribute, enemy, carry, p_offscreen_flag, p_slot_offset);
		return;
	}
	io_write8(enemy + 0x2Au, 4u);
	clear_player_state_and_velocities(enemy);
}

/* Checks the enemy's state byte inverted; if inactive it sets state 4 and resets, otherwise it resolves
   the enemy's layer priority and facing. */
void check_enemy_state_set_sprite_inv(uint16_t sprite_attribute, uint32_t enemy, uint32_t *p_offscreen_flag, uint32_t *p_slot_offset)
{
	uint32_t carry = 0;

	carry = 0u;
	if (io_read8(enemy + 0x2Bu) != 0u)
	{
		check_enemy_layer_and_face(sprite_attribute, enemy, carry, p_offscreen_flag, p_slot_offset);
		return;
	}
	io_write8(enemy + 0x2Au, 4u);
	clear_player_state_and_velocities(enemy);
}

/* Resolves the rider's collision with a platform or surface, updating animations and handling landing,
   bouncing, or state transitions based on the collision type. */
void resolve_rider_platform_collision(uint32_t tile_number, uint32_t rider, uint32_t *p_x_position, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0, recheck_y = 0, x_position = 0, y_position = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, left_caller = 0, y_position_2 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	*p_x_position = (*p_x_position & ~0xFF00u) | (r65 & 0xFF00u);
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations((uint16_t)*p_x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, &ignored_2, &ignored);
	if (io_read8(rider + 0x73u) == 0u)
	{
		if ((unk_104302 & 0x80u) != 0u)
			io_write8(rider + 0x2Bu, 1u);
		else if (io_read16(rider + 0xF4u) != 0u)
		{
			if ((int16_t)io_read16(rider + 0x50u) < 0 || io_read16(rider + 0x50u) < 0x61u)
				io_write8(rider + 0x2Bu, 1u);
			else if (io_read16(rider + 0x50u) < 0x70u)
				io_write8(rider + 0x72u, 1u);
			else if (io_read16(rider + 0x50u) >= 0x190u)
			{
				if (io_read16(rider + 0x50u) >= 0x1C0u)
					io_write8(rider + 0x2Bu, 0u);
				else
					io_write8(rider + 0x72u, 1u);
			}
		}
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_updated_x_position;
		y_position_2 = (uint16_t)r67;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u || (uint8_t)r76 == 5u)
		{
			reset_object_state_to_seven(rider);
			return;
		}
		io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
		io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		if (io_read8(rider + 0x13u) != 3u)
		{
			io_write8(rider + 0x13u, 3u);
			io_write8(rider + 0x16u, 0u);
		}
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x60u;
		if (io_read8(rider + 0x2Bu) != 0u)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		a4 = rider;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | io_read16(a4 + 0x76u);
		r79 = *p_y_distance;
		*p_updated_x_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, a4);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)r70;
	r82 = *p_updated_x_position;
	y_position_2 = (uint16_t)((tile_number & ~0xFF00u) | (r74 & 0xFF00u));
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, &ignored, &carry, &extend);
	if (carry && (uint8_t)*p_collision_tile == 3u)
	{
		*p_x_position = (*p_x_position & ~0xFF00u) | (r65 & 0xFF00u);
		recheck_y = (uint16_t)(r67 & 0xFFFFu);
		x_position = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		check_enemy_platform_landing((uint16_t)*p_x_position, recheck_y, x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = *p_updated_x_position;
	y_position_2 = (uint16_t)r67;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		reset_object_state_to_seven(rider);
		return;
	}
	io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
	check_horizontal_proximity_four_zones(rider, p_updated_x_position, &carry);
	if (carry)
	{
		check_ledge_and_set_state((uint8_t)*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
	d7 = (uint16_t)((uint32_t)(int8_t)r76 << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 20:
		reset_object_state_to_seven(rider);
		return;
	case 12:
		*p_x_position = (*p_x_position & ~0xFF00u) | (r65 & 0xFF00u);
		recheck_y = (uint16_t)(r67 & 0xFFFFu);
		x_position = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		check_enemy_platform_landing((uint16_t)*p_x_position, recheck_y, x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 16:
		reset_player_state_for_platform(rider);
		return;
	case 24:
		skip_rider_collision_step();
		return;
	case 0:
	case 28:
	case 36:
	case 44:
	case 48:
	case 52:
	case 56:
	case 60:
		reset_sprite_state_and_velocities(rider);
		return;
	case 32:
		set_player_state_38(rider);
		return;
	case 40:
		set_player_state_11(rider, *p_target_slot);
		return;
	case 4:
		check_enemy_layer_before_spawn(d7, rider, p_x_position, p_updated_x_position);
		return;
	case 8:
		spawn_enemy_with_layer_check(d7, rider, p_x_position, p_updated_x_position);
		return;
	}
}

/* Checks the enemy's layer flag and either clears its state or delegates to check_enemy_layer_and_face
   to set facing and sprite attribute. */
void check_enemy_layer_before_spawn(uint16_t layer_slot, uint32_t enemy, uint32_t *p_facing, uint32_t *p_sprite_attribute)
{
	uint32_t carry = 0;

	carry = 0u;
	if (io_read8(enemy + 0x2Bu) != 0u)
	{
		check_enemy_layer_and_face(layer_slot, enemy, carry, p_facing, p_sprite_attribute);
		return;
	}
	io_write8(enemy + 0x2Au, 3u);
	clear_player_state_and_velocities(enemy);
}

/* Inverse layer check to the previous function: clears the enemy's state when the layer flag is set,
   otherwise delegates to check_enemy_layer_and_face. */
void spawn_enemy_with_layer_check(uint16_t layer_slot, uint32_t enemy, uint32_t *p_facing, uint32_t *p_sprite_attribute)
{
	uint32_t carry = 0;

	carry = 0u;
	if (io_read8(enemy + 0x2Bu) != 0u)
	{
		io_write8(enemy + 0x2Au, 3u);
		clear_player_state_and_velocities(enemy);
		return;
	}
	check_enemy_layer_and_face(layer_slot, enemy, carry, p_facing, p_sprite_attribute);
}

/* Resolves the rider's ground landing based on a sub-state, updating map direction and dispatching to
   bounce, snap, or tile landing handlers accordingly. */
void resolve_state_landing(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
	switch ((uint32_t)(int8_t)io_read8(rider + 0x73u))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		check_sprite_bounce_ledge(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		snap_enemy_to_ground(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		check_object_tile_landing(x_position, y_position, tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Checks for a sprite collision, sets state seven if nothing or type five is hit, otherwise increments a
   counter and bounces the object off a ledge. */
void check_sprite_bounce_ledge(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t x_position_2 = 0;
	uint32_t y_position_2 = 0;

	*p_x_position_result = (*p_x_position_result & ~0xFFFFu) | (uint16_t)x_position;
	r82 = *p_x_position_result;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_x_position_result, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u || (uint8_t)r76 == 5u)
	{
		reset_object_state_to_seven(object);
		return;
	}
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
	io_write8(object + 0x13u, 7u);
	x_position_2 = (uint16_t)(r70 & 0xFFFFu);
	tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
	bounce_off_ledge(x_position_2, tile_number, object, p_collision_tile, p_y_distance, p_x_position_result, p_target_slot);
}

/* Detects a ledge ahead and bounces the object away by setting a new direction vector with high speed. */
void bounce_off_ledge(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_direction, uint32_t *p_collision_speed, uint32_t *p_result_vector, uint32_t *p_target_slot)
{
	uint32_t collision_direction = *p_collision_direction;
	uint32_t collision_speed = *p_collision_speed;
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, y_position = 0;

	io_write8(object + 0x16u, 0u);
	d6 = x_position;
	r82 = d6;
	y_position = (uint16_t)(tile_number + 0x28u);
	check_sprite_collision(tile_number, object, 0u, &collision_direction, &collision_speed, &d6, &y_position, p_target_slot, &carry, &extend);
	if (carry)
	{
		collision_direction = (collision_direction & ~0xFFu) | 8u;
		if (io_read8(object + 0x2Bu) != 0u)
			collision_direction = (collision_direction & ~0xFFu) | (uint8_t)(0u - collision_direction);
		collision_speed = (collision_speed & ~0xFFFFu) | 0x640u;
		r79 = collision_speed;
		d6 = set_object_direction_vector((uint8_t)collision_direction, (uint16_t)collision_speed, object);
	}
	else
	{
		collision_direction = (collision_direction & ~0xFFu) | 8u;
		if (io_read8(object + 0x2Bu) != 0u)
			collision_direction = (collision_direction & ~0xFFu) | (uint8_t)(0u - collision_direction);
		collision_speed = (collision_speed & ~0xFFFFu) | 0x540u;
		r79 = collision_speed;
		d6 = set_object_direction_vector((uint8_t)collision_direction, (uint16_t)collision_speed, object);
	}
	*p_collision_direction = collision_direction;
	*p_collision_speed = collision_speed;
	*p_result_vector = d6;
}

/* Clamps the enemy's vertical position, checks the ground tile beneath it, then checks for a sprite
   collision to snap it onto a surface and land it, or sets state 32. */
void snap_enemy_to_ground(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_screen_y, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_distance = *p_y_distance;
	uint32_t screen_y = *p_screen_y;
	uint32_t carry = 0, extend = 0;
	uint16_t x_position_2 = 0;
	uint32_t y_position_2 = 0;
	uint16_t stack = 0;

	clamp_object_y_position(enemy);
	if ((int16_t)io_read16(enemy + 0x7Cu) < 0)
	{
		x_position_2 = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		check_enemy_ground_collision(x_position_2, tile_number, enemy, &collision_tile, &y_distance, &screen_y, p_target_slot);
		if (unk_104300 != 4u || (int16_t)io_read16(enemy + 0x54u) >= 0x10)
		{
			screen_y = (uint16_t)x_position;
			r82 = screen_y;
			y_position_2 = y_position;
			check_sprite_collision(tile_number, enemy, 0u, &collision_tile, &y_distance, &screen_y, &y_position_2, p_target_slot, &carry, &extend);
			r76 = collision_tile;
			if (carry && (uint8_t)r76 != 5u)
			{
				if ((uint8_t)r76 == 6u || (uint8_t)r76 == 3u)
				{
					stack = (y_distance & ~0xFFu) | (r79 & 0xFFu);
					screen_y = (uint16_t)x_position;
					r82 = screen_y;
					y_position_2 = (uint16_t)(y_position - 8u);
					check_sprite_collision(tile_number, enemy, 0u, &collision_tile, &y_distance, &screen_y, &y_position_2, p_target_slot, &carry, &extend);
					r76 = collision_tile;
					if (carry == 0u || ((uint8_t)r76 != 6u && (uint8_t)r76 != 3u))
					{
						y_distance = (y_distance & ~0xFFFFu) | stack;
						r79 = y_distance;
						io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
						clear_object_velocities(enemy);
						io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
						io_write8(enemy + 0x102u, io_read8(enemy + 0x102u) | 0x40u);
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
					io_write8(enemy + 0x102u, io_read8(enemy + 0x102u) | 0x40u);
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
		check_enemy_ground_collision(x_position_2, tile_number, enemy, &collision_tile, &y_distance, &screen_y, p_target_slot);
		if (unk_104300 != 4u || (int16_t)io_read16(enemy + 0x54u) >= 0x10)
		{
			screen_y = (uint16_t)x_position;
			r82 = screen_y;
			y_position_2 = y_position;
			check_sprite_collision(tile_number, enemy, 0u, &collision_tile, &y_distance, &screen_y, &y_position_2, p_target_slot, &carry, &extend);
			r76 = collision_tile;
			if (carry && (uint8_t)r76 != 5u)
			{
				if ((uint8_t)r76 == 6u || (uint8_t)r76 == 3u)
				{
					stack = (y_distance & ~0xFFu) | (r79 & 0xFFu);
					screen_y = (uint16_t)x_position;
					r82 = screen_y;
					y_position_2 = (uint16_t)(y_position - 8u);
					check_sprite_collision(tile_number, enemy, 0u, &collision_tile, &y_distance, &screen_y, &y_position_2, p_target_slot, &carry, &extend);
					r76 = collision_tile;
					if (carry == 0u || ((uint8_t)r76 != 6u && (uint8_t)r76 != 3u))
					{
						y_distance = (y_distance & ~0xFFFFu) | stack;
						r79 = y_distance;
						io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
						clear_object_velocities(enemy);
						io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
						io_write8(enemy + 0x102u, io_read8(enemy + 0x102u) | 0x40u);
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
					io_write8(enemy + 0x102u, io_read8(enemy + 0x102u) | 0x40u);
				}
			}
		}
		else
			set_player_state_32(enemy);
	}
	*p_collision_tile = collision_tile;
	*p_y_distance = y_distance;
	*p_screen_y = (*p_screen_y & 0xFFFF0000u) | (screen_y & 0xFFFFu);
}

/* Sets up the player's facing direction, clears animation and flag bits, sets the state to 32, and
   clears velocities. */
void set_player_state_32(uint32_t player)
{
	uint8_t d7 = 0;

	io_write16(player + 0x54u, 0x10u);
	io_write8(player + 2u, io_read8(player + 2u) | 0x20u);
	io_write8(player + 0x60u, io_read8(player + 0x60u) & 0x3Fu);
	io_write8(player + 0x61u, io_read8(player + 0x61u) & ~0xFu);
	d7 = io_read8(player + 0x26u);
	if (io_read8(player + 0x2Bu) != 0u)
		d7 = (uint8_t)(0u - d7);
	io_write8(player + 0x6Fu, (d7 & ~0xFu) | 1u);
	io_write8(player + 0x2Au, 0x20u);
	clear_player_state_and_velocities(player);
}

/* Checks for a tile collision under the object and sets its state to match the surface type hit. */
void check_object_tile_landing(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint8_t sr_system, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t result_x_position = 0, y_position_2 = 0;

	result_x_position = (uint16_t)x_position;
	r82 = result_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, sr_system, p_collision_tile, p_y_distance, &result_x_position, &y_position_2, p_target_slot, &carry, &extend);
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
		case 8:
			set_player_state_38(object);
			break;
		case 10:
			set_player_state_11(object, *p_target_slot);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 6:
		case 7:
		case 9:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_player_state_14(object);
			break;
		case 4:
			set_player_state_15(object);
			break;
		}
	}
	*p_result_x_position = (*p_result_x_position & 0xFFFF0000u) | (result_x_position & 0xFFFFu);
}

/* Sets the player's state to 14 and clears its state counter and velocities. */
void set_player_state_14(uint32_t player)
{
	io_write8(player + 0x2Au, 0xEu);
	clear_player_state_and_velocities(player);
}

/* Sets the player's state to 15 and clears its state counter and velocities. */
void set_player_state_15(uint32_t player)
{
	io_write8(player + 0x2Au, 0xFu);
	clear_player_state_and_velocities(player);
}

/* Unused: Subtracts an amount from the object's word at offset 0x54. */
void unreached_01f4b8(uint16_t amount, uint32_t object)
{
	mem_write16(object + 0x54u, mem_read16(object + 0x54u) - amount);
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

/* Zeroes the object's x and y speed, position, and two related motion fields. */
void clear_object_motion_fields(uint32_t object)
{
	io_write16(object, 0u);
	io_write16(object + 2u, 0u);
	io_write16(object + 0x60u, 0u);
	io_write16(object + 6u, 0u);
	io_write16(object + 0x22u, 0u);
}

/* Dispatches the scenery object's state to scroll, sprite init, or landing handlers, and clears motion
   fields when the object is off-screen. */
void dispatch_scenery_state_b(uint32_t tile_number, uint16_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_028d86, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case advance_scenery_state_after_delay_ADDRESS:
		advance_scenery_state_after_delay(object);
		break;
	case update_object_scroll_motion_ADDRESS:
		update_object_scroll_motion(object);
		break;
	case update_scenery_scroll_state_ADDRESS:
		update_scenery_scroll_state(object);
		break;
	case initialise_object_sprite_ADDRESS:
		initialise_object_sprite(object, p_collision_tile, p_y_distance, p_y_position);
		break;
	case clear_landing_flag_and_land_ADDRESS:
		clear_landing_flag_and_land(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	}
	if (io_read16(object + 0x54u) >= 0x200u)
		clear_object_motion_fields(object);
}

/* Loads the object's sprite data from the type-minus-45 table, computes the scroll offset, negates it,
   and writes the initial facing and state fields. */
void initialise_object_sprite(uint32_t object, uint32_t *p_count, uint32_t *p_scroll_offset, uint32_t *p_encoded_scroll)
{
	uint32_t d6 = 0, d7 = 0, data_pointer = 0;

	io_write32(object + 0x4Cu, 0x3AB8Au);
	data_pointer = type_minus_45_parts_ADDRESS;
	load_object_data_from_table(object, p_count, &d7, &data_pointer);
	compute_sprite_scroll_offset(d7, object, p_scroll_offset, &d6);
	d6 = (d6 & ~0xFFFFu) | (uint16_t)(0u - d6);
	io_write16(object + 0x78u, d6);
	io_write8(object + 0x13u, 0x1Du);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	r82 = d6;
	*p_encoded_scroll = d6;
}

/* Clears the rider's landing flag when airborne, then lands the rider on the surface below. */
void clear_landing_flag_and_land(uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	if (io_read16(rider + 0x7Cu) == 0u)
		io_write8(rider + 0x16u, io_read8(rider + 0x16u) & ~4u);
	land_rider_on_surface(tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Finds a free sprite slot, computes the scroll offset between it and the object, and stores the encoded
   result. */
void compute_sprite_scroll_offset(uint32_t random_seed, uint32_t object, uint32_t *p_scroll_x, uint32_t *p_encoded_scroll_word)
{
	uint32_t carry = 0;
	uint32_t d6 = 0, source_object = 0, sprite_pointer = 0;
	uint32_t t1 = 0, t2 = 0;

	find_available_sprite_slot(&sprite_pointer, &carry);
	r49 = sprite_pointer;
	if (carry)
	{
		io_write32(object + 0x40u, r49);
		t1 = io_read32(r49 + 0x50u);
		t2 = io_read32(object + 0x50u);
		d6 = t2 - t1;
		r84 = d6;
		if (t2 < t1)
			d6 = encode_sprite_ram_word(d6, random_seed, object);
		else
		{
			d6 = (d6 & 0xFFFFu) | (r84 & ~0xFFFFu);
			source_object = r49;
			set_scroll_offsets(object, source_object, p_scroll_x, &d6);
		}
	}
	else
	{
		select_next_sprite_slot(&d6, &random_seed, &carry);
		if (carry == 0u)
			d6 = encode_sprite_ram_word(d6, random_seed, object);
		else
		{
			io_write32(object + 0x40u, r49);
			t1 = io_read32(r49 + 0x50u);
			t2 = io_read32(object + 0x50u);
			d6 = t2 - t1;
			r84 = d6;
			if (t2 < t1)
				d6 = encode_sprite_ram_word(d6, random_seed, object);
			else
			{
				d6 = (d6 & 0xFFFFu) | (r84 & ~0xFFFFu);
				source_object = r49;
				set_scroll_offsets(object, source_object, p_scroll_x, &d6);
			}
		}
	}
	*p_encoded_scroll_word = d6;
}

/* Like compute_sprite_scroll_offset but subtracts the scroll source offset from the object offset
   instead of the other way round. */
void compute_sprite_scroll_offset_swapped(uint32_t random_seed, uint32_t object, uint32_t *p_scroll_x, uint32_t *p_encoded_scroll_word)
{
	uint32_t carry = 0;
	uint32_t d6 = 0, source_object = 0, sprite_pointer = 0;
	uint32_t t1 = 0, t2 = 0;

	find_available_sprite_slot(&sprite_pointer, &carry);
	r49 = sprite_pointer;
	if (carry)
	{
		io_write32(object + 0x40u, r49);
		t1 = io_read32(object + 0x50u);
		t2 = io_read32(r49 + 0x50u);
		d6 = t2 - t1;
		r84 = d6;
		if (t2 < t1)
			d6 = encode_sprite_ram_word(d6, random_seed, object);
		else
		{
			d6 = (d6 & 0xFFFFu) | (r84 & ~0xFFFFu);
			source_object = r49;
			set_scroll_offsets(object, source_object, p_scroll_x, &d6);
		}
	}
	else
	{
		select_next_sprite_slot(&d6, &random_seed, &carry);
		if (carry == 0u)
			d6 = encode_sprite_ram_word(d6, random_seed, object);
		else
		{
			io_write32(object + 0x40u, r49);
			t1 = io_read32(object + 0x50u);
			t2 = io_read32(r49 + 0x50u);
			d6 = t2 - t1;
			r84 = d6;
			if (t2 < t1)
				d6 = encode_sprite_ram_word(d6, random_seed, object);
			else
			{
				d6 = (d6 & 0xFFFFu) | (r84 & ~0xFFFFu);
				source_object = r49;
				set_scroll_offsets(object, source_object, p_scroll_x, &d6);
			}
		}
	}
	*p_encoded_scroll_word = d6;
}

/* Computes the scroll offset from the source object's flag and the coordinates, divides the vertical
   part by 51, and stores the results in the object's scroll fields. */
void set_scroll_offsets(uint32_t object, uint32_t source_object, uint32_t *p_x_value, uint32_t *p_y_value)
{
	uint32_t x_value = *p_x_value;
	uint32_t y_value = *p_y_value;
	uint16_t d7 = 0;
	uint16_t t1 = 0;

	d7 = 0x200u;
	if ((io_read8(source_object + 3u) & 0x20u) != 0u)
	{
		x_value = ((y_value << 16) | (y_value >> 16)) & 0xFFu;
		x_value = x_value >> 2;
		x_value = ((x_value << 16) | (x_value >> 16)) >> 1;
		y_value = y_value + 0x280000u + x_value;
		x_value = (x_value << 16) | (x_value >> 16);
		x_value = (x_value & ~0xFFFFu) | (uint16_t)(x_value << 4);
		d7 += x_value;
	}
	y_value = y_value >> 8;
	y_value = 0x33u == 0u ? y_value : y_value / 0x33u;
	r84 = y_value;
	if (0x33u == 0u)
		halt_forever();
	y_value = y_value & ~0x3Fu;
	x_value = (x_value & ~0xFFFFu) | (uint16_t)y_value;
	t1 = x_value;
	x_value = (x_value & ~0xFFFFu) | (uint16_t)(t1 - 0x600u);
	if (t1 >= 0x600u)
	{
		x_value = x_value & ~0xFE3Fu;
		d7 += x_value;
		y_value = (y_value & ~0xFFFFu) | 0x600u;
	}
	io_write16(object + 0x7Cu, d7);
	io_write16(object + 0x7Eu, 0xFFC0u);
	r79 = x_value;
	*p_x_value = x_value;
	*p_y_value = y_value;
}

/* Generates a random seed, writes a direction value to the object's offset 0x7C, and encodes the seed
   into a packed word. */
uint32_t encode_sprite_ram_word(uint32_t seed, uint32_t random_seed, uint32_t object)
{
	random_seed = generate_random_seed(random_seed);
	seed = (seed & ~0xFFFFu) | (uint16_t)random_seed;
	io_write16(object + 0x7Cu, ((random_seed & 7u) + 1u) << 7);
	io_write16(object + 0x7Eu, 0xFFC0u);
	seed = (seed & ~0xFFFFu) | ((uint16_t)seed >> 8);
	seed = seed & ~0xFFF8u;
	seed = (seed & ~0xFFFFu) | (uint16_t)(seed << 6);
	seed = (seed & ~0xFFFFu) | (uint16_t)(seed + 0x100u);
	return seed;
}

/* Checks four sprite slots at fixed offsets in sprite RAM and returns the first one whose hit condition
   is not met. */
void find_available_sprite_slot(uint32_t *p_sprite_pointer, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t a1 = 0;

	a1 = SPRITE_RAM + 0x1C80u;
	carry = check_object_hit_condition(a1);
	if (carry == 0u)
	{
		a1 = SPRITE_RAM + 0x1F80u;
		carry = check_object_hit_condition(a1);
		if (carry == 0u)
		{
			a1 = SPRITE_RAM + 0x2280u;
			carry = check_object_hit_condition(a1);
			if (carry == 0u)
			{
				a1 = SPRITE_RAM + 0x2580u;
				carry = check_object_hit_condition(a1);
			}
		}
	}
	*p_sprite_pointer = a1;
	*p_carry = carry;
}

/* Returns whether the object's hit condition is met, based on its alive flag, animation state, and
   direction. */
uint32_t check_object_hit_condition(uint32_t object)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;

	carry = 0u;
	if (io_read8(object + 2u) != 0u && (io_read8(object + 0x60u) & 0x80u) != 0u && (io_read8(object + 3u) & 0x20u) != 0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	return carry;
}

/* Scans the sprite RAM range for a slot whose size is nonzero and close enough to the object's position,
   returning the closest match's adjusted coordinates and a found flag. */
void find_closest_sprite_slot(uint32_t object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_carry)
{
	uint32_t x_position = *p_x_position;
	uint32_t y_position = *p_y_position;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t a1 = 0;

	a1 = SPRITE_RAM + 0x2880u;
	for (;;)
	{
		if (io_read8(a1 + 2u) != 0u)
		{
			x_position = (x_position & ~0xFFFFu) | io_read16(a1 + 0x50u);
			x_position = (x_position & ~0xFFFFu) | (uint16_t)(x_position - io_read16(object + 0x3Cu));
			x_position = (x_position & ~0xFFFFu) | (uint16_t)(x_position + 0x38u);
			r65 = x_position;
			if ((uint16_t)x_position < 0x70u)
			{
				y_position = (y_position & ~0xFFFFu) | io_read16(a1 + 0x54u);
				y_position = (y_position & ~0xFFFFu) | (uint16_t)(y_position - io_read16(object + 0x3Eu));
				y_position = (y_position & ~0xFFFFu) | (uint16_t)(y_position + 0x38u);
				r67 = y_position;
				if ((uint16_t)y_position < 0x70u)
				{
					y_position = 0u;
					if (io_read16(object + 0x54u) < 0x58u && (uint16_t)x_position < 0x38u)
						y_position = (uint8_t)(y_position + 1u);
					set_sprite_frame_offset((uint8_t)y_position, object, &x_position, &carry);
					carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
					r49 = a1;
					r67 = y_position;
					break;
				}
			}
		}
		a1 += 0x80u;
		carry = a1 < SPRITE_RAM + 0x3880u;
		if (a1 >= SPRITE_RAM + 0x3880u)
		{
			r49 = a1;
			break;
		}
	}
	*p_x_position = x_position;
	*p_y_position = y_position;
	*p_carry = carry;
}

/* Sets the object's frame offset and, when the object is in range, adjusts its scroll position by the
   speed delta. */
void set_sprite_frame_offset(uint8_t frame_offset, uint32_t object, uint32_t *p_speed_delta, uint32_t *p_carry)
{
	uint32_t speed_delta = *p_speed_delta;
	uint32_t carry = *p_carry;
	uint8_t t1 = 0;
	uint16_t t2 = 0, t3 = 0;

	t1 = io_read8(object + 0x2Bu);
	carry = (uint8_t)frame_offset < t1;
	if ((uint8_t)frame_offset != t1)
	{
		io_write8(object + 0x2Bu, frame_offset);
		t2 = io_read16(object + 0x54u);
		carry = t2 < 0x58u;
		if (t2 >= 0x58u)
		{
			speed_delta = 0x10u;
			r65 = 0x10u;
			if ((uint8_t)frame_offset != 0u)
			{
				speed_delta = (uint16_t)(0u - speed_delta);
				r65 = speed_delta;
			}
			t3 = io_read16(object + 0x50u);
			carry = (uint16_t)(t3 + speed_delta) < t3;
			io_write16(object + 0x50u, t3 + speed_delta);
		}
	}
	*p_speed_delta = speed_delta;
	*p_carry = carry;
}

/* Scans sprite RAM for nearby active sprites and adjusts the object's frame offset when one is close
   enough. */
void find_nearby_sprite_frame(uint32_t object, uint32_t *p_result, uint32_t *p_carry)
{
	uint32_t result = *p_result;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint16_t d0 = 0;
	uint32_t a1 = 0;
	uint16_t t1 = 0;

	t1 = io_read16(object + 0x54u);
	carry = t1 < 0x58u;
	if (t1 < 0x58u)
	{
		a1 = SPRITE_RAM + 0x1C80u;
		r49 = SPRITE_RAM + 0x1C80u;
		do
		{
			if (io_read8(a1 + 2u) != 0u)
			{
				d0 = (uint16_t)(io_read16(a1 + 0x50u) - io_read16(object + 0x3Cu) + 0x30u);
				r65 = d0;
				if (d0 < 0x60u)
				{
					result = (result & ~0xFFFFu) | io_read16(a1 + 0x54u);
					result = (result & ~0xFFFFu) | (uint16_t)(result - io_read16(object + 0x3Eu));
					result = (result & ~0xFFFFu) | (uint16_t)(result + 0x30u);
					r67 = result;
					if ((uint16_t)result < 0x60u)
					{
						result = 0u;
						if (d0 < 0x30u)
							result = (uint8_t)(result + 1u);
						carry = 0u;
						io_write8(object + 0x2Bu, result);
						carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
						r67 = result;
						break;
					}
				}
			}
			a1 += 0x300u;
			r49 = a1;
			carry = a1 < SPRITE_RAM + 0x2880u;
		} while (a1 < SPRITE_RAM + 0x2880u);
	}
	*p_result = result;
	*p_carry = carry;
}

/* Dispatches the object's state handler by looking up the state index in a table of handler addresses. */
void dispatch_object_state(uint16_t state_index, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_029952, 0x8u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case spawn_object_ADDRESS:
		spawn_object(object);
		return;
	case clamp_object_frame_ADDRESS:
		clamp_object_frame(object);
		return;
	case set_object_idle_state_ADDRESS:
		set_object_idle_state(object);
		return;
	case skip_idle_object_state_ADDRESS:
		skip_idle_object_state();
		return;
	}
}

/* Initialises a new object with default values, sets its animation table, and increments the animation
   counter. */
void spawn_object(uint32_t object)
{
	io_write32(object + 0x4Cu, 0x3E9D6u);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0x13u, 1u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 2u, data_029990);
	io_write16(object + 0x60u, rom_029992);
}

/* Clamps the object's frame counter to a maximum and resets its animation state when the limit is
   reached. */
void clamp_object_frame(uint32_t object)
{
	if (io_read16(object + 0x54u) < 0x19u)
	{
		io_write16(object + 0x54u, 0x18u);
		io_write8(object + 0x13u, 0x10u);
		io_write8(object + 0x16u, 0u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	}
}

/* Sets the object's state byte to idle, clears a sub-field, decrements the animation frame counter, and
   calls the empty handler. */
void set_object_idle_state(uint32_t object)
{
	io_write8(object + 0x13u, 0x11u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
	skip_idle_object_state();
}

/* An empty handler that leaves the object untouched. */
void skip_idle_object_state(void)
{
}

/* Scans a group of 7 slots starting from the object's pointer plus offset, finding one with a non-zero
   flag byte. */
void find_active_slot_in_projectile_group(uint32_t object, uint32_t *p_count, uint32_t *p_found_slot, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t count = 0, found_slot = 0;
	uint16_t t1 = 0;

	found_slot = io_read32(object + 0x1Cu) + 0x380u;
	count = 7u;
	for (;;)
	{
		carry = 0u;
		if (mem_read8(found_slot + 2u) == 0u)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
			break;
		}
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

/* Reads position and frame from a source record, adds a table-based offset selected by a flag, and
   writes the result to a destination. */
uint32_t compute_sprite_position(uint32_t source, uint32_t dest)
{
	uint16_t d0 = 0, d1 = 0, d2 = 0;
	uint32_t a3 = 0;

	d0 = io_read16(source + 0x50u);
	d1 = io_read16(source + 0x54u);
	d2 = (uint16_t)((uint32_t)io_read8(source + 0xFFu) << 2);
	a3 = offset_pairs_059fb2_ADDRESS;
	if ((io_read8(source + 0x23u) & 8u) != 0u)
		a3 = 0x59FC2u;
	d1 += DATA16(a3 + 2u + d2);
	io_write16(dest + 0x50u, d0 + DATA16(a3 + d2));
	io_write16(dest + 0x54u, d1);
	r67 = d1 & 0xFFu;
	r70 = d2 & 0xFFu;
	return a3;
}

/* Zeros 32 consecutive pairs of 16-bit words starting at the given address. */
void clear_word_array(uint32_t array)
{
	for (uint32_t repeat = 0; repeat < 31u; repeat++)
	{
		io_write16(array + 2u, 0u);
		io_write16(array, 0u);
		array += 4u;
	}
	io_write16(array + 2u, 0u);
	io_write16(array, 0u);
}
