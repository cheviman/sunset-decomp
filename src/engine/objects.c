/**
 *    Name:        engine/objects.c
 *    Description: the objects' lists and slots, their states and the dispatch to their handlers
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    09-12-2026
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
	sprite_table_loaded = 0u;
}

/* Loops over every game object slot, dispatches each active one's state handler by type, applies its
   frame data, moves it by velocity, checks screen bounds, and computes sprite positions. */
void tick_all_game_objects(uint32_t scroll_flags, uint32_t map_base, uint32_t *p_frame_value, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_sprite_position, uint32_t *p_tile_data_table)
{
	uint32_t sprite_position = *p_sprite_position;
	uint32_t extra_five = 0, ignored = 0, ignored_2 = 0, object = 0, state_handler_address = 0;

	object = SPRITE_RAM + 0x3880u;
	do
	{
		if (OBJECT(object)->flags != 0u)
		{
			sprite_position = apply_group_speed_offset(sprite_position, object);
			reset_object_timer(object);
			sprite_position = IN_PAGE(sprite_position, OBJECT(object)->kind);
			sprite_position = LINKED(sprite_position, (uint16_t)(int8_t)sprite_position);
			sprite_position = LINKED(sprite_position, (uint16_t)(sprite_position << 2));
			state_handler_address = TABLE32(code_table_015608, (uint32_t)(int16_t)sprite_position);
			sprite_position = IN_PAGE(sprite_position, OBJECT(object)->state);
			sprite_position = LINKED(sprite_position, (uint16_t)(int8_t)sprite_position);
			sprite_position = LINKED(sprite_position, (uint16_t)(sprite_position << 2));
			switch (state_handler_address)
			{
			case dispatch_object_state_ADDRESS:
				dispatch_object_state((uint16_t)sprite_position, object);
				break;
			case dispatch_object_state_handler_b_ADDRESS:
				dispatch_object_state_handler_b((uint16_t)sprite_position, object, &scroll_flags, &map_base, p_tile_index, p_tile_offset, p_tile_line, p_tile_data_table);
				break;
			case dispatch_object_state_handler_c_ADDRESS:
				dispatch_object_state_handler_c((uint16_t)sprite_position, object, &scroll_flags, &map_base, p_tile_index, p_tile_offset, p_tile_line, p_tile_data_table);
				break;
			case dispatch_rider_state_handler_ADDRESS:
				dispatch_rider_state_handler((uint16_t)sprite_position, object, &scroll_flags, &map_base, p_tile_index, p_tile_offset, p_tile_line, p_tile_data_table);
				break;
			case dispatch_type_51_state_handler_ADDRESS:
				dispatch_type_51_state_handler((uint16_t)sprite_position, object, &scroll_flags, &map_base, p_tile_index, p_tile_offset, p_tile_line, p_tile_data_table);
				break;
			case dispatch_projectile_state_handler_ADDRESS:
				dispatch_projectile_state_handler((uint16_t)sprite_position, object, &scroll_flags, &map_base, p_tile_index, p_tile_offset, p_tile_line, p_tile_data_table);
				break;
			}
			apply_object_frame(&scroll_flags, p_frame_value, &map_base, p_tile_index, p_tile_offset, p_tile_line, &extra_five, &object, &ignored, &ignored_2, p_tile_data_table, &state_handler_address);
			apply_subpixel_drift(object);
			check_object_screen_bounds(object);
			sprite_position = compute_sprite_positions(sprite_position, object);
		}
		object += 0x80u;
	} while (object < SPRITE_RAM + 0x3F80u);
	*p_sprite_position = sprite_position;
}

/* Clears bit 0 of the object's flag byte at offset 0x60 and resets the byte at offset 0x31 to 255 when
   that bit is set. */
void reset_object_timer(uint32_t object)
{
	if ((OBJECT(object)->combat & 1u) != 0u)
	{
		OBJECT(object)->combat &= 0x7Eu;
		OBJECT(object)->state = 0xFFu;
	}
}

/* Computes two 16-bit sprite positions by adding base offsets from the object to the screen coordinates
   at offsets 0x50 and 0x54. */
uint32_t compute_sprite_positions(uint32_t combined_position, uint32_t object)
{
	OBJECT(object)->sprite_x = OBJECT(object)->x + OBJECT(object)->sprite_offset_x;
	combined_position = (combined_position & ~0xFFFFu) | OBJECT(object)->y;
	combined_position = (combined_position & ~0xFFFFu) | (uint16_t)(combined_position + OBJECT(object)->sprite_offset_y);
	OBJECT(object)->sprite_y = combined_position;
	OBJECT(object)->box_x = OBJECT(object)->x + OBJECT(object)->box_offset_x;
	combined_position = (combined_position & ~0xFFFFu) | OBJECT(object)->y;
	combined_position = (combined_position & ~0xFFFFu) | (uint16_t)(combined_position + OBJECT(object)->box_offset_y);
	OBJECT(object)->box_y = combined_position;
	return combined_position;
}

/* Moves the object by its velocity when active, accumulating sub-pixel remainders for smooth scrolling. */
void apply_subpixel_drift(uint32_t object)
{
	uint32_t x_subpixel_accumulated = 0, y_subpixel_accumulated = 0;

	if (OBJECT(object)->animation == 1u)
	{
		OBJECT(object)->x_speed += OBJECT(object)->x_acceleration;
		x_subpixel_accumulated = OBJECT(object)->x_fixed + ((uint32_t)OBJECT(object)->x_speed << 8);
		OBJECT(object)->x_fraction = x_subpixel_accumulated;
		OBJECT(object)->x = x_subpixel_accumulated >> 16;
		OBJECT(object)->y_speed += OBJECT(object)->y_acceleration;
		y_subpixel_accumulated = OBJECT(object)->y_fixed + ((uint32_t)OBJECT(object)->y_speed << 8);
		OBJECT(object)->y_fraction = y_subpixel_accumulated;
		OBJECT(object)->y = y_subpixel_accumulated >> 16;
	}
}

/* Resets the object's position and speed to zero when it moves outside the visible screen area. */
void check_object_screen_bounds(uint32_t object)
{
	uint16_t x = 0;

	x = OBJECT(object)->x;
	if (x < 0x60u || x >= 0x1A0u || OBJECT(object)->y >= 0x100u)
	{
		OBJECT(object)->flags = 0u;
		OBJECT(object)->contact_mask = 0u;
		OBJECT(object)->rest_y = 0u;
		OBJECT(object)->sprite_control = 0u;
		OBJECT(object)->draw_order = 0u;
		OBJECT(object)->frame_extra = 0u;
	}
}

/* Reads enemy or object definitions from a ROM table, loading sprite, position, and behaviour data into
   the work RAM object array. */
void load_object_data_from_table(uint32_t table_base, uint32_t *p_count, uint32_t *p_flags, uint32_t *p_data_pointer)
{
	uint32_t data_pointer = *p_data_pointer;
	uint16_t flags = 0;
	uint32_t count = 0, object = 0;
	uint16_t remaining_objects = 0;
	uint32_t flags_halfword = 0;

	count = OBJECT(table_base)->parts;
	count = (uint16_t)(count - 1u);
	object = table_base;
	do
	{
		flags = mem_read16(data_pointer);
		flags_halfword = (((uint32_t)OBJECT(object)->flags << 8u) | OBJECT(object)->contact_mask) | flags;
		OBJECT(object)->flags = (uint8_t)(flags_halfword >> 8u);
		OBJECT(object)->contact_mask = (uint8_t)flags_halfword;
		data_pointer += 2u;
		OBJECT(object)->rest_y = mem_read16(data_pointer);
		data_pointer += 2u;
		OBJECT(object)->health = mem_read16(data_pointer);
		OBJECT(object)->start_health = mem_read16(data_pointer);
		data_pointer += 2u;
		OBJECT(object)->attack = mem_read8(data_pointer);
		data_pointer++;
		flags = (uint16_t)((flags & ~0xFFu) | mem_read8(data_pointer));
		remaining_objects = count - 1u;
		count = remaining_objects;
		data_pointer++;
		object += 0x80u;
	} while (remaining_objects != 0xFFFFu);
	probe_tile_kind_0_15 = count;
	*p_count = count;
	*p_flags = (*p_flags & 0xFFFF0000u) | flags;
	*p_data_pointer = data_pointer;
}

/* Sets the object's facing direction from a table entry selected by a global index, and clears global
   state when a specific flag combination is set. */
void set_object_initial_direction(uint32_t object, uint32_t table)
{
	uint16_t d7 = 0, player_slot_index = 0;
	uint8_t raw_player_count = 0;

	raw_player_count = player_count;
	player_slot_index = raw_player_count;
	if (raw_player_count != 0u)
		player_slot_index--;
	d7 = mem_read16(table + (int16_t)((uint32_t)player_slot_index << 1));
	OBJECT(object)->health = d7;
	OBJECT(object)->start_health = d7;
	if ((OBJECT(object)->combat_detail & 0x40u) != 0u && (OBJECT(object)->combat_detail & 0x80u) != 0u)
	{
		boss_damage_p1 = 0u;
		boss_damage_p2 = 0u;
		boss_damage_p3 = 0u;
		boss_damage_p4 = 0u;
	}
}

/* Stores the entity reference and delegates to the wave spawner to initialise the next batch of enemies
   with their speeds and wave data. */
void initialise_wave_batch(uint32_t entity, uint32_t table_address, uint32_t *p_sub_state, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_object_pointer, uint32_t *p_entity_out, uint32_t *p_wave_data_pointer, uint32_t *p_extend)
{
	uint32_t y_position = *p_y_position;
	uint32_t extend = *p_extend;
	uint32_t ignored = 0, wave_data_pointer = 0;

	*p_entity_out = entity;
	spawn_wave_from_entity(*p_entity_out, p_sub_state, &y_position, p_speed_x, p_speed_y, p_speed_z, &ignored, p_object_pointer, &wave_data_pointer, &table_address, &extend);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
	*p_wave_data_pointer = wave_data_pointer;
	*p_extend = extend;
}

/* Writes the entity's table pointer and direction byte, then advances the wave spawner to spawn the next
   batch of enemies. */
void spawn_wave_from_entity(uint32_t entity, uint32_t *p_sub_state, uint32_t *p_spawn_data, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_index, uint32_t *p_object_pointer, uint32_t *p_wave_data_pointer, uint32_t *p_table_address, uint32_t *p_extend)
{
	uint32_t spawn_data = *p_spawn_data;
	uint32_t extend = *p_extend;

	OBJECT(entity)->source = *p_table_address;
	OBJECT(entity)->wave_delay = mem_read8(*p_table_address + 1u);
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
	uint8_t wave_delay = 0;

	sub_state = 0u;
	probe_x_8_15 = 0u;
	wave_data_pointer = OBJECT(wave_controller)->source;
	if (OBJECT(wave_controller)->wave_delay != 0u)
	{
		wave_delay = OBJECT(wave_controller)->wave_delay;
		carry = wave_delay == 0u;
		extend = carry;
		OBJECT(wave_controller)->wave_delay = wave_delay - 1u;
		if (wave_delay == 1u)
		{
			sub_state = mem_read8(wave_data_pointer);
			probe_x_0_7 = sub_state & 0xFu;
			if ((mem_read8(wave_data_pointer) & 0x80u) == 0u)
			{
				if ((mem_read8(wave_data_pointer) & 0x40u) != 0u)
					wave_data_pointer = mem_read32(wave_data_pointer + 2u);
				if ((mem_read8(wave_data_pointer) & 0x10u) != 0u)
					spawn_wave_backward(wave_controller, wave_data_pointer, &spawn_data, p_speed_x, p_speed_y, p_speed_z, p_wave_index, p_object_pointer, p_table_address, &carry, &extend);
				else
					spawn_wave_forward(wave_controller, wave_data_pointer, &spawn_data, p_speed_x, p_speed_y, p_speed_z, p_wave_index, p_object_pointer, p_table_address, &carry, &extend);
				if (carry == 0u)
					probe_x_0_7 = 0u;
				wave_data_pointer += 8u;
				OBJECT(wave_controller)->wave_delay = mem_read8(wave_data_pointer + 1u);
				OBJECT(wave_controller)->source = wave_data_pointer;
			}
		}
		else
		{
			sub_state = 0u;
			probe_x_0_7 = 0u;
			probe_x_8_15 = 0u;
		}
	}
	else
		probe_x_0_7 = 0xFu;
	*p_sub_state = sub_state;
	*p_spawn_data = (*p_spawn_data & 0xFFFF0000u) | (spawn_data & 0xFFFFu);
	*p_wave_data_pointer = wave_data_pointer;
	*p_extend = extend;
}

/* Spawns a wave of enemies from a wave record, copying each enemy's data into a new object slot and
   setting their initial speeds. */
