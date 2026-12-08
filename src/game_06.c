/**
 *    Name:        game_06.c
 *    Description: the game's functions, part 06 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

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

/* Generates a pseudo-random 16-bit seed by rotating and XOR-ing a running state, used for random events
   like enemy spawns. */
uint32_t generate_random_seed(uint32_t seed_value)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	if (unk_10418C == 0u)
	{
		seed_value = (uint8_t)(unk_104192 >> 8u);
		carry = (uint16_t)(seed_value + 0x5555u) < seed_value;
		extend = carry;
		seed_value = (uint16_t)(seed_value + 0x5555u);
		seed_value = m68k_shift(M68K_ROR, seed_value, seed_value & 0x3Fu, extend, 16);
		unk_104192 ^= seed_value;
		return seed_value;
	}
	seed_value = (seed_value & ~0xFFu) | unk_104194;
	seed_value = (seed_value & ~0xFFFFu) | (uint16_t)(seed_value + unk_104176);
	t1 = unk_104190;
	carry = (uint16_t)(seed_value + t1) < (uint16_t)seed_value;
	extend = carry;
	seed_value = (seed_value & ~0xFFFFu) | (uint16_t)(seed_value + t1);
	seed_value = (seed_value & ~0xFFFFu) | m68k_shift(M68K_ROR, (uint16_t)seed_value, seed_value & 0x3Fu, extend, 16);
	unk_104190 = seed_value;
	return seed_value;
}

/* Unused: Reads a sprite tile index from the sprite data and writes it into the output object's word
   field at offset 0x62. */
void unreached_014560(uint32_t output_object, uint32_t sprite_data)
{
	uint32_t a4 = 0;

	a4 = read_sprite_tile_index(output_object, sprite_data);
	mem_write16(a4 + 0x62u, mem_read16(a4 + 0xAu));
}

/* Reads a 16-bit value from the sprite data at an offset determined by a mode flag, and stores it at
   offset 0xA of the output object. */
uint32_t read_sprite_tile_index(uint32_t output_object, uint32_t sprite_data)
{
	uint16_t d5 = 0, d6 = 0, d7 = 0;
	uint32_t a4 = 0;
	uint8_t t1 = 0;

	a4 = output_object;
	d7 = 0u;
	if (unk_104170 == 3u)
		d7 += 2u;
	d6 = mem_read16(sprite_data + d7);
	d5 = 0u;
	t1 = unk_104316;
	d7 = t1;
	sprite_data += 4u;
	if (t1 != 0u)
		d5 = mem_read16(sprite_data + (uint16_t)((uint32_t)(uint8_t)(d7 - 1u) << 1));
	mem_write16(a4 + 0xAu, d6 + d5);
	return a4;
}

/* Unused: Fills a column of bytes starting at offset 0x21 of the object, writing the fill byte at
   0x80-byte intervals for a count of rows. */
void unreached_0145a2(uint8_t fill_byte, uint16_t row_stride, uint32_t object)
{
	uint16_t count = 0;
	uint32_t a6 = 0;
	uint16_t t1 = 0;

	count = (uint16_t)(mem_read8(object + 0x21u) - 1u);
	a6 = object;
	do
	{
		mem_write8(a6 + (int16_t)row_stride, fill_byte);
		t1 = count - 1u;
		count = t1;
		a6 += 0x80u;
	} while (t1 != 0xFFFFu);
}

/* Builds a wave-buffer command from the entity's page and mode bytes, encodes it with linked-list
   markers, and pushes it into the wave buffer. */
uint32_t push_wave_command(uint32_t command_word, uint32_t entity)
{
	uint32_t a4 = 0;
	uint16_t stack = 0;

	a4 = entity;
	command_word = IN_PAGE(command_word, io_read8(a4 + 0x20u));
	command_word = LINKED(command_word, (uint16_t)(int8_t)command_word);
	command_word = (command_word & ~0xFFu) | DATA8(0x15228u + (int16_t)command_word);
	command_word = LINKED(command_word, command_word & 0xFu);
	command_word = LINKED(command_word, (uint16_t)(command_word | 0x400u));
	stack = command_word;
	command_word = IN_PAGE(command_word, io_read8(a4 + 0x61u));
	command_word = LINKED(command_word, command_word & 0xFu);
	command_word = LINKED(command_word, (uint16_t)(command_word << 4));
	command_word = LINKED(command_word, (uint16_t)(command_word | stack));
	advance_wave_buffer((uint16_t)command_word);
	return command_word;
}

/* Reads the attribute nibble from the object and sends it as a sprite command through the wave buffer. */
void send_sprite_attribute_byte(uint32_t object)
{
	uint16_t d7 = 0, value = 0;
	uint16_t stack = 0;

	d7 = 0x401u;
	stack = d7;
	value = (uint16_t)(((io_read8(object + 0x61u) & 0xFu) << 4) | stack);
	advance_wave_buffer(value);
}

/* Computes the position and speed components for four sprite slots of an entity and writes the results
   back into the output pointers. */
void compute_entity_sprite_speeds(uint32_t entity, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_sprite)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint32_t speed_z = *p_speed_z;

	*p_sprite = entity;
	update_entity_sprite_speeds(entity, *p_sprite, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &speed_z);
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
	*p_speed_z = (*p_speed_z & 0xFFFF0000u) | (speed_z & 0xFFFFu);
}

/* Computes speed components for four sprite slots from the entity and writes the combined position and
   speed results into the sprite and output pointers. */
void update_entity_sprite_speeds(uint32_t entity, uint32_t sprite, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint32_t speed_z = *p_speed_z;

	compute_multi_sprite_speed(entity, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &speed_z);
	io_write8(sprite + 0x12u, *p_x_position);
	io_write16(sprite + 0x5Eu, (*p_y_position & ~0xFF00u) | (r74 & 0xFF00u));
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
	*p_speed_z = (*p_speed_z & 0xFFFF0000u) | (speed_z & 0xFFFFu);
}

/* Computes speed components from the object to four successive sprite slots and stores the combined
   position and speed results. */
void compute_multi_sprite_speed(uint32_t object, uint32_t *p_x_combined, uint32_t *p_y_combined, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z)
{
	uint32_t speed_flag = *p_speed_flag;
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint32_t speed_z = *p_speed_z;
	uint32_t zero = 0;
	uint32_t object_b = 0;

	*p_x_combined = 0u;
	r65 = 0u;
	*p_y_combined = 0xFFFFFFFFu;
	r74 = 0xFFFFFFFFu;
	r76 = (r76 & ~0xFFu) | 1u;
	object_b = SPRITE_RAM + 0x1C80u;
	calculate_sprite_speed(object, object_b, &speed_flag, &speed_x, &speed_y, &speed_z, &zero);
	if (zero == 0u)
	{
		speed_flag = (speed_flag & ~0xFFFFu) | (r76 & 0xFFFFu);
		speed_x = (speed_x & ~0xFFu) | (r79 & 0xFFu);
		speed_y = (speed_y & ~0xFFu) | (r82 & 0xFFu);
		set_sprite_position_low((uint16_t)speed_flag, (uint16_t)speed_x, (uint16_t)speed_y, (uint16_t)speed_z, p_x_combined, p_y_combined);
	}
	r76 = (r76 & ~0xFFu) | 2u;
	object_b = SPRITE_RAM + 0x1F80u;
	calculate_sprite_speed(object, object_b, &speed_flag, &speed_x, &speed_y, &speed_z, &zero);
	if (zero == 0u)
		set_sprite_position_from_saved((uint16_t)speed_x, (uint16_t)speed_y, (uint16_t)speed_z, p_x_combined, p_y_combined);
	r76 = (r76 & ~0xFFu) | 3u;
	object_b = SPRITE_RAM + 0x2280u;
	calculate_sprite_speed(object, object_b, &speed_flag, &speed_x, &speed_y, &speed_z, &zero);
	if (zero == 0u)
		set_sprite_position_from_saved((uint16_t)speed_x, (uint16_t)speed_y, (uint16_t)speed_z, p_x_combined, p_y_combined);
	r76 = (r76 & ~0xFFu) | 4u;
	object_b = SPRITE_RAM + 0x2580u;
	calculate_sprite_speed(object, object_b, &speed_flag, &speed_x, &speed_y, &speed_z, &zero);
	if (zero == 0u)
		set_sprite_position_from_saved((uint16_t)speed_x, (uint16_t)speed_y, (uint16_t)speed_z, p_x_combined, p_y_combined);
	*p_speed_flag = speed_flag;
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
	*p_speed_z = (*p_speed_z & 0xFFFF0000u) | (speed_z & 0xFFFFu);
}

/* Compares the current Y against a threshold and, if it passes, sets the sprite position from saved
   coordinates through the wave buffer. */
