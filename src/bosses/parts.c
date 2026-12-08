/**
 *    Name:        bosses/parts.c
 *    Description: the bosses' parts, sprites and shots
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Spawns a boss part by loading its data from a table and setting its initial sprite, position, and
   behaviour fields. */
uint32_t spawn_boss_part(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	data_pointer = part_records_0275f8_ADDRESS;
	io_write32(object + 0x4Cu, 0x38F64u);
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0x13u, 0x33u);
	io_write16(object + 0x54u, 0xA0u);
	io_write8(object + 0x18u, 3u);
	io_write16(object + 0x78u, 0xFE00u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Decrements the boss part's frame counter and sets its movement direction and speed when the counter
   reaches one. */
void update_boss_part_timer(uint32_t object)
{
	uint8_t d1 = 0;
	uint16_t d0 = 0;
	uint8_t t1 = 0;

	advance_object_frame_counter(object);
	t1 = io_read8(object + 0x34u);
	io_write8(object + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 0x7Cu, 0x200u);
	d0 = 0x200u;
	d1 = 2u;
	r67 = 2u;
	if (io_read8(object + 0x33u) != 0u)
	{
		d0 = (uint16_t)(0u - d0);
		d1 = 0u;
		r67 = 0u;
	}
	io_write16(object + 0x78u, d0);
	io_write8(object + 0x35u, d1);
	io_write16(object + 0x40u, io_read16(object + 0x50u));
	io_write16(object + 0x42u, io_read16(object + 0x54u));
}

/* Runs the boss part phase, checks for a boss part at stage five to trigger a screen effect and clear
   enemy slots, otherwise advances the frame counter. */
void update_boss_part_phase(uint32_t boss_part, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_x_speed)
{
	uint32_t a1 = 0;

	run_boss_part_phase(boss_part, p_x_position, p_y_position, p_x_speed);
	if (unk_106158 != 0u)
	{
		a1 = unk_106158;
		r49 = a1;
		if (mem_read8(a1 + 0x31u) == 5u)
		{
			unk_1040A0 |= 0x70u;
			io_write8(IO_1C0301, unk_1040A0);
			unk_1040AD |= 0x10u;
			io_write8(IO_1C0201, unk_1040AD);
			clear_enemy_slot_table(boss_part);
			return;
		}
	}
	advance_object_frame_counter(boss_part);
}

/* Increments the object's frame counter by two and sets its animation flip flag, while the counter is
   below 0x28. */
void advance_object_frame_counter(uint32_t object)
{
	if (io_read8(object + 0xFu) < 0x28u)
	{
		io_write8(object + 0xFu, io_read8(object + 0xFu) + 2u);
		io_write8(object + 0x16u, io_read8(object + 0x16u) | 1u);
	}
}

/* Dispatches the boss part's current phase: reset on speed limit, move down, check if it reached the
   player, or move up. */
void run_boss_part_phase(uint32_t object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_x_speed)
{
	switch ((uint16_t)((io_read8(object + 0x35u) & 3u) << 2))
	{
	case 0:
		reset_object_on_speed_limit(object);
		break;
	case 4:
		move_boss_part_down(object, p_x_position, p_y_position, p_x_speed);
		break;
	case 8:
		check_enemy_reached_player(object);
		break;
	case 12:
		move_boss_part_up(object, p_x_position, p_y_position, p_x_speed);
		break;
	}
}

/* When the object's word at offset 0x54 reaches 0xAC, sets its state to 0x29, clears four word fields,
   and increments the byte at offset 0x35. */
void reset_object_on_speed_limit(uint32_t object)
{
	if (io_read16(object + 0x54u) >= 0xACu)
	{
		io_write8(object + 0x26u, 0x29u);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		io_write8(object + 0x35u, io_read8(object + 0x35u) + 1u);
	}
}

/* Moves the boss part downward along a direction vector and resets its speed when it reaches the bottom
   of its path. */
void move_boss_part_down(uint32_t object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_x_speed)
{
	uint8_t direction = 0;
	uint16_t speed = 0;
	uint32_t d6 = 0, ignored = 0, x_position = 0, y_component = 0, y_position = 0;

	io_write8(object + 0x26u, io_read8(object + 0x26u) - 4u);
	if (io_read8(object + 0x26u) < 0x57u && io_read8(object + 0x26u) >= 0x4Eu)
		io_write8(object + 0x26u, 0x57u);
	direction = io_read8(object + 0x26u);
	speed = 0x1800u;
	compute_direction_vector(direction, speed, &d6, &y_component, &ignored);
	x_position = (uint16_t)(io_read16(object + 0x40u) - 0x20u);
	y_position = io_read16(object + 0x42u);
	d6 = (uint32_t)(int16_t)d6 << 8;
	x_position = ((x_position << 16) | (x_position >> 16)) + d6;
	y_position = ((y_position << 16) | (y_position >> 16)) + ((uint32_t)(int16_t)y_component << 8);
	io_write32(object + 0x50u, x_position);
	io_write32(object + 0x54u, y_position);
	if (io_read8(object + 0x26u) == 0x57u)
	{
		io_write8(object + 0x35u, io_read8(object + 0x35u) + 1u);
		io_write16(object + 0x52u, 0u);
		io_write16(object + 0x56u, 0u);
		io_write16(object + 0x7Cu, 0x200u);
		io_write16(object + 0x78u, 0x200u);
	}
	r76 = x_position;
	r79 = y_position;
	r82 = d6;
	r84 = d6;
	*p_x_position = x_position;
	*p_y_position = y_position;
	*p_x_speed = d6;
}

/* When the enemy's horizontal distance to the player exceeds a threshold, it changes to a different
   state, zeroes four word fields, and advances its sub-state counter. */
void check_enemy_reached_player(uint32_t enemy)
{
	if (io_read16(enemy + 0x54u) >= 0xACu)
	{
		io_write8(enemy + 0x26u, 0xD7u);
		io_write16(enemy + 0x7Au, 0u);
		io_write16(enemy + 0x78u, 0u);
		io_write16(enemy + 0x7Eu, 0u);
		io_write16(enemy + 0x7Cu, 0u);
		io_write8(enemy + 0x35u, io_read8(enemy + 0x35u) + 1u);
	}
}

/* Moves the boss part upward along a direction vector and resets its speed when it reaches the top of
   its path. */
void move_boss_part_up(uint32_t object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_x_speed)
{
	uint8_t direction = 0;
	uint16_t speed = 0;
	uint32_t d6 = 0, ignored = 0, x_position = 0, y_component = 0, y_position = 0;

	io_write8(object + 0x26u, io_read8(object + 0x26u) + 4u);
	if (io_read8(object + 0x26u) >= 0xA9u && io_read8(object + 0x26u) < 0xB2u)
		io_write8(object + 0x26u, 0xA9u);
	direction = io_read8(object + 0x26u);
	speed = 0x1800u;
	compute_direction_vector(direction, speed, &d6, &y_component, &ignored);
	x_position = (uint16_t)(io_read16(object + 0x40u) + 0x20u);
	y_position = io_read16(object + 0x42u);
	d6 = (uint32_t)(int16_t)d6 << 8;
	x_position = ((x_position << 16) | (x_position >> 16)) + d6;
	y_position = ((y_position << 16) | (y_position >> 16)) + ((uint32_t)(int16_t)y_component << 8);
	io_write32(object + 0x50u, x_position);
	io_write32(object + 0x54u, y_position);
	if (io_read8(object + 0x26u) == 0xA9u)
	{
		io_write8(object + 0x35u, 0u);
		io_write16(object + 0x52u, 0u);
		io_write16(object + 0x56u, 0u);
		io_write16(object + 0x7Cu, 0x200u);
		io_write16(object + 0x78u, 0xFE00u);
	}
	r76 = x_position;
	r79 = y_position;
	r82 = d6;
	r84 = d6;
	*p_x_position = x_position;
	*p_y_position = y_position;
	*p_x_speed = d6;
}

/* Handles the boss part's state, either spawning a simple boss part or advancing the spawn timer. */
uint32_t handle_boss_part_state(uint32_t return_value, uint16_t state, uint32_t object)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		return spawn_boss_part_simple(object);
	case 4:
		advance_enemy_spawn_timer(object);
		return return_value;
	}
	unreachable();
}

/* Spawns a boss part by loading its data from a table and setting its basic sprite and behaviour fields
   without position overrides. */