void spawn_wave_forward(uint32_t enemy_table, uint32_t wave_record, uint32_t *p_enemy_count, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_index, uint32_t *p_object_end, uint32_t *p_last_object, uint32_t *p_wave_spawned, uint32_t *p_extend)
{
	uint16_t enemy_count = (uint16_t)*p_enemy_count;
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint32_t speed_z = *p_speed_z;
	uint32_t wave_index = *p_wave_index;
	uint32_t wave_spawned = *p_wave_spawned;
	uint32_t extend = *p_extend;
	uint16_t enemy_count_per_wave = 0;
	uint32_t last_object = 0, object_end = 0, wave_speed_delta = 0;
	uint32_t stack = 0;
	uint8_t page_index = 0, enemies_remaining = 0;
	uint32_t write_cursor_1 = 0, write_cursor_2 = 0, write_cursor = 0, wave_speed_x = 0, wave_speed_y = 0, wave_speed_z = 0, write_cursor_27 = 0, write_cursor_28 = 0, write_cursor_3 = 0, write_cursor_4 = 0, write_cursor_5 = 0, write_cursor_6 = 0, write_cursor_7 = 0, write_cursor_8 = 0, write_cursor_9 = 0, write_cursor_10 = 0, write_cursor_11 = 0, write_cursor_12 = 0, write_cursor_13 = 0, write_cursor_14 = 0, write_cursor_15 = 0, write_cursor_16 = 0, write_cursor_17 = 0, write_cursor_18 = 0, write_cursor_19 = 0, write_cursor_20 = 0, write_cursor_21 = 0, write_cursor_22 = 0, write_cursor_23 = 0, write_cursor_24 = 0, write_cursor_25 = 0, write_cursor_26 = 0, enemy_group_counter = 0;

	wave_index = IN_PAGE(wave_index, mem_read8(wave_record + 2u));
	wave_index = LINKED(wave_index, wave_index & 0xFu);
	wave_index = LINKED(wave_index, (uint16_t)(wave_index << 3));
	object_end = rom_013FB8[(uint16_t)wave_index / 4u] - 0x80u;
	stack = object_slots[(uint16_t)wave_index / 4u] - 0x80u;
	last_object = 0x15128u;
	enemy_count_per_wave = DATA8(0x15128u + (int16_t)(int8_t)mem_read8(wave_record + 3u));
	wave_index = LINKED(wave_index, enemy_count_per_wave);
	for (;;)
	{
		if ((mem_read8(object_end + 2u) & 1u) != 0u)
		{
			wave_index = LINKED(wave_index, enemy_count_per_wave);
			object_end -= 0x80u;
			if (stack < object_end)
				continue;
			extend = 0u;
			wave_spawned = 0u;
			stage_script_place = object_end;
			second_probe_x_0_15 = enemy_count_per_wave;
			break;
		}
		page_index = wave_index;
		wave_index = IN_PAGE(wave_index, (uint8_t)(page_index - 1u));
		if (page_index != 1u)
		{
			object_end -= 0x80u;
			if (stack < object_end)
				continue;
			extend = 0u;
			wave_spawned = 0u;
			stage_script_place = object_end;
			second_probe_x_0_15 = enemy_count_per_wave;
			break;
		}
		script_arguments = object_end;
		enemy_count = (uint16_t)enemy_count_per_wave;
		probe_tile_number_8_15 = enemy_count;
		speed_z = 0u;
		speed_y = 0u;
		speed_x = 0u;
		do
		{
			wave_index = speed_x;
			write_cursor_1 = object_end + 0x80u - 4u;
			mem_write16(write_cursor_1 + 2u, wave_index);
			mem_write16(write_cursor_1, wave_index >> 16);
			write_cursor_2 = write_cursor_1 - 4u;
			mem_write16(write_cursor_2 + 2u, speed_z);
			mem_write16(write_cursor_2, speed_z >> 16);
			write_cursor = write_cursor_2 - 4u;
			mem_write16(write_cursor + 2u, speed_y);
			mem_write16(write_cursor, speed_y >> 16);
			wave_speed_x = write_cursor - 4u;
			mem_write16(wave_speed_x + 2u, speed_x);
			mem_write16(wave_speed_x, speed_x >> 16);
			wave_speed_y = wave_speed_x - 4u;
			mem_write16(wave_speed_y + 2u, wave_index);
			mem_write16(wave_speed_y, wave_index >> 16);
			wave_speed_z = wave_speed_y - 4u;
			mem_write16(wave_speed_z + 2u, speed_z);
			mem_write16(wave_speed_z, speed_z >> 16);
			write_cursor_27 = wave_speed_z - 4u;
			mem_write16(write_cursor_27 + 2u, speed_y);
			mem_write16(write_cursor_27, speed_y >> 16);
			write_cursor_28 = write_cursor_27 - 4u;
			mem_write16(write_cursor_28 + 2u, speed_x);
			mem_write16(write_cursor_28, speed_x >> 16);
			write_cursor_3 = write_cursor_28 - 4u;
			mem_write16(write_cursor_3 + 2u, wave_index);
			mem_write16(write_cursor_3, wave_index >> 16);
			write_cursor_4 = write_cursor_3 - 4u;
			mem_write16(write_cursor_4 + 2u, speed_z);
			mem_write16(write_cursor_4, speed_z >> 16);
			write_cursor_5 = write_cursor_4 - 4u;
			mem_write16(write_cursor_5 + 2u, speed_y);
			mem_write16(write_cursor_5, speed_y >> 16);
			write_cursor_6 = write_cursor_5 - 4u;
			mem_write16(write_cursor_6 + 2u, speed_x);
			mem_write16(write_cursor_6, speed_x >> 16);
			write_cursor_7 = write_cursor_6 - 4u;
			mem_write16(write_cursor_7 + 2u, wave_index);
			mem_write16(write_cursor_7, wave_index >> 16);
			write_cursor_8 = write_cursor_7 - 4u;
			mem_write16(write_cursor_8 + 2u, speed_z);
			mem_write16(write_cursor_8, speed_z >> 16);
			write_cursor_9 = write_cursor_8 - 4u;
			mem_write16(write_cursor_9 + 2u, speed_y);
			mem_write16(write_cursor_9, speed_y >> 16);
			write_cursor_10 = write_cursor_9 - 4u;
			mem_write16(write_cursor_10 + 2u, speed_x);
			mem_write16(write_cursor_10, speed_x >> 16);
			write_cursor_11 = write_cursor_10 - 4u;
			mem_write16(write_cursor_11 + 2u, wave_index);
			mem_write16(write_cursor_11, wave_index >> 16);
			write_cursor_12 = write_cursor_11 - 4u;
			mem_write16(write_cursor_12 + 2u, speed_z);
			mem_write16(write_cursor_12, speed_z >> 16);
			write_cursor_13 = write_cursor_12 - 4u;
			mem_write16(write_cursor_13 + 2u, speed_y);
			mem_write16(write_cursor_13, speed_y >> 16);
			write_cursor_14 = write_cursor_13 - 4u;
			mem_write16(write_cursor_14 + 2u, speed_x);
			mem_write16(write_cursor_14, speed_x >> 16);
			write_cursor_15 = write_cursor_14 - 4u;
			mem_write16(write_cursor_15 + 2u, wave_index);
			mem_write16(write_cursor_15, wave_index >> 16);
			write_cursor_16 = write_cursor_15 - 4u;
			mem_write16(write_cursor_16 + 2u, speed_z);
			mem_write16(write_cursor_16, speed_z >> 16);
			write_cursor_17 = write_cursor_16 - 4u;
			mem_write16(write_cursor_17 + 2u, speed_y);
			mem_write16(write_cursor_17, speed_y >> 16);
			write_cursor_18 = write_cursor_17 - 4u;
			mem_write16(write_cursor_18 + 2u, speed_x);
			mem_write16(write_cursor_18, speed_x >> 16);
			write_cursor_19 = write_cursor_18 - 4u;
			mem_write16(write_cursor_19 + 2u, wave_index);
			mem_write16(write_cursor_19, wave_index >> 16);
			write_cursor_20 = write_cursor_19 - 4u;
			mem_write16(write_cursor_20 + 2u, speed_z);
			mem_write16(write_cursor_20, speed_z >> 16);
			write_cursor_21 = write_cursor_20 - 4u;
			mem_write16(write_cursor_21 + 2u, speed_y);
			mem_write16(write_cursor_21, speed_y >> 16);
			write_cursor_22 = write_cursor_21 - 4u;
			mem_write16(write_cursor_22 + 2u, speed_x);
			mem_write16(write_cursor_22, speed_x >> 16);
			write_cursor_23 = write_cursor_22 - 4u;
			mem_write16(write_cursor_23 + 2u, wave_index);
			mem_write16(write_cursor_23, wave_index >> 16);
			write_cursor_24 = write_cursor_23 - 4u;
			mem_write16(write_cursor_24 + 2u, speed_z);
			mem_write16(write_cursor_24, speed_z >> 16);
			write_cursor_25 = write_cursor_24 - 4u;
			mem_write16(write_cursor_25 + 2u, speed_y);
			mem_write16(write_cursor_25, speed_y >> 16);
			write_cursor_26 = write_cursor_25 - 4u;
			mem_write16(write_cursor_26 + 2u, speed_x);
			mem_write16(write_cursor_26, speed_x >> 16);
			last_object = write_cursor_26;
			mem_write8(object_end + 2u, 1u);
			mem_write8(object_end + 0x20u, mem_read8(wave_record + 3u));
			mem_write16(object_end + 0x22u, mem_read16(wave_record + 4u));
			mem_write8(object_end + 0x21u, (uint8_t)enemy_count_per_wave);
			if (enemy_count == enemy_count_per_wave)
			{
				wave_speed_delta = mem_read8(wave_record + 6u);
				wave_speed_delta = (uint16_t)(int8_t)wave_speed_delta;
				mem_write32(object_end + 0x50u, ((wave_speed_delta << 16) | (wave_speed_delta >> 16)) + OBJECT(enemy_table)->x_fixed);
				wave_index = mem_read8(wave_record + 7u);
				wave_index = (uint16_t)(int8_t)wave_index;
				wave_index = ((wave_index << 16) | (wave_index >> 16)) + OBJECT(enemy_table)->y_fixed;
				mem_write32(object_end + 0x54u, wave_index);
				last_object = enemy_group_counts_ADDRESS;
				wave_index = IN_PAGE(wave_index, mem_read8(wave_record + 2u));
				wave_index = LINKED(wave_index, wave_index & 0xF0u);
				wave_index = (wave_index & ~0xFFu) | ((uint8_t)wave_index >> 4);
				mem_write8(object_end + 0x2Cu, wave_index);
				if (enemy_group_counts((uint16_t)wave_index) != 0xFFu)
				{
					enemy_group_counter = last_object + (uint16_t)wave_index;
					mem_write8(enemy_group_counter, mem_read8(enemy_group_counter) + 1u);
				}
			}
			enemies_remaining = (uint8_t)enemy_count;
			enemy_count = (uint8_t)(enemies_remaining - 1u);
			object_end += 0x80u;
		} while (enemies_remaining != 1u);
		extend = 0u;
		wave_spawned = 1u;
		stage_script_place = object_end;
		second_probe_x_0_15 = enemy_count_per_wave;
		probe_tile_kind_0_15 = speed_x;
		ground_distance_0_7 = speed_y;
		fetch_x_offset_0_7 = speed_z;
		fetch_x_offset_16_31 = speed_z;
		break;
	}
	*p_enemy_count = (*p_enemy_count & 0xFFFF0000u) | enemy_count;
	*p_speed_x = speed_x;
	*p_speed_y = speed_y;
	*p_speed_z = speed_z;
	*p_wave_index = wave_index;
	*p_object_end = object_end;
	*p_last_object = last_object;
	*p_wave_spawned = wave_spawned;
	*p_extend = extend;
}

/* Spawns a wave of enemies by walking a linked list of pages, filling object slots with enemy data from
   the wave record, and tracking spawn progress. */