void set_sprite_position_from_saved(uint16_t y_high, uint16_t param_c, uint16_t threshold, uint32_t *p_x_low, uint32_t *p_y_low)
{
	uint16_t x_low = (uint16_t)*p_x_low;
	uint16_t y_low = (uint16_t)*p_y_low;
	uint16_t x_low_2 = 0;
	uint32_t d0 = 0, d3 = 0;

	if ((uint16_t)((y_low & ~0xFF00u) | (r74 & 0xFF00u)) < (uint16_t)threshold)
		return;
	x_low_2 = (uint16_t)(r76 & 0xFFFFu);
	y_high = (uint16_t)((y_high & ~0xFFu) | (r79 & 0xFFu));
	param_c = (uint16_t)((param_c & ~0xFFu) | (r82 & 0xFFu));
	set_sprite_position_low(x_low_2, y_high, param_c, threshold, &d0, &d3);
	*p_x_low = (*p_x_low & 0xFFFF0000u) | (d0 & 0xFFFFu);
	*p_y_low = (*p_y_low & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

/* Stores four 16-bit values into saved registers and merges the low word of each into the corresponding
   output register. */
void set_sprite_position_low(uint16_t x_low, uint16_t y_low, uint16_t param_c, uint16_t param_d, uint32_t *p_x_combined, uint32_t *p_d_combined)
{
	uint16_t d_combined = 0, x_combined = 0;

	x_combined = (uint16_t)x_low;
	r65 = x_combined;
	r67 = (uint16_t)y_low;
	r70 = (uint16_t)param_c;
	d_combined = (uint16_t)param_d;
	r74 = d_combined;
	*p_x_combined = (*p_x_combined & 0xFFFF0000u) | x_combined;
	*p_d_combined = (*p_d_combined & 0xFFFF0000u) | d_combined;
}

/* Computes the absolute difference in position between two objects to get speed components, or zeros
   them when a mode bit is clear. */
void calculate_sprite_speed(uint32_t object_a, uint32_t object_b, uint32_t *p_speed_flag, uint32_t *p_x_speed, uint32_t *p_y_speed, uint32_t *p_total_speed, uint32_t *p_zero)
{
	uint16_t x_speed = (uint16_t)*p_x_speed;
	uint16_t y_speed = (uint16_t)*p_y_speed;
	uint16_t total_speed = (uint16_t)*p_total_speed;
	uint32_t zero = *p_zero;
	uint8_t t1 = 0;
	uint16_t t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	total_speed = (uint16_t)((total_speed & ~0xFFu) | io_read8(object_b + 0x60u));
	t1 = total_speed & 0xC0u;
	total_speed = (uint16_t)((total_speed & ~0xFFu) | t1);
	if (t1 != 0u)
	{
		t2 = io_read16(object_a + 0x3Cu);
		t3 = io_read16(object_b + 0x3Cu);
		x_speed = (uint16_t)(t3 - t2);
		if (t3 < t2)
			x_speed = (uint16_t)(0u - x_speed);
		t4 = io_read16(object_a + 0x3Eu);
		t5 = io_read16(object_b + 0x3Eu);
		y_speed = (uint16_t)(t5 - t4);
		if (t5 < t4)
			y_speed = (uint16_t)(0u - y_speed);
		total_speed = (uint16_t)(x_speed + y_speed);
		zero = (uint8_t)r76 == 0u;
		r79 = x_speed;
		r82 = y_speed;
	}
	else
	{
		zero = 0u == 0u;
		*p_speed_flag = 0u;
		r76 = 0u;
	}
	*p_x_speed = (*p_x_speed & 0xFFFF0000u) | x_speed;
	*p_y_speed = (*p_y_speed & 0xFFFF0000u) | y_speed;
	*p_total_speed = (*p_total_speed & 0xFFFF0000u) | total_speed;
	*p_zero = zero;
}

/* Looks up a table address from a small dispatch table indexed by a signed byte at offset 0x12 of the
   object. */
void lookup_sprite_table(uint32_t object, uint32_t *p_table_address, uint32_t *p_lookup_result, uint32_t *p_zero)
{
	uint32_t zero = *p_zero;
	uint32_t lookup_result = 0;

	lookup_result = TABLE32(ram_addresses_0146ac, (uint32_t)(int16_t)((uint32_t)(int8_t)io_read8(object + 0x12u) << 2));
	zero = lookup_result == 0u;
	*p_table_address = lookup_result;
	*p_lookup_result = lookup_result;
	*p_zero = zero;
}

/* Reads the four sprite slots and returns a bitmask of those that are enabled and have the given
   attribute bit set. */
uint32_t read_sprite_slot_flags(void)
{
	uint32_t a6 = 0, d7 = 0;

	d7 = 0u;
	a6 = SPRITE_RAM + 0x1C80u;
	if ((io_read8(SPRITES_181CE0) & 0x40u) != 0u && (io_read8(a6 + 3u) & 0x10u) != 0u)
		d7 |= 1u;
	a6 = SPRITE_RAM + 0x1F80u;
	if ((io_read8(SPRITES_181FE0) & 0x40u) != 0u && (io_read8(a6 + 3u) & 0x10u) != 0u)
		d7 |= 2u;
	a6 = SPRITE_RAM + 0x2280u;
	if ((io_read8(SPRITES_1822E0) & 0x40u) != 0u && (io_read8(a6 + 3u) & 0x10u) != 0u)
		d7 |= 4u;
	a6 = SPRITE_RAM + 0x2580u;
	if ((io_read8(SPRITES_1825E0) & 0x40u) != 0u && (io_read8(a6 + 3u) & 0x10u) != 0u)
		d7 |= 8u;
	return d7;
}

/* Copies the source object's data block, byte by byte, into a destination object at the given offset. */
void copy_object_data(uint16_t offset, uint32_t source_object)
{
	uint16_t count = 0;
	uint32_t a6 = 0;
	uint16_t t1 = 0;

	count = (uint16_t)(mem_read8(source_object + 0x21u) - 1u);
	a6 = source_object;
	do
	{
		mem_write8(a6 + offset, mem_read8(source_object + offset));
		t1 = count - 1u;
		count = t1;
		a6 += 0x80u;
	} while (t1 != 0xFFFFu);
}

/* Unused: Copies the source object's data block, word by word, into a destination object at the given
   offset. */
void unreached_014746(uint16_t offset, uint32_t source_object)
{
	uint16_t count = 0;
	uint32_t a6 = 0;
	uint16_t t1 = 0;

	count = (uint16_t)(mem_read8(source_object + 0x21u) - 1u);
	a6 = source_object;
	do
	{
		mem_write16(a6 + (int16_t)offset, mem_read16(source_object + (int16_t)offset));
		t1 = count - 1u;
		count = t1;
		a6 += 0x80u;
	} while (t1 != 0xFFFFu);
}

/* Unused: Computes the angle from the entity to the target and writes the Y component into the entity's
   direction byte. */
void unreached_014760(uint32_t entity, uint32_t target)
{
	uint32_t turret = 0;

	turret = entity;
	aim_turret_at_object(entity, turret, target);
}

/* Computes the angle from the object to the target and writes the Y component into the turret's
   direction byte. */
void aim_turret_at_object(uint32_t object, uint32_t turret, uint32_t target)
{
	uint32_t d7 = 0, ignored = 0, x_component = 0;

	x_component = (uint16_t)(mem_read16(target + 0x3Cu) - io_read16(object + 0x3Cu));
	d7 = (uint16_t)(mem_read16(target + 0x3Eu) - io_read16(object + 0x3Eu));
	compute_sprite_angle_quadrant(&ignored, &x_component, &d7);
	io_write8(turret + 0x27u, d7);
}

/* Unused: Computes the angle and direction vector from a screen offset to the target position and stores
   the facing byte on the entity. */
void unreached_01477c(uint32_t entity, uint32_t target)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, sprite_object = 0;

	sprite_object = entity;
	compute_sprite_facing_from_offset(entity, sprite_object, target, &ignored, &ignored_2, &ignored_3);
}

/* Computes the angle and direction vector from a screen offset to a target position and stores the
   facing byte on the sprite. */
void compute_sprite_facing_from_offset(uint32_t screen_position, uint32_t sprite_object, uint32_t target_position, uint32_t *p_combined_angle, uint32_t *p_x_component, uint32_t *p_y_component)
{
	uint32_t combined_angle = 0, x_component = 0, y_component = 0;

	x_component = (uint16_t)(mem_read16(target_position + 0x3Cu) - io_read16(screen_position + 0x3Cu));
	y_component = (uint16_t)(mem_read16(target_position + 0x3Eu) - io_read16(screen_position + 0x3Eu));
	compute_sprite_angle_quadrant(&combined_angle, &x_component, &y_component);
	io_write8(sprite_object + 0x28u, y_component);
	*p_combined_angle = (*p_combined_angle & 0xFFFF0000u) | (combined_angle & 0xFFFFu);
	*p_x_component = (*p_x_component & 0xFFFF0000u) | (x_component & 0xFFFFu);
	*p_y_component = (*p_y_component & 0xFFFF0000u) | (y_component & 0xFFFFu);
}

/* Halves the X and Y components, adjusts the angle index for the correct quadrant, and stores the result
   back. */
void compute_sprite_angle_quadrant(uint32_t *p_combined_angle, uint32_t *p_x_component, uint32_t *p_y_component)
{
	uint32_t x_component = *p_x_component;
	uint32_t y_component = *p_y_component;
	uint32_t combined_angle = 0;

	x_component = (uint16_t)((int16_t)x_component >> 1);
	y_component = (uint16_t)((int16_t)y_component >> 1);
	if ((int16_t)x_component < 0)
	{
		if ((int16_t)y_component < 0)
		{
			x_component = (uint16_t)(0u - x_component);
			y_component = (uint16_t)(0u - y_component);
			normalize_angle_pair(&combined_angle, &x_component, &y_component);
			y_component = (y_component & ~0xFFu) | (uint8_t)(y_component - 0x80u);
		}
		else
		{
			x_component = (uint16_t)(0u - x_component);
			normalize_angle_pair(&combined_angle, &x_component, &y_component);
			y_component = (y_component & ~0xFFu) | (uint8_t)(0u - y_component);
		}
	}
	else if ((int16_t)y_component < 0)
	{
		y_component = (uint16_t)(0u - y_component);
		normalize_angle_pair(&combined_angle, &x_component, &y_component);
		y_component = (y_component & ~0xFFu) | (uint8_t)(0u - y_component);
		y_component = (y_component & ~0xFFu) | (uint8_t)(y_component - 0x80u);
	}
	else
		normalize_angle_pair(&combined_angle, &x_component, &y_component);
	*p_combined_angle = (*p_combined_angle & 0xFFFF0000u) | (combined_angle & 0xFFFFu);
	*p_x_component = (*p_x_component & 0xFFFF0000u) | (x_component & 0xFFFFu);
	*p_y_component = (*p_y_component & 0xFFFF0000u) | (y_component & 0xFFFFu);
}

/* Combines two angle values by OR-ing them, normalizes the result to a power of two, and looks up the
   angle table for the combined index. */
void normalize_angle_pair(uint32_t *p_combined_angle, uint32_t *p_base_angle, uint32_t *p_angle_index)
{
	uint16_t base_angle = (uint16_t)*p_base_angle;
	uint16_t angle_index = (uint16_t)*p_angle_index;
	uint16_t combined_angle = 0;
	uint16_t t1 = 0;

	combined_angle = angle_index | base_angle;
	for (;;)
	{
		t1 = combined_angle & 0xF0u;
		combined_angle = t1;
		if (t1 == 0u)
			break;
		combined_angle = combined_angle >> 1;
		base_angle = base_angle >> 1;
		angle_index = angle_index >> 1;
	}
	base_angle = (uint16_t)((uint32_t)base_angle << 4);
	angle_index = angle_table[(angle_index + base_angle) & 0xFFu];
	r79 = combined_angle;
	r82 = base_angle;
	*p_combined_angle = (*p_combined_angle & 0xFFFF0000u) | combined_angle;
	*p_base_angle = (*p_base_angle & 0xFFFF0000u) | base_angle;
	*p_angle_index = (*p_angle_index & 0xFFFF0000u) | angle_index;
}

/* Reads the sprite's direction and speed, sets its direction vector, and returns the speed through the
   result pointer. */
void set_sprite_direction_from_speed(uint32_t sprite_object, uint32_t *p_speed, uint32_t *p_direction)
{
	uint8_t direction_2 = 0;
	uint16_t d5 = 0;
	uint32_t a4 = 0;

	a4 = sprite_object;
	direction_2 = io_read8(a4 + 0x26u);
	d5 = io_read16(a4 + 0x76u);
	r79 = d5;
	*p_direction = set_sprite_direction_vector(direction_2, d5, a4);
	*p_speed = (*p_speed & 0xFFFF0000u) | d5;
}

/* Computes the direction vector for a given angle and speed and writes the X and Y components into the
   object's position registers. */
uint32_t set_sprite_direction_vector(uint8_t direction, uint16_t speed, uint32_t object)
{
	uint32_t d6 = 0, ignored = 0, y_component = 0;

	speed = (uint16_t)((speed & ~0xFFu) | (r79 & 0xFFu));
	compute_direction_vector(direction, speed, &d6, &y_component, &ignored);
	r82 = d6;
	r84 = d6;
	io_write16(object + 0x78u, (d6 & ~0xFFu) | (r82 & 0xFFu));
	io_write16(object + 0x7Cu, y_component);
	return d6;
}

/* Looks up a direction vector scaled by speed, stores the x and y components, and returns a pointer to
   the vector's y entry. */
void compute_direction_vector(uint16_t direction, uint16_t speed, uint32_t *p_x_component, uint32_t *p_y_component, uint32_t *p_vector_table_ptr)
{
	uint32_t vector_table_ptr = 0, x_component = 0;

	direction = (uint16_t)((direction & 0xFFu) << 2);
	vector_table_ptr = direction_vectors_ADDRESS + direction;
	x_component = DATA16(vector_table_ptr);
	vector_table_ptr += 2u;
	x_component = (int32_t)((uint32_t)(int16_t)x_component * (int16_t)speed) >> 8;
	*p_y_component = (int32_t)((uint32_t)(int16_t)(0u - DATA16(vector_table_ptr)) * (int16_t)speed) >> 8;
	r76 = direction;
	*p_x_component = x_component;
	*p_vector_table_ptr = vector_table_ptr;
}

/* Unused: Clears six word fields in the object, zeroing out the offsets at 0x22 and 0x76 through 0x7E. */
void unreached_014930(uint32_t object)
{
	mem_write16(object + 0x22u, 0u);
	mem_write16(object + 0x76u, 0u);
	mem_write16(object + 0x7Au, 0u);
	mem_write16(object + 0x78u, 0u);
	mem_write16(object + 0x7Eu, 0u);
	mem_write16(object + 0x7Cu, 0u);
}

/* Unused: Clamps the sprite's X position toward a target within a range defined by the object's range
   fields, then writes the result back. */
void unreached_014d42(uint32_t sprite_object)
{
	uint8_t range_size = 0, range_start = 0, target = 0;
	uint32_t a4 = 0, d0 = 0;

	a4 = sprite_object;
	d0 = mem_read8(a4 + 0x26u);
	target = mem_read8(a4 + 0x27u);
	range_start = mem_read8(a4 + 0x2Cu);
	range_size = mem_read8(a4 + 0x2Du);
	r70 = mem_read8(a4 + 0x29u);
	d0 = clamp_sprite_to_range(d0, target, range_start, range_size);
	if ((uint8_t)d0 == mem_read8(a4 + 0x26u))
	{
		mem_write8(a4 + 0x26u, d0);
		return;
	}
	mem_write8(a4 + 0x26u, d0);
}

/* Clamps a position toward a target with a zero range, returning the clamped value and the range start. */
void clamp_sprite_position_zero_range(uint8_t target, uint32_t *p_current_position, uint32_t *p_range_start)
{
	uint32_t current_position = *p_current_position;
	uint8_t range_size = 0, range_start = 0;

	range_start = 0u;
	range_size = 0u;
	current_position = clamp_sprite_to_range(current_position, target, range_start, range_size);
	*p_current_position = (*p_current_position & 0xFFFF0000u) | (current_position & 0xFFFFu);
	*p_range_start = (*p_range_start & 0xFFFFFF00u) | range_start;
}

/* Clamps a position toward a target with a step limit, then snaps it to the nearest edge of a defined
   range when the range check is active. */
uint32_t clamp_sprite_to_range(uint32_t current_pos, uint8_t target, uint16_t range_start, uint8_t range_size)
{
	uint8_t d1 = 0, d2 = 0, d5 = 0, d7 = 0;
	uint32_t d1_2 = 0;
	uint8_t t1 = 0;

	t1 = target;
	d1 = (uint8_t)(t1 - current_pos);
	r67 = d1;
	if (t1 == current_pos)
		return current_pos;
	if ((int8_t)d1 >= 0)
	{
		d7 = (uint8_t)d1;
		if (d7 <= (uint8_t)r70)
			r70 = d7;
		current_pos = (uint8_t)(current_pos + r70);
	}
	else
	{
		d1 = (uint8_t)(0u - d1);
		r67 = d1;
		d7 = (uint8_t)d1;
		if (d7 <= (uint8_t)r70)
			r70 = d7;
		d2 = (uint8_t)(0u - r70);
		current_pos = (uint8_t)(current_pos + d2);
		r70 = (uint8_t)(0u - d2);
	}
	if (range_size != 0u)
	{
		d5 = range_size >> 1;
		d1_2 = (uint8_t)(range_start + d5);
		d1_2 = absolute_byte_difference((uint8_t)current_pos, d1_2);
		r67 = d1_2 & 0xFFu;
		if (d5 < r67)
		{
			d1_2 = range_start;
			d1_2 = absolute_byte_difference((uint8_t)current_pos, d1_2);
			d2 = (uint8_t)d1_2;
			r70 = d2;
			d1_2 = (uint8_t)(range_start + range_size);
			d1_2 = absolute_byte_difference((uint8_t)current_pos, d1_2);
			r67 = d1_2 & 0xFFu;
			if (d2 < r67)
				current_pos = range_start;
			else
			{
				current_pos = range_start;
				current_pos = (uint8_t)(current_pos + range_size);
			}
		}
	}
	return current_pos;
}

/* Returns the absolute difference between two byte values, computing the magnitude regardless of which
   is larger. */
uint32_t absolute_byte_difference(uint8_t first_value, uint32_t second_value)
{
	uint8_t t1 = 0;

	t1 = second_value - first_value;
	second_value = t1;
	if ((int8_t)t1 < 0)
		second_value = (uint8_t)(0u - second_value);
	return second_value;
}

/* Looks up the current wave state index in a command table and dispatches to the matching handler to
   clear the display, tick the wave, run a script command, or reset the buffer. */
void dispatch_wave_state_command(void)
{
	uint32_t jump_target = 0;

	jump_target = code_table_0179e8[unk_104005];
	switch (jump_target)
	{
	case clear_display_for_stage_ADDRESS:
		clear_display_for_stage();
		return;
	case clear_sprites_and_queue_sound_ADDRESS:
		clear_sprites_and_queue_sound();
		return;
	case apply_video_layer_settings_ADDRESS:
		apply_video_layer_settings();
		return;
	case reset_sound_command_state_ADDRESS:
		reset_sound_command_state();
		return;
	case tick_wave_state_ADDRESS:
		tick_wave_state();
		return;
	case run_wave_command_ADDRESS:
		run_wave_command();
		return;
	case run_wave_script_command_ADDRESS:
		run_wave_script_command();
		return;
	case run_wave_mode_handler_ADDRESS:
		run_wave_mode_handler();
		return;
	case dispatch_wave_command_table_one_ADDRESS:
		dispatch_wave_command_table_one();
		return;
	case dispatch_wave_command_table_two_ADDRESS:
		dispatch_wave_command_table_two();
		return;
	case dispatch_wave_editor_command_ADDRESS:
		dispatch_wave_editor_command();
		return;
	case dispatch_wave_editor_command_alt_ADDRESS:
		dispatch_wave_editor_command_alt();
		return;
	case reset_wave_buffer_pointer_ADDRESS:
		reset_wave_buffer_pointer();
		return;
	}
}

/* Clears the entire display, resets the scroll state and tile layers, and plays a sound to prepare for a
   new stage or scene. */
void clear_display_for_stage(void)
{
	uint8_t d6 = 0, sound_byte = 0;
	uint32_t d7 = 0, ignored = 0, ignored_2 = 0;

	if (unk_104136 != 0u)
		return;
	unk_104005++;
	d6 = unk_104391;
	unk_104391 = 0xFFu;
	sound_byte = 0xF9u;
	send_sound_command_byte(sound_byte);
	unk_104391 = d6;
	d7 = clear_all_display_ram();
	clear_scroll_layer_tiles((uint16_t)d7);
	init_scroll_state(&ignored, &ignored_2);
}

/* Increments frame counters, fills sprite RAM with zeros, and queues a sound command through the wave
   buffer. */
void clear_sprites_and_queue_sound(void)
{
	uint16_t value = 0;

	unk_104005++;
	fill_sprite_ram_zeros();
	unk_104136++;
	value = 7u;
	advance_wave_buffer(value);
}

/* Writes priority and tile configuration registers to set up the display layers, running once while a
   flag is clear. */
void apply_video_layer_settings(void)
{
	if (unk_104136 == 0u)
	{
		io_write8(PRIORITY_5C0709, 0x34u);
		io_write8(PRIORITY_5C0707, 0x2Cu);
		io_write8(TILES_603B00, 0x10u);
		io_write8(TILES_603E00, 0x32u);
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x25u);
		unk_104005++;
	}
}

