/**
 *    Name:        game_29.c
 *    Description: the game's functions, part 29 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Spawns a boss group facing right, setting the sprite colour to the default palette before delegating. */
void boss_group_spawn_facing_right(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	*p_sprite_index = 0u;
	r65 = 0u;
	r67 = 0xFFu;
	spawn_boss_group_continuation(boss, p_sprite_index, p_sprite_flags, p_count, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2, &carry);
	*p_carry = carry;
}

/* Spawns a boss group facing left, clearing the facing flag before delegating to the shared group
   continuation. */
void boss_group_spawn_facing_left(uint32_t boss, uint32_t *p_count_2, uint32_t *p_sprite_flags, uint32_t *p_count, uint32_t *p_count_3, uint32_t *p_count_3_2, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_spawn_result)
{
	uint32_t carry = 0;

	*p_sprite_flags = 0u;
	r67 = 0u;
	spawn_boss_group_continuation(boss, p_count_2, p_count, p_count_3, p_count_3_2, p_active_flag, p_object_slot, p_source_data_2, p_spawn_result, &carry);
}

/* Spawns a boss group, swapping the sprite colour bytes when the boss is in a flipped state. */
void boss_group_spawn_with_direction(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count, uint32_t *p_count_3, uint32_t *p_count_3_2, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_spawn_result, uint32_t *p_carry)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t carry = *p_carry;
	uint32_t t1 = 0;

	*p_sprite_flags = 0u;
	r67 = 0u;
	if ((io_read8(boss + 0x27u) & 2u) == 0u)
		spawn_boss_group_continuation(boss, &sprite_index, p_count, p_count_3, p_count_3_2, p_active_flag, p_object_slot, p_source_data_2, p_spawn_result, &carry);
	else
	{
		t1 = (sprite_index & ~0xFF00u) | (r65 & 0xFF00u);
		sprite_index = (t1 << 16) | (t1 >> 16);
		r65 = sprite_index;
		spawn_boss_group_continuation(boss, &sprite_index, p_count, p_count_3, p_count_3_2, p_active_flag, p_object_slot, p_source_data_2, p_spawn_result, &carry);
	}
	*p_sprite_index = sprite_index;
	*p_carry = carry;
}

/* Spawns a second group of boss members, reading the object slot from the boss's stored data. */
void spawn_boss_group_continuation(uint32_t boss, uint32_t *p_count_2, uint32_t *p_count, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	r49 = boss + 0x17u;
	*p_source_data = boss + 0x62u;
	*p_object_slot = io_read32(boss + 0xA8u);
	*p_active_flag = 1u;
	spawn_group_members((uint8_t)*p_active_flag, boss, *p_source_data, p_count_2, p_count, p_sprite_attributes, p_count_3, p_object_slot, p_source_data_2, &carry);
	*p_carry = carry;
}

/* Spawns a group of enemies from a data table, copying their positions, sprite attributes and offsets
   into object slots. */
void spawn_group_members(uint8_t active_flag, uint32_t source_object, uint32_t output_register, uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_carry)
{
	uint32_t count = *p_count;
	uint32_t sprite_attributes = *p_sprite_attributes;
	uint32_t count_3 = *p_count_3;
	uint32_t object_slot = *p_object_slot;
	uint32_t source_data = *p_source_data;
	uint32_t carry = *p_carry;
	uint8_t d1 = 0;
	uint16_t d2 = 0;
	uint32_t a1 = 0, count_4 = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0, t3 = 0, t4 = 0;

	io_write16(output_register, (count & ~0xFF00u) | (r65 & 0xFF00u));
	io_write8(r49, r67);
	if ((int8_t)r67 < 0)
	{
		count_4 = 5u;
		a1 = source_object;
		do
		{
			carry = 0u;
			io_write8(a1 + 7u, 0u);
			t1 = count_4 - 1u;
			count_4 = t1;
			a1 += 0x80u;
		} while (t1 != 0xFFFFu);
		r49 = a1;
		r74 = count_4;
	}
	else
	{
		source_data = mem_read32(io_read32(source_object + 0x4Cu) + (int16_t)(((count & ~0xFF00u) | (r65 & 0xFF00u)) << 2));
		r84 = 0u;
		d2 = mem_read16(source_data);
		count_3 = d2;
		r70 = (uint8_t)(d2 + 1u);
		source_data += 2u;
		clear_object_flags_range(active_flag, source_object, object_slot);
		do
		{
			count_4 = object_slot - source_object;
			count_4 = 0x80u == 0u ? count_4 : count_4 / 0x80u;
			r74 = count_4;
			if (0x80u == 0u)
				halt_forever();
			count = (uint16_t)count_4;
			r65 = count;
			carry = count < 6u;
			if (count >= 6u)
				break;
			count_4 = (count_4 & ~0xFFu) | mem_read8(source_data);
			sprite_attributes = (sprite_attributes & ~0xFFu) | (uint8_t)count_4;
			count_4 = count_4 & ~0xF0u;
			io_write8(object_slot, count_4);
			count_4 = (count_4 & ~0xFFu) | (uint8_t)sprite_attributes;
			count_4 = count_4 & ~0xCFu;
			io_write8(object_slot + 0xEu, count_4);
			count_4 = (count_4 & ~0xFFFFu) | count;
			source_data++;
			if ((sprite_attributes & 0x80u) != 0u)
			{
				count_4 = (count_4 & ~0xFFu) | (uint8_t)(0u - count_4);
				d1 = 1u;
				r67 = 1u;
				a1 = source_object;
				r49 = a1;
				t2 = count - 1u;
				count = (count & ~0xFFu) | t2;
				if ((int8_t)t2 >= 0)
				{
					do
					{
						io_write8(a1 + 7u, d1);
						a1 += 0x80u;
						r49 = a1;
						t3 = count - 1u;
						count = t3;
					} while (t3 != 0xFFFFu);
				}
			}
			else
				count_4 = 0u;
			if ((uint8_t)active_flag != 0u)
				io_write8(object_slot + 7u, count_4);
			io_write8(object_slot + 0x1Au, 0u);
			set_sprite_attributes(source_object, object_slot, &count_4, &sprite_attributes, &source_data);
			io_write8(object_slot + 0x74u, active_flag);
			source_data = read_sprite_offsets(source_object, object_slot, source_data);
			io_write16(object_slot + 0x14u, io_read16(source_object + 0x14u));
			io_write16(object_slot + 0x10u, io_read16(source_object + 0x10u));
			io_write8(object_slot + 2u, io_read8(object_slot + 2u) | 0x81u);
			carry = 0u;
			io_write8(object_slot + 3u, io_read8(source_object + 3u));
			t4 = count_3 - 1u;
			count_3 = t4;
			object_slot += 0x80u;
		} while (t4 != 0xFFFFu);
		r70 = (r70 & ~0xFF00u) | (d2 & 0xFF00u);
		r82 = count_3;
	}
	*p_count = count;
	*p_count_2 = count_4;
	*p_sprite_attributes = sprite_attributes;
	*p_count_3 = count_3;
	*p_object_slot = object_slot;
	*p_source_data = source_data;
	*p_carry = carry;
}

/* Clears a byte at offset 7 of each object in a range from the first object to the end, stopping if
   there are too many. */
void clear_object_flags_range(uint8_t count, uint32_t first_object, uint32_t end_object)
{
	uint32_t a1 = 0, count_2 = 0;
	uint16_t t1 = 0;

	if ((uint8_t)count == 0u)
		return;
	count_2 = end_object - first_object;
	count_2 = 0x80u == 0u ? count_2 : count_2 / 0x80u;
	if (0x80u == 0u)
		halt_forever();
	count_2 &= 0xFFu;
	if (count_2 >= 6u)
		return;
	a1 = first_object;
	do
	{
		io_write8(a1 + 7u, 0u);
		a1 += 0x80u;
		r49 = a1;
		t1 = count_2 - 1u;
		count_2 = t1;
	} while (t1 != 0xFFFFu);
}

/* Reads signed sprite X and Y offsets from the source data, applying direction flip, or sets a special
   offset when the object's flag at 0x74 is active. */
uint32_t read_sprite_offsets(uint32_t object, uint32_t sprite_data, uint32_t source)
{
	uint16_t d0 = 0;

	if (io_read8(sprite_data + 0x74u) != 0u)
	{
		d0 = (uint16_t)(io_read16(object + 0x62u) - 0xB0u);
		if (d0 < 3u)
		{
			source += 2u;
			r65 = d0;
			return source;
		}
	}
	d0 = (uint16_t)(int8_t)mem_read8(source);
	source++;
	if ((io_read8(object + 0xBu) & 0x10u) != 0u)
		d0 = (uint16_t)(0u - d0);
	io_write16(sprite_data + 0x58u, d0);
	d0 = (uint16_t)(int8_t)mem_read8(source);
	source++;
	if ((io_read8(object + 0xBu) & 0x20u) != 0u)
		d0 = (uint16_t)(0u - d0);
	io_write16(sprite_data + 0x5Au, d0);
	r65 = d0;
	return source;
}

/* Reads sprite attributes from the source data, writing the tile number, priority, colour and rotation
   flags into the sprite data structure. */
void set_sprite_attributes(uint32_t object, uint32_t sprite_data, uint32_t *p_colour, uint32_t *p_flags, uint32_t *p_source)
{
	uint32_t flags = *p_flags;
	uint32_t source = *p_source;
	uint8_t d0 = 0, d3 = 0;
	uint16_t colour = 0;

	d3 = mem_read8(source);
	d0 = (uint8_t)d3;
	d3 &= 0x1Fu;
	source++;
	if ((flags & 0x40u) != 0u)
		d3 += io_read8(object + 0x20u);
	d0 = (d0 >> 5) & 3u;
	io_write8(sprite_data + 0x72u, d0);
	if (d0 == 0u)
		d0 = io_read8(object + 0x38u);
	io_write8(sprite_data + 0x19u, d3 | ((uint32_t)d0 << 5));
	colour = mem_read16(source);
	flags = (flags & ~0xFFFFu) | colour;
	colour &= 0x3FFFu;
	io_write16(sprite_data + 4u, colour);
	flags = flags << 2;
	flags = (flags << 16) | (flags >> 16);
	r76 = flags;
	flags = flags & ~0xFCu;
	io_write8(sprite_data + 0x18u, flags);
	r74 = colour;
	r76 = (r76 & ~0xFFu) | (flags & 0xFFu);
	source += 2u;
	*p_colour = (*p_colour & 0xFFFF0000u) | colour;
	*p_flags = flags;
	*p_source = source;
}

/* Updates the object's animation frame from the pattern data, cycling through frames with a countdown
   when the low nibble reaches eight. */
void update_sprite_animation(uint32_t object)
{
	uint8_t d0 = 0, d1 = 0;
	uint8_t t1 = 0;

	d0 = mem_read8(io_read32(object + 0x28u));
	d1 = d0 & 0xFu;
	if (d1 != 8u)
	{
		io_write8(object + 0xFBu, 0u);
		d1 = mem_read8(io_read32(object + 0xA0u));
		io_write8(object + 0x70u, d0);
		d1 = (d1 ^ d0) & d0;
		io_write8(object + 0x71u, d1);
		r67 = d1;
		return;
	}
	if (io_read8(object + 0xFBu) == 0u)
	{
		io_write8(object + 0xFBu, 4u);
		d0 = (d0 & ~0xFu) | io_read8(object + 0x70u);
		d1 = mem_read8(io_read32(object + 0xA0u));
		io_write8(object + 0x70u, d0);
		d1 = (d1 ^ d0) & d0;
		io_write8(object + 0x71u, d1);
		r67 = d1;
		return;
	}
	t1 = io_read8(object + 0xFBu);
	io_write8(object + 0xFBu, t1 - 1u);
	if (t1 != 1u)
	{
		d0 = (d0 & ~0xFu) | io_read8(object + 0x70u);
		d1 = mem_read8(io_read32(object + 0xA0u));
		io_write8(object + 0x70u, d0);
		d1 = (d1 ^ d0) & d0;
		io_write8(object + 0x71u, d1);
		r67 = d1;
		return;
	}
	d0 = (d0 & ~0xFu) | d1;
	io_write8(object + 0xFBu, 0u);
	d1 = mem_read8(io_read32(object + 0xA0u));
	io_write8(object + 0x70u, d0);
	d1 = (d1 ^ d0) & d0;
	io_write8(object + 0x71u, d1);
	r67 = d1;
}

/* Resets the boss's scroll state and action counter when the spawn flag is clear, then spawns a group of
   riders or guards. */
void boss_reset_and_spawn_group(uint32_t boss, uint32_t *p_scroll_flags, uint32_t *p_action_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_carry_data, uint32_t *p_carry)
{
	uint32_t scroll_flags = *p_scroll_flags;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0;
	uint32_t saved_r74 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	saved_r74 = r74;
	t1 = io_read8(boss + 0x31u);
	carry = t1 < 4u;
	if (t1 != 4u)
	{
		scroll_flags = (scroll_flags & ~0xFFFFu) | io_read16(boss + 0x22u);
		t2 = scroll_flags & 0xCC72u;
		carry = 0u;
		scroll_flags = (scroll_flags & ~0xFFFFu) | t2;
		r65 = scroll_flags;
		if (t2 == 0u)
		{
			io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x400u);
			io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x185u);
			io_write16(boss + 0x78u, 0u);
			io_write16(boss + 0x7Cu, 0u);
			io_write16(boss + 0x7Eu, 0xFF80u);
			io_write8(boss + 0x35u, 2u);
			boss_group_spawner(boss, &scroll_flags, p_action_flags, &ignored, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_source_data_2, p_carry_data, &carry);
			carry = 0u;
			if (io_read8(boss + 0x13u) == 0u)
			{
				carry = 0u;
				io_write8(boss + 0x32u, 0u);
			}
		}
	}
	r74 = saved_r74;
	*p_scroll_flags = scroll_flags;
	*p_carry = carry;
}

/* Resets an object's combat state by clearing its position, velocity and animation fields, resetting the
   scroll, and clearing combat flags, unless the object is already in state 4. */