uint32_t spawn_boss_part_simple(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	data_pointer = part_records_0275f8_ADDRESS;
	io_write32(object + 0x4Cu, 0x38F64u);
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0x13u, 0x33u);
	io_write8(object + 0x18u, 3u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Advances the object's spawn timer by two each frame, sets the spawn flag, and clears the enemy slot
   table when the spawn counter has expired. */
void advance_enemy_spawn_timer(uint32_t object)
{
	uint32_t a1 = 0;

	if (unk_106158 == 0u)
	{
		if (io_read8(object + 0xFu) < 0x20u)
		{
			io_write8(object + 0xFu, io_read8(object + 0xFu) + 2u);
			io_write8(object + 0x16u, io_read8(object + 0x16u) | 1u);
		}
		return;
	}
	a1 = unk_106158;
	r49 = a1;
	if (mem_read8(a1 + 0x31u) == 5u)
	{
		clear_enemy_slot_table(object);
		return;
	}
	if (io_read8(object + 0xFu) < 0x20u)
	{
		io_write8(object + 0xFu, io_read8(object + 0xFu) + 2u);
		io_write8(object + 0x16u, io_read8(object + 0x16u) | 1u);
	}
}

/* Loops over all boss projectiles, updating each one's sprite, position, size and scroll offset,
   removing off-screen or expired ones. */
void update_boss_projectiles(uint32_t count, uint32_t priority_flags, uint32_t sprite_index, uint32_t sprite_flags, uint32_t base_y, uint32_t final_y, uint32_t unused)
{
	uint32_t carry = 0;
	uint16_t d0 = 0;
	uint32_t a0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	a0 = SPRITE_RAM + 0x2880u;
	count = (count & ~0xFFFFu) | 0x1Fu;
	do
	{
		if (io_read8(a0 + 2u) != 0u)
		{
			stack = count;
			if (io_read8(a0 + 0x1Au) != 5u)
			{
				if (io_read8(a0 + 0x22u) != 0u)
				{
					update_single_projectile_position(a0, &ignored, &base_y, &ignored_2, &final_y);
					t1 = io_read8(a0 + 0x72u);
					priority_flags = (priority_flags & ~0xFFu) | t1;
					if (t1 == 0u)
						priority_flags = (priority_flags & ~0xFFu) | io_read8(a0 + 0x38u);
					priority_flags = (priority_flags & ~0xFFu) | (uint8_t)(priority_flags << 5);
					r67 = (r67 & ~0xFFu) | (priority_flags & 0xFFu);
					io_write8(a0 + 0x19u, (io_read8(a0 + 0x19u) & 0x1Fu) | priority_flags);
				}
				else
				{
					dispatch_boss_projectile(count, &priority_flags, &sprite_index, &sprite_flags, &base_y, &final_y, &a0, &unused);
					if (io_read8(a0 + 2u) != 0u)
					{
						load_next_boss_sprite_frame(a0, &sprite_index, &sprite_flags);
						io_write16(a0 + 0x58u, io_read16(a0 + 0x5Cu));
						io_write16(a0 + 0x5Au, io_read16(a0 + 0x5Eu));
						scale_object_size(a0);
						apply_group_speed_offset(final_y, a0);
						final_y = update_entity_scroll_position(a0);
						d0 = io_read16(a0 + 0x50u);
						if (io_read16(a0 + 0x78u) == 0u || (d0 >= 0x60 && d0 <= 0x18F))
						{
							if (io_read16(a0 + 0x7Cu) == 0u)
							{
								update_single_projectile_position(a0, &ignored, &base_y, &ignored_2, &final_y);
								t1 = io_read8(a0 + 0x72u);
								priority_flags = (priority_flags & ~0xFFu) | t1;
								if (t1 == 0u)
									priority_flags = (priority_flags & ~0xFFu) | io_read8(a0 + 0x38u);
								priority_flags = (priority_flags & ~0xFFu) | (uint8_t)(priority_flags << 5);
								r67 = (r67 & ~0xFFu) | (priority_flags & 0xFFu);
								io_write8(a0 + 0x19u, (io_read8(a0 + 0x19u) & 0x1Fu) | priority_flags);
							}
							else if ((int16_t)io_read16(a0 + 0x7Cu) < 0)
							{
								if (io_read16(a0 + 0x54u) < 0x10u)
									clear_object_records(a0, &ignored, &priority_flags, &carry);
								else
								{
									update_single_projectile_position(a0, &ignored, &base_y, &ignored_2, &final_y);
									t1 = io_read8(a0 + 0x72u);
									priority_flags = (priority_flags & ~0xFFu) | t1;
									if (t1 == 0u)
										priority_flags = (priority_flags & ~0xFFu) | io_read8(a0 + 0x38u);
									priority_flags = (priority_flags & ~0xFFu) | (uint8_t)(priority_flags << 5);
									r67 = (r67 & ~0xFFu) | (priority_flags & 0xFFu);
									io_write8(a0 + 0x19u, (io_read8(a0 + 0x19u) & 0x1Fu) | priority_flags);
								}
							}
							else if (io_read16(a0 + 0x54u) >= 0xF0u)
								clear_object_records(a0, &ignored, &priority_flags, &carry);
							else
							{
								update_single_projectile_position(a0, &ignored, &base_y, &ignored_2, &final_y);
								t1 = io_read8(a0 + 0x72u);
								priority_flags = (priority_flags & ~0xFFu) | t1;
								if (t1 == 0u)
									priority_flags = (priority_flags & ~0xFFu) | io_read8(a0 + 0x38u);
								priority_flags = (priority_flags & ~0xFFu) | (uint8_t)(priority_flags << 5);
								r67 = (r67 & ~0xFFu) | (priority_flags & 0xFFu);
								io_write8(a0 + 0x19u, (io_read8(a0 + 0x19u) & 0x1Fu) | priority_flags);
							}
						}
						else
							clear_object_records(a0, &ignored, &priority_flags, &carry);
					}
				}
			}
			else
			{
				update_timed_boss_projectile(a0, &ignored, &base_y, &ignored_2, &final_y, &ignored_3, &carry);
				if (carry)
				{
					io_write16(a0, 0u);
					io_write16(a0 + 2u, 0u);
					io_write16(a0 + 0x60u, 0u);
					io_write16(a0 + 6u, 0u);
					io_write8(a0 + 0x1Au, 0u);
				}
				else
				{
					t1 = io_read8(a0 + 0x72u);
					priority_flags = (priority_flags & ~0xFFu) | t1;
					if (t1 == 0u)
						priority_flags = (priority_flags & ~0xFFu) | io_read8(a0 + 0x38u);
					priority_flags = (priority_flags & ~0xFFu) | (uint8_t)(priority_flags << 5);
					r67 = (r67 & ~0xFFu) | (priority_flags & 0xFFu);
					io_write8(a0 + 0x19u, (io_read8(a0 + 0x19u) & 0x1Fu) | priority_flags);
				}
			}
			count = stack;
		}
		a0 += 0x80u;
		t2 = count - 1u;
		count = (count & ~0xFFFFu) | t2;
	} while (t2 != 0xFFFFu);
}

/* Clears a chain of object records, reads a pointer from offset 0x44 of the first record, and returns
   the remaining count and a carry flag. */
void clear_object_records(uint32_t object, uint32_t *p_pointer, uint32_t *p_count, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t a1 = 0, a2 = 0, count = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	a2 = object;
	count = io_read8(object + 0x21u);
	count = (uint8_t)(count - 1u);
	do
	{
		io_write16(a2, 0u);
		io_write16(a2 + 2u, 0u);
		io_write16(a2 + 0x60u, 0u);
		io_write16(a2 + 6u, 0u);
		io_write8(a2 + 0x22u, 0u);
		a1 = io_read32(object + 0x44u);
		carry = 0u;
		*p_pointer = a1;
		r65 = *p_pointer;
		if (a1 != 0u)
		{
			t1 = mem_read8(a1 + 0x16u);
			carry = t1 == 0u;
			mem_write8(a1 + 0x16u, t1 - 1u);
		}
		t2 = count - 1u;
		count = t2;
		a2 += 0x80u;
	} while (t2 != 0xFFFFu);
	r50 = a2;
	r67 = count & 0xFFu;
	*p_count = count;
	*p_carry = carry;
}

/* Returns whether bit 0 of the object's byte at offset 0x60 is clear. */
uint32_t check_object_bit_clear(uint32_t object)
{
	uint32_t zero = 0;

	zero = (io_read8(object + 0x60u) & 1u) == 0u;
	return zero;
}

/* Decrements the boss's sprite timer and, when it reaches zero, loads the next sprite command data to
   update the boss's attributes and position. */
void load_next_boss_sprite_frame(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_sprite_flags)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t sprite_data_source = 0;
	uint8_t t1 = 0;

	t1 = io_read8(boss + 0x17u);
	io_write8(boss + 0x17u, t1 - 1u);
	if (t1 != 1u)
	{
		io_write8(boss + 0x1Bu, 0u);
		return;
	}
	sprite_data_source = io_read32(boss + 0x1Cu);
	load_boss_sprite_data(boss, sprite_data_source, &sprite_index, p_sprite_flags);
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
}

/* Reads a sprite command stream from the source data to configure the boss's attributes, speed, and
   position, returning the new sprite index and flags. */
void load_boss_sprite_data(uint32_t boss_object, uint32_t sprite_data_source, uint32_t *p_updated_sprite_index, uint32_t *p_sprite_flags)
{
	uint16_t updated_sprite_index = (uint16_t)*p_updated_sprite_index;
	uint8_t d0 = 0, d1 = 0, d3 = 0;
	uint16_t d0_2 = 0;
	uint32_t a6 = 0, d3_2 = 0, sprite_data = 0;

	for (;;)
	{
		d0 = mem_read8(sprite_data_source);
		sprite_data_source++;
		d1 = mem_read8(sprite_data_source);
		sprite_data_source++;
		if (d0 == 0xFFu)
		{
			io_write8(boss_object + 0x1Bu, 0xFFu);
			r67 = d1;
			return;
		}
		if (d0 != 0x80u)
			break;
		sprite_data_source = mem_read32(sprite_data_source);
	}
	io_write8(boss_object + 0x17u, d1);
	sprite_data = boss_object;
	a6 = sprite_data_source;
	d3 = mem_read8(a6);
	d0 = (uint8_t)d3;
	io_write8(boss_object, (io_read8(boss_object) & ~0xFu & (d3 >> 2) & 0x30u) | (d0 & 0xFu) | (d0 & 0x30u));
	*p_sprite_flags = 0u;
	a6++;
	set_sprite_attributes(boss_object, sprite_data, &d3_2, p_sprite_flags, &a6);
	io_write16(boss_object + 0x5Cu, (int8_t)mem_read8(a6));
	a6++;
	d0_2 = (uint16_t)(int8_t)mem_read8(a6);
	io_write16(boss_object + 0x5Eu, d0_2);
	io_write32(boss_object + 0x1Cu, a6 + 1u);
	io_write8(boss_object + 0x1Bu, 0u);
	r65 = d0_2;
	r67 = d1;
	*p_updated_sprite_index = (*p_updated_sprite_index & 0xFFFF0000u) | (d3_2 & 0xFFFFu);
}

/* Looks up a scale factor from the object's byte at offset 0xF and writes it to the object's size fields
   at offsets 0x10 and 0x14. */
uint32_t scale_object_size(uint32_t object)
{
	uint32_t a6 = 0;

	a6 = scale_table_ADDRESS;
	io_write16(object + 0x10u, scale_table[io_read8(object + 0xFu)]);
	io_write16(object + 0x14u, io_read16(object + 0x10u));
	return a6;
}

/* Reads the projectile's type byte and dispatches it to the appropriate per-type update routine through
   the jump table. */