/* Reads dip switch settings, increments a counter byte, sets a flag, clears several state variables, and
   calls an empty placeholder. */
void reset_sound_command_state(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	read_dip_switch_settings(&ignored, &ignored_2);
	unk_104002 = (unk_104002 & 0xFF00u) | ((uint8_t)unk_104002 + 1u & 0xFFu);
	unk_1061A3 = 1u;
	unk_104004 = 0u;
	unk_104005 = 0u;
	unk_104006 = 0u;
	unk_104007 = 0u;
	skip_wave_command();
}

/* An empty function that does nothing, present as a stub in the video setup area. */
void skip_wave_command(void)
{
}

/* Unused: Copies a table of 32-bit entries from program data into a work RAM buffer, transferring 32
   longs in a loop. */
void unreached_017ab0(void)
{
	uint16_t count = 0;
	uint32_t a1 = 0, a2 = 0;
	uint16_t t2 = 0;
	uint32_t t1 = 0;

	a1 = unk_104380_ADDRESS;
	a2 = data_019a52_ADDRESS;
	count = 0x1Fu;
	do
	{
		t1 = a1;
		a1 += 4u;
		mem_write32(t1, DATA32(a2));
		t2 = count - 1u;
		count = t2;
		a2 += 4u;
	} while (t2 != 0xFFFFu);
}