void spawn_wave_backward(uint32_t base, uint32_t wave_data, uint32_t *p_count, uint32_t *p_fill_word_first, uint32_t *p_fill_word_second, uint32_t *p_fill_word_third, uint32_t *p_fill_word_fourth, uint32_t *p_object_pointer, uint32_t *p_table_address, uint32_t *p_spawned, uint32_t *p_extend)
{
	uint16_t count = (uint16_t)*p_count;
	uint32_t fill_word_first = *p_fill_word_first;
	uint32_t fill_word_second = *p_fill_word_second;
	uint32_t fill_word_third = *p_fill_word_third;
	uint32_t fill_word_fourth = *p_fill_word_fourth;
	uint32_t spawned = *p_spawned;
	uint32_t extend = *p_extend;
	uint16_t member_count = 0;
	uint32_t object_pointer = 0, table_address = 0, x_offset = 0;
	uint32_t stack = 0;
	uint8_t slot_countdown = 0;
	uint16_t members_left = 0;
	uint32_t fill_cursor = 0, fill_cursor_3 = 0, fill_cursor_4 = 0, fill_cursor_5 = 0, fill_cursor_6 = 0, fill_cursor_7 = 0, fill_cursor_8 = 0, fill_cursor_9 = 0, fill_cursor_10 = 0, fill_cursor_11 = 0, fill_cursor_12 = 0, fill_cursor_13 = 0, fill_cursor_14 = 0, fill_cursor_15 = 0, fill_cursor_16 = 0, fill_cursor_17 = 0, fill_cursor_18 = 0, fill_cursor_19 = 0, fill_cursor_20 = 0, fill_cursor_21 = 0, fill_cursor_22 = 0, fill_cursor_23 = 0, fill_cursor_24 = 0, fill_cursor_25 = 0, fill_cursor_26 = 0, fill_cursor_27 = 0, fill_cursor_28 = 0, fill_cursor_29 = 0, fill_cursor_30 = 0, fill_cursor_31 = 0, fill_cursor_32 = 0, fill_cursor_33 = 0, counter_address = 0;

	fill_word_fourth = IN_PAGE(fill_word_fourth, mem_read8(wave_data + 2u));
	fill_word_fourth = LINKED(fill_word_fourth, fill_word_fourth & 0xFu);
	fill_word_fourth = LINKED(fill_word_fourth, (uint16_t)(fill_word_fourth << 3));
	object_pointer = object_slots[(uint16_t)fill_word_fourth / 4u];
	stack = rom_013FB8[(uint16_t)fill_word_fourth / 4u];
	table_address = 0x15128u;
	member_count = DATA8(0x15128u + (int16_t)(int8_t)mem_read8(wave_data + 3u));
	fill_word_fourth = LINKED(fill_word_fourth, member_count);
	for (;;)
	{
		if ((mem_read8(object_pointer + 2u) & 1u) != 0u)
		{
			fill_word_fourth = LINKED(fill_word_fourth, member_count);
			object_pointer += 0x80u;
			if (object_pointer < stack)
				continue;
			extend = 0u;
			spawned = 0u;
			stage_script_place = object_pointer;
			second_probe_x_0_15 = member_count;
			break;
		}
		slot_countdown = fill_word_fourth;
		fill_word_fourth = IN_PAGE(fill_word_fourth, (uint8_t)(slot_countdown - 1u));
		if (slot_countdown != 1u)
		{
			object_pointer += 0x80u;
			if (object_pointer < stack)
				continue;
			extend = 0u;
			spawned = 0u;
			stage_script_place = object_pointer;
			second_probe_x_0_15 = member_count;
			break;
		}
		count = (uint16_t)(member_count - 1u);
		fill_word_third = 0u;
		fill_word_second = 0u;
		fill_word_first = 0u;
		do
		{
			fill_word_fourth = fill_word_first;
			fill_cursor = object_pointer + 0x80u - 4u;
			mem_write16(fill_cursor + 2u, fill_word_fourth);
			mem_write16(fill_cursor, fill_word_fourth >> 16);
			fill_cursor_3 = fill_cursor - 4u;
			mem_write16(fill_cursor_3 + 2u, fill_word_third);
			mem_write16(fill_cursor_3, fill_word_third >> 16);
			fill_cursor_4 = fill_cursor_3 - 4u;
			mem_write16(fill_cursor_4 + 2u, fill_word_second);
			mem_write16(fill_cursor_4, fill_word_second >> 16);
			fill_cursor_5 = fill_cursor_4 - 4u;
			mem_write16(fill_cursor_5 + 2u, fill_word_first);
			mem_write16(fill_cursor_5, fill_word_first >> 16);
			fill_cursor_6 = fill_cursor_5 - 4u;
			mem_write16(fill_cursor_6 + 2u, fill_word_fourth);
			mem_write16(fill_cursor_6, fill_word_fourth >> 16);
			fill_cursor_7 = fill_cursor_6 - 4u;
			mem_write16(fill_cursor_7 + 2u, fill_word_third);
			mem_write16(fill_cursor_7, fill_word_third >> 16);
			fill_cursor_8 = fill_cursor_7 - 4u;
			mem_write16(fill_cursor_8 + 2u, fill_word_second);
			mem_write16(fill_cursor_8, fill_word_second >> 16);
			fill_cursor_9 = fill_cursor_8 - 4u;
			mem_write16(fill_cursor_9 + 2u, fill_word_first);
			mem_write16(fill_cursor_9, fill_word_first >> 16);
			fill_cursor_10 = fill_cursor_9 - 4u;
			mem_write16(fill_cursor_10 + 2u, fill_word_fourth);
			mem_write16(fill_cursor_10, fill_word_fourth >> 16);
			fill_cursor_11 = fill_cursor_10 - 4u;
			mem_write16(fill_cursor_11 + 2u, fill_word_third);
			mem_write16(fill_cursor_11, fill_word_third >> 16);
			fill_cursor_12 = fill_cursor_11 - 4u;
			mem_write16(fill_cursor_12 + 2u, fill_word_second);
			mem_write16(fill_cursor_12, fill_word_second >> 16);
			fill_cursor_13 = fill_cursor_12 - 4u;
			mem_write16(fill_cursor_13 + 2u, fill_word_first);
			mem_write16(fill_cursor_13, fill_word_first >> 16);
			fill_cursor_14 = fill_cursor_13 - 4u;
			mem_write16(fill_cursor_14 + 2u, fill_word_fourth);
			mem_write16(fill_cursor_14, fill_word_fourth >> 16);
			fill_cursor_15 = fill_cursor_14 - 4u;
			mem_write16(fill_cursor_15 + 2u, fill_word_third);
			mem_write16(fill_cursor_15, fill_word_third >> 16);
			fill_cursor_16 = fill_cursor_15 - 4u;
			mem_write16(fill_cursor_16 + 2u, fill_word_second);
			mem_write16(fill_cursor_16, fill_word_second >> 16);
			fill_cursor_17 = fill_cursor_16 - 4u;
			mem_write16(fill_cursor_17 + 2u, fill_word_first);
			mem_write16(fill_cursor_17, fill_word_first >> 16);
			fill_cursor_18 = fill_cursor_17 - 4u;
			mem_write16(fill_cursor_18 + 2u, fill_word_fourth);
			mem_write16(fill_cursor_18, fill_word_fourth >> 16);
			fill_cursor_19 = fill_cursor_18 - 4u;
			mem_write16(fill_cursor_19 + 2u, fill_word_third);
			mem_write16(fill_cursor_19, fill_word_third >> 16);
			fill_cursor_20 = fill_cursor_19 - 4u;
			mem_write16(fill_cursor_20 + 2u, fill_word_second);
			mem_write16(fill_cursor_20, fill_word_second >> 16);
			fill_cursor_21 = fill_cursor_20 - 4u;
			mem_write16(fill_cursor_21 + 2u, fill_word_first);
			mem_write16(fill_cursor_21, fill_word_first >> 16);
			fill_cursor_22 = fill_cursor_21 - 4u;
			mem_write16(fill_cursor_22 + 2u, fill_word_fourth);
			mem_write16(fill_cursor_22, fill_word_fourth >> 16);
			fill_cursor_23 = fill_cursor_22 - 4u;
			mem_write16(fill_cursor_23 + 2u, fill_word_third);
			mem_write16(fill_cursor_23, fill_word_third >> 16);
			fill_cursor_24 = fill_cursor_23 - 4u;
			mem_write16(fill_cursor_24 + 2u, fill_word_second);
			mem_write16(fill_cursor_24, fill_word_second >> 16);
			fill_cursor_25 = fill_cursor_24 - 4u;
			mem_write16(fill_cursor_25 + 2u, fill_word_first);
			mem_write16(fill_cursor_25, fill_word_first >> 16);
			fill_cursor_26 = fill_cursor_25 - 4u;
			mem_write16(fill_cursor_26 + 2u, fill_word_fourth);
			mem_write16(fill_cursor_26, fill_word_fourth >> 16);
			fill_cursor_27 = fill_cursor_26 - 4u;
			mem_write16(fill_cursor_27 + 2u, fill_word_third);
			mem_write16(fill_cursor_27, fill_word_third >> 16);
			fill_cursor_28 = fill_cursor_27 - 4u;
			mem_write16(fill_cursor_28 + 2u, fill_word_second);
			mem_write16(fill_cursor_28, fill_word_second >> 16);
			fill_cursor_29 = fill_cursor_28 - 4u;
			mem_write16(fill_cursor_29 + 2u, fill_word_first);
			mem_write16(fill_cursor_29, fill_word_first >> 16);
			fill_cursor_30 = fill_cursor_29 - 4u;
			mem_write16(fill_cursor_30 + 2u, fill_word_fourth);
			mem_write16(fill_cursor_30, fill_word_fourth >> 16);
			fill_cursor_31 = fill_cursor_30 - 4u;
			mem_write16(fill_cursor_31 + 2u, fill_word_third);
			mem_write16(fill_cursor_31, fill_word_third >> 16);
			fill_cursor_32 = fill_cursor_31 - 4u;
			mem_write16(fill_cursor_32 + 2u, fill_word_second);
			mem_write16(fill_cursor_32, fill_word_second >> 16);
			fill_cursor_33 = fill_cursor_32 - 4u;
			mem_write16(fill_cursor_33 + 2u, fill_word_first);
			mem_write16(fill_cursor_33, fill_word_first >> 16);
			table_address = fill_cursor_33;
			mem_write8(object_pointer + 2u, 1u);
			mem_write8(object_pointer + 0x20u, mem_read8(wave_data + 3u));
			mem_write16(object_pointer + 0x22u, mem_read16(wave_data + 4u));
			mem_write8(object_pointer + 0x21u, (uint8_t)member_count);
			if ((uint8_t)count == 0u)
			{
				x_offset = mem_read8(wave_data + 6u);
				x_offset = (uint16_t)(int8_t)x_offset;
				mem_write32(object_pointer + 0x50u, ((x_offset << 16) | (x_offset >> 16)) + OBJECT(base)->x_fixed);
				fill_word_fourth = mem_read8(wave_data + 7u);
				fill_word_fourth = (uint16_t)(int8_t)fill_word_fourth;
				fill_word_fourth = ((fill_word_fourth << 16) | (fill_word_fourth >> 16)) + OBJECT(base)->y_fixed;
				mem_write32(object_pointer + 0x54u, fill_word_fourth);
				table_address = enemy_group_counts_ADDRESS;
				fill_word_fourth = IN_PAGE(fill_word_fourth, mem_read8(wave_data + 2u));
				fill_word_fourth = LINKED(fill_word_fourth, fill_word_fourth & 0xF0u);
				fill_word_fourth = (fill_word_fourth & ~0xFFu) | ((uint8_t)fill_word_fourth >> 4);
				mem_write8(object_pointer + 0x2Cu, fill_word_fourth);
				if (enemy_group_counts((uint16_t)fill_word_fourth) != 0xFFu)
				{
					counter_address = table_address + (uint16_t)fill_word_fourth;
					mem_write8(counter_address, mem_read8(counter_address) + 1u);
				}
			}
			members_left = count - 1u;
			count = members_left;
			object_pointer -= 0x80u;
		} while (members_left != 0xFFFFu);
		script_arguments = object_pointer + 0x80u;
		extend = 0u;
		spawned = 1u;
		stage_script_place = object_pointer;
		second_probe_x_0_15 = member_count;
		probe_tile_number_8_15 = count;
		probe_tile_kind_0_15 = fill_word_first;
		ground_distance_0_7 = fill_word_second;
		fetch_x_offset_0_7 = fill_word_third;
		fetch_x_offset_16_31 = fill_word_third;
		break;
	}
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_fill_word_first = fill_word_first;
	*p_fill_word_second = fill_word_second;
	*p_fill_word_third = fill_word_third;
	*p_fill_word_fourth = fill_word_fourth;
	*p_object_pointer = object_pointer;
	*p_table_address = table_address;
	*p_spawned = spawned;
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
	uint16_t health = 0, health_2 = 0, health_3 = 0, health_4 = 0, health_5 = 0;

	OBJECT(entity)->combat &= ~2u;
	if (boss_death_cleanup == 0u || (OBJECT(entity)->combat_detail & 0x20u) != 0u || OBJECT(entity)->health == 0xFFFFu || (OBJECT(entity)->combat & 0x40u) == 0u)
	{
		if ((OBJECT(entity)->combat & 1u) == 0u)
			tick_entity_spawn_timer(entity, &timer_count, p_spawn_ready, p_spawn_index, &sub_entity_flags);
		else if (OBJECT(entity)->health == 0xFFFFu)
		{
			OBJECT(entity)->combat &= ~1u;
			if ((OBJECT(entity)->combat & 0x40u) != 0u)
			{
				sound_byte = 0x4Fu;
				queue_or_play_sound(sound_byte, 0u);
			}
		}
		else
		{
			OBJECT(entity)->combat &= ~1u;
			if ((OBJECT(entity)->combat_detail & 0x40u) != 0u)
			{
				if (player_count >= 4u)
				{
					sub_entity_flags = (sub_entity_flags & ~0xFFFFu) | 0xAu;
					fetch_x_offset_0_7 = sub_entity_flags;
					sub_entity_flags = (sub_entity_flags & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
					apply_entity_velocity((uint16_t)sub_entity_flags, entity);
					health = OBJECT(entity)->health;
					OBJECT(entity)->health = health - sub_entity_flags;
					if (health <= (uint16_t)sub_entity_flags)
					{
						OBJECT(entity)->combat &= 0x3Fu;
						OBJECT(entity)->flags |= 8u;
						OBJECT(entity)->state = 0xFFu;
						tick_entity_spawn_timer(entity, &timer_count, p_spawn_ready, p_spawn_index, &sub_entity_flags);
						push_wave_command(0u, entity);
					}
					else
					{
						OBJECT(entity)->combat |= 2u;
						if ((OBJECT(entity)->combat_detail & 0x80u) != 0u)
						{
							sound_byte = 0x52u;
							queue_or_play_sound(sound_byte, 0u);
						}
						object = entity;
						send_sprite_attribute_byte(object);
						if ((OBJECT(entity)->combat_detail & 0x10u) == 0u)
						{
							timer_count = reset_entity_animation(entity);
							OBJECT(entity)->colour_hold = 2u;
						}
					}
				}
				else if (player_count >= 3u)
				{
					sub_entity_flags = (sub_entity_flags & ~0xFFFFu) | 0xBu;
					fetch_x_offset_0_7 = sub_entity_flags;
					sub_entity_flags = (sub_entity_flags & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
					apply_entity_velocity((uint16_t)sub_entity_flags, entity);
					health_2 = OBJECT(entity)->health;
					OBJECT(entity)->health = health_2 - sub_entity_flags;
					if (health_2 <= (uint16_t)sub_entity_flags)
					{
						OBJECT(entity)->combat &= 0x3Fu;
						OBJECT(entity)->flags |= 8u;
						OBJECT(entity)->state = 0xFFu;
						tick_entity_spawn_timer(entity, &timer_count, p_spawn_ready, p_spawn_index, &sub_entity_flags);
						push_wave_command(0u, entity);
					}
					else
					{
						OBJECT(entity)->combat |= 2u;
						if ((OBJECT(entity)->combat_detail & 0x80u) != 0u)
						{
							sound_byte = 0x52u;
							queue_or_play_sound(sound_byte, 0u);
						}
						object = entity;
						send_sprite_attribute_byte(object);
						if ((OBJECT(entity)->combat_detail & 0x10u) == 0u)
						{
							timer_count = reset_entity_animation(entity);
							OBJECT(entity)->colour_hold = 2u;
						}
					}
				}
				else if (player_count >= 2u)
				{
					sub_entity_flags = (sub_entity_flags & ~0xFFFFu) | 0xCu;
					fetch_x_offset_0_7 = sub_entity_flags;
					sub_entity_flags = (sub_entity_flags & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
					apply_entity_velocity((uint16_t)sub_entity_flags, entity);
					health_3 = OBJECT(entity)->health;
					OBJECT(entity)->health = health_3 - sub_entity_flags;
					if (health_3 <= (uint16_t)sub_entity_flags)
					{
						OBJECT(entity)->combat &= 0x3Fu;
						OBJECT(entity)->flags |= 8u;
						OBJECT(entity)->state = 0xFFu;
						tick_entity_spawn_timer(entity, &timer_count, p_spawn_ready, p_spawn_index, &sub_entity_flags);
						push_wave_command(0u, entity);
					}
					else
					{
						OBJECT(entity)->combat |= 2u;
						if ((OBJECT(entity)->combat_detail & 0x80u) != 0u)
						{
							sound_byte = 0x52u;
							queue_or_play_sound(sound_byte, 0u);
						}
						object = entity;
						send_sprite_attribute_byte(object);
						if ((OBJECT(entity)->combat_detail & 0x10u) == 0u)
						{
							timer_count = reset_entity_animation(entity);
							OBJECT(entity)->colour_hold = 2u;
						}
					}
				}
				else
				{
					sub_entity_flags = (sub_entity_flags & ~0xFFFFu) | 0x10u;
					fetch_x_offset_0_7 = sub_entity_flags;
					sub_entity_flags = (sub_entity_flags & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
					apply_entity_velocity((uint16_t)sub_entity_flags, entity);
					health_4 = OBJECT(entity)->health;
					OBJECT(entity)->health = health_4 - sub_entity_flags;
					if (health_4 <= (uint16_t)sub_entity_flags)
					{
						OBJECT(entity)->combat &= 0x3Fu;
						OBJECT(entity)->flags |= 8u;
						OBJECT(entity)->state = 0xFFu;
						tick_entity_spawn_timer(entity, &timer_count, p_spawn_ready, p_spawn_index, &sub_entity_flags);
						push_wave_command(0u, entity);
					}
					else
					{
						OBJECT(entity)->combat |= 2u;
						if ((OBJECT(entity)->combat_detail & 0x80u) != 0u)
						{
							sound_byte = 0x52u;
							queue_or_play_sound(sound_byte, 0u);
						}
						object = entity;
						send_sprite_attribute_byte(object);
						if ((OBJECT(entity)->combat_detail & 0x10u) == 0u)
						{
							timer_count = reset_entity_animation(entity);
							OBJECT(entity)->colour_hold = 2u;
						}
					}
				}
			}
			else
			{
				health_5 = OBJECT(entity)->health;
				OBJECT(entity)->health = health_5 - 2u;
				if (health_5 <= 2u)
				{
					OBJECT(entity)->combat &= 0x3Fu;
					OBJECT(entity)->flags |= 8u;
					OBJECT(entity)->state = 0xFFu;
					tick_entity_spawn_timer(entity, &timer_count, p_spawn_ready, p_spawn_index, &sub_entity_flags);
					push_wave_command(0u, entity);
				}
				else
				{
					OBJECT(entity)->combat |= 2u;
					if ((OBJECT(entity)->combat_detail & 0x80u) != 0u)
					{
						sound_byte = 0x52u;
						queue_or_play_sound(sound_byte, 0u);
					}
					object = entity;
					send_sprite_attribute_byte(object);
					if ((OBJECT(entity)->combat_detail & 0x10u) == 0u)
					{
						timer_count = reset_entity_animation(entity);
						OBJECT(entity)->colour_hold = 2u;
					}
				}
			}
		}
	}
	else
	{
		OBJECT(entity)->combat &= 0x3Eu;
		OBJECT(entity)->flags |= 8u;
		OBJECT(entity)->state = 0xFFu;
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
	fetch_x_offset_0_7 = y_position;
	y_position_2 = (uint16_t)tile_number;
	probe_tile_number_8_15 = tile_number;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, &y_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry && (uint8_t)probe_tile_kind_0_15 == 3u)
		OBJECT(enemy)->x_speed = 0;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* While the proximity-check flag is set, checks vertical proximity against four sprite zones, clears the
   flag or enters a special state, and increments a timer byte. */
void check_vertical_proximity_with_timer(uint32_t object, uint32_t *p_vertical_distance, uint32_t *p_extend)
{
	uint32_t vertical_distance = *p_vertical_distance;
	uint32_t extend = *p_extend;
	uint32_t carry = 0;
	uint8_t step = 0;

	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		check_vertical_proximity_four_zones(object, &vertical_distance, &carry, &extend);
		if (carry == 0u)
		{
			OBJECT(object)->animation_flags &= ~4u;
			OBJECT(object + 0x80u)->animation_flags &= ~4u;
		}
		else
		{
			OBJECT(object)->animation = 0x1Bu;
			OBJECT(object)->animation_flags = 0u;
		}
		step = OBJECT(object)->step;
		carry = (uint8_t)(step + 1u) < step;
		extend = carry;
		OBJECT(object)->step = step + 1u;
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

	if (OBJECT(object)->animation != 0x1Bu)
	{
		check_vertical_proximity_four_zones(object, &vertical_distance, &carry, &extend);
		if (carry)
		{
			OBJECT(object)->animation = 0x1Bu;
			OBJECT(object)->animation_flags = 0u;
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

	nearby_player = SPRITE_RAM + 0x1C80u;
	other_object = SPRITE_RAM + 0x1C80u;
	check_object_vertical_proximity(object, other_object, &vertical_distance, &carry, &extend);
	if (carry == 0u)
	{
		nearby_player = SPRITE_RAM + 0x1F80u;
		other_object = SPRITE_RAM + 0x1F80u;
		check_object_vertical_proximity(object, other_object, &vertical_distance, &carry, &extend);
		if (carry == 0u)
		{
			nearby_player = SPRITE_RAM + 0x2280u;
			other_object = SPRITE_RAM + 0x2280u;
			check_object_vertical_proximity(object, other_object, &vertical_distance, &carry, &extend);
			if (carry == 0u)
			{
				nearby_player = SPRITE_RAM + 0x2580u;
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
	uint16_t y = 0;

	carry = 0u;
	if (OBJECT(other_object)->flags != 0u)
	{
		vertical_distance = (uint16_t)(OBJECT(object)->x - OBJECT(other_object)->x);
		carry = (uint16_t)(vertical_distance + 0x18u) < vertical_distance;
		extend = carry;
		vertical_distance += 0x18u;
		fetch_x_offset_0_7 = vertical_distance;
		carry = vertical_distance < 0x30u;
		if (vertical_distance < 0x30u)
		{
			vertical_distance = OBJECT(object)->y;
			y = OBJECT(other_object)->y;
			carry = vertical_distance < y;
			extend = carry;
			vertical_distance -= y;
			fetch_x_offset_0_7 = vertical_distance;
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
	if (OBJECT(object + 0x80u)->action_time != 0u)
	{
		nearby_player = SPRITE_RAM + 0x1C80u;
		other_object = SPRITE_RAM + 0x1C80u;
		check_object_horizontal_proximity(object, other_object, &horizontal_distance, &carry);
		if (carry == 0u)
		{
			nearby_player = SPRITE_RAM + 0x1F80u;
			other_object = SPRITE_RAM + 0x1F80u;
			check_object_horizontal_proximity(object, other_object, &horizontal_distance, &carry);
			if (carry == 0u)
			{
				nearby_player = SPRITE_RAM + 0x2280u;
				other_object = SPRITE_RAM + 0x2280u;
				check_object_horizontal_proximity(object, other_object, &horizontal_distance, &carry);
				if (carry == 0u)
				{
					nearby_player = SPRITE_RAM + 0x2580u;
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
void check_object_horizontal_proximity(uint32_t object, uint32_t other_object, uint32_t *p_horizontal_distance, uint32_t *p_in_proximity)
{
	uint16_t horizontal_distance = (uint16_t)*p_horizontal_distance;
	uint32_t in_proximity = *p_in_proximity;
	uint8_t mirrored = 0;
	uint16_t vertical_distance = 0;

	in_proximity = 0u;
	if (OBJECT(other_object)->flags != 0u && (OBJECT(other_object)->combat & 0x80u) != 0u)
	{
		horizontal_distance = (uint16_t)(OBJECT(object)->x - OBJECT(other_object)->x + 0x24u);
		fetch_x_offset_0_7 = horizontal_distance;
		in_proximity = horizontal_distance < 0x48u;
		if (horizontal_distance < 0x48u)
		{
			vertical_distance = (uint16_t)(OBJECT(object)->y - OBJECT(other_object)->y + 0x18u);
			in_proximity = vertical_distance < 0x30u;
			if (vertical_distance < 0x30u)
			{
				mirrored = 0u;
				if (horizontal_distance >= 0x24u)
					mirrored++;
				OBJECT(object)->mirrored = mirrored;
				in_proximity = 1u;
			}
		}
	}
	*p_horizontal_distance = (*p_horizontal_distance & 0xFFFF0000u) | horizontal_distance;
	*p_in_proximity = in_proximity;
}

/* Finds a free sprite slot for the object, using a global flag or the object's field to decide whether
   to pick one directly or scan the four slots. */
void find_free_sprite_slot(uint32_t object, uint32_t *p_slot_index, uint32_t *p_slot_offset, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	if ((section_flags & 0x80u) != 0u || OBJECT(object + 0x80u)->action_time == 0u)
		carry = 1u;
	else
		select_next_sprite_slot(p_slot_index, p_slot_offset, &carry);
	*p_carry = carry;
}

/* Checks four sprite slots for a free one and picks the first available, returning its index and offset. */
void select_next_sprite_slot(uint32_t *p_slot_index, uint32_t *p_slot_offset, uint32_t *p_no_free_sprite_slot)
{
	uint32_t no_free_sprite_slot = *p_no_free_sprite_slot;
	uint8_t flag_value = 0;
	uint32_t other_object = 0, slot_index = 0, slot_offset = 0;

	slot_index = 0u;
	fetch_x_offset_0_7 = 0u;
	fetch_x_offset_16_31 = 0u;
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
	nearby_player = SPRITE_RAM + 0x2580u;
	other_object = SPRITE_RAM + 0x2580u;
	set_object_proximity_flag((uint8_t)slot_offset, other_object);
	slot_offset = generate_random_seed(slot_offset);
	slot_offset = LINKED(slot_offset, (uint16_t)slot_offset >> 5);
	slot_offset = LINKED(slot_offset, slot_offset & 3u);
	if ((fetch_x_offset_0_7 & 0xFFu & shl32(1u, (int)((uint8_t)slot_offset))) != 0u)
	{
		slot_offset = LINKED(slot_offset, (uint16_t)(slot_offset << 2));
		nearby_player = ram_addresses_01e910[(uint16_t)slot_offset / 4u];
		no_free_sprite_slot = 1u;
	}
	else
	{
		slot_offset = 0u;
		no_free_sprite_slot = fetch_x_offset_0_7 & 1u;
		slot_index = (uint8_t)fetch_x_offset_0_7 >> 1;
		fetch_x_offset_0_7 = slot_index;
		if (no_free_sprite_slot)
		{
			slot_offset = LINKED(slot_offset, (uint16_t)(slot_offset << 2));
			nearby_player = ram_addresses_01e910[(uint16_t)slot_offset / 4u];
			no_free_sprite_slot = 1u;
		}
		else
		{
			slot_offset = (uint8_t)(slot_offset + 1u);
			no_free_sprite_slot = slot_index & 1u;
			slot_index = slot_index >> 1;
			fetch_x_offset_0_7 = slot_index;
			if (no_free_sprite_slot)
			{
				slot_offset = LINKED(slot_offset, (uint16_t)(slot_offset << 2));
				nearby_player = ram_addresses_01e910[(uint16_t)slot_offset / 4u];
				no_free_sprite_slot = 1u;
			}
			else
			{
				slot_offset = (uint8_t)(slot_offset + 1u);
				no_free_sprite_slot = slot_index & 1u;
				slot_index = slot_index >> 1;
				fetch_x_offset_0_7 = slot_index;
				if (no_free_sprite_slot)
				{
					slot_offset = LINKED(slot_offset, (uint16_t)(slot_offset << 2));
					nearby_player = ram_addresses_01e910[(uint16_t)slot_offset / 4u];
					no_free_sprite_slot = 1u;
				}
				else
				{
					slot_offset = (uint8_t)(slot_offset + 1u);
					no_free_sprite_slot = slot_index & 1u;
					fetch_x_offset_0_7 = slot_index >> 1;
					if (no_free_sprite_slot)
					{
						slot_offset = LINKED(slot_offset, (uint16_t)(slot_offset << 2));
						nearby_player = ram_addresses_01e910[(uint16_t)slot_offset / 4u];
						no_free_sprite_slot = 1u;
					}
				}
			}
		}
	}
	*p_slot_index = slot_index;
	*p_slot_offset = slot_offset;
	*p_no_free_sprite_slot = no_free_sprite_slot;
}

/* Sets a flag on another object when it is active and within proximity. */
void set_object_proximity_flag(uint8_t flag_value, uint32_t other_object)
{
	if (OBJECT(other_object)->flags != 0u && (OBJECT(other_object)->combat & 0x80u) != 0u)
		fetch_x_offset_0_7 = (uint8_t)(fetch_x_offset_0_7 | flag_value);
}

/* Generates a random seed, masks it, and writes the result as the object's sprite attribute byte. */
uint32_t randomize_sprite_attribute(uint32_t seed, uint32_t object)
{
	seed = generate_random_seed(seed);
	seed = seed & ~0xCFu;
	seed = (seed & ~0xFFu) | (uint8_t)(seed + 0x10u);
	OBJECT(object)->wait = seed;
	return seed;
}

/* Checks whether the screen scroll position is within the valid range for gameplay. */
uint32_t check_screen_scroll_position(void)
{
	uint32_t carry = 0;

	if (second_loop != 0u || stage_number != 0u)
	{
		carry = 0u;
		return carry;
	}
	carry = layer_a_progress < 0x600u;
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
	if ((uint8_t)(OBJECT(player)->link >> 8u) != 2u)
	{
		table_address = 0x1E9B6u;
		if ((uint8_t)(OBJECT(player)->link >> 8u) != 3u)
		{
			table_address = 0x1E9BEu;
			if (stage_number != 2u)
			{
				table_address = 0x1E9A6u;
				if ((OBJECT(player)->contact_mask & 0x20u) != 0u)
					table_address = child_script_01e99e_ADDRESS;
			}
		}
	}
	initialise_wave_batch(player, table_address, &ignored, &y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_extend, &extend);
	*p_entity_result = probe_x_0_7 & 0xFFu;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Decrements the rider's box timer, then runs the box handler with its table and code table for
   collision and movement. */
void rider_run_box_handler(uint32_t rider, uint32_t *p_speed, uint32_t *p_direction, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint32_t direction = *p_direction;
	uint32_t position_data = 0;

	if (OBJECT(rider + 0x80u)->action_time != 0u)
		OBJECT(rider + 0x80u)->action_time--;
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
	uint16_t local_x_offset = 0;
	uint32_t jump_target = 0;

	x_position = (x_position & ~0xFFFFu) | mem_read16(position_data);
	probe_x_8_15 = x_position;
	position_data += 2u;
	probe_y_0_15 = mem_read16(position_data);
	position_data += 2u;
	local_x_offset = mem_read16(position_data);
	second_probe_x_0_15 = local_x_offset;
	tile_data = (tile_data & ~0xFFFFu) | mem_read16(position_data + 2u);
	probe_tile_number_8_15 = tile_data;
	if (OBJECT(rider)->mirrored != 0u)
		second_probe_x_0_15 = (uint16_t)(0u - local_x_offset);
	jump_target = mem_read32(*p_handler_table + (uint16_t)((uint32_t)OBJECT(rider)->action << 2));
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
	uint32_t landing_random_seed = 0, left_caller = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position_2 = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_map_animations(x_position, y_position_2, y_position, rider, &collision_tile, p_y_distance, &updated_y, &landing_random_seed, p_target_object);
		if (OBJECT(rider)->step != 0u)
		{
			updated_y = (uint16_t)second_probe_x_0_15;
			fetch_x_offset_0_7 = updated_y;
			y_position_3 = (uint16_t)((y_position & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u));
			check_sprite_collision(y_position, rider, 0u, &collision_tile, p_y_distance, &updated_y, &y_position_3, p_target_object, &carry, &extend);
			probe_tile_kind_0_15 = collision_tile;
			if (carry || (uint8_t)probe_tile_kind_0_15 == 1u || (uint8_t)probe_tile_kind_0_15 == 2u)
			{
				if ((uint8_t)probe_tile_kind_0_15 == 6u || (uint8_t)probe_tile_kind_0_15 == 3u)
				{
					OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
					recheck_y = (uint16_t)(probe_y_0_15 & 0xFFFFu);
					x_position_2 = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
					y_position = (y_position & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
					check_enemy_platform_landing(x_position, recheck_y, x_position_2, y_position, rider, &collision_tile, p_y_distance, &updated_y, p_target_object);
				}
				else
				{
					updated_y = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
					fetch_x_offset_0_7 = updated_y;
					y_position_3 = (uint16_t)probe_y_0_15;
					check_sprite_collision(y_position, rider, 0u, &collision_tile, p_y_distance, &updated_y, &y_position_3, p_target_object, &carry, &extend);
					probe_tile_kind_0_15 = collision_tile;
					if (carry == 0u)
						reset_object_state_to_seven(rider);
					else
					{
						collision_tile = (collision_tile & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
						apply_offset_to_position((uint8_t)collision_tile, rider, *p_target_object);
						OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						check_horizontal_proximity_four_zones(rider, &updated_y, &carry);
						if (carry)
							check_ledge_and_set_state((uint8_t)x_position, y_position, rider, &collision_tile, p_y_distance, &updated_y, p_target_object);
						else
						{
							switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
							{
							case 5:
								reset_object_state_to_seven(rider);
								break;
							case 3:
								x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
								recheck_y = (uint16_t)(probe_y_0_15 & 0xFFFFu);
								x_position_2 = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
								y_position = (y_position & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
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
			landing_random_seed = randomize_sprite_attribute(landing_random_seed, rider);
			OBJECT(rider)->step++;
			OBJECT(rider)->animation = 2u;
			OBJECT(rider)->animation_flags = 0u;
			landing_random_seed = generate_random_seed(landing_random_seed);
			OBJECT(rider)->wait = ((uint8_t)landing_random_seed >> 4) + 8u;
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
	uint32_t no_ledge_ahead = 0;

	check_ledge_ahead(x_position, tile_number, object, p_collision_tile, p_y_distance, &x_position_result, p_target_slot, &no_ledge_ahead);
	if (no_ledge_ahead == 0u)
	{
		OBJECT(object)->mirrored ^= 1u;
		OBJECT(object)->action = 5u;
		clear_player_state_and_velocities(object);
	}
	else
	{
		OBJECT(object)->action = 0x18u;
		clear_player_state_and_velocities(object);
	}
	*p_x_position_result = (*p_x_position_result & 0xFFFF0000u) | (x_position_result & 0xFFFFu);
}

/* Sets the object's state byte to seven and clears its state counter and all velocities. */
void reset_object_state_to_seven(uint32_t object)
{
	OBJECT(object)->action = 7u;
	clear_player_state_and_velocities(object);
}

/* Sets the player's state byte to 6 and resets the state counter and velocities. */
void set_player_state_six(uint32_t player)
{
	OBJECT(player)->action = 6u;
	clear_player_state_and_velocities(player);
}

/* Checks whether the enemy lands on a platform or wall, and transitions the enemy to the appropriate
   state based on what it hits. */
void check_enemy_platform_landing(uint16_t recheck_x, uint16_t recheck_y, uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_hit_y, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t hit_y = 0, y_position = 0;

	hit_y = x_position;
	fetch_x_offset_0_7 = hit_y;
	y_position = (uint16_t)(tile_number + 0x48u);
	probe_tile_number_8_15 = tile_number;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, &hit_y, &y_position, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u || ((uint8_t)probe_tile_kind_0_15 != 6u && (uint8_t)probe_tile_kind_0_15 != 3u))
	{
		OBJECT(enemy)->action = 5u;
		clear_player_state_and_velocities(enemy);
	}
	else
	{
		hit_y = (uint16_t)recheck_x;
		fetch_x_offset_0_7 = hit_y;
		y_position = recheck_y;
		probe_tile_number_8_15 = tile_number;
		check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, &hit_y, &y_position, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
			reset_object_state_to_seven(enemy);
		else
		{
			OBJECT(enemy)->mirrored ^= 1u;
			reset_sprite_state_and_velocities(enemy);
		}
	}
	*p_hit_y = (*p_hit_y & 0xFFFF0000u) | (hit_y & 0xFFFFu);
}

/* Sets the player's state byte to 5 and resets the state counter and velocities. */
void set_player_state_five(uint32_t player)
{
	OBJECT(player)->action = 5u;
	clear_player_state_and_velocities(player);
}

/* Sets the player's state to 4 when the flag byte is non-zero, otherwise to 3, then resets the state
   counter and velocities. */
void set_player_state_from_flag_high(uint32_t player)
{
	if (OBJECT(player)->mirrored != 0u)
	{
		OBJECT(player)->action = 4u;
		clear_player_state_and_velocities(player);
		return;
	}
	OBJECT(player)->action = 3u;
	clear_player_state_and_velocities(player);
}

/* Sets the player's state to 3 when the flag byte is non-zero, otherwise to 4, then resets the state
   counter and velocities. */
void set_player_state_from_flag_low(uint32_t player)
{
	if (OBJECT(player)->mirrored != 0u)
	{
		OBJECT(player)->action = 3u;
		clear_player_state_and_velocities(player);
		return;
	}
	OBJECT(player)->action = 4u;
	clear_player_state_and_velocities(player);
}

/* Sets the player's state byte to 2 and resets the state counter and velocities. */
void reset_player_state_for_platform(uint32_t player)
{
	OBJECT(player)->action = 2u;
	clear_player_state_and_velocities(player);
}

/* An empty handler that does nothing. */
void skip_rider_collision_step(void)
{
}

/* Sets the player's state byte to 1 and resets the state counter and velocities. */
void reset_sprite_state_and_velocities(uint32_t player)
{
	OBJECT(player)->action = 1u;
	clear_player_state_and_velocities(player);
}

/* Sets the player's state to 38 and clears its state counter and velocities. */
void set_player_state_38(uint32_t player)
{
	OBJECT(player)->action = 0x26u;
	clear_player_state_and_velocities(player);
}

/* Copies fields from a source object into the player, sets the player's state to 11, and clears its
   state counter and velocities. */
void set_player_state_11(uint32_t player, uint32_t source)
{
	OBJECT(player + 0x80u)->link = source;
	OBJECT(player)->x_fraction = mem_read16(source + 0x52u);
	OBJECT(player)->y_fraction = mem_read16(source + 0x56u);
	OBJECT(player)->action = 0xBu;
	clear_player_state_and_velocities(player);
}

/* Checks for a ledge or obstacle ahead of the object based on its facing state and flips direction if
   needed. */
void check_ledge_ahead(uint8_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot, uint32_t *p_no_ledge_ahead)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_position = *p_y_position;
	uint32_t no_ledge_ahead = *p_no_ledge_ahead;
	uint32_t extend = 0;
	uint16_t d0 = 0, d1 = 0, x_offset = 0, y_offset = 0;
	uint32_t d7 = 0, probe_y_position = 0, y_position_2 = 0;

	if ((uint8_t)probe_tile_kind_0_15 == 1u)
	{
		y_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		probe_y_position = (uint16_t)probe_y_0_15;
		d0 = 0x18u;
		probe_x_8_15 = 0x18u;
		y_offset = 0x18u;
		probe_y_0_15 = 0x18u;
		if (OBJECT(object)->mirrored != 0u)
		{
			d0 = (uint16_t)(0u - d0);
			probe_x_8_15 = d0;
			y_offset = (uint16_t)(0u - y_offset);
			probe_y_0_15 = y_offset;
		}
		y_position = (uint16_t)(y_position + d0);
		fetch_x_offset_0_7 = y_position;
		probe_y_position = (uint16_t)(probe_y_position + y_offset);
		check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &y_position, &probe_y_position, p_target_slot, &no_ledge_ahead, &extend);
		probe_tile_kind_0_15 = collision_tile;
		if (no_ledge_ahead)
		{
			if ((uint8_t)probe_tile_kind_0_15 == 1u)
				no_ledge_ahead = 1u;
			else
				no_ledge_ahead = 0u;
		}
	}
	else if ((uint8_t)probe_tile_kind_0_15 == 2u)
	{
		y_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		d7 = (uint16_t)probe_y_0_15;
		d0 = 0x18u;
		probe_x_8_15 = 0x18u;
		d1 = 0xFFE8u;
		probe_y_0_15 = 0xFFE8u;
		if (OBJECT(object)->mirrored != 0u)
		{
			d0 = (uint16_t)(0u - d0);
			probe_x_8_15 = d0;
			d1 = (uint16_t)(0u - d1);
			probe_y_0_15 = d1;
		}
		y_position = (uint16_t)(y_position + d0);
		fetch_x_offset_0_7 = y_position;
		d7 = (uint16_t)(d7 + d1);
		check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &y_position, &d7, p_target_slot, &no_ledge_ahead, &extend);
		probe_tile_kind_0_15 = collision_tile;
		if (no_ledge_ahead)
		{
			if ((uint8_t)probe_tile_kind_0_15 != 2u)
				no_ledge_ahead = 0u;
			else
				no_ledge_ahead = 1u;
		}
	}
	else if ((uint8_t)probe_tile_kind_0_15 == 4u || (uint8_t)probe_tile_kind_0_15 != 6u)
	{
		y_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position_2 = (uint16_t)probe_y_0_15;
		x_offset = 0x18u;
		probe_x_8_15 = 0x18u;
		if (OBJECT(object)->mirrored != 0u)
		{
			x_offset = (uint16_t)(0u - x_offset);
			probe_x_8_15 = x_offset;
		}
		y_position = (uint16_t)(y_position + x_offset);
		fetch_x_offset_0_7 = y_position;
		check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &y_position, &y_position_2, p_target_slot, &no_ledge_ahead, &extend);
		probe_tile_kind_0_15 = collision_tile;
		if (no_ledge_ahead)
		{
			if ((uint8_t)probe_tile_kind_0_15 == 0u || (uint8_t)probe_tile_kind_0_15 >= 8u || (uint8_t)probe_tile_kind_0_15 == 4u)
				no_ledge_ahead = 1u;
			else
				no_ledge_ahead = 0u;
		}
	}
	else
		no_ledge_ahead = 0u;
	*p_collision_tile = collision_tile;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
	*p_no_ledge_ahead = no_ledge_ahead;
}

/* Resolves the object's sprite and map collisions each frame, adjusting its state and position through
   platform landings, ledges, and state transitions. */
void resolve_rider_sprite_collisions(uint32_t tile_number, uint32_t object, uint32_t *p_updated_x_position, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t recheck_y = 0, tile_kind_shifted = 0, x_position = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, object_2 = 0, y_position_2 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	*p_updated_x_position = (*p_updated_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations((uint16_t)*p_updated_x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_y_position, &ignored, &ignored_2);
	if (OBJECT(object)->step == 0u)
	{
		if ((section_flags & 0x80u) != 0u)
			OBJECT(object)->mirrored = 1u;
		else if (OBJECT(object + 0x80u)->action_time != 0u)
		{
			if ((int16_t)OBJECT(object)->x < 0 || OBJECT(object)->x < 0x61u)
				OBJECT(object)->mirrored = 1u;
			else if (OBJECT(object)->x < 0x70u)
				OBJECT(object)->wait = 1u;
			else if (OBJECT(object)->x >= 0x190u)
			{
				if (OBJECT(object)->x >= 0x1C0u)
					OBJECT(object)->mirrored = 0u;
				else
					OBJECT(object)->wait = 1u;
			}
		}
		*p_updated_y_position = (*p_updated_y_position & ~0xFFFFu) | (uint16_t)((*p_updated_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = *p_updated_y_position;
		y_position_2 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_y_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		{
			reset_object_state_to_seven(object);
			return;
		}
		OBJECT(object)->step++;
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		if (OBJECT(object)->animation != 3u)
		{
			OBJECT(object)->animation = 3u;
			OBJECT(object)->animation_flags = 0u;
		}
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | OBJECT(object)->angle;
		if (OBJECT(object)->mirrored != 0u)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		object_2 = object;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | OBJECT(object_2)->speed;
		ground_distance_0_7 = *p_y_distance;
		*p_updated_y_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, object_2);
		return;
	}
	*p_updated_y_position = (*p_updated_y_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_updated_y_position;
	y_position_2 = (uint16_t)((tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u));
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_y_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u && (uint8_t)probe_tile_kind_0_15 != 1u && (uint8_t)probe_tile_kind_0_15 != 2u)
	{
		set_player_state_six(object);
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 == 6u || (uint8_t)probe_tile_kind_0_15 == 3u)
	{
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		*p_updated_x_position = (*p_updated_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		recheck_y = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		x_position = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_enemy_platform_landing((uint16_t)*p_updated_x_position, recheck_y, x_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_y_position, p_target_slot);
		return;
	}
	*p_updated_y_position = (*p_updated_y_position & ~0xFFFFu) | (uint16_t)((*p_updated_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	fetch_x_offset_0_7 = *p_updated_y_position;
	y_position_2 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_y_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		reset_object_state_to_seven(object);
		return;
	}
	*p_collision_tile = (*p_collision_tile & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
	apply_offset_to_position((uint8_t)*p_collision_tile, object, *p_target_slot);
	OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	check_horizontal_proximity_four_zones(object, p_updated_y_position, &carry);
	if (carry)
	{
		check_ledge_and_set_state((uint8_t)*p_updated_x_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_y_position, p_target_slot);
		return;
	}
	tile_kind_shifted = (uint16_t)((uint32_t)(int8_t)probe_tile_kind_0_15 << 2);
	switch ((uint32_t)(int16_t)tile_kind_shifted)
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
		check_enemy_layer_and_face(tile_kind_shifted, object, p_updated_x_position, p_updated_y_position);
		return;
	}
}

/* Finds a sprite slot, randomizes the enemy's attribute, and decides whether the enemy should face
   toward the player or go offscreen based on layer comparison. */
void check_enemy_layer_and_face(uint32_t slot_offset, uint32_t enemy, uint32_t *p_facing, uint32_t *p_sprite_attribute)
{
	uint32_t carry = 0;
	uint32_t target_object = 0;
	uint8_t wait = 0;

	find_free_sprite_slot(enemy, p_sprite_attribute, &slot_offset, &carry);
	if (carry == 0u)
	{
		return;
	}
	if (OBJECT(enemy)->wait != 0u)
	{
		wait = OBJECT(enemy)->wait;
		OBJECT(enemy)->wait = wait - 1u;
		if (wait != 1u)
		{
			return;
		}
	}
	randomize_sprite_attribute(slot_offset, enemy);
	*p_sprite_attribute = (*p_sprite_attribute & ~0xFFu) | OBJECT(nearby_player)->contact_mask;
	*p_sprite_attribute = (*p_sprite_attribute & ~0xFFu) | ((uint8_t)*p_sprite_attribute >> 4);
	fetch_x_offset_0_7 = *p_sprite_attribute & 3u;
	target_object = nearby_player;
	update_object_facing(enemy, target_object, p_facing, p_sprite_attribute);
}

/* Decides whether the object should face left or right toward a target, using the target's distance and
   a timer, and stores the facing direction. */
void update_object_facing(uint32_t object, uint32_t target_object, uint32_t *p_facing, uint32_t *p_distance)
{
	uint32_t facing = *p_facing;
	uint16_t distance = (uint16_t)*p_distance;

	if (OBJECT(object + 0x80u)->step == 0u)
	{
		facing = 0u;
		probe_x_8_15 = 0u;
		if ((section_flags & 0x80u) != 0u)
			facing = (uint8_t)(facing + 1u);
		else if (OBJECT(object + 0x80u)->action_time == 0u)
		{
			OBJECT(object + 0x80u)->step = 1u;
			if (OBJECT(object)->x < 0x120u)
				facing = (uint8_t)(facing + 1u);
		}
		else
		{
			distance = OBJECT(target_object)->x;
			fetch_x_offset_0_7 = distance;
			if (distance < OBJECT(object)->x)
				facing = (uint8_t)(facing + 1u);
		}
		OBJECT(object)->mirrored = facing;
	}
	OBJECT(object)->step = 0u;
	*p_facing = facing;
	*p_distance = (*p_distance & 0xFFFF0000u) | distance;
}

/* Checks the collisions below and around the rider each frame and sets a new state from the surface it
   lands on. */
void update_rider_surface_state(uint32_t tile_number, uint32_t rider, uint32_t *p_x_position, uint32_t *p_surface_type, uint32_t *p_speed, uint32_t *p_y_position, uint32_t *p_source_object)
{
	uint32_t carry = 0, extend = 0;
	uint16_t surface_kind_shifted = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, object = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations((uint16_t)*p_x_position, y_position, tile_number, rider, p_surface_type, p_speed, p_y_position, &ignored, &ignored_2);
	if (OBJECT(rider)->step == 0u)
	{
		if ((section_flags & 0x80u) != 0u)
			OBJECT(rider)->mirrored = 1u;
		else if (OBJECT(rider + 0x80u)->action_time != 0u)
		{
			if ((int16_t)OBJECT(rider)->x < 0 || OBJECT(rider)->x < 0x61u)
				OBJECT(rider)->mirrored = 1u;
			else if (OBJECT(rider)->x < 0x70u)
				OBJECT(rider)->wait = 1u;
			else if (OBJECT(rider)->x >= 0x190u)
			{
				if (OBJECT(rider)->x >= 0x1C0u)
					OBJECT(rider)->mirrored = 0u;
				else
					OBJECT(rider)->wait = 1u;
			}
		}
		*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = *p_y_position;
		y_position_3 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, rider, 0u, p_surface_type, p_speed, p_y_position, &y_position_3, p_source_object, &carry, &extend);
		probe_tile_kind_0_15 = *p_surface_type;
		if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		{
			reset_object_state_to_seven(rider);
			return;
		}
		OBJECT(rider)->step++;
		OBJECT(rider)->y += (*p_speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		if (OBJECT(rider)->animation != 4u)
		{
			OBJECT(rider)->animation = 4u;
			OBJECT(rider)->animation_flags = 0u;
		}
		*p_surface_type = (*p_surface_type & ~0xFFu) | OBJECT(rider)->angle;
		if (OBJECT(rider)->mirrored != 0u)
			*p_surface_type = (*p_surface_type & ~0xFFu) | (uint8_t)(0u - *p_surface_type);
		object = rider;
		*p_speed = (*p_speed & ~0xFFFFu) | OBJECT(object)->speed;
		ground_distance_0_7 = *p_speed;
		*p_y_position = set_sprite_direction_vector((uint8_t)*p_surface_type, (uint16_t)*p_speed, object);
		return;
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_y_position;
	y_position_3 = (uint16_t)((tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u));
	check_sprite_collision(tile_number, rider, 0u, p_surface_type, p_speed, p_y_position, &y_position_3, p_source_object, &carry, &extend);
	probe_tile_kind_0_15 = *p_surface_type;
	if (carry == 0u && (uint8_t)probe_tile_kind_0_15 != 1u && (uint8_t)probe_tile_kind_0_15 != 2u)
	{
		OBJECT(rider)->action = 6u;
		clear_player_state_and_velocities(rider);
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 == 6u || (uint8_t)probe_tile_kind_0_15 == 3u)
	{
		OBJECT(rider)->y += (*p_speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
		fetch_x_offset_0_7 = *p_y_position;
		y_position_3 = (uint16_t)(((tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u)) + 0x48u);
		check_sprite_collision(tile_number, rider, 0u, p_surface_type, p_speed, p_y_position, &y_position_3, p_source_object, &carry, &extend);
		probe_tile_kind_0_15 = *p_surface_type;
		if (carry == 0u || ((uint8_t)probe_tile_kind_0_15 != 6u && (uint8_t)probe_tile_kind_0_15 != 3u))
		{
			OBJECT(rider)->action = 0x16u;
			clear_player_state_and_velocities(rider);
			return;
		}
		*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = *p_y_position;
		y_position_3 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, rider, 0u, p_surface_type, p_speed, p_y_position, &y_position_3, p_source_object, &carry, &extend);
		probe_tile_kind_0_15 = *p_surface_type;
		if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		{
			reset_object_state_to_seven(rider);
			return;
		}
		OBJECT(rider)->mirrored ^= 1u;
		OBJECT(rider)->action = 2u;
		clear_player_state_and_velocities(rider);
		return;
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	fetch_x_offset_0_7 = *p_y_position;
	y_position_3 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, rider, 0u, p_surface_type, p_speed, p_y_position, &y_position_3, p_source_object, &carry, &extend);
	probe_tile_kind_0_15 = *p_surface_type;
	if (carry == 0u)
	{
		reset_object_state_to_seven(rider);
		return;
	}
	*p_surface_type = (*p_surface_type & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
	apply_offset_to_position((uint8_t)*p_surface_type, rider, *p_source_object);
	OBJECT(rider)->y += (*p_speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	check_horizontal_proximity_four_zones(rider, p_y_position, &carry);
	if (carry)
	{
		check_ledge_and_set_state((uint8_t)*p_x_position, tile_number, rider, p_surface_type, p_speed, p_y_position, p_source_object);
		return;
	}
	surface_kind_shifted = (uint16_t)((uint32_t)(int8_t)probe_tile_kind_0_15 << 2);
	switch ((uint32_t)(int16_t)surface_kind_shifted)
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
		spawn_from_parts_with_delay(surface_kind_shifted, rider, p_x_position, p_y_position);
		return;
	}
}

/* Sets the player's state to 22 and clears its state counter and velocities. */
void set_player_state_22(uint32_t player)
{
	OBJECT(player)->action = 0x16u;
	clear_player_state_and_velocities(player);
}

/* Finds a free sprite slot for the object, optionally waits for a countdown at offset 0x72, then
   randomizes the sprite attribute and updates the object's facing. */
void spawn_from_parts_with_delay(uint32_t slot_offset, uint32_t object, uint32_t *p_facing, uint32_t *p_sprite_index)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t carry = 0;
	uint32_t target_object = 0;
	uint8_t wait = 0;

	find_free_sprite_slot(object, &sprite_index, &slot_offset, &carry);
	if (carry)
	{
		if (OBJECT(object)->wait == 0u)
		{
			randomize_sprite_attribute(slot_offset, object);
			sprite_index = (sprite_index & ~0xFFu) | OBJECT(nearby_player)->contact_mask;
			sprite_index = (sprite_index & ~0xFFu) | ((uint8_t)sprite_index >> 4);
			sprite_index = sprite_index & ~0xFCu;
			if ((uint8_t)sprite_index == ((OBJECT(object)->contact_mask >> 4) & 3u))
			{
				target_object = nearby_player;
				fetch_x_offset_0_7 = sprite_index;
				*p_sprite_index = sprite_index;
				update_object_facing(object, target_object, p_facing, p_sprite_index);
				return;
			}
			target_object = nearby_player;
			fetch_x_offset_0_7 = sprite_index;
			*p_sprite_index = sprite_index;
			update_object_facing(object, target_object, p_facing, p_sprite_index);
			return;
		}
		wait = OBJECT(object)->wait;
		OBJECT(object)->wait = wait - 1u;
		if (wait == 1u)
		{
			randomize_sprite_attribute(slot_offset, object);
			sprite_index = (sprite_index & ~0xFFu) | OBJECT(nearby_player)->contact_mask;
			sprite_index = (sprite_index & ~0xFFu) | ((uint8_t)sprite_index >> 4);
			sprite_index = sprite_index & ~0xFCu;
			if ((uint8_t)sprite_index == ((OBJECT(object)->contact_mask >> 4) & 3u))
			{
				target_object = nearby_player;
				fetch_x_offset_0_7 = sprite_index;
				*p_sprite_index = sprite_index;
				update_object_facing(object, target_object, p_facing, p_sprite_index);
				return;
			}
			target_object = nearby_player;
			fetch_x_offset_0_7 = sprite_index;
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
	uint16_t collision_tile_shifted = 0, recheck_y = 0, x_position = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, object = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations((uint16_t)*p_x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, &ignored, &ignored_2);
	if (OBJECT(rider)->step == 0u)
	{
		if ((section_flags & 0x80u) != 0u)
			OBJECT(rider)->mirrored = 1u;
		else if (OBJECT(rider + 0x80u)->action_time != 0u)
		{
			if ((int16_t)OBJECT(rider)->x < 0 || OBJECT(rider)->x < 0x61u)
				OBJECT(rider)->mirrored = 1u;
			else if (OBJECT(rider)->x < 0x70u)
				OBJECT(rider)->wait = 1u;
			else if (OBJECT(rider)->x >= 0x190u)
			{
				if (OBJECT(rider)->x >= 0x1C0u)
					OBJECT(rider)->mirrored = 0u;
				else
					OBJECT(rider)->wait = 1u;
			}
		}
		*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = *p_y_position;
		y_position_3 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		{
			reset_object_state_to_seven(rider);
			return;
		}
		OBJECT(rider)->step++;
		OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		if (OBJECT(rider)->animation != 3u)
		{
			OBJECT(rider)->animation = 3u;
			OBJECT(rider)->animation_flags = 0u;
		}
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x20u;
		if (OBJECT(rider)->mirrored != 0u)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		object = rider;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | OBJECT(object)->speed;
		ground_distance_0_7 = *p_y_distance;
		*p_y_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, object);
		return;
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_y_position;
	y_position_3 = (uint16_t)((tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u));
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry)
	{
		check_horizontal_proximity_four_zones(rider, p_y_position, &carry);
		if (carry)
		{
			check_ledge_and_set_state((uint8_t)*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
			return;
		}
		if ((uint8_t)probe_tile_kind_0_15 == 3u)
		{
			*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			recheck_y = (uint16_t)(probe_y_0_15 & 0xFFFFu);
			x_position = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
			tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
			check_enemy_platform_landing((uint16_t)*p_x_position, recheck_y, x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
			return;
		}
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	fetch_x_offset_0_7 = *p_y_position;
	y_position_3 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		reset_object_state_to_seven(rider);
		return;
	}
	OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	collision_tile_shifted = (uint16_t)((uint32_t)(int8_t)probe_tile_kind_0_15 << 2);
	switch ((uint32_t)(int16_t)collision_tile_shifted)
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
		check_enemy_state_and_set_sprite(collision_tile_shifted, rider, p_x_position, p_y_position);
		return;
	case 8:
		check_enemy_state_set_sprite_inv(collision_tile_shifted, rider, p_x_position, p_y_position);
		return;
	}
}

/* Checks the enemy's state byte; if inactive it sets state 4 and resets, otherwise it resolves the
   enemy's layer priority and facing. */
void check_enemy_state_and_set_sprite(uint16_t sprite_attribute, uint32_t enemy, uint32_t *p_offscreen_flag, uint32_t *p_slot_offset)
{
	if (OBJECT(enemy)->mirrored == 0u)
	{
		check_enemy_layer_and_face(sprite_attribute, enemy, p_offscreen_flag, p_slot_offset);
		return;
	}
	OBJECT(enemy)->action = 4u;
	clear_player_state_and_velocities(enemy);
}

/* Checks the enemy's state byte inverted; if inactive it sets state 4 and resets, otherwise it resolves
   the enemy's layer priority and facing. */
void check_enemy_state_set_sprite_inv(uint16_t sprite_attribute, uint32_t enemy, uint32_t *p_offscreen_flag, uint32_t *p_slot_offset)
{
	if (OBJECT(enemy)->mirrored != 0u)
	{
		check_enemy_layer_and_face(sprite_attribute, enemy, p_offscreen_flag, p_slot_offset);
		return;
	}
	OBJECT(enemy)->action = 4u;
	clear_player_state_and_velocities(enemy);
}

/* Resolves the rider's collision with a platform or surface, updating animations and handling landing,
   bouncing, or state transitions based on the collision type. */
void resolve_rider_platform_collision(uint32_t tile_number, uint32_t rider, uint32_t *p_x_position, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t recheck_y = 0, tile_type_index = 0, x_position = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, object = 0, y_position_2 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations((uint16_t)*p_x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, &ignored_2, &ignored);
	if (OBJECT(rider)->step == 0u)
	{
		if ((section_flags & 0x80u) != 0u)
			OBJECT(rider)->mirrored = 1u;
		else if (OBJECT(rider + 0x80u)->action_time != 0u)
		{
			if ((int16_t)OBJECT(rider)->x < 0 || OBJECT(rider)->x < 0x61u)
				OBJECT(rider)->mirrored = 1u;
			else if (OBJECT(rider)->x < 0x70u)
				OBJECT(rider)->wait = 1u;
			else if (OBJECT(rider)->x >= 0x190u)
			{
				if (OBJECT(rider)->x >= 0x1C0u)
					OBJECT(rider)->mirrored = 0u;
				else
					OBJECT(rider)->wait = 1u;
			}
		}
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = *p_updated_x_position;
		y_position_2 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		{
			reset_object_state_to_seven(rider);
			return;
		}
		OBJECT(rider)->step++;
		OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		if (OBJECT(rider)->animation != 3u)
		{
			OBJECT(rider)->animation = 3u;
			OBJECT(rider)->animation_flags = 0u;
		}
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x60u;
		if (OBJECT(rider)->mirrored != 0u)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		object = rider;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | OBJECT(object)->speed;
		ground_distance_0_7 = *p_y_distance;
		*p_updated_x_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, object);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = (uint16_t)((tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u));
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, &ignored, &carry, &extend);
	if (carry && (uint8_t)*p_collision_tile == 3u)
	{
		*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		recheck_y = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		x_position = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_enemy_platform_landing((uint16_t)*p_x_position, recheck_y, x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		reset_object_state_to_seven(rider);
		return;
	}
	OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	check_horizontal_proximity_four_zones(rider, p_updated_x_position, &carry);
	if (carry)
	{
		check_ledge_and_set_state((uint8_t)*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
	tile_type_index = (uint16_t)((uint32_t)(int8_t)probe_tile_kind_0_15 << 2);
	switch ((uint32_t)(int16_t)tile_type_index)
	{
	case 20:
		reset_object_state_to_seven(rider);
		return;
	case 12:
		*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		recheck_y = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		x_position = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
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
		check_enemy_layer_before_spawn(tile_type_index, rider, p_x_position, p_updated_x_position);
		return;
	case 8:
		spawn_enemy_with_layer_check(tile_type_index, rider, p_x_position, p_updated_x_position);
		return;
	}
}

/* Checks the enemy's layer flag and either clears its state or delegates to check_enemy_layer_and_face
   to set facing and sprite attribute. */
void check_enemy_layer_before_spawn(uint16_t layer_slot, uint32_t enemy, uint32_t *p_facing, uint32_t *p_sprite_attribute)
{
	if (OBJECT(enemy)->mirrored != 0u)
	{
		check_enemy_layer_and_face(layer_slot, enemy, p_facing, p_sprite_attribute);
		return;
	}
	OBJECT(enemy)->action = 3u;
	clear_player_state_and_velocities(enemy);
}

/* Inverse layer check to the previous function: clears the enemy's state when the layer flag is set,
   otherwise delegates to check_enemy_layer_and_face. */
void spawn_enemy_with_layer_check(uint16_t layer_slot, uint32_t enemy, uint32_t *p_facing, uint32_t *p_sprite_attribute)
{
	if (OBJECT(enemy)->mirrored != 0u)
	{
		OBJECT(enemy)->action = 3u;
		clear_player_state_and_velocities(enemy);
		return;
	}
	check_enemy_layer_and_face(layer_slot, enemy, p_facing, p_sprite_attribute);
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
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
	switch ((uint32_t)(int8_t)OBJECT(rider)->step)
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_sprite_bounce_ledge(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		snap_enemy_to_ground(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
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
	fetch_x_offset_0_7 = *p_x_position_result;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_x_position_result, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
	{
		reset_object_state_to_seven(object);
		return;
	}
	OBJECT(object)->step++;
	OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(object)->animation = 7u;
	x_position_2 = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
	tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	bounce_off_ledge(x_position_2, tile_number, object, p_collision_tile, p_y_distance, p_x_position_result, p_target_slot);
}

/* Detects a ledge ahead and bounces the object away by setting a new direction vector with high speed. */
void bounce_off_ledge(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_direction, uint32_t *p_collision_speed, uint32_t *p_result_vector, uint32_t *p_target_slot)
{
	uint32_t collision_direction = *p_collision_direction;
	uint32_t collision_speed = *p_collision_speed;
	uint32_t carry = 0, extend = 0;
	uint32_t bounce_direction_vector = 0, y_position = 0;

	OBJECT(object)->animation_flags = 0u;
	bounce_direction_vector = x_position;
	fetch_x_offset_0_7 = bounce_direction_vector;
	y_position = (uint16_t)(tile_number + 0x28u);
	check_sprite_collision(tile_number, object, 0u, &collision_direction, &collision_speed, &bounce_direction_vector, &y_position, p_target_slot, &carry, &extend);
	if (carry)
	{
		collision_direction = (collision_direction & ~0xFFu) | 8u;
		if (OBJECT(object)->mirrored != 0u)
			collision_direction = (collision_direction & ~0xFFu) | (uint8_t)(0u - collision_direction);
		collision_speed = (collision_speed & ~0xFFFFu) | 0x640u;
		ground_distance_0_7 = collision_speed;
		*p_result_vector = set_object_direction_vector((uint8_t)collision_direction, (uint16_t)collision_speed, object);
	}
	else
	{
		collision_direction = (collision_direction & ~0xFFu) | 8u;
		if (OBJECT(object)->mirrored != 0u)
			collision_direction = (collision_direction & ~0xFFu) | (uint8_t)(0u - collision_direction);
		collision_speed = (collision_speed & ~0xFFFFu) | 0x540u;
		ground_distance_0_7 = collision_speed;
		*p_result_vector = set_object_direction_vector((uint8_t)collision_direction, (uint16_t)collision_speed, object);
	}
	*p_collision_direction = collision_direction;
	*p_collision_speed = collision_speed;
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
	if (OBJECT(enemy)->y_speed < 0)
	{
		x_position_2 = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_enemy_ground_collision(x_position_2, tile_number, enemy, &collision_tile, &y_distance, &screen_y, p_target_slot);
		if (stage_number != 4u || (int16_t)OBJECT(enemy)->y >= 0x10)
		{
			screen_y = (uint16_t)x_position;
			fetch_x_offset_0_7 = screen_y;
			y_position_2 = y_position;
			check_sprite_collision(tile_number, enemy, 0u, &collision_tile, &y_distance, &screen_y, &y_position_2, p_target_slot, &carry, &extend);
			probe_tile_kind_0_15 = collision_tile;
			if (carry && (uint8_t)probe_tile_kind_0_15 != 5u)
			{
				if ((uint8_t)probe_tile_kind_0_15 == 6u || (uint8_t)probe_tile_kind_0_15 == 3u)
				{
					stack = (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					screen_y = (uint16_t)x_position;
					fetch_x_offset_0_7 = screen_y;
					y_position_2 = (uint16_t)(y_position - 8u);
					check_sprite_collision(tile_number, enemy, 0u, &collision_tile, &y_distance, &screen_y, &y_position_2, p_target_slot, &carry, &extend);
					probe_tile_kind_0_15 = collision_tile;
					if (carry == 0u || ((uint8_t)probe_tile_kind_0_15 != 6u && (uint8_t)probe_tile_kind_0_15 != 3u))
					{
						y_distance = (y_distance & ~0xFFFFu) | stack;
						ground_distance_0_7 = y_distance;
						OBJECT(enemy)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						clear_object_velocities(enemy);
						OBJECT(enemy)->step++;
						OBJECT(enemy + 0x100u)->flags |= 0x40u;
					}
					else
					{
						y_distance = (y_distance & ~0xFFFFu) | stack;
						ground_distance_0_7 = y_distance;
					}
				}
				else
				{
					OBJECT(enemy)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					clear_object_velocities(enemy);
					OBJECT(enemy)->step++;
					OBJECT(enemy + 0x100u)->flags |= 0x40u;
				}
			}
		}
		else
			set_player_state_32(enemy);
	}
	else if ((uint16_t)OBJECT(enemy)->y_speed == 0u)
	{
		OBJECT(enemy)->animation_flags &= ~4u;
		x_position_2 = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_enemy_ground_collision(x_position_2, tile_number, enemy, &collision_tile, &y_distance, &screen_y, p_target_slot);
		if (stage_number != 4u || (int16_t)OBJECT(enemy)->y >= 0x10)
		{
			screen_y = (uint16_t)x_position;
			fetch_x_offset_0_7 = screen_y;
			y_position_2 = y_position;
			check_sprite_collision(tile_number, enemy, 0u, &collision_tile, &y_distance, &screen_y, &y_position_2, p_target_slot, &carry, &extend);
			probe_tile_kind_0_15 = collision_tile;
			if (carry && (uint8_t)probe_tile_kind_0_15 != 5u)
			{
				if ((uint8_t)probe_tile_kind_0_15 == 6u || (uint8_t)probe_tile_kind_0_15 == 3u)
				{
					stack = (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					screen_y = (uint16_t)x_position;
					fetch_x_offset_0_7 = screen_y;
					y_position_2 = (uint16_t)(y_position - 8u);
					check_sprite_collision(tile_number, enemy, 0u, &collision_tile, &y_distance, &screen_y, &y_position_2, p_target_slot, &carry, &extend);
					probe_tile_kind_0_15 = collision_tile;
					if (carry == 0u || ((uint8_t)probe_tile_kind_0_15 != 6u && (uint8_t)probe_tile_kind_0_15 != 3u))
					{
						y_distance = (y_distance & ~0xFFFFu) | stack;
						ground_distance_0_7 = y_distance;
						OBJECT(enemy)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						clear_object_velocities(enemy);
						OBJECT(enemy)->step++;
						OBJECT(enemy + 0x100u)->flags |= 0x40u;
					}
					else
					{
						y_distance = (y_distance & ~0xFFFFu) | stack;
						ground_distance_0_7 = y_distance;
					}
				}
				else
				{
					OBJECT(enemy)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					clear_object_velocities(enemy);
					OBJECT(enemy)->step++;
					OBJECT(enemy + 0x100u)->flags |= 0x40u;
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
	uint8_t facing_direction = 0;

	OBJECT(player)->y = 0x10u;
	OBJECT(player)->flags |= 0x20u;
	OBJECT(player)->combat &= 0x3Fu;
	OBJECT(player)->combat_detail &= ~0xFu;
	facing_direction = OBJECT(player)->angle;
	if (OBJECT(player)->mirrored != 0u)
		facing_direction = (uint8_t)(0u - facing_direction);
	OBJECT(player)->hit = (facing_direction & ~0xFu) | 1u;
	OBJECT(player)->action = 0x20u;
	clear_player_state_and_velocities(player);
}

/* Checks for a tile collision under the object and sets its state to match the surface type hit. */
void check_object_tile_landing(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint8_t sr_system, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t result_x_position = 0, y_position_2 = 0;

	result_x_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = result_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, sr_system, p_collision_tile, p_y_distance, &result_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
		reset_object_state_to_seven(object);
	else
	{
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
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
	OBJECT(player)->action = 0xEu;
	clear_player_state_and_velocities(player);
}

/* Sets the player's state to 15 and clears its state counter and velocities. */
void set_player_state_15(uint32_t player)
{
	OBJECT(player)->action = 0xFu;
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
	uint32_t data_pointer = 0, ignored = 0, object_id = 0;

	OBJECT(object)->animations = 0x2B3C8u;
	OBJECT(object)->state++;
	data_pointer = part_records_020964_ADDRESS;
	load_object_data_from_table(object, &object_id, &ignored, &data_pointer);
	return object_id;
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
	OBJECT(object)->colour_override = 9u;
	OBJECT(object + 0x80u)->colour_override = 9u;
	OBJECT(object + 0x100u)->colour_override = 9u;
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
	OBJECT(object)->colour_override = 0xAu;
	OBJECT(object + 0x80u)->colour_override = 0xAu;
	OBJECT(object + 0x100u)->colour_override = 0xAu;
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
	OBJECT(object)->colour_override = 6u;
	OBJECT(object + 0x80u)->colour_override = 6u;
	OBJECT(object + 0x100u)->colour_override = 6u;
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
	uint8_t angle = 0;
	uint32_t data_pointer = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, table_address = 0;

	OBJECT(wave_data)->animations = 0x2DDDEu;
	data_pointer = type_10_parts_ADDRESS;
	load_object_data_from_table(wave_data, p_speed_x, &ignored, &data_pointer);
	OBJECT(wave_data)->state++;
	table_address = child_script_020a98_ADDRESS;
	initialise_wave_batch(wave_data, table_address, &ignored_2, &y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_3, &ignored_4, p_wave_data_out, &extend);
	if ((probe_x_0_7 & 0xFFu) != 1u)
	{
		OBJECT(wave_data)->sprite_control = 0u;
		OBJECT(wave_data)->flags = 0u;
		OBJECT(wave_data)->contact_mask = 0u;
		OBJECT(wave_data)->rest_y = 0u;
		OBJECT(wave_data)->draw_order = 0u;
		OBJECT(wave_data)->frame_extra = 0u;
		OBJECT(wave_data)->status = 0u;
	}
	else
	{
		OBJECT(wave_data)->link = script_arguments;
		angle = OBJECT(wave_data)->angle;
		OBJECT(script_arguments)->angle = angle;
		OBJECT(script_arguments + 0x80u)->angle = angle;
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
	OBJECT(object)->sprite_control = 0u;
	OBJECT(object)->flags = 0u;
	OBJECT(object)->contact_mask = 0u;
	OBJECT(object)->rest_y = 0u;
	OBJECT(object)->draw_order = 0u;
	OBJECT(object)->frame_extra = 0u;
	OBJECT(object)->status = 0u;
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
	if (OBJECT(object)->y >= 0x200u)
		clear_object_motion_fields(object);
}

/* Loads the object's sprite data from the type-minus-45 table, computes the scroll offset, negates it,
   and writes the initial facing and state fields. */
void initialise_object_sprite(uint32_t object, uint32_t *p_count, uint32_t *p_scroll_offset, uint32_t *p_encoded_scroll)
{
	uint32_t animation_frame_count = 0, data_pointer = 0, x_speed = 0;

	OBJECT(object)->animations = 0x3AB8Au;
	data_pointer = type_minus_45_parts_ADDRESS;
	load_object_data_from_table(object, p_count, &animation_frame_count, &data_pointer);
	compute_sprite_scroll_offset(animation_frame_count, object, p_scroll_offset, &x_speed);
	x_speed = (x_speed & ~0xFFFFu) | (uint16_t)(0u - x_speed);
	OBJECT(object)->x_speed = x_speed;
	OBJECT(object)->animation = 0x1Du;
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object)->state++;
	fetch_x_offset_0_7 = x_speed;
	*p_encoded_scroll = x_speed;
}

/* Clears the rider's landing flag when airborne, then lands the rider on the surface below. */
void clear_landing_flag_and_land(uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	if ((uint16_t)OBJECT(rider)->y_speed == 0u)
		OBJECT(rider)->animation_flags &= ~4u;
	land_rider_on_surface(tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Finds a free sprite slot, computes the scroll offset between it and the object, and stores the encoded
   result. */
void compute_sprite_scroll_offset(uint32_t random_seed, uint32_t object, uint32_t *p_scroll_x, uint32_t *p_encoded_scroll_word)
{
	uint32_t carry = 0;
	uint32_t encoded_scroll_word = 0, source_object = 0, sprite_pointer = 0;
	uint32_t x_fixed = 0, x_fixed_2 = 0;

	find_available_sprite_slot(&sprite_pointer, &carry);
	nearby_player = sprite_pointer;
	if (carry)
	{
		OBJECT(object)->link = nearby_player;
		x_fixed = OBJECT(nearby_player)->x_fixed;
		x_fixed_2 = OBJECT(object)->x_fixed;
		encoded_scroll_word = x_fixed_2 - x_fixed;
		fetch_x_offset_16_31 = encoded_scroll_word;
		if (x_fixed_2 < x_fixed)
			encoded_scroll_word = encode_sprite_ram_word(encoded_scroll_word, random_seed, object);
		else
		{
			encoded_scroll_word = (encoded_scroll_word & 0xFFFFu) | (fetch_x_offset_16_31 & ~0xFFFFu);
			source_object = nearby_player;
			set_scroll_offsets(object, source_object, p_scroll_x, &encoded_scroll_word);
		}
	}
	else
	{
		select_next_sprite_slot(&encoded_scroll_word, &random_seed, &carry);
		if (carry == 0u)
			encoded_scroll_word = encode_sprite_ram_word(encoded_scroll_word, random_seed, object);
		else
		{
			OBJECT(object)->link = nearby_player;
			x_fixed = OBJECT(nearby_player)->x_fixed;
			x_fixed_2 = OBJECT(object)->x_fixed;
			encoded_scroll_word = x_fixed_2 - x_fixed;
			fetch_x_offset_16_31 = encoded_scroll_word;
			if (x_fixed_2 < x_fixed)
				encoded_scroll_word = encode_sprite_ram_word(encoded_scroll_word, random_seed, object);
			else
			{
				encoded_scroll_word = (encoded_scroll_word & 0xFFFFu) | (fetch_x_offset_16_31 & ~0xFFFFu);
				source_object = nearby_player;
				set_scroll_offsets(object, source_object, p_scroll_x, &encoded_scroll_word);
			}
		}
	}
	*p_encoded_scroll_word = encoded_scroll_word;
}

/* Like compute_sprite_scroll_offset but subtracts the scroll source offset from the object offset
   instead of the other way round. */
void compute_sprite_scroll_offset_swapped(uint32_t random_seed, uint32_t object, uint32_t *p_scroll_x, uint32_t *p_encoded_scroll_word)
{
	uint32_t carry = 0;
	uint32_t encoded_scroll_word = 0, source_object = 0, sprite_pointer = 0;
	uint32_t x_fixed = 0, x_fixed_2 = 0;

	find_available_sprite_slot(&sprite_pointer, &carry);
	nearby_player = sprite_pointer;
	if (carry)
	{
		OBJECT(object)->link = nearby_player;
		x_fixed = OBJECT(object)->x_fixed;
		x_fixed_2 = OBJECT(nearby_player)->x_fixed;
		encoded_scroll_word = x_fixed_2 - x_fixed;
		fetch_x_offset_16_31 = encoded_scroll_word;
		if (x_fixed_2 < x_fixed)
			encoded_scroll_word = encode_sprite_ram_word(encoded_scroll_word, random_seed, object);
		else
		{
			encoded_scroll_word = (encoded_scroll_word & 0xFFFFu) | (fetch_x_offset_16_31 & ~0xFFFFu);
			source_object = nearby_player;
			set_scroll_offsets(object, source_object, p_scroll_x, &encoded_scroll_word);
		}
	}
	else
	{
		select_next_sprite_slot(&encoded_scroll_word, &random_seed, &carry);
		if (carry == 0u)
			encoded_scroll_word = encode_sprite_ram_word(encoded_scroll_word, random_seed, object);
		else
		{
			OBJECT(object)->link = nearby_player;
			x_fixed = OBJECT(object)->x_fixed;
			x_fixed_2 = OBJECT(nearby_player)->x_fixed;
			encoded_scroll_word = x_fixed_2 - x_fixed;
			fetch_x_offset_16_31 = encoded_scroll_word;
			if (x_fixed_2 < x_fixed)
				encoded_scroll_word = encode_sprite_ram_word(encoded_scroll_word, random_seed, object);
			else
			{
				encoded_scroll_word = (encoded_scroll_word & 0xFFFFu) | (fetch_x_offset_16_31 & ~0xFFFFu);
				source_object = nearby_player;
				set_scroll_offsets(object, source_object, p_scroll_x, &encoded_scroll_word);
			}
		}
	}
	*p_encoded_scroll_word = encoded_scroll_word;
}

/* Computes the scroll offset from the source object's flag and the coordinates, divides the vertical
   part by 51, and stores the results in the object's scroll fields. */
void set_scroll_offsets(uint32_t object, uint32_t source_object, uint32_t *p_x_value, uint32_t *p_y_value)
{
	uint32_t x_value = *p_x_value;
	uint32_t y_value = *p_y_value;
	uint16_t y_speed = 0;
	uint16_t scroll_offset_16 = 0;

	y_speed = 0x200u;
	if ((OBJECT(source_object)->contact_mask & 0x20u) != 0u)
	{
		x_value = ((y_value << 16) | (y_value >> 16)) & 0xFFu;
		x_value = x_value >> 2;
		x_value = ((x_value << 16) | (x_value >> 16)) >> 1;
		y_value = y_value + 0x280000u + x_value;
		x_value = (x_value << 16) | (x_value >> 16);
		x_value = (x_value & ~0xFFFFu) | (uint16_t)(x_value << 4);
		y_speed += x_value;
	}
	y_value = y_value >> 8;
	y_value = 0x33u == 0u ? y_value : y_value / 0x33u;
	fetch_x_offset_16_31 = y_value;
	if (0x33u == 0u)
		halt_forever();
	y_value = y_value & ~0x3Fu;
	x_value = (x_value & ~0xFFFFu) | (uint16_t)y_value;
	scroll_offset_16 = x_value;
	x_value = (x_value & ~0xFFFFu) | (uint16_t)(scroll_offset_16 - 0x600u);
	if (scroll_offset_16 >= 0x600u)
	{
		x_value = x_value & ~0xFE3Fu;
		y_speed += x_value;
		y_value = (y_value & ~0xFFFFu) | 0x600u;
	}
	OBJECT(object)->y_speed = y_speed;
	OBJECT(object)->y_acceleration = -0x40;
	ground_distance_0_7 = x_value;
	*p_x_value = x_value;
	*p_y_value = y_value;
}

/* Generates a random seed, writes a direction value to the object's offset 0x7C, and encodes the seed
   into a packed word. */
uint32_t encode_sprite_ram_word(uint32_t seed, uint32_t random_seed, uint32_t object)
{
	random_seed = generate_random_seed(random_seed);
	seed = (seed & ~0xFFFFu) | (uint16_t)random_seed;
	OBJECT(object)->y_speed = ((random_seed & 7u) + 1u) << 7;
	OBJECT(object)->y_acceleration = -0x40;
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
	uint32_t sprite_slot = 0;

	sprite_slot = SPRITE_RAM + 0x1C80u;
	carry = check_object_hit_condition(sprite_slot);
	if (carry == 0u)
	{
		sprite_slot = SPRITE_RAM + 0x1F80u;
		carry = check_object_hit_condition(sprite_slot);
		if (carry == 0u)
		{
			sprite_slot = SPRITE_RAM + 0x2280u;
			carry = check_object_hit_condition(sprite_slot);
			if (carry == 0u)
			{
				sprite_slot = SPRITE_RAM + 0x2580u;
				carry = check_object_hit_condition(sprite_slot);
			}
		}
	}
	*p_sprite_pointer = sprite_slot;
	*p_carry = carry;
}

/* Returns whether the object's hit condition is met, based on its alive flag, animation state, and
   direction. */
uint32_t check_object_hit_condition(uint32_t object)
{
	uint32_t carry = 0;

	carry = 0u;
	if (OBJECT(object)->flags != 0u && (OBJECT(object)->combat & 0x80u) != 0u && (OBJECT(object)->contact_mask & 0x20u) != 0u)
		carry = 1u;
	return carry;
}

/* Scans the sprite RAM range for a slot whose size is nonzero and close enough to the object's position,
   returning the closest match's adjusted coordinates and a found flag. */
void find_closest_sprite_slot(uint32_t object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_slot_found)
{
	uint32_t x_position = *p_x_position;
	uint32_t y_position = *p_y_position;
	uint32_t slot_found = *p_slot_found;
	uint32_t object_2 = 0;

	object_2 = SPRITE_RAM + 0x2880u;
	for (;;)
	{
		if (OBJECT(object_2)->flags != 0u)
		{
			x_position = (x_position & ~0xFFFFu) | OBJECT(object_2)->x;
			x_position = (x_position & ~0xFFFFu) | (uint16_t)(x_position - OBJECT(object)->box_x);
			x_position = (x_position & ~0xFFFFu) | (uint16_t)(x_position + 0x38u);
			probe_x_8_15 = x_position;
			if ((uint16_t)x_position < 0x70u)
			{
				y_position = (y_position & ~0xFFFFu) | OBJECT(object_2)->y;
				y_position = (y_position & ~0xFFFFu) | (uint16_t)(y_position - OBJECT(object)->box_y);
				y_position = (y_position & ~0xFFFFu) | (uint16_t)(y_position + 0x38u);
				probe_y_0_15 = y_position;
				if ((uint16_t)y_position < 0x70u)
				{
					y_position = 0u;
					if (OBJECT(object)->y < 0x58u && (uint16_t)x_position < 0x38u)
						y_position = (uint8_t)(y_position + 1u);
					x_position = set_sprite_frame_offset(x_position, (uint8_t)y_position, object);
					slot_found = 1u;
					nearby_player = object_2;
					probe_y_0_15 = y_position;
					break;
				}
			}
		}
		object_2 += 0x80u;
		slot_found = object_2 < SPRITE_RAM + 0x3880u;
		if (object_2 >= SPRITE_RAM + 0x3880u)
		{
			nearby_player = object_2;
			break;
		}
	}
	*p_x_position = x_position;
	*p_y_position = y_position;
	*p_slot_found = slot_found;
}

/* Sets the object's frame offset and, when the object is in range, adjusts its scroll position by the
   speed delta. */
uint32_t set_sprite_frame_offset(uint32_t speed_delta, uint8_t frame_offset, uint32_t object)
{
	if ((uint8_t)frame_offset != OBJECT(object)->mirrored)
	{
		OBJECT(object)->mirrored = frame_offset;
		if (OBJECT(object)->y >= 0x58u)
		{
			speed_delta = 0x10u;
			probe_x_8_15 = 0x10u;
			if ((uint8_t)frame_offset != 0u)
			{
				speed_delta = (uint16_t)(0u - speed_delta);
				probe_x_8_15 = speed_delta;
			}
			OBJECT(object)->x += speed_delta;
		}
	}
	return speed_delta;
}

/* Scans sprite RAM for nearby active sprites and adjusts the object's frame offset when one is close
   enough. */
void find_nearby_sprite_frame(uint32_t object, uint32_t *p_result, uint32_t *p_carry)
{
	uint32_t result = *p_result;
	uint32_t carry = *p_carry;
	uint16_t horizontal_distance = 0;
	uint32_t object_2 = 0;
	uint16_t y = 0;

	y = OBJECT(object)->y;
	carry = y < 0x58u;
	if (y < 0x58u)
	{
		object_2 = SPRITE_RAM + 0x1C80u;
		nearby_player = SPRITE_RAM + 0x1C80u;
		do
		{
			if (OBJECT(object_2)->flags != 0u)
			{
				horizontal_distance = (uint16_t)(OBJECT(object_2)->x - OBJECT(object)->box_x + 0x30u);
				probe_x_8_15 = horizontal_distance;
				if (horizontal_distance < 0x60u)
				{
					result = (result & ~0xFFFFu) | OBJECT(object_2)->y;
					result = (result & ~0xFFFFu) | (uint16_t)(result - OBJECT(object)->box_y);
					result = (result & ~0xFFFFu) | (uint16_t)(result + 0x30u);
					probe_y_0_15 = result;
					if ((uint16_t)result < 0x60u)
					{
						result = 0u;
						if (horizontal_distance < 0x30u)
							result = (uint8_t)(result + 1u);
						OBJECT(object)->mirrored = result;
						carry = 1u;
						probe_y_0_15 = result;
						break;
					}
				}
			}
			object_2 += 0x300u;
			nearby_player = object_2;
			carry = object_2 < SPRITE_RAM + 0x2880u;
		} while (object_2 < SPRITE_RAM + 0x2880u);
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
	OBJECT(object)->animations = 0x3E9D6u;
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object)->animation = 1u;
	OBJECT(object)->state++;
	OBJECT(object)->flags = (uint8_t)(data_029990 >> 8u);
	OBJECT(object)->contact_mask = (uint8_t)data_029990;
	OBJECT(object)->rest_y = rom_029992;
}

/* Clamps the object's frame counter to a maximum and resets its animation state when the limit is
   reached. */
void clamp_object_frame(uint32_t object)
{
	if (OBJECT(object)->y < 0x19u)
	{
		OBJECT(object)->y = 0x18u;
		OBJECT(object)->animation = 0x10u;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->state++;
	}
}

/* Sets the object's state byte to idle, clears a sub-field, decrements the animation frame counter, and
   calls the empty handler. */
void set_object_idle_state(uint32_t object)
{
	OBJECT(object)->animation = 0x11u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->state--;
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
	uint32_t count = 0, found_slot = 0;
	uint16_t remaining_slots = 0;

	found_slot = OBJECT(object)->frame + 0x380u;
	count = 7u;
	for (;;)
	{
		if (mem_read8(found_slot + 2u) == 0u)
		{
			carry = 0u;
			break;
		}
		found_slot -= 0x80u;
		remaining_slots = count - 1u;
		count = remaining_slots;
		if (remaining_slots == 0xFFFFu)
		{
			carry = 1u;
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
	uint16_t frame_offset = 0, x = 0, y = 0;
	uint32_t animation_offset_base = 0;

	x = OBJECT(source)->x;
	y = OBJECT(source)->y;
	frame_offset = (uint16_t)((uint32_t)(uint8_t)OBJECT(source + 0x80u)->y_acceleration << 2);
	animation_offset_base = offset_pairs_059fb2_ADDRESS;
	if ((OBJECT(source)->move_flags & 8u) != 0u)
		animation_offset_base = 0x59FC2u;
	y += DATA16(animation_offset_base + 2u + frame_offset);
	OBJECT(dest)->x = x + DATA16(animation_offset_base + frame_offset);
	OBJECT(dest)->y = y;
	probe_y_0_15 = y & 0xFFu;
	second_probe_x_0_15 = frame_offset & 0xFFu;
	return animation_offset_base;
}

/* Zeros 32 consecutive pairs of 16-bit words starting at the given address. */
void clear_word_array(uint32_t array)
{
	OBJECT(array)->flags = 0u;
	OBJECT(array)->contact_mask = 0u;
	OBJECT(array)->sprite_control = 0u;
	array += 4u;
	OBJECT(array - 0x4u)->draw_order = 0u;
	OBJECT(array - 0x4u)->frame_extra = 0u;
	OBJECT(array - 0x4u)->sprite_code = 0u;
	array += 4u;
	OBJECT(array - 0x8u)->health = 0u;
	OBJECT(array - 0x8u)->sprite_y = 0u;
	array += 4u;
	OBJECT(array - 0xCu)->saved_colour = 0u;
	OBJECT(array - 0xCu)->scale = 0u;
	OBJECT(array - 0xCu)->sprite_x = 0u;
	array += 4u;
	OBJECT(array - 0x10u)->mode = 0u;
	OBJECT(array - 0x10u)->animation = 0u;
	OBJECT(array - 0x10u)->sprite_zoom_y = 0u;
	array += 4u;
	OBJECT(array - 0x14u)->animation_flags = 0u;
	OBJECT(array - 0x14u)->frame_time = 0u;
	OBJECT(array - 0x14u)->sprite_zoom_x = 0u;
	array += 4u;
	OBJECT(array - 0x18u)->part_animation = 0u;
	OBJECT(array - 0x18u)->script_end = 0u;
	OBJECT(array - 0x18u)->sprite_attributes = 0u;
	array += 4u;
	OBJECT(array - 0x1Cu)->frame &= 0xFFFF0000u;
	OBJECT(array - 0x1Cu)->frame &= 0xFFFFu;
	array += 4u;
	OBJECT(array - 0x20u)->status = 0u;
	OBJECT(array - 0x20u)->input_pointer &= 0xFFFFu;
	array += 4u;
	OBJECT(array - 0x24u)->angle = 0u;
	OBJECT(array - 0x24u)->target_angle = 0u;
	OBJECT(array - 0x24u)->group_table &= 0xFFFFu;
	array += 4u;
	OBJECT(array - 0x28u)->action = 0u;
	OBJECT(array - 0x28u)->mirrored = 0u;
	OBJECT(array - 0x28u)->data_cursor &= 0xFFFFu;
	array += 4u;
	OBJECT(array - 0x2Cu)->tile_position = 0u;
	OBJECT(array - 0x2Cu)->goal_position = 0u;
	array += 4u;
	OBJECT(array - 0x30u)->countdown = 0u;
	OBJECT(array - 0x30u)->scroll_offset = 0u;
	array += 4u;
	OBJECT(array - 0x34u)->terrain_flags = 0u;
	OBJECT(array - 0x34u)->delay = 0u;
	array += 4u;
	OBJECT(array - 0x38u)->wave_delay = 0u;
	OBJECT(array - 0x38u)->extra_blocks = 0u;
	OBJECT(array - 0x38u)->saved_x_fixed &= 0xFFFFu;
	array += 4u;
	OBJECT(array - 0x3Cu)->box_y = 0u;
	OBJECT(array - 0x3Cu)->box_x = 0u;
	array += 4u;
	OBJECT(array - 0x40u)->link &= 0xFFFF0000u;
	OBJECT(array - 0x40u)->link &= 0xFFFFu;
	array += 4u;
	OBJECT(array - 0x44u)->source &= 0xFFFF0000u;
	OBJECT(array - 0x44u)->source &= 0xFFFFu;
	array += 4u;
	OBJECT(array - 0x48u)->table &= 0xFFFF0000u;
	OBJECT(array - 0x48u)->table &= 0xFFFFu;
	array += 4u;
	OBJECT(array - 0x4Cu)->animations &= 0xFFFF0000u;
	OBJECT(array - 0x4Cu)->animations &= 0xFFFFu;
	array += 4u;
	OBJECT(array - 0x50u)->x_fraction = 0u;
	OBJECT(array - 0x50u)->x = 0u;
	array += 4u;
	OBJECT(array - 0x54u)->y_fraction = 0u;
	OBJECT(array - 0x54u)->y = 0u;
	array += 4u;
	OBJECT(array - 0x58u)->sprite_offset_y = 0;
	OBJECT(array - 0x58u)->sprite_offset_x = 0;
	array += 4u;
	OBJECT(array - 0x5Cu)->base_offset_y = 0;
	OBJECT(array - 0x5Cu)->base_offset_x = 0;
	array += 4u;
	OBJECT(array - 0x60u)->start_health = 0u;
	OBJECT(array - 0x60u)->rest_y = 0u;
	array += 4u;
	OBJECT(array - 0x64u)->box_height = 0u;
	OBJECT(array - 0x64u)->box_width = 0u;
	array += 4u;
	OBJECT(array - 0x68u)->box_offset_y = 0;
	OBJECT(array - 0x68u)->box_offset_x = 0;
	array += 4u;
	OBJECT(array - 0x6Cu)->attack = 0u;
	OBJECT(array - 0x6Cu)->hit = 0u;
	OBJECT(array - 0x6Cu)->frame_number = 0u;
	array += 4u;
	OBJECT(array - 0x70u)->wait = 0u;
	OBJECT(array - 0x70u)->step = 0u;
	OBJECT(array - 0x70u)->scroll_speed = 0;
	array += 4u;
	OBJECT(array - 0x74u)->speed = 0u;
	OBJECT(array - 0x74u)->action_time = 0u;
	array += 4u;
	OBJECT(array - 0x78u)->x_acceleration = 0;
	OBJECT(array - 0x78u)->x_speed = 0;
	array += 4u;
	OBJECT(array - 0x7Cu)->y_acceleration = 0;
	OBJECT(array - 0x7Cu)->y_speed = 0;
}