void dispatch_boss_projectile(uint32_t count, uint32_t *p_priority_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_base_y, uint32_t *p_final_y, uint32_t *p_projectile, uint32_t *p_unused)
{
	uint32_t carry = 0;
	uint32_t action_table = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	count = (count & ~0xFFu) | io_read8(*p_projectile + 0x31u);
	action_table = code_table_058bce_ADDRESS;
	run_object_action_dispatch(action_table, &count, p_priority_flags, p_sprite_index, p_sprite_flags, p_base_y, &ignored, p_final_y, p_projectile, &ignored_2, p_unused, &ignored_3, &carry);
}

/* Updates the boss's sprite state and movement each frame, loading sprite data, refreshing the scroll
   line, and computing the movement vector. */
void update_boss_sprite_and_movement(uint32_t *p_scroll_offset, uint32_t *p_sprite_flags, uint32_t *p_updated_sprite_index, uint32_t *p_updated_speed, uint32_t *p_updated_x_velocity, uint32_t *p_updated_y_velocity, uint32_t *p_boss_object, uint32_t *p_data_pointer, uint32_t *p_tile_pattern_table, uint32_t *p_vector_table, uint32_t *p_carry)
{
	uint32_t scroll_offset = *p_scroll_offset;
	uint32_t boss_object = *p_boss_object;
	uint32_t data_pointer = *p_data_pointer;
	uint32_t carry = *p_carry;
	uint32_t zero = 0;
	uint8_t d2_2 = 0;
	uint16_t d1 = 0, d2 = 0;
	uint32_t a1 = 0, a2 = 0, d0 = 0, sprite_data_source = 0;
	uint32_t stack = 0, stack_8 = 0;
	uint8_t t1 = 0;

	a1 = io_read32(boss_object + 0x44u);
	a2 = a1;
	r50 = a2;
	if ((mem_read8(a1 + 0x22u) & 2u) != 0u)
	{
		find_next_object_in_memory(p_updated_x_velocity, &a1, &zero);
		if (zero == 0u)
		{
			io_write8(boss_object + 2u, io_read8(boss_object + 2u) & 0x7Fu);
			scroll_offset = (scroll_offset & ~0xFFFFu) | mem_read16(a2 + 0x50u);
			d1 = 8u;
			if ((mem_read8(a2 + 0xBu) & 0x10u) != 0u)
				d1 = (uint16_t)(0u - d1);
			scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)(scroll_offset + d1);
			d1 = 8u;
			if (io_read16(boss_object + 4u) != 0u)
			{
				scroll_offset = (scroll_offset & ~0xFFFFu) | mem_read16(a1 + 0xCu);
				scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)(scroll_offset + io_read16(boss_object + 0x40u));
				d1 = 8u;
				io_write8(boss_object + 2u, io_read8(boss_object + 2u) | 0x80u);
			}
			io_write16(boss_object + 0x64u, d1);
			io_write16(boss_object + 0x50u, scroll_offset);
			scroll_offset = (scroll_offset & ~0xFFFFu) | mem_read16(a2 + 0x54u);
			d1 = 0x10u;
			r67 = 0x10u;
			d2 = 8u;
			r70 = 8u;
			if ((mem_read8(a2 + 0x23u) & 1u) != 0u)
			{
				d1 = 0xEu;
				r67 = 0xEu;
				d2 = 4u;
				r70 = 4u;
			}
			scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)(scroll_offset + d1);
			r65 = scroll_offset;
			if (io_read16(boss_object + 4u) != 0u)
			{
				scroll_offset = (scroll_offset & ~0xFFFFu) | mem_read16(a1 + 8u);
				scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)(scroll_offset + io_read16(boss_object + 0x42u));
				r65 = scroll_offset;
				d2 = 8u;
				r70 = d2;
			}
			io_write16(boss_object + 0x54u, scroll_offset);
			io_write16(boss_object + 0x64u, d2);
		}
	}
	refresh_scroll_object_line(boss_object, p_sprite_flags, p_updated_sprite_index, p_updated_speed, p_updated_x_velocity, p_updated_y_velocity, p_tile_pattern_table, p_vector_table);
	if (io_read8(boss_object + 0x60u) != 0u)
	{
		t1 = io_read8(boss_object + 0x1Bu);
		carry = t1 < 0xFFu;
		if (t1 == 0xFFu)
		{
			if (io_read8(boss_object + 0x31u) == 4u)
			{
				d0 = (((io_read8(boss_object + 0x26u) | (r65 & 0xFF00u)) >> 5) & 7u) * 0xAu;
				a1 = data_058f9a_ADDRESS + d0;
				d0 = DATA8(a1);
				stack = a1 + 1u;
				a1 = sprite_stream_0677ca_ADDRESS;
				if ((mem_read8(io_read32(boss_object + 0x44u) + 0x27u) & 1u) != 0u)
					a1 = sprite_stream_067892_ADDRESS;
				stack_8 = a1;
				io_write8(boss_object, io_read8(boss_object) & 0xCFu);
				io_write8(boss_object, io_read8(boss_object) | d0);
				io_write8(boss_object + 0xFu, 0x10u);
				load_boss_sprite_data(boss_object, a1, p_sprite_flags, p_updated_sprite_index);
				a1 = stack_8;
				data_pointer = stack;
				d0 = DATA8(data_pointer);
				io_write8(boss_object + 0x80u, io_read8(boss_object + 0x80u) & 0xCFu);
				io_write8(boss_object + 0x80u, io_read8(boss_object + 0x80u) | d0);
				a2 = io_read32(boss_object + 0x44u);
				data_pointer++;
				if (io_read8(boss_object + 0x23u) == 0u)
				{
					mem_write16(a2 + 0xF6u, io_read16(boss_object + 0x50u));
					mem_write16(a2 + 0xF8u, io_read16(boss_object + 0x54u));
				}
				else
				{
					io_write16(boss_object + 0x50u, mem_read16(a2 + 0xF6u));
					io_write16(boss_object + 0x54u, mem_read16(a2 + 0xF8u));
				}
				if ((mem_read8(a2 + 0x27u) & 2u) != 0u)
				{
					d0 = mem_read16(a2 + 0x22u);
					if ((d0 & 0x10u) == 0u)
					{
						d0 = d0 & 9u;
						if (d0 != 9u)
						{
							d0 = io_read8(boss_object + 0x26u);
							d0 = d0 >> 5;
							d2_2 = (uint8_t)d0;
							r70 = (r70 & ~0xFFu) | d2_2;
							d0 = (uint16_t)(d0 << 2);
							data_pointer = data_058fea_ADDRESS + d0;
							d0 = DATA16(data_pointer);
							data_pointer += 2u;
							if ((d2_2 == 0u || d2_2 == 4u) && (mem_read8(a2 + 0xBu) & 0x10u) != 0u)
								d0 = (uint16_t)(0u - d0);
							io_write16(boss_object + 0x50u, io_read16(boss_object + 0x50u) + d0);
							d0 = DATA16(data_pointer);
							io_write16(boss_object + 0x54u, io_read16(boss_object + 0x54u) + d0);
						}
					}
				}
				io_write16(boss_object + 0xD0u, io_read16(boss_object + 0x50u));
				io_write16(boss_object + 0xD4u, io_read16(boss_object + 0x54u));
				if ((mem_read8(a2 + 0x27u) & 2u) != 0u)
				{
					d0 = mem_read16(a2 + 0x22u);
					if ((d0 & 0x10u) == 0u)
					{
						d0 = d0 & 9u;
						if (d0 != 9u)
						{
							d0 = io_read8(boss_object + 0x26u);
							d0 = d0 >> 5;
							r70 = (r70 & ~0xFFu) | d0;
							d0 = (uint16_t)(d0 << 4);
							d0 = (uint16_t)(d0 + ((io_read8(boss_object + 0x23u) & 3u) << 2));
							data_pointer = data_05900a_ADDRESS + d0;
						}
					}
				}
				d0 = DATA16(data_pointer);
				io_write16(boss_object + 0x50u, io_read16(boss_object + 0x50u) + d0);
				d0 = (uint16_t)(d0 << 4);
				io_write16(boss_object + 0x3Cu, d0);
				data_pointer += 2u;
				d0 = DATA16(data_pointer);
				io_write16(boss_object + 0x54u, io_read16(boss_object + 0x54u) + d0);
				d0 = (uint16_t)(d0 << 4);
				io_write16(boss_object + 0x3Eu, d0);
				data_pointer += 2u;
				d0 = DATA16(data_pointer);
				io_write16(boss_object + 0xD0u, io_read16(boss_object + 0xD0u) + d0);
				d0 = (uint16_t)(d0 << 4);
				io_write16(boss_object + 0xBCu, d0);
				data_pointer += 2u;
				scroll_offset = DATA16(data_pointer);
				io_write16(boss_object + 0xD4u, io_read16(boss_object + 0xD4u) + scroll_offset);
				scroll_offset = (uint16_t)(scroll_offset << 4);
				r65 = scroll_offset;
				io_write16(boss_object + 0xBEu, scroll_offset);
				io_write8(boss_object + 0x30u, 1u);
				io_write16(boss_object + 0x64u, 2u);
				io_write16(boss_object + 0x66u, 2u);
				data_pointer += 2u;
				stack = a1;
				update_boss_movement_vector(boss_object, p_updated_speed, p_updated_x_velocity, p_updated_y_velocity, p_vector_table, &carry);
				sprite_data_source = stack;
				io_write8(boss_object + 0x80u, io_read8(boss_object));
				stack = boss_object;
				boss_object += 0x80u;
				io_write8(boss_object + 0xFu, 0x10u);
				load_boss_sprite_data(boss_object, sprite_data_source, p_sprite_flags, p_updated_sprite_index);
				boss_object = stack;
				io_write16(boss_object + 0xF8u, io_read16(boss_object + 0x78u));
				io_write16(boss_object + 0xFCu, io_read16(boss_object + 0x7Cu));
				io_write16(boss_object + 0xE4u, 2u);
				io_write16(boss_object + 0xE6u, 2u);
				io_write8(boss_object + 0xB1u, 5u);
				io_write8(boss_object + 0xB0u, 1u);
				io_write8(boss_object + 0x82u, io_read8(boss_object + 0x82u) | 0x80u);
				io_write8(boss_object + 0xE0u, io_read8(boss_object + 0x60u));
				io_write8(boss_object + 0x21u, 1u);
				io_write8(boss_object + 0xA2u, 0u);
				io_write8(boss_object + 0xA1u, 1u);
				io_write16(boss_object + 0x84u, io_read16(boss_object + 4u));
				carry = 0u;
				io_write8(boss_object + 0x99u, io_read8(boss_object + 0x19u));
				r50 = a2;
			}
			else
			{
				a2 = sprite_stream_table_058eda_ADDRESS;
				if ((mem_read8(io_read32(boss_object + 0x44u) + 0x27u) & 1u) != 0u)
					a2 = sprite_stream_table_058f3a_ADDRESS;
				d0 = (((io_read8(boss_object + 0x26u) | (r65 & 0xFF00u)) >> 4) & 0xFu) * 6u;
				a1 = a2 + d0;
				scroll_offset = DATA16(a1);
				r65 = scroll_offset;
				sprite_data_source = DATA32(a1 + 2u);
				io_write8(boss_object, io_read8(boss_object) & 0xCFu);
				io_write8(boss_object, io_read8(boss_object) | scroll_offset);
				load_boss_sprite_data(boss_object, sprite_data_source, p_sprite_flags, p_updated_sprite_index);
				io_write16(boss_object + 0x64u, 2u);
				io_write16(boss_object + 0x66u, 2u);
				r50 = a2;
				update_boss_movement_vector(boss_object, p_updated_speed, p_updated_x_velocity, p_updated_y_velocity, p_vector_table, &carry);
			}
		}
	}
	else
	{
		io_write8(boss_object + 0x31u, io_read8(boss_object + 0x31u) + 1u);
		sprite_data_source = sprite_stream_067752_ADDRESS;
		load_boss_sprite_data(boss_object, sprite_data_source, p_sprite_flags, p_updated_sprite_index);
		carry = reset_object_counters(boss_object);
	}
	*p_scroll_offset = scroll_offset;
	*p_boss_object = boss_object;
	*p_data_pointer = data_pointer;
	*p_carry = carry;
}