/* Computes a masked value, then looks up the current wave state index in the command table and
   dispatches to the matching handler, as for the plain dispatch but with an extra mask step. */
void dispatch_wave_state_with_mask(void)
{
	uint32_t jump_target = 0;

	compute_masked_value();
	jump_target = code_table_017aea[unk_104005];
	switch (jump_target)
	{
	case clear_display_for_stage_ADDRESS:
		clear_display_for_stage();
		return;
	case clear_sprites_and_queue_sound_ADDRESS:
		clear_sprites_and_queue_sound();
		return;
	case apply_video_layer_settings_ADDRESS:
		apply_video_layer_settings();
		return;
	case reset_sound_command_state_ADDRESS:
		reset_sound_command_state();
		return;
	case tick_wave_state_ADDRESS:
		tick_wave_state();
		return;
	case run_wave_command_ADDRESS:
		run_wave_command();
		return;
	case run_wave_script_command_ADDRESS:
		run_wave_script_command();
		return;
	case run_wave_mode_handler_ADDRESS:
		run_wave_mode_handler();
		return;
	case dispatch_wave_command_table_one_ADDRESS:
		dispatch_wave_command_table_one();
		return;
	case dispatch_wave_command_table_two_ADDRESS:
		dispatch_wave_command_table_two();
		return;
	case dispatch_wave_editor_command_ADDRESS:
		dispatch_wave_editor_command();
		return;
	case dispatch_wave_editor_command_alt_ADDRESS:
		dispatch_wave_editor_command_alt();
		return;
	case reset_wave_buffer_pointer_ADDRESS:
		reset_wave_buffer_pointer();
		return;
	}
}

/* Computes a masked result by XORing a stored value with a byte and then ANDing with the same byte,
   storing the outcome. */
void compute_masked_value(void)
{
	uint8_t d0 = 0;

	d0 = unk_104058;
	unk_1061A4 = (unk_10405C ^ d0) & d0;
}

/* Dispatches the wave state machine: sets up the stage wave and palette, dispatches a sound command
   tick, or advances the wave sequence depending on the current state. */
void tick_wave_state(void)
{
	switch (unk_104007)
	{
	case 1:
		setup_stage_wave_and_palette();
		return;
	case 2:
		dispatch_sound_command_tick();
		return;
	case 0:
		advance_wave_counter_and_buffer();
		return;
	}
}

/* Resets the stage counters, loads the palette from its record, enqueues the wave data entries and a
   sound command, and sets up the initial wave buffer pointer. */
void setup_stage_wave_and_palette(void)
{
	uint8_t value_2 = 0;
	uint16_t d7 = 0, value = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, record = 0;

	if (unk_104136 != 0u)
		return;
	unk_104004 = 0u;
	unk_104006 = 0u;
	unk_104007++;
	record = palette_record_00e19a_ADDRESS;
	copy_palette_from_record(record, &ignored, &ignored_2, &ignored_3);
	value = 0x1927u;
	advance_wave_buffer(value);
	value = 0x1928u;
	advance_wave_buffer(value);
	value = 0x192Au;
	advance_wave_buffer(value);
	value = 0x192Cu;
	advance_wave_buffer(value);
	value = 0x192Eu;
	advance_wave_buffer(value);
	value = 0x1930u;
	advance_wave_buffer(value);
	value = 0x1932u;
	advance_wave_buffer(value);
	value = 0x1934u;
	advance_wave_buffer(value);
	value = 0x1936u;
	advance_wave_buffer(value);
	value_2 = 0xFAu;
	if (unk_104394 != 0u)
		value_2 = 0xFBu;
	enqueue_sound_byte(value_2);
	value_2 = 0xF9u;
	enqueue_sound_byte(value_2);
	d7 = unk_1061A3;
	d7 = (uint16_t)(((uint8_t)((uint32_t)d7 << 1) + 0x27u) | 0x1900u);
	advance_wave_buffer(d7);
}

/* Dispatches a sound command based on the lower bits of a state variable: sends a countdown command,
   advances a wave sequence, or stores a value depending on the mode. */