void reset_object_combat(uint32_t object)
{
	uint32_t carry = 0;

	if (io_read8(object + 0x31u) == 4u)
		return;
	io_write8(object + 0x13u, 0u);
	io_write16(object + 0x22u, io_read16(object + 0x22u) | 0x8000u);
	io_write16(object + 0x22u, io_read16(object + 0x22u) & 0x9278u);
	io_write8(object + 0x35u, 0xDu);
	io_write16(object + 0x32u, 4u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
	carry = reset_object_combat_state(object);
	carry = advance_sprite_scroll(object);
	if (io_read8(object + 0x17u) != 0xFFu)
		io_write8(object + 0x17u, 0u);
	if (io_read8(object + 0xAu) != 0xFFu)
		io_write8(object + 0xAu, 0u);
}

/* Initializes the first boss's state, spawns its first and second groups of members facing right, and
   resets its combat state. */
void boss_init_stage_one(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t carry = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, sprite_index = 0;

	io_write16(boss + 0x78u, 0u);
	io_write16(boss + 0x7Cu, 0u);
	io_write8(boss + 0x35u, 0u);
	io_write8(boss + 0x12u, 0u);
	io_write8(boss + 0x13u, 0u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x10u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0xB23Du);
	sprite_index = 1u;
	boss_spawn_first_group(boss, &sprite_index, p_animation_link, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_object_slot);
	count = 0x22u;
	r65 = 0x22u;
	*p_animation_link = 6u;
	r67 = 6u;
	spawn_boss_group(boss, &count, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_object_slot);
	boss_group_spawn_facing_right(boss, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, p_active_flag, &ignored_4, p_source_data_2, p_object_slot, &carry);
	io_write16(boss + 0x64u, 6u);
	io_write16(boss + 0x66u, 0x10u);
	io_write16(boss + 0x68u, 0u);
	io_write16(boss + 0x6Au, 0u);
	io_write16(boss + 0xAEu, 0xFFDFu);
	carry = reset_object_combat_state(boss);
}

/* Initializes the second boss stage if the boss's state flag is not already set. */
void boss_try_init_stage_two(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count_3, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_carry_data, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	if ((io_read8(boss + 0x23u) & 0x20u) == 0u)
		boss_init_stage_two(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_active_flag, p_count_3, p_source_data, p_source_data_2, p_carry_data, &carry);
	*p_carry = carry;
}

/* Initializes the second boss's state, spawns its first and second groups of members facing right, and
   resets its combat state. */
void boss_init_stage_two(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, sprite_index = 0;

	io_write16(boss + 0x7Au, 0u);
	io_write16(boss + 0x78u, 0u);
	io_write16(boss + 0x7Eu, 0u);
	io_write16(boss + 0x7Cu, 0u);
	io_write16(boss + 0xC2u, 0u);
	io_write8(boss + 0x13u, 0u);
	io_write8(boss + 0xC0u, io_read8(boss + 0xC0u) & 0x80u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x20u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0xA23Du);
	sprite_index = 0x1Du;
	boss_spawn_first_group(boss, &sprite_index, p_animation_link, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_object_slot);
	count = 0x3Bu;
	r65 = 0x3Bu;
	*p_animation_link = 8u;
	r67 = 8u;
	spawn_boss_group(boss, &count, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_object_slot);
	boss_group_spawn_facing_right(boss, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
	io_write16(boss + 0x64u, 6u);
	io_write16(boss + 0x66u, 0x15u);
	io_write16(boss + 0x68u, 0u);
	io_write16(boss + 0x6Au, 0u);
	carry = reset_object_combat_state(boss);
	*p_carry = carry;
}

/* Reads the object's position and offset fields, then updates a batch of projectile positions relative
   to the object and writes back the final coordinates. */
void update_projectile_batch_from_object(uint32_t object, uint32_t *p_projectile_count, uint32_t *p_base_y, uint32_t *p_base_x, uint32_t *p_final_y)
{
	uint16_t d4 = 0, d5 = 0;
	uint32_t d6 = 0, d7 = 0;

	d4 = io_read16(object + 0xB8u);
	d5 = io_read16(object + 0xBCu);
	d6 = (uint16_t)(d4 + io_read16(object + 0x68u));
	d7 = (uint16_t)(d5 + io_read16(object + 0x6Au));
	io_write16(object + 0x3Cu, d6);
	io_write16(object + 0x3Eu, d7);
	*p_projectile_count = io_read8(object + 0x21u);
	r76 = d4;
	r79 = d5;
	r82 = d6;
	update_projectile_positions((uint16_t)*p_projectile_count, d4, d5, object, &d6, &d7);
	*p_base_y = (*p_base_y & 0xFFFF0000u) | d5;
	*p_base_x = (*p_base_x & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_final_y = (*p_final_y & 0xFFFF0000u) | (d7 & 0xFFFFu);
}

/* Reads the object's position at offset 0x50, forces the projectile count to one, and updates a single
   projectile's position relative to the object. */
void update_single_projectile_position(uint32_t object, uint32_t *p_projectile_count, uint32_t *p_base_y, uint32_t *p_base_x, uint32_t *p_final_y)
{
	uint32_t base_x = *p_base_x;
	uint32_t final_y = *p_final_y;
	uint16_t base_x_2 = 0, d5 = 0;

	r76 = io_read16(object + 0x50u);
	d5 = io_read16(object + 0x54u);
	r79 = d5;
	*p_projectile_count = 1u;
	base_x_2 = (uint16_t)r76;
	d5 = (uint16_t)((d5 & ~0xFFu) | (r79 & 0xFFu));
	update_projectile_positions((uint16_t)*p_projectile_count, base_x_2, d5, object, &base_x, &final_y);
	*p_base_y = (*p_base_y & 0xFFFF0000u) | d5;
	*p_base_x = (*p_base_x & 0xFFFF0000u) | (base_x & 0xFFFFu);
	*p_final_y = (*p_final_y & 0xFFFF0000u) | (final_y & 0xFFFFu);
}

/* Moves a batch of projectile objects by adding offsets to their positions, manages their visibility
   flags, or clears them when inactive. */
void update_projectile_positions(uint16_t count, uint16_t base_x, uint16_t base_y, uint32_t object, uint32_t *p_final_x, uint32_t *p_final_y)
{
	uint16_t final_x = (uint16_t)*p_final_x;
	uint16_t final_y = (uint16_t)*p_final_y;
	uint8_t d1 = 0;
	uint32_t a4 = 0;
	uint16_t t1 = 0, t2 = 0;

	a4 = object;
	count--;
	if (io_read8(object + 2u) != 0u)
	{
		do
		{
			final_x = (uint16_t)(base_x + io_read16(a4 + 0x58u));
			io_write16(a4 + 0xCu, final_x);
			final_y = (uint16_t)(base_y + io_read16(a4 + 0x5Au));
			io_write16(a4 + 8u, final_y);
			io_write8(a4, io_read8(a4) & 0x7Fu);
			if ((io_read8(a4 + 2u) & 0x80u) != 0u)
			{
				if ((io_read8(a4 + 3u) & 0x80u) == 0u)
					io_write8(a4, io_read8(a4) | 0x80u);
				else
				{
					d1 = (uint8_t)unk_104176 & 7u;
					r67 = d1;
					if (d1 < 6u)
						io_write8(a4, io_read8(a4) | 0x80u);
				}
			}
			a4 += 0x80u;
			t1 = count - 1u;
			count = t1;
		} while (t1 != 0xFFFFu);
		r52 = a4;
		r65 = count;
		r82 = final_x;
	}
	else
	{
		do
		{
			io_write16(a4 + 2u, 0u);
			io_write16(a4 + 0x60u, 0u);
			io_write16(a4, 0u);
			io_write8(a4 + 7u, 0u);
			io_write8(a4 + 6u, 0u);
			a4 += 0x80u;
			t2 = count - 1u;
			count = t2;
		} while (t2 != 0xFFFFu);
		r52 = a4;
		r65 = count;
	}
	*p_final_x = (*p_final_x & 0xFFFF0000u) | final_x;
	*p_final_y = (*p_final_y & 0xFFFF0000u) | final_y;
}

/* Reads the boss's sub-state byte and dispatches to the matching state handler, from clearing fields to
   spawning groups, firing, or updating timers. */
void boss_dispatch_state_handler(uint32_t boss, uint32_t *p_sub_state, uint32_t *p_scroll_speed, uint32_t *p_tile_data, uint32_t *p_sprite_flags, uint32_t *p_tile_offset, uint32_t *p_source_data, uint32_t *p_sound_data, uint32_t *p_source_data_2)
{
	*p_sub_state = io_read8(boss + 0x35u);
	*p_sub_state = (uint16_t)(*p_sub_state << 2);
	switch (*p_sub_state)
	{
	case 4:
		boss_countdown_spawn_group(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 0:
		clear_object_fields();
		return;
	case 8:
		boss_update_scroll_and_act(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 96:
		advance_horse_rider_timer(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 12:
		boss_spawn_on_timer(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 16:
		boss_step_countdown(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 20:
		boss_update_scroll_phases(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 24:
		*p_tile_data = apply_object_velocity(*p_tile_data, boss);
		return;
	case 28:
		boss_scroll_timer_update(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 32:
	case 68:
		horse_rider_countdown_check(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 36:
		step_horse_rider_timer(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 40:
		boss_update_vertical_movement(boss, p_scroll_speed, p_tile_data);
		return;
	case 44:
		boss_fire_attack(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 48:
		boss_group_movement_step(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 52:
		boss_group_spawn_on_timer(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 56:
		boss_tick_group_timer(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 60:
		boss_countdown_or_move(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 64:
		boss_group_spawn_on_byte_timer(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 72:
		boss_update_group_timer(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 76:
	case 80:
	case 84:
		noop_placeholder();
		return;
	case 88:
		boss_run_group_timer(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 92:
		boss_clear_flag_spawn_group(boss, p_sub_state, p_scroll_speed, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 100:
		boss_spawn_group_and_face_right(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 104:
		boss_scroll_spawn_reset(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 108:
		boss_spawn_group_and_scroll(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 112:
		boss_enter_from_left(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 116:
		boss_enter_right_check(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 120:
		boss_spawn_group_on_ready(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 124:
		horse_rider_check_spawn_flags(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 128:
		boss_group_start_walk(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 132:
		boss_horse_rider_step(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 136:
		step_boss_group_action_timer(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		return;
	}
}

/* Decrements the boss's countdown and spawns a group with sound when it reaches one, or performs an
   alternate action depending on the boss's flag bits. */
void boss_countdown_spawn_group(uint32_t boss, uint32_t *p_sub_state, uint32_t *p_scroll_speed, uint32_t *p_tile_data, uint32_t *p_sprite_flags, uint32_t *p_tile_offset, uint32_t *p_source_data, uint32_t *p_sound_data, uint32_t *p_source_data_2)
{
	uint32_t sub_state = *p_sub_state;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack = 0;
	uint8_t t1 = 0;

	sub_state = (sub_state & ~0xFFu) | io_read8(boss + 0x70u);
	sub_state = sub_state & ~0xF0u;
	if ((io_read8(boss + 0x36u) & 2u) == 0u || (uint8_t)sub_state != 4u)
	{
		if ((io_read8(boss + 0x36u) & 4u) == 0u || (uint8_t)sub_state != 8u)
		{
			t1 = io_read8(boss + 0x34u);
			io_write8(boss + 0x34u, t1 - 1u);
			if (t1 != 1u)
				clear_object_fields();
			else
				boss_spawn_group_with_sound(boss, &sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, &ignored_2, p_source_data, &ignored_3, p_sound_data, p_source_data_2, &carry);
		}
		else
		{
			sub_state = (sub_state & ~0xFFu) | io_read8(boss + 0x34u);
			stack = sub_state;
			boss_spawn_riders_if_ready(boss, &ignored, p_scroll_speed, p_tile_data, p_sprite_flags, &ignored_2, p_source_data, &ignored_3, p_sound_data, p_source_data_2, &carry);
			sub_state = stack;
			io_write8(boss + 0x34u, sub_state);
			boss_stage_enter_left(boss, &sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, &ignored_2, p_source_data, &ignored_3, p_sound_data, p_source_data_2, &carry);
		}
	}
	else
	{
		sub_state = (sub_state & ~0xFFu) | io_read8(boss + 0x34u);
		stack = sub_state;
		boss_spawn_riders_if_ready(boss, &ignored, p_scroll_speed, p_tile_data, p_sprite_flags, &ignored_2, p_source_data, &ignored_3, p_sound_data, p_source_data_2, &carry);
		sub_state = stack;
		io_write8(boss + 0x34u, sub_state);
		boss_group_spawn_and_reset(boss, &sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, &ignored_2, p_source_data, &ignored_3, p_sound_data, p_source_data_2, &carry);
	}
	*p_sub_state = sub_state;
}

/* Plays a sound command, resets the boss's scroll and throw state, then spawns a group of riders or
   guards. */
void boss_spawn_group_with_sound(uint32_t boss, uint32_t *p_action_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_carry_data, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint8_t sound_byte = 0;

	sound_byte = 0x1Cu;
	*p_carry_data = queue_or_play_sound(sound_byte, *p_carry_data);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0xDE7Fu);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 2u);
	io_write16(boss + 0x36u, io_read16(boss + 0x36u) & 0xEFFFu);
	io_write8(boss + 0x35u, 2u);
	io_write16(boss + 0x7Cu, 0x600u);
	if ((unk_106118 & 8u) != 0u && io_read32(boss + 0x54u) >= 0xC90000u)
		io_write16(boss + 0x7Cu, 0u);
	io_write16(boss + 0x7Eu, 0xFFC0u);
	io_write16(boss + 0xB6u, io_read16(boss + 0x36u));
	boss_group_spawner(boss, p_action_flags, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_source_data_2, p_carry_data, &carry);
	*p_carry = carry;
}

/* Spawns the boss's group of riders or guards, choosing the group type and facing direction from the
   boss's state, then fires a projectile and advances the scroll. */
void boss_group_spawner(uint32_t boss, uint32_t *p_action_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint16_t d1_2 = 0, d2 = 0;
	uint32_t count = 0, d0 = 0, d1 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint32_t stack = 0;

	if ((io_read8(boss + 0x23u) & 8u) != 0u)
	{
		count = 0x12E00CCu;
		r65 = 0x12E00CCu;
		spawn_boss_group_with_special_flip(boss, &count, &ignored_5, p_sprite_attributes, p_active_flag, p_source_data_2);
		d0 = data_055b8c[io_read8(boss + 0x25u)];
		r65 = d0;
		boss_group_spawn_with_direction(boss, &d0, &d1, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_object_slot, p_source_data, p_source_data_2, &carry);
	}
	else
	{
		d0 = 0x14u;
		r65 = 0x14u;
		if (io_read8(boss + 0x25u) == 0u)
		{
			d0 = 0x46u;
			r65 = 0x46u;
		}
		io_write16(boss + 0x64u, 6u);
		io_write16(boss + 0x66u, 0x15u);
		io_write16(boss + 0x68u, 0u);
		io_write16(boss + 0x6Au, 0u);
		if (io_read8(boss + 0x2Eu) == 0u)
		{
			d2 = (uint16_t)((uint32_t)io_read8(boss + 0x25u) << 2);
			r70 = d2;
			if (io_read8(boss + 0x2Cu) == 0u)
			{
				if ((io_read8(boss + 0x22u) & 0x10u) != 0u)
				{
					d0 = 0x14u;
					r65 = 0x14u;
					spawn_boss_group_plain(boss, &d0, &d1, &ignored, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
					spawn_boss_group_with_position(boss, &d0, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_object_slot, p_source_data, p_source_data_2);
				}
				else if ((uint8_t)d2 == 8u || (uint8_t)d2 == 0x18u)
				{
					spawn_boss_group_plain(boss, &d0, &ignored_5, &ignored, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
					select_boss_group_facing_direction(boss, &d0, &d1, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_object_slot, p_source_data, p_source_data_2);
					io_write8(boss + 0x75u, 0u);
				}
				else
				{
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x1000u);
					d1 = 0x11u;
					if ((io_read8(boss + 0x27u) & 2u) != 0u)
						d1 = (uint8_t)(d1 + 9u);
					stack = d1;
					d0 = 0x14u;
					r65 = d0;
					spawn_boss_group_plain(boss, &d0, &ignored_5, &ignored, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, &ignored_6);
					d1 = stack;
					d0 = (d0 & ~0xFFFFu) | d1;
					boss_spawn_followup_group(boss, &d0, &d1, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_object_slot, p_source_data, p_source_data_2, &carry);
					if (io_read8(boss + 0x2Eu) == 0u && io_read8(boss + 0xCDu) == 0u)
						io_write8(boss + 0x75u, 2u);
				}
			}
			else if ((io_read8(boss + 0x22u) & 2u) != 0u)
			{
				if (io_read8(boss + 0xCCu) != 0u)
				{
					d0 = 0x14u;
					r65 = 0x14u;
					spawn_boss_group_plain(boss, &d0, &d1, &ignored, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
					spawn_boss_group_with_position(boss, &d0, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_object_slot, p_source_data, p_source_data_2);
				}
				else
				{
					d0 = 0x46u;
					r65 = 0x46u;
					spawn_boss_group_plain(boss, &d0, &d1, &ignored, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
					spawn_boss_group_with_position(boss, &d0, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_object_slot, p_source_data, p_source_data_2);
				}
			}
			else
			{
				d1_2 = (uint16_t)TABLE32(animation_pairs_055b30, d2);
				stack = d1_2;
				spawn_boss_group_plain(boss, &d0, &ignored_5, &ignored, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
				d0 = (d0 & ~0xFFFFu) | (uint16_t)stack;
				r65 = d0;
				boss_group_spawn_with_direction(boss, &d0, &d1, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_object_slot, p_source_data, p_source_data_2, &carry);
				if (io_read8(boss + 0x2Eu) == 0u && io_read8(boss + 0xCDu) == 0u)
					io_write8(boss + 0x75u, 2u);
			}
		}
		else
		{
			d1 = 0x2Eu;
			stack = d1;
			d0 = 0x14u;
			r65 = d0;
			spawn_boss_group_plain(boss, &d0, &ignored_5, &ignored, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, &ignored_6);
			d1 = stack;
			d0 = (d0 & ~0xFFFFu) | d1;
			boss_spawn_followup_group(boss, &d0, &d1, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_object_slot, p_source_data, p_source_data_2, &carry);
			if (io_read8(boss + 0x2Eu) == 0u && io_read8(boss + 0xCDu) == 0u)
				io_write8(boss + 0x75u, 2u);
		}
		boss_fire_projectile(boss, p_sprite_index, p_sprite_attributes, p_count, p_source_data_2);
		carry = advance_sprite_scroll(boss);
		clear_object_fields();
	}
	*p_action_flags = d0;
	*p_sprite_flags = d1;
	*p_carry = carry;
}

/* Clears several fields of an object to zero, resetting its state and position values. */
void clear_object_fields(void)
{
}

/* Advances the boss's scroll timer and when it goes negative decrements its counter, then charges,
   checks the background tile, or finds a target and reinitialises stage one. */
void boss_update_scroll_and_act(uint32_t boss, uint32_t *p_scroll_speed, uint32_t *p_tile_data, uint32_t *p_sprite_flags, uint32_t *p_tile_offset, uint32_t *p_tile_position, uint32_t *p_source_data, uint32_t *p_sound_data, uint32_t *p_source_data_2)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0;

	*p_scroll_speed = io_read16(boss + 0x7Eu);
	t1 = io_read16(boss + 0x7Cu) + *p_scroll_speed;
	io_write16(boss + 0x7Cu, t1);
	if ((int16_t)t1 < 0)
	{
		if (io_read8(boss + 0x32u) != 0u)
		{
			t2 = io_read8(boss + 0x32u);
			io_write8(boss + 0x32u, t2 - 1u);
			if (t2 == 1u)
				io_write8(boss + 0x24u, 0u);
		}
		clamp_object_timer(boss);
		if ((io_read8(boss + 0x37u) & 0x40u) != 0u)
			horse_rider_charge_or_fire(boss, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		else if (unk_104300 != 3u)
			boss_check_background_tile(boss, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_tile_position, p_source_data, p_sound_data, p_source_data_2);
		else
		{
			find_closest_sprite_for_target(boss, p_sprite_flags, p_tile_position, &ignored, p_source_data, p_sound_data, &carry);
			if (carry)
			{
				io_write16(boss + 0x54u, io_read16(boss + 0x54u) + ((*p_tile_position & ~0xFFu) | (r79 & 0xFFu)));
				io_write16(boss + 0x54u, io_read16(boss + 0x54u) - 0x16u);
				set_object_hitbox_state(boss);
				io_write8(boss + 3u, io_read8(boss + 3u) & 0xCFu);
				io_write8(boss + 3u, io_read8(boss + 3u) | 0x10u);
				boss_init_stage_one(boss, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
			}
		}
	}
}

/* Draws the background scroll layer and, when the tile fetch carries, initialises the boss's stage-one
   state. */
void boss_check_background_tile(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_tile_index, uint32_t *p_sprite_flags, uint32_t *p_scroll_offset, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_result_carry)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;

	draw_background_scroll_layer(boss, p_tile_index, p_sprite_flags, p_scroll_offset, &ignored, p_tile_data_table, p_tile_pattern_table, p_result_carry, &carry);
	if (carry)
	{
		io_write16(boss + 0x54u, io_read16(boss + 0x54u) + *p_tile_data_table);
		io_write16(boss + 0x54u, io_read16(boss + 0x54u) - 3u);
		set_object_hitbox_state(boss);
		boss_init_stage_one(boss, p_sprite_index, p_animation_link, p_tile_index, p_sprite_flags, p_tile_data_table, p_tile_pattern_table, p_result_carry);
	}
}

/* Sets the object's hitbox or state byte to 192 if its counter is zero, and always sets a flag byte at
   offset 0x6C to 1. */
void set_object_hitbox_state(uint32_t object)
{
	if (io_read8(object + 0x39u) == 0u)
		io_write8(object + 0x60u, 0xC0u);
	io_write8(object + 0x6Cu, 1u);
}

/* Adds the stored scroll speed to the horse rider's timer and, when it goes negative, clamps it and
   triggers a charge or fire if the rider's state allows it. */
void advance_horse_rider_timer(uint32_t horse_rider, uint32_t *p_timer, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_data, uint32_t *p_sound_number, uint32_t *p_source_data, uint32_t *p_sound_data)
{
	uint16_t t1 = 0;

	*p_timer = io_read16(horse_rider + 0x7Eu);
	t1 = io_read16(horse_rider + 0x7Cu) + *p_timer;
	io_write16(horse_rider + 0x7Cu, t1);
	if ((int16_t)t1 < 0)
	{
		clamp_object_timer(horse_rider);
		if ((io_read8(horse_rider + 0x37u) & 0x40u) != 0u)
			horse_rider_charge_or_fire(horse_rider, p_timer, p_sprite_flags, p_sprite_index, p_sprite_data, p_sound_number, p_source_data, p_sound_data);
	}
}

/* Clears the horse rider's velocity, fires a projectile or plays a sound depending on the sprite state,
   then spawns a facing-right group or sets the rider's state. */
void horse_rider_charge_or_fire(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_y_position, uint32_t *p_sprite_data, uint32_t *p_sprite_flags, uint32_t *p_sound_number, uint32_t *p_source_data, uint32_t *p_sound_data)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t sound_number = *p_sound_number;
	uint32_t sound_data = *p_sound_data;
	uint32_t ignored = 0;

	io_write16(horse_rider + 0x7Au, 0u);
	io_write16(horse_rider + 0x78u, 0u);
	io_write16(horse_rider + 0x7Eu, 0u);
	io_write16(horse_rider + 0x7Cu, 0u);
	io_write16(horse_rider + 0xD4u, 0u);
	io_write8(horse_rider + 0xE5u, 0u);
	sprite_index = (sprite_index & ~0xFFFFu) | io_read16(horse_rider + 0x36u);
	sprite_index = sprite_index & ~0xFFF8u;
	if ((uint16_t)sprite_index != 4u)
	{
		sound_number = (sound_number & ~0xFFFFu) | 0x10u;
		sound_data = queue_or_play_sound((uint8_t)sound_number, sound_data);
	}
	else
	{
		sprite_index = (sprite_index & ~0xFFFFu) | 0x5Bu;
		*p_y_position &= ~0xFFFFu;
		r65 = sprite_index;
		r67 &= ~0xFFu;
		spawn_boss_projectile((uint8_t)sprite_index, (uint16_t)*p_y_position, horse_rider, p_sprite_data, p_sprite_flags, &ignored, &sound_data);
		sound_number = 0x16u;
		sound_data = queue_or_play_sound((uint8_t)sound_number, sound_data);
	}
	sound_number = horse_rider_adjust_speed(sound_number, horse_rider);
	io_write16(horse_rider + 0x52u, 0u);
	if ((io_read8(horse_rider + 0x22u) & 2u) == 0u)
	{
		horse_rider_spawn_facing_right(horse_rider, &sprite_index, p_y_position, p_sprite_data, p_sprite_flags, &sound_number, p_source_data, &sound_data);
		io_write8(horse_rider + 0x34u, 2u);
		io_write8(horse_rider + 0x35u, 3u);
		io_write16(horse_rider + 0xB6u, io_read16(horse_rider + 0x36u));
		io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) | 0x2000u);
		io_write8(horse_rider + 0x13u, 0u);
	}
	else
	{
		io_write8(horse_rider + 0x13u, 1u);
		io_write8(horse_rider + 0x35u, 0x1Fu);
	}
	*p_sprite_index = sprite_index;
	*p_sound_number = sound_number;
	*p_sound_data = sound_data;
}

/* Fetches a scroll tile line for the background layer and sets the scroll layer type bits when the
   fetched tile is 5. */
void draw_background_scroll_layer(uint32_t scroll_object, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_result_carry, uint32_t *p_carry)
{
	uint32_t tile_index = *p_tile_index;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint8_t d0 = 0, scroll_flags = 0;

	*p_tile_position = 0u;
	r82 = 0u;
	r84 = 0u;
	*p_tile_data_table = 0x22u;
	scroll_flags = 0u;
	r65 = 0u;
	fetch_scroll_line_scroll_layer(scroll_flags, scroll_object, &tile_index, p_tile_offset, p_scroll_offset, p_tile_position, p_tile_data_table, p_tile_pattern_table, p_result_carry, &carry);
	if (carry)
	{
		tile_index = tile_index & ~0xF8u;
		if ((uint8_t)tile_index != 5u)
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
		else
		{
			d0 = 0x10u;
			r65 = 0x10u;
			if ((r74 & 0x800u) != 0u)
			{
				d0 = 0x20u;
				r65 = 0x20u;
			}
			io_write8(scroll_object + 3u, io_read8(scroll_object + 3u) & 0xCFu);
			carry = 0u;
			io_write8(scroll_object + 3u, io_read8(scroll_object + 3u) | d0);
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		}
	}
	*p_tile_index = tile_index;
	*p_carry = carry;
}

/* Searches for the closest active sprite to a target point using the sprite search routine, and if found
   and matching a specific flag value, records the slot and sets a hit flag on the object. */
void find_closest_sprite_for_target(uint32_t object, uint32_t *p_result_flags, uint32_t *p_result_distance, uint32_t *p_target_y, uint32_t *p_target_x, uint32_t *p_result_slot, uint32_t *p_carry)
{
	uint32_t result_flags = *p_result_flags;
	uint32_t result_distance = *p_result_distance;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;

	r82 = 0u;
	r84 = 0u;
	*p_target_x = 0x22u;
	*p_target_y = 0u;
	find_closest_sprite_to_point((uint16_t)*p_target_y, (uint16_t)*p_target_x, object, &result_flags, &result_distance, p_result_slot, &carry);
	if (carry)
	{
		result_flags = result_flags & ~0xF0u;
		if ((uint8_t)result_flags != 0xBu)
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
		else
		{
			io_write32(object + 0xDCu, *p_result_slot);
			carry = 0u;
			io_write16(object + 0x36u, io_read16(object + 0x36u) | 0x1000u);
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		}
	}
	*p_result_flags = result_flags;
	*p_result_distance = (*p_result_distance & 0xFFFF0000u) | (result_distance & 0xFFFFu);
	*p_carry = carry;
}

/* Clamps the object's timer at offset 0x7C to a minimum value if it falls below that threshold. */
void clamp_object_timer(uint32_t object)
{
	if (io_read16(object + 0x7Cu) < 0xFA00u)
		io_write16(object + 0x7Cu, 0xFA00u);
}

/* Decrements the boss's spawn timer and, when it reaches one, clears state and spawns the boss group
   with facing. */
void boss_spawn_on_timer(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_result_data, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data)
{
	uint32_t result_data = *p_result_data;
	uint32_t ignored = 0, ignored_2 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(boss + 0x34u);
	io_write8(boss + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(boss + 0x13u, 0u);
	io_write8(boss + 0x24u, 0u);
	io_write8(boss + 0xC0u, io_read8(boss + 0xC0u) & 0x80u);
	boss_spawn_with_facing(boss, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_count_3, &ignored, p_active_flag, &ignored_2, p_object_slot, p_source_data);
	io_write8(boss + 0x35u, 0u);
	io_write8(boss + 0x12u, 0u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0x93FDu);
	horse_rider_dismount_check(boss, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_count_3, &result_data, p_active_flag, p_object_slot, p_source_data);
	*p_result_data = (*p_result_data & 0xFFFF0000u) | (result_data & 0xFFFFu);
}

/* Decrements the boss's countdown and when it reaches one either resets and spawns a group with sound,
   or spawns a group and scrolls the background. */
void boss_step_countdown(uint32_t boss, uint32_t *p_scroll_speed, uint32_t *p_tile_data, uint32_t *p_sprite_flags, uint32_t *p_tile_offset, uint32_t *p_tile_position, uint32_t *p_source_data, uint32_t *p_sound_data, uint32_t *p_source_data_2)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(boss + 0x34u);
	io_write8(boss + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	if ((io_read8(boss + 0x36u) & 2u) == 0u)
	{
		io_write16(boss + 0xB4u, 0x600u);
		io_write16(boss + 0x7Eu, 0xFFC0u);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0xB7FFu);
		set_object_hitbox_state(boss);
		boss_spawn_group_with_sound(boss, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, &ignored, p_source_data, &ignored_2, p_sound_data, p_source_data_2, &carry);
		return;
	}
	boss_group_spawn_and_scroll(boss, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_tile_position, &ignored, p_source_data, &ignored_2, p_sound_data, p_source_data_2);
}

/* Spawns a boss group facing right, fires a projectile, and draws foreground scroll layers with carry
   checks adjusting the scroll position. */
void boss_group_spawn_and_scroll(uint32_t boss_group, uint32_t *p_sprite_index, uint32_t *p_y_position, uint32_t *p_tile_data, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_tile_pattern, uint32_t *p_source_data, uint32_t *p_carry_data, uint32_t *p_sound_data)
{
	uint32_t tile_offset = *p_tile_offset;
	uint32_t carry = 0;
	uint32_t count = 0, d3 = 0, d7 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, sprite_index = 0, tile_position = 0;

	io_write16(boss_group + 0x22u, io_read16(boss_group + 0x22u) & 0xDE7Fu);
	io_write16(boss_group + 0x22u, io_read16(boss_group + 0x22u) | 0x802u);
	io_write8(boss_group + 0x35u, io_read8(boss_group + 0x35u) + 1u);
	io_write16(boss_group + 0x7Cu, 0x600u);
	count = 0x15u;
	r65 = 0x15u;
	spawn_boss_group_plain(boss_group, &count, p_y_position, &ignored, &tile_offset, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_sound_data);
	boss_group_spawn_facing_right(boss_group, &sprite_index, &d3, &tile_offset, &ignored_2, &ignored_3, p_source_data, p_carry_data, p_sound_data, &carry);
	io_write8(boss_group + 0x24u, 1u);
	io_write8(boss_group + 6u, 0x10u);
	d7 = 0x1Du;
	*p_sound_data = queue_or_play_sound((uint8_t)d7, *p_sound_data);
	boss_fire_projectile(boss_group, &d3, &tile_offset, &d7, p_sound_data);
	io_write16(boss_group + 0xAEu, 0xFFD7u);
	tile_position = 0u;
	r82 = 0u;
	r84 = 0u;
	d7 = 0x1Fu;
	sprite_index &= ~0xFFFFu;
	r65 = sprite_index;
	draw_foreground_scroll_layer((uint8_t)sprite_index, boss_group, &d3, &tile_offset, p_scroll_offset, &tile_position, &d7, p_carry_data, p_sound_data, &carry);
	r74 = d3;
	if (carry)
	{
		tile_offset = 0xEu;
		r76 = 0xEu;
		d3 = (d3 & ~0xFFFFu) | (uint16_t)((d3 & ~0xFF00u) | (r74 & 0xFF00u) | 0x10u);
		r74 = d3;
		io_write16(boss_group + 0xD4u, d3);
		io_write16(boss_group + 0x54u, io_read16(boss_group + 0x54u) - tile_offset);
	}
	else
	{
		tile_position = 0u;
		r82 = 0u;
		r84 = 0u;
		d7 = 0x27u;
		r65 = sprite_index;
		draw_foreground_scroll_layer((uint8_t)sprite_index, boss_group, &d3, &tile_offset, p_scroll_offset, &tile_position, &d7, p_carry_data, p_sound_data, &carry);
		r74 = d3;
		if (carry)
		{
			tile_offset = 6u;
			r76 = 6u;
			d3 = (d3 & ~0xFFFFu) | (uint16_t)((d3 & ~0xFF00u) | (r74 & 0xFF00u) | 0x10u);
			r74 = d3;
			io_write16(boss_group + 0xD4u, d3);
			io_write16(boss_group + 0x54u, io_read16(boss_group + 0x54u) - tile_offset);
		}
		else
		{
			tile_position = 0u;
			r82 = 0u;
			r84 = 0u;
			d7 = 0x2Du;
			r65 = sprite_index;
			draw_foreground_scroll_layer((uint8_t)sprite_index, boss_group, &d3, &tile_offset, p_scroll_offset, &tile_position, &d7, p_carry_data, p_sound_data, &carry);
			r74 = d3;
			if (carry)
			{
				tile_offset = 0u;
				r76 = 0u;
				d3 = (d3 & ~0xFFFFu) | (uint16_t)((d3 & ~0xFF00u) | (r74 & 0xFF00u) | 0x10u);
				r74 = d3;
				io_write16(boss_group + 0xD4u, d3);
				io_write16(boss_group + 0x54u, io_read16(boss_group + 0x54u) - tile_offset);
			}
		}
	}
	*p_sprite_index = sprite_index;
	*p_tile_data = d3;
	*p_tile_offset = tile_offset;
	*p_tile_position = tile_position;
	*p_tile_pattern = d7;
}

/* Checks the boss's scroll phase and spawns the first group or the group spawner depending on the tile
   type and scroll position. */
void boss_update_scroll_phases(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_tile_index, uint32_t *p_sprite_flags, uint32_t *p_scroll_offset, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_result_carry)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, tile_position = 0;
	uint16_t t1 = 0;

	t1 = io_read16(boss + 0xD4u);
	*p_tile_index = (*p_tile_index & ~0xFFFFu) | t1;
	r74 = *p_tile_index;
	if (t1 != 0u)
	{
		*p_tile_index = *p_tile_index & 7u;
		if (*p_tile_index != 5u)
		{
			io_write16(boss + 0x7Eu, 0u);
			io_write16(boss + 0x7Cu, 0u);
			io_write16(boss + 0xB6u, (*p_tile_index & ~0xFF00u) | (r74 & 0xFF00u));
			*p_sprite_index = 2u;
			boss_spawn_first_group(boss, p_sprite_index, p_animation_link, p_tile_index, p_sprite_flags, &ignored, p_tile_data_table, &ignored_2, p_tile_pattern_table, p_result_carry);
			io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
			return;
		}
		io_write16(boss + 0x54u, io_read16(boss + 0x54u) + *p_tile_data_table);
		io_write16(boss + 0x54u, io_read16(boss + 0x54u) + 0x18u);
		io_write16(boss + 0x7Eu, 0u);
		io_write16(boss + 0x7Cu, 0u);
		io_write8(boss + 0x24u, 0u);
		*p_sprite_index = 0x5Eu;
		boss_spawn_first_group(boss, p_sprite_index, p_animation_link, p_tile_index, p_sprite_flags, &ignored, p_tile_data_table, &ignored_2, p_tile_pattern_table, p_result_carry);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x10u);
		io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
		return;
	}
	if (io_read16(boss + 0x54u) >= 0xC0u)
	{
		io_write16(boss + 0x7Eu, 0x80u);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0xB7FFu);
		set_object_hitbox_state(boss);
		io_write8(boss + 0x35u, 2u);
		boss_group_spawner(boss, p_sprite_index, p_animation_link, p_tile_index, p_sprite_flags, &ignored, p_tile_data_table, &ignored_2, p_tile_pattern_table, p_result_carry, &carry);
		return;
	}
	tile_position = 0u;
	r82 = 0u;
	r84 = 0u;
	*p_tile_data_table = 0x2Du;
	*p_sprite_index = 0u;
	draw_foreground_scroll_layer((uint8_t)*p_sprite_index, boss, p_tile_index, p_sprite_flags, p_scroll_offset, &tile_position, p_tile_data_table, p_tile_pattern_table, p_result_carry, &carry);
	r74 = *p_tile_index;
	if (carry == 0u)
	{
		return;
	}
	if ((uint8_t)*p_tile_index != 5u)
	{
		io_write16(boss + 0x7Eu, 0u);
		io_write16(boss + 0x7Cu, 0u);
		io_write16(boss + 0xB6u, (*p_tile_index & ~0xFF00u) | (r74 & 0xFF00u));
		*p_sprite_index = 2u;
		boss_spawn_first_group(boss, p_sprite_index, p_animation_link, p_tile_index, p_sprite_flags, &ignored, p_tile_data_table, &ignored_2, p_tile_pattern_table, p_result_carry);
		io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
		return;
	}
	io_write16(boss + 0x54u, io_read16(boss + 0x54u) + *p_tile_data_table);
	io_write16(boss + 0x54u, io_read16(boss + 0x54u) + 0x18u);
	io_write16(boss + 0x7Eu, 0u);
	io_write16(boss + 0x7Cu, 0u);
	io_write8(boss + 0x24u, 0u);
	*p_sprite_index = 0x5Eu;
	boss_spawn_first_group(boss, p_sprite_index, p_animation_link, p_tile_index, p_sprite_flags, &ignored, p_tile_data_table, &ignored_2, p_tile_pattern_table, p_result_carry);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x10u);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
}

/* Fetches a scroll tile line for the foreground layer, preserving the high word of the scroll offset and
   tile position from the previous call. */
void draw_foreground_scroll_layer(uint8_t scroll_flags, uint32_t scroll_object, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_result_carry, uint32_t *p_carry)
{
	uint32_t tile_index = *p_tile_index;
	uint32_t tile_position = *p_tile_position;
	uint32_t tile_data_table = *p_tile_data_table;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;

	fetch_scroll_line_scroll_layer(scroll_flags, scroll_object, &tile_index, p_tile_offset, p_scroll_offset, &tile_position, &tile_data_table, p_tile_pattern_table, p_result_carry, &carry);
	tile_index = (tile_index & ~0xFF00u) | (r74 & 0xFF00u);
	if (carry)
	{
		tile_index = tile_index & ~0xF8u;
		carry = (uint8_t)tile_index < 3u;
		if ((uint8_t)tile_index != 3u)
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	}
	*p_tile_index = tile_index;
	*p_tile_position = (*p_tile_position & 0xFFFF0000u) | (tile_position & 0xFFFFu);
	*p_tile_data_table = (*p_tile_data_table & 0xFFFF0000u) | (tile_data_table & 0xFFFFu);
	*p_carry = carry;
}

/* Calculates and applies velocity to an object based on its movement type, handling special cases like
   landing or sliding. */
uint32_t apply_object_velocity(uint32_t speed, uint32_t object)
{
	uint16_t d0 = 0, d1 = 0, d2 = 0;
	uint32_t a1 = 0;

	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Cu, 0u);
	d0 = io_read16(object + 0xECu);
	if (io_read8(object + 0xAu) != 1u)
		return speed;
	d1 = (uint16_t)d0;
	a1 = offset_pairs_055f14_ADDRESS + (int16_t)((d0 - 0x15u) << 2);
	d2 = DATA16(a1);
	r70 = d2;
	speed = (speed & ~0xFFFFu) | DATA16(a1 + 2u);
	r74 = speed;
	if ((io_read8(object + 0xBu) & 0x10u) != 0u)
	{
		d2 = (uint16_t)(0u - d2);
		r70 = d2;
	}
	io_write16(object + 0x78u, d2);
	io_write16(object + 0x54u, io_read16(object + 0x54u) + speed);
	if (d1 == 0x18u)
	{
		io_write16(object + 0x22u, io_read16(object + 0x22u) & ~0x10u);
		io_write16(object + 0x7Cu, 0x400u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0xFFC0u);
		io_write8(object + 0x35u, io_read8(object + 0x35u) + 1u);
	}
	return speed;
}

/* Advances the boss's scroll timer, spawns its first group when the timer was zero, and charges or
   checks the background tile when it goes negative. */
void boss_scroll_timer_update(uint32_t boss, uint32_t *p_scroll_speed, uint32_t *p_tile_data, uint32_t *p_sprite_flags, uint32_t *p_tile_offset, uint32_t *p_tile_position, uint32_t *p_source_data, uint32_t *p_sound_data, uint32_t *p_source_data_2)
{
	uint32_t zero = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0;

	*p_scroll_speed = io_read16(boss + 0x7Eu);
	t1 = io_read16(boss + 0x7Cu) + *p_scroll_speed;
	zero = t1 == 0u;
	io_write16(boss + 0x7Cu, t1);
	if ((int16_t)t1 < 0)
	{
		clamp_object_timer(boss);
		if ((io_read8(boss + 0x37u) & 0x40u) == 0u)
		{
			boss_check_background_tile(boss, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_tile_position, p_source_data, p_sound_data, p_source_data_2);
			return;
		}
		set_object_hitbox_state(boss);
		horse_rider_charge_or_fire(boss, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		return;
	}
	if (zero)
	{
		*p_scroll_speed = 3u;
		boss_spawn_first_group(boss, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, &ignored, p_source_data, &ignored_2, p_sound_data, p_source_data_2);
		io_write8(boss + 0x24u, 0u);
		io_write8(boss + 6u, 8u);
	}
}

/* Decrements the horse rider's countdown timer and triggers the boss stage enter action when the timer
   reaches one. */
void horse_rider_countdown_check(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_y_position, uint32_t *p_sprite_data, uint32_t *p_sprite_flags, uint32_t *p_sound_number, uint32_t *p_source_data, uint32_t *p_sound_data)
{
	uint32_t ignored = 0, ignored_2 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(horse_rider + 0x34u);
	io_write8(horse_rider + 0x34u, t1 - 1u);
	if (t1 == 1u)
		boss_stage_enter_action(horse_rider, p_sprite_index, p_y_position, p_sprite_data, p_sprite_flags, &ignored, p_sound_number, &ignored_2, p_source_data, p_sound_data);
}

/* Initializes the boss's animation and scroll state, spawns a group of members, plays a sound, and fires
   the boss's first projectile. */
void boss_stage_enter_action(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_count, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_sound_number, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_result_carry)
{
	uint32_t carry = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0xDE7Au);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x4002u);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
	io_write16(boss + 0x7Au, 0u);
	io_write16(boss + 0x78u, 0u);
	io_write16(boss + 0x7Cu, io_read16(boss + 0xB4u));
	io_write16(boss + 0x7Eu, 0xFFC0u);
	count = 0x3Fu;
	r65 = 0x3Fu;
	spawn_boss_group_plain(boss, &count, p_count, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_result_carry);
	boss_group_spawn_facing_right(boss, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_count_3, &ignored_2, p_source_data, p_object_slot, p_result_carry, &carry);
	carry = advance_sprite_scroll(boss);
	io_write16(boss + 0xAEu, 0xFFD7u);
	io_write8(boss + 0x24u, 1u);
	*p_sound_number = 0x1Cu;
	*p_result_carry = queue_or_play_sound((uint8_t)*p_sound_number, *p_result_carry);
	boss_fire_projectile(boss, p_sprite_flags, p_sprite_attributes, p_sound_number, p_result_carry);
}

/* Checks the boss's facing direction and spawns a projectile in the correct direction when facing right. */
void boss_fire_projectile(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count, uint32_t *p_projectile_slot)
{
	uint32_t sprite_index = *p_sprite_index;
	uint8_t x_high_byte = 0;
	uint16_t d0 = 0, y_high_byte = 0;

	d0 = io_read16(boss + 0x36u) & 0xFu;
	r65 = d0;
	if (d0 != 4u)
		return;
	x_high_byte = 0x80u;
	r65 = 0x80u;
	y_high_byte = 8u;
	r67 = 8u;
	spawn_boss_projectile(x_high_byte, y_high_byte, boss, &sprite_index, p_sprite_flags, p_count, p_projectile_slot);
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
}

/* Decrements the horse rider's timer, spawns a boss group and sets state when it expires, or clamps it
   and triggers a charge or fire when it goes negative. */
void step_horse_rider_timer(uint32_t horse_rider, uint32_t *p_timer_low, uint32_t *p_output_1, uint32_t *p_output_2, uint32_t *p_output_3, uint32_t *p_output_4, uint32_t *p_output_5, uint32_t *p_output_6)
{
	uint32_t negative = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0;

	*p_timer_low = (*p_timer_low & ~0xFFFFu) | io_read16(horse_rider + 0x7Eu);
	t1 = io_read16(horse_rider + 0x7Cu) + *p_timer_low;
	negative = t1 >> 15;
	io_write16(horse_rider + 0x7Cu, t1);
	if (t1 == 0u)
	{
		*p_timer_low = 0x40u;
		r65 = 0x40u;
		spawn_boss_group_plain(horse_rider, p_timer_low, p_output_1, p_output_2, p_output_3, &ignored, p_output_4, &ignored_2, p_output_5, p_output_6);
		io_write8(horse_rider + 6u, 0x10u);
		return;
	}
	if (negative == 0u)
	{
		return;
	}
	clamp_object_timer(horse_rider);
	if ((io_read8(horse_rider + 0x23u) & 0x40u) == 0u)
	{
		*p_timer_low = (*p_timer_low & ~0xFFFFu) | io_read16(horse_rider + 0x54u);
		if (io_read16(horse_rider + 0xACu) < (uint16_t)*p_timer_low)
		{
			io_write8(horse_rider + 0x38u, 1u);
			return;
		}
	}
	io_write8(horse_rider + 0x24u, 0u);
	if ((io_read8(horse_rider + 0x37u) & 0x40u) == 0u || (io_read8(horse_rider + 0x36u) & 8u) != 0u)
	{
		return;
	}
	set_object_hitbox_state(horse_rider);
	io_write8(horse_rider + 6u, 0x20u);
	if ((io_read8(horse_rider + 0x23u) & 0x40u) == 0u)
	{
		horse_rider_charge_or_fire(horse_rider, p_timer_low, p_output_1, p_output_2, p_output_3, p_output_4, p_output_5, p_output_6);
		return;
	}
	io_write16(horse_rider + 0x54u, io_read16(horse_rider + 0x54u) - 8u);
	horse_rider_charge_or_fire(horse_rider, p_timer_low, p_output_1, p_output_2, p_output_3, p_output_4, p_output_5, p_output_6);
}

/* Adjusts the boss's vertical speed and position based on its phase and facing direction, updating the
   sprite offset. */
void boss_update_vertical_movement(uint32_t boss, uint32_t *p_vertical_speed, uint32_t *p_sprite_flags)
{
	uint32_t vertical_speed = *p_vertical_speed;
	uint16_t sprite_flags = (uint16_t)*p_sprite_flags;
	uint16_t d0 = 0, d2 = 0, d4 = 0;

	vertical_speed = apply_group_vertical_speed(vertical_speed, boss);
	d0 = io_read16(boss + 0xECu);
	if (io_read8(boss + 0xAu) == 1u)
	{
		vertical_speed = (vertical_speed & ~0xFFFFu) | 0x10u;
		d2 = 0xFFEFu;
		r70 = 0xFFEFu;
		sprite_flags = 0x14u;
		r74 = 0x14u;
		d4 = 6u;
		if (d0 == 0x1Eu)
		{
			vertical_speed = (vertical_speed & ~0xFFFFu) | 4u;
			d2 = 0xFFF3u;
			r70 = 0xFFF3u;
			sprite_flags = 0x18u;
			r74 = 0x18u;
			d4 = 8u;
			io_write16(boss + 0x68u, 8u);
			io_write16(boss + 0x6Au, 4u);
			io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
		}
		io_write16(boss + 0x54u, io_read16(boss + 0x54u) - vertical_speed);
		io_write16(boss + 0xAEu, d2);
		io_write16(boss + 0x64u, sprite_flags);
		io_write16(boss + 0x66u, d4);
	}
	*p_vertical_speed = vertical_speed;
	*p_sprite_flags = (*p_sprite_flags & 0xFFFF0000u) | sprite_flags;
}

/* Spawns the boss's attack projectiles or a new sprite group depending on its facing direction and
   attack counter, then decrements the counter. */
void boss_fire_attack(uint32_t boss, uint32_t *p_result_flags, uint32_t *p_result_action, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_projectile_count, uint32_t *p_object_slot, uint32_t *p_projectile_slot)
{
	uint32_t result_action = *p_result_action;
	uint32_t ignored = 0, ignored_2 = 0, result_flags = 0;
	uint8_t t1 = 0, t2 = 0;

	if ((int16_t)io_read16(boss + 0x78u) < 0)
	{
		result_flags = io_read16(boss + 0x36u);
		result_action = (result_action & ~0xFFFFu) | result_flags;
		if ((result_flags & 0x8020u) != 0u)
		{
			result_flags = 5u;
			boss_spawn_first_group(boss, &result_flags, &result_action, p_sprite_flags, p_sprite_attributes, &ignored, p_projectile_count, &ignored_2, p_object_slot, p_projectile_slot);
			io_write16(boss + 0x54u, io_read16(boss + 0x54u) + 4u);
			io_write16(boss + 0xAEu, 0xFFEFu);
			io_write16(boss + 0x64u, 0xDu);
			io_write16(boss + 0x66u, 6u);
			io_write16(boss + 0x68u, 0u);
			io_write16(boss + 0x6Au, 0u);
			io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
		}
		else
		{
			result_action = result_action & ~0xFFF0u;
			if ((uint16_t)result_action == 2u)
			{
				result_flags = 5u;
				boss_spawn_first_group(boss, &result_flags, &result_action, p_sprite_flags, p_sprite_attributes, &ignored, p_projectile_count, &ignored_2, p_object_slot, p_projectile_slot);
				io_write16(boss + 0x54u, io_read16(boss + 0x54u) + 4u);
				io_write16(boss + 0xAEu, 0xFFEFu);
				io_write16(boss + 0x64u, 0xDu);
				io_write16(boss + 0x66u, 6u);
				io_write16(boss + 0x68u, 0u);
				io_write16(boss + 0x6Au, 0u);
				io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
			}
			else
			{
				result_action = apply_group_vertical_speed(result_action, boss);
				result_flags = (result_flags & ~0xFFu) | io_read8(boss + 0x34u);
				t1 = result_flags & 3u;
				result_flags = (result_flags & ~0xFFu) | t1;
				if (t1 == 0u)
				{
					result_flags = io_read16(boss + 0x36u);
					result_flags = result_flags & 7u;
					if (result_flags == 4u)
					{
						result_flags = 0x40u;
						result_action = (result_action & ~0xFFFFu) | 4u;
						r65 = result_flags;
						spawn_boss_projectile_type2((uint8_t)result_flags, (uint16_t)result_action, boss, p_sprite_flags, p_sprite_attributes, p_projectile_count, p_projectile_slot);
					}
					else
						spawn_boss_projectile_attack(boss, p_sprite_flags, p_sprite_attributes, p_projectile_count, p_projectile_slot);
				}
				t2 = io_read8(boss + 0x34u);
				io_write8(boss + 0x34u, t2 - 1u);
				if (t2 == 1u)
				{
					result_flags = 5u;
					boss_spawn_first_group(boss, &result_flags, &result_action, p_sprite_flags, p_sprite_attributes, &ignored, p_projectile_count, &ignored_2, p_object_slot, p_projectile_slot);
					io_write16(boss + 0x54u, io_read16(boss + 0x54u) + 4u);
					io_write16(boss + 0xAEu, 0xFFEFu);
					io_write16(boss + 0x64u, 0xDu);
					io_write16(boss + 0x66u, 6u);
					io_write16(boss + 0x68u, 0u);
					io_write16(boss + 0x6Au, 0u);
					io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
				}
			}
		}
	}
	else
	{
		result_flags = io_read16(boss + 0x36u);
		result_action = (result_action & ~0xFFFFu) | result_flags;
		if ((result_flags & 0x4010u) != 0u)
		{
			result_flags = 5u;
			boss_spawn_first_group(boss, &result_flags, &result_action, p_sprite_flags, p_sprite_attributes, &ignored, p_projectile_count, &ignored_2, p_object_slot, p_projectile_slot);
			io_write16(boss + 0x54u, io_read16(boss + 0x54u) + 4u);
			io_write16(boss + 0xAEu, 0xFFEFu);
			io_write16(boss + 0x64u, 0xDu);
			io_write16(boss + 0x66u, 6u);
			io_write16(boss + 0x68u, 0u);
			io_write16(boss + 0x6Au, 0u);
			io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
		}
		else
		{
			result_action = result_action & ~0xFFF0u;
			if ((uint16_t)result_action == 1u)
			{
				result_flags = 5u;
				boss_spawn_first_group(boss, &result_flags, &result_action, p_sprite_flags, p_sprite_attributes, &ignored, p_projectile_count, &ignored_2, p_object_slot, p_projectile_slot);
				io_write16(boss + 0x54u, io_read16(boss + 0x54u) + 4u);
				io_write16(boss + 0xAEu, 0xFFEFu);
				io_write16(boss + 0x64u, 0xDu);
				io_write16(boss + 0x66u, 6u);
				io_write16(boss + 0x68u, 0u);
				io_write16(boss + 0x6Au, 0u);
				io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
			}
			else
			{
				result_action = apply_group_vertical_speed(result_action, boss);
				result_flags = (result_flags & ~0xFFu) | io_read8(boss + 0x34u);
				t1 = result_flags & 3u;
				result_flags = (result_flags & ~0xFFu) | t1;
				if (t1 == 0u)
				{
					result_flags = io_read16(boss + 0x36u);
					result_flags = result_flags & 7u;
					if (result_flags == 4u)
					{
						result_flags = 0x40u;
						result_action = (result_action & ~0xFFFFu) | 4u;
						r65 = result_flags;
						spawn_boss_projectile_type2((uint8_t)result_flags, (uint16_t)result_action, boss, p_sprite_flags, p_sprite_attributes, p_projectile_count, p_projectile_slot);
					}
					else
						spawn_boss_projectile_attack(boss, p_sprite_flags, p_sprite_attributes, p_projectile_count, p_projectile_slot);
				}
				t2 = io_read8(boss + 0x34u);
				io_write8(boss + 0x34u, t2 - 1u);
				if (t2 == 1u)
				{
					result_flags = 5u;
					boss_spawn_first_group(boss, &result_flags, &result_action, p_sprite_flags, p_sprite_attributes, &ignored, p_projectile_count, &ignored_2, p_object_slot, p_projectile_slot);
					io_write16(boss + 0x54u, io_read16(boss + 0x54u) + 4u);
					io_write16(boss + 0xAEu, 0xFFEFu);
					io_write16(boss + 0x64u, 0xDu);
					io_write16(boss + 0x66u, 6u);
					io_write16(boss + 0x68u, 0u);
					io_write16(boss + 0x6Au, 0u);
					io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
				}
			}
		}
	}
	*p_result_flags = result_flags;
	*p_result_action = result_action;
}

/* Applies the group's vertical speed and, for the active boss type, sets its movement zone and spawns
   the boss group. */
void boss_group_movement_step(uint32_t boss, uint32_t *p_sprite_flags, uint32_t *p_speed, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_result_data, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data)
{
	uint32_t result_data = *p_result_data;
	uint32_t carry = 0;
	uint16_t d2 = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	*p_speed = apply_group_vertical_speed(*p_speed, boss);
	*p_sprite_flags = io_read16(boss + 0xECu);
	if (*p_sprite_flags == 0x21u)
	{
		io_write16(boss + 0x78u, 0u);
		io_write16(boss + 0x7Cu, 0u);
	}
	if (io_read8(boss + 0xAu) != 1u)
	{
		return;
	}
	*p_speed = (*p_speed & ~0xFFFFu) | 0xFFFCu;
	d2 = 0xFFF3u;
	r70 = 0xFFF3u;
	io_write16(boss + 0x64u, 6u);
	io_write16(boss + 0x66u, 0xAu);
	io_write16(boss + 0x68u, 0u);
	io_write16(boss + 0x6Au, 0u);
	if (*p_sprite_flags != 0x21u)
	{
		io_write16(boss + 0x54u, io_read16(boss + 0x54u) + *p_speed);
		io_write16(boss + 0xAEu, d2);
		return;
	}
	spawn_boss_group_with_facing(boss, p_sprite_flags, p_speed, p_sprite_attributes, p_count_3, &ignored, p_active_flag, &ignored_2, p_object_slot, p_source_data);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0xDFFBu);
	io_write8(boss + 0x35u, 0u);
	io_write8(boss + 0x12u, 0u);
	io_write8(boss + 0x13u, 0u);
	horse_rider_dismount_check(boss, p_sprite_flags, p_speed, p_sprite_attributes, p_count_3, &result_data, p_active_flag, p_object_slot, p_source_data);
	carry = advance_sprite_scroll(boss);
	*p_result_data = (*p_result_data & 0xFFFF0000u) | (result_data & 0xFFFFu);
}

/* Reads the group's vertical speed at offset 0x78 and passes it with the given speed to
   set_group_vertical_speed. */
uint32_t apply_group_vertical_speed(uint32_t speed, uint32_t group)
{
	uint16_t group_index = 0;

	group_index = io_read16(group + 0x78u);
	return set_group_vertical_speed(group_index, speed, group);
}

/* Sets the group's vertical speed, using a default value when the current speed is zero or one. */
uint32_t set_group_vertical_speed(uint16_t group_index, uint32_t speed, uint32_t group)
{
	uint32_t carry = 0;
	uint32_t vertical_speed = 0;

	io_write16(group + 0x78u, group_index);
	io_write16(group + 0x7Cu, 0u);
	speed = (speed & ~0xFFFFu) | io_read16(group + 0x36u);
	speed = speed & ~0xFFF8u;
	speed = (speed & ~0xFFFFu) | (uint16_t)(speed - 1u);
	if ((uint16_t)speed == 1u)
	{
		vertical_speed = 0xFC00u;
		set_object_vertical_speed(group, &vertical_speed, &carry);
		return vertical_speed;
	}
	if ((uint16_t)speed != 0u)
		return speed;
	vertical_speed = fill_000400_ADDRESS;
	set_object_vertical_speed(group, &vertical_speed, &carry);
	return vertical_speed;
}

/* Sets the object's vertical speed, negating it if the object is facing a specific direction, and clears
   the carry flag. */
void set_object_vertical_speed(uint32_t object, uint32_t *p_vertical_speed, uint32_t *p_carry)
{
	uint32_t vertical_speed = *p_vertical_speed;
	uint32_t carry = *p_carry;

	if ((io_read8(object + 0xBu) & 0x10u) != 0u)
		vertical_speed = (uint16_t)(0u - vertical_speed);
	vertical_speed = (int16_t)vertical_speed;
	carry = 0u;
	io_write16(object + 0x7Cu, vertical_speed);
	r67 = vertical_speed & 0xFFu;
	*p_vertical_speed = vertical_speed;
	*p_carry = carry;
}

/* Decrements the boss's spawn timer and when it reaches one, spawns a group of members facing right,
   sets their horizontal speed based on the boss's facing direction, and resets the timer. */
void boss_group_spawn_on_timer(uint32_t boss, uint32_t *p_speed, uint32_t *p_count, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_result_carry)
{
	uint32_t speed = *p_speed;
	uint32_t carry = 0;
	uint32_t count = 0, d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint16_t t1 = 0;

	t1 = io_read16(boss + 0x32u);
	io_write16(boss + 0x32u, t1 - 1u);
	if (t1 != 1u)
		return;
	count = 2u;
	r65 = 2u;
	spawn_boss_group_plain(boss, &count, p_count, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_result_carry);
	boss_group_spawn_facing_right(boss, &d0, p_sprite_flags, p_sprite_attributes, &ignored_2, p_active_flag, &ignored_4, p_object_slot, p_result_carry, &carry);
	io_write16(boss + 0x32u, 0x10u);
	d0 = (d0 & ~0xFFFFu) | 0x200u;
	if ((io_read8(boss + 0xBu) & 0x10u) == 0u)
		d0 = (d0 & ~0xFFFFu) | (uint16_t)(0u - d0);
	io_write16(boss + 0x78u, d0);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
	*p_speed = d0;
}

/* Decrements the boss's group timer; when it reaches one, the boss spawns its first group with sprite
   index 0x25 and advances the step, otherwise the timer resets to 60 and the step counter increases. */
void boss_tick_group_timer(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0;

	t1 = io_read16(boss + 0x32u);
	io_write16(boss + 0x32u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write16(boss + 0x78u, 0u);
	if (io_read8(boss + 0x20u) == 3u)
	{
		*p_sprite_index = 0x25u;
		boss_spawn_first_group(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored, p_active_flag, &ignored_2, p_source_data, p_source_data_2);
		io_write8(boss + 0x35u, 0x20u);
		return;
	}
	io_write16(boss + 0x32u, 0x3Cu);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
}

/* Counts down the boss's timer and spawns the boss group on expiry, or adjusts its horizontal position
   each frame. */
void boss_countdown_or_move(uint32_t boss, uint32_t *p_remaining_time, uint32_t *p_speed, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_result_data, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data)
{
	uint32_t speed = *p_speed;
	uint32_t result_data = *p_result_data;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0, t2 = 0;

	t1 = io_read16(boss + 0x32u);
	io_write16(boss + 0x32u, t1 - 1u);
	if (t1 == 1u)
	{
		boss_spawn_with_facing(boss, &d0, &speed, p_sprite_attributes, p_count_3, &ignored, p_active_flag, &ignored_2, p_object_slot, p_source_data);
		io_write8(boss + 0x22u, io_read8(boss + 0x22u) & 0x7Fu);
		io_write8(boss + 0x35u, 0u);
		io_write8(boss + 0x12u, 0u);
		horse_rider_dismount_check(boss, &d0, &speed, p_sprite_attributes, p_count_3, &result_data, p_active_flag, p_object_slot, p_source_data);
	}
	else
	{
		d0 = io_read16(boss + 0x32u);
		speed = (speed & ~0xFFFFu) | 1u;
		t2 = d0 & 1u;
		d0 = t2;
		if (t2 != 0u)
			speed = (speed & ~0xFFFFu) | (uint16_t)(0u - speed);
		io_write16(boss + 0x50u, io_read16(boss + 0x50u) + speed);
	}
	*p_remaining_time = d0;
	*p_speed = speed;
	*p_result_data = (*p_result_data & 0xFFFF0000u) | (result_data & 0xFFFFu);
}

/* Decrements the boss's byte-sized spawn timer and when it reaches one, resets the boss's state, spawns
   a group of members facing right, and advances the sprite scroll. */
void boss_group_spawn_on_byte_timer(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_count, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_result_carry)
{
	uint32_t carry = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(boss + 0x32u);
	io_write8(boss + 0x32u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(boss + 0x22u, io_read8(boss + 0x22u) & 0x7Fu);
	io_write8(boss + 0x35u, 0u);
	io_write8(boss + 0x12u, 0u);
	io_write8(boss + 0x2Cu, 3u);
	io_write8(boss + 0x2Eu, io_read8(boss + 0x2Eu) + 1u);
	carry = advance_sprite_scroll(boss);
	count = 0x34u;
	r65 = 0x34u;
	spawn_boss_group_plain(boss, &count, p_count, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_result_carry);
	boss_group_spawn_facing_right(boss, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, p_active_flag, &ignored_4, p_object_slot, p_result_carry, &carry);
}

/* Adds the boss's velocity to its group timer; when it reaches zero the boss spawns a plain group, and
   when it goes negative the timer is clamped and the horse rider charges or fires. */
void boss_update_group_timer(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t negative = 0;
	uint32_t ignored = 0, ignored_2 = 0, sprite_index = 0;
	uint16_t t1 = 0;

	sprite_index = io_read16(boss + 0x7Eu);
	t1 = io_read16(boss + 0x7Cu) + sprite_index;
	negative = t1 >> 15;
	io_write16(boss + 0x7Cu, t1);
	if (t1 == 0u)
	{
		sprite_index = 0x40u;
		r65 = 0x40u;
		spawn_boss_group_plain(boss, &sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored, p_active_flag, &ignored_2, p_source_data, p_source_data_2);
	}
	else if (negative)
	{
		clamp_object_timer(boss);
		io_write8(boss + 0x24u, 0u);
		if ((io_read8(boss + 0x37u) & 0x40u) != 0u)
			horse_rider_charge_or_fire(boss, &sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_active_flag, p_source_data, p_source_data_2);
	}
	*p_sprite_index = sprite_index;
}

/* An empty function that does nothing. */
void noop_placeholder(void)
{
}

/* Counts down the boss's group timer and, when it expires, spawns groups and projectiles or flips the
   boss group depending on direction. */
void boss_run_group_timer(uint32_t boss, uint32_t *p_timer_result, uint32_t *p_sprite_index, uint32_t *p_tile_index, uint32_t *p_sprite_flags, uint32_t *p_screen_y, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_result_carry)
{
	uint32_t screen_y = *p_screen_y;
	uint32_t negative = 0;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0;

	d0 = io_read16(boss + 0x7Eu);
	t1 = io_read16(boss + 0x7Cu) + d0;
	negative = t1 >> 15;
	io_write16(boss + 0x7Cu, t1);
	if (t1 == 0u)
	{
		if ((io_read8(boss + 0x23u) & 8u) != 0u)
		{
			d0 = 0x12E00CCu;
			r65 = 0x12E00CCu;
			spawn_boss_group_with_special_flip(boss, &d0, p_sprite_index, p_sprite_flags, &ignored_4, p_result_carry);
			spawn_boss_group_with_position(boss, &d0, p_tile_index, p_sprite_flags, &ignored_4, p_tile_data_table, &ignored_5, p_tile_pattern_table, p_result_carry);
			io_write16(boss + 0x64u, 8u);
			io_write16(boss + 0x66u, 0xCu);
			io_write16(boss + 0x68u, 4u);
			io_write16(boss + 0x6Au, 0x18u);
		}
	}
	else if (negative)
	{
		clamp_object_timer(boss);
		d0 = io_read16(boss + 0x54u);
		t2 = io_read16(boss + 0xE0u);
		t3 = d0;
		d0 = (uint16_t)(t3 - t2);
		if (t3 <= t2)
		{
			io_write16(boss + 0x54u, io_read16(boss + 0xE0u));
			io_write16(boss + 0x7Au, 0u);
			io_write16(boss + 0x78u, 0u);
			io_write16(boss + 0x7Eu, 0u);
			io_write16(boss + 0x7Cu, 0u);
			io_write16(boss + 0xD4u, 0u);
			io_write8(boss + 0xE5u, 0u);
			io_write16(boss + 0xB6u, io_read16(boss + 0x36u));
			d0 = io_read16(boss + 0x36u);
			d0 = d0 & 7u;
			if (d0 == 4u)
			{
				d0 = 0x5Bu;
				*p_sprite_index &= ~0xFFFFu;
				r65 = d0;
				r67 = 0u;
				spawn_boss_projectile((uint8_t)d0, (uint16_t)*p_sprite_index, boss, &ignored, p_sprite_flags, &ignored_2, &ignored_3);
			}
			io_write8(boss + 0x35u, 0u);
			io_write8(boss + 0x12u, 0u);
			io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0xB3FDu);
			d0 = 0x513Eu;
			boss_spawn_group_reversed(boss, &d0, p_sprite_index, p_sprite_flags, p_result_carry);
			spawn_boss_group_with_position(boss, &d0, p_tile_index, p_sprite_flags, &ignored_4, p_tile_data_table, &ignored_5, p_tile_pattern_table, p_result_carry);
			spawn_boss_projectile_type_a(boss, p_tile_index, p_sprite_flags, &screen_y, &ignored_4, p_tile_data_table, p_result_carry);
			io_write16(boss + 0x64u, 8u);
			io_write16(boss + 0x66u, 0xBu);
			io_write16(boss + 0x68u, 0u);
			io_write16(boss + 0x6Au, 0x21u);
		}
	}
	*p_timer_result = d0;
	*p_screen_y = (*p_screen_y & 0xFFFF0000u) | (screen_y & 0xFFFFu);
}

/* Clears the boss's facing flag bit, resets and spawns a group of riders, then restores the flag and
   sets the spawn counter. */
void boss_clear_flag_spawn_group(uint32_t boss, uint32_t *p_scroll_flags, uint32_t *p_action_flags, uint32_t *p_sprite_attributes, uint32_t *p_source_data, uint32_t *p_sound_data, uint32_t *p_source_data_2)
{
	uint32_t carry = 0;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack = 0;

	if ((io_read8(boss + 0x22u) & 2u) != 0u)
		return;
	io_write8(boss + 0x13u, 0u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x10u);
	d0 = io_read16(boss + 0x22u);
	d0 = d0 & 0x8000u;
	stack = d0;
	io_write8(boss + 0x22u, io_read8(boss + 0x22u) & 0x7Fu);
	boss_reset_and_spawn_group(boss, &ignored, p_action_flags, p_sprite_attributes, &ignored_2, p_source_data, &ignored_3, p_sound_data, p_source_data_2, &carry);
	*p_scroll_flags = stack;
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | *p_scroll_flags);
	io_write8(boss + 0x35u, 0x18u);
}

/* Resets the boss's combat state, spawns the first group and a facing-right group, then adjusts the
   spawn position and clears the timers. */
void boss_spawn_group_and_face_right(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	if ((io_read8(boss + 0x22u) & 2u) != 0u)
		return;
	io_write8(boss + 0x13u, 0u);
	io_write8(boss + 0x35u, 6u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x802u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0xBE7Fu);
	carry = reset_object_combat_state(boss);
	*p_sprite_index = 0x5Eu;
	boss_spawn_first_group(boss, p_sprite_index, p_animation_link, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data_2);
	boss_group_spawn_facing_right(boss, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, p_active_flag, &ignored_4, p_source_data, p_source_data_2, &carry);
	io_write16(boss + 0x54u, io_read16(boss + 0x54u) + 0x10u);
	io_write16(boss + 0x7Au, 0u);
	io_write16(boss + 0x78u, 0u);
}

/* When the boss's movement flags are clear, advances the scroll, spawns with facing, resets the counter,
   and spawns a group with sound. */
void boss_scroll_spawn_reset(uint32_t boss, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_sound_data, uint32_t *p_source_data_2)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;
	uint16_t t1 = 0;

	*p_sprite_flags = io_read16(boss + 0x22u);
	t1 = *p_sprite_flags & 0x1200u;
	*p_sprite_flags = t1;
	if (t1 != 0u)
	{
		return;
	}
	io_write8(boss + 0x13u, 0u);
	carry = advance_sprite_scroll(boss);
	boss_spawn_with_facing(boss, &ignored, &ignored_2, &ignored_3, p_count, &ignored_4, &ignored_5, &ignored_6, &ignored_7, p_source_data_2);
	io_write16(boss + 0x78u, io_read16(boss + 0xB2u));
	io_write8(boss + 0x32u, 0u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 2u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x181u);
	io_write8(boss + 0x35u, 1u);
	boss_spawn_group_with_sound(boss, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_count, &ignored_4, p_source_data, &ignored_6, p_sound_data, p_source_data_2, &carry);
}

/* Checks the boss's state flags; if clear, resets the step, clears the timers, spawns a group with
   scrolling, and resets the combat state. */
void boss_spawn_group_and_scroll(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_tile_offset, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t carry = 0;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0;

	d0 = io_read16(boss + 0x22u);
	t1 = d0 & 0x1200u;
	*p_sprite_index = t1;
	if (t1 == 0u)
	{
		io_write8(boss + 0x13u, 0u);
		io_write8(boss + 0x6Du, 0u);
		io_write8(boss + 0x35u, 4u);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x800u);
		io_write16(boss + 0x7Au, 0u);
		io_write16(boss + 0x78u, 0u);
		boss_group_spawn_and_scroll(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_tile_offset, &ignored, p_active_flag, &ignored_2, p_source_data, p_source_data_2);
		carry = reset_object_combat_state(boss);
	}
}

/* Checks the boss's state flags; if clear, resets the step and delegates to boss_enter_left to begin the
   boss's left-side entrance. */
void boss_enter_from_left(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t carry = 0;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0;

	d0 = io_read16(boss + 0x22u);
	t1 = d0 & 0x1200u;
	*p_sprite_index = t1;
	if (t1 == 0u)
	{
		io_write8(boss + 0x13u, 0u);
		boss_enter_left(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored, p_active_flag, &ignored_2, p_source_data, p_source_data_2, &carry);
	}
}

/* Checks the boss's movement flags and, when clear, triggers the boss's right-side entrance. */
void boss_enter_right_check(uint32_t boss, uint32_t *p_movement_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;
	uint16_t t1 = 0;

	*p_movement_flags = io_read16(boss + 0x22u);
	t1 = *p_movement_flags & 0x1200u;
	*p_movement_flags = t1;
	if (t1 != 0u)
	{
		return;
	}
	io_write8(boss + 0x13u, 0u);
	boss_spawn_riders_if_ready(boss, &ignored, &ignored_2, &ignored_3, p_count_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7, p_source_data, &carry);
	boss_enter_right(boss, p_movement_flags, p_sprite_index, p_sprite_attributes, p_count_3, &ignored_4, p_active_flag, &ignored_6, p_object_slot, p_source_data, &carry);
}

/* Spawns the boss's first group with speed when its spawn flag is clear, then stores the scroll offset. */
void boss_spawn_group_on_ready(uint32_t boss, uint32_t *p_scroll_offset, uint32_t *p_sprite_index, uint32_t *p_vertical_speed, uint32_t *p_tile_data, uint32_t *p_tile_pattern, uint32_t *p_sound_data, uint32_t *p_spawn_carry)
{
	uint32_t carry = 0;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0, scroll_offset = 0;
	uint16_t t1 = 0;

	d0 = io_read16(boss + 0x22u);
	t1 = d0 & 0x1200u;
	scroll_offset = t1;
	if (t1 == 0u)
	{
		r70 = (r70 & ~0xFFu) | (uint8_t)(io_read8(boss + 0x13u) - 1u);
		scroll_offset = io_read16(boss + 0xB2u);
		r65 = scroll_offset;
		io_write8(boss + 0x13u, 0u);
		boss_spawn_group_with_speed(boss, &scroll_offset, p_sprite_index, p_vertical_speed, p_tile_data, &ignored, p_tile_pattern, &ignored_2, p_sound_data, p_spawn_carry, &carry);
	}
	*p_scroll_offset = scroll_offset;
}

/* Reads the horse rider's spawn flags and spawns a facing-right group when the relevant flag bits are
   clear. */
void horse_rider_check_spawn_flags(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_y_position, uint32_t *p_sprite_data, uint32_t *p_sprite_flags, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_sound_data)
{
	uint32_t d0 = 0;
	uint16_t t1 = 0;

	d0 = io_read16(horse_rider + 0x22u);
	t1 = d0 & 0x1200u;
	*p_sprite_index = t1;
	if (t1 == 0u)
	{
		io_write8(horse_rider + 0x13u, 0u);
		horse_rider_spawn_facing_right(horse_rider, p_sprite_index, p_y_position, p_sprite_data, p_sprite_flags, p_active_flag, p_source_data, p_sound_data);
		io_write8(horse_rider + 0x34u, 2u);
		io_write8(horse_rider + 0x35u, 3u);
		io_write16(horse_rider + 0xB6u, io_read16(horse_rider + 0x36u));
		io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) | 0x2000u);
		io_write8(horse_rider + 0x13u, 0u);
	}
}

/* Starts the boss group's walk initialization when the object's state byte is zero, setting its walk
   speed and spawning the group. */
void boss_group_start_walk(uint32_t boss_group, uint32_t *p_state, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	if (io_read8(boss_group + 0xAu) != 0u)
		return;
	io_write16(boss_group + 0x32u, 0x34u);
	boss_group_init_walk(boss_group, p_state, p_sprite_index, p_sprite_flags, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
}

/* Initializes the boss object with a walk speed and timer, then spawns a boss group with a member count
   of sixty-eight. */
void boss_group_init_walk(uint32_t boss, uint32_t *p_state, uint32_t *p_count, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	uint16_t d0 = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	io_write8(boss + 0x35u, 0x21u);
	d0 = 0x80u;
	if ((io_read8(boss + 0xBu) & 0x10u) != 0u)
		d0 = (uint16_t)(0u - d0);
	io_write16(boss + 0x78u, d0);
	io_write16(boss + 0x7Cu, 0x300u);
	io_write16(boss + 0x7Eu, 0xFFC0u);
	*p_state = 0x44u;
	r65 = 0x44u;
	spawn_boss_group_plain(boss, p_state, p_count, p_sprite_index, p_sprite_flags, &ignored, p_active_flag, &ignored_2, p_object_slot, p_source_data_2);
}

/* Steps the horse rider boss's horizontal velocity and, when it goes negative, clears velocities and
   spawns the boss group. */
void boss_horse_rider_step(uint32_t boss, uint32_t *p_velocity_x, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_result_data, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data)
{
	uint32_t result_data = *p_result_data;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0;

	decrement_timer_if_positive(boss);
	d0 = io_read16(boss + 0x7Eu);
	t1 = io_read16(boss + 0x7Cu) + d0;
	io_write16(boss + 0x7Cu, t1);
	if ((int16_t)t1 < 0)
	{
		clamp_object_timer(boss);
		if ((io_read8(boss + 0x37u) & 0x40u) != 0u)
		{
			clear_object_velocities(boss);
			io_write16(boss + 0xD4u, 0u);
			io_write8(boss + 0xE5u, 0u);
			horse_rider_adjust_speed(*p_active_flag, boss);
			if (io_read16(boss + 0x32u) == 0u)
			{
				boss_spawn_with_facing(boss, &d0, p_sprite_index, p_sprite_attributes, p_count_3, &ignored, p_active_flag, &ignored_2, p_object_slot, p_source_data);
				io_write8(boss + 0x22u, io_read8(boss + 0x22u) & 0x7Fu);
				io_write8(boss + 0x35u, 0u);
				io_write8(boss + 0x12u, 0u);
				horse_rider_dismount_check(boss, &d0, p_sprite_index, p_sprite_attributes, p_count_3, &result_data, p_active_flag, p_object_slot, p_source_data);
			}
			else
			{
				d0 = 4u;
				r65 = 4u;
				spawn_boss_group_plain(boss, &d0, p_sprite_index, p_sprite_attributes, p_count_3, &ignored, p_active_flag, &ignored_2, p_object_slot, p_source_data);
				io_write8(boss + 0x34u, 4u);
				io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
			}
		}
	}
	*p_velocity_x = d0;
	*p_result_data = (*p_result_data & 0xFFFF0000u) | (result_data & 0xFFFFu);
}

/* Decrements the group's action timer and, when it expires, either spawns the next group or toggles
   facing and starts walking. */
void step_boss_group_action_timer(uint32_t boss_group, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_flags, uint32_t *p_carry_state, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data)
{
	uint32_t carry_state = *p_carry_state;
	uint32_t ignored = 0, ignored_2 = 0;
	uint8_t t1 = 0;

	decrement_timer_if_positive(boss_group);
	t1 = io_read8(boss_group + 0x34u);
	io_write8(boss_group + 0x34u, t1 - 1u);
	if (t1 == 1u)
	{
		if (io_read16(boss_group + 0x32u) == 0u)
		{
			boss_spawn_with_facing(boss_group, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_sprite_flags, &ignored, p_active_flag, &ignored_2, p_object_slot, p_source_data);
			io_write8(boss_group + 0x22u, io_read8(boss_group + 0x22u) & 0x7Fu);
			io_write8(boss_group + 0x35u, 0u);
			io_write8(boss_group + 0x12u, 0u);
			horse_rider_dismount_check(boss_group, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_sprite_flags, &carry_state, p_active_flag, p_object_slot, p_source_data);
		}
		else
		{
			io_write8(boss_group + 0xBu, io_read8(boss_group + 0xBu) ^ 0x10u);
			boss_group_init_walk(boss_group, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_sprite_flags, p_active_flag, p_object_slot, p_source_data);
		}
	}
	*p_carry_state = (*p_carry_state & 0xFFFF0000u) | (carry_state & 0xFFFFu);
}

/* Decrements the 16-bit timer at offset 0x32 of the object by one, but only when it is not already zero. */
void decrement_timer_if_positive(uint32_t object)
{
	if (io_read16(object + 0x32u) != 0u)
		io_write16(object + 0x32u, io_read16(object + 0x32u) - 1u);
}

/* Dispatches the boss group's current action by index, calling the matching handler for each of the
   nineteen action types. */
void dispatch_boss_group_action(uint32_t *p_action_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_flags_2, uint32_t *p_carry_state, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_boss_group, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	uint32_t action_index = *p_action_index;
	uint32_t carry_state = *p_carry_state;
	uint32_t boss_group = *p_boss_group;

	io_write8(boss_group + 0x32u, 0u);
	action_index = IN_PAGE(action_index, io_read8(boss_group + 0x35u));
	action_index = LINKED(action_index, action_index & 0xFFu);
	action_index = LINKED(action_index, (uint16_t)(action_index << 2));
	switch ((uint16_t)action_index)
	{
	case 0:
		r65 = action_index;
		boss_fire_when_idle(boss_group, p_sprite_attributes, p_sprite_flags_2, p_active_flag, p_source_data_2);
		break;
	case 4:
		check_boss_group_timer(boss_group, &action_index, p_sprite_flags, p_sprite_attributes, p_sprite_flags_2, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
		break;
	case 8:
		r65 = action_index;
		boss_group_step_timer(boss_group, &action_index, p_sprite_flags, p_sprite_attributes, p_sprite_flags_2, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
		break;
	case 12:
		boss_group_check_land(boss_group, &action_index, p_sprite_flags, p_sprite_attributes, p_sprite_flags_2, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
		break;
	case 16:
		r65 = action_index;
		group_countdown_check(boss_group, &action_index, p_active_flag, p_source_data_2);
		break;
	case 20:
		r65 = action_index;
		boss_set_jump_velocity(boss_group, &action_index, p_sprite_flags, p_sprite_attributes, p_sprite_flags_2, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
		break;
	case 24:
		r65 = action_index;
		check_boss_group_fire_timer(boss_group, &action_index, p_sprite_flags, p_sprite_attributes, p_sprite_flags_2, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
		break;
	case 28:
		r65 = action_index;
		decrement_group_timer(boss_group, p_active_flag, p_source_data_2);
		break;
	case 32:
		boss_group_check_jump(boss_group, &action_index, p_sprite_flags, p_sprite_attributes, p_sprite_flags_2, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
		break;
	case 36:
		r65 = action_index;
		decrement_timer_wrap_counter(boss_group);
		break;
	case 40:
		r65 = action_index;
		advance_boss_countdown_spawn_group(boss_group, &action_index, p_sprite_flags, p_sprite_attributes, p_sprite_flags_2, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
		break;
	case 44:
		r65 = action_index;
		group_clear_when_inactive(boss_group, &action_index, p_active_flag, p_source_data_2);
		break;
	case 48:
		r65 = action_index;
		boss_spawn_group_on_timer(boss_group, &action_index, p_sprite_flags, p_sprite_attributes, p_sprite_flags_2, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
		break;
	case 52:
		r65 = action_index;
		reset_timer_to_minimum(boss_group);
		break;
	case 56:
		r65 = action_index;
		boss_spawn_group_with_thrown_item(boss_group, &action_index, p_sprite_flags, p_sprite_attributes, p_sprite_flags_2, &carry_state, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
		break;
	case 60:
		boss_spawn_group_on_scroll(&action_index, p_sprite_flags, p_sprite_attributes, p_sprite_flags_2, p_count_3, p_active_flag, &boss_group, p_source_data, p_object_slot, p_source_data_2);
		break;
	case 64:
		check_boss_group_scroll_threshold(&action_index, p_sprite_flags, p_sprite_attributes, p_sprite_flags_2, &carry_state, p_count_3, p_active_flag, &boss_group, p_source_data, p_object_slot, p_source_data_2);
		break;
	case 68:
		r65 = action_index;
		boss_spawn_group_with_mount(boss_group, &action_index, p_sprite_flags, p_sprite_attributes, p_sprite_flags_2, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
		break;
	case 72:
		r65 = action_index;
		clear_group_on_timer_expiry(boss_group, &action_index, p_active_flag, p_source_data_2);
		break;
	}
	*p_action_index = action_index;
	*p_carry_state = (*p_carry_state & 0xFFFF0000u) | (carry_state & 0xFFFFu);
	*p_boss_group = boss_group;
}

/* Fires a projectile when the boss is idle, then sets the projectile hit box and increments the boss
   animation frame. */
void boss_fire_when_idle(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count, uint32_t *p_spawn_result)
{
	uint32_t sprite_index = *p_sprite_index;

	if (io_read8(boss + 0xAu) != 0u)
		return;
	boss_fire_projectile(boss, &sprite_index, p_sprite_flags, p_count, p_spawn_result);
	io_write16(boss + 0x78u, io_read16(boss + 0xB2u));
	io_write16(boss + 0x7Cu, 0x200u);
	io_write16(boss + 0x7Eu, 0xFFE0u);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
}

/* Loads the boss group's timer from the object, clamps it when expired, and spawns a projectile if the
   boss has the projectile-ready flag set. */
void check_boss_group_timer(uint32_t boss, uint32_t *p_state_word, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	uint32_t state_word = *p_state_word;
	uint16_t t1 = 0;

	t1 = io_read16(boss + 0x7Cu);
	state_word = (state_word & ~0xFFFFu) | t1;
	r65 = state_word;
	if ((int16_t)t1 < 0)
	{
		clamp_object_timer(boss);
		if ((io_read8(boss + 0x37u) & 0x40u) != 0u)
			boss_group_spawn_projectile(boss, &state_word, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
	}
	*p_state_word = state_word;
}

/* Spawns a boss group, adjusts the boss's movement speed, and fires a projectile if the object's state
   at offset 0x36 is four. */
void boss_group_spawn_projectile(uint32_t boss, uint32_t *p_state, uint32_t *p_count, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	uint32_t d1 = 0, state = 0;

	state = 0x2Bu;
	r65 = 0x2Bu;
	spawn_boss_group_plain(boss, &state, &d1, p_sprite_index, p_sprite_flags, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
	io_write8(boss + 0x34u, 4u);
	io_write8(boss + 0x35u, 2u);
	io_write16(boss + 0x7Au, 0u);
	io_write16(boss + 0x78u, 0u);
	*p_active_flag = horse_rider_adjust_speed(*p_active_flag, boss);
	io_write16(boss + 0x7Eu, 0u);
	io_write16(boss + 0x7Cu, 0u);
	io_write16(boss + 0x54u, io_read16(boss + 0x54u) - 0x10u);
	io_write16(boss + 0xAEu, io_read16(boss + 0xAEu) + 0x10u);
	state = (state & ~0xFFFFu) | io_read16(boss + 0x36u);
	state = state & ~0xFFF8u;
	r65 = state;
	if ((uint16_t)state == 4u)
	{
		state = (state & ~0xFFFFu) | 0x2Bu;
		r65 = state;
		d1 = 0u;
		r67 = d1;
		spawn_boss_projectile((uint8_t)state, (uint16_t)d1, boss, p_sprite_index, p_sprite_flags, p_active_flag, p_source_data_2);
	}
	*p_state = state;
	*p_count = d1;
}

/* Decrements the boss's timer byte at offset 0x34 and spawns a new group with a jump speed when the
   timer reaches one. */
void boss_group_step_timer(uint32_t boss, uint32_t *p_state, uint32_t *p_count, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	uint8_t t1 = 0;

	t1 = io_read8(boss + 0x34u);
	io_write8(boss + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	*p_state = 0x2Cu;
	r65 = 0x2Cu;
	spawn_boss_group_plain(boss, p_state, p_count, p_sprite_index, p_sprite_flags, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
	io_write16(boss + 0x7Cu, 0x180u);
	io_write16(boss + 0x7Eu, 0xFFC0u);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
}

/* Clamps the boss's timer when it drops below zero and spawns a group with cleared slots if the landing
   flag at offset 0x37 is set. */
void boss_group_check_land(uint32_t boss, uint32_t *p_state, uint32_t *p_count, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count_3, uint32_t *p_count_2, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	uint32_t ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0;

	t1 = io_read16(boss + 0x7Cu);
	*p_state = (*p_state & ~0xFFFFu) | t1;
	r65 = *p_state;
	if ((int16_t)t1 >= 0)
	{
		return;
	}
	clamp_object_timer(boss);
	if ((io_read8(boss + 0x37u) & 0x40u) == 0u)
	{
		return;
	}
	*p_state = 0x2Du;
	r65 = 0x2Du;
	spawn_boss_group_plain(boss, p_state, p_count, p_sprite_index, p_sprite_flags, p_count_3, &ignored, p_source_data, p_object_slot, &ignored_2);
	horse_rider_adjust_speed(ignored, boss);
	io_write16(boss + 0x7Eu, 0u);
	io_write16(boss + 0x7Cu, 0u);
	io_write8(boss + 0x34u, 0x20u);
	io_write8(boss + 0x35u, 4u);
	set_object_priority_flags(boss);
	clear_object_slots(boss, p_count_2, p_source_data_2);
}

/* Decrements the group's countdown timer at offset 0x34 and clears the group state when it reaches zero. */
void group_countdown_check(uint32_t group, uint32_t *p_player_index, uint32_t *p_member_count, uint32_t *p_end_address)
{
	uint32_t carry = 0;
	uint8_t t1 = 0;

	t1 = io_read8(group + 0x34u);
	io_write8(group + 0x34u, t1 - 1u);
	if (t1 == 1u)
		clear_group_state(group, p_player_index, p_member_count, p_end_address, &carry);
}

/* Clears five sub-object slots, resets the group's state fields, and clears the linked object slots. */
void clear_group_state(uint32_t group, uint32_t *p_player_index, uint32_t *p_count, uint32_t *p_end_address, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint16_t count = 0;
	uint32_t a1 = 0;
	uint16_t t1 = 0;

	a1 = group;
	count = 5u;
	do
	{
		io_write16(a1, 0u);
		io_write16(a1 + 2u, 0u);
		io_write8(a1 + 0x74u, 0u);
		io_write16(a1 + 6u, 0u);
		t1 = count - 1u;
		count = t1;
		a1 += 0x80u;
	} while (t1 != 0xFFFFu);
	io_write16(group + 0x60u, 0u);
	a1 = io_read32(group + 0xE6u);
	mem_write8(a1 + 0x14u, 4u);
	mem_write8(a1 + 0x11u, 0u);
	mem_write8(a1 + 0x10u, mem_read8(a1 + 0x10u) & 0x7Fu);
	io_write8(group + 0xE5u, 0u);
	io_write8(group + 0x16u, 0u);
	clear_object_slots(group, p_count, p_end_address);
	r65 = 0u;
	carry = 0u;
	*p_player_index = io_read8(group + 0xFFu);
	unk_104174 |= shl32(1u, (int)(*p_player_index & 7u));
	*p_carry = carry;
}

/* Sets the boss's jump velocity to plus or minus 16 depending on a facing flag, spawns the first group
   with sprite index 8, and advances the step counter. */
void boss_set_jump_velocity(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t sprite_index = *p_sprite_index;

	if (io_read8(boss + 0xAu) != 0u)
		return;
	io_write16(boss + 0xACu, io_read16(boss + 0x54u) - 0x18u);
	io_write8(boss + 0xE5u, 1u);
	io_write8(boss + 0x24u, 1u);
	io_write8(boss + 0x38u, 1u);
	io_write16(boss + 0x7Cu, 0xFF00u);
	io_write16(boss + 0x7Eu, 0xFF80u);
	sprite_index = 8u;
	boss_spawn_first_group(boss, &sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x800u);
	sprite_index = 0x10u;
	r65 = 0x10u;
	if ((io_read8(boss + 0xBu) & 0x10u) == 0u)
	{
		sprite_index = (uint16_t)(0u - sprite_index);
		r65 = sprite_index;
	}
	io_write16(boss + 0x50u, io_read16(boss + 0x50u) + sprite_index);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
	*p_sprite_index = sprite_index;
}

/* Checks whether the boss group's fire timer has expired, toggles the facing direction, nudges the
   position, and spawns a projectile if the boss is ready to fire. */
void check_boss_group_fire_timer(uint32_t boss, uint32_t *p_state_word, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	uint16_t d0 = 0;

	if ((int16_t)io_read16(boss + 0x7Cu) < 0)
	{
		clamp_object_timer(boss);
		*p_state_word = (*p_state_word & ~0xFFFFu) | io_read16(boss + 0x54u);
		r65 = *p_state_word;
		if ((uint16_t)*p_state_word <= io_read16(boss + 0xACu))
		{
			io_write8(boss + 0x24u, 0u);
			if ((io_read8(boss + 0x37u) & 0x40u) != 0u)
			{
				d0 = 8u;
				if ((io_read8(boss + 0xBu) & 0x10u) == 0u)
					d0 = (uint16_t)(0u - d0);
				io_write16(boss + 0x50u, io_read16(boss + 0x50u) + d0);
				io_write8(boss + 0xBu, io_read8(boss + 0xBu) ^ 0x10u);
				boss_group_spawn_projectile(boss, p_state_word, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
				return;
			}
		}
	}
}

/* Decrements the group's timer and, when it reaches one, sets the state and clears the object slots. */
void decrement_group_timer(uint32_t group, uint32_t *p_count, uint32_t *p_end_address)
{
	uint16_t t1 = 0;

	t1 = io_read16(group + 0x32u);
	io_write16(group + 0x32u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(group + 0x34u, 0x20u);
	io_write8(group + 0x35u, 4u);
	set_object_priority_flags(group);
	clear_object_slots(group, p_count, p_end_address);
}

/* Spawns a boss group and updates the state byte when the boss's timer at offset 0x7C drops below zero. */
void boss_group_check_jump(uint32_t boss, uint32_t *p_state, uint32_t *p_count, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	uint16_t t1 = 0;

	t1 = io_read16(boss + 0x7Cu);
	*p_state = (*p_state & ~0xFFFFu) | t1;
	r65 = *p_state;
	if ((int16_t)t1 >= 0)
	{
		return;
	}
	*p_state = 0x2Au;
	r65 = 0x2Au;
	spawn_boss_group_plain(boss, p_state, p_count, p_sprite_index, p_sprite_flags, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
	io_write8(boss + 0x35u, 1u);
}

/* Decrements the timer at offset 0x32 by one; when it reaches zero it resets the timer to 64 and
   increments a byte counter at offset 0x35. */
void decrement_timer_wrap_counter(uint32_t object)
{
	uint16_t t1 = 0;

	t1 = io_read16(object + 0x32u);
	io_write16(object + 0x32u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write16(object + 0x32u, 0x40u);
		io_write8(object + 0x35u, io_read8(object + 0x35u) + 1u);
	}
}

/* Decrements the boss's spawn timer and, when it reaches one, spawns a follow-up group and clears the
   boss's object slots. */
void advance_boss_countdown_spawn_group(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0;

	t1 = io_read16(boss + 0x32u);
	io_write16(boss + 0x32u, t1 - 1u);
	if (t1 != 1u)
		return;
	spawn_boss_group_with_direction(boss, p_sprite_attributes, p_count_3, &ignored);
	*p_sprite_index = 0x21u;
	boss_spawn_followup_group(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, &ignored_2, p_source_data, p_source_data_2, &ignored, &carry);
	io_write16(boss + 0x94u, 0x40u);
	io_write16(boss + 0x90u, 0x40u);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
	clear_object_slots(boss, p_count, p_object_slot);
}

/* Clears the group state when the group's active flag at offset 0x17 is zero. */
void group_clear_when_inactive(uint32_t group, uint32_t *p_player_index, uint32_t *p_member_count, uint32_t *p_end_address)
{
	uint32_t carry = 0;

	if (io_read8(group + 0x17u) == 0u)
		clear_group_state(group, p_player_index, p_member_count, p_end_address, &carry);
}

/* When the boss's timer has expired, clamps it, reads the scroll offset, and spawns a group facing right
   if the threshold is reached. */
void boss_spawn_group_on_timer(uint32_t boss, uint32_t *p_scroll_offset, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_count_3, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_end_address)
{
	if ((int16_t)io_read16(boss + 0x7Cu) >= 0)
		return;
	clamp_object_timer(boss);
	*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | io_read16(boss + 0x54u);
	r65 = *p_scroll_offset;
	if (io_read16(boss + 0xE0u) < (uint16_t)*p_scroll_offset)
	{
		return;
	}
	io_write16(boss + 0x54u, io_read16(boss + 0xE0u));
	boss_spawn_group_facing_right(boss, p_scroll_offset, p_sprite_index, p_animation_link, p_sprite_flags, p_count_3, p_object_slot, p_source_data, p_source_data_2, p_end_address);
}

/* Clears the boss's velocities, spawns a first group then a facing-right group, and advances the boss's
   state counter. */
void boss_spawn_group_facing_right(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	io_write16(boss + 0x7Au, 0u);
	io_write16(boss + 0x78u, 0u);
	io_write16(boss + 0x7Eu, 0u);
	io_write16(boss + 0x7Cu, 0u);
	io_write8(boss + 2u, io_read8(boss + 2u) | 0x10u);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0xC0Au);
	*p_sprite_index = (uint8_t)(0x3Au + io_read8(boss + 0xD4u));
	boss_spawn_first_group(boss, p_sprite_index, p_animation_link, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_object_slot);
	boss_group_spawn_facing_right(boss, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
}

/* Resets the 16-bit field at offset 0x50 to 16 when it drops below 16, and clears all bits except bit 4
   of the byte at offset 2. */
void reset_timer_to_minimum(uint32_t object)
{
	if (io_read16(object + 0x50u) < 0x10u)
	{
		io_write16(object + 0x50u, 0x10u);
		io_write8(object + 2u, io_read8(object + 2u) & 0x10u);
	}
}

/* When the boss's timer has expired, clamps it and spawns a group facing right with a projectile if the
   threshold is reached. */
void boss_spawn_group_with_thrown_item(uint32_t boss, uint32_t *p_scroll_offset, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_projectile_type, uint32_t *p_screen_y, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_end_address)
{
	uint32_t scroll_offset = *p_scroll_offset;
	uint32_t projectile_type = *p_projectile_type;

	if ((int16_t)io_read16(boss + 0x7Cu) < 0)
	{
		clamp_object_timer(boss);
		scroll_offset = (scroll_offset & ~0xFFFFu) | io_read16(boss + 0x54u);
		r65 = scroll_offset;
		if ((uint16_t)scroll_offset <= io_read16(boss + 0xE0u))
		{
			io_write16(boss + 0x54u, io_read16(boss + 0xE0u));
			io_write16(boss + 0x7Au, 0xFFF0u);
			io_write8(boss + 0x35u, 0xFu);
			scroll_offset = 0x49u;
			boss_spawn_group_with_projectile(boss, &scroll_offset, p_sprite_index, p_animation_link, p_sprite_flags, &projectile_type, p_screen_y, p_object_slot, p_source_data, p_source_data_2, p_end_address);
		}
	}
	*p_scroll_offset = scroll_offset;
	*p_projectile_type = (*p_projectile_type & 0xFFFF0000u) | (projectile_type & 0xFFFFu);
}

/* Spawns a boss group facing right with a projectile type B, clears the boss's object slots, and returns
   the updated threshold. */
void boss_spawn_group_with_projectile(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_threshold, uint32_t *p_screen_y, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t threshold = *p_threshold;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	io_write16(boss + 0x7Eu, 0u);
	io_write16(boss + 0x7Cu, 0u);
	io_write16(boss + 0x54u, io_read16(boss + 0x54u) - 8u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0xC0Au);
	io_write8(boss + 2u, io_read8(boss + 2u) | 0x10u);
	boss_spawn_first_group(boss, p_sprite_index, p_animation_link, &ignored, p_sprite_attributes, p_screen_y, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
	boss_group_spawn_facing_right(boss, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_screen_y, &ignored_2, p_source_data, p_source_data_2, &ignored_5, &carry);
	spawn_boss_projectile_type_b(boss, p_sprite_flags, p_sprite_attributes, &threshold, p_screen_y, &ignored_2, &ignored_5);
	clear_object_slots(boss, p_count, p_object_slot);
	*p_threshold = (*p_threshold & 0xFFFF0000u) | (threshold & 0xFFFFu);
}

/* Reads the boss's scroll position and either updates the group's scroll or spawns a group with scroll
   when the offset exceeds the threshold. */
void boss_spawn_group_on_scroll(uint32_t *p_scroll_offset, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_count_3, uint32_t *p_group, uint32_t *p_boss, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_end_address)
{
	uint32_t scroll_offset = *p_scroll_offset;
	uint16_t t1 = 0;

	t1 = io_read16(*p_boss + 0x78u);
	scroll_offset = (scroll_offset & ~0xFFFFu) | t1;
	if (t1 == 0u)
	{
		r65 = scroll_offset;
		*p_scroll_offset = scroll_offset;
		update_group_scroll_position(p_scroll_offset, p_group, p_boss, p_end_address);
		return;
	}
	if ((int16_t)io_read16(*p_boss + 0x78u) < 0)
		scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)(0u - scroll_offset);
	if ((uint16_t)scroll_offset >= 0x11u)
	{
		r65 = scroll_offset;
		*p_scroll_offset = scroll_offset;
		update_group_scroll_position(p_scroll_offset, p_group, p_boss, p_end_address);
		return;
	}
	scroll_offset = 0x53u;
	*p_scroll_offset = scroll_offset;
	boss_spawn_group_with_scroll(p_scroll_offset, p_sprite_index, p_animation_link, p_sprite_flags, p_count_3, p_group, p_boss, p_source_data, p_source_data_2, p_end_address);
}

/* Spawns a boss group facing right with hidden flags, clears its projectile, then updates the group's
   scroll position. */
void boss_spawn_group_with_scroll(uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_scroll_offset, uint32_t *p_group, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_end_address)
{
	uint32_t group = *p_group;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	io_write16(group + 0x7Au, 0u);
	io_write16(group + 0x78u, 0u);
	io_write8(group + 3u, io_read8(group + 3u) | 0x80u);
	io_write8(group + 0x83u, io_read8(group + 0x83u) | 0x80u);
	io_write8(group + 0x103u, io_read8(group + 0x103u) | 0x80u);
	boss_spawn_first_group(group, p_sprite_index, p_animation_link, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
	boss_group_spawn_facing_right(group, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_count_3, &ignored_2, p_source_data, p_source_data_2, &ignored_5, &carry);
	clear_projectile_object(group);
	*p_group = group;
	update_group_scroll_position(p_sprite_index, p_scroll_offset, p_group, p_end_address);
}

/* Clears the group's object slots, applies its speed offset, and clears its sub-object state when the
   group is past the scroll threshold. */
void update_group_scroll_position(uint32_t *p_player_index, uint32_t *p_scroll_offset, uint32_t *p_group, uint32_t *p_end_address)
{
	uint32_t group = *p_group;
	uint32_t carry = 0;

	clear_object_slots(group, p_scroll_offset, p_end_address);
	*p_scroll_offset = apply_group_speed_offset(*p_scroll_offset, group);
	if (io_read16(group + 0x50u) < 0x70u)
	{
		if (group == SPRITE_RAM + 0x1C80u || group == SPRITE_RAM + 0x1F80u || group == SPRITE_RAM + 0x2280u || group == SPRITE_RAM + 0x2580u)
			clear_group_state(group, p_player_index, p_scroll_offset, p_end_address, &carry);
		else
		{
			group -= 0x100u;
			clear_group_state(group, p_player_index, p_scroll_offset, p_end_address, &carry);
		}
	}
	*p_group = group;
}

/* Checks the boss's entry-group scroll threshold and either advances the group's scroll position or
   spawns a new group when the threshold is reached. */
void check_boss_group_scroll_threshold(uint32_t *p_scroll_offset, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_threshold, uint32_t *p_count_3, uint32_t *p_group, uint32_t *p_boss, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_end_address)
{
	uint32_t scroll_offset = *p_scroll_offset;
	uint32_t threshold = *p_threshold;
	uint32_t boss = *p_boss;
	uint32_t ignored = 0;
	uint16_t t1 = 0;

	io_write8(boss + 2u, io_read8(boss + 2u) | 0x30u);
	scroll_offset = (scroll_offset & ~0xFFFFu) | io_read16(boss + 0xECu);
	scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)(scroll_offset - 0xE1u);
	if ((uint16_t)scroll_offset >= 2u)
	{
		scroll_offset = (scroll_offset & ~0xFFFFu) | io_read16(boss + 0xECu);
		scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)(scroll_offset - 0x2Cu);
		if ((uint16_t)scroll_offset >= 2u)
			spawn_boss_entry_group(boss, &scroll_offset, p_animation_link, p_sprite_flags, p_sprite_attributes, &threshold, p_count_3, p_source_data, p_source_data_2, &ignored);
	}
	t1 = io_read16(boss + 0x78u);
	scroll_offset = (scroll_offset & ~0xFFFFu) | t1;
	if (t1 == 0u)
	{
		r65 = scroll_offset;
		update_group_scroll_position(&scroll_offset, p_group, &boss, p_end_address);
	}
	else
	{
		if ((int16_t)io_read16(boss + 0x78u) < 0)
			scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)(0u - scroll_offset);
		if ((uint16_t)scroll_offset >= 0x11u)
		{
			r65 = scroll_offset;
			update_group_scroll_position(&scroll_offset, p_group, &boss, p_end_address);
		}
		else
		{
			io_write8(boss + 0x203u, io_read8(boss + 0x203u) | 0x80u);
			io_write8(boss + 0x283u, io_read8(boss + 0x283u) | 0x80u);
			io_write8(boss + 0x303u, io_read8(boss + 0x303u) | 0x80u);
			scroll_offset = 0x60u;
			boss_spawn_group_with_scroll(&scroll_offset, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_group, &boss, p_source_data, p_source_data_2, p_end_address);
		}
	}
	*p_scroll_offset = scroll_offset;
	*p_threshold = (*p_threshold & 0xFFFF0000u) | (threshold & 0xFFFFu);
	*p_boss = boss;
}

/* Clamps the boss's timer and spawns a group facing left with a mount if the mount flag is set. */
void boss_spawn_group_with_mount(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_d6, uint32_t *p_sound_number, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	clamp_object_timer(boss);
	if ((io_read8(boss + 0x37u) & 0x40u) != 0u)
		boss_spawn_group_with_horse(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_d6, p_sound_number, p_source_data, p_source_data_2, p_object_slot);
}

/* Spawns a boss group facing left with a mount, sets the spawn timer and plays a sound. */
void boss_spawn_group_with_horse(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_d6, uint32_t *p_sound_number, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint16_t d0 = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, sprite_index = 0;

	clear_object_velocities(boss);
	d0 = (uint16_t)(io_read16(boss + 0xAEu) + 1u);
	io_write16(boss + 0x54u, io_read16(boss + 0x54u) + d0);
	io_write16(boss + 0xAEu, io_read16(boss + 0xAEu) - d0);
	sprite_index = 0x22u;
	boss_spawn_first_group(boss, &sprite_index, p_animation_link, &ignored, p_sprite_attributes, p_d6, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
	count = 0x5Bu;
	r65 = 0x5Bu;
	boss_group_spawn_facing_left(boss, &count, p_animation_link, p_sprite_flags, p_sprite_attributes, p_d6, &ignored_2, p_source_data, p_source_data_2, &ignored_5);
	set_default_mount_scale(boss, p_sprite_index, p_object_slot);
	io_write16(boss + 0x32u, 0x40u);
	*p_sound_number = 0xBu;
	*p_object_slot = queue_or_play_sound((uint8_t)*p_sound_number, *p_object_slot);
	io_write8(boss + 0x35u, 9u);
}

/* Decrements the group's countdown timer and, when it reaches zero, clears the group's object slots and
   resets its state. */
void clear_group_on_timer_expiry(uint32_t group, uint32_t *p_player_index, uint32_t *p_scroll_offset, uint32_t *p_end_address)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(group + 0x34u);
	io_write8(group + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	clear_object_slots(group, &ignored, &ignored_2);
	clear_group_state(group, p_player_index, p_scroll_offset, p_end_address, &carry);
}

/* Clears seven 128-byte object slots starting from the pointer stored at offset 0x1C of the object,
   zeroing fields at offsets 0, 2, 6, 0x22 and 0x60 in each slot. */
void clear_object_slots(uint32_t object, uint32_t *p_count, uint32_t *p_end_address)
{
	uint32_t count = 0, end_address = 0;
	uint16_t t1 = 0;

	end_address = io_read32(object + 0x1Cu);
	count = 7u;
	do
	{
		mem_write16(end_address, 0u);
		mem_write16(end_address + 2u, 0u);
		mem_write16(end_address + 0x60u, 0u);
		mem_write16(end_address + 6u, 0u);
		mem_write8(end_address + 0x22u, 0u);
		end_address += 0x80u;
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	*p_count = count;
	*p_end_address = end_address;
}

/* Clears the boss's movement flags, looks up its animation state in the jump table, and dispatches to
   the matching boss or horse rider state handler. */
void dispatch_boss_rider_state(uint16_t speed_byte, uint32_t scroll_base, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_source_data, uint32_t *p_object, uint32_t *p_object_slot)
{
	uint32_t jump_target = 0;

	io_write8(*p_object + 0x37u, io_read8(*p_object + 0x37u) & 0xCFu);
	io_write8(*p_object + 0x32u, 0u);
	*p_animation_link = IN_PAGE(*p_animation_link, io_read8(*p_object + 0x35u));
	*p_animation_link = LINKED(*p_animation_link, *p_animation_link & 0xFFu);
	*p_animation_link = LINKED(*p_animation_link, (uint16_t)(*p_animation_link << 2));
	jump_target = code_table_0569fa[(uint16_t)*p_animation_link / 4u];
	switch (jump_target)
	{
	case horse_rider_aim_and_spawn_group_ADDRESS:
		horse_rider_aim_and_spawn_group(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case boss_aim_and_spawn_rider_group_ADDRESS:
		boss_aim_and_spawn_rider_group(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case boss_group_mount_horse_ADDRESS:
		boss_group_mount_horse(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case boss_enter_stage_fight_ADDRESS:
		boss_enter_stage_fight(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case boss_countdown_spawn_riders_ADDRESS:
		boss_countdown_spawn_riders(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case spawn_followup_group_phase_five_ADDRESS:
		spawn_followup_group_phase_five(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case advance_rider_phase_ADDRESS:
		advance_rider_phase(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case spawn_rider_group_phase_nine_ADDRESS:
		spawn_rider_group_phase_nine(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case boss_spawn_projectile_or_horse_ADDRESS:
		boss_spawn_projectile_or_horse(*p_object, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case boss_horse_rider_timer_tick_ADDRESS:
		boss_horse_rider_timer_tick(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case boss_spawn_death_explosion_ADDRESS:
		boss_spawn_death_explosion(*p_object, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case boss_horse_rider_enter_check_ADDRESS:
		boss_horse_rider_enter_check(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case boss_horse_rider_reinforce_ADDRESS:
		boss_horse_rider_reinforce(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case spawn_rider_boss_ADDRESS:
		spawn_rider_boss(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case boss_spawn_wave_by_timer_ADDRESS:
		boss_spawn_wave_by_timer(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case check_rider_duel_or_advance_ADDRESS:
		check_rider_duel_or_advance(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case spawn_duel_if_flagged_ADDRESS:
		spawn_duel_if_flagged(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case spawn_boss_group_facing_right_ADDRESS:
		spawn_boss_group_facing_right(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case update_horse_rider_group_ADDRESS:
		update_horse_rider_group(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case boss_update_and_spawn_next_ADDRESS:
		boss_update_and_spawn_next(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case boss_respawn_from_parent_ADDRESS:
		boss_respawn_from_parent(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object, p_object_slot);
		return;
	case check_rider_vertical_entry_ADDRESS:
		check_rider_vertical_entry(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case check_rider_horizontal_entry_ADDRESS:
		check_rider_horizontal_entry(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case decrement_group_spawn_counter_ADDRESS:
		decrement_group_spawn_counter(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case reset_object_counter_ADDRESS:
		reset_object_counter();
		return;
	case spawn_boss_rider_if_needed_ADDRESS:
		spawn_boss_rider_if_needed(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case boss_rider_aim_at_scroll_position_ADDRESS:
		boss_rider_aim_at_scroll_position(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case boss_respawn_clear_flag_ADDRESS:
		boss_respawn_clear_flag(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case skip_rider_state_noop_ADDRESS:
		skip_rider_state_noop();
		return;
	case boss_spawn_with_rider_source_ADDRESS:
		boss_spawn_with_rider_source(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case spawn_boss_group_on_approach_ADDRESS:
		spawn_boss_group_on_approach(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case spawn_boss_group_on_countdown_ADDRESS:
		spawn_boss_group_on_countdown(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case horse_rider_countdown_and_spawn_ADDRESS:
		horse_rider_countdown_and_spawn(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case spawn_boss_rider_group_ADDRESS:
		spawn_boss_rider_group(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case boss_rider_transition_timer_ADDRESS:
		boss_rider_transition_timer(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case decrement_object_counter_ADDRESS:
		decrement_object_counter(*p_object);
		return;
	case boss_position_check_spawn_ADDRESS:
		boss_position_check_spawn(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case check_group_position_threshold_ADDRESS:
		check_group_position_threshold(*p_object);
		return;
	case advance_boss_rider_timer_ADDRESS:
		advance_boss_rider_timer(*p_object);
		return;
	case enter_boss_rider_attack_state_ADDRESS:
		enter_boss_rider_attack_state(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case update_boss_rider_countdown_ADDRESS:
		update_boss_rider_countdown(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case horse_rider_step_ADDRESS:
		horse_rider_step(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case boss_countdown_spawn_reset_ADDRESS:
		boss_countdown_spawn_reset(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case boss_rider_prepare_group_ADDRESS:
		boss_rider_prepare_group(speed_byte, scroll_base, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case boss_rider_update_state_ADDRESS:
		boss_rider_update_state(speed_byte, scroll_base, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case update_boss_rider_combat_ADDRESS:
		update_boss_rider_combat(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case countdown_then_spawn_riders_ADDRESS:
		countdown_then_spawn_riders(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case update_rider_timer_and_spawn_ADDRESS:
		update_rider_timer_and_spawn(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case countdown_set_state_spawn_ADDRESS:
		countdown_set_state_spawn(speed_byte, scroll_base, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case countdown_clear_flags_advance_ADDRESS:
		countdown_clear_flags_advance(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case spawn_boss_rider_with_random_ADDRESS:
		spawn_boss_rider_with_random(speed_byte, *p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case initialize_boss_rider_spawn_ADDRESS:
		initialize_boss_rider_spawn(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case boss_rider_check_distance_ADDRESS:
		boss_rider_check_distance(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case boss_launch_group_after_delay_ADDRESS:
		boss_launch_group_after_delay(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case boss_charge_forward_ADDRESS:
		boss_charge_forward(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case spawn_boss_group_on_vertical_match_ADDRESS:
		spawn_boss_group_on_vertical_match(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case boss_rider_tick_step_timer_ADDRESS:
		boss_rider_tick_step_timer(*p_object);
		return;
	case boss_scroll_charge_ADDRESS:
		boss_scroll_charge(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case spawn_boss_group_range_check_ADDRESS:
		spawn_boss_group_range_check(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case boss_slide_scroll_ADDRESS:
		boss_slide_scroll(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case set_timer_on_threshold_ADDRESS:
		set_timer_on_threshold(*p_object);
		return;
	case update_boss_rider_phases_ADDRESS:
		update_boss_rider_phases(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case set_object_position_from_table_ADDRESS:
		set_object_position_from_table(*p_object);
		return;
	case set_flag_and_run_shared_handler_ADDRESS:
		set_flag_and_run_shared_handler(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case boss_rider_countdown_then_spawn_ADDRESS:
		boss_rider_countdown_then_spawn(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case boss_rider_charge_timer_ADDRESS:
		boss_rider_charge_timer(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case boss_spawn_group_while_moving_ADDRESS:
		boss_spawn_group_while_moving(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case boss_group_spawn_when_stage_ready_ADDRESS:
		boss_group_spawn_when_stage_ready(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case boss_rider_spawn_group_ADDRESS:
		boss_rider_spawn_group(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case boss_draw_scroll_layer_ADDRESS:
		boss_draw_scroll_layer(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case apply_group_speed_with_flag_ADDRESS:
		*p_sprite_index = apply_group_speed_with_flag(*p_sprite_index, *p_object);
		return;
	case boss_rider_spawn_or_charge_ADDRESS:
		boss_rider_spawn_or_charge(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case boss_reset_rider_on_timer_ADDRESS:
		boss_reset_rider_on_timer(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case handle_upward_movement_ADDRESS:
		handle_upward_movement(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case handle_downward_movement_ADDRESS:
		handle_downward_movement(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case boss_rider_spawn_with_sound_ADDRESS:
		boss_rider_spawn_with_sound(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case boss_rider_charge_only_ADDRESS:
		boss_rider_charge_only(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case boss_incremental_group_spawn_ADDRESS:
		boss_incremental_group_spawn(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case set_object_active_flag_ADDRESS:
		set_object_active_flag(*p_object);
		return;
	case horse_rider_scroll_and_direction_ADDRESS:
		horse_rider_scroll_and_direction(*p_object, p_animation_link, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case boss_fetch_scroll_and_reset_rider_ADDRESS:
		boss_fetch_scroll_and_reset_rider(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case spawn_boss_rider_entry_ADDRESS:
		spawn_boss_rider_entry(speed_byte, scroll_base, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case update_boss_rider_scroll_ADDRESS:
		update_boss_rider_scroll(speed_byte, scroll_base, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case run_object_countdown_handler_ADDRESS:
		run_object_countdown_handler(speed_byte, scroll_base, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case boss_aim_at_player_and_spawn_ADDRESS:
		boss_aim_at_player_and_spawn(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case boss_launch_group_at_position_ADDRESS:
		boss_launch_group_at_position(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case spawn_boss_group_when_enemies_ready_ADDRESS:
		spawn_boss_group_when_enemies_ready(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case horse_rider_enter_boss_state_ADDRESS:
		horse_rider_enter_boss_state(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case increment_object_counter_ADDRESS:
		increment_object_counter(*p_object);
		return;
	case update_object_sprite_timing_ADDRESS:
		update_object_sprite_timing(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case spawn_boss_group_when_ready_ADDRESS:
		spawn_boss_group_when_ready(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case handle_horse_rider_movement_ADDRESS:
		handle_horse_rider_movement(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case boss_update_phase_timer_ADDRESS:
		boss_update_phase_timer(*p_object, p_animation_link, p_object_slot);
		return;
	case skip_boss_state_noop_ADDRESS:
		skip_boss_state_noop();
		return;
	case update_projectile_countdown_ADDRESS:
		update_projectile_countdown(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case boss_update_scroll_timer_ADDRESS:
		boss_update_scroll_timer(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case tick_boss_spawn_countdown_ADDRESS:
		tick_boss_spawn_countdown(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case horse_rider_spawn_facing_left_ADDRESS:
		horse_rider_spawn_facing_left(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case horse_rider_load_group_ADDRESS:
		horse_rider_load_group(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case reset_object_state_if_stopped_ADDRESS:
		reset_object_state_if_stopped(*p_object);
		return;
	case horse_rider_face_direction_ADDRESS:
		horse_rider_face_direction(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case spawn_horse_rider_group_ADDRESS:
		spawn_horse_rider_group(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case advance_boss_phase_ADDRESS:
		*p_animation_link = advance_boss_phase(*p_object);
		return;
	case spawn_child_wave_on_timer_ADDRESS:
		spawn_child_wave_on_timer(*p_object, p_animation_link, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case horse_rider_charge_sound_on_state_ADDRESS:
		horse_rider_charge_sound_on_state(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case horse_rider_charge_sound_on_timer_ADDRESS:
		horse_rider_charge_sound_on_timer(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case tick_horse_rider_spawn_timer_ADDRESS:
		tick_horse_rider_spawn_timer(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case horse_rider_countdown_spawn_ADDRESS:
		horse_rider_countdown_spawn(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case horse_rider_spawn_next_wave_ADDRESS:
		horse_rider_spawn_next_wave(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case spawn_boss_on_first_activation_ADDRESS:
		spawn_boss_on_first_activation(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	}
}

/* Resets the horse rider's animations, toggles its combat flag, then aims toward the player and spawns a
   rider group. */
void horse_rider_aim_and_spawn_group(uint32_t horse_rider, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_flags_2, uint32_t *p_carry_state, uint32_t *p_object_slot)
{
	uint32_t d5 = 0;

	horse_rider_reset_animations(horse_rider);
	toggle_object_flag_bit(horse_rider);
	io_write16(horse_rider + 0x36u, io_read16(horse_rider + 0x36u) & 0x3FFFu);
	boss_aim_and_spawn_rider_group(horse_rider, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_sprite_flags_2, &d5, p_object_slot);
	*p_carry_state = (*p_carry_state & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

/* Resets the boss's velocities and state, reads its screen position, then aims and spawns a rider group
   toward the player. */
void boss_aim_and_spawn_rider_group(uint32_t boss, uint32_t *p_facing, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_speed, uint32_t *p_object_slot)
{
	uint32_t d5 = 0, d6 = 0, d7 = 0, ignored = 0;

	io_write8(boss + 0x38u, 2u);
	io_write8(boss + 0xE4u, io_read8(boss + 6u));
	io_write8(boss + 6u, 4u);
	clear_object_velocities(boss);
	io_write8(boss + 0x60u, 0u);
	io_write8(boss + 0x6Cu, 0u);
	read_object_screen_position(boss, &d6, &d7, &ignored);
	boss_aim_and_spawn_group(d6, d7, boss, p_facing, p_animation_link, p_sprite_flags, p_sprite_attributes, &d5, p_object_slot);
	*p_speed = (*p_speed & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

/* Computes the sprite angle quadrant from the x and y components, sets the boss's direction vector at
   full speed, and spawns a group with the resulting facing. */
void boss_aim_and_spawn_group(uint32_t x_component, uint32_t y_component, uint32_t boss, uint32_t *p_facing, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_direction, uint32_t *p_speed, uint32_t *p_object_slot)
{
	uint32_t direction = *p_direction;
	uint16_t d5 = 0;
	uint32_t ignored = 0, object = 0;

	x_component = (x_component & ~0xFFu) | (r82 & 0xFFu);
	compute_sprite_angle_quadrant(&ignored, &x_component, &y_component);
	d5 = 0x200u;
	r79 = 0x200u;
	direction = (direction & ~0xFFFFu) | (uint16_t)y_component;
	object = boss;
	set_sprite_direction_vector((uint8_t)direction, d5, object);
	boss_spawn_group_set_facing(boss, p_facing, p_animation_link, p_sprite_flags, &direction, p_object_slot);
	*p_direction = direction;
	*p_speed = (*p_speed & 0xFFFF0000u) | d5;
}

/* Spawns a boss group facing right, then sets the boss's facing direction based on its horizontal
   velocity. */
void boss_spawn_group_set_facing(uint32_t boss, uint32_t *p_facing, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_object_slot)
{
	uint32_t carry = 0;
	uint32_t facing = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, sprite_index = 0;

	sprite_index = 0x26u;
	boss_spawn_first_group(boss, &sprite_index, p_animation_link, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_object_slot);
	boss_group_spawn_facing_right(boss, &ignored_6, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_object_slot, &carry);
	facing = 0u;
	if ((int16_t)io_read16(boss + 0x78u) < 0)
		facing = 0x10u;
	io_write8(boss + 0xBu, facing);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
	*p_facing = facing;
}

/* Toggles the flag at offset 0x43 of a sub-object pointed to by offset 0xDC, setting it when bits in the
   parent's flags at offset 0x27 change. */
void toggle_object_flag_bit(uint32_t object)
{
	uint32_t a5 = 0;

	a5 = io_read32(object + 0xDCu);
	if (mem_read8(a5 + 0x43u) == 0u)
	{
		if ((io_read8(object + 0x27u) & 2u) != 0u)
			mem_write8(a5 + 0x43u, 1u);
		return;
	}
	if ((io_read8(object + 0x27u) & 1u) == 0u)
		return;
	mem_write8(a5 + 0x43u, 0u);
}

/* Spawns a boss group and mounts the boss on a horse when its screen position is within range, copying
   the horse's coordinates. */
void boss_group_mount_horse(uint32_t boss, uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_screen_data, uint32_t *p_source_data_2)
{
	uint32_t sprite_index = *p_sprite_index;
	uint16_t screen_data = (uint16_t)*p_screen_data;
	uint32_t carry = 0;
	uint32_t a5 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, screen_data_2 = 0, y_position = 0;
	uint32_t stack = 0;

	read_object_screen_position(boss, &ignored, &y_position, &screen_data_2);
	if ((uint16_t)(y_position + 3u) >= 7u)
		return;
	stack = screen_data_2;
	*p_count = 0x153u;
	r65 = 0x153u;
	spawn_boss_group_plain(boss, p_count, p_count_2, &ignored_2, &sprite_index, &ignored, &ignored_3, &ignored_4, &ignored_5, p_source_data_2);
	boss_group_spawn_facing_right(boss, &ignored_6, p_sprite_flags, &sprite_index, &ignored, &ignored_3, &ignored_4, &ignored_5, p_source_data_2, &carry);
	a5 = stack;
	check_group_slot_state(boss, p_count, &carry);
	sprite_index = (sprite_index & ~0xFFFFu) | mem_read16(a5 + 0x50u);
	io_write16(boss + 0x50u, sprite_index);
	io_write16(boss + 0x52u, 0u);
	screen_data = mem_read16(a5 + 0x54u);
	r79 = screen_data;
	io_write16(boss + 0x54u, screen_data);
	io_write16(boss + 0x56u, 0u);
	clear_object_velocities(boss);
	mem_write8(a5 + 0x42u, 1u);
	io_write8(boss + 6u, 2u);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
	*p_sprite_index = sprite_index;
	*p_screen_data = (*p_screen_data & 0xFFFF0000u) | screen_data;
}

/* Reads the object's current screen position from its video data and returns the pixel offsets to the
   scroll position. */
void read_object_screen_position(uint32_t object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_screen_data)
{
	uint16_t x_position = 0, y_position = 0;
	uint32_t screen_data = 0;

	screen_data = io_read32(object + 0xDCu);
	x_position = (uint16_t)(mem_read16(screen_data + 0x50u) - io_read16(object + 0x50u));
	r82 = x_position;
	y_position = (uint16_t)(mem_read16(screen_data + 0x54u) - io_read16(object + 0x54u));
	*p_x_position = (*p_x_position & 0xFFFF0000u) | x_position;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | y_position;
	*p_screen_data = screen_data;
}

/* Sets up the boss's entrance fight: spawns rider groups or follow-up waves depending on the sub-state,
   configures the boss's timer and facing, and spawns rider variants. */
void boss_enter_stage_fight(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_spawned_object)
{
	uint32_t carry = 0;
	uint32_t a5 = 0, count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	a5 = io_read32(boss + 0xDCu);
	if (mem_read8(a5 + 0x31u) != 5u)
		return;
	io_write8(boss + 0xBu, 0u);
	if (mem_read8(a5 + 0x43u) != 0u)
	{
		if (unk_104300 != 2u)
		{
			spawn_rider_group_phase_four(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_spawned_object);
			return;
		}
		*p_sprite_index = 0x27u;
		boss_spawn_first_group(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, &ignored_4, p_spawned_object);
		io_write8(boss + 0x34u, 0x10u);
		io_write16(boss + 0x7Cu, 0xFF00u);
		io_write8(boss + 0x35u, 3u);
		mem_write8(io_read32(boss + 0xDCu) + 0x42u, 1u);
		io_write8(boss + 6u, 4u);
		return;
	}
	count = 0xA5u;
	r65 = 0xA5u;
	spawn_boss_group_plain(boss, &count, p_animation_link, &ignored_5, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_6);
	*p_sprite_index = 0x28u;
	boss_spawn_followup_group(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_6, &carry);
	io_write8(boss + 0x35u, 0xBu);
	if (unk_104300 == 2u)
	{
		io_write16(boss + 0x54u, io_read16(boss + 0x54u) - 8u);
		mem_write8(io_read32(boss + 0xDCu) + 0x42u, 1u);
		io_write8(boss + 6u, 4u);
	}
	if ((io_read8(boss + 0x27u) & 2u) != 0u)
	{
		mem_write8(io_read32(boss + 0xDCu) + 0x43u, 2u);
		spawn_boss_rider_third(boss, p_sprite_flags, p_sprite_attributes, p_spawned_object);
		return;
	}
	spawn_boss_rider_variant(boss, p_sprite_flags, p_sprite_attributes, p_spawned_object);
}

/* Spawns a boss group facing right at sprite word 0x29, sets phase to 4, and spawns a rider (third
   variant if a flag is set). */
void spawn_rider_group_phase_four(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_spawned_object)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, sprite_index = 0;

	sprite_index = 0x29u;
	boss_spawn_first_group(boss, &sprite_index, p_animation_link, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	boss_group_spawn_facing_right(boss, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &carry);
	io_write8(boss + 0x35u, 4u);
	if ((io_read8(boss + 0x27u) & 1u) != 0u)
	{
		mem_write8(io_read32(boss + 0xDCu) + 0x43u, 2u);
		spawn_boss_rider_third(boss, p_sprite_flags, p_sprite_attributes, p_spawned_object);
		return;
	}
	spawn_boss_rider(boss, p_sprite_flags, p_sprite_attributes, p_spawned_object);
}

/* Decrements the boss's countdown timer and when it reaches one, clears the timer and spawns a rider
   group at phase four. */
void boss_countdown_spawn_riders(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_spawned_object)
{
	uint8_t t1 = 0;

	t1 = io_read8(boss + 0x34u);
	io_write8(boss + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write16(boss + 0x7Cu, 0u);
	spawn_rider_group_phase_four(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_spawned_object);
}

/* Spawns a first group at sprite word 0x2A and a follow-up group at 0x2B, then advances the rider phase
   counter. */
void spawn_followup_group_phase_five(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_spawned_object)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	if (io_read8(boss + 0xAu) != 0u)
		return;
	*p_sprite_index = 0x2Au;
	boss_spawn_first_group(boss, p_sprite_index, p_animation_link, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	*p_sprite_index = 0x2Bu;
	boss_spawn_followup_group(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_spawned_object, &carry);
	io_write8(boss + 0x34u, 0x2Cu);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
}

/* Decrements the rider phase counter; when it reaches one, spawns a new boss group and advances the
   phase, otherwise loads horse rider sprites. */
void advance_rider_phase(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_source_data)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = 0;
	uint16_t d2 = 0;
	uint32_t d1 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, sprite_data = 0;
	uint32_t stack = 0, stack_8 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(boss + 0x34u);
	io_write8(boss + 0x34u, t1 - 1u);
	if (t1 != 1u)
	{
		d1 = 0u;
		d2 = 0x10u;
		sprite_index = (sprite_index & ~0xFFFFu) | io_read16(boss + 0xECu);
		if ((uint16_t)sprite_index != 0xAEu)
			d2 = (uint8_t)(d2 + 1u);
		stack_8 = d1;
		stack = d2;
		horse_rider_load_sprites(boss, &sprite_index, &sprite_count, &ignored_4, &sprite_data, p_source_data);
		*p_animation_link = stack_8;
		d2 = (uint16_t)stack;
		io_write16(sprite_data + 0x58u, *p_animation_link);
		io_write16(sprite_data + 0x5Au, d2);
		r70 = (r70 & ~0xFFu) | d2;
	}
	else
	{
		sprite_index = 0x2Cu;
		boss_spawn_first_group(boss, &sprite_index, p_animation_link, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data);
		boss_group_spawn_facing_right(boss, &sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data, &carry);
		if (io_read8(boss + 0x20u) >= 2u)
			io_write8(boss + 0x35u, 7u);
		else
			io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
	}
	*p_sprite_index = sprite_index;
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
}

/* Spawns a boss group facing right at sprite word 0x2D and sets the phase counter to 9. */
void spawn_rider_group_phase_nine(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_source_data)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	if (io_read8(boss + 0xAu) != 0u)
		return;
	*p_sprite_index = 0x2Du;
	boss_spawn_first_group(boss, p_sprite_index, p_animation_link, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data);
	boss_group_spawn_facing_right(boss, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data, &carry);
	io_write8(boss + 0x35u, 9u);
}

/* Spawns a projectile or a horse depending on the boss state, incrementing the animation frame and
   setting the horse state on success. */
void boss_spawn_projectile_or_horse(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_spawn_result)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t carry = 0;

	if (io_read8(boss + 0x20u) == 3u)
	{
		if (io_read16(boss + 0xECu) == 0xB4u && io_read8(boss + 0xAu) == 1u)
		{
			spawn_boss_projectile_slot(boss, &sprite_index, p_sprite_flags, p_spawn_result, &carry);
			if (carry == 0u)
				io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
		}
	}
	else if (io_read8(boss + 0xAu) == 0u)
	{
		spawn_boss_horse(boss, &sprite_index, p_sprite_flags, p_spawn_result, &carry);
		if (carry == 0u)
		{
			io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
			io_write8(boss + 0x34u, 0x2Cu);
		}
	}
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
}

/* Decrements the horse rider's timer and, when it reaches one, spawns the first and right-facing boss
   groups and sets the next state. */
void boss_horse_rider_timer_tick(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_object_slot)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint8_t t1 = 0;

	if (io_read8(horse_rider + 0x20u) == 3u)
	{
		if (io_read8(horse_rider + 0xAu) != 0u)
			return;
		boss_horse_rider_enter(horse_rider, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_object_slot);
		return;
	}
	t1 = io_read8(horse_rider + 0x34u);
	io_write8(horse_rider + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	*p_sprite_index = 0x2Du;
	boss_spawn_first_group(horse_rider, p_sprite_index, p_animation_link, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_object_slot);
	boss_group_spawn_facing_right(horse_rider, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_object_slot, &carry);
	io_write8(horse_rider + 0x35u, 9u);
}

/* Spawns a death explosion for the boss when its phase reaches the final stage, incrementing the
   explosion counter. */
void boss_spawn_death_explosion(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_explosion_slot)
{
	uint32_t sprite_index = *p_sprite_index;

	if (io_read16(boss + 0xECu) != 0xB9u || io_read8(boss + 0xAu) != 1u)
		return;
	spawn_boss_explosion(boss, &sprite_index, p_sprite_flags, p_explosion_slot);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
}

/* Calls the horse rider enter routine when the horse rider is not already active. */
void boss_horse_rider_enter_check(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_object_slot)
{
	if (io_read8(horse_rider + 0xAu) == 0u)
		boss_horse_rider_enter(horse_rider, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_object_slot);
}

/* Sets the horse rider's state, marks its wave entry, and spawns it with scroll based on the wave's
   direction. */
void boss_horse_rider_enter(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_object_slot)
{
	uint32_t a5 = 0;

	io_write8(horse_rider + 0x35u, 0xCu);
	a5 = io_read32(horse_rider + 0xDCu);
	mem_write8(a5 + 0x42u, 1u);
	*p_sprite_index = 2u;
	if (mem_read8(a5 + 0x43u) != 2u)
	{
		horse_rider_enter_with_scroll(horse_rider, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_object_slot);
		return;
	}
	*p_sprite_index = 1u;
	horse_rider_enter_with_scroll(horse_rider, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_object_slot);
}

/* Advances the state, initialises a wave batch from the child script, marks the wave entry, and spawns
   the horse rider with scroll. */
void boss_horse_rider_reinforce(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_object_slot)
{
	uint32_t extend = 0;
	uint32_t a5 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, table_address = 0;

	if (io_read8(horse_rider + 0x17u) != 0u)
		return;
	io_write8(horse_rider + 0x35u, io_read8(horse_rider + 0x35u) + 1u);
	table_address = child_script_0682ce_ADDRESS;
	initialise_wave_batch(horse_rider, table_address, &ignored, &ignored_2, p_sprite_attributes, p_count_3, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &extend);
	a5 = io_read32(horse_rider + 0xDCu);
	mem_write8(a5 + 0x42u, 2u);
	*p_sprite_index = 3u;
	if (mem_read8(a5 + 0x43u) != 2u)
	{
		horse_rider_enter_with_scroll(horse_rider, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_object_slot);
		return;
	}
	*p_sprite_index = 1u;
	horse_rider_enter_with_scroll(horse_rider, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_object_slot);
}

/* Resets the horse rider's animations, spawns its first group, then spawns a group facing right and sets
   the vertical scroll offset. */
void horse_rider_enter_with_scroll(uint32_t horse_rider, uint32_t *p_action_index, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_flags, uint32_t *p_carry_state, uint32_t *p_object_slot)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, sprite_index = 0;

	horse_rider_leave_mount(horse_rider, p_action_index, p_sprite_index, p_sprite_attributes, p_sprite_flags, p_carry_state, &ignored, &ignored_2, p_object_slot);
	clear_or_flag_group_slot(horse_rider);
	horse_rider_reset_animations(horse_rider);
	sprite_index = 0x27u;
	boss_spawn_first_group(horse_rider, &sprite_index, p_sprite_index, &ignored_3, p_sprite_flags, &ignored_4, &ignored_5, &ignored, &ignored_2, p_object_slot);
	boss_group_spawn_facing_right(horse_rider, p_action_index, p_sprite_attributes, p_sprite_flags, &ignored_4, &ignored_5, &ignored, &ignored_2, p_object_slot, &carry);
	io_write8(horse_rider + 6u, 4u);
	io_write16(horse_rider + 0x7Cu, 0xFE00u);
}

/* Fetches the scroll layer tile line for the boss; on success resets the boss's combat state, velocities
   and animation, then spawns its group with facing and sets the default direction. */
void spawn_rider_boss(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_tile_offset, uint32_t *p_spawned_object)
{
	uint32_t carry = 0;
	uint32_t d7 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, scroll_offset = 0;

	scroll_offset = 0u;
	r84 = 0u;
	d7 = 0xFFDFu;
	*p_sprite_index = 0u;
	fetch_scroll_line_full_scroll_layer(boss, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_tile_offset, &scroll_offset, &d7, &ignored, p_spawned_object, &carry);
	if (carry)
	{
		io_write16(boss + 0x54u, io_read16(boss + 0x54u) + d7);
		clear_object_velocities(boss);
		carry = reset_object_combat_state(boss);
		io_write8(boss + 0x13u, 0u);
		io_write8(boss + 0x2Cu, 0u);
		io_write16(boss + 0x22u, 0u);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0x178u);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x100u);
		io_write8(boss + 0x12u, 0u);
		io_write8(boss + 0x6Cu, 1u);
		set_sprite_priority_flags(boss);
		io_write8(boss + 0x31u, 3u);
		io_write8(boss + 0x35u, 0u);
		io_write8(boss + 6u, io_read8(boss + 0xE4u));
		boss_spawn_with_facing(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored, p_spawned_object);
		set_object_default_direction(boss);
	}
}

/* Sets the object's facing direction to right and its animation frame to the default start. */
void set_object_default_direction(uint32_t object)
{
	io_write8(object + 0x26u, 0x40u);
	io_write8(object + 0xCCu, 0x40u);
	io_write8(object + 0x25u, 2u);
}

/* Spawns the boss's wave groups based on the timer at offset 0x7C: when zero it spawns with flip, when
   negative it clamps the timer and may spawn a mirrored group and reinitialize position. */
void boss_spawn_wave_by_timer(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_spawned_object)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint16_t t1 = 0, t2 = 0;

	if (io_read16(boss + 0x7Cu) == 0u)
	{
		sprite_index = 0x12E00CCu;
		r65 = 0x12E00CCu;
		spawn_boss_group_with_flip(boss, &sprite_index, p_animation_link, p_sprite_attributes, p_spawned_object);
		spawn_boss_group_with_position(boss, &sprite_index, p_sprite_flags, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, &ignored_4, p_spawned_object);
	}
	else if ((int16_t)io_read16(boss + 0x7Cu) < 0)
	{
		clamp_object_timer(boss);
		sprite_index = (sprite_index & ~0xFFFFu) | io_read16(boss + 0x54u);
		t1 = io_read16(boss + 0xE0u);
		t2 = sprite_index;
		sprite_index = (sprite_index & ~0xFFFFu) | (uint16_t)(t2 - t1);
		if (t2 <= t1)
		{
			sprite_index = (sprite_index & ~0xFFFFu) | 0x513Eu;
			boss_spawn_group_mirrored(boss, &sprite_index, p_animation_link, p_sprite_attributes, p_spawned_object);
			sprite_index = 0x1120101u;
			r65 = 0x1120101u;
			boss_group_spawn_with_direction(boss, &sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, &ignored_4, p_spawned_object, &carry);
			io_write16(boss + 0x54u, io_read16(boss + 0xE0u));
			set_object_default_direction(boss);
			initialize_object_position(boss);
		}
	}
	*p_sprite_index = sprite_index;
}

/* Spawns a boss group at a computed scroll offset, selecting the script table based on the object's
   facing direction, then initializes its position. */
void spawn_boss_group_with_offset(uint32_t object, uint32_t *p_scroll_offset, uint32_t *p_boss_index, uint32_t *p_count_2, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data_2, uint32_t *p_source_data)
{
	uint32_t boss_index = *p_boss_index;
	uint32_t carry = 0;
	uint32_t a1 = 0, d0 = 0, d1 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint32_t stack = 0;

	d0 = (uint16_t)(io_read16(object + 0xECu) - 0xCDu);
	if (d0 >= 8u)
	{
		d0 = (uint16_t)(d0 - 0x51u);
		if (d0 >= 8u)
			d0 = (uint16_t)(d0 - 0x11u);
	}
	boss_index = (boss_index & ~0xFFFFu) | 0xCDu;
	if ((io_read8(object + 0x27u) & 2u) != 0u)
		boss_index = (boss_index & ~0xFFFFu) | 0x12Fu;
	d0 = (uint16_t)(d0 + boss_index);
	r65 = d0;
	stack = boss_index;
	r67 = io_read8(object + 0xAu);
	spawn_boss_group(object, &d0, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data);
	d0 = 0x1120101u;
	r65 = 0x1120101u;
	boss_group_spawn_with_direction(object, &d0, &ignored_6, p_count_2, p_sprite_attributes, &ignored_2, p_active_flag, &ignored_4, p_source_data_2, p_source_data, &carry);
	d1 = stack;
	d0 = (d0 & ~0xFFFFu) | io_read16(object + 0xECu);
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 - d1);
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 + 1u);
	d0 = d0 & ~0xFFF8u;
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 << 2);
	a1 = 0x66188u;
	if ((io_read8(object + 0x27u) & 2u) != 0u)
		a1 = steve_scripts_81_ADDRESS;
	io_write32(object + 0x48u, a1 + (uint16_t)d0);
	initialize_object_position(object);
	*p_scroll_offset = d0;
	*p_boss_index = d1;
}