/* Computes the boss's movement vector from its direction and speed, updates its velocity fields, and
   increments the movement timer. */
void update_boss_movement_vector(uint32_t boss_object, uint32_t *p_updated_speed, uint32_t *p_x_velocity, uint32_t *p_y_velocity, uint32_t *p_vector_table, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint8_t direction = 0;
	uint16_t updated_speed = 0;
	uint32_t d6 = 0;
	uint8_t t1 = 0;

	direction = io_read8(boss_object + 0x26u);
	updated_speed = io_read16(boss_object + 0x74u);
	r79 = updated_speed;
	updated_speed = (uint16_t)((updated_speed & ~0xFFu) | (r79 & 0xFFu));
	compute_direction_vector(direction, updated_speed, &d6, p_y_velocity, p_vector_table);
	r82 = d6;
	r84 = d6;
	io_write16(boss_object + 0x78u, (d6 & ~0xFFu) | (r82 & 0xFFu));
	io_write16(boss_object + 0x7Cu, *p_y_velocity);
	t1 = io_read8(boss_object + 0x31u);
	carry = (uint8_t)(t1 + 1u) < t1;
	io_write8(boss_object + 0x31u, t1 + 1u);
	*p_updated_speed = (*p_updated_speed & 0xFFFF0000u) | updated_speed;
	*p_x_velocity = d6;
	*p_carry = carry;
}

/* Spawns a boss projectile, choosing the animation table by the boss's state flags and optionally
   spawning a split shot. */
void spawn_boss_projectile_by_state(uint32_t boss, uint32_t spawn_offset, uint32_t *p_speed_x, uint32_t *p_wave_state, uint32_t *p_speed_y, uint32_t *p_count, uint32_t *p_projectile, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint8_t direction = 0;
	uint16_t d0 = 0;
	uint32_t animation_table = 0, d3 = 0, speed_x = 0, sprite_data_source = 0;

	sprite_data_source = sprite_stream_table_067364_ADDRESS;
	if ((io_read8(boss + 0x23u) & 0x10u) != 0u)
	{
		animation_table = player_offset_table_067fc6_ADDRESS;
		speed_x = 0u;
		direction = 0u;
		spawn_boss_projectile_child((uint8_t)speed_x, direction, boss, sprite_data_source, animation_table, &d3, p_speed_y, p_count, p_projectile);
	}
	else
	{
		animation_table = player_offset_table_067aa6_ADDRESS;
		if ((io_read8(boss + 0x27u) & 2u) == 0u)
		{
			speed_x = 0u;
			direction = 0u;
			spawn_boss_projectile_child((uint8_t)speed_x, direction, boss, sprite_data_source, animation_table, &d3, p_speed_y, p_count, p_projectile);
		}
		else
		{
			animation_table = player_offset_table_067d36_ADDRESS;
			speed_x = 0u;
			direction = 0u;
			spawn_boss_projectile_child((uint8_t)speed_x, direction, boss, sprite_data_source, animation_table, &d3, p_speed_y, p_count, p_projectile);
			d0 = io_read16(boss + 0x22u) & 9u;
			r65 = d0;
			if (d0 != 9u)
			{
				direction = 2u;
				spawn_boss_projectile_shot(direction, boss, spawn_offset, &speed_x, &d3, p_speed_y, p_count, p_projectile);
			}
		}
	}
	carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	*p_speed_x = speed_x;
	*p_wave_state = (*p_wave_state & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_carry = carry;
}

/* Spawns a projectile from the boss, choosing the sprite stream and horizontal speed by facing and
   state, and marks the projectile for split behaviour when the boss has not yet been hit. */
void spawn_boss_projectile_shot(uint8_t direction, uint32_t boss, uint32_t spawn_offset, uint32_t *p_speed_x, uint32_t *p_wave_state, uint32_t *p_speed_y, uint32_t *p_count, uint32_t *p_projectile)
{
	uint8_t d0 = 0;
	uint32_t animation_table = 0, d3 = 0, projectile = 0, speed_x = 0, sprite_data_source = 0;

	projectile = spawn_offset;
	sprite_data_source = sprite_stream_table_067384_ADDRESS;
	animation_table = player_offset_table_068096_ADDRESS;
	d0 = io_read8(boss + 0xCCu);
	speed_x = 0x10u;
	if (d0 < 0x90u)
		speed_x = (uint8_t)(0u - speed_x);
	if ((d0 == 0u || d0 == 0x80u) && (io_read8(boss + 0xBu) & 0x10u) != 0u)
		speed_x = (uint8_t)(0u - speed_x);
	if (io_read8(boss + 0x2Du) == 2u)
	{
		sprite_data_source = sprite_stream_table_067364_ADDRESS;
		speed_x = 0u;
	}
	spawn_boss_projectile_child((uint8_t)speed_x, direction, boss, sprite_data_source, animation_table, &d3, p_speed_y, p_count, &projectile);
	if (io_read8(boss + 0x20u) < 2u)
	{
		io_write8(projectile + 2u, 1u);
		io_write8(projectile + 0x31u, io_read8(projectile + 0x31u) + 3u);
		io_write8(projectile + 0x30u, 2u);
		io_write8(projectile + 0x60u, 0u);
	}
	*p_speed_x = speed_x;
	*p_wave_state = (*p_wave_state & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_projectile = projectile;
}

/* Spawns a projectile from the boss, loading its sprite data and setting up the projectile's position,
   velocity and animation fields, including the split child case. */
void spawn_boss_projectile_child(uint8_t speed_x, uint8_t direction, uint32_t boss, uint32_t sprite_data_source, uint32_t animation_table, uint32_t *p_x_position, uint32_t *p_sprite_flags, uint32_t *p_count, uint32_t *p_projectile)
{
	uint32_t sprite_flags = *p_sprite_flags;
	uint32_t projectile = *p_projectile;
	uint8_t d2 = 0;
	uint16_t d0 = 0, d1 = 0, d2_2 = 0, x_position = 0;
	uint32_t a0 = 0, a1 = 0, a2 = 0, boss_object = 0, ignored = 0, object_record = 0;
	uint32_t stack = 0;

	if (io_read8(boss + 0x2Du) == 2u)
		projectile -= 0x80u;
	io_write8(projectile + 0x60u, 0x80u);
	io_write8(projectile + 0x23u, direction);
	d2 = io_read8(boss + 0xCCu);
	io_write8(projectile + 0x26u, speed_x + d2);
	sprite_data_source = mem_read32(sprite_data_source + ((uint8_t)((d2 >> 3) + 2u) & 0x1Cu));
	stack = boss;
	boss_object = projectile;
	load_boss_sprite_data(boss_object, sprite_data_source, &ignored, &sprite_flags);
	a0 = stack;
	io_write16(a0 + 0x58u, io_read16(a0 + 0x5Cu));
	io_write16(a0 + 0x5Au, io_read16(a0 + 0x5Eu));
	find_next_object_in_io(a0, p_count, &object_record);
	r52 = object_record;
	d0 = mem_read16(((object_record & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0xCu);
	d1 = mem_read16(((object_record & ~0xFFFFu) | (r52 & 0xFFFFu)) + 8u);
	d2_2 = io_read8(a0 + 0xCCu);
	d2_2 = d2_2 >> 3;
	d2_2 = (uint8_t)(d2_2 + 2u) >> 2;
	io_write8(projectile + 0x25u, (uint8_t)d2_2);
	if ((io_read8(a0 + 0x23u) & 1u) != 0u)
	{
		d2_2 -= 2u;
		if (d2_2 < 5u)
			d2_2 += 8u;
	}
	d2_2 = (uint16_t)(d2_2 * 6u);
	if ((io_read8(a0 + 0x23u) & 8u) != 0u)
		animation_table += 0x148u;
	a2 = mem_read32(animation_table + (int16_t)((uint32_t)(int8_t)io_read8(a0 + 0x20u) << 2));
	x_position = mem_read16(a2 + (int16_t)d2_2);
	sprite_flags = (sprite_flags & ~0xFFFFu) | mem_read16(a2 + 2u + (int16_t)d2_2);
	d2 = mem_read8(a2 + 4u + (int16_t)d2_2);
	if ((io_read8(a0 + 0xCCu) == 0u || io_read8(a0 + 0xCCu) == 0x80u) && (io_read8(a0 + 0xBu) & 0x10u) != 0u)
	{
		x_position = (uint16_t)(0u - x_position);
		d2 ^= 0x10u;
	}
	io_write16(projectile + 0x40u, x_position);
	io_write16(projectile + 0x42u, sprite_flags);
	d1 += sprite_flags;
	io_write16(projectile + 0x50u, d0 + x_position);
	io_write16(projectile + 0x52u, 0u);
	io_write16(projectile + 0x54u, d1);
	io_write16(projectile + 0x56u, 0u);
	io_write8(projectile, io_read8(projectile) | d2);
	io_write8(projectile + 0x31u, 0u);
	io_write8(projectile + 2u, 0x81u);
	io_write16(projectile + 0x48u, 0u);
	io_write16(projectile + 0x4Au, 0xFFFCu);
	io_write32(projectile + 0x44u, a0);
	io_write8(projectile + 0xFu, 0x20u);
	io_write16(projectile + 0x10u, 0x40u);
	io_write16(projectile + 0x14u, 0x40u);
	io_write16(projectile + 0x78u, 0u);
	io_write16(projectile + 0x7Cu, 0u);
	io_write8(projectile + 0x6Eu, 1u);
	io_write8(projectile + 6u, 0x40u);
	if ((io_read8(a0 + 0x23u) & 8u) == 0u)
		io_write8(projectile + 2u, io_read8(projectile + 2u) | 0x10u);
	d0 = 0x600u;
	if ((io_read8(a0 + 0x27u) & 1u) != 0u)
		d0 = 0x7C0u;
	io_write16(projectile + 0x74u, d0);
	io_write16(projectile + 0x64u, 8u);
	io_write16(projectile + 0x66u, 8u);
	io_write8(projectile + 0x38u, 1u);
	if (io_read8(a0 + 0x2Du) == 2u)
	{
		io_write8(projectile + 0x20u, 2u);
		io_write8(projectile + 0x21u, 2u);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) + 2u);
		io_write8(projectile + 0x31u, io_read8(projectile + 0x31u) + 4u);
		a1 = projectile + 0x80u;
		io_write8(a1 + 0x23u, io_read8(projectile + 0x23u));
		io_write8(a1 + 0x23u, io_read8(a1 + 0x23u) + 1u);
		io_write8(a1 + 0x31u, 0u);
		io_write8(a1 + 2u, io_read8(projectile + 2u));
		io_write8(a1 + 2u, io_read8(a1 + 2u) & 0x7Fu);
		io_write8(a1 + 0xFu, 0x20u);
		io_write16(a1 + 0x10u, 0x40u);
		io_write16(a1 + 0x14u, 0x40u);
		io_write16(a1 + 0x78u, 0u);
		io_write16(a1 + 0x7Cu, 0u);
		io_write8(a1 + 0x6Eu, 1u);
		io_write8(a1 + 6u, 0x40u);
		io_write16(a1 + 0x64u, 8u);
		io_write16(a1 + 0x66u, 8u);
		io_write8(a1 + 0x38u, 1u);
		io_write8(a1 + 0x22u, 1u);
		io_write8(a1 + 0x20u, 2u);
		io_write8(a1 + 0x21u, 0u);
		io_write16(a1 + 0x58u, 0u);
		io_write16(a1 + 0x5Au, 0u);
		io_write8(a1 + 0x26u, io_read8(projectile + 0x26u));
		io_write32(a1 + 0x44u, a0);
		r50 = a2;
		r65 = d0;
		r67 = d1 & 0xFFu;
		r70 = d2;
		r74 = x_position;
		r76 = sprite_flags;
	}
	else
	{
		io_write8(projectile + 0x21u, 1u);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) + 1u);
		r50 = a2;
		r65 = d0;
		r67 = d1 & 0xFFu;
		r70 = d2;
		r74 = x_position;
		r76 = sprite_flags;
	}
	*p_x_position = (*p_x_position & 0xFFFF0000u) | x_position;
	*p_sprite_flags = sprite_flags;
	*p_projectile = projectile;
}