void dispatch_sound_command_tick(void)
{
	uint8_t d0 = 0;

	d0 = unk_1061A4 & 0x1Cu;
	if ((d0 & 0x10u) != 0u)
	{
		unk_104005 = unk_1061A3;
		unk_104007 = 0u;
		return;
	}
	switch (d0 & 0xCu)
	{
	case 0:
	case 12:
		skip_wave_command();
		return;
	case 4:
		send_countdown_sound_command();
		return;
	case 8:
		advance_wave_command_sequence();
		return;
	}
}

/* Decrements a countdown timer and sends a sound command pair each tick, resetting the timer to eight
   when it reaches one. */
void send_countdown_sound_command(void)
{
	uint8_t command_value = 0;
	uint8_t t1 = 0;

	command_value = unk_1061A3;
	t1 = unk_1061A3;
	unk_1061A3 = t1 - 1u;
	if (t1 != 1u)
	{
		send_sound_command_pair(command_value);
		return;
	}
	unk_1061A3 = 8u;
	send_sound_command_pair(command_value);
}

/* Reads the next value from a cycling counter, sends it as a sound command pair, and wraps the counter
   back to one after reaching nine. */
void advance_wave_command_sequence(void)
{
	uint8_t command_value = 0;

	command_value = unk_1061A3;
	unk_1061A3++;
	if (unk_1061A3 != 9u)
	{
		send_sound_command_pair(command_value);
		return;
	}
	unk_1061A3 = 1u;
	send_sound_command_pair(command_value);
}

/* Sends two sound commands through the wave buffer, each combining the command value with fixed high
   bytes and a global parameter. */
void send_sound_command_pair(uint16_t command_value)
{
	command_value = (uint16_t)command_value;
	command_value = (uint16_t)(((uint8_t)((uint32_t)command_value << 1) + 0x26u) | 0x1900u);
	advance_wave_buffer(command_value);
	command_value = (uint16_t)((command_value & ~0xFFu) | unk_1061A3);
	command_value = (uint16_t)((((command_value & ~0xFFu) | (uint8_t)((uint32_t)command_value << 1)) + 0x27u) | 0x1900u);
	advance_wave_buffer(command_value);
}

/* Dispatches the current wave command opcode to the matching handler, or returns early when the wave is
   busy. */
void run_wave_command(void)
{
	uint32_t jump_target = 0;

	if (unk_104136 != 0u)
	{
		skip_wave_command();
		return;
	}
	jump_target = code_table_017c8c[unk_104007];
	switch (jump_target)
	{
	case advance_wave_counter_and_buffer_ADDRESS:
		advance_wave_counter_and_buffer();
		return;
	case bump_wave_tick_counter_ADDRESS:
		bump_wave_tick_counter();
		return;
	case copy_font_table_ADDRESS:
		copy_font_table();
		return;
	case start_wave_loop_ADDRESS:
		start_wave_loop();
		return;
	case run_font_decode_commands_ADDRESS:
		run_font_decode_commands();
		return;
	case reset_wave_playback_ADDRESS:
		reset_wave_playback();
		return;
	case run_font_decode_script_ADDRESS:
		run_font_decode_script();
		return;
	case check_wave_table_change_ADDRESS:
		check_wave_table_change();
		return;
	case process_wave_control_byte_ADDRESS:
		process_wave_control_byte();
		return;
	case copy_wave_table_and_reset_ADDRESS:
		copy_wave_table_and_reset();
		return;
	case set_wave_stop_flag_ADDRESS:
		set_wave_stop_flag();
		return;
	case trigger_wave_stop_ADDRESS:
		trigger_wave_stop();
		return;
	case advance_wave_position_ADDRESS:
		advance_wave_position();
		return;
	case set_score_flag_ADDRESS:
		set_score_flag();
		return;
	case reset_wave_sequence_ADDRESS:
		reset_wave_sequence();
		return;
	case load_wave_palette_one_ADDRESS:
		load_wave_palette_one();
		return;
	case clear_score_flags_ADDRESS:
		clear_score_flags();
		return;
	case load_wave_palette_two_ADDRESS:
		load_wave_palette_two();
		return;
	case load_wave_palette_three_ADDRESS:
		load_wave_palette_three();
		return;
	case update_dip_switch_tile_display_ADDRESS:
		update_dip_switch_tile_display();
		return;
	case load_wave_palette_four_ADDRESS:
		load_wave_palette_four();
		return;
	case update_wave_state_ADDRESS:
		update_wave_state();
		return;
	}
}

/* Increments two wave counters and writes a value of seven into the wave buffer. */
void advance_wave_counter_and_buffer(void)
{
	uint16_t value = 0;

	unk_104136++;
	value = 7u;
	advance_wave_buffer(value);
	unk_104007++;
}

/* Increments a frame or tick counter and clears a related state flag. */
void bump_wave_tick_counter(void)
{
	unk_104007++;
	unk_106202 = 0u;
}

/* Copies a block of 31 longwords from a source table to a destination buffer, advancing a running
   counter each time. */
void copy_font_table(void)
{
	uint16_t count = 0;
	uint32_t a0 = 0, a1 = 0;
	uint16_t t2 = 0;
	uint32_t t1 = 0;

	unk_104007++;
	a0 = unk_104380_ADDRESS;
	a1 = unk_106400_ADDRESS;
	count = 0x1Fu;
	do
	{
		t1 = a1;
		a1 += 4u;
		mem_write32(t1, mem_read32(a0));
		t2 = count - 1u;
		count = t2;
		a0 += 4u;
	} while (t2 != 0xFFFFu);
}

/* Starts the wave loop by writing a base value into the wave buffer, resetting the wave index, and
   advancing from it. */
void start_wave_loop(void)
{
	uint8_t wave_index = 0;
	uint16_t value = 0;

	unk_104007++;
	unk_1061A5 = 0u;
	value = 0x1940u;
	advance_wave_buffer(value);
	wave_index = unk_1061A5;
	advance_wave_from_index(wave_index);
}

/* Runs the font rendering command list by dispatching each command to the appropriate font decode,
   clear, or buffer routine, then advances the wave buffer with the result. */
