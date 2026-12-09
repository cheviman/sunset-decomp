/**
 *    Name:        bosses/parts.c
 *    Description: the bosses' parts, sprites and shots
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    09-12-2026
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
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	data_pointer = part_records_0275f8_ADDRESS;
	OBJECT(object)->animations = common_type_minus_3_first_animation_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object)->animation = 0x33u;
	OBJECT(object)->y = 0xA0u;
	OBJECT(object)->sprite_mirror = 3u;
	OBJECT(object)->x_speed = -0x200;
	OBJECT(object)->state++;
	return parts_remaining;
}

/* Decrements the boss part's frame counter and sets its movement direction and speed when the counter
   reaches one. */
void update_boss_part_timer(uint32_t object)
{
	uint8_t counter = 0;
	uint16_t x_speed = 0;
	uint8_t delay_byte = 0;

	grow_object_scale(object);
	delay_byte = OBJECT(object)->delay_byte;
	OBJECT(object)->delay_byte = delay_byte - 1u;
	if (delay_byte != 1u)
		return;
	OBJECT(object)->state++;
	OBJECT(object)->y_speed = 0x200;
	x_speed = 0x200u;
	counter = 2u;
	probe_y_0_15 = 2u;
	if ((uint8_t)OBJECT(object)->countdown != 0u)
	{
		x_speed = (uint16_t)(0u - x_speed);
		counter = 0u;
		probe_y_0_15 = 0u;
	}
	OBJECT(object)->x_speed = x_speed;
	OBJECT(object)->counter = counter;
	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFu) | ((OBJECT(object)->x & 0xFFFFu) << 16u);
	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFF0000u) | (OBJECT(object)->y & 0xFFFFu);
}

/* Runs the boss part's current phase; when the featured object is in state 5 it sets board output and
   EEPROM latch bits and clears the enemy slot table, otherwise it grows the part's scale. */
void update_boss_part_phase(uint32_t boss_part, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_x_speed)
{
	uint32_t featured_object_ref = 0;

	run_boss_part_phase(boss_part, p_x_position, p_y_position, p_x_speed);
	if (featured_object != 0u)
	{
		featured_object_ref = featured_object;
		nearby_player = featured_object_ref;
		if (mem_read8(featured_object_ref + 0x31u) == 5u)
		{
			board_output |= 0x70u;
			io_write8(IO_1C0301, board_output);
			eeprom_port_latch |= 0x10u;
			io_write8(IO_1C0201, eeprom_port_latch);
			clear_enemy_slot_table(boss_part);
			return;
		}
	}
	grow_object_scale(boss_part);
}

/* Grows the object's scale by 2 up to 0x28 and sets bit 0 of its animation_flags. */
void grow_object_scale(uint32_t object)
{
	if (OBJECT(object)->scale < 0x28u)
	{
		OBJECT(object)->scale += 2u;
		OBJECT(object)->animation_flags |= 1u;
	}
}

/* Dispatches the boss part's current phase: reset on speed limit, move down, check if it reached the
   player, or move up. */
void run_boss_part_phase(uint32_t object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_x_speed)
{
	switch ((uint16_t)((OBJECT(object)->counter & 3u) << 2))
	{
	case 0:
		stop_boss_part_at_floor(object);
		break;
	case 4:
		move_boss_part_down(object, p_x_position, p_y_position, p_x_speed);
		break;
	case 8:
		stop_boss_part_at_floor_mirrored(object);
		break;
	case 12:
		move_boss_part_up(object, p_x_position, p_y_position, p_x_speed);
		break;
	}
}

/* When the object's y reaches 0xAC, stops it by clearing its speeds and accelerations, sets its angle to
   0x29 and advances the counter. */
void stop_boss_part_at_floor(uint32_t object)
{
	if (OBJECT(object)->y >= 0xACu)
	{
		OBJECT(object)->angle = 0x29u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		OBJECT(object)->counter++;
	}
}

/* Moves the boss part downward along a direction vector and resets its speed when it reaches the bottom
   of its path. */
void move_boss_part_down(uint32_t object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_x_speed)
{
	uint8_t angle = 0;
	uint16_t speed = 0;
	uint32_t direction_x = 0, ignored = 0, x_position = 0, y_component = 0, y_position = 0;

	OBJECT(object)->angle -= 4u;
	if (OBJECT(object)->angle < 0x57u && OBJECT(object)->angle >= 0x4Eu)
		OBJECT(object)->angle = 0x57u;
	angle = OBJECT(object)->angle;
	speed = 0x1800u;
	compute_direction_vector(angle, speed, &direction_x, &y_component, &ignored);
	x_position = (uint16_t)((uint16_t)(OBJECT(object)->link >> 16u) - 0x20u);
	y_position = (uint16_t)OBJECT(object)->link;
	direction_x = (uint32_t)(int16_t)direction_x << 8;
	x_position = ((x_position << 16) | (x_position >> 16)) + direction_x;
	y_position = ((y_position << 16) | (y_position >> 16)) + ((uint32_t)(int16_t)y_component << 8);
	OBJECT(object)->x_fixed = x_position;
	OBJECT(object)->y_fixed = y_position;
	if (OBJECT(object)->angle == 0x57u)
	{
		OBJECT(object)->counter++;
		OBJECT(object)->x_fraction = 0u;
		OBJECT(object)->y_fraction = 0u;
		OBJECT(object)->y_speed = 0x200;
		OBJECT(object)->x_speed = 0x200;
	}
	probe_tile_kind_0_15 = x_position;
	ground_distance_0_7 = y_position;
	fetch_x_offset_0_7 = direction_x;
	fetch_x_offset_16_31 = direction_x;
	*p_x_position = x_position;
	*p_y_position = y_position;
	*p_x_speed = direction_x;
}

/* When the enemy's y reaches 0xAC, stops it by clearing its speeds and accelerations, sets its angle to
   0xD7 and advances the counter. */
void stop_boss_part_at_floor_mirrored(uint32_t enemy)
{
	if (OBJECT(enemy)->y >= 0xACu)
	{
		OBJECT(enemy)->angle = 0xD7u;
		OBJECT(enemy)->x_acceleration = 0;
		OBJECT(enemy)->x_speed = 0;
		OBJECT(enemy)->y_acceleration = 0;
		OBJECT(enemy)->y_speed = 0;
		OBJECT(enemy)->counter++;
	}
}

/* Moves the boss part upward along a direction vector and resets its speed when it reaches the top of
   its path. */
void move_boss_part_up(uint32_t object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_x_speed)
{
	uint8_t angle = 0;
	uint16_t speed = 0;
	uint32_t direction_x = 0, ignored = 0, x_position = 0, y_component = 0, y_position = 0;

	OBJECT(object)->angle += 4u;
	if (OBJECT(object)->angle >= 0xA9u && OBJECT(object)->angle < 0xB2u)
		OBJECT(object)->angle = 0xA9u;
	angle = OBJECT(object)->angle;
	speed = 0x1800u;
	compute_direction_vector(angle, speed, &direction_x, &y_component, &ignored);
	x_position = (uint16_t)((uint16_t)(OBJECT(object)->link >> 16u) + 0x20u);
	y_position = (uint16_t)OBJECT(object)->link;
	direction_x = (uint32_t)(int16_t)direction_x << 8;
	x_position = ((x_position << 16) | (x_position >> 16)) + direction_x;
	y_position = ((y_position << 16) | (y_position >> 16)) + ((uint32_t)(int16_t)y_component << 8);
	OBJECT(object)->x_fixed = x_position;
	OBJECT(object)->y_fixed = y_position;
	if (OBJECT(object)->angle == 0xA9u)
	{
		OBJECT(object)->counter = 0u;
		OBJECT(object)->x_fraction = 0u;
		OBJECT(object)->y_fraction = 0u;
		OBJECT(object)->y_speed = 0x200;
		OBJECT(object)->x_speed = -0x200;
	}
	probe_tile_kind_0_15 = x_position;
	ground_distance_0_7 = y_position;
	fetch_x_offset_0_7 = direction_x;
	fetch_x_offset_16_31 = direction_x;
	*p_x_position = x_position;
	*p_y_position = y_position;
	*p_x_speed = direction_x;
}

/* Handles the boss part's state, either spawning a simple boss part or advancing the spawn timer. */
uint32_t handle_boss_part_state(uint32_t return_value, uint16_t state, uint32_t object)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		return spawn_boss_part_simple(object);
	case 4:
		grow_boss_part_or_clear_slots(object);
		return return_value;
	}
	unreachable();
}

/* Spawns a boss part by loading its data from a table and setting its basic sprite and behaviour fields
   without position overrides. */
uint32_t spawn_boss_part_simple(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	data_pointer = part_records_0275f8_ADDRESS;
	OBJECT(object)->animations = common_type_minus_3_first_animation_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object)->animation = 0x33u;
	OBJECT(object)->sprite_mirror = 3u;
	OBJECT(object)->state++;
	return parts_remaining;
}

/* Grows the object's scale by 2 per frame up to 0x20 and sets bit 0 of its animation_flags; when the
   featured object is in state 5 it clears the enemy slot table instead. */
void grow_boss_part_or_clear_slots(uint32_t object)
{
	uint32_t featured_object_ref = 0;

	if (featured_object == 0u)
	{
		if (OBJECT(object)->scale < 0x20u)
		{
			OBJECT(object)->scale += 2u;
			OBJECT(object)->animation_flags |= 1u;
		}
		return;
	}
	featured_object_ref = featured_object;
	nearby_player = featured_object_ref;
	if (mem_read8(featured_object_ref + 0x31u) == 5u)
	{
		clear_enemy_slot_table(object);
		return;
	}
	if (OBJECT(object)->scale < 0x20u)
	{
		OBJECT(object)->scale += 2u;
		OBJECT(object)->animation_flags |= 1u;
	}
}

/* Loops over all boss projectiles, updating each one's sprite, position, size and scroll offset,
   removing off-screen or expired ones. */
