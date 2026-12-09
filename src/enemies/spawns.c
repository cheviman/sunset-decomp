/**
 *    Name:        enemies/spawns.c
 *    Description: where and when the outlaws come in
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    09-12-2026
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
	uint32_t count = 0, object_2 = 0, sub_object_index = 0;
	uint16_t stack = 0;
	uint16_t next_sub_object_index = 0;
	uint32_t jump_target = 0;

	count = OBJECT(object)->parts;
	count = (uint16_t)(count - 1u);
	object_2 = object;
	do
	{
		stack = count;
		if (OBJECT(object_2)->table != 0u)
		{
			*p_frame_table = OBJECT(object_2)->table;
			jump_target = DATA32(*p_frame_table - 4u);
			switch (jump_target)
			{
			case update_wave_object_ADDRESS:
				update_wave_object(object, object_2, &frame_countdown, p_spawn_direction, p_spawn_speed_x, p_spawn_speed_y, p_frame_table);
				break;
			case run_wave_spawner_state_ADDRESS:
				run_wave_spawner_state(object, object_2, &frame_countdown, p_spawn_direction, p_spawn_speed_x, p_spawn_speed_y, p_frame_table);
				break;
			}
		}
		sub_object_index = stack;
		next_sub_object_index = sub_object_index - 1u;
		count = next_sub_object_index;
		object_2 += 0x80u;
	} while (next_sub_object_index != 0xFFFFu);
	probe_x_8_15 = count;
	*p_count = count;
	*p_frame_countdown = (*p_frame_countdown & 0xFFFF0000u) | (frame_countdown & 0xFFFFu);
}

/* Updates a wave spawner object when the player is active, loading frame data or running the wave
   spawner depending on the spawner's type. */