void run_font_decode_commands(void)
{
	uint8_t d1 = 0;
	uint16_t count = 0, d2 = 0, d3 = 0, value = 0;
	uint32_t a2 = 0, a3 = 0, a4 = 0, a6 = 0;
	uint16_t t1 = 0;
	uint32_t jump_target = 0;

	run_test_mode_command();
	count = 8u;
	a6 = unk_106400_ADDRESS;
	a4 = data_019070_ADDRESS;
	do
	{
		a3 = DATA32(a4);
		a2 = mem_read32(a3);
		a3 += 4u;
		d3 = mem_read16(a3);
		d1 = 0x60u;
		d2 = unk_106400((uint32_t)(int16_t)d3);
		a4 += 4u;
		a3 += 2u;
		if (d2 != TABLE8(data_019a52, (uint32_t)(int16_t)d3))
			d1 = 0x20u;
		d2 = (uint16_t)d2;
		jump_target = mem_read32(a3);
		switch (jump_target)
		{
		case draw_single_font_char_ADDRESS:
			draw_single_font_char(d1, (uint8_t)d2, a2);
			break;
		case draw_extended_font_char_ADDRESS:
			draw_extended_font_char(d1, (uint8_t)d2, a2);
			break;
		case draw_indexed_font_char_ADDRESS:
			draw_indexed_font_char(d1, d2, a2);
			break;
		case clear_font_state_ADDRESS:
			clear_font_state();
			break;
		case draw_conditional_font_char_ADDRESS:
			draw_conditional_font_char(d1, (uint8_t)d2, a2);
			break;
		case decode_font_set_ADDRESS:
			decode_font_set(d1, (uint8_t)d2, a2);
			break;
		case decode_font_set_two_ADDRESS:
			decode_font_set_two(d1, (uint8_t)d2, a2);
			break;
		case reset_text_buffer_ADDRESS:
			reset_text_buffer();
			break;
		case decode_font_by_variant_ADDRESS:
			decode_font_by_variant(d1, (uint8_t)d2, a2);
			break;
		case clear_wave_state_ADDRESS:
			clear_wave_state();
			break;
		case decode_font_and_append_char_and_byte_ADDRESS:
			decode_font_and_append_char_and_byte(d1, (uint8_t)d2, a2);
			break;
		case build_waveform_entry_ADDRESS:
			build_waveform_entry(d1, a2);
			break;
		case build_waveform_entry_b_ADDRESS:
			build_waveform_entry_b(d1, a2);
			break;
		}
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	value = 0x1998u;
	if (unk_1061A5 >= 9u)
		value = 0x1918u;
	advance_wave_buffer(value);
}

/* Decodes a font character into the destination buffer using a table chosen by the mode, then writes the
   colour and mode as a two-byte pair after it. */
void draw_single_font_char(uint8_t colour, uint8_t mode, uint32_t destination)
{
	uint32_t source = 0;

	source = data_019120_ADDRESS;
	if (mode == 1u)
		source = data_019132_ADDRESS;
	destination = decode_font_encoding(colour, destination, source);
	destination -= 0xEu;
	mem_write8(destination, colour);
	mem_write8(destination + 1u, mode);
}

/* Decodes a font character using tables selected by mode, optionally expanding nibbles and checking a
   secondary flag to choose between two encoding paths. */
void draw_extended_font_char(uint8_t colour, uint8_t mode, uint32_t destination)
{
	uint32_t source = 0;

	source = data_019144_ADDRESS;
	if (mode != 3u)
	{
		source = data_01916c_ADDRESS;
		destination = decode_font_encoding(colour, destination, source);
		destination -= 0x14u;
		source = 0x10641Bu;
		destination = expand_font_nibbles(colour, destination, source);
		destination += 0x66u;
		source = data_01915a_ADDRESS;
		if (unk_106416 != 0xFFFFFFFFu)
		{
			source = data_01917e_ADDRESS;
			destination = decode_font_encoding(colour, destination, source);
			destination -= 0x14u;
			source = 0x106417u;
			expand_font_nibbles(colour, destination, source);
			return;
		}
	}
	decode_font_encoding(colour, destination, source);
}

/* Expands two 4-bit nibbles from each source byte into a colour-value and a pixel-value pair written as
   2-byte entries at the destination, substituting a blank value when a nibble is zero. */
uint32_t expand_font_nibbles(uint8_t colour, uint32_t destination, uint32_t source)
{
	uint8_t d3 = 0, d5 = 0;
	uint16_t count = 0;
	uint8_t t1 = 0, t2 = 0;
	uint16_t t3 = 0;

	d3 = 0u;
	count = 2u;
	do
	{
		t1 = mem_read8(source) >> 4;
		d5 = t1;
		if (t1 != 0u || d3 != 0u)
			d3 = 1u;
		else
			d5 = 0x10u;
		mem_write8(destination, colour);
		mem_write8(destination + 1u, d5);
		destination += 2u;
		t2 = mem_read8(source) & 0xFu;
		d5 = t2;
		source++;
		if (t2 != 0u || d3 != 0u)
			d3 = 1u;
		else
			d5 = 0x10u;
		mem_write8(destination, colour);
		mem_write8(destination + 1u, d5);
		destination += 2u;
		t3 = count - 1u;
		count = t3;
	} while (t3 != 0xFFFFu);
	return destination;
}

/* Looks up a font table by character index, decodes the font encoding into the destination, and writes a
   colour-paired marker byte after the decoded data. */
void draw_indexed_font_char(uint8_t colour, uint16_t char_index, uint32_t destination)
{
	uint32_t source = 0;

	source = data_017ed0[char_index & 0x3FFFu];
	destination = decode_font_encoding(colour, destination, source);
	destination -= 0x18u;
	mem_write8(destination, colour | 1u);
	mem_write8(destination + 1u, 0xFEu);
}

/* Clears the font rendering state and prepares the system for drawing text characters. */
void clear_font_state(void)
{
}

/* Unused: Looks up a font table entry by character index and decodes the font encoding into the
   destination buffer. */
void unreached_017e5a(uint8_t colour, uint16_t char_index, uint32_t destination)
{
	uint32_t source = 0;

	source = TABLE32(data_017ef0, (uint32_t)(int16_t)((uint32_t)char_index << 2));
	decode_font_encoding(colour, destination, source);
}

/* Decodes a font character into the destination using one of two tables selected by the mode value. */
void draw_conditional_font_char(uint8_t colour, uint8_t mode, uint32_t destination)
{
	uint32_t source = 0;

	source = data_019246_ADDRESS;
	if (mode == 0u)
	{
		decode_font_encoding(colour, destination, source);
		return;
	}
	source = data_019252_ADDRESS;
	decode_font_encoding(colour, destination, source);
}

/* Decodes a font encoding by choosing between two font tables based on the alternate flag, then calls
   decode_font_encoding. */
void decode_font_set(uint8_t colour, uint8_t alternate, uint32_t destination)
{
	uint32_t source = 0;

	source = data_01925e_ADDRESS;
	if (alternate != 0u)
	{
		decode_font_encoding(colour, destination, source);
		return;
	}
	source = data_019268_ADDRESS;
	decode_font_encoding(colour, destination, source);
}

/* Decodes a font encoding by choosing between two other font tables based on the alternate flag, then
   calls decode_font_encoding. */
void decode_font_set_two(uint8_t colour, uint8_t alternate, uint32_t destination)
{
	uint32_t source = 0;

	source = data_019272_ADDRESS;
	if (alternate != 0u)
	{
		decode_font_encoding(colour, destination, source);
		return;
	}
	source = data_019276_ADDRESS;
	decode_font_encoding(colour, destination, source);
}

/* Resets the text buffer pointers and counters to the beginning for a new drawing operation. */
void reset_text_buffer(void)
{
}

/* Unused: Decodes a font encoding with the alternate flag inverted compared to the other font-set
   functions, choosing between two font tables. */
void unreached_017ea2(uint8_t colour, uint8_t alternate, uint32_t destination)
{
	uint32_t source = 0;

	source = data_019272_ADDRESS;
	if ((uint8_t)alternate == 0u)
	{
		decode_font_encoding(colour, destination, source);
		return;
	}
	source = data_019276_ADDRESS;
	decode_font_encoding(colour, destination, source);
}

/* Decodes a font encoding by reading source bytes, writing colour-value and pixel-value pairs for digit
   characters, and following a 4-byte address pointer when a marker byte is encountered. */
uint32_t decode_font_encoding(uint8_t colour, uint32_t destination, uint32_t source)
{
	uint8_t d3 = 0;

	for (;;)
	{
		d3 = mem_read8(source);
		source++;
		if (d3 == 0x3Fu)
			break;
		if (d3 != 0x2Fu)
		{
			mem_write8(destination, colour);
			destination++;
			mem_write8(destination, d3 - 0x30u);
			destination++;
			continue;
		}
		destination = mem_read32(source);
		source += 4u;
	}
	return destination;
}

/* Runs one test-mode command by reading the command word and index, stepping wave indices or toggling
   display and scroll flags, advancing frame counters, or loading scroll parameters. */
void run_test_mode_command(void)
{
	uint8_t d1 = 0, d2 = 0;
	uint16_t d0 = 0;
	uint32_t a6 = 0, parameter_table = 0;
	uint8_t t1 = 0, t2 = 0;

	d0 = unk_1061A4;
	d1 = (uint8_t)d0;
	if (d0 == 0u)
	{
		finish_font_operation();
		return;
	}
	t1 = d0 & 0xCu;
	d0 = t1;
	if (t1 != 0u)
	{
		switch (d0)
		{
		case 4:
			wave_step_down();
			return;
		case 8:
			wave_step_up();
			return;
		case 0:
		case 12:
			finish_font_operation();
			return;
		}
	}
	d2 = 3u;
	if (unk_1061A5 >= 9u)
		d2 = 0x10u;
	t2 = d1 & d2;
	d1 = t2;
	if (t2 == 0u)
	{
		finish_font_operation();
		return;
	}
	a6 = unk_106400_ADDRESS;
	parameter_table = data_019a52_ADDRESS;
	switch (unk_1061A5)
	{
	case 0:
		cycle_font_direction(d1, a6);
		return;
	case 1:
		cycle_animation_frame(d1, a6);
		return;
	case 2:
		cycle_font_direction_two(d1, a6);
		return;
	case 3:
		cycle_font_direction_three(d1, a6);
		return;
	case 4:
		toggle_scroll_layer(a6);
		return;
	case 5:
		toggle_timer_a_flag(a6);
		return;
	case 6:
		toggle_display_flag_a(a6);
		return;
	case 7:
		toggle_display_flag_b(a6);
		return;
	case 8:
		toggle_display_flag_c(a6);
		return;
	case 10:
		advance_frame_counter_fast();
		return;
	case 11:
		advance_frame_counter_slow();
		return;
	case 9:
		load_scroll_parameters(parameter_table, a6);
		return;
	}
}

/* Decrements the wave index, wrapping to eleven at zero, and skips certain indices before advancing the
   wave buffer. */
void wave_step_down(void)
{
	uint8_t wave_index = 0;
	uint8_t t1 = 0;

	wave_index = unk_1061A5;
	t1 = unk_1061A5;
	unk_1061A5 = t1 - 1u;
	if (t1 == 0u)
		unk_1061A5 = 0xBu;
	if (unk_1061A5 == 3u)
	{
		unk_1061A5--;
		advance_wave_from_index(wave_index);
		return;
	}
	if (unk_1061A5 == 7u)
	{
		unk_1061A5--;
		advance_wave_from_index(wave_index);
		return;
	}
	if (unk_1061A5 == 8u)
	{
		unk_1061A5 -= 2u;
		advance_wave_from_index(wave_index);
		return;
	}
	advance_wave_from_index(wave_index);
}

/* Increments the wave index, wrapping to zero at twelve, and skips certain indices before advancing the
   wave buffer. */
void wave_step_up(void)
{
	uint8_t wave_index = 0;

	wave_index = unk_1061A5;
	unk_1061A5++;
	if (unk_1061A5 >= 0xCu)
		unk_1061A5 = 0u;
	if (unk_1061A5 == 3u)
	{
		unk_1061A5++;
		advance_wave_from_index(wave_index);
		return;
	}
	if (unk_1061A5 == 7u)
	{
		unk_1061A5 += 2u;
		advance_wave_from_index(wave_index);
		return;
	}
	if (unk_1061A5 == 8u)
	{
		unk_1061A5++;
		advance_wave_from_index(wave_index);
		return;
	}
	advance_wave_from_index(wave_index);
}

/* Finalizes the font rendering process and cleans up temporary buffers after text has been drawn. */
void finish_font_operation(void)
{
}

/* Decrements or increments a counter based on a direction flag, wrapping at 9 and 10, then calls
   finish_font_operation. */
void cycle_font_direction(uint8_t flags, uint32_t context)
{
	if ((flags & 1u) != 0u)
	{
		unk_106410--;
		if (unk_106410 != 0u)
		{
			finish_font_operation();
			return;
		}
		unk_106410 = 9u;
		return;
	}
	unk_106410++;
	if (unk_106410 < 0xAu)
	{
		finish_font_operation();
		return;
	}
	unk_106410 = 1u;
}

/* Steps the animation frame index forward or backward by one (wrapping at four) and loads the matching
   speed and offset from the table. */
void cycle_animation_frame(uint8_t direction_flag, uint32_t unused)
{
	uint16_t d0 = 0;
	uint8_t t1 = 0;

	if ((direction_flag & 1u) != 0u)
	{
		t1 = unk_106422;
		unk_106422 = t1 - 1u;
		if (t1 == 0u)
			unk_106422 = 3u;
	}
	else
	{
		unk_106422++;
		if (unk_106422 >= 4u)
			unk_106422 = 0u;
	}
	d0 = (uint16_t)((unk_106422 & 3u) << 3);
	unk_10641A = data_0180b4[d0 / 4u];
	unk_106416 = rom_0180B8[d0 / 4u];
}

/* Decrements or increments a second counter based on a direction flag, wrapping at 7 and 8, then calls
   finish_font_operation. */
void cycle_font_direction_two(uint8_t flags, uint32_t context)
{
	uint8_t t1 = 0;

	if ((flags & 1u) != 0u)
	{
		t1 = unk_106413;
		unk_106413 = t1 - 1u;
		if (t1 != 0u)
		{
			finish_font_operation();
			return;
		}
		unk_106413 = 7u;
		return;
	}
	unk_106413++;
	if (unk_106413 < 8u)
	{
		finish_font_operation();
		return;
	}
	unk_106413 = 0u;
}

/* Decrements or increments a third counter based on a direction flag, wrapping at 2 and 3, then updates
   colour and ROM table entries and calls finish_font_operation. */
void cycle_font_direction_three(uint8_t flags, uint32_t context)
{
	uint16_t d0 = 0;
	uint8_t t1 = 0;

	if ((flags & 1u) != 0u)
	{
		t1 = unk_106423;
		unk_106423 = t1 - 1u;
		if (t1 != 0u)
		{
			finish_font_operation();
			return;
		}
		unk_106423 = 2u;
		d0 = (uint16_t)((unk_106423 & 3u) << 1);
		unk_106412 = data_01814c[d0];
		unk_10641F = rom_01814D[d0];
		return;
	}
	unk_106423++;
	if (unk_106423 < 3u)
	{
		finish_font_operation();
		return;
	}
	unk_106423 = 0u;
	d0 = (uint16_t)((unk_106423 & 3u) << 1);
	unk_106412 = data_01814c[d0];
	unk_10641F = rom_01814D[d0];
}

/* Flips the scroll layer enable flag and applies it to the tile layer register. */
void toggle_scroll_layer(uint32_t unused_value)
{
	uint8_t enable_flag = 0;

	unk_10641E ^= 0xFFu;
	enable_flag = unk_10641E;
	set_scroll_layer_enable(enable_flag);
}

/* Sets or clears bit 0 of the scroll layer control byte and writes the result to the tile layer
   register. */
void set_scroll_layer_enable(uint8_t enable_flag)
{
	unk_1040A7 &= ~1u;
	unk_1040A7 |= enable_flag & 1u;
	io_write8(TILES_603D00, unk_1040A7);
}

/* Toggles the timer A active flag between zero and one. */
void toggle_timer_a_flag(uint32_t unused)
{
	unk_106414 ^= 1u;
}

/* Toggles display flag A by inverting all eight bits. */
void toggle_display_flag_a(uint32_t unused)
{
	unk_106411 ^= 0xFFu;
}

/* Toggles display flag B by inverting all eight bits. */
void toggle_display_flag_b(uint32_t unused)
{
	unk_106421 ^= 0xFFu;
}

/* Toggles display flag C by inverting all eight bits. */
void toggle_display_flag_c(uint32_t unused)
{
	unk_106420 ^= 0xFFu;
}

/* Increments a frame or animation counter by three per call. */
void advance_frame_counter_fast(void)
{
	unk_104007 += 3u;
}

/* Increments a frame or animation counter by one per call. */
void advance_frame_counter_slow(void)
{
	unk_104007++;
}

/* Reads scroll layer parameters from a table into global state and re-applies the scroll layer enable
   flag. */
void load_scroll_parameters(uint32_t parameter_table, uint32_t unused_value)
{
	uint8_t enable_flag = 0;

	AT32(unk_106410, -3) = mem_read32(parameter_table + 0x10u);
	AT32(unk_106414, -3) = mem_read32(parameter_table + 0x14u);
	AT32(unk_106416, -2) = mem_read32(parameter_table + 0x18u);
	AT32(unk_10641A, -2) = mem_read32(parameter_table + 0x1Cu);
	AT32(unk_106420, -3) = mem_read32(parameter_table + 0x20u);
	unk_106424 = mem_read32(parameter_table + 0x24u);
	unk_106428 = mem_read32(parameter_table + 0x28u);
	unk_10642C = mem_read32(parameter_table + 0x2Cu);
	enable_flag = unk_10641E;
	set_scroll_layer_enable(enable_flag);
}

/* Advances the wave buffer using two values from a data table at the given index. */
void advance_wave_from_index(uint8_t wave_index)
{
	uint32_t wave_table = 0;

	wave_table = data_0193c4_ADDRESS;
	advance_wave_from_table(wave_index, wave_table);
}

/* Reads two 16-bit values from the wave table at the given index and a global index, advancing the wave
   buffer for each. */
void advance_wave_from_table(uint8_t index, uint32_t wave_table)
{
	uint16_t value = 0;

	value = mem_read16(wave_table + (uint16_t)((uint32_t)index << 2));
	advance_wave_buffer(value);
	value = mem_read16(wave_table + 2u + (uint16_t)((uint32_t)unk_1061A5 << 2));
	advance_wave_buffer(value);
}

/* Dispatches on the wave command index and calls the matching handler to advance the sequence, copy
   fonts, reset playback, load palettes, or update wave state. */
void run_wave_script_command(void)
{
	uint32_t jump_target = 0;

	if (unk_104136 != 0u)
	{
		skip_wave_command();
		return;
	}
	jump_target = code_table_01821c[unk_104007];
	switch (jump_target)
	{
	case advance_wave_counter_and_buffer_ADDRESS:
		advance_wave_counter_and_buffer();
		return;
	case bump_wave_tick_counter_ADDRESS:
		bump_wave_tick_counter();
		return;
	case copy_font_table_ADDRESS:
		copy_font_table();
		return;
	case start_wave_loop_ADDRESS:
		start_wave_loop();
		return;
	case run_font_decode_commands_ADDRESS:
		run_font_decode_commands();
		return;
	case reset_wave_playback_ADDRESS:
		reset_wave_playback();
		return;
	case run_font_decode_script_ADDRESS:
		run_font_decode_script();
		return;
	case check_wave_table_change_ADDRESS:
		check_wave_table_change();
		return;
	case process_wave_control_byte_ADDRESS:
		process_wave_control_byte();
		return;
	case copy_wave_table_and_reset_ADDRESS:
		copy_wave_table_and_reset();
		return;
	case set_wave_stop_flag_ADDRESS:
		set_wave_stop_flag();
		return;
	case trigger_wave_stop_ADDRESS:
		trigger_wave_stop();
		return;
	case advance_wave_position_ADDRESS:
		advance_wave_position();
		return;
	case set_score_flag_ADDRESS:
		set_score_flag();
		return;
	case reset_wave_sequence_ADDRESS:
		reset_wave_sequence();
		return;
	case load_wave_palette_one_ADDRESS:
		load_wave_palette_one();
		return;
	case clear_score_flags_ADDRESS:
		clear_score_flags();
		return;
	case load_wave_palette_two_ADDRESS:
		load_wave_palette_two();
		return;
	case load_wave_palette_three_ADDRESS:
		load_wave_palette_three();
		return;
	case update_dip_switch_tile_display_ADDRESS:
		update_dip_switch_tile_display();
		return;
	case load_wave_palette_four_ADDRESS:
		load_wave_palette_four();
		return;
	case update_wave_state_ADDRESS:
		update_wave_state();
		return;
	}
}

/* Resets the wave playback state, writes a fixed value into the wave buffer, reloads the waveform fonts,
   and starts loading the first wave sample. */
void reset_wave_playback(void)
{
	uint8_t table_index = 0;
	uint16_t value = 0;

	unk_104007++;
	unk_1061A5 = 0u;
	value = 0x1941u;
	advance_wave_buffer(value);
	load_waveform_fonts();
	table_index = unk_1061A5;
	load_wave_sample_pair(table_index);
}

/* Runs the wave editor and font decoder commands from a data table, dispatching each entry to the
   matching font or waveform routine, then advances the wave buffer. */
void run_font_decode_script(void)
{
	uint8_t d1 = 0;
	uint16_t count = 0, d2 = 0, d3 = 0, value = 0;
	uint32_t a2 = 0, a3 = 0, a4 = 0, a6 = 0;
	uint16_t t1 = 0;
	uint32_t jump_target = 0;

	run_wave_editor_command();
	load_waveform_fonts();
	count = 4u;
	a6 = unk_106400_ADDRESS;
	a4 = data_01905c_ADDRESS;
	do
	{
		a3 = DATA32(a4);
		a2 = mem_read32(a3);
		a3 += 4u;
		d3 = mem_read16(a3);
		d1 = 0x60u;
		d2 = unk_106400((uint32_t)(int16_t)d3);
		a4 += 4u;
		a3 += 2u;
		if (d2 != TABLE8(data_019a52, (uint32_t)(int16_t)d3))
			d1 = 0x20u;
		d2 = (uint16_t)d2;
		jump_target = mem_read32(a3);
		switch (jump_target)
		{
		case draw_single_font_char_ADDRESS:
			draw_single_font_char(d1, (uint8_t)d2, a2);
			break;
		case draw_extended_font_char_ADDRESS:
			draw_extended_font_char(d1, (uint8_t)d2, a2);
			break;
		case draw_indexed_font_char_ADDRESS:
			draw_indexed_font_char(d1, d2, a2);
			break;
		case clear_font_state_ADDRESS:
			clear_font_state();
			break;
		case draw_conditional_font_char_ADDRESS:
			draw_conditional_font_char(d1, (uint8_t)d2, a2);
			break;
		case decode_font_set_ADDRESS:
			decode_font_set(d1, (uint8_t)d2, a2);
			break;
		case decode_font_set_two_ADDRESS:
			decode_font_set_two(d1, (uint8_t)d2, a2);
			break;
		case reset_text_buffer_ADDRESS:
			reset_text_buffer();
			break;
		case decode_font_by_variant_ADDRESS:
			decode_font_by_variant(d1, (uint8_t)d2, a2);
			break;
		case clear_wave_state_ADDRESS:
			clear_wave_state();
			break;
		case decode_font_and_append_char_and_byte_ADDRESS:
			decode_font_and_append_char_and_byte(d1, (uint8_t)d2, a2);
			break;
		case build_waveform_entry_ADDRESS:
			build_waveform_entry(d1, a2);
			break;
		case build_waveform_entry_b_ADDRESS:
			build_waveform_entry_b(d1, a2);
			break;
		}
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	value = 0x1998u;
	if (unk_1061A5 >= 5u)
		value = 0x1918u;
	advance_wave_buffer(value);
}

/* Selects a font data table by variant and decodes the font encoding for the given character to the
   destination. */
void decode_font_by_variant(uint8_t character, uint8_t variant, uint32_t destination)
{
	uint32_t source = 0;

	source = data_01927a_ADDRESS;
	if (variant == 0u)
	{
		decode_font_encoding(character, destination, source);
		return;
	}
	source = data_019280_ADDRESS;
	decode_font_encoding(character, destination, source);
}

/* Clears the wave sound state variables to zero. */
void clear_wave_state(void)
{
}

/* Unused: Selects a font data table by variant and decodes the font encoding for the given character,
   but returns early when a global flag is set. */
void unreached_0182e6(uint8_t character, uint8_t variant, uint32_t destination)
{
	uint32_t source = 0;

	if (unk_106400(0) != 0u)
		return;
	source = data_019284_ADDRESS;
	if ((uint8_t)variant == 0u)
	{
		decode_font_encoding(character, destination, source);
		return;
	}
	source = data_019290_ADDRESS;
	decode_font_encoding(character, destination, source);
}

/* Decodes the font encoding for the given character using the source selected by variant; for nonzero
   variants it appends the character and a global byte after the decoded data. */
void decode_font_and_append_char_and_byte(uint8_t character, uint8_t variant, uint32_t destination)
{
	uint8_t d4 = 0;
	uint32_t source = 0;

	if (unk_106400(0) != 0u || unk_106406 == 0u)
		return;
	source = data_01927a_ADDRESS;
	if (variant == 0u)
	{
		decode_font_encoding(character, destination, source);
		return;
	}
	source = data_019280_ADDRESS;
	destination = decode_font_encoding(character, destination, source);
	destination += 2u;
	d4 = unk_106401;
	mem_write8(destination, character);
	mem_write8(destination + 1u, d4);
}

/* Writes a waveform entry with its colour and two sample flags into the decoded font buffer. */
void build_waveform_entry(uint8_t colour, uint32_t destination)
{
	uint8_t d3 = 0, d4 = 0;
	uint32_t source = 0;

	if (unk_106400(0) != 0u)
		return;
	source = data_01929c_ADDRESS;
	destination = decode_font_encoding(colour, destination, source);
	destination -= 0x22u;
	d3 = 0x10u;
	d4 = (uint8_t)(unk_106402 + unk_106401);
	if (d4 != 1u)
		d3 = 0x23u;
	mem_write8(destination, colour);
	destination++;
	mem_write8(destination, d4);
	destination += 0xBu;
	mem_write8(destination, colour);
	destination++;
	mem_write8(destination, d3);
	destination += 3u;
	d3 = 0x10u;
	d4 = unk_106403;
	if (d4 != 1u)
		d3 = 0x23u;
	mem_write8(destination, colour);
	destination++;
	mem_write8(destination, d4);
	destination += 0xFu;
	mem_write8(destination, colour);
	mem_write8(destination + 1u, d3);
}

/* Writes a second waveform entry with its colour and two sample flags into the decoded font buffer. */
void build_waveform_entry_b(uint8_t colour, uint32_t destination)
{
	uint8_t d3 = 0, d4 = 0;
	uint32_t source = 0;

	if (unk_106400(0) != 0u)
		return;
	source = data_01929c_ADDRESS;
	destination = decode_font_encoding(colour, destination, source);
	destination -= 0x22u;
	d3 = 0x10u;
	d4 = unk_106404;
	if (d4 != 1u)
		d3 = 0x23u;
	mem_write8(destination, colour);
	destination++;
	mem_write8(destination, d4);
	destination += 0xBu;
	mem_write8(destination, colour);
	destination++;
	mem_write8(destination, d3);
	destination += 3u;
	d3 = 0x10u;
	d4 = unk_106405;
	if (d4 != 1u)
		d3 = 0x23u;
	mem_write8(destination, colour);
	destination++;
	mem_write8(destination, d4);
	destination += 0xFu;
	mem_write8(destination, colour);
	mem_write8(destination + 1u, d3);
}

/* Decodes the waveform font encodings from their data tables into tile RAM for all layers. */
void load_waveform_fonts(void)
{
	uint8_t colour = 0;
	uint32_t destination = 0, source = 0;

	if (unk_106400(0) != 0u)
	{
		destination = TILE_RAM + 0x41Eu;
		source = data_0192ac_ADDRESS;
		colour = 0u;
		decode_font_encoding(colour, destination, source);
		return;
	}
	destination = TILE_RAM + 0x51Eu;
	source = data_019376_ADDRESS;
	colour = 0u;
	if (unk_1061A5 == 2u)
		colour = 0x80u;
	decode_font_encoding(colour, destination, source);
	if (unk_106406 != 0u)
	{
		destination = TILE_RAM + 0x624u;
		source = data_01934a_ADDRESS;
		colour = 0u;
		if (unk_1061A5 == 3u)
			colour = 0x80u;
		decode_font_encoding(colour, destination, source);
		destination = TILE_RAM + 0x724u;
		source = data_019358_ADDRESS;
		colour = 0u;
		if (unk_1061A5 == 4u)
			colour = 0x80u;
		decode_font_encoding(colour, destination, source);
		return;
	}
	destination = TILE_RAM + 0x624u;
	source = data_01932e_ADDRESS;
	colour = 0u;
	if (unk_1061A5 == 3u)
		colour = 0x80u;
	decode_font_encoding(colour, destination, source);
	destination = TILE_RAM + 0x724u;
	source = data_01933c_ADDRESS;
	colour = 0u;
	if (unk_1061A5 == 4u)
		colour = 0x80u;
	decode_font_encoding(colour, destination, source);
	destination = TILE_RAM + 0x51Eu;
	source = data_019316_ADDRESS;
	colour = 0u;
	decode_font_encoding(colour, destination, source);
}