void update_boss_projectiles(uint32_t count, uint32_t priority_flags, uint32_t sprite_index, uint32_t sprite_flags, uint32_t base_y, uint32_t final_y, uint32_t unused)
{
	uint32_t carry = 0;
	uint16_t x = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, object = 0;
	uint32_t stack = 0;
	uint8_t wait = 0;
	uint16_t part_index = 0;

	object = SPRITE_RAM + 0x2880u;
	count = (count & ~0xFFFFu) | 0x1Fu;
	do
	{
		if (OBJECT(object)->flags != 0u)
		{
			stack = count;
			if (OBJECT(object)->part_animation != 5u)
			{
				if ((uint8_t)(OBJECT(object)->status >> 8u) != 0u)
				{
					update_single_projectile_position(object, &ignored, &base_y, &ignored_2, &final_y);
					wait = OBJECT(object)->wait;
					priority_flags = (priority_flags & ~0xFFu) | wait;
					if (wait == 0u)
						priority_flags = (priority_flags & ~0xFFu) | OBJECT(object)->colour_priority;
					priority_flags = (priority_flags & ~0xFFu) | (uint8_t)(priority_flags << 5);
					probe_y_0_15 = (probe_y_0_15 & ~0xFFu) | (priority_flags & 0xFFu);
					OBJECT(object)->colour = (OBJECT(object)->colour & 0x1Fu) | priority_flags;
				}
				else
				{
					dispatch_boss_projectile(count, &priority_flags, &sprite_index, &sprite_flags, &base_y, &final_y, &object, &unused);
					if (OBJECT(object)->flags != 0u)
					{
						load_next_boss_sprite_frame(object, &sprite_index, &sprite_flags);
						OBJECT(object)->sprite_offset_x = OBJECT(object)->base_offset_x;
						OBJECT(object)->sprite_offset_y = OBJECT(object)->base_offset_y;
						scale_object_size(object);
						apply_scroll_movement_to_object(final_y, object);
						final_y = update_entity_scroll_position(object);
						x = OBJECT(object)->x;
						if ((uint16_t)OBJECT(object)->x_speed == 0u || (x >= 0x60 && x <= 0x18F))
						{
							if ((uint16_t)OBJECT(object)->y_speed == 0u)
							{
								update_single_projectile_position(object, &ignored, &base_y, &ignored_2, &final_y);
								wait = OBJECT(object)->wait;
								priority_flags = (priority_flags & ~0xFFu) | wait;
								if (wait == 0u)
									priority_flags = (priority_flags & ~0xFFu) | OBJECT(object)->colour_priority;
								priority_flags = (priority_flags & ~0xFFu) | (uint8_t)(priority_flags << 5);
								probe_y_0_15 = (probe_y_0_15 & ~0xFFu) | (priority_flags & 0xFFu);
								OBJECT(object)->colour = (OBJECT(object)->colour & 0x1Fu) | priority_flags;
							}
							else if (OBJECT(object)->y_speed < 0)
							{
								if (OBJECT(object)->y < 0x10u)
									clear_object_records(object, &ignored, &priority_flags, &carry);
								else
								{
									update_single_projectile_position(object, &ignored, &base_y, &ignored_2, &final_y);
									wait = OBJECT(object)->wait;
									priority_flags = (priority_flags & ~0xFFu) | wait;
									if (wait == 0u)
										priority_flags = (priority_flags & ~0xFFu) | OBJECT(object)->colour_priority;
									priority_flags = (priority_flags & ~0xFFu) | (uint8_t)(priority_flags << 5);
									probe_y_0_15 = (probe_y_0_15 & ~0xFFu) | (priority_flags & 0xFFu);
									OBJECT(object)->colour = (OBJECT(object)->colour & 0x1Fu) | priority_flags;
								}
							}
							else if (OBJECT(object)->y >= 0xF0u)
								clear_object_records(object, &ignored, &priority_flags, &carry);
							else
							{
								update_single_projectile_position(object, &ignored, &base_y, &ignored_2, &final_y);
								wait = OBJECT(object)->wait;
								priority_flags = (priority_flags & ~0xFFu) | wait;
								if (wait == 0u)
									priority_flags = (priority_flags & ~0xFFu) | OBJECT(object)->colour_priority;
								priority_flags = (priority_flags & ~0xFFu) | (uint8_t)(priority_flags << 5);
								probe_y_0_15 = (probe_y_0_15 & ~0xFFu) | (priority_flags & 0xFFu);
								OBJECT(object)->colour = (OBJECT(object)->colour & 0x1Fu) | priority_flags;
							}
						}
						else
							clear_object_records(object, &ignored, &priority_flags, &carry);
					}
				}
			}
			else
			{
				update_timed_boss_projectile(object, &ignored, &base_y, &ignored_2, &final_y, &ignored_3, &carry);
				if (carry)
				{
					OBJECT(object)->sprite_control = 0u;
					OBJECT(object)->flags = 0u;
					OBJECT(object)->contact_mask = 0u;
					OBJECT(object)->rest_y = 0u;
					OBJECT(object)->draw_order = 0u;
					OBJECT(object)->frame_extra = 0u;
					OBJECT(object)->part_animation = 0u;
				}
				else
				{
					wait = OBJECT(object)->wait;
					priority_flags = (priority_flags & ~0xFFu) | wait;
					if (wait == 0u)
						priority_flags = (priority_flags & ~0xFFu) | OBJECT(object)->colour_priority;
					priority_flags = (priority_flags & ~0xFFu) | (uint8_t)(priority_flags << 5);
					probe_y_0_15 = (probe_y_0_15 & ~0xFFu) | (priority_flags & 0xFFu);
					OBJECT(object)->colour = (OBJECT(object)->colour & 0x1Fu) | priority_flags;
				}
			}
			count = stack;
		}
		object += 0x80u;
		part_index = count - 1u;
		count = (count & ~0xFFFFu) | part_index;
	} while (part_index != 0xFFFFu);
}

/* Clears as many 128-byte object records as the object's parts field says, decrementing the
   remaining-parts byte of the source object for each, and reports through carry when that count was
   zero. */
void clear_object_records(uint32_t object, uint32_t *p_pointer, uint32_t *p_count, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t count = 0, object_2 = 0, source = 0;
	uint8_t source_parts_remaining = 0;
	uint16_t records_left = 0;

	object_2 = object;
	count = OBJECT(object)->parts;
	count = (uint8_t)(count - 1u);
	do
	{
		OBJECT(object_2)->sprite_control = 0u;
		OBJECT(object_2)->flags = 0u;
		OBJECT(object_2)->contact_mask = 0u;
		OBJECT(object_2)->rest_y = 0u;
		OBJECT(object_2)->draw_order = 0u;
		OBJECT(object_2)->frame_extra = 0u;
		OBJECT(object_2)->status &= 0xFFu;
		source = OBJECT(object)->source;
		carry = 0u;
		*p_pointer = source;
		probe_x_8_15 = *p_pointer;
		if (source != 0u)
		{
			source_parts_remaining = mem_read8(source + 0x16u);
			carry = source_parts_remaining == 0u;
			mem_write8(source + 0x16u, source_parts_remaining - 1u);
		}
		records_left = count - 1u;
		count = records_left;
		object_2 += 0x80u;
	} while (records_left != 0xFFFFu);
	script_arguments = object_2;
	probe_y_0_15 = count & 0xFFu;
	*p_count = count;
	*p_carry = carry;
}

/* Returns whether bit 0 of the object's byte at offset 0x60 is clear. */
uint32_t check_object_bit_clear(uint32_t object)
{
	uint32_t zero = 0;

	zero = (OBJECT(object)->combat & 1u) == 0u;
	return zero;
}

/* Decrements the boss's sprite timer and, when it reaches zero, loads the next sprite command data to
   update the boss's attributes and position. */
void load_next_boss_sprite_frame(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_sprite_flags)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t frame = 0;
	uint8_t frame_time = 0;

	frame_time = OBJECT(boss)->frame_time;
	OBJECT(boss)->frame_time = frame_time - 1u;
	if (frame_time != 1u)
	{
		OBJECT(boss)->script_end = 0u;
		return;
	}
	frame = OBJECT(boss)->frame;
	load_boss_sprite_data(boss, frame, &sprite_index, p_sprite_flags);
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
}

/* Reads a sprite command stream from the source data to configure the boss's attributes, speed, and
   position, returning the new sprite index and flags. */