/* Sets the scroll object's refresh flag and fetches its scroll line with speed when the scroll offset is
   non-zero, then clears the animation counter if the object is scrolling. */
void refresh_scroll_object_line(uint32_t scroll_object, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_line, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table)
{
	io_write8(scroll_object + 0x37u, io_read8(scroll_object + 0x37u) | 0x80u);
	if (io_read16(scroll_object + 4u) != 0u)
	{
		fetch_scroll_line_with_speed(scroll_object, p_scroll_flags, p_map_base, p_tile_index, p_tile_line, p_tile_position, p_tile_data_table, p_tile_pattern_table);
		if ((io_read8(scroll_object + 0x37u) & 0x30u) != 0u)
			io_write8(scroll_object + 0x60u, 0u);
	}
}

/* Searches through a chain of object records in memory, advancing by 0x80 bytes each step, to find the
   next object whose byte at offset 0x74 is nonzero or until a count limit is reached. */
void find_next_object_in_memory(uint32_t *p_count, uint32_t *p_object_record, uint32_t *p_zero)
{
	uint32_t count = *p_count;
	uint32_t object_record = *p_object_record;
	uint32_t zero = *p_zero;
	uint32_t negative = 0, overflow = 0, carry = 0, extend = 0;
	uint8_t t1 = 0, t2 = 0;
	uint16_t t3 = 0;

	count = (count & ~0xFFFFu) | mem_read16(object_record + 0x22u);
	count = count & ~0xFFF6u;
	r82 = count;
	if ((uint16_t)count == 1u)
	{
		t1 = mem_read8(object_record + 0x20u);
		zero = (uint8_t)(t1 - 1u) == 0u;
		if (t1 == 1u)
		{
			zero = ((((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFBu) >> 2) & 1u;
			object_record += 0x80u;
		}
	}
	else
	{
		count = 5u;
		r82 = 5u;
		r84 = 5u;
		for (;;)
		{
			t2 = mem_read8(object_record + 0x74u);
			zero = t2 == 0u;
			if (t2 != 0u)
				break;
			t3 = count - 1u;
			count = t3;
			r82 = count;
			object_record += 0x80u;
			if (t3 == 0xFFFFu)
			{
				zero = 1u;
				r82 = 0u;
				break;
			}
		}
	}
	*p_count = count;
	*p_object_record = object_record;
	*p_zero = zero;
}

/* Same search as find_next_object_in_memory but reads object fields through the I/O bus, advancing by
   0x80 bytes to locate the next object with a nonzero byte at offset 0x74. */
void find_next_object_in_io(uint32_t object, uint32_t *p_count, uint32_t *p_object_record)
{
	uint32_t count = *p_count;
	uint32_t object_record = 0;
	uint16_t t1 = 0;

	object_record = object;
	count = (count & ~0xFFFFu) | io_read16(object + 0x22u);
	count = count & ~0xFFF6u;
	r82 = count;
	if ((uint16_t)count == 1u)
	{
		if (io_read8(object + 0x20u) == 1u)
			object_record += 0x80u;
	}
	else
	{
		count = 5u;
		r82 = 5u;
		r84 = 5u;
		while (io_read8(object_record + 0x74u) == 0u)
		{
			t1 = count - 1u;
			count = t1;
			r82 = count;
			object_record += 0x80u;
			if (t1 == 0xFFFFu)
			{
				object_record = object;
				break;
			}
		}
	}
	*p_count = count;
	*p_object_record = object_record;
}

/* Reads the object's byte at offset 0x16 (plus one more if a flag bit is set at offset 0x27) and returns
   whether it is less than the value at offset 0x1B, negated. */
uint32_t check_object_below_threshold(uint32_t object)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint8_t d1 = 0;

	d1 = io_read8(object + 0x16u);
	if ((io_read8(object + 0x27u) & 2u) != 0u)
		d1++;
	carry = d1 < io_read8(object + 0x1Bu);
	carry = (((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) ^ 1u) & 1u;
	return carry;
}

/* Checks for sprite collisions by scanning rows of the object's sprite data, comparing against another
   sprite's position, and returns a collision flag. */
void check_sprite_row_collisions(uint32_t object, uint32_t *p_scan_pointer, uint32_t *p_row_pointer, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint16_t count = 0;
	uint8_t t2 = 0, t3 = 0;
	uint16_t t1 = 0, t4 = 0;

	*p_row_pointer = io_read32(object + 0x1Cu);
	count = 7u;
	if (io_read8(object + 0x2Du) != 1u)
		count = 6u;
	for (;;)
	{
		carry = 0u;
		if (mem_read8(*p_row_pointer + 2u) != 0u)
		{
			*p_row_pointer += 0x80u;
			t1 = count - 1u;
			count = t1;
			if (t1 != 0xFFFFu)
				continue;
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			break;
		}
		if (io_read8(object + 0x2Du) != 1u)
		{
			*p_row_pointer += 0x80u;
			carry = 0u;
			if (mem_read8(*p_row_pointer + 2u) != 0u)
			{
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				break;
			}
		}
		if ((io_read8(object + 0x27u) & 2u) == 0u)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
			break;
		}
		*p_scan_pointer = *p_row_pointer + 0x80u;
		t2 = count - 1u;
		carry = (uint8_t)count == 0u;
		count = (uint16_t)((count & ~0xFFu) | t2);
		if ((int8_t)t2 < 0)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			*p_carry = carry;
			return;
		}
		if (io_read8(object + 0x2Du) != 1u)
		{
			t3 = count - 1u;
			carry = (uint8_t)count == 0u;
			count = (uint16_t)((count & ~0xFFu) | t3);
			if ((int8_t)t3 < 0)
			{
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				*p_carry = carry;
				return;
			}
		}
		for (;;)
		{
			carry = 0u;
			if (mem_read8(*p_scan_pointer + 2u) == 0u)
			{
				if (io_read8(object + 0x2Du) == 1u)
				{
					carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
					break;
				}
				*p_scan_pointer += 0x80u;
				carry = 0u;
				if (mem_read8(*p_scan_pointer + 2u) == 0u)
				{
					carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
					break;
				}
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				break;
			}
			*p_scan_pointer += 0x80u;
			t4 = count - 1u;
			count = t4;
			if (t4 == 0xFFFFu)
			{
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				break;
			}
		}
		break;
	}
	*p_carry = carry;
}