void update_wave_object(uint32_t player, uint32_t spawner, uint32_t *p_frame_countdown, uint32_t *p_spawn_direction, uint32_t *p_spawn_speed_x, uint32_t *p_spawn_speed_y, uint32_t *p_frame_table)
{
	uint32_t frame_countdown = *p_frame_countdown;

	if ((int8_t)OBJECT(player)->state >= 0)
	{
		switch ((uint32_t)(int8_t)(uint8_t)(OBJECT(spawner)->terrain_flags >> 8u))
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
	uint16_t difficulty_offset = 0;

	difficulty_offset = (uint16_t)((uint32_t)(int8_t)difficulty_rank << 1);
	OBJECT(object)->terrain_flags = (OBJECT(object)->terrain_flags & 0xFF00u) | (mem_read8(mem_read32(frame_table) + (int16_t)difficulty_offset) & 0xFFu);
	OBJECT(object)->colour_priority = mem_read8(mem_read32(frame_table + 4u) + (int16_t)((int16_t)difficulty_offset >> 1));
	OBJECT(object)->terrain_flags = (OBJECT(object)->terrain_flags & 0xFFu) | (((uint8_t)(OBJECT(object)->terrain_flags >> 8u) + 1u & 0xFFu) << 8u);
}

/* Decrements the wave spawner's frame countdown and, when it reaches one, reads the wave data to spawn
   or defer sprites and advances the frame data accordingly. */
void update_wave_spawner(uint32_t player, uint32_t spawner, uint32_t *p_frame_countdown, uint32_t *p_spawn_direction, uint32_t *p_spawn_speed_x, uint32_t *p_spawn_speed_y, uint32_t *p_spawn_data)
{
	uint16_t frame_countdown = (uint16_t)*p_frame_countdown;
	uint32_t spawn_speed_y = *p_spawn_speed_y;
	uint32_t spawn_data = *p_spawn_data;
	uint8_t aim_angle = 0;
	uint16_t difficulty_offset = 0, spawn_x_offset = 0;
	uint32_t spawn_result = 0, sprite_table = 0, wave_sprite_table = 0;
	uint8_t frame_counter = 0;

	if ((OBJECT(spawner)->script_flags & 0x10u) != 0u && (uint8_t)OBJECT(spawner)->terrain_flags != 0xFFu)
	{
		frame_counter = (uint8_t)OBJECT(spawner)->terrain_flags;
		OBJECT(spawner)->terrain_flags = (OBJECT(spawner)->terrain_flags & 0xFF00u) | (frame_counter - 1u & 0xFFu);
		if (frame_counter == 1u)
		{
			difficulty_offset = (uint16_t)((uint32_t)(int8_t)difficulty_rank << 1);
			probe_y_0_15 = mem_read16(mem_read32(spawn_data + 8u) + (int16_t)difficulty_offset);
			spawn_speed_y = (spawn_speed_y & ~0xFFFFu) | mem_read16(mem_read32(spawn_data + 0xCu) + (int16_t)difficulty_offset);
			fetch_x_offset_0_7 = spawn_speed_y;
			if ((uint16_t)OBJECT(spawner)->base_offset_y < (uint16_t)spawn_speed_y)
				decrement_sprite_timer(spawner);
			else
			{
				wave_sprite_table = mem_read32(spawn_data + 0x10u);
				fetch_x_offset_16_31 = 0u;
				spawn_speed_y = OBJECT(spawner)->aim_angle;
				if (OBJECT(player)->mirrored != 0u)
					spawn_speed_y = (uint8_t)(0u - spawn_speed_y);
				spawn_speed_y = (uint8_t)(spawn_speed_y + 8u);
				spawn_speed_y = spawn_speed_y >> 4;
				spawn_speed_y = (uint16_t)(spawn_speed_y << 1);
				fetch_x_offset_0_7 = spawn_speed_y;
				spawn_x_offset = (uint16_t)(int8_t)mem_read8(wave_sprite_table + spawn_speed_y);
				frame_countdown = (uint16_t)(int8_t)mem_read8(wave_sprite_table + 1u + spawn_speed_y);
				if (OBJECT(player)->mirrored != 0u)
					spawn_x_offset = (uint16_t)(0u - spawn_x_offset);
				second_probe_x_0_15 = (uint16_t)(spawn_x_offset + OBJECT(player)->x);
				frame_countdown += OBJECT(player)->y;
				probe_tile_number_8_15 = frame_countdown;
				aim_angle = OBJECT(spawner)->aim_angle;
				sprite_table = mem_read32(spawn_data + 0x14u);
				spawn_or_defer_wave(aim_angle, (uint8_t)frame_countdown, spawner, sprite_table, p_spawn_direction, p_spawn_speed_x, &spawn_speed_y, &spawn_result, &spawn_data);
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
	uint32_t table = 0;
	uint8_t frame_counter = 0;

	frame_counter = OBJECT(object)->colour_priority;
	OBJECT(object)->colour_priority = frame_counter - 1u;
	if (frame_counter != 1u)
	{
		OBJECT(object)->script_flags |= 1u;
		table = OBJECT(object)->table;
		OBJECT(object)->terrain_flags = (OBJECT(object)->terrain_flags & 0xFF00u) | (mem_read8(DATA32(table) + 1u + (int16_t)((uint32_t)(int8_t)difficulty_rank << 1)) & 0xFFu);
		return table;
	}
	OBJECT(object)->script_flags = 1u;
	OBJECT(object)->terrain_flags = (OBJECT(object)->terrain_flags & 0xFFu) | (((uint8_t)(OBJECT(object)->terrain_flags >> 8u) - 1u & 0xFFu) << 8u);
	return fallback_table;
}

/* Sets the object's byte at offset 0x37 to one. */
void set_frame_byte(uint32_t object)
{
	OBJECT(object)->terrain_flags = (OBJECT(object)->terrain_flags & 0xFF00u) | 0x1u;
}

/* Sets the object's sprite timer to 2 and decrements its count at offset 0x36. */
void decrement_sprite_timer(uint32_t object)
{
	OBJECT(object)->script_flags = 2u;
	OBJECT(object)->terrain_flags = (OBJECT(object)->terrain_flags & 0xFFu) | (((uint8_t)(OBJECT(object)->terrain_flags >> 8u) - 1u & 0xFFu) << 8u);
}

/* Sets the object's sprite timer to 2 and decrements its count at offset 0x36. */
void reset_sprite_timer(uint32_t object)
{
	OBJECT(object)->script_flags = 2u;
	OBJECT(object)->terrain_flags = (OBJECT(object)->terrain_flags & 0xFFu) | (((uint8_t)(OBJECT(object)->terrain_flags >> 8u) - 1u & 0xFFu) << 8u);
}

/* Runs the wave spawner's current state: either loads the next frame data or processes the spawner to
   emit the next batch of wave sprites. */
void run_wave_spawner_state(uint32_t spawner_object, uint32_t wave_data, uint32_t *p_y_position, uint32_t *p_sprite_direction, uint32_t *p_speed_x, uint32_t *p_y_speed, uint32_t *p_frame_table)
{
	uint32_t y_position = *p_y_position;

	switch ((uint32_t)(int8_t)(uint8_t)(OBJECT(wave_data)->terrain_flags >> 8u))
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
	uint8_t aim_angle = 0;
	uint16_t difficulty_offset = 0, spawn_x_offset = 0;
	uint32_t sprite_full = 0, table_address = 0, wave_sprite_table = 0;
	uint8_t frame_counter = 0;

	if ((OBJECT(wave_data)->script_flags & 0x10u) != 0u && (uint8_t)OBJECT(wave_data)->terrain_flags != 0xFFu)
	{
		frame_counter = (uint8_t)OBJECT(wave_data)->terrain_flags;
		OBJECT(wave_data)->terrain_flags = (OBJECT(wave_data)->terrain_flags & 0xFF00u) | (frame_counter - 1u & 0xFFu);
		if (frame_counter == 1u)
		{
			difficulty_offset = (uint16_t)((uint32_t)(int8_t)difficulty_rank << 1);
			probe_y_0_15 = mem_read16(mem_read32(data_pointer + 8u) + (int16_t)difficulty_offset);
			y_speed = (y_speed & ~0xFFFFu) | mem_read16(mem_read32(data_pointer + 0xCu) + (int16_t)difficulty_offset);
			fetch_x_offset_0_7 = y_speed;
			if ((uint16_t)OBJECT(wave_data)->base_offset_y < (uint16_t)y_speed)
				decrement_sprite_timer(wave_data);
			else
			{
				wave_sprite_table = mem_read32(data_pointer + 0x10u);
				fetch_x_offset_16_31 = 0u;
				y_speed = OBJECT(wave_data)->aim_angle;
				if (OBJECT(object)->mirrored != 0u)
					y_speed = (uint8_t)(0u - y_speed);
				y_speed = (uint8_t)(y_speed + 8u);
				y_speed = y_speed >> 4;
				y_speed = (uint16_t)(y_speed << 1);
				spawn_x_offset = (uint16_t)(int8_t)mem_read8(wave_sprite_table + y_speed);
				y_position = (uint16_t)(int8_t)mem_read8(wave_sprite_table + 1u + y_speed);
				if (OBJECT(object)->mirrored != 0u)
					spawn_x_offset = (uint16_t)(0u - spawn_x_offset);
				second_probe_x_0_15 = (uint16_t)(spawn_x_offset + OBJECT(object)->x);
				y_position += OBJECT(object)->y;
				probe_tile_number_8_15 = y_position;
				aim_angle = OBJECT(wave_data)->aim_angle;
				table_address = mem_read32(data_pointer + 0x14u);
				spawn_wave_sprites(aim_angle, y_position, wave_data, table_address, p_sprite_direction, p_speed_x, &y_speed, &sprite_full, &data_pointer);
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
	if (sprite_table_loaded != 0u)
		*p_spawn_result = 1u;
	else if (boss_defeated != 0u || boss_active != 0u)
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
	uint16_t sprites_remaining = 0;

	x_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	x_offset = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
	y_position = (uint16_t)((y_position & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u));
	*p_sprite_direction = load_sprite_table(direction, x_position, x_offset, y_position, entity, table_address);
	sprite_slot = SPRITE_RAM + 0x3880u;
	*p_data_pointer = 0x105C20u;
	count = sprite_table_count;
	do
	{
		init_sprite_from_data(*p_data_pointer, p_sprite_direction, p_speed_x, p_speed_y, &sprite_slot, &carry);
		if (carry)
		{
			*p_sprite_full = 3u;
			probe_y_0_15 = count;
			return;
		}
		*p_data_pointer += 8u;
		sprites_remaining = count - 1u;
		count = sprites_remaining;
	} while (sprites_remaining != 0xFFFFu);
	*p_sprite_full = 0u;
	probe_y_0_15 = count;
}

/* Reads a sprite table from memory and writes 8-byte sprite records into a work buffer, applying
   position offsets and masking the direction. */
uint32_t load_sprite_table(uint8_t direction, uint16_t x_position, uint16_t x_offset, uint16_t y_offset, uint32_t object, uint32_t table)
{
	uint8_t direction_mask = 0, masked_direction = 0;
	uint32_t count = 0, work_buffer_pointer = 0;
	uint8_t angle_flag = 0;
	uint16_t remaining_entries = 0;

	sprite_table_loaded |= 1u;
	count = mem_read8(table);
	count = (uint16_t)(count - 1u);
	sprite_table_count = count;
	work_buffer_pointer = 0x105C20u;
	table++;
	do
	{
		mem_write8(work_buffer_pointer, mem_read8(table));
		mem_write16(work_buffer_pointer + 6u, x_position);
		table++;
		mem_write16(work_buffer_pointer + 2u, (int8_t)mem_read8(table) + x_offset);
		table++;
		mem_write16(work_buffer_pointer + 4u, (int8_t)mem_read8(table) + y_offset);
		direction_mask = (uint8_t)direction;
		table++;
		angle_flag = mem_read8(table);
		table++;
		if (angle_flag != 0u)
			direction_mask = OBJECT(object)->angle;
		masked_direction = mem_read8(table) & direction_mask;
		table++;
		mem_write8(work_buffer_pointer + 1u, masked_direction + mem_read8(table));
		remaining_entries = count - 1u;
		count = remaining_entries;
		table++;
		work_buffer_pointer += 8u;
	} while (remaining_entries != 0xFFFFu);
	probe_tile_kind_0_15 = count;
	fetch_x_offset_0_7 = direction_mask;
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
	uint32_t slot_clear_cursor = 0, slot_clear_cursor_2 = 0, slot_clear_cursor_3 = 0, slot_clear_cursor_4 = 0, slot_clear_cursor_5 = 0, slot_clear_cursor_6 = 0, slot_clear_cursor_7 = 0, slot_clear_cursor_8 = 0, slot_clear_cursor_9 = 0, slot_clear_cursor_10 = 0, slot_clear_cursor_11 = 0, slot_clear_cursor_12 = 0, slot_clear_cursor_13 = 0, slot_clear_cursor_14 = 0, slot_clear_cursor_15 = 0, slot_clear_cursor_16 = 0, slot_clear_cursor_17 = 0, slot_clear_cursor_18 = 0, slot_clear_cursor_19 = 0, slot_clear_cursor_20 = 0, slot_clear_cursor_21 = 0, slot_clear_cursor_22 = 0, slot_clear_cursor_23 = 0, slot_clear_cursor_24 = 0, slot_clear_cursor_25 = 0, slot_clear_cursor_26 = 0, slot_clear_cursor_27 = 0, slot_clear_cursor_28 = 0, slot_clear_cursor_29 = 0, slot_clear_cursor_30 = 0, slot_clear_cursor_31 = 0, slot_clear_cursor_32 = 0;

	for (;;)
	{
		if ((OBJECT(sprite_slot)->flags & 1u) != 0u)
		{
			sprite_slot += 0x80u;
			if (sprite_slot < SPRITE_RAM + 0x3F80u)
				continue;
			carry = 1u;
			break;
		}
		slot_clear_cursor = sprite_slot + 0x80u - 4u;
		OBJECT(slot_clear_cursor - 0x7Cu)->y_acceleration = 0;
		OBJECT(slot_clear_cursor - 0x7Cu)->y_speed = 0;
		slot_clear_cursor_2 = slot_clear_cursor - 4u;
		OBJECT(slot_clear_cursor_2 - 0x78u)->x_acceleration = 0;
		OBJECT(slot_clear_cursor_2 - 0x78u)->x_speed = 0;
		slot_clear_cursor_3 = slot_clear_cursor_2 - 4u;
		OBJECT(slot_clear_cursor_3 - 0x74u)->speed = 0u;
		OBJECT(slot_clear_cursor_3 - 0x74u)->action_time = 0u;
		slot_clear_cursor_4 = slot_clear_cursor_3 - 4u;
		OBJECT(slot_clear_cursor_4 - 0x70u)->wait = 0u;
		OBJECT(slot_clear_cursor_4 - 0x70u)->step = 0u;
		OBJECT(slot_clear_cursor_4 - 0x70u)->scroll_speed = 0;
		slot_clear_cursor_5 = slot_clear_cursor_4 - 4u;
		OBJECT(slot_clear_cursor_5 - 0x6Cu)->attack = 0u;
		OBJECT(slot_clear_cursor_5 - 0x6Cu)->hit = 0u;
		OBJECT(slot_clear_cursor_5 - 0x6Cu)->frame_number = 0u;
		slot_clear_cursor_6 = slot_clear_cursor_5 - 4u;
		OBJECT(slot_clear_cursor_6 - 0x68u)->box_offset_y = 0;
		OBJECT(slot_clear_cursor_6 - 0x68u)->box_offset_x = 0;
		slot_clear_cursor_7 = slot_clear_cursor_6 - 4u;
		OBJECT(slot_clear_cursor_7 - 0x64u)->box_height = 0u;
		OBJECT(slot_clear_cursor_7 - 0x64u)->box_width = 0u;
		slot_clear_cursor_8 = slot_clear_cursor_7 - 4u;
		OBJECT(slot_clear_cursor_8 - 0x60u)->start_health = 0u;
		OBJECT(slot_clear_cursor_8 - 0x60u)->rest_y = 0u;
		slot_clear_cursor_9 = slot_clear_cursor_8 - 4u;
		OBJECT(slot_clear_cursor_9 - 0x5Cu)->base_offset_y = 0;
		OBJECT(slot_clear_cursor_9 - 0x5Cu)->base_offset_x = 0;
		slot_clear_cursor_10 = slot_clear_cursor_9 - 4u;
		OBJECT(slot_clear_cursor_10 - 0x58u)->sprite_offset_y = 0;
		OBJECT(slot_clear_cursor_10 - 0x58u)->sprite_offset_x = 0;
		slot_clear_cursor_11 = slot_clear_cursor_10 - 4u;
		OBJECT(slot_clear_cursor_11 - 0x54u)->y_fraction = 0u;
		OBJECT(slot_clear_cursor_11 - 0x54u)->y = 0u;
		slot_clear_cursor_12 = slot_clear_cursor_11 - 4u;
		OBJECT(slot_clear_cursor_12 - 0x50u)->x_fraction = 0u;
		OBJECT(slot_clear_cursor_12 - 0x50u)->x = 0u;
		slot_clear_cursor_13 = slot_clear_cursor_12 - 4u;
		OBJECT(slot_clear_cursor_13 - 0x4Cu)->animations &= 0xFFFF0000u;
		OBJECT(slot_clear_cursor_13 - 0x4Cu)->animations &= 0xFFFFu;
		slot_clear_cursor_14 = slot_clear_cursor_13 - 4u;
		OBJECT(slot_clear_cursor_14 - 0x48u)->table &= 0xFFFF0000u;
		OBJECT(slot_clear_cursor_14 - 0x48u)->table &= 0xFFFFu;
		slot_clear_cursor_15 = slot_clear_cursor_14 - 4u;
		OBJECT(slot_clear_cursor_15 - 0x44u)->source &= 0xFFFF0000u;
		OBJECT(slot_clear_cursor_15 - 0x44u)->source &= 0xFFFFu;
		slot_clear_cursor_16 = slot_clear_cursor_15 - 4u;
		OBJECT(slot_clear_cursor_16 - 0x40u)->link &= 0xFFFF0000u;
		OBJECT(slot_clear_cursor_16 - 0x40u)->link &= 0xFFFFu;
		slot_clear_cursor_17 = slot_clear_cursor_16 - 4u;
		OBJECT(slot_clear_cursor_17 - 0x3Cu)->box_y = 0u;
		OBJECT(slot_clear_cursor_17 - 0x3Cu)->box_x = 0u;
		slot_clear_cursor_18 = slot_clear_cursor_17 - 4u;
		OBJECT(slot_clear_cursor_18 - 0x38u)->wave_delay = 0u;
		OBJECT(slot_clear_cursor_18 - 0x38u)->extra_blocks = 0u;
		OBJECT(slot_clear_cursor_18 - 0x38u)->saved_x_fixed &= 0xFFFFu;
		slot_clear_cursor_19 = slot_clear_cursor_18 - 4u;
		OBJECT(slot_clear_cursor_19 - 0x34u)->terrain_flags = 0u;
		OBJECT(slot_clear_cursor_19 - 0x34u)->delay = 0u;
		slot_clear_cursor_20 = slot_clear_cursor_19 - 4u;
		OBJECT(slot_clear_cursor_20 - 0x30u)->countdown = 0u;
		OBJECT(slot_clear_cursor_20 - 0x30u)->scroll_offset = 0u;
		slot_clear_cursor_21 = slot_clear_cursor_20 - 4u;
		OBJECT(slot_clear_cursor_21 - 0x2Cu)->tile_position = 0u;
		OBJECT(slot_clear_cursor_21 - 0x2Cu)->goal_position = 0u;
		slot_clear_cursor_22 = slot_clear_cursor_21 - 4u;
		OBJECT(slot_clear_cursor_22 - 0x28u)->action = 0u;
		OBJECT(slot_clear_cursor_22 - 0x28u)->mirrored = 0u;
		OBJECT(slot_clear_cursor_22 - 0x28u)->data_cursor &= 0xFFFFu;
		slot_clear_cursor_23 = slot_clear_cursor_22 - 4u;
		OBJECT(slot_clear_cursor_23 - 0x24u)->angle = 0u;
		OBJECT(slot_clear_cursor_23 - 0x24u)->target_angle = 0u;
		OBJECT(slot_clear_cursor_23 - 0x24u)->group_table &= 0xFFFFu;
		slot_clear_cursor_24 = slot_clear_cursor_23 - 4u;
		OBJECT(slot_clear_cursor_24 - 0x20u)->status = 0u;
		OBJECT(slot_clear_cursor_24 - 0x20u)->input_pointer &= 0xFFFFu;
		slot_clear_cursor_25 = slot_clear_cursor_24 - 4u;
		OBJECT(slot_clear_cursor_25 - 0x1Cu)->frame &= 0xFFFF0000u;
		OBJECT(slot_clear_cursor_25 - 0x1Cu)->frame &= 0xFFFFu;
		slot_clear_cursor_26 = slot_clear_cursor_25 - 4u;
		OBJECT(slot_clear_cursor_26 - 0x18u)->part_animation = 0u;
		OBJECT(slot_clear_cursor_26 - 0x18u)->script_end = 0u;
		OBJECT(slot_clear_cursor_26 - 0x18u)->sprite_attributes = 0u;
		slot_clear_cursor_27 = slot_clear_cursor_26 - 4u;
		OBJECT(slot_clear_cursor_27 - 0x14u)->animation_flags = 0u;
		OBJECT(slot_clear_cursor_27 - 0x14u)->frame_time = 0u;
		OBJECT(slot_clear_cursor_27 - 0x14u)->sprite_zoom_x = 0u;
		slot_clear_cursor_28 = slot_clear_cursor_27 - 4u;
		OBJECT(slot_clear_cursor_28 - 0x10u)->mode = 0u;
		OBJECT(slot_clear_cursor_28 - 0x10u)->animation = 0u;
		OBJECT(slot_clear_cursor_28 - 0x10u)->sprite_zoom_y = 0u;
		slot_clear_cursor_29 = slot_clear_cursor_28 - 4u;
		OBJECT(slot_clear_cursor_29 - 0xCu)->saved_colour = 0u;
		OBJECT(slot_clear_cursor_29 - 0xCu)->scale = 0u;
		OBJECT(slot_clear_cursor_29 - 0xCu)->sprite_x = 0u;
		slot_clear_cursor_30 = slot_clear_cursor_29 - 4u;
		OBJECT(slot_clear_cursor_30 - 0x8u)->health = 0u;
		OBJECT(slot_clear_cursor_30 - 0x8u)->sprite_y = 0u;
		slot_clear_cursor_31 = slot_clear_cursor_30 - 4u;
		OBJECT(slot_clear_cursor_31 - 0x4u)->draw_order = 0u;
		OBJECT(slot_clear_cursor_31 - 0x4u)->frame_extra = 0u;
		OBJECT(slot_clear_cursor_31 - 0x4u)->sprite_code = 0u;
		slot_clear_cursor_32 = slot_clear_cursor_31 - 4u;
		OBJECT(slot_clear_cursor_32)->flags = 0u;
		OBJECT(slot_clear_cursor_32)->contact_mask = 0u;
		OBJECT(slot_clear_cursor_32)->sprite_control = 0u;
		OBJECT(sprite_slot)->flags = 1u;
		OBJECT(sprite_slot)->kind = mem_read8(data);
		OBJECT(sprite_slot)->parts = 1u;
		speed = mem_read16(data + 6u);
		OBJECT(sprite_slot)->speed = speed;
		direction = mem_read8(data + 1u);
		OBJECT(sprite_slot)->angle = direction;
		compute_direction_vector((uint16_t)direction, (uint16_t)speed, &x_component, &y_component, &ignored);
		fetch_x_offset_0_7 = x_component;
		fetch_x_offset_16_31 = x_component;
		OBJECT(sprite_slot)->x_speed = (x_component & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
		OBJECT(sprite_slot)->y_speed = y_component;
		OBJECT(sprite_slot)->x = mem_read16(data + 2u);
		OBJECT(sprite_slot)->y = mem_read16(data + 4u);
		carry = 0u;
		ground_distance_0_7 = speed;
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
	uint32_t object = 0;

	clear_sprite_ram_block();
	object = SPRITE_RAM + 0x2880u;
	do
	{
		OBJECT(object)->flags = 0u;
		OBJECT(object)->contact_mask = 0u;
		OBJECT(object)->rest_y = 0u;
		OBJECT(object)->sprite_control = 0u;
		OBJECT(object)->draw_order = 0u;
		OBJECT(object)->frame_extra = 0u;
		object += 0x80u;
	} while (object < SPRITE_RAM + 0x3880u);
}

/* Clears a block of sprite RAM entries by zeroing their coordinates. */
void clear_sprite_ram_block(void)
{
	uint32_t object = 0;

	object = SPRITE_RAM + 0x3880u;
	do
	{
		OBJECT(object)->flags = 0u;
		OBJECT(object)->contact_mask = 0u;
		OBJECT(object)->rest_y = 0u;
		OBJECT(object)->sprite_control = 0u;
		OBJECT(object)->draw_order = 0u;
		OBJECT(object)->frame_extra = 0u;
		object += 0x80u;
	} while (object < SPRITE_RAM + 0x3F80u);
}

/* Adds a velocity value to an entity's accumulated position when its velocity flag is set. */
void apply_entity_velocity(uint16_t velocity, uint32_t entity)
{
	uint16_t damage_index = 0;
	uint16_t slot_number = 0;
	uint32_t damage_address = 0;

	if ((OBJECT(entity)->combat_detail & 0x80u) != 0u)
	{
		slot_number = OBJECT(entity)->combat_detail & 0xFu;
		damage_index = slot_number;
		if (slot_number != 0u)
		{
			damage_address = boss_damage_p1_ADDRESS + (uint16_t)((uint32_t)data_014132[damage_index] << 1);
			mem_write16(damage_address, mem_read16(damage_address) + velocity);
		}
	}
}

/* Resets the animation state of each entity in a group to frame zero. */
uint32_t reset_entity_animation(uint32_t entity_group)
{
	uint8_t colour = 0;
	uint32_t count = 0, object = 0;
	uint16_t count_before_decrement = 0;

	object = entity_group;
	count = OBJECT(entity_group)->parts;
	count = (uint16_t)(count - 1u);
	do
	{
		if ((OBJECT(object)->combat_detail & 0x10u) == 0u && (OBJECT(object)->contact_mask & 0x80u) == 0u)
		{
			colour = OBJECT(object)->colour;
			if (OBJECT(entity_group)->colour_hold == 0u)
				OBJECT(object)->saved_colour = colour;
			OBJECT(object)->colour = (colour & 0xE0u) | 0x1Du;
		}
		count_before_decrement = count - 1u;
		count = count_before_decrement;
		object += 0x80u;
	} while (count_before_decrement != 0xFFFFu);
	probe_x_8_15 = count;
	return count;
}

/* Decrements the entity's spawn timer and, when it reaches one, checks spawn readiness and starts each
   sub-entity's animation. */
void tick_entity_spawn_timer(uint32_t entity, uint32_t *p_count, uint32_t *p_spawn_ready, uint32_t *p_spawn_index, uint32_t *p_spawn_flags)
{
	uint32_t count = *p_count;
	uint32_t object = 0;
	uint8_t colour_hold = 0;
	uint16_t part_count = 0;

	if (OBJECT(entity)->colour_hold == 0u)
		return;
	colour_hold = OBJECT(entity)->colour_hold;
	OBJECT(entity)->colour_hold = colour_hold - 1u;
	if (colour_hold != 1u)
		return;
	object = entity;
	count = OBJECT(entity)->parts;
	count = (uint16_t)(count - 1u);
	*p_spawn_flags = (*p_spawn_flags & 0xFFFFu) | (fetch_x_offset_16_31 & ~0xFFFFu);
	check_entity_spawn_ready(entity, p_spawn_ready, p_spawn_index, p_spawn_flags);
	do
	{
		if ((OBJECT(object)->combat_detail & 0x10u) == 0u && (OBJECT(object)->contact_mask & 0x80u) == 0u)
		{
			OBJECT(object)->colour = OBJECT(object)->saved_colour;
			*p_spawn_ready = probe_y_0_15 & 0xFFu;
			start_entity_animation((uint8_t)*p_spawn_ready, object);
		}
		part_count = count - 1u;
		count = part_count;
		probe_x_8_15 = count;
		object += 0x80u;
	} while (part_count != 0xFFFFu);
	*p_count = count;
}

/* Checks whether the entity's spawn timer has expired and the direction is non-negative, then sets the
   spawn-ready flag and computes the spawn bitmask from the entity's data. */
void check_entity_spawn_ready(uint32_t entity, uint32_t *p_spawn_ready, uint32_t *p_spawn_index, uint32_t *p_spawn_flags)
{
	uint32_t spawn_flags = *p_spawn_flags;
	uint32_t health_ratio = 0;
	uint16_t start_health = 0;

	*p_spawn_ready = 0u;
	probe_y_0_15 = 0u;
	if (OBJECT(entity)->start_health != 0u && (int8_t)OBJECT(entity)->state >= 0)
	{
		*p_spawn_index = 0u;
		second_probe_x_0_15 = 0u;
		health_ratio = (uint32_t)OBJECT(entity)->health << 3;
		start_health = OBJECT(entity)->start_health;
		health_ratio = start_health == 0u ? health_ratio : m68k_divu(health_ratio, start_health);
		if (start_health == 0u)
			halt_forever();
		OBJECT(entity)->colour_hold = 1u;
		spawn_flags = (spawn_flags & ~0xFFFFu) | TABLE16(data_014214, (uint32_t)(int16_t)(health_ratio << 1));
		fetch_x_offset_0_7 = spawn_flags;
		if ((spawn_flags & shl32(1u, (int)((uint8_t)vblank_count & 0xFu))) != 0u)
		{
			*p_spawn_ready = 1u;
			probe_y_0_15 = 1u;
		}
	}
	*p_spawn_flags = (*p_spawn_flags & 0xFFFF0000u) | (spawn_flags & 0xFFFFu);
}

/* Starts an entity's animation cycle when the enabled flag is set. */
void start_entity_animation(uint8_t enabled, uint32_t entity)
{
	if (enabled != 0u)
		OBJECT(entity)->colour = (OBJECT(entity)->colour & 0xE0u) | 0x1Eu;
}

/* Steps a wave spawner entity's timer, clearing its state and respawning when the timer expires, or
   playing a sound and restarting its animation when the timer is still running. */
void update_spawner_timer(uint32_t entity)
{
	uint8_t sound_byte = 0;
	uint16_t health = 0;

	OBJECT(entity)->combat &= ~2u;
	if (boss_death_cleanup != 0u && (OBJECT(entity)->combat_detail & 0x20u) == 0u && OBJECT(entity)->health != 0xFFFFu && (OBJECT(entity)->combat & 0x40u) != 0u)
	{
		OBJECT(entity)->combat &= 0x3Eu;
		OBJECT(entity)->state = 0xFFu;
		update_entity_animation_delay(entity);
		return;
	}
	if ((OBJECT(entity)->combat & 1u) == 0u)
	{
		update_entity_animation_delay(entity);
		return;
	}
	if (OBJECT(entity)->health == 0xFFFFu)
	{
		OBJECT(entity)->combat &= ~1u;
		OBJECT(entity)->combat_detail &= ~0xFu;
		if ((OBJECT(entity)->combat & 0x40u) == 0u)
			return;
		sound_byte = 0x4Fu;
		queue_or_play_sound(sound_byte, 0u);
		return;
	}
	OBJECT(entity)->combat &= ~1u;
	health = OBJECT(entity)->health;
	OBJECT(entity)->health = health - 2u;
	if (health <= 2u)
	{
		reset_entity_and_enqueue(entity);
		return;
	}
	OBJECT(entity)->combat |= 2u;
	play_sound_and_restart_entity(entity);
}

/* Unused: Decrements the entity's timer and either resets it with a respawn enqueue or plays a sound and
   restarts the entity's animation. */
void unreached_014282(uint32_t entity)
{
	uint16_t timer_ticks = 0;

	timer_ticks = mem_read16(entity + 0xAu);
	mem_write16(entity + 0xAu, timer_ticks - 3u);
	if (timer_ticks <= 3u)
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

	if ((OBJECT(entity)->combat_detail & 0x80u) != 0u)
	{
		sound_byte = 0x52u;
		queue_or_play_sound(sound_byte, 0u);
	}
	send_sprite_attribute_byte(entity);
	if ((OBJECT(entity)->combat_detail & 0x10u) == 0u)
	{
		restart_entity_animation(entity);
		OBJECT(entity)->colour_hold = 2u;
	}
}

/* Clears the entity's spawn state, sets its direction to a default, and pushes a spawn command into the
   wave buffer. */
void reset_entity_and_enqueue(uint32_t entity)
{
	uint16_t value = 0, wave_command = 0;
	uint16_t stack = 0;

	OBJECT(entity)->combat &= 0x3Fu;
	OBJECT(entity)->flags |= 8u;
	OBJECT(entity)->state = 0xFFu;
	update_entity_animation_delay(entity);
	wave_command = 0x402u;
	stack = wave_command;
	value = (uint16_t)(((OBJECT(entity)->combat_detail & 0xFu) << 4) | stack);
	advance_wave_buffer(value);
}

/* Restarts an entity's animation from the beginning frame. */
void restart_entity_animation(uint32_t entity)
{
	uint8_t colour = 0;

	colour = OBJECT(entity)->colour;
	if (OBJECT(entity)->colour_hold == 0u)
		OBJECT(entity)->saved_colour = colour;
	OBJECT(entity)->colour = (colour & 0xE0u) | 0x1Du;
}

/* Decrements an entity's animation delay counter and restarts its animation when the delay expires. */
void update_entity_animation_delay(uint32_t entity)
{
	uint8_t colour_hold = 0;

	if (OBJECT(entity)->colour_hold != 0u)
	{
		colour_hold = OBJECT(entity)->colour_hold;
		OBJECT(entity)->colour_hold = colour_hold - 1u;
		if (colour_hold == 1u)
			OBJECT(entity)->colour = OBJECT(entity)->saved_colour;
	}
}

/* Updates an entity's screen position by adding its scroll velocity to the accumulated sub-pixel
   offsets. */
uint32_t update_entity_scroll_position(uint32_t entity)
{
	uint32_t y_velocity_pixels = 0;
	uint32_t x_position_pixels = 0, y_position_pixels = 0;

	OBJECT(entity)->x_speed += OBJECT(entity)->x_acceleration;
	x_position_pixels = OBJECT(entity)->x_fixed + ((uint32_t)OBJECT(entity)->x_speed << 8);
	OBJECT(entity)->x_fraction = x_position_pixels;
	OBJECT(entity)->x = x_position_pixels >> 16;
	OBJECT(entity)->y_speed += OBJECT(entity)->y_acceleration;
	y_velocity_pixels = (uint32_t)OBJECT(entity)->y_speed << 8;
	y_position_pixels = OBJECT(entity)->y_fixed + y_velocity_pixels;
	OBJECT(entity)->y_fraction = y_position_pixels;
	OBJECT(entity)->y = y_position_pixels >> 16;
	return y_velocity_pixels;
}

/* Adds the group's per-frame speed offset to the group position and writes the result back to the
   group's speed fields. */
uint32_t apply_group_speed_offset(uint32_t scroll_offset, uint32_t group)
{
	if ((OBJECT(group)->flags & 0x10u) == 0u)
		return scroll_offset;
	if ((OBJECT(group)->flags & 0x20u) != 0u)
	{
		scroll_offset = (scroll_offset & ~0xFFFFu) | layer_b_moved_y;
		OBJECT(group)->y += scroll_offset;
		scroll_offset = (scroll_offset & ~0xFFFFu) | layer_b_moved_x;
		scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)(0u - scroll_offset);
		OBJECT(group)->x += scroll_offset;
		return scroll_offset;
	}
	scroll_offset = (scroll_offset & ~0xFFFFu) | layer_a_moved_y;
	OBJECT(group)->y += scroll_offset;
	scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)layer_a_moved_x;
	scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)(0u - scroll_offset);
	OBJECT(group)->x += scroll_offset;
	return scroll_offset;
}

/* Steps through each member of the group, updating screen positions from the group offset, clearing
   members whose group is inactive, and returning the end pointer and remaining count. */
void update_group_members(uint32_t *p_count, uint32_t *p_sprite_y, uint32_t *p_group_position, uint32_t *p_group)
{
	uint16_t sprite_y = (uint16_t)*p_sprite_y;
	uint32_t group_position = *p_group_position;
	uint32_t group = *p_group;
	uint32_t count = 0, group_counts_base = 0, object = 0;
	uint16_t member_count = 0, next_count = 0;
	uint32_t y_offset = 0;

	object = group;
	count = OBJECT(group)->parts;
	count = (uint16_t)(count - 1u);
	if (OBJECT(group)->flags != 0u)
	{
		do
		{
			group_position = LINKED(group_position, OBJECT(group)->x);
			group_position = LINKED(group_position, (uint16_t)(group_position + OBJECT(object)->box_offset_x));
			OBJECT(object)->box_x = group_position;
			group_position = LINKED(group_position, OBJECT(group)->y);
			group_position = LINKED(group_position, (uint16_t)(group_position + OBJECT(object)->box_offset_y));
			OBJECT(object)->box_y = group_position;
			if ((OBJECT(object)->flags & 0x40u) != 0u)
			{
				group_position = LINKED(group_position, OBJECT(group)->x);
				group_position = LINKED(group_position, (uint16_t)(group_position + OBJECT(object)->sprite_offset_x));
				group_position = LINKED(group_position, (uint16_t)(group_position + (int8_t)(uint8_t)(OBJECT(object)->target >> 24u)));
				OBJECT(object)->sprite_x = group_position;
				group_position = LINKED(group_position, OBJECT(group)->y);
				group_position = LINKED(group_position, (uint16_t)(group_position + OBJECT(object)->sprite_offset_y));
				sprite_y = (uint16_t)(int8_t)(uint8_t)(OBJECT(object)->target >> 16u);
				fetch_x_offset_0_7 = sprite_y;
				group_position = LINKED(group_position, (uint16_t)(group_position + sprite_y));
				OBJECT(object)->sprite_y = group_position;
			}
			OBJECT(object)->sprite_flags &= 0x7Fu;
			if ((OBJECT(object)->flags & 0x80u) != 0u && ((OBJECT(object)->contact_mask & 0x80u) == 0u || (vblank_count & 1u) == 0u))
				OBJECT(object)->sprite_flags |= 0x80u;
			member_count = count - 1u;
			count = member_count;
			object += 0x80u;
		} while (member_count != 0xFFFFu);
		group = object;
		probe_x_8_15 = count;
	}
	else
	{
		group_counts_base = enemy_group_counts_ADDRESS;
		group_position = OBJECT(group)->ride_state;
		if (group_position <= 7u && enemy_group_counts(group_position) != 0u)
		{
			y_offset = group_counts_base + group_position;
			mem_write8(y_offset, mem_read8(y_offset) - 1u);
		}
		do
		{
			OBJECT(object)->flags = 0u;
			OBJECT(object)->contact_mask = 0u;
			OBJECT(object)->rest_y = 0u;
			OBJECT(object)->sprite_control = 0u;
			OBJECT(object)->frame_extra = 0u;
			OBJECT(object)->draw_order = 0u;
			next_count = count - 1u;
			count = next_count;
			object += 0x80u;
		} while (next_count != 0xFFFFu);
		group = object;
		probe_x_8_15 = count;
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
	uint16_t x = 0, y = 0;

	x = OBJECT(group)->x;
	if ((int16_t)mem_read16(bounds) <= (int16_t)x && (int16_t)x < (int16_t)mem_read16(bounds + 2u))
	{
		y = OBJECT(group)->y;
		if ((int16_t)y < (int16_t)mem_read16(bounds + 4u) || (int16_t)mem_read16(bounds + 6u) <= (int16_t)y)
		{
			OBJECT(group)->flags = 0u;
			OBJECT(group)->contact_mask = 0u;
			OBJECT(group)->rest_y = 0u;
			OBJECT(group)->sprite_flags = 0u;
			OBJECT(group)->frame_extra = 0u;
			OBJECT(group)->draw_order = 0u;
		}
		return;
	}
	OBJECT(group)->flags = 0u;
	OBJECT(group)->contact_mask = 0u;
	OBJECT(group)->rest_y = 0u;
	OBJECT(group)->sprite_flags = 0u;
	OBJECT(group)->frame_extra = 0u;
	OBJECT(group)->draw_order = 0u;
}

/* Steps the group's current animation frame toward the next frame, wrapping around and adjusting the
   step direction when the range is exceeded. */
uint32_t step_group_sprite_frame(uint32_t frame_index, uint32_t group)
{
	uint8_t current_frame = 0, frame_step = 0, target_frame = 0;
	uint8_t frame_delta = 0;

	current_frame = OBJECT(group)->angle;
	target_frame = OBJECT(group)->target_angle;
	if (current_frame == target_frame)
	{
		frame_index = (frame_index & ~0xFFu) | current_frame;
		probe_tile_kind_0_15 = current_frame;
		return frame_index;
	}
	frame_step = OBJECT(group)->turn_speed;
	frame_index = (frame_index & ~0xFFu) | target_frame;
	frame_delta = frame_index - current_frame;
	frame_index = (frame_index & ~0xFFu) | frame_delta;
	if ((int8_t)frame_delta < 0)
	{
		frame_index = (frame_index & ~0xFFu) | (uint8_t)(0u - frame_index);
		frame_step = (uint8_t)(0u - frame_step);
	}
	if (OBJECT(group)->turn_speed <= (uint8_t)frame_index)
		current_frame += frame_step;
	else
		current_frame = (uint8_t)target_frame;
	frame_index = (frame_index & ~0xFFu) | current_frame;
	probe_tile_kind_0_15 = current_frame;
	return frame_index;
}

/* Unused: Compares two frame values from the group and computes the absolute difference, but the result
   is never used. */
void unreached_014500(uint32_t group)
{
	uint8_t absolute_difference = 0, frame_high = 0, frame_low = 0;
	uint8_t frame_difference = 0;

	frame_low = mem_read8(group + 0x26u);
	frame_high = mem_read8(group + 0x27u);
	if (frame_low == frame_high)
		return;
	frame_difference = frame_high - frame_low;
	absolute_difference = frame_difference;
	if ((int8_t)frame_difference < 0)
		absolute_difference = (uint8_t)(0u - absolute_difference);
}

/* Sets the enemy's state byte to 0x1C, then increments the enemy counter and initializes the enemy. */
uint32_t spawn_enemy_type_0x1c(uint32_t count, uint32_t enemy)
{
	OBJECT(enemy)->animation = 0x1Cu;
	return increment_enemy_counter_and_init(count, enemy);
}

/* Sets the enemy's state byte to 0x1B, then increments the enemy counter and initializes the enemy. */
uint32_t spawn_enemy_type_0x1b(uint32_t count, uint32_t enemy)
{
	OBJECT(enemy)->animation = 0x1Bu;
	return increment_enemy_counter_and_init(count, enemy);
}

/* Increments the enemy's counter at offset 0x71 and resets the enemy's state through
   init_enemy_object_state. */
uint32_t increment_enemy_counter_and_init(uint32_t count, uint32_t enemy)
{
	OBJECT(enemy)->script_position++;
	return init_enemy_object_state(count, enemy);
}

/* Resets the enemy's animation and movement fields to their initial values and updates the sprite frame
   counter. */
uint32_t init_enemy_object_state(uint32_t count, uint32_t enemy)
{
	OBJECT(enemy)->contact_mask &= 0x7Fu;
	OBJECT(enemy)->state = 0xFDu;
	OBJECT(enemy)->scale = 8u;
	OBJECT(enemy)->y_speed = 0x80;
	OBJECT(enemy)->action_time_byte = 0x20u;
	OBJECT(enemy)->animation_flags = 0u;
	OBJECT(enemy)->combat = 0u;
	OBJECT(enemy)->colour_override = 0x3Fu;
	count = update_sprite_frame_counter(count, enemy);
	OBJECT(enemy)->draw_order = 0x40u;
	return count;
}

/* Spawns a horse for the enemy by copying its direction, setting the gallop animation and speed, and
   advancing the enemy's animation timer. */
void spawn_enemy_horse(uint32_t enemy)
{
	OBJECT(enemy)->attack = (uint8_t)OBJECT(enemy)->link;
	OBJECT(enemy)->combat = 0x80u;
	OBJECT(enemy)->hit = 0u;
	OBJECT(enemy)->health = OBJECT(enemy)->start_health;
	OBJECT(enemy)->countdown = 0x1A4u;
	OBJECT(enemy)->state++;
	OBJECT(enemy)->script_position++;
}

/* Searches through sprite slot ranges for a free direction slot and advances the enemy's sprite index by
   two. */
void advance_enemy_sprite_slot(uint32_t enemy)
{
	uint32_t carry = 0;
	uint8_t direction_bit = 0;
	uint32_t enemy_2 = 0;

	direction_bit = (uint8_t)OBJECT(enemy)->link & 1u;
	nearby_player = SPRITE_RAM + 0x1C80u;
	enemy_2 = SPRITE_RAM + 0x1C80u;
	carry = check_enemy_direction_bit(direction_bit, enemy_2);
	if (carry == 0u)
	{
		nearby_player = SPRITE_RAM + 0x1F80u;
		enemy_2 = SPRITE_RAM + 0x1F80u;
		carry = check_enemy_direction_bit(direction_bit, enemy_2);
		if (carry == 0u)
		{
			nearby_player = SPRITE_RAM + 0x2280u;
			enemy_2 = SPRITE_RAM + 0x2280u;
			carry = check_enemy_direction_bit(direction_bit, enemy_2);
			if (carry == 0u)
			{
				nearby_player = SPRITE_RAM + 0x2580u;
				enemy_2 = SPRITE_RAM + 0x2580u;
				carry = check_enemy_direction_bit(direction_bit, enemy_2);
				if (carry)
					OBJECT(enemy)->script_position++;
				OBJECT(enemy)->script_position++;
				return;
			}
		}
	}
	OBJECT(enemy)->script_position++;
	OBJECT(enemy)->script_position++;
}

/* Returns whether the enemy is active and the bit for the given direction index is clear in its
   direction mask. */
uint32_t check_enemy_direction_bit(uint8_t direction_bit, uint32_t enemy)
{
	uint32_t carry = 0;

	carry = 0u;
	if (OBJECT(enemy)->flags != 0u && (OBJECT(enemy)->target_angle & shl32(1u, (int)(direction_bit))) == 0u)
		carry = 1u;
	return carry;
}

/* Sets the enemy's speed to sixty and advances its animation timer by one. */
void set_enemy_speed(uint32_t enemy)
{
	OBJECT(enemy)->countdown = 0x3Cu;
	OBJECT(enemy)->script_position++;
}

/* Resets the dying enemy's death state or advances its fall timer, transitioning to a ground landing
   when the timer expires. */
void update_dying_enemy_fall(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_output_slot)
{
	uint32_t x_position = *p_x_position;
	uint32_t y_position = *p_y_position;
	uint32_t target_slot = *p_target_slot;

	if ((int8_t)OBJECT(enemy)->state < 0)
		reset_enemy_death_state(enemy);
	else
	{
		OBJECT(enemy)->countdown--;
		x_position = (x_position & ~0xFFu) | OBJECT(enemy)->action;
		x_position = (x_position & ~0xFFu) | (uint8_t)(x_position - 2u);
		if ((uint8_t)x_position >= 2u || (int16_t)OBJECT(enemy)->countdown >= 0)
			run_rider_direction_handler(enemy, &x_position, &y_position, p_collision_tile, p_y_distance, &target_slot, p_output_slot);
		else
		{
			OBJECT(enemy)->script_position++;
			OBJECT(enemy)->action = 0u;
			OBJECT(enemy)->sub_step = 0u;
			OBJECT(enemy)->x_acceleration = 0;
			OBJECT(enemy)->x_speed = 0;
			OBJECT(enemy)->y_acceleration = 0;
			OBJECT(enemy)->y_speed = 0;
			target_slot = (target_slot & ~0xFFFFu) | 0x707u;
			if ((uint8_t)OBJECT(enemy)->link != 0xEu)
				target_slot = (target_slot & ~0xFFFFu) | ((uint16_t)target_slot >> 8);
			OBJECT(enemy)->animation = target_slot;
			OBJECT(enemy)->animation_flags = 0u;
			fetch_x_offset_0_7 = target_slot;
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

	if ((int8_t)OBJECT(enemy)->state < 0)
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

	OBJECT(enemy)->script_position = 8u;
	OBJECT(enemy)->combat = 0u;
	OBJECT(enemy)->action = 8u;
	OBJECT(enemy)->step = 0u;
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->x_speed = 0;
	OBJECT(enemy)->y_acceleration = 0;
	OBJECT(enemy)->y_speed = 0;
	OBJECT(enemy)->state = 1u;
	sound_byte = 6u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Resets the enemy's death state when its timer has expired, otherwise increments a counter each frame
   while a bit is set. */
void update_enemy_death_timer(uint32_t enemy)
{
	if ((int8_t)OBJECT(enemy)->state < 0)
	{
		reset_enemy_death_state(enemy);
		return;
	}
	if ((OBJECT(enemy)->animation_flags & 4u) != 0u)
		OBJECT(enemy)->script_position++;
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
	OBJECT(enemy)->link = (OBJECT(enemy)->link & 0xFFFFFF00u) | 0xEu;
	OBJECT(enemy + 0x80u)->colour_override = 0x52u;
	OBJECT(enemy + 0x100u)->colour_override = 0x52u;
	spawn_enemy_from_table(enemy, p_spawn_count, p_spawn_result);
}

/* Sets the enemy's type to 0x0F and its sprite identifiers, then spawns it from the ROM table. */
void spawn_enemy_type_0x0f(uint32_t enemy, uint32_t *p_spawn_count, uint32_t *p_spawn_result)
{
	OBJECT(enemy)->link = (OBJECT(enemy)->link & 0xFFFFFF00u) | 0xFu;
	OBJECT(enemy + 0x80u)->colour_override = 0x53u;
	OBJECT(enemy + 0x100u)->colour_override = 0x53u;
	spawn_enemy_from_table(enemy, p_spawn_count, p_spawn_result);
}

/* Loads enemy data from a ROM table, looks up the spawn entry, and sets the enemy's vertical position
   based on its screen coordinates. */
void spawn_enemy_from_table(uint32_t enemy, uint32_t *p_count, uint32_t *p_spawn_result)
{
	uint16_t x_speed = 0;
	uint32_t data_pointer = 0, ignored = 0;

	OBJECT(enemy)->animations = 0x37416u;
	data_pointer = part_records_023c52_ADDRESS;
	load_object_data_from_table(enemy, p_count, &ignored, &data_pointer);
	*p_spawn_result = lookup_spawn_table_entry(enemy);
	x_speed = 0x380u;
	if ((int16_t)OBJECT(enemy)->x < 0 || OBJECT(enemy)->x < 0x100u)
		x_speed = 0x480u;
	OBJECT(enemy)->x_speed = x_speed;
	OBJECT(enemy)->state++;
}

/* Counts down the enemy's horse timer and resets the horse state each cycle, advancing the enemy's state
   when the timer expires. */
void update_enemy_horse_timer(uint32_t enemy)
{
	uint16_t countdown = 0;

	if ((section_flags & 0x80u) != 0u)
	{
		OBJECT(enemy)->x_speed = 0x100;
		return;
	}
	countdown = OBJECT(enemy)->countdown;
	OBJECT(enemy)->countdown = countdown - 1u;
	if (countdown != 1u)
	{
		reset_enemy_horse_state();
		return;
	}
	OBJECT(enemy + 0x80u)->contact_mask |= 0x80u;
	OBJECT(enemy)->countdown = 0x3Cu;
	OBJECT(enemy)->state++;
}

/* Updates the enemy horse's position, resetting its state if the flag is set or the position is below
   the threshold, otherwise moving it forward. */
void update_enemy_horse_position(uint32_t object)
{
	if ((section_flags & 0x80u) != 0u)
	{
		OBJECT(object)->x_speed = 0x100;
		return;
	}
	if (OBJECT(object)->x < 0x180u)
	{
		reset_enemy_horse_state();
		return;
	}
	OBJECT(object)->x_speed = 0x380;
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
	uint16_t countdown = 0;

	if ((section_flags & 0x80u) != 0u)
		OBJECT(object)->x_speed = 0x100;
	countdown = OBJECT(object)->countdown;
	OBJECT(object)->countdown = countdown - 1u;
	if (countdown != 1u)
		return;
	init_enemy_spawn_object(object);
}

/* Initializes the enemy spawn object, setting its animation state, timer, and spawn direction. */
void init_enemy_spawn_object(uint32_t object)
{
	OBJECT(object)->x_speed = 0x100;
	OBJECT(object)->combat = 0u;
	OBJECT(object)->state = 4u;
	OBJECT(object)->animation = 0xFu;
	OBJECT(object)->animation_flags = 0u;
}

/* Ticks the enemy spawn timer and decrements the spawn counter when the timer expires. */
void tick_enemy_spawn_timer(uint32_t object)
{
	uint8_t action_time_byte = 0;

	if ((OBJECT(object)->action_time_byte & 1u) == 0u)
		OBJECT(object + 0x80u)->sprite_y++;
	OBJECT(object + 0x80u)->scale++;
	OBJECT(object + 0x80u)->animation_flags |= 1u;
	action_time_byte = OBJECT(object)->action_time_byte;
	OBJECT(object)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte == 1u)
	{
		OBJECT(object)->action_time_byte = 0x10u;
		OBJECT(object)->state--;
	}
}

/* Decrements the byte timer at offset 0x74 and initializes the spawn object when the timer reaches zero. */
void update_enemy_byte_timer(uint32_t object)
{
	uint8_t action_time_byte = 0;

	action_time_byte = OBJECT(object)->action_time_byte;
	OBJECT(object)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte == 1u)
	{
		init_enemy_spawn_object(object);
		return;
	}
}

/* Reads the current map scroll direction and updates the enemy spawn direction accordingly. */
void update_enemy_spawn_direction(uint32_t object)
{
	uint8_t animation = 0;

	animation = (uint8_t)mem_read16(script_arguments);
	if ((uint8_t)OBJECT(object)->link != 0xEu)
		animation++;
	OBJECT(object)->animation = animation;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->script_position++;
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

	screen_position = (screen_position & ~0xFFFFu) | OBJECT(rider)->y;
	probe_x_8_15 = screen_position;
	if ((uint16_t)screen_position < 0x61u)
	{
		OBJECT(rider)->y = 0x60u;
		OBJECT(rider)->y_acceleration = 0;
		OBJECT(rider)->y_speed = 0;
		sound_byte = 0x4Eu;
		queue_or_play_sound(sound_byte, 0u);
		table_address = child_script_028b66_ADDRESS;
		initialise_wave_batch(rider, table_address, &ignored, &speed_x, p_speed_y, p_speed_z, p_object_pointer, &ignored_3, &ignored_4, p_wave_data, &extend);
		screen_position = probe_x_0_7 & 0xFFu;
		OBJECT(rider)->step++;
		OBJECT(rider)->countdown_byte = 0x28u;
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
	*p_direction = probe_x_0_7 & 0xFFu;
	if (*p_direction == 0xFu)
	{
		OBJECT(brother)->delay = 0x28u;
		OBJECT(brother)->step++;
	}
	*p_spawn_data = (*p_spawn_data & 0xFFFF0000u) | (spawn_data & 0xFFFFu);
}

/* Counts down the entity's timer at offset 0x32 and, when it expires, clears the high bit of four
   direction or facing fields. */
void clear_entity_direction_bits(uint32_t entity)
{
	uint8_t countdown_byte = 0;

	countdown_byte = OBJECT(entity)->countdown_byte;
	OBJECT(entity)->countdown_byte = countdown_byte - 1u;
	if (countdown_byte == 1u)
	{
		OBJECT(entity)->flags &= 0x7Fu;
		OBJECT(entity + 0x80u)->flags &= 0x7Fu;
		OBJECT(entity + 0x100u)->flags &= 0x7Fu;
		OBJECT(entity + 0x180u)->flags &= 0x7Fu;
	}
}

/* Counts down a 16-bit timer at offset 0x34 and, when it expires, reloads it with a default value,
   increments the animation frame, and sets a global flag. */
void reset_entity_long_timer(uint32_t entity)
{
	uint16_t delay = 0;

	delay = OBJECT(entity)->delay;
	OBJECT(entity)->delay = delay - 1u;
	if (delay == 1u)
	{
		OBJECT(entity)->delay = 0x12Cu;
		OBJECT(entity)->step++;
		boss_phase_armed = 1u;
	}
}

/* Decrements the object's 16-bit countdown at offset 0x34, increments the sub-state at offset 0x73 and a
   global counter when it reaches 1, then resets the entity's action state. */
void advance_brother_state_timer(uint32_t object)
{
	uint16_t delay = 0;

	delay = OBJECT(object)->delay;
	OBJECT(object)->delay = delay - 1u;
	if (delay != 1u)
	{
		reset_entity_action_state();
		return;
	}
	OBJECT(object)->step++;
	scene_step++;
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

	if ((uint8_t)OBJECT(rider)->link == 0u)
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
	OBJECT(object)->y -= 0x11u;
	return stream_handler_028bd6(stream_data, object);
}

/* Reads the entity's control byte, clears its upper bits, sets a fixed value, and writes the result to
   four control fields and four speed fields. */
uint32_t stream_handler_028bd6(uint32_t stream_data, uint32_t entity)
{
	stream_data = (stream_data & ~0xFFu) | OBJECT(entity)->colour_override;
	stream_data = stream_data & ~0xE0u;
	stream_data = stream_data | 0x20u;
	OBJECT(entity)->colour_override = stream_data;
	OBJECT(entity + 0x80u)->colour_override = stream_data;
	OBJECT(entity + 0x100u)->colour_override = stream_data;
	OBJECT(entity + 0x180u)->colour_override = stream_data;
	OBJECT(entity)->draw_order = 0x10u;
	OBJECT(entity + 0x80u)->draw_order = 0x10u;
	OBJECT(entity + 0x100u)->draw_order = 0x10u;
	OBJECT(entity + 0x180u)->draw_order = 0x10u;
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
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	data_pointer = part_records_028cac_ADDRESS;
	load_object_data_from_table(table_base, &parts_remaining, &ignored, &data_pointer);
	OBJECT(table_base)->draw_order = 0x20u;
	OBJECT(table_base + 0x80u)->draw_order = 0x20u;
	set_explosion_sequence(table_base);
	return parts_remaining;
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
	if (OBJECT(brother_object)->y >= 0x200u)
		clear_object_motion_fields(brother_object);
}

/* Loads the Smith brothers' group data from a ROM table, sets their scroll offset, animation state and
   spawn position. */
void load_brother_group_data(uint32_t brother, uint32_t *p_count, uint32_t *p_scroll_x, uint32_t *p_scroll_tile)
{
	uint8_t link = 0;
	uint32_t data_pointer = 0, linked_object_slot = 0, nearby_object_slot = 0, sprite_scroll_offset = 0;
	uint32_t link_2 = 0;

	OBJECT(brother)->animations = 0x3D4AAu;
	data_pointer = part_records_028cac_ADDRESS;
	load_object_data_from_table(brother, p_count, &sprite_scroll_offset, &data_pointer);
	compute_sprite_scroll_offset_swapped(sprite_scroll_offset, brother, p_scroll_x, p_scroll_tile);
	fetch_x_offset_0_7 = *p_scroll_tile;
	OBJECT(brother)->x_speed = (*p_scroll_tile & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
	link = 0x10u;
	link_2 = OBJECT(brother)->link;
	linked_object_slot = link_2;
	if (link_2 != 0u)
	{
		nearby_object_slot = linked_object_slot;
		nearby_player = nearby_object_slot;
		if ((OBJECT(nearby_object_slot)->contact_mask & 0x20u) != 0u)
			link = 0x20u;
	}
	OBJECT(brother)->link = (OBJECT(brother)->link & 0xFFFFFFu) | ((link & 0xFFu) << 24u);
	OBJECT(brother)->animation = 6u;
	OBJECT(brother)->draw_order = 0x40u;
	OBJECT(brother + 0x80u)->draw_order = 0x40u;
	OBJECT(brother)->state++;
	probe_y_0_15 = link;
}

/* Generates a random seed, masks and adjusts it into a speed or direction value, and stores the result
   in the object's byte at offset 0x32. */
uint32_t generate_random_object_speed(uint32_t seed, uint32_t object)
{
	seed = generate_random_seed(seed);
	seed = seed & ~0xE0u;
	OBJECT(object)->countdown_byte = seed;
	seed = (seed & ~0xFFu) | difficulty_rank;
	seed = seed & ~0xF0u;
	seed = (seed & ~0xFFu) | (uint8_t)(seed - 0xFu);
	seed = (seed & ~0xFFu) | (uint8_t)(0u - seed);
	seed = (seed & ~0xFFFFu) | (uint16_t)(seed + 8u);
	OBJECT(object)->countdown_byte = seed;
	return seed;
}

/* Updates the rider's map animations and dispatches behaviour based on the state byte and a visibility
   flag. */
void update_rider_behaviour(uint32_t object, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_state_value, uint32_t *p_target_slot)
{
	uint32_t x_position = *p_x_position;
	uint16_t d7 = 0, step_offset = 0, y_position = 0;
	uint32_t behavior_state = 0, ignored = 0;

	x_position |= probe_x_8_15 & 0xFF00u;
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations((uint16_t)x_position, y_position, *p_tile_number, object, p_collision_tile, p_y_distance, &behavior_state, &ignored, p_target_slot);
	if ((OBJECT(object)->contact_mask & 0x20u) == 0u)
	{
		d7 = (uint16_t)((uint32_t)(int8_t)OBJECT(object)->step << 2);
		switch ((uint32_t)(int16_t)d7)
		{
		case 0:
			update_npc_random_action(d7, object, &x_position, p_tile_number, p_collision_tile, p_y_distance, &behavior_state);
			break;
		case 4:
			x_position = boss_enter_screen(x_position, d7, object);
			break;
		case 8:
			behavior_state = compute_bullet_direction(behavior_state, object);
			break;
		}
	}
	else
	{
		step_offset = (uint16_t)((uint32_t)(int8_t)OBJECT(object)->step << 2);
		switch ((uint32_t)(int16_t)step_offset)
		{
		case 0:
			update_enemy_spawn_behaviour(step_offset, object, &x_position, p_tile_number, p_collision_tile, p_y_distance, &behavior_state);
			break;
		case 4:
			entity_check_screen_and_respond(step_offset, object, &x_position, p_tile_number, p_collision_tile, p_y_distance, &behavior_state, p_target_slot);
			break;
		}
	}
	*p_x_position = x_position;
	*p_state_value = (*p_state_value & 0xFFFF0000u) | (behavior_state & 0xFFFFu);
}

/* Updates the enemy's spawn behaviour: sets facing, despawns when off-screen or timed out, checks screen
   proximity and nearby sprite slots to decide whether to randomize state or begin active movement. */
void update_enemy_spawn_behaviour(uint32_t seed, uint32_t enemy, uint32_t *p_timer, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_angle, uint32_t *p_facing_offset)
{
	uint32_t timer = *p_timer;
	uint32_t angle = *p_angle;
	uint32_t facing_offset = *p_facing_offset;
	uint32_t zero = 0, carry = 0;
	uint32_t lookup_result = 0, object = 0;
	uint16_t spawn_timer = 0;

	if ((uint8_t)(OBJECT(enemy)->link >> 16u) == 0u)
		set_object_facing(enemy);
	else if ((uint8_t)(OBJECT(enemy)->link >> 16u) == 1u)
	{
		OBJECT(enemy)->mirrored = 0u;
		OBJECT(enemy)->action = 9u;
		clear_player_state_and_velocities(enemy);
	}
	else
	{
		timer = (timer & ~0xFFFFu) | OBJECT(enemy)->x;
		spawn_timer = timer;
		timer = (timer & ~0xFFFFu) | (uint16_t)(spawn_timer - 0x60u);
		probe_x_8_15 = timer;
		if (spawn_timer < 0x60u)
		{
			OBJECT(enemy)->mirrored = 0u;
			OBJECT(enemy)->action = 9u;
			clear_player_state_and_velocities(enemy);
		}
		else
		{
			timer = (timer & ~0xFFFFu) | (uint16_t)(timer - 0x20u);
			probe_x_8_15 = timer;
			if ((uint16_t)timer >= 0x100u)
			{
				OBJECT(enemy)->mirrored = 0u;
				OBJECT(enemy)->action = 9u;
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
						if ((uint8_t)(OBJECT(enemy)->link >> 24u) == 0u)
							randomize_object_state(seed, enemy);
						else
						{
							compute_entity_sprite_speeds(enemy, &timer, p_speed_x, p_speed_y, &angle, &facing_offset, &seed, &object);
							if (OBJECT(object)->mode == 0u)
								randomize_object_state(seed, enemy);
							else
							{
								object = enemy;
								lookup_sprite_table(object, &seed, &lookup_result, &zero);
								if ((mem_read8(lookup_result + 3u) & 0x20u) == 0u)
									randomize_object_state(seed, enemy);
								else
								{
									OBJECT(enemy)->action = 3u;
									clear_player_state_and_velocities(enemy);
								}
							}
						}
					}
					else if (OBJECT(enemy)->action_time_byte == 0u)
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
	uint32_t facing_direction = 0;

	facing_direction = 0u;
	probe_x_8_15 = 0u;
	if (OBJECT(object)->x >= 0x100u)
		facing_direction = (uint8_t)(facing_direction + 1u);
	OBJECT(object)->step++;
	set_object_direction((uint8_t)facing_direction, object);
	return facing_direction;
}

/* Sets the object's direction and resets eight sub-object animation timers to their initial value. */
void set_object_direction(uint8_t direction, uint32_t object)
{
	OBJECT(object)->mirrored = direction;
	OBJECT(object)->angle = 0x40u;
	OBJECT(object + 0x80u)->angle = 0x40u;
	OBJECT(object + 0x100u)->angle = 0x40u;
	OBJECT(object + 0x180u)->angle = 0x40u;
	OBJECT(object + 0x200u)->angle = 0x40u;
	OBJECT(object + 0x280u)->angle = 0x40u;
	OBJECT(object + 0x300u)->angle = 0x40u;
	OBJECT(object + 0x380u)->angle = 0x40u;
}

/* Generates a random seed and uses it to pick one of two states for the object, setting the state byte
   and clearing velocities. */
void randomize_object_state(uint32_t seed, uint32_t object)
{
	seed = generate_random_seed(seed);
	seed = seed & ~0xF0u;
	if ((uint8_t)seed < 8u)
	{
		OBJECT(object)->mirrored = 0u;
		OBJECT(object)->action = 9u;
		clear_player_state_and_velocities(object);
		return;
	}
	generate_random_object_speed(seed, object);
	OBJECT(object)->action = 4u;
	clear_player_state_and_velocities(object);
}

/* Sets the object to state 2, writes a facing value (positive or negated) into eight offset fields, and
   clears the direction flag. */
void set_object_facing(uint32_t object)
{
	uint16_t angle = 0;

	OBJECT(object)->action = 2u;
	clear_player_state_and_velocities(object);
	OBJECT(object)->animation = 3u;
	OBJECT(object)->animation_flags = 0u;
	angle = 0x40u;
	if (0x40u != OBJECT(object)->angle)
	{
		OBJECT(object)->mirrored = 0u;
		return;
	}
	if (OBJECT(object)->mirrored != 0u)
	{
		angle = (uint16_t)(0u - (angle | (probe_x_8_15 & 0xFF00u)));
		probe_x_8_15 = angle;
	}
	OBJECT(object)->angle = (uint8_t)angle;
	OBJECT(object + 0x80u)->angle = (uint8_t)angle;
	OBJECT(object + 0x100u)->angle = (uint8_t)angle;
	OBJECT(object + 0x180u)->angle = (uint8_t)angle;
	OBJECT(object + 0x200u)->angle = (uint8_t)angle;
	OBJECT(object + 0x280u)->angle = (uint8_t)angle;
	OBJECT(object + 0x300u)->angle = (uint8_t)angle;
	OBJECT(object + 0x380u)->angle = (uint8_t)angle;
	OBJECT(object)->mirrored = 0u;
}

/* Checks whether the entity is near a screen edge to randomize its state, otherwise tests for a sprite
   collision and clears state, generates a random speed, or enters a follow state based on the result. */
void entity_check_screen_and_respond(uint32_t seed, uint32_t entity, uint32_t *p_speed_x, uint32_t *p_screen_x, uint32_t *p_screen_y, uint32_t *p_y_distance, uint32_t *p_facing_offset, uint32_t *p_target_slot)
{
	uint32_t screen_x = *p_screen_x;
	uint32_t facing_offset = *p_facing_offset;
	uint32_t zero = 0, carry = 0, extend = 0;
	uint32_t lookup_result = 0, object = 0;

	carry = check_screen_proximity_four(entity);
	if (carry)
		randomize_object_state(seed, entity);
	else if (OBJECT(entity)->action_time_byte == 0u)
		set_object_facing(entity);
	else
	{
		facing_offset = (uint16_t)second_probe_x_0_15;
		fetch_x_offset_0_7 = facing_offset;
		seed = (uint16_t)((screen_x & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u));
		check_sprite_collision(screen_x, entity, 0u, p_screen_y, p_y_distance, &facing_offset, &seed, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_screen_y;
		if (carry == 0u)
		{
			OBJECT(entity)->mirrored = 0u;
			OBJECT(entity)->action = 9u;
			clear_player_state_and_velocities(entity);
		}
		else if ((uint8_t)screen_x != 3u)
		{
			generate_random_object_speed(seed, entity);
			OBJECT(entity)->action = 4u;
			clear_player_state_and_velocities(entity);
		}
		else
		{
			compute_entity_sprite_speeds(entity, p_speed_x, &screen_x, p_screen_y, p_y_distance, &facing_offset, &seed, &object);
			if (OBJECT(object)->mode == 0u)
				randomize_object_state(seed, entity);
			else
			{
				object = entity;
				lookup_sprite_table(object, &seed, &lookup_result, &zero);
				if ((mem_read8(lookup_result + 3u) & 0x20u) == 0u)
					randomize_object_state(seed, entity);
				else
				{
					OBJECT(entity)->action = 6u;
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
	uint32_t lookup_result = 0, object = 0;
	uint8_t facing_random_bit = 0;
	uint16_t adjusted_timer_low = 0;

	timer_value = (timer_value & ~0xFFFFu) | OBJECT(npc)->x;
	adjusted_timer_low = timer_value;
	timer_value = (timer_value & ~0xFFFFu) | (uint16_t)(adjusted_timer_low - 0x60u);
	probe_x_8_15 = timer_value;
	if (adjusted_timer_low < 0x60u)
		OBJECT(npc)->step++;
	else
	{
		timer_value = (timer_value & ~0xFFFFu) | (uint16_t)(timer_value - 0x20u);
		probe_x_8_15 = timer_value;
		if ((uint16_t)timer_value >= 0x100u)
			OBJECT(npc)->step++;
		else
		{
			carry = check_screen_proximity_four(npc);
			if (carry)
				pick_random_player_action(seed, npc);
			else
			{
				compute_entity_sprite_speeds(npc, &timer_value, p_speed_x, p_speed_y, &speed_z, &sprite, &seed, &object);
				if (OBJECT(object)->mode == 0u)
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
							OBJECT(npc)->action = 5u;
							clear_player_state_and_velocities(npc);
						}
					}
					else if (OBJECT(npc)->action_time_byte == 0u)
						set_object_facing(npc);
					else if (OBJECT(npc)->countdown_byte != 0u)
						OBJECT(npc)->step = 2u;
					else
					{
						generate_random_object_speed(seed, npc);
						OBJECT(npc)->action = 4u;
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
								OBJECT(npc)->action = 5u;
								clear_player_state_and_velocities(npc);
							}
						}
						else if (OBJECT(npc)->action_time_byte == 0u)
							set_object_facing(npc);
						else if (OBJECT(npc)->countdown_byte != 0u)
							OBJECT(npc)->step = 2u;
						else
						{
							generate_random_object_speed(seed, npc);
							OBJECT(npc)->action = 4u;
							clear_player_state_and_velocities(npc);
						}
					}
					else
					{
						carry = find_nearby_sprite_slot(npc);
						if (carry == 0u)
						{
							if (OBJECT(npc)->action_time_byte == 0u)
								set_object_facing(npc);
							else if (OBJECT(npc)->countdown_byte != 0u)
							{
								seed = generate_random_seed(seed);
								if ((seed & 0x10u) == 0u)
								{
									OBJECT(npc)->action = 5u;
									clear_player_state_and_velocities(npc);
								}
								else
									OBJECT(npc)->step++;
							}
							else
							{
								seed = generate_random_object_speed(seed, npc);
								seed = generate_random_seed(seed);
								facing_random_bit = seed & 4u;
								seed = (seed & ~0xFFu) | facing_random_bit;
								if (facing_random_bit == 0u)
									OBJECT(npc)->step = 2u;
								else
								{
									generate_random_object_speed(seed, npc);
									OBJECT(npc)->action = 4u;
									clear_player_state_and_velocities(npc);
								}
							}
						}
						else if ((uint8_t)(OBJECT(npc)->link >> 24u) == 0u)
						{
							if (OBJECT(npc)->countdown_byte != 0u)
								OBJECT(npc)->step = 2u;
							else
							{
								generate_random_object_speed(seed, npc);
								OBJECT(npc)->step++;
							}
						}
						else if (OBJECT(npc)->action_time_byte == 0u)
						{
							OBJECT(npc)->action = 3u;
							clear_player_state_and_velocities(npc);
						}
						else if (OBJECT(npc)->countdown_byte != 0u)
							OBJECT(npc)->step = 2u;
						else
						{
							generate_random_object_speed(seed, npc);
							OBJECT(npc)->step++;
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
	uint32_t rider = 0, shared_object_pointer = 0;
	uint32_t stack = 0;
	uint8_t countdown_byte = 0;

	clamp_object_y_position(enemy);
	stop_enemy_at_screen_edge(enemy);
	countdown_byte = OBJECT(enemy)->countdown_byte;
	OBJECT(enemy)->countdown_byte = countdown_byte - 1u;
	if (countdown_byte != 1u)
		return;
	rider_wave_lock = 1u;
	OBJECT(enemy)->link = (OBJECT(enemy)->link & 0xFFFFFF00u) | 0x1u;
	OBJECT(enemy)->flags &= 0x7Fu;
	OBJECT(enemy + 0x80u)->flags &= 0x7Fu;
	OBJECT(enemy + 0x100u)->flags &= 0x7Fu;
	OBJECT(enemy + 0x180u)->flags &= 0x7Fu;
	OBJECT(enemy + 0x200u)->flags &= 0x7Fu;
	OBJECT(enemy + 0x280u)->flags &= 0x7Fu;
	OBJECT(enemy + 0x300u)->flags &= 0x7Fu;
	OBJECT(enemy + 0x380u)->flags &= 0x7Fu;
	shared_object_pointer = shared_object;
	nearby_player = shared_object_pointer;
	OBJECT(shared_object_pointer)->flags &= 0x7Fu;
	OBJECT(shared_object_pointer + 0x80u)->flags &= 0x7Fu;
	p1_exit_state = 0u;
	p1_exit_step = 4u;
	p2_exit_state = 0u;
	p2_exit_step = 4u;
	p3_exit_state = 0u;
	p3_exit_step = 4u;
	p4_exit_state = 0u;
	p4_exit_step = 4u;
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
	mem_write8(stack + 0x73u, mem_read8(stack + 0x73u) + 1u);
}

/* Activates the rider's sub-objects, spawns its follow-up and boss groups, and sets up its animation
   link and facing direction. */
void init_rider_spawn(uint32_t rider, uint32_t *p_sprite_index, uint32_t *p_count, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_source_data, uint32_t *p_object_slot)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t carry = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;

	if (OBJECT(rider)->flags == 0u)
		return;
	OBJECT(rider)->flags &= 0x7Fu;
	OBJECT(rider + 0x80u)->flags &= 0x7Fu;
	OBJECT(rider + 0x100u)->flags &= 0x7Fu;
	OBJECT(rider + 0x180u)->flags &= 0x7Fu;
	OBJECT(rider + 0x200u)->flags &= 0x7Fu;
	OBJECT(rider + 0x280u)->flags &= 0x7Fu;
	OBJECT(rider)->status = 0x8100u;
	OBJECT(rider + 0x80u)->animations = (OBJECT(rider + 0x80u)->animations & 0xFF00FFFFu) | 0x40000u;
	horse_rider_spawn_followup_group(rider, &ignored, &ignored_2, &ignored_3, p_sprite_attributes, p_source_data, &ignored_4, &ignored_5);
	OBJECT(rider)->sub_step = 0u;
	OBJECT(rider)->state = 3u;
	OBJECT(rider)->counter = 0u;
	OBJECT(rider)->ride_state = 0u;
	count = 0x153u;
	probe_x_8_15 = 0x153u;
	spawn_boss_group_plain(rider, &count, p_count, &ignored_3, p_sprite_attributes, p_source_data, &ignored_6, &ignored_7, &ignored_4, &ignored_5);
	boss_group_spawn_facing_right(rider, &sprite_index, p_sprite_flags, p_sprite_attributes, p_source_data, &ignored_6, &ignored_7, p_object_slot, &ignored_5, &carry);
	sprite_index = IN_PAGE(sprite_index, OBJECT(rider)->kind);
	sprite_index = LINKED(sprite_index, sprite_index & 3u);
	sprite_index = LINKED(sprite_index, (uint16_t)(sprite_index << 1));
	probe_x_8_15 = sprite_index;
	nearby_player = data_0586b4_ADDRESS;
	OBJECT(rider)->x = data_0586b4[(uint16_t)sprite_index / 2u];
	OBJECT(rider)->y = 0x38u;
	OBJECT(rider)->contact_mask &= 0xCFu;
	OBJECT(rider)->contact_mask |= 0x10u;
	*p_sprite_index = sprite_index;
}

/* Stops the enemy at the edge and fills two tile RAM regions with alternating 0 and 0x31 byte patterns. */
void fill_tile_ram_pattern(uint32_t enemy)
{
	uint8_t tile_blank_byte = 0, tile_pattern_byte = 0;
	uint32_t second_tile_cursor = 0, tile_write_cursor = 0;
	uint32_t first_tile_copy = 0, second_tile_copy = 0;

	stop_enemy_at_edge(enemy);
	tile_blank_byte = 0u;
	tile_pattern_byte = 0x31u;
	tile_write_cursor = TILE_RAM + 0x2000u;
	second_tile_cursor = TILE_RAM + 0x1000u;
	do
	{
		io_write8(tile_write_cursor, tile_blank_byte);
		first_tile_copy = second_tile_cursor;
		second_tile_cursor++;
		io_write8(first_tile_copy, tile_blank_byte);
		tile_write_cursor++;
		io_write8(tile_write_cursor, tile_pattern_byte);
		second_tile_copy = second_tile_cursor;
		second_tile_cursor++;
		io_write8(second_tile_copy, tile_pattern_byte);
		tile_write_cursor++;
	} while (tile_write_cursor != TILE_RAM + 0x3000u);
	OBJECT(enemy)->step++;
	nearby_player = tile_write_cursor;
	script_arguments = second_tile_cursor;
	probe_y_0_15 = tile_pattern_byte;
}

/* Stops the enemy's horizontal movement at the screen edge and clears its velocities when it is moving
   left and its vertical position is above a threshold. */
void stop_enemy_at_edge(uint32_t enemy)
{
	stop_enemy_at_screen_edge(enemy);
	if (OBJECT(enemy)->y_speed < 0 && OBJECT(enemy)->y < 0x38u)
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
	OBJECT(enemy)->countdown_byte = 0x60u;
	OBJECT(enemy)->step++;
	OBJECT(enemy)->countdown &= 0xFF00u;
	*p_spawn_data = (*p_spawn_data & 0xFFFF0000u) | (spawn_data & 0xFFFFu);
}

/* Counts down the enemy's timer, stopping it at the edge, and on expiry plays a sound and resets the
   timer to either 0x68 or 0x48 depending on which tick it reached. */
void update_type_minus_77_timer(uint32_t enemy)
{
	uint8_t sound_byte = 0;
	uint8_t countdown_byte = 0;

	stop_enemy_at_edge(enemy);
	countdown_byte = OBJECT(enemy)->countdown_byte;
	OBJECT(enemy)->countdown_byte = countdown_byte - 1u;
	if (countdown_byte != 1u)
		return;
	OBJECT(enemy)->countdown = (OBJECT(enemy)->countdown & 0xFF00u) | ((uint8_t)OBJECT(enemy)->countdown + 1u & 0xFFu);
	if ((uint8_t)OBJECT(enemy)->countdown == 1u)
	{
		sound_byte = 0x37u;
		queue_or_play_sound(sound_byte, 0u);
		OBJECT(enemy)->countdown_byte = 0x68u;
		return;
	}
	sound_byte = 0x38u;
	queue_or_play_sound(sound_byte, 0u);
	OBJECT(enemy)->countdown_byte = 0x48u;
	OBJECT(enemy)->step++;
}

/* Stops the enemy at the screen edge, then when the rider's sub-object is inactive, runs the scroll
   phases for the group. */
void update_rider_group(uint32_t enemy, uint32_t *p_sprite_index, uint32_t *p_result_flags, uint32_t *p_scroll_base, uint32_t *p_x_speed, uint32_t *p_y_speed, uint32_t *p_speed_flags, uint32_t *p_extra_flags, uint32_t *p_handler_type)
{
	uint32_t rider_sub_object = 0;

	stop_enemy_at_edge(enemy);
	rider_sub_object = featured_object;
	nearby_player = rider_sub_object;
	if (mem_read8(rider_sub_object + 2u) != 0u)
		return;
	render_rider_scroll(p_sprite_index, p_result_flags, p_scroll_base, p_x_speed, p_y_speed, p_speed_flags, p_extra_flags, p_handler_type);
	OBJECT(enemy)->step++;
}

/* Activates the rider's sub-objects, copies the palette from a record, sets the facing flags on all
   sprite layers, and activates four rider groups. */
void enable_rider_group(uint32_t enemy, uint32_t *p_sprite_index, uint32_t *p_sprite_count, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_fill_mask, uint32_t *p_source_data, uint32_t *p_first_entry)
{
	uint32_t ignored = 0, record = 0, shared_sprite = 0;

	OBJECT(enemy)->step++;
	OBJECT(enemy)->animation = 0xBu;
	OBJECT(enemy)->animation_flags = 0u;
	OBJECT(enemy)->y = 0x38u;
	record = palette_record_010d9e_ADDRESS;
	copy_palette_from_record(record, p_fill_mask, &ignored, p_first_entry);
	OBJECT(enemy)->flags |= 0x80u;
	OBJECT(enemy + 0x80u)->flags |= 0x80u;
	OBJECT(enemy + 0x100u)->flags |= 0x80u;
	OBJECT(enemy + 0x180u)->flags |= 0x80u;
	OBJECT(enemy + 0x200u)->flags |= 0x80u;
	OBJECT(enemy + 0x280u)->flags |= 0x80u;
	OBJECT(enemy + 0x300u)->flags |= 0x80u;
	OBJECT(enemy + 0x380u)->flags |= 0x80u;
	shared_sprite = shared_object;
	OBJECT(shared_sprite)->flags |= 0x80u;
	OBJECT(shared_sprite + 0x80u)->flags |= 0x80u;
	nearby_player = SPRITE_RAM + 0x1C80u;
	activate_rider_group(p_sprite_index, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_source_data, p_first_entry);
	nearby_player = SPRITE_RAM + 0x1F80u;
	activate_rider_group(p_sprite_index, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_source_data, p_first_entry);
	nearby_player = SPRITE_RAM + 0x2280u;
	activate_rider_group(p_sprite_index, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_source_data, p_first_entry);
	nearby_player = SPRITE_RAM + 0x2580u;
	activate_rider_group(p_sprite_index, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_source_data, p_first_entry);
	screen_flash_hold = 0u;
	rider_wave_lock = 0u;
	boss_phase_armed = 1u;
	OBJECT(enemy)->delay_byte = 0x18u;
}