void load_boss_sprite_data(uint32_t boss_object, uint32_t sprite_data_source, uint32_t *p_updated_sprite_index, uint32_t *p_sprite_flags)
{
	uint16_t updated_sprite_index = (uint16_t)*p_updated_sprite_index;
	uint8_t command_flags = 0, d0 = 0, frame_time = 0, sprite_flag_bits = 0;
	uint16_t base_offset_y = 0;
	uint32_t command_stream_cursor = 0, sprite_data = 0, sprite_index = 0;

	for (;;)
	{
		sprite_flag_bits = mem_read8(sprite_data_source);
		sprite_data_source++;
		frame_time = mem_read8(sprite_data_source);
		sprite_data_source++;
		if (sprite_flag_bits == 0xFFu)
		{
			OBJECT(boss_object)->script_end = 0xFFu;
			probe_y_0_15 = frame_time;
			return;
		}
		if (sprite_flag_bits != 0x80u)
			break;
		sprite_data_source = mem_read32(sprite_data_source);
	}
	OBJECT(boss_object)->frame_time = frame_time;
	sprite_data = boss_object;
	command_stream_cursor = sprite_data_source;
	command_flags = mem_read8(command_stream_cursor);
	d0 = (uint8_t)command_flags;
	OBJECT(boss_object)->sprite_flags = (OBJECT(boss_object)->sprite_flags & ~0xFu & (command_flags >> 2) & 0x30u) | (d0 & 0xFu) | (d0 & 0x30u);
	*p_sprite_flags = 0u;
	command_stream_cursor++;
	set_sprite_attributes(boss_object, sprite_data, &sprite_index, p_sprite_flags, &command_stream_cursor);
	OBJECT(boss_object)->base_offset_x = (int8_t)mem_read8(command_stream_cursor);
	command_stream_cursor++;
	base_offset_y = (uint16_t)(int8_t)mem_read8(command_stream_cursor);
	OBJECT(boss_object)->base_offset_y = base_offset_y;
	OBJECT(boss_object)->frame = command_stream_cursor + 1u;
	OBJECT(boss_object)->script_end = 0u;
	probe_x_8_15 = base_offset_y;
	probe_y_0_15 = frame_time;
	*p_updated_sprite_index = (*p_updated_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
}

/* Looks up a scale factor from the object's byte at offset 0xF and writes it to the object's size fields
   at offsets 0x10 and 0x14. */
uint32_t scale_object_size(uint32_t object)
{
	uint32_t scale_table_address = 0;

	scale_table_address = scale_table_ADDRESS;
	OBJECT(object)->sprite_zoom_y = scale_table[OBJECT(object)->scale];
	OBJECT(object)->sprite_zoom_x = OBJECT(object)->sprite_zoom_y;
	return scale_table_address;
}

/* Reads the projectile's type byte and dispatches it to the appropriate per-type update routine through
   the jump table. */
void dispatch_boss_projectile(uint32_t count, uint32_t *p_priority_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_base_y, uint32_t *p_final_y, uint32_t *p_projectile, uint32_t *p_unused)
{
	uint32_t carry = 0;
	uint32_t action_table = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	count = (count & ~0xFFu) | OBJECT(*p_projectile)->state;
	action_table = code_table_058bce_ADDRESS;
	run_object_action_dispatch(action_table, &count, p_priority_flags, p_sprite_index, p_sprite_flags, p_base_y, &ignored, p_final_y, p_projectile, &ignored_2, p_unused, &ignored_3, &carry);
}

/* Updates the boss's sprite state and movement each frame, loading sprite data, refreshing the scroll
   line, and computing the movement vector. */
void update_boss_sprite_and_movement(uint32_t *p_scroll_offset, uint32_t *p_sprite_flags, uint32_t *p_updated_sprite_index, uint32_t *p_updated_speed, uint32_t *p_updated_x_velocity, uint32_t *p_updated_y_velocity, uint32_t *p_boss_object, uint32_t *p_data_pointer, uint32_t *p_tile_pattern_table, uint32_t *p_vector_table, uint32_t *p_not_finished)
{
	uint32_t scroll_offset = *p_scroll_offset;
	uint32_t boss_object = *p_boss_object;
	uint32_t data_pointer = *p_data_pointer;
	uint32_t not_finished = *p_not_finished;
	uint32_t no_object_found = 0;
	uint8_t direction_index = 0;
	uint16_t box_width = 0, box_width_2 = 0, d1 = 0, side_offset = 0;
	uint32_t a1 = 0, a2 = 0, angle_lookup = 0, box_x = 0, box_y = 0, d0 = 0, source = 0, sprite_data_source = 0, sprite_stream_table = 0, table_entry_pointer = 0;
	uint32_t stack = 0, stack_8 = 0;
	uint8_t script_end_state = 0;

	table_entry_pointer = OBJECT(boss_object)->source;
	sprite_stream_table = table_entry_pointer;
	script_arguments = sprite_stream_table;
	if ((mem_read8(table_entry_pointer + 0x22u) & 2u) != 0u)
	{
		find_next_object_in_memory(p_updated_x_velocity, &table_entry_pointer, &no_object_found);
		if (no_object_found == 0u)
		{
			OBJECT(boss_object)->flags &= 0x7Fu;
			scroll_offset = (scroll_offset & ~0xFFFFu) | mem_read16(sprite_stream_table + 0x50u);
			side_offset = 8u;
			if ((mem_read8(sprite_stream_table + 0xBu) & 0x10u) != 0u)
				side_offset = (uint16_t)(0u - side_offset);
			scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)(scroll_offset + side_offset);
			box_width = 8u;
			if (OBJECT(boss_object)->sprite_code != 0u)
			{
				scroll_offset = (scroll_offset & ~0xFFFFu) | mem_read16(table_entry_pointer + 0xCu);
				scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)(scroll_offset + (uint16_t)(OBJECT(boss_object)->link >> 16u));
				box_width = 8u;
				OBJECT(boss_object)->flags |= 0x80u;
			}
			OBJECT(boss_object)->box_width = box_width;
			OBJECT(boss_object)->x = scroll_offset;
			scroll_offset = (scroll_offset & ~0xFFFFu) | mem_read16(sprite_stream_table + 0x54u);
			d1 = 0x10u;
			probe_y_0_15 = 0x10u;
			box_width_2 = 8u;
			second_probe_x_0_15 = 8u;
			if ((mem_read8(sprite_stream_table + 0x23u) & 1u) != 0u)
			{
				d1 = 0xEu;
				probe_y_0_15 = 0xEu;
				box_width_2 = 4u;
				second_probe_x_0_15 = 4u;
			}
			scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)(scroll_offset + d1);
			probe_x_8_15 = scroll_offset;
			if (OBJECT(boss_object)->sprite_code != 0u)
			{
				scroll_offset = (scroll_offset & ~0xFFFFu) | mem_read16(table_entry_pointer + 8u);
				scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)(scroll_offset + (uint16_t)OBJECT(boss_object)->link);
				probe_x_8_15 = scroll_offset;
				box_width_2 = 8u;
				second_probe_x_0_15 = box_width_2;
			}
			OBJECT(boss_object)->y = scroll_offset;
			OBJECT(boss_object)->box_width = box_width_2;
		}
	}
	refresh_scroll_object_line(boss_object, p_sprite_flags, p_updated_sprite_index, p_updated_speed, p_updated_x_velocity, p_updated_y_velocity, p_tile_pattern_table, p_vector_table);
	if (OBJECT(boss_object)->combat != 0u)
	{
		script_end_state = OBJECT(boss_object)->script_end;
		not_finished = script_end_state < 0xFFu;
		if (script_end_state == 0xFFu)
		{
			if (OBJECT(boss_object)->state == 4u)
			{
				d0 = (((OBJECT(boss_object)->angle | (probe_x_8_15 & 0xFF00u)) >> 5) & 7u) * 0xAu;
				a1 = data_058f9a_ADDRESS + d0;
				d0 = DATA8(a1);
				stack = a1 + 1u;
				a1 = sprite_stream_0677ca_ADDRESS;
				if ((mem_read8(OBJECT(boss_object)->source + 0x27u) & 1u) != 0u)
					a1 = boss_looping_alternate_stream_ADDRESS;
				stack_8 = a1;
				OBJECT(boss_object)->sprite_flags &= 0xCFu;
				OBJECT(boss_object)->sprite_flags |= d0;
				OBJECT(boss_object)->scale = 0x10u;
				load_boss_sprite_data(boss_object, a1, p_sprite_flags, p_updated_sprite_index);
				a1 = stack_8;
				data_pointer = stack;
				d0 = DATA8(data_pointer);
				OBJECT(boss_object + 0x80u)->sprite_flags &= 0xCFu;
				OBJECT(boss_object + 0x80u)->sprite_flags |= d0;
				source = OBJECT(boss_object)->source;
				data_pointer++;
				if (OBJECT(boss_object)->move_flags == 0u)
				{
					mem_write16(source + 0xF6u, OBJECT(boss_object)->x);
					mem_write16(source + 0xF8u, OBJECT(boss_object)->y);
				}
				else
				{
					OBJECT(boss_object)->x = mem_read16(source + 0xF6u);
					OBJECT(boss_object)->y = mem_read16(source + 0xF8u);
				}
				if ((mem_read8(source + 0x27u) & 2u) != 0u)
				{
					d0 = mem_read16(source + 0x22u);
					if ((d0 & 0x10u) == 0u)
					{
						d0 = d0 & 9u;
						if (d0 != 9u)
						{
							d0 = OBJECT(boss_object)->angle;
							d0 = d0 >> 5;
							direction_index = (uint8_t)d0;
							second_probe_x_0_15 = (second_probe_x_0_15 & ~0xFFu) | direction_index;
							d0 = (uint16_t)(d0 << 2);
							data_pointer = data_058fea_ADDRESS + d0;
							d0 = DATA16(data_pointer);
							data_pointer += 2u;
							if ((direction_index == 0u || direction_index == 4u) && (mem_read8(source + 0xBu) & 0x10u) != 0u)
								d0 = (uint16_t)(0u - d0);
							OBJECT(boss_object)->x += d0;
							d0 = DATA16(data_pointer);
							OBJECT(boss_object)->y += d0;
						}
					}
				}
				OBJECT(boss_object + 0x80u)->x = OBJECT(boss_object)->x;
				OBJECT(boss_object + 0x80u)->y = OBJECT(boss_object)->y;
				if ((mem_read8(source + 0x27u) & 2u) != 0u)
				{
					d0 = mem_read16(source + 0x22u);
					if ((d0 & 0x10u) == 0u)
					{
						d0 = d0 & 9u;
						if (d0 != 9u)
						{
							d0 = OBJECT(boss_object)->angle;
							d0 = d0 >> 5;
							second_probe_x_0_15 = (second_probe_x_0_15 & ~0xFFu) | d0;
							d0 = (uint16_t)(d0 << 4);
							d0 = (uint16_t)(d0 + ((OBJECT(boss_object)->move_flags & 3u) << 2));
							data_pointer = data_05900a_ADDRESS + d0;
						}
					}
				}
				box_x = DATA16(data_pointer);
				OBJECT(boss_object)->x += box_x;
				box_x = (uint16_t)(box_x << 4);
				OBJECT(boss_object)->box_x = box_x;
				data_pointer += 2u;
				box_y = DATA16(data_pointer);
				OBJECT(boss_object)->y += box_y;
				box_y = (uint16_t)(box_y << 4);
				OBJECT(boss_object)->box_y = box_y;
				data_pointer += 2u;
				box_x = DATA16(data_pointer);
				OBJECT(boss_object + 0x80u)->x += box_x;
				box_x = (uint16_t)(box_x << 4);
				OBJECT(boss_object + 0x80u)->box_x = box_x;
				data_pointer += 2u;
				scroll_offset = DATA16(data_pointer);
				OBJECT(boss_object + 0x80u)->y += scroll_offset;
				scroll_offset = (uint16_t)(scroll_offset << 4);
				probe_x_8_15 = scroll_offset;
				OBJECT(boss_object + 0x80u)->box_y = scroll_offset;
				OBJECT(boss_object)->timer = 1u;
				OBJECT(boss_object)->box_width = 2u;
				OBJECT(boss_object)->box_height = 2u;
				data_pointer += 2u;
				stack = a1;
				update_boss_movement_vector(boss_object, p_updated_speed, p_updated_x_velocity, p_updated_y_velocity, p_vector_table, &not_finished);
				sprite_data_source = stack;
				OBJECT(boss_object + 0x80u)->sprite_flags = OBJECT(boss_object)->sprite_flags;
				stack = boss_object;
				boss_object += 0x80u;
				OBJECT(boss_object)->scale = 0x10u;
				load_boss_sprite_data(boss_object, sprite_data_source, p_sprite_flags, p_updated_sprite_index);
				boss_object = stack;
				OBJECT(boss_object + 0x80u)->x_speed = OBJECT(boss_object)->x_speed;
				OBJECT(boss_object + 0x80u)->y_speed = OBJECT(boss_object)->y_speed;
				OBJECT(boss_object + 0x80u)->box_width = 2u;
				OBJECT(boss_object + 0x80u)->box_height = 2u;
				OBJECT(boss_object + 0x80u)->state = 5u;
				OBJECT(boss_object + 0x80u)->timer = 1u;
				OBJECT(boss_object + 0x80u)->flags |= 0x80u;
				OBJECT(boss_object + 0x80u)->combat = OBJECT(boss_object)->combat;
				OBJECT(boss_object)->parts = 1u;
				OBJECT(boss_object + 0x80u)->status &= 0xFFu;
				OBJECT(boss_object + 0x80u)->parts = 1u;
				OBJECT(boss_object + 0x80u)->sprite_code = OBJECT(boss_object)->sprite_code;
				not_finished = 0u;
				OBJECT(boss_object + 0x80u)->colour = OBJECT(boss_object)->colour;
				script_arguments = source;
			}
			else
			{
				a2 = sprite_stream_table_058eda_ADDRESS;
				if ((mem_read8(OBJECT(boss_object)->source + 0x27u) & 1u) != 0u)
					a2 = sprite_stream_table_058f3a_ADDRESS;
				angle_lookup = (((OBJECT(boss_object)->angle | (probe_x_8_15 & 0xFF00u)) >> 4) & 0xFu) * 6u;
				a1 = a2 + angle_lookup;
				scroll_offset = DATA16(a1);
				probe_x_8_15 = scroll_offset;
				sprite_data_source = DATA32(a1 + 2u);
				OBJECT(boss_object)->sprite_flags &= 0xCFu;
				OBJECT(boss_object)->sprite_flags |= scroll_offset;
				load_boss_sprite_data(boss_object, sprite_data_source, p_sprite_flags, p_updated_sprite_index);
				OBJECT(boss_object)->box_width = 2u;
				OBJECT(boss_object)->box_height = 2u;
				script_arguments = a2;
				update_boss_movement_vector(boss_object, p_updated_speed, p_updated_x_velocity, p_updated_y_velocity, p_vector_table, &not_finished);
			}
		}
	}
	else
	{
		OBJECT(boss_object)->state++;
		sprite_data_source = scroll_sprite_terrain_stream_ADDRESS;
		load_boss_sprite_data(boss_object, sprite_data_source, p_sprite_flags, p_updated_sprite_index);
		not_finished = reset_object_counters(boss_object);
	}
	*p_scroll_offset = scroll_offset;
	*p_boss_object = boss_object;
	*p_data_pointer = data_pointer;
	*p_not_finished = not_finished;
}