/* Unused: Checks for sprite collisions by scanning rows of the object's sprite data, but is never
   called. */
void unreached_05965c(uint32_t object)
{
	uint8_t d7 = 0;
	uint16_t count = 0;
	uint32_t a6 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	if ((mem_read8(object + 0x27u) & 1u) == 0u || mem_read8(object + 0xFDu) != 0u)
		return;
	a6 = mem_read32(object + 0x1Cu);
	count = 7u;
	d7 = 3u;
	if ((mem_read8(object + 0x27u) & 2u) != 0u)
		d7 += 3u;
	do
	{
		if (mem_read8(a6 + 2u) == 0u)
		{
			a6 += 0x80u;
			t1 = d7;
			d7 = (uint8_t)(t1 - 1u);
			if (t1 == 1u)
				return;
		}
		t2 = count - 1u;
		count = t2;
	} while (t2 != 0xFFFFu);
}

/* Fetches the scroll layer line when the object has not transitioned and is moving left, then triggers a
   boss sprite reload and plays a sound on the transition condition. */
void handle_scroll_layer_transition(uint32_t scroll_object, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_line, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table)
{
	uint32_t scroll_flags = *p_scroll_flags;
	uint32_t tile_position = *p_tile_position;
	uint16_t d0 = 0;
	uint32_t sprite_data_source = 0;

	if (io_read8(scroll_object + 0x31u) == 0u && (int16_t)io_read16(scroll_object + 0x7Cu) < 0)
	{
		fetch_scroll_layer_line(scroll_object, &scroll_flags, p_map_base, p_tile_index, p_tile_line, &tile_position, p_tile_data_table, p_tile_pattern_table);
		scroll_flags = scroll_flags & ~0xF8u;
		if ((uint8_t)scroll_flags == 3u || (io_read8(scroll_object + 0x37u) & 0x40u) != 0u)
		{
			d0 = io_read16(scroll_object + 0x76u);
			r65 = d0;
			io_write16(scroll_object + 0x54u, io_read16(scroll_object + 0x54u) + d0);
			io_write8(scroll_object + 0x31u, io_read8(scroll_object + 0x31u) + 1u);
			clear_object_velocities(scroll_object);
			sprite_data_source = sprite_stream_0675ae_ADDRESS;
			load_boss_sprite_data(scroll_object, sprite_data_source, &scroll_flags, p_map_base);
			tile_position = 0x3Bu;
			*p_tile_pattern_table = queue_or_play_sound((uint8_t)tile_position, *p_tile_pattern_table);
		}
	}
	*p_scroll_flags = scroll_flags;
	*p_tile_position = (*p_tile_position & 0xFFFF0000u) | (tile_position & 0xFFFFu);
}

/* Advances the boss's sprite phase counter when it reaches the target phase, then loads the next sprite
   command stream to update the boss's animation state. */
void advance_boss_sprite_phase(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_sprite_flags)
{
	uint32_t sprite_index = *p_sprite_index;
	uint16_t d0 = 0;
	uint32_t sprite_data_source = 0;

	if ((int16_t)io_read16(boss + 0x78u) >= 0)
		io_write16(boss + 0x7Au, 0u);
	if (io_read8(boss + 0x31u) != 0u)
		return;
	d0 = io_read16(boss + 0x62u);
	r65 = d0;
	if (d0 < io_read16(boss + 0x54u))
		return;
	io_write16(boss + 0x54u, d0);
	io_write8(boss + 0x31u, io_read8(boss + 0x31u) + 1u);
	io_write16(boss + 0x7Cu, 0u);
	sprite_data_source = sprite_stream_0677a8_ADDRESS;
	load_boss_sprite_data(boss, sprite_data_source, &sprite_index, p_sprite_flags);
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
}

/* Updates a wave object's scroll layer, boss sprite frame, and projectile screen position each tick, or
   clears the carry flag when the object is inactive. */
void update_wave_object_state(uint32_t wave_object, uint32_t *p_screen_x, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_line, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint8_t t1 = 0;

	carry = 0u;
	if (io_read8(wave_object + 2u) == 0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	else
	{
		handle_scroll_layer_transition(wave_object, p_scroll_flags, p_map_base, p_tile_index, p_tile_line, p_tile_position, p_tile_data_table, p_tile_pattern_table);
		load_next_boss_sprite_frame(wave_object, p_scroll_flags, p_map_base);
		t1 = io_read8(wave_object + 0x1Bu);
		carry = t1 < 0xFFu;
		if (t1 == 0xFFu)
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		else
		{
			io_write16(wave_object + 0x58u, io_read16(wave_object + 0x5Cu));
			io_write16(wave_object + 0x5Au, io_read16(wave_object + 0x5Eu));
			update_boss_projectile_screen_pos(wave_object, p_screen_x, p_tile_index, p_tile_line, p_tile_position, &carry);
		}
	}
	*p_carry = carry;
}

/* Advances the boss sprite phase and loads the next frame, copies the sprite position, and updates the
   projectile's screen position, flagging removal when the sprite data is exhausted. */
void update_boss_sprite_projectile(uint32_t projectile, uint32_t *p_scroll_x, uint32_t *p_wave_state, uint32_t *p_sprite_flags, uint32_t *p_base_y, uint32_t *p_base_x, uint32_t *p_final_y, uint32_t *p_carry)
{
	uint32_t wave_state = *p_wave_state;
	uint32_t base_y = *p_base_y;
	uint32_t base_x = *p_base_x;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint8_t t1 = 0;

	carry = 0u;
	if (io_read8(projectile + 2u) == 0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	else
	{
		advance_boss_sprite_phase(projectile, &wave_state, p_sprite_flags);
		load_next_boss_sprite_frame(projectile, &wave_state, p_sprite_flags);
		t1 = io_read8(projectile + 0x1Bu);
		carry = t1 < 0xFFu;
		if (t1 == 0xFFu)
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		else
		{
			io_write16(projectile + 0x58u, io_read16(projectile + 0x5Cu));
			io_write16(projectile + 0x5Au, io_read16(projectile + 0x5Eu));
			update_boss_projectile_screen_pos(projectile, p_scroll_x, &base_y, &base_x, p_final_y, &carry);
		}
	}
	*p_wave_state = (*p_wave_state & 0xFFFF0000u) | (wave_state & 0xFFFFu);
	*p_base_y = (*p_base_y & 0xFFFF0000u) | (base_y & 0xFFFFu);
	*p_base_x = (*p_base_x & 0xFFFF0000u) | (base_x & 0xFFFFu);
	*p_carry = carry;
}

/* Counts down the projectile's fuse and, when it is still active, computes the sprite position, copies
   it, and updates the screen position, flagging removal when the fuse expires. */
void update_timed_boss_projectile(uint32_t projectile, uint32_t *p_scroll_x, uint32_t *p_base_y, uint32_t *p_base_x, uint32_t *p_final_y, uint32_t *p_sprite_position, uint32_t *p_carry)
{
	uint32_t base_y = *p_base_y;
	uint32_t base_x = *p_base_x;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t dest = 0, source = 0;
	uint16_t t1 = 0;

	carry = 0u;
	if (io_read8(projectile + 2u) == 0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	else
	{
		t1 = io_read16(projectile + 0x30u);
		carry = t1 == 0u;
		io_write16(projectile + 0x30u, t1 - 1u);
		if (t1 == 1u)
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		else
		{
			source = io_read32(projectile + 0x44u);
			r50 = projectile;
			dest = r50;
			*p_sprite_position = compute_sprite_position(source, dest);
			io_write16(projectile + 0x58u, io_read16(projectile + 0x5Cu));
			io_write16(projectile + 0x5Au, io_read16(projectile + 0x5Eu));
			update_boss_projectile_screen_pos(projectile, p_scroll_x, &base_y, &base_x, p_final_y, &carry);
		}
	}
	*p_base_y = (*p_base_y & 0xFFFF0000u) | (base_y & 0xFFFFu);
	*p_base_x = (*p_base_x & 0xFFFF0000u) | (base_x & 0xFFFFu);
	*p_carry = carry;
}

/* Loads the next boss sprite frame and updates the projectile's screen position, flagging removal when
   the sprite data reaches its end marker. */
void update_boss_sprite_child(uint32_t projectile, uint32_t *p_scroll_x, uint32_t *p_wave_state, uint32_t *p_sprite_flags, uint32_t *p_base_y, uint32_t *p_base_x, uint32_t *p_final_y, uint32_t *p_carry)
{
	uint32_t wave_state = *p_wave_state;
	uint32_t base_y = *p_base_y;
	uint32_t base_x = *p_base_x;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint8_t t1 = 0;

	carry = 0u;
	if (io_read8(projectile + 2u) == 0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	else
	{
		load_next_boss_sprite_frame(projectile, &wave_state, p_sprite_flags);
		t1 = io_read8(projectile + 0x1Bu);
		carry = t1 < 0xFFu;
		if (t1 == 0xFFu)
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		else
		{
			io_write16(projectile + 0x58u, io_read16(projectile + 0x5Cu));
			io_write16(projectile + 0x5Au, io_read16(projectile + 0x5Eu));
			update_boss_projectile_screen_pos(projectile, p_scroll_x, &base_y, &base_x, p_final_y, &carry);
		}
	}
	*p_wave_state = (*p_wave_state & 0xFFFF0000u) | (wave_state & 0xFFFFu);
	*p_base_y = (*p_base_y & 0xFFFF0000u) | (base_y & 0xFFFFu);
	*p_base_x = (*p_base_x & 0xFFFF0000u) | (base_x & 0xFFFFu);
	*p_carry = carry;
}

/* Updates a boss projectile's position from its sprite data when the boss is active, or clears the carry
   flag when inactive. */
void update_boss_projectile_position(uint32_t boss, uint32_t *p_projectile_count, uint32_t *p_tile_value, uint32_t *p_sprite_flags, uint32_t *p_base_y, uint32_t *p_base_x, uint32_t *p_final_y, uint32_t *p_projectile, uint32_t *p_carry)
{
	uint32_t base_y = *p_base_y;
	uint32_t base_x = *p_base_x;
	uint32_t final_y = *p_final_y;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t a1 = 0;

	carry = 0u;
	if (io_read8(boss + 2u) == 0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	else
	{
		spawn_boss_projectile_on_frame_change(boss, p_tile_value, p_sprite_flags, &base_x, &final_y, p_projectile);
		load_next_boss_sprite_frame(boss, p_tile_value, p_sprite_flags);
		a1 = io_read32(boss + 0x44u);
		io_write16(boss + 0x50u, mem_read16(a1 + 0x50u) - io_read16(boss + 0x40u));
		io_write16(boss + 0x54u, mem_read16(a1 + 0x54u) - io_read16(boss + 0x42u));
		io_write16(boss + 0x58u, io_read16(boss + 0x5Cu));
		io_write16(boss + 0x5Au, io_read16(boss + 0x5Eu));
		update_single_projectile_position(boss, p_projectile_count, &base_y, &base_x, &final_y);
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	}
	*p_base_y = (*p_base_y & 0xFFFF0000u) | (base_y & 0xFFFFu);
	*p_base_x = (*p_base_x & 0xFFFF0000u) | (base_x & 0xFFFFu);
	*p_final_y = (*p_final_y & 0xFFFF0000u) | (final_y & 0xFFFFu);
	*p_carry = carry;
}

/* Checks whether the boss's frame has changed and, if so, spawns a projectile of type A or B depending
   on the boss state. */
void spawn_boss_projectile_on_frame_change(uint32_t boss, uint32_t *p_tile_value, uint32_t *p_sprite_flags, uint32_t *p_screen_y, uint32_t *p_offset, uint32_t *p_projectile)
{
	uint32_t screen_y = *p_screen_y;
	uint32_t offset = *p_offset;
	uint8_t d1 = 0;
	uint32_t a1 = 0, ignored = 0;

	a1 = io_read32(boss + 0x44u);
	d1 = mem_read8(a1 + 0x37u) & 0xFu;
	r67 = (r67 & ~0xFFu) | d1;
	if (d1 != (mem_read16(a1 + 0xEAu) & 0xFu))
	{
		a1 = boss;
		boss = io_read32(boss + 0x44u);
		if (io_read8(a1 + 0x1Au) == 6u)
			spawn_boss_projectile_type_a(boss, p_tile_value, p_sprite_flags, &ignored, &screen_y, &offset, p_projectile);
		else
			spawn_boss_projectile_type_b(boss, p_tile_value, p_sprite_flags, &ignored, &screen_y, &offset, p_projectile);
	}
	*p_screen_y = (*p_screen_y & 0xFFFF0000u) | (screen_y & 0xFFFFu);
	*p_offset = (*p_offset & 0xFFFF0000u) | (offset & 0xFFFFu);
}

/* Advances the boss projectile's spawn state and sprite frame, copies the boss position, and updates the
   projectile's screen position. */
void update_boss_projectile(uint32_t boss, uint32_t *p_screen_x, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_base_y, uint32_t *p_base_x, uint32_t *p_final_y, uint32_t *p_scale_value, uint32_t *p_carry)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t base_y = *p_base_y;
	uint32_t base_x = *p_base_x;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;

	carry = 0u;
	if (io_read8(boss + 2u) == 0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	else
	{
		update_boss_spawn_state(boss, &sprite_index, p_sprite_flags, p_scale_value);
		load_next_boss_sprite_frame(boss, &sprite_index, p_sprite_flags);
		io_write16(boss + 0x58u, io_read16(boss + 0x5Cu));
		io_write16(boss + 0x5Au, io_read16(boss + 0x5Eu));
		update_boss_projectile_screen_pos(boss, p_screen_x, &base_y, &base_x, p_final_y, &carry);
	}
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
	*p_base_y = (*p_base_y & 0xFFFF0000u) | (base_y & 0xFFFFu);
	*p_base_x = (*p_base_x & 0xFFFF0000u) | (base_x & 0xFFFFu);
	*p_carry = carry;
}

/* Advances the boss spawn sequence through its states, loading sprite data and scaling the boss on the
   first step, ticking a countdown on the second, and cycling animation frames on the remaining steps. */
void update_boss_spawn_state(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_scale_value)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t sprite_data_source = 0;
	uint8_t t1 = 0, t3 = 0;
	uint32_t t2 = 0;

	if (io_read8(boss + 0x35u) != 0u)
	{
		if (io_read8(boss + 0x35u) == 1u)
		{
			sprite_data_source = sprite_stream_0678ec_ADDRESS;
			load_boss_sprite_data(boss, sprite_data_source, &sprite_index, p_sprite_flags);
			io_write8(boss + 0xFu, 8u);
			*p_scale_value = scale_object_size(boss);
			io_write8(boss + 0x34u, 0x20u);
			io_write8(boss + 6u, 0x40u);
			io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
		}
		else if (io_read8(boss + 0x35u) == 3u)
		{
			t1 = io_read8(boss + 0x34u);
			io_write8(boss + 0x34u, t1 - 1u);
			if (t1 == 1u)
			{
				io_write8(boss + 0x1Au, 0u);
				io_write16(boss + 2u, 0u);
			}
		}
		else
		{
			t2 = io_read32(boss + 0x54u) + pose_008000_ADDRESS;
			io_write16(boss + 0x56u, t2);
			io_write16(boss + 0x54u, t2 >> 16);
			io_write8(boss + 0xFu, io_read8(boss + 0xFu) + 1u);
			*p_scale_value = scale_object_size(boss);
			t3 = io_read8(boss + 0x34u);
			io_write8(boss + 0x34u, t3 - 1u);
			if (t3 == 1u)
			{
				io_write8(boss + 0x34u, 0x10u);
				io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
			}
		}
	}
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
}

/* Loads the next boss sprite frame, scales the projectile position by velocity ratios from the boss, and
   updates its screen position. */
void update_scaled_boss_projectile(uint32_t boss, uint32_t *p_screen_x, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_base_y, uint32_t *p_base_x, uint32_t *p_final_y, uint32_t *p_carry)
{
	uint32_t screen_x = *p_screen_x;
	uint32_t sprite_index = *p_sprite_index;
	uint32_t base_y = *p_base_y;
	uint32_t base_x = *p_base_x;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint16_t d1 = 0;
	uint32_t d0 = 0;
	uint8_t t1 = 0;

	carry = 0u;
	if (io_read8(boss + 2u) == 0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	else
	{
		load_next_boss_sprite_frame(boss, &sprite_index, p_sprite_flags);
		t1 = io_read8(boss + 0x1Bu);
		carry = t1 < 0xFFu;
		if (t1 == 0xFFu)
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		else
		{
			d0 = (int16_t)(int16_t)io_read16(boss + 0x5Cu) * 0x40u;
			d1 = io_read16(boss + 0x14u);
			d0 = d1 == 0u ? d0 : m68k_divs(d0, d1);
			if (d1 == 0u)
				halt_forever();
			io_write16(boss + 0x58u, d0);
			screen_x = (int16_t)(int16_t)io_read16(boss + 0x5Eu) * 0x40u;
			d1 = io_read16(boss + 0x10u);
			screen_x = d1 == 0u ? screen_x : m68k_divs(screen_x, d1);
			if (d1 == 0u)
				halt_forever();
			io_write16(boss + 0x5Au, screen_x);
			r67 = (r67 & ~0xFFu) | (d1 & 0xFFu);
			update_boss_projectile_screen_pos(boss, &screen_x, &base_y, &base_x, p_final_y, &carry);
		}
	}
	*p_screen_x = screen_x;
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
	*p_base_y = (*p_base_y & 0xFFFF0000u) | (base_y & 0xFFFFu);
	*p_base_x = (*p_base_x & 0xFFFF0000u) | (base_x & 0xFFFFu);
	*p_carry = carry;
}

/* Updates a boss projectile's screen position by adding its scroll velocity, then checks whether it has
   left the visible area and sets the carry flag to signal removal. */
void update_boss_projectile_screen_pos(uint32_t projectile, uint32_t *p_x_position, uint32_t *p_base_y, uint32_t *p_base_x, uint32_t *p_final_y, uint32_t *p_carry)
{
	uint32_t x_position = *p_x_position;
	uint32_t base_y = *p_base_y;
	uint32_t base_x = *p_base_x;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t final_y = 0;

	apply_group_speed_offset(final_y, projectile);
	*p_final_y = update_entity_scroll_position(projectile);
	if (io_read8(projectile + 0x1Au) == 5u)
	{
		update_single_projectile_position(projectile, &x_position, &base_y, &base_x, p_final_y);
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	}
	else
	{
		x_position = (x_position & ~0xFFFFu) | io_read16(projectile + 0x50u);
		x_position = (x_position & ~0xFFFFu) | (uint16_t)(x_position - 0x60u);
		carry = (uint16_t)x_position < 0x130u;
		if ((uint16_t)x_position >= 0x130u)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			r65 = x_position;
		}
		else
		{
			x_position = (x_position & ~0xFFFFu) | io_read16(projectile + 0x54u);
			x_position = (x_position & ~0xFFFFu) | (uint16_t)(x_position - 0x10u);
			carry = (uint16_t)x_position < 0xE0u;
			if ((uint16_t)x_position >= 0xE0u)
			{
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				r65 = x_position;
			}
			else
			{
				update_single_projectile_position(projectile, &x_position, &base_y, &base_x, p_final_y);
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
			}
		}
	}
	*p_x_position = x_position;
	*p_base_y = (*p_base_y & 0xFFFF0000u) | (base_y & 0xFFFFu);
	*p_base_x = (*p_base_x & 0xFFFF0000u) | (base_x & 0xFFFFu);
	*p_carry = carry;
}

/* Spawns a boss horse sprite from its stream, positions it relative to the group object, and sets its
   animation and size. */
void spawn_boss_horse(uint32_t group, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_spawned_object, uint32_t *p_carry)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint16_t d0 = 0, d1 = 0, d2 = 0;
	uint32_t a0 = 0, a6 = 0, boss_object = 0, ignored = 0, sprite_data_source = 0;
	uint32_t stack = 0;

	find_active_slot_in_group(group, &ignored, &a6, &carry);
	if (carry == 0u)
	{
		clear_word_array(a6);
		stack = group;
		sprite_data_source = sprite_stream_067796_ADDRESS;
		boss_object = a6;
		load_boss_sprite_data(boss_object, sprite_data_source, &sprite_index, p_sprite_flags);
		a0 = stack;
		d0 = io_read16(a0 + 0x50u);
		d1 = io_read16(a0 + 0x54u);
		d2 = (uint16_t)(d1 - 0x1Cu);
		io_write16(a6 + 0x62u, d2);
		io_write16(a6 + 0x50u, d0 - 8u);
		io_write16(a6 + 0x54u, d1 + 0xEu);
		io_write8(a6 + 2u, 0x91u);
		io_write16(a6 + 0x10u, 0x40u);
		io_write16(a6 + 0x14u, 0x40u);
		io_write8(a6 + 0x1Au, 7u);
		io_write8(a6 + 0x21u, 1u);
		io_write8(a6 + 6u, 8u);
		io_write16(a6 + 0x78u, 0xFF00u);
		io_write16(a6 + 0x7Au, 0x10u);
		io_write16(a6 + 0x7Cu, 0xFA00u);
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
		r70 = d2 & 0xFFu;
	}
	else
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
	*p_spawned_object = a6;
	*p_carry = carry;
}

/* Spawns a boss rider sprite from its stream, positions it relative to the group object, and sets its
   animation and size. */
void spawn_boss_rider(uint32_t group, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_spawned_object)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t carry = 0;
	uint16_t d1 = 0;
	uint32_t a0 = 0, a6 = 0, boss_object = 0, ignored = 0, sprite_data_source = 0;
	uint32_t stack = 0;

	find_active_slot_in_group(group, &ignored, &a6, &carry);
	if (carry == 0u)
	{
		clear_word_array(a6);
		stack = group;
		sprite_data_source = sprite_stream_0678ce_ADDRESS;
		boss_object = a6;
		load_boss_sprite_data(boss_object, sprite_data_source, &sprite_index, p_sprite_flags);
		a0 = stack;
		d1 = io_read16(a0 + 0x54u);
		io_write16(a6 + 0x50u, io_read16(a0 + 0x50u));
		io_write16(a6 + 0x54u, d1 - 0x16u);
		io_write8(a6 + 2u, 0x91u);
		io_write16(a6 + 0x10u, 0x40u);
		io_write16(a6 + 0x14u, 0x40u);
		io_write8(a6 + 0x1Au, 9u);
		io_write8(a6 + 0x21u, 1u);
		io_write8(a6 + 6u, io_read8(a0 + 6u));
	}
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
	*p_spawned_object = a6;
}

/* Spawns a second boss rider sprite variant from its stream, positions it relative to the group object,
   and sets its animation and size. */
void spawn_boss_rider_variant(uint32_t group, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_spawned_object)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t carry = 0;
	uint16_t d1 = 0;
	uint32_t a0 = 0, a6 = 0, boss_object = 0, ignored = 0, sprite_data_source = 0;
	uint32_t stack = 0;

	find_active_slot_in_group(group, &ignored, &a6, &carry);
	if (carry == 0u)
	{
		clear_word_array(a6);
		stack = group;
		sprite_data_source = sprite_stream_0678d8_ADDRESS;
		boss_object = a6;
		load_boss_sprite_data(boss_object, sprite_data_source, &sprite_index, p_sprite_flags);
		a0 = stack;
		d1 = io_read16(a0 + 0x54u);
		io_write16(a6 + 0x50u, io_read16(a0 + 0x50u));
		io_write16(a6 + 0x54u, d1 - 0x16u);
		io_write8(a6 + 2u, 0x91u);
		io_write16(a6 + 0x10u, 0x40u);
		io_write16(a6 + 0x14u, 0x40u);
		io_write8(a6 + 0x1Au, 9u);
		io_write8(a6 + 0x21u, 1u);
		io_write8(a6 + 6u, io_read8(a0 + 6u));
	}
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
	*p_spawned_object = a6;
}

/* Spawns a third boss rider sprite variant from its stream, positions it relative to the group object,
   and sets its animation and size. */
void spawn_boss_rider_third(uint32_t group, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_spawned_object)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t carry = 0;
	uint16_t d1 = 0;
	uint32_t a0 = 0, a6 = 0, boss_object = 0, ignored = 0, sprite_data_source = 0;
	uint32_t stack = 0;

	find_active_slot_in_group(group, &ignored, &a6, &carry);
	if (carry == 0u)
	{
		clear_word_array(a6);
		stack = group;
		sprite_data_source = sprite_stream_0678e2_ADDRESS;
		boss_object = a6;
		load_boss_sprite_data(boss_object, sprite_data_source, &sprite_index, p_sprite_flags);
		a0 = stack;
		d1 = io_read16(a0 + 0x54u);
		io_write16(a6 + 0x50u, io_read16(a0 + 0x50u));
		io_write16(a6 + 0x54u, d1 - 0x16u);
		io_write8(a6 + 2u, 0x91u);
		io_write16(a6 + 0x10u, 0x40u);
		io_write16(a6 + 0x14u, 0x40u);
		io_write8(a6 + 0x1Au, 0xAu);
		io_write8(a6 + 0x21u, 1u);
		io_write8(a6 + 6u, io_read8(a0 + 6u));
	}
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
	*p_spawned_object = a6;
}