/* Computes the boss's movement vector from its direction and speed, updates its velocity fields, and
   increments the movement timer. */
void update_boss_movement_vector(uint32_t boss_object, uint32_t *p_updated_speed, uint32_t *p_x_velocity, uint32_t *p_y_velocity, uint32_t *p_vector_table, uint32_t *p_timer_wrapped)
{
	uint32_t timer_wrapped = *p_timer_wrapped;
	uint8_t angle = 0;
	uint16_t updated_speed = 0;
	uint32_t velocity_vector = 0;
	uint8_t state = 0;

	angle = OBJECT(boss_object)->angle;
	updated_speed = OBJECT(boss_object)->action_time;
	ground_distance_0_7 = updated_speed;
	updated_speed = (uint16_t)((updated_speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu));
	compute_direction_vector(angle, updated_speed, &velocity_vector, p_y_velocity, p_vector_table);
	fetch_x_offset_0_7 = velocity_vector;
	fetch_x_offset_16_31 = velocity_vector;
	OBJECT(boss_object)->x_speed = (velocity_vector & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
	OBJECT(boss_object)->y_speed = *p_y_velocity;
	state = OBJECT(boss_object)->state;
	timer_wrapped = (uint8_t)(state + 1u) < state;
	OBJECT(boss_object)->state = state + 1u;
	*p_updated_speed = (*p_updated_speed & 0xFFFF0000u) | updated_speed;
	*p_x_velocity = velocity_vector;
	*p_timer_wrapped = timer_wrapped;
}

/* Spawns a boss projectile, choosing the animation table by the boss's state flags and optionally
   spawning a split shot. */
void spawn_boss_projectile_by_state(uint32_t boss, uint32_t spawn_offset, uint32_t *p_speed_x, uint32_t *p_wave_state, uint32_t *p_speed_y, uint32_t *p_count, uint32_t *p_projectile, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint8_t direction = 0;
	uint16_t status_bits = 0;
	uint32_t animation_table = 0, projectile_x_offset = 0, speed_x = 0, sprite_data_source = 0;

	sprite_data_source = boss_projectile_stream_table_ADDRESS;
	if ((OBJECT(boss)->move_flags & 0x10u) != 0u)
	{
		animation_table = player_offset_table_067fc6_ADDRESS;
		speed_x = 0u;
		direction = 0u;
		spawn_boss_projectile_child((uint8_t)speed_x, direction, boss, sprite_data_source, animation_table, &projectile_x_offset, p_speed_y, p_count, p_projectile);
	}
	else
	{
		animation_table = player_offset_table_067aa6_ADDRESS;
		if ((OBJECT(boss)->target_angle & 2u) == 0u)
		{
			speed_x = 0u;
			direction = 0u;
			spawn_boss_projectile_child((uint8_t)speed_x, direction, boss, sprite_data_source, animation_table, &projectile_x_offset, p_speed_y, p_count, p_projectile);
		}
		else
		{
			animation_table = player_offset_table_067d36_ADDRESS;
			speed_x = 0u;
			direction = 0u;
			spawn_boss_projectile_child((uint8_t)speed_x, direction, boss, sprite_data_source, animation_table, &projectile_x_offset, p_speed_y, p_count, p_projectile);
			status_bits = OBJECT(boss)->status & 9u;
			probe_x_8_15 = status_bits;
			if (status_bits != 9u)
			{
				direction = 2u;
				spawn_boss_projectile_shot(direction, boss, spawn_offset, &speed_x, &projectile_x_offset, p_speed_y, p_count, p_projectile);
			}
		}
	}
	carry = 0u;
	*p_speed_x = speed_x;
	*p_wave_state = (*p_wave_state & 0xFFFF0000u) | (projectile_x_offset & 0xFFFFu);
	*p_carry = carry;
}

/* Spawns a projectile from the boss with an x speed of 0x10 whose sign follows the boss's facing (zero
   while start_ride_state is 2), and for boss kinds below 2 resets the new projectile's flags, state,
   timer and combat fields. */
void spawn_boss_projectile_shot(uint8_t direction, uint32_t boss, uint32_t spawn_offset, uint32_t *p_speed_x, uint32_t *p_wave_state, uint32_t *p_speed_y, uint32_t *p_count, uint32_t *p_projectile)
{
	uint8_t animations = 0;
	uint32_t animation_table = 0, object = 0, projectile_x_offset = 0, speed_x = 0, sprite_data_source = 0;

	object = spawn_offset;
	sprite_data_source = boss_shot_stream_table_ADDRESS;
	animation_table = boss_shot_offset_tables_ADDRESS;
	animations = (uint8_t)(OBJECT(boss + 0x80u)->animations >> 24u);
	speed_x = 0x10u;
	if (animations < 0x90u)
		speed_x = (uint8_t)(0u - speed_x);
	if ((animations == 0u || animations == 0x80u) && (OBJECT(boss)->health & 0x10u) != 0u)
		speed_x = (uint8_t)(0u - speed_x);
	if (OBJECT(boss)->start_ride_state == 2u)
	{
		sprite_data_source = boss_projectile_stream_table_ADDRESS;
		speed_x = 0u;
	}
	spawn_boss_projectile_child((uint8_t)speed_x, direction, boss, sprite_data_source, animation_table, &projectile_x_offset, p_speed_y, p_count, &object);
	if (OBJECT(boss)->kind < 2u)
	{
		OBJECT(object)->flags = 1u;
		OBJECT(object)->state += 3u;
		OBJECT(object)->timer = 2u;
		OBJECT(object)->combat = 0u;
	}
	*p_speed_x = speed_x;
	*p_wave_state = (*p_wave_state & 0xFFFF0000u) | (projectile_x_offset & 0xFFFFu);
	*p_projectile = object;
}

/* Spawns a projectile from the boss, loading its sprite data and setting up the projectile's position,
   velocity and animation fields, including the split child case. */
void spawn_boss_projectile_child(uint8_t speed_x, uint8_t direction, uint32_t boss, uint32_t sprite_data_source, uint32_t animation_table, uint32_t *p_x_position, uint32_t *p_sprite_flags, uint32_t *p_count, uint32_t *p_projectile)
{
	uint32_t sprite_flags = *p_sprite_flags;
	uint32_t projectile = *p_projectile;
	uint8_t animations = 0, sprite_extra_flags = 0;
	uint16_t action_time = 0, animation_frame_index = 0, sprite_x = 0, x_position = 0, y = 0;
	uint32_t animation_entry = 0, boss_object = 0, ignored = 0, object = 0, object_2 = 0, object_record = 0;
	uint32_t stack = 0;

	if (OBJECT(boss)->start_ride_state == 2u)
		projectile -= 0x80u;
	OBJECT(projectile)->combat = 0x80u;
	OBJECT(projectile)->move_flags = direction;
	animations = (uint8_t)(OBJECT(boss + 0x80u)->animations >> 24u);
	OBJECT(projectile)->angle = speed_x + animations;
	sprite_data_source = mem_read32(sprite_data_source + ((uint8_t)((animations >> 3) + 2u) & 0x1Cu));
	stack = boss;
	boss_object = projectile;
	load_boss_sprite_data(boss_object, sprite_data_source, &ignored, &sprite_flags);
	object_2 = stack;
	OBJECT(object_2)->sprite_offset_x = OBJECT(object_2)->base_offset_x;
	OBJECT(object_2)->sprite_offset_y = OBJECT(object_2)->base_offset_y;
	find_next_object_in_io(object_2, p_count, &object_record);
	tile_ram_cursor = object_record;
	sprite_x = OBJECT(LINKED(object_record, tile_ram_cursor & 0xFFFFu))->sprite_x;
	y = OBJECT(LINKED(object_record, tile_ram_cursor & 0xFFFFu))->sprite_y;
	animation_frame_index = (uint8_t)(OBJECT(object_2 + 0x80u)->animations >> 24u);
	animation_frame_index = animation_frame_index >> 3;
	animation_frame_index = (uint8_t)(animation_frame_index + 2u) >> 2;
	OBJECT(projectile)->direction = (uint8_t)animation_frame_index;
	if ((OBJECT(object_2)->move_flags & 1u) != 0u)
	{
		animation_frame_index -= 2u;
		if (animation_frame_index < 5u)
			animation_frame_index += 8u;
	}
	animation_frame_index = (uint16_t)(animation_frame_index * 6u);
	if ((OBJECT(object_2)->move_flags & 8u) != 0u)
		animation_table += 0x148u;
	animation_entry = mem_read32(animation_table + (int16_t)((uint32_t)(int8_t)OBJECT(object_2)->kind << 2));
	x_position = mem_read16(animation_entry + (int16_t)animation_frame_index);
	sprite_flags = (sprite_flags & ~0xFFFFu) | mem_read16(animation_entry + 2u + (int16_t)animation_frame_index);
	sprite_extra_flags = mem_read8(animation_entry + 4u + (int16_t)animation_frame_index);
	if (((uint8_t)(OBJECT(object_2 + 0x80u)->animations >> 24u) == 0u || (uint8_t)(OBJECT(object_2 + 0x80u)->animations >> 24u) == 0x80u) && (OBJECT(object_2)->health & 0x10u) != 0u)
	{
		x_position = (uint16_t)(0u - x_position);
		sprite_extra_flags ^= 0x10u;
	}
	OBJECT(projectile)->link = (OBJECT(projectile)->link & 0xFFFFu) | ((x_position & 0xFFFFu) << 16u);
	OBJECT(projectile)->link = (OBJECT(projectile)->link & 0xFFFF0000u) | (sprite_flags & 0xFFFFu);
	y += sprite_flags;
	OBJECT(projectile)->x = sprite_x + x_position;
	OBJECT(projectile)->x_fraction = 0u;
	OBJECT(projectile)->y = y;
	OBJECT(projectile)->y_fraction = 0u;
	OBJECT(projectile)->sprite_flags |= sprite_extra_flags;
	OBJECT(projectile)->state = 0u;
	OBJECT(projectile)->flags = 0x81u;
	OBJECT(projectile)->table &= 0xFFFFu;
	OBJECT(projectile)->table = (OBJECT(projectile)->table & 0xFFFF0000u) | 0xFFFCu;
	OBJECT(projectile)->source = object_2;
	OBJECT(projectile)->scale = 0x20u;
	OBJECT(projectile)->sprite_zoom_y = 0x40u;
	OBJECT(projectile)->sprite_zoom_x = 0x40u;
	OBJECT(projectile)->x_speed = 0;
	OBJECT(projectile)->y_speed = 0;
	OBJECT(projectile)->attack = 1u;
	OBJECT(projectile)->draw_order = 0x40u;
	if ((OBJECT(object_2)->move_flags & 8u) == 0u)
		OBJECT(projectile)->flags |= 0x10u;
	action_time = 0x600u;
	if ((OBJECT(object_2)->target_angle & 1u) != 0u)
		action_time = 0x7C0u;
	OBJECT(projectile)->action_time = action_time;
	OBJECT(projectile)->box_width = 8u;
	OBJECT(projectile)->box_height = 8u;
	OBJECT(projectile)->colour_priority = 1u;
	if (OBJECT(object_2)->start_ride_state == 2u)
	{
		OBJECT(projectile)->kind = 2u;
		OBJECT(projectile)->parts = 2u;
		OBJECT(object_2)->animation_flags += 2u;
		OBJECT(projectile)->state += 4u;
		object = projectile + 0x80u;
		OBJECT(object)->move_flags = OBJECT(projectile)->move_flags;
		OBJECT(object)->move_flags++;
		OBJECT(object)->state = 0u;
		OBJECT(object)->flags = OBJECT(projectile)->flags;
		OBJECT(object)->flags &= 0x7Fu;
		OBJECT(object)->scale = 0x20u;
		OBJECT(object)->sprite_zoom_y = 0x40u;
		OBJECT(object)->sprite_zoom_x = 0x40u;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_speed = 0;
		OBJECT(object)->attack = 1u;
		OBJECT(object)->draw_order = 0x40u;
		OBJECT(object)->box_width = 8u;
		OBJECT(object)->box_height = 8u;
		OBJECT(object)->colour_priority = 1u;
		OBJECT(object)->status = (OBJECT(object)->status & 0xFFu) | 0x100u;
		OBJECT(object)->kind = 2u;
		OBJECT(object)->parts = 0u;
		OBJECT(object)->sprite_offset_x = 0;
		OBJECT(object)->sprite_offset_y = 0;
		OBJECT(object)->angle = OBJECT(projectile)->angle;
		OBJECT(object)->source = object_2;
		script_arguments = animation_entry;
		probe_x_8_15 = action_time;
		probe_y_0_15 = y & 0xFFu;
		second_probe_x_0_15 = sprite_extra_flags;
		probe_tile_number_8_15 = x_position;
		probe_tile_kind_0_15 = sprite_flags;
	}
	else
	{
		OBJECT(projectile)->parts = 1u;
		OBJECT(object_2)->animation_flags++;
		script_arguments = animation_entry;
		probe_x_8_15 = action_time;
		probe_y_0_15 = y & 0xFFu;
		second_probe_x_0_15 = sprite_extra_flags;
		probe_tile_number_8_15 = x_position;
		probe_tile_kind_0_15 = sprite_flags;
	}
	*p_x_position = (*p_x_position & 0xFFFF0000u) | x_position;
	*p_sprite_flags = sprite_flags;
	*p_projectile = projectile;
}

/* Sets bit 0x80 in the object's terrain_flags and, when its sprite_code is non-zero, fetches its scroll
   line with speed and clears its combat field if terrain_flags bits 0x30 are set. */
void refresh_scroll_object_line(uint32_t scroll_object, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_line, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table)
{
	OBJECT(scroll_object)->terrain_flags |= 0x80u;
	if (OBJECT(scroll_object)->sprite_code != 0u)
	{
		fetch_scroll_line_with_speed(scroll_object, p_scroll_flags, p_map_base, p_tile_index, p_tile_line, p_tile_position, p_tile_data_table, p_tile_pattern_table);
		if ((OBJECT(scroll_object)->terrain_flags & 0x30u) != 0u)
			OBJECT(scroll_object)->combat = 0u;
	}
}

/* Picks the object record that goes with a boss part: when the status word masks to 1 it steps to the
   next 0x80-byte record if the kind byte is 1, otherwise it scans up to six records for one whose byte
   at offset 0x74 is non-zero, flagging when none is found. */
void find_next_object_in_memory(uint32_t *p_count, uint32_t *p_object_record, uint32_t *p_no_object_found)
{
	uint32_t count = *p_count;
	uint32_t object_record = *p_object_record;
	uint32_t no_object_found = *p_no_object_found;
	uint8_t entry_type = 0, slot_active = 0;
	uint16_t slots_remaining = 0;

	count = (count & ~0xFFFFu) | mem_read16(object_record + 0x22u);
	count = count & ~0xFFF6u;
	fetch_x_offset_0_7 = count;
	if ((uint16_t)count == 1u)
	{
		entry_type = mem_read8(object_record + 0x20u);
		no_object_found = (uint8_t)(entry_type - 1u) == 0u;
		if (entry_type == 1u)
		{
			no_object_found = 0u;
			object_record += 0x80u;
		}
	}
	else
	{
		count = 5u;
		fetch_x_offset_0_7 = 5u;
		fetch_x_offset_16_31 = 5u;
		for (;;)
		{
			slot_active = mem_read8(object_record + 0x74u);
			no_object_found = slot_active == 0u;
			if (slot_active != 0u)
				break;
			slots_remaining = count - 1u;
			count = slots_remaining;
			fetch_x_offset_0_7 = count;
			object_record += 0x80u;
			if (slots_remaining == 0xFFFFu)
			{
				no_object_found = 1u;
				fetch_x_offset_0_7 = 0u;
				break;
			}
		}
	}
	*p_count = count;
	*p_object_record = object_record;
	*p_no_object_found = no_object_found;
}

/* Same selection as find_next_object_in_memory but through the OBJECT accessors: when the status masks
   to 1 it steps to the next record if kind is 1, otherwise it scans up to six records for a non-zero
   action_time_byte and falls back to the original object when none is found. */
void find_next_object_in_io(uint32_t object, uint32_t *p_count, uint32_t *p_object_record)
{
	uint32_t count = *p_count;
	uint32_t object_2 = 0;
	uint16_t scan_count = 0;

	object_2 = object;
	count = (count & ~0xFFFFu) | OBJECT(object)->status;
	count = count & ~0xFFF6u;
	fetch_x_offset_0_7 = count;
	if ((uint16_t)count == 1u)
	{
		if (OBJECT(object)->kind == 1u)
			object_2 += 0x80u;
	}
	else
	{
		count = 5u;
		fetch_x_offset_0_7 = 5u;
		fetch_x_offset_16_31 = 5u;
		while (OBJECT(object_2)->action_time_byte == 0u)
		{
			scan_count = count - 1u;
			count = scan_count;
			fetch_x_offset_0_7 = count;
			object_2 += 0x80u;
			if (scan_count == 0xFFFFu)
			{
				object_2 = object;
				break;
			}
		}
	}
	*p_count = count;
	*p_object_record = object_2;
}

/* Returns 1 when the object's animation_flags count (plus one when target_angle bit 2 is set) is at
   least its script_end, otherwise 0. */
uint32_t check_object_below_threshold(uint32_t object)
{
	uint32_t not_below_threshold = 0;
	uint8_t frame_byte_count = 0;

	frame_byte_count = OBJECT(object)->animation_flags;
	if ((OBJECT(object)->target_angle & 2u) != 0u)
		frame_byte_count++;
	not_below_threshold = frame_byte_count < OBJECT(object)->script_end;
	not_below_threshold = not_below_threshold == 0u;
	return not_below_threshold;
}

/* Scans the object slots from the object's frame pointer for free slots (byte at offset 2 is zero): one,
   or two in a row when start_ride_state is not 1, plus a further free slot after them when target_angle
   bit 2 is set; sets carry when the slots are taken or the search runs out. */
void check_sprite_row_collisions(uint32_t object, uint32_t *p_scan_pointer, uint32_t *p_row_pointer, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint16_t count = 0;
	uint8_t scan_count = 0, scan_count_minus_one = 0;
	uint16_t row_count = 0, row_count_minus_one = 0;

	*p_row_pointer = OBJECT(object)->frame;
	count = 7u;
	if (OBJECT(object)->start_ride_state != 1u)
		count = 6u;
	for (;;)
	{
		if (mem_read8(*p_row_pointer + 2u) != 0u)
		{
			*p_row_pointer += 0x80u;
			row_count = count - 1u;
			count = row_count;
			if (row_count != 0xFFFFu)
				continue;
			carry = 1u;
			break;
		}
		if (OBJECT(object)->start_ride_state != 1u)
		{
			*p_row_pointer += 0x80u;
			if (mem_read8(*p_row_pointer + 2u) != 0u)
			{
				carry = 1u;
				break;
			}
		}
		if ((OBJECT(object)->target_angle & 2u) == 0u)
		{
			carry = 0u;
			break;
		}
		*p_scan_pointer = *p_row_pointer + 0x80u;
		scan_count = count - 1u;
		count = (uint16_t)((count & ~0xFFu) | scan_count);
		if ((int8_t)scan_count < 0)
		{
			carry = 1u;
			*p_carry = carry;
			return;
		}
		if (OBJECT(object)->start_ride_state != 1u)
		{
			scan_count_minus_one = count - 1u;
			count = (uint16_t)((count & ~0xFFu) | scan_count_minus_one);
			if ((int8_t)scan_count_minus_one < 0)
			{
				carry = 1u;
				*p_carry = carry;
				return;
			}
		}
		for (;;)
		{
			if (mem_read8(*p_scan_pointer + 2u) == 0u)
			{
				if (OBJECT(object)->start_ride_state == 1u)
				{
					carry = 0u;
					break;
				}
				*p_scan_pointer += 0x80u;
				if (mem_read8(*p_scan_pointer + 2u) == 0u)
				{
					carry = 0u;
					break;
				}
				carry = 1u;
				break;
			}
			*p_scan_pointer += 0x80u;
			row_count_minus_one = count - 1u;
			count = row_count_minus_one;
			if (row_count_minus_one == 0xFFFFu)
			{
				carry = 1u;
				break;
			}
		}
		break;
	}
	*p_carry = carry;
}

/* Unused: when the object's target_angle bit 0 is set and its byte at offset 0xFD is zero, walks the
   object slots from the pointer at offset 0x1C counting free ones (byte at offset 2 is zero), and
   returns nothing. */
void boss_part_scan_sprite_rows_for_collision(uint32_t object)
{
	uint8_t row_count = 0;
	uint16_t count = 0;
	uint32_t sprite_data_cursor = 0;
	uint8_t row_count_minus_one = 0;
	uint16_t scan_count = 0;

	if ((mem_read8(object + 0x27u) & 1u) == 0u || mem_read8(object + 0xFDu) != 0u)
		return;
	sprite_data_cursor = mem_read32(object + 0x1Cu);
	count = 7u;
	row_count = 3u;
	if ((mem_read8(object + 0x27u) & 2u) != 0u)
		row_count += 3u;
	do
	{
		if (mem_read8(sprite_data_cursor + 2u) == 0u)
		{
			sprite_data_cursor += 0x80u;
			row_count_minus_one = row_count;
			row_count = (uint8_t)(row_count_minus_one - 1u);
			if (row_count_minus_one == 1u)
				return;
		}
		scan_count = count - 1u;
		count = scan_count;
	} while (scan_count != 0xFFFFu);
}

/* While the object's state is 0 and its y_speed is negative, fetches the scroll layer line and, when the
   layer value is 3 or terrain_flags bit 0x40 is set, adds its speed to y, advances its state, clears its
   velocities, loads its sprite stream and plays a sound. */
void handle_scroll_layer_transition(uint32_t scroll_object, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_line, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table)
{
	uint32_t scroll_flags = *p_scroll_flags;
	uint32_t tile_position = *p_tile_position;
	uint16_t y_offset_delta = 0;
	uint32_t sprite_data_source = 0;

	if (OBJECT(scroll_object)->state == 0u && OBJECT(scroll_object)->y_speed < 0)
	{
		fetch_scroll_layer_line(scroll_object, &scroll_flags, p_map_base, p_tile_index, p_tile_line, &tile_position, p_tile_data_table, p_tile_pattern_table);
		scroll_flags = scroll_flags & ~0xF8u;
		if ((uint8_t)scroll_flags == 3u || (OBJECT(scroll_object)->terrain_flags & 0x40u) != 0u)
		{
			y_offset_delta = OBJECT(scroll_object)->speed;
			probe_x_8_15 = y_offset_delta;
			OBJECT(scroll_object)->y += y_offset_delta;
			OBJECT(scroll_object)->state++;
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

/* Clears the boss's x_acceleration once its x_speed is non-negative, and while its state is 0 and y
   reaches start_health, snaps y to start_health, advances the state, zeroes y_speed and loads the next
   sprite stream. */
void advance_boss_sprite_phase(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_sprite_flags)
{
	uint32_t sprite_index = *p_sprite_index;
	uint16_t start_health = 0;
	uint32_t sprite_data_source = 0;

	if (OBJECT(boss)->x_speed >= 0)
		OBJECT(boss)->x_acceleration = 0;
	if (OBJECT(boss)->state != 0u)
		return;
	start_health = OBJECT(boss)->start_health;
	probe_x_8_15 = start_health;
	if (start_health < OBJECT(boss)->y)
		return;
	OBJECT(boss)->y = start_health;
	OBJECT(boss)->state++;
	OBJECT(boss)->y_speed = 0;
	sprite_data_source = sprite_stream_0677a8_ADDRESS;
	load_boss_sprite_data(boss, sprite_data_source, &sprite_index, p_sprite_flags);
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
}

/* Per-tick update of a wave object: runs the scroll layer transition, loads the next sprite frame,
   copies its base offsets and updates its screen position; sets carry (remove) when its flags are 0 or
   its script reaches the end marker. */
void update_wave_object_state(uint32_t wave_object, uint32_t *p_screen_x, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_line, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	if (OBJECT(wave_object)->flags == 0u)
		carry = 1u;
	else
	{
		handle_scroll_layer_transition(wave_object, p_scroll_flags, p_map_base, p_tile_index, p_tile_line, p_tile_position, p_tile_data_table, p_tile_pattern_table);
		load_next_boss_sprite_frame(wave_object, p_scroll_flags, p_map_base);
		if (OBJECT(wave_object)->script_end == 0xFFu)
			carry = 1u;
		else
		{
			OBJECT(wave_object)->sprite_offset_x = OBJECT(wave_object)->base_offset_x;
			OBJECT(wave_object)->sprite_offset_y = OBJECT(wave_object)->base_offset_y;
			update_boss_projectile_screen_pos(wave_object, p_screen_x, p_tile_index, p_tile_line, p_tile_position, &carry);
		}
	}
	*p_carry = carry;
}

/* Advances the boss sprite phase and loads the next frame, copies the sprite position, and updates the
   projectile's screen position, flagging removal when the sprite data is exhausted. */
void update_boss_sprite_projectile(uint32_t projectile, uint32_t *p_scroll_x, uint32_t *p_wave_state, uint32_t *p_sprite_flags, uint32_t *p_base_y, uint32_t *p_base_x, uint32_t *p_final_y, uint32_t *p_projectile_gone)
{
	uint32_t wave_state = *p_wave_state;
	uint32_t base_y = *p_base_y;
	uint32_t base_x = *p_base_x;
	uint32_t projectile_gone = *p_projectile_gone;

	if (OBJECT(projectile)->flags == 0u)
		projectile_gone = 1u;
	else
	{
		advance_boss_sprite_phase(projectile, &wave_state, p_sprite_flags);
		load_next_boss_sprite_frame(projectile, &wave_state, p_sprite_flags);
		if (OBJECT(projectile)->script_end == 0xFFu)
			projectile_gone = 1u;
		else
		{
			OBJECT(projectile)->sprite_offset_x = OBJECT(projectile)->base_offset_x;
			OBJECT(projectile)->sprite_offset_y = OBJECT(projectile)->base_offset_y;
			update_boss_projectile_screen_pos(projectile, p_scroll_x, &base_y, &base_x, p_final_y, &projectile_gone);
		}
	}
	*p_wave_state = (*p_wave_state & 0xFFFF0000u) | (wave_state & 0xFFFFu);
	*p_base_y = (*p_base_y & 0xFFFF0000u) | (base_y & 0xFFFFu);
	*p_base_x = (*p_base_x & 0xFFFF0000u) | (base_x & 0xFFFFu);
	*p_projectile_gone = projectile_gone;
}

/* Counts down the projectile's fuse and, when it is still active, computes the sprite position, copies
   it, and updates the screen position, flagging removal when the fuse expires. */
void update_timed_boss_projectile(uint32_t projectile, uint32_t *p_scroll_x, uint32_t *p_base_y, uint32_t *p_base_x, uint32_t *p_final_y, uint32_t *p_sprite_position, uint32_t *p_carry)
{
	uint32_t base_y = *p_base_y;
	uint32_t base_x = *p_base_x;
	uint32_t carry = *p_carry;
	uint32_t dest = 0, source = 0;
	uint16_t scroll_offset = 0;

	if (OBJECT(projectile)->flags == 0u)
		carry = 1u;
	else
	{
		scroll_offset = OBJECT(projectile)->scroll_offset;
		OBJECT(projectile)->scroll_offset = scroll_offset - 1u;
		if (scroll_offset == 1u)
			carry = 1u;
		else
		{
			source = OBJECT(projectile)->source;
			script_arguments = projectile;
			dest = script_arguments;
			*p_sprite_position = compute_sprite_position(source, dest);
			OBJECT(projectile)->sprite_offset_x = OBJECT(projectile)->base_offset_x;
			OBJECT(projectile)->sprite_offset_y = OBJECT(projectile)->base_offset_y;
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

	if (OBJECT(projectile)->flags == 0u)
		carry = 1u;
	else
	{
		load_next_boss_sprite_frame(projectile, &wave_state, p_sprite_flags);
		if (OBJECT(projectile)->script_end == 0xFFu)
			carry = 1u;
		else
		{
			OBJECT(projectile)->sprite_offset_x = OBJECT(projectile)->base_offset_x;
			OBJECT(projectile)->sprite_offset_y = OBJECT(projectile)->base_offset_y;
			update_boss_projectile_screen_pos(projectile, p_scroll_x, &base_y, &base_x, p_final_y, &carry);
		}
	}
	*p_wave_state = (*p_wave_state & 0xFFFF0000u) | (wave_state & 0xFFFFu);
	*p_base_y = (*p_base_y & 0xFFFF0000u) | (base_y & 0xFFFFu);
	*p_base_x = (*p_base_x & 0xFFFF0000u) | (base_x & 0xFFFFu);
	*p_carry = carry;
}

/* Updates an attached part: spawns boss projectiles when its source object's frame changes, loads the
   next sprite frame, places the part at the source object's position minus its stored offsets and
   updates its screen position; reports it inactive when its flags are 0. */
void update_boss_projectile_position(uint32_t boss, uint32_t *p_projectile_count, uint32_t *p_tile_value, uint32_t *p_sprite_flags, uint32_t *p_base_y, uint32_t *p_base_x, uint32_t *p_final_y, uint32_t *p_projectile, uint32_t *p_boss_inactive)
{
	uint32_t base_y = *p_base_y;
	uint32_t base_x = *p_base_x;
	uint32_t final_y = *p_final_y;
	uint32_t boss_inactive = *p_boss_inactive;
	uint32_t source = 0;

	if (OBJECT(boss)->flags == 0u)
		boss_inactive = 1u;
	else
	{
		spawn_boss_projectile_on_frame_change(boss, p_tile_value, p_sprite_flags, &base_x, &final_y, p_projectile);
		load_next_boss_sprite_frame(boss, p_tile_value, p_sprite_flags);
		source = OBJECT(boss)->source;
		OBJECT(boss)->x = mem_read16(source + 0x50u) - (uint16_t)(OBJECT(boss)->link >> 16u);
		OBJECT(boss)->y = mem_read16(source + 0x54u) - (uint16_t)OBJECT(boss)->link;
		OBJECT(boss)->sprite_offset_x = OBJECT(boss)->base_offset_x;
		OBJECT(boss)->sprite_offset_y = OBJECT(boss)->base_offset_y;
		update_single_projectile_position(boss, p_projectile_count, &base_y, &base_x, &final_y);
		boss_inactive = 0u;
	}
	*p_base_y = (*p_base_y & 0xFFFF0000u) | (base_y & 0xFFFFu);
	*p_base_x = (*p_base_x & 0xFFFF0000u) | (base_x & 0xFFFFu);
	*p_final_y = (*p_final_y & 0xFFFF0000u) | (final_y & 0xFFFFu);
	*p_boss_inactive = boss_inactive;
}

/* Checks whether the boss's frame has changed and, if so, spawns a projectile of type A or B depending
   on the boss state. */
void spawn_boss_projectile_on_frame_change(uint32_t boss, uint32_t *p_tile_value, uint32_t *p_sprite_flags, uint32_t *p_screen_y, uint32_t *p_offset, uint32_t *p_projectile)
{
	uint32_t screen_y = *p_screen_y;
	uint32_t offset = *p_offset;
	uint8_t frame_low_nibble = 0;
	uint32_t ignored = 0, object = 0, source = 0, source_2 = 0;

	source = OBJECT(boss)->source;
	frame_low_nibble = mem_read8(source + 0x37u) & 0xFu;
	probe_y_0_15 = (probe_y_0_15 & ~0xFFu) | frame_low_nibble;
	if (frame_low_nibble != (mem_read16(source + 0xEAu) & 0xFu))
	{
		object = boss;
		source_2 = OBJECT(boss)->source;
		if (OBJECT(object)->part_animation == 6u)
			spawn_boss_projectile_type_a(source_2, p_tile_value, p_sprite_flags, &ignored, &screen_y, &offset, p_projectile);
		else
			spawn_boss_projectile_type_b(source_2, p_tile_value, p_sprite_flags, &ignored, &screen_y, &offset, p_projectile);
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

	if (OBJECT(boss)->flags == 0u)
		carry = 1u;
	else
	{
		update_boss_spawn_state(boss, &sprite_index, p_sprite_flags, p_scale_value);
		load_next_boss_sprite_frame(boss, &sprite_index, p_sprite_flags);
		OBJECT(boss)->sprite_offset_x = OBJECT(boss)->base_offset_x;
		OBJECT(boss)->sprite_offset_y = OBJECT(boss)->base_offset_y;
		update_boss_projectile_screen_pos(boss, p_screen_x, &base_y, &base_x, p_final_y, &carry);
	}
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
	*p_base_y = (*p_base_y & 0xFFFF0000u) | (base_y & 0xFFFFu);
	*p_base_x = (*p_base_x & 0xFFFF0000u) | (base_x & 0xFFFFu);
	*p_carry = carry;
}

/* Runs the boss spawn sequence by counter: at 1 loads its sprite stream, sets scale 8 and a delay of
   0x20; at 2 grows the scale and moves y until the delay ends, then sets a delay of 0x10 and counter 3;
   at 3 counts the delay down and then clears its part_animation, flags and contact_mask. */
void update_boss_spawn_state(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_scale_value)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t sprite_data_source = 0;
	uint8_t delay_byte = 0, delay_byte_2 = 0;
	uint32_t boss_vertical_offset = 0;

	if (OBJECT(boss)->counter != 0u)
	{
		if (OBJECT(boss)->counter == 1u)
		{
			sprite_data_source = sprite_stream_0678ec_ADDRESS;
			load_boss_sprite_data(boss, sprite_data_source, &sprite_index, p_sprite_flags);
			OBJECT(boss)->scale = 8u;
			*p_scale_value = scale_object_size(boss);
			OBJECT(boss)->delay_byte = 0x20u;
			OBJECT(boss)->draw_order = 0x40u;
			OBJECT(boss)->counter++;
		}
		else if (OBJECT(boss)->counter == 3u)
		{
			delay_byte = OBJECT(boss)->delay_byte;
			OBJECT(boss)->delay_byte = delay_byte - 1u;
			if (delay_byte == 1u)
			{
				OBJECT(boss)->part_animation = 0u;
				OBJECT(boss)->flags = 0u;
				OBJECT(boss)->contact_mask = 0u;
			}
		}
		else
		{
			boss_vertical_offset = OBJECT(boss)->y_fixed + half_fraction_value_ADDRESS;
			OBJECT(boss)->y_fraction = boss_vertical_offset;
			OBJECT(boss)->y = boss_vertical_offset >> 16;
			OBJECT(boss)->scale++;
			*p_scale_value = scale_object_size(boss);
			delay_byte_2 = OBJECT(boss)->delay_byte;
			OBJECT(boss)->delay_byte = delay_byte_2 - 1u;
			if (delay_byte_2 == 1u)
			{
				OBJECT(boss)->delay_byte = 0x10u;
				OBJECT(boss)->counter++;
			}
		}
	}
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
}

/* Loads the next boss sprite frame and, until its script ends, sets the sprite offsets to the base
   offsets times 0x40 divided by the sprite zoom, then updates its screen position; flags removal when
   its flags are 0 or the script ends. */
void update_scaled_boss_projectile(uint32_t boss, uint32_t *p_screen_x, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_base_y, uint32_t *p_base_x, uint32_t *p_final_y, uint32_t *p_done)
{
	uint32_t screen_x = *p_screen_x;
	uint32_t sprite_index = *p_sprite_index;
	uint32_t base_y = *p_base_y;
	uint32_t base_x = *p_base_x;
	uint32_t done = *p_done;
	uint16_t sprite_zoom_x = 0, sprite_zoom_y = 0;
	uint32_t sprite_offset_x = 0;

	if (OBJECT(boss)->flags == 0u)
		done = 1u;
	else
	{
		load_next_boss_sprite_frame(boss, &sprite_index, p_sprite_flags);
		if (OBJECT(boss)->script_end == 0xFFu)
			done = 1u;
		else
		{
			sprite_offset_x = (int16_t)OBJECT(boss)->base_offset_x * 0x40u;
			sprite_zoom_x = OBJECT(boss)->sprite_zoom_x;
			sprite_offset_x = sprite_zoom_x == 0u ? sprite_offset_x : m68k_divs(sprite_offset_x, sprite_zoom_x);
			if (sprite_zoom_x == 0u)
				halt_forever();
			OBJECT(boss)->sprite_offset_x = sprite_offset_x;
			screen_x = (int16_t)OBJECT(boss)->base_offset_y * 0x40u;
			sprite_zoom_y = OBJECT(boss)->sprite_zoom_y;
			screen_x = sprite_zoom_y == 0u ? screen_x : m68k_divs(screen_x, sprite_zoom_y);
			if (sprite_zoom_y == 0u)
				halt_forever();
			OBJECT(boss)->sprite_offset_y = screen_x;
			probe_y_0_15 = (probe_y_0_15 & ~0xFFu) | (sprite_zoom_y & 0xFFu);
			update_boss_projectile_screen_pos(boss, &screen_x, &base_y, &base_x, p_final_y, &done);
		}
	}
	*p_screen_x = screen_x;
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
	*p_base_y = (*p_base_y & 0xFFFF0000u) | (base_y & 0xFFFFu);
	*p_base_x = (*p_base_x & 0xFFFF0000u) | (base_x & 0xFFFFu);
	*p_done = done;
}

/* Applies the group speed offset and entity scroll position to the object, then flags it off screen when
   its x is outside the visible width or its y outside the visible height (parts with part_animation 5
   are never culled); otherwise refreshes the single projectile position. */
void update_boss_projectile_screen_pos(uint32_t projectile, uint32_t *p_x_position, uint32_t *p_base_y, uint32_t *p_base_x, uint32_t *p_final_y, uint32_t *p_off_screen)
{
	uint32_t x_position = *p_x_position;
	uint32_t base_y = *p_base_y;
	uint32_t base_x = *p_base_x;
	uint32_t off_screen = *p_off_screen;
	uint32_t final_y = 0;

	apply_scroll_movement_to_object(final_y, projectile);
	*p_final_y = update_entity_scroll_position(projectile);
	if (OBJECT(projectile)->part_animation == 5u)
	{
		update_single_projectile_position(projectile, &x_position, &base_y, &base_x, p_final_y);
		off_screen = 0u;
	}
	else
	{
		x_position = (x_position & ~0xFFFFu) | OBJECT(projectile)->x;
		x_position = (x_position & ~0xFFFFu) | (uint16_t)(x_position - 0x60u);
		if ((uint16_t)x_position >= 0x130u)
		{
			off_screen = 1u;
			probe_x_8_15 = x_position;
		}
		else
		{
			x_position = (x_position & ~0xFFFFu) | OBJECT(projectile)->y;
			x_position = (x_position & ~0xFFFFu) | (uint16_t)(x_position - 0x10u);
			if ((uint16_t)x_position >= 0xE0u)
			{
				off_screen = 1u;
				probe_x_8_15 = x_position;
			}
			else
			{
				update_single_projectile_position(projectile, &x_position, &base_y, &base_x, p_final_y);
				off_screen = 0u;
			}
		}
	}
	*p_x_position = x_position;
	*p_base_y = (*p_base_y & 0xFFFF0000u) | (base_y & 0xFFFFu);
	*p_base_x = (*p_base_x & 0xFFFF0000u) | (base_x & 0xFFFFu);
	*p_off_screen = off_screen;
}

/* Takes a free slot in the group, loads the horse sprite stream, places it near the group's position
   with an upward and leftward initial speed and a ground height in start_health, and reports when no
   slot is free. */
void spawn_boss_horse(uint32_t group, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_spawned_object, uint32_t *p_no_free_slot)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t no_free_slot = *p_no_free_slot;
	uint16_t start_health = 0, x = 0, y = 0;
	uint32_t boss_object = 0, ignored = 0, object = 0, object_2 = 0, sprite_data_source = 0;
	uint32_t stack = 0;

	find_free_boss_part_slot(group, &ignored, &object, &no_free_slot);
	if (no_free_slot == 0u)
	{
		clear_object_block(object);
		stack = group;
		sprite_data_source = boss_horse_stream_ADDRESS;
		boss_object = object;
		load_boss_sprite_data(boss_object, sprite_data_source, &sprite_index, p_sprite_flags);
		object_2 = stack;
		x = OBJECT(object_2)->x;
		y = OBJECT(object_2)->y;
		start_health = (uint16_t)(y - 0x1Cu);
		OBJECT(object)->start_health = start_health;
		OBJECT(object)->x = x - 8u;
		OBJECT(object)->y = y + 0xEu;
		OBJECT(object)->flags = 0x91u;
		OBJECT(object)->sprite_zoom_y = 0x40u;
		OBJECT(object)->sprite_zoom_x = 0x40u;
		OBJECT(object)->part_animation = 7u;
		OBJECT(object)->parts = 1u;
		OBJECT(object)->draw_order = 8u;
		OBJECT(object)->x_speed = -0x100;
		OBJECT(object)->x_acceleration = 0x10;
		OBJECT(object)->y_speed = -0x600;
		no_free_slot = 0u;
		second_probe_x_0_15 = start_health & 0xFFu;
	}
	else
		no_free_slot = 1u;
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
	*p_spawned_object = object;
	*p_no_free_slot = no_free_slot;
}

/* Spawns a boss rider sprite from its stream, positions it relative to the group object, and sets its
   animation and size. */
void spawn_boss_rider(uint32_t group, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_spawned_object)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t no_free_slot = 0;
	uint16_t y = 0;
	uint32_t boss_object = 0, ignored = 0, object = 0, object_2 = 0, sprite_data_source = 0;
	uint32_t stack = 0;

	find_free_boss_part_slot(group, &ignored, &object, &no_free_slot);
	if (no_free_slot == 0u)
	{
		clear_object_block(object);
		stack = group;
		sprite_data_source = sprite_stream_0678ce_ADDRESS;
		boss_object = object;
		load_boss_sprite_data(boss_object, sprite_data_source, &sprite_index, p_sprite_flags);
		object_2 = stack;
		y = OBJECT(object_2)->y;
		OBJECT(object)->x = OBJECT(object_2)->x;
		OBJECT(object)->y = y - 0x16u;
		OBJECT(object)->flags = 0x91u;
		OBJECT(object)->sprite_zoom_y = 0x40u;
		OBJECT(object)->sprite_zoom_x = 0x40u;
		OBJECT(object)->part_animation = 9u;
		OBJECT(object)->parts = 1u;
		OBJECT(object)->draw_order = OBJECT(object_2)->draw_order;
	}
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
	*p_spawned_object = object;
}

/* Spawns a second boss rider sprite variant from its stream, positions it relative to the group object,
   and sets its animation and size. */
void spawn_boss_rider_variant(uint32_t group, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_spawned_object)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t no_free_slot = 0;
	uint16_t y = 0;
	uint32_t boss_object = 0, ignored = 0, object = 0, object_2 = 0, sprite_data_source = 0;
	uint32_t stack = 0;

	find_free_boss_part_slot(group, &ignored, &object, &no_free_slot);
	if (no_free_slot == 0u)
	{
		clear_object_block(object);
		stack = group;
		sprite_data_source = sprite_stream_0678d8_ADDRESS;
		boss_object = object;
		load_boss_sprite_data(boss_object, sprite_data_source, &sprite_index, p_sprite_flags);
		object_2 = stack;
		y = OBJECT(object_2)->y;
		OBJECT(object)->x = OBJECT(object_2)->x;
		OBJECT(object)->y = y - 0x16u;
		OBJECT(object)->flags = 0x91u;
		OBJECT(object)->sprite_zoom_y = 0x40u;
		OBJECT(object)->sprite_zoom_x = 0x40u;
		OBJECT(object)->part_animation = 9u;
		OBJECT(object)->parts = 1u;
		OBJECT(object)->draw_order = OBJECT(object_2)->draw_order;
	}
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
	*p_spawned_object = object;
}

/* Spawns a third boss rider sprite variant from its stream, positions it relative to the group object,
   and sets its animation and size. */
void spawn_boss_rider_third(uint32_t group, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_spawned_object)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t no_free_slot = 0;
	uint16_t y = 0;
	uint32_t boss_object = 0, ignored = 0, object = 0, object_2 = 0, sprite_data_source = 0;
	uint32_t stack = 0;

	find_free_boss_part_slot(group, &ignored, &object, &no_free_slot);
	if (no_free_slot == 0u)
	{
		clear_object_block(object);
		stack = group;
		sprite_data_source = sprite_stream_0678e2_ADDRESS;
		boss_object = object;
		load_boss_sprite_data(boss_object, sprite_data_source, &sprite_index, p_sprite_flags);
		object_2 = stack;
		y = OBJECT(object_2)->y;
		OBJECT(object)->x = OBJECT(object_2)->x;
		OBJECT(object)->y = y - 0x16u;
		OBJECT(object)->flags = 0x91u;
		OBJECT(object)->sprite_zoom_y = 0x40u;
		OBJECT(object)->sprite_zoom_x = 0x40u;
		OBJECT(object)->part_animation = 0xAu;
		OBJECT(object)->parts = 1u;
		OBJECT(object)->draw_order = OBJECT(object_2)->draw_order;
	}
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
	*p_spawned_object = object;
}

/* Looks at the part in the group's slot at offset 0x280: an active part with part_animation 9 is cleared
   (part_animation, flags and contact_mask zeroed), an active part with part_animation 10 gets its
   counter set to 1. */
void clear_or_flag_group_slot(uint32_t group)
{
	uint16_t count = 0;
	uint32_t object = 0;
	uint16_t slot_count_remaining = 0;

	count = 2u;
	for (;;)
	{
		object = group + 0x280u;
		if (OBJECT(object)->part_animation == 9u)
		{
			if (OBJECT(object)->flags == 0u)
				return;
			OBJECT(object)->part_animation = 0u;
			OBJECT(object)->flags = 0u;
			OBJECT(object)->contact_mask = 0u;
			return;
		}
		if (OBJECT(object)->part_animation == 0xAu)
			break;
		slot_count_remaining = count - 1u;
		count = slot_count_remaining;
		if (slot_count_remaining == 0xFFFFu)
			return;
	}
	if (OBJECT(object)->flags == 0u)
		return;
	OBJECT(object)->counter = 1u;
}

/* Checks a group slot's state byte; if state 5, clears the slot and exits, otherwise carries the sub-5
   comparison result. */
void check_group_slot_state(uint32_t group, uint32_t *p_count, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t count = 0, object = 0;
	uint8_t part_animation = 0;
	uint16_t slot_count_remaining = 0;

	count = 2u;
	for (;;)
	{
		object = group + 0x280u;
		part_animation = OBJECT(object)->part_animation;
		carry = part_animation < 5u;
		if (part_animation == 5u)
		{
			carry = 0u;
			if (OBJECT(object)->flags != 0u)
			{
				OBJECT(object)->part_animation = 0u;
				carry = 0u;
				OBJECT(object)->flags = 0u;
				OBJECT(object)->contact_mask = 0u;
			}
			probe_x_8_15 = count;
			break;
		}
		slot_count_remaining = count - 1u;
		count = slot_count_remaining;
		if (slot_count_remaining == 0xFFFFu)
		{
			probe_x_8_15 = count;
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
	uint32_t a6 = 0, free_slot = 0;

	if ((OBJECT(boss_object)->move_flags & 8u) != 0u)
	{
		find_free_block_in_run(boss_object, p_slot_count, &a6, &carry);
		if (carry == 0u)
			spawn_boss_variant_sprite(boss_object, a6, &sprite_index, p_sprite_flags);
	}
	else
	{
		find_free_boss_part_slot(boss_object, p_slot_count, &free_slot, &carry);
		if (carry == 0u)
			spawn_boss_variant_sprite(boss_object, free_slot, &sprite_index, p_sprite_flags);
	}
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
}

/* Spawns a boss variant sprite selected by two 2-bit fields from the source, computes its position, and
   sets its animation and size. */
void spawn_boss_variant_sprite(uint32_t source_object, uint32_t target_object, uint32_t *p_sprite_index, uint32_t *p_sprite_flags)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t boss_object = 0, dest = 0, source = 0, source_2 = 0, sprite_data_source = 0;
	uint32_t stack = 0;

	clear_object_block(target_object);
	stack = source_object;
	sprite_data_source = sprite_stream_table_0673a4[((uint8_t)OBJECT(source_object + 0x80u)->y_acceleration & 3u) * 4u + (OBJECT(source_object)->kind & 3u)];
	boss_object = target_object;
	load_boss_sprite_data(boss_object, sprite_data_source, &sprite_index, p_sprite_flags);
	source_2 = stack;
	source = source_2;
	script_arguments = target_object;
	dest = script_arguments;
	compute_sprite_position(source, dest);
	OBJECT(target_object)->flags = 0x91u;
	OBJECT(target_object)->scale = 0x20u;
	OBJECT(target_object)->sprite_zoom_y = 0x40u;
	OBJECT(target_object)->sprite_zoom_x = 0x40u;
	OBJECT(target_object)->part_animation = 5u;
	OBJECT(target_object)->parts = 1u;
	OBJECT(target_object)->draw_order = 0x40u;
	OBJECT(target_object)->scroll_offset = 0x78u;
	OBJECT(target_object)->source = source_2;
	OBJECT(target_object)->contact_mask &= 0x7Fu;
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
}