/* Checks the state byte of a group slot; if state 9, clears the slot's flag and counter, if state 10,
   sets the slot's action byte. */
void clear_or_flag_group_slot(uint32_t group)
{
	uint16_t count = 0;
	uint32_t a1 = 0;
	uint16_t t1 = 0;

	count = 2u;
	for (;;)
	{
		a1 = group + 0x280u;
		if (io_read8(a1 + 0x1Au) == 9u)
		{
			if (io_read8(a1 + 2u) == 0u)
				return;
			io_write8(a1 + 0x1Au, 0u);
			io_write16(a1 + 2u, 0u);
			return;
		}
		if (io_read8(a1 + 0x1Au) == 0xAu)
			break;
		t1 = count - 1u;
		count = t1;
		if (t1 == 0xFFFFu)
			return;
	}
	if (io_read8(a1 + 2u) == 0u)
		return;
	io_write8(a1 + 0x35u, 1u);
}

/* Checks a group slot's state byte; if state 5, clears the slot and exits, otherwise carries the sub-5
   comparison result. */
void check_group_slot_state(uint32_t group, uint32_t *p_count, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t a1 = 0, count = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	count = 2u;
	for (;;)
	{
		a1 = group + 0x280u;
		t1 = io_read8(a1 + 0x1Au);
		carry = t1 < 5u;
		if (t1 == 5u)
		{
			carry = 0u;
			if (io_read8(a1 + 2u) != 0u)
			{
				io_write8(a1 + 0x1Au, 0u);
				carry = 0u;
				io_write16(a1 + 2u, 0u);
			}
			r65 = count;
			break;
		}
		t2 = count - 1u;
		count = t2;
		if (t2 == 0xFFFFu)
		{
			r65 = count;
			break;
		}
	}
	*p_count = count;
	*p_carry = carry;
}

/* Checks the boss's variant flag to pick a projectile or sprite group, finds a free slot, and spawns a
   boss variant sprite into it. */
void spawn_boss_attack_variant(uint32_t boss_object, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_slot_count)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t carry = 0;
	uint32_t a6 = 0;

	if ((io_read8(boss_object + 0x23u) & 8u) != 0u)
	{
		find_active_slot_in_projectile_group(boss_object, p_slot_count, &a6, &carry);
		if (carry == 0u)
			spawn_boss_variant_sprite(boss_object, a6, &sprite_index, p_sprite_flags);
	}
	else
	{
		find_active_slot_in_group(boss_object, p_slot_count, &a6, &carry);
		if (carry == 0u)
			spawn_boss_variant_sprite(boss_object, a6, &sprite_index, p_sprite_flags);
	}
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
}

/* Spawns a boss variant sprite selected by two 2-bit fields from the source, computes its position, and
   sets its animation and size. */
void spawn_boss_variant_sprite(uint32_t source_object, uint32_t target_object, uint32_t *p_sprite_index, uint32_t *p_sprite_flags)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t a0 = 0, boss_object = 0, dest = 0, source = 0, sprite_data_source = 0;
	uint32_t stack = 0;

	clear_word_array(target_object);
	stack = source_object;
	sprite_data_source = sprite_stream_table_0673a4[(io_read8(source_object + 0xFFu) & 3u) * 4u + (io_read8(source_object + 0x20u) & 3u)];
	boss_object = target_object;
	load_boss_sprite_data(boss_object, sprite_data_source, &sprite_index, p_sprite_flags);
	a0 = stack;
	source = a0;
	r50 = target_object;
	dest = r50;
	compute_sprite_position(source, dest);
	io_write8(target_object + 2u, 0x91u);
	io_write8(target_object + 0xFu, 0x20u);
	io_write16(target_object + 0x10u, 0x40u);
	io_write16(target_object + 0x14u, 0x40u);
	io_write8(target_object + 0x1Au, 5u);
	io_write8(target_object + 0x21u, 1u);
	io_write8(target_object + 6u, 0x40u);
	io_write16(target_object + 0x30u, 0x78u);
	io_write32(target_object + 0x44u, a0);
	io_write8(target_object + 3u, io_read8(target_object + 3u) & 0x7Fu);
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
}
