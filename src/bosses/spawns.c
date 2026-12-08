/**
 *    Name:        bosses/spawns.c
 *    Description: the bosses' entrances and the outlaws they call
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Jumps to the boss's current state handler from a table of addresses. */
uint32_t run_boss_state_handler(uint32_t return_value, uint16_t state_index, uint32_t boss)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0221cc, 0x8u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case load_el_greco_boss_ADDRESS:
		return load_el_greco_boss(boss);
	case update_boss_spawner_timers_ADDRESS:
		update_boss_spawner_timers(boss);
		return return_value;
	case trigger_explosion_ADDRESS:
		trigger_explosion(boss);
		return return_value;
	case reset_explosion_flags_ADDRESS:
		reset_explosion_flags();
		return return_value;
	}
	unreachable();
}

/* Loads the El Greco boss's data from its table, sets its initial direction, advances its animation
   counter, and starts its appearance sequence. */
uint32_t load_el_greco_boss(uint32_t boss)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(boss + 0x4Cu, 0x33F12u);
	a6 = el_greco_parts_ADDRESS;
	load_object_data_from_table(boss, &d4, &ignored, &a6);
	set_object_initial_direction(boss, a6);
	io_write8(boss + 0x31u, io_read8(boss + 0x31u) + 1u);
	start_boss_appearance(boss);
	return d4;
}

/* Steps the boss spawner's timer and plays the boss entry sound when its countdown reaches one. */
void update_boss_spawner_timers(uint32_t boss)
{
	uint8_t sound_number = 0;
	uint32_t entity = 0;

	entity = boss + 0x500u;
	update_spawner_timer(entity);
	sound_number = 0x8Au;
	tick_boss_entry_timer(sound_number, boss);
}

/* Triggers an explosion on the object by setting its state, resetting all its timers and speeds, and
   incrementing the explosion counter. */
void trigger_explosion(uint32_t object)
{
	io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
	unk_104317 = 1u;
	unk_104308 = 1u;
	unk_104007++;
	io_write8(object + 0x2Au, 8u);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
}

/* Resets the explosion system flags and counters to prepare for a new explosion sequence. */
void reset_explosion_flags(void)
{
}

/* Dispatches a type 72 object's state, spawning it, loading wave map blocks, or resetting its stream
   buffer. */
void dispatch_type_72_handler(uint16_t state_index, uint32_t object, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_tile_index, uint32_t *p_spawn_result, uint32_t *p_tile_offset, uint32_t *p_source_pointer, uint32_t *p_source_data)
{
	switch ((uint32_t)(int16_t)state_index)
	{
	case 0:
		*p_spawn_result = spawn_type_minus_72(object);
		break;
	case 4:
		load_wave_map_blocks(object, p_column_count, p_row_count, p_tile_index, p_tile_offset, p_source_pointer, p_source_data);
		break;
	case 8:
		reset_object_stream_buffer();
		break;
	}
}

/* Loads the type 72 object data from its parts table, sets the object's position and flags, writes its
   state byte and returns the loaded count. */
uint32_t spawn_type_minus_72(uint32_t table)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	unk_10615C = table;
	data_pointer = type_minus_72_parts_ADDRESS;
	load_object_data_from_table(table, &d4, &ignored, &data_pointer);
	io_write32(table + 0x4Cu, 0x38F64u);
	io_write8(table + 6u, 4u);
	io_write8(table + 0x86u, 4u);
	io_write8(table + 0x106u, 4u);
	io_write8(table + 0x186u, 4u);
	io_write8(table + 0x13u, 0x1Fu);
	io_write8(table + 0x31u, io_read8(table + 0x31u) + 1u);
	return d4;
}

/* Resets the stream buffer, then loads three map blocks onto the enemy object with the given tile
   offsets and data tables. */
void load_wave_map_blocks(uint32_t enemy, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_tile_index, uint32_t *p_tile_offset_out, uint32_t *p_source_pointer)
{
	uint8_t tile_offset = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, source_pointer = 0;

	if (io_read8(enemy + 0x40u) == 0u)
	{
		reset_object_stream_buffer();
		return;
	}
	io_write8(enemy + 0x16u, io_read8(enemy + 0x16u) & ~4u);
	io_write8(enemy + 0x96u, io_read8(enemy + 0x96u) & ~4u);
	io_write8(enemy + 0x116u, io_read8(enemy + 0x116u) & ~4u);
	io_write8(enemy + 0x196u, io_read8(enemy + 0x196u) & ~4u);
	io_write8(enemy + 6u, 0x40u);
	io_write8(enemy + 0x86u, 0x40u);
	io_write8(enemy + 0x106u, 0x40u);
	io_write8(enemy + 0x186u, 0x40u);
	io_write16(enemy + 0x50u, io_read16(enemy + 0x50u) + 0x40u);
	io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) - 0x40u);
	source_pointer = data_026c48_ADDRESS;
	*p_tile_offset_out = 0xFFC0u;
	tile_offset = 0x20u;
	r79 = 1u;
	load_wave_map_block(tile_offset, enemy, &ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_tile_offset_out, &ignored_6, &source_pointer);
	source_pointer = data_026c56_ADDRESS;
	*p_tile_offset_out = 0xFFE0u;
	tile_offset = 0xE0u;
	r79 = 1u;
	load_wave_map_block(tile_offset, enemy, &ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_tile_offset_out, &ignored_6, &source_pointer);
	source_pointer = data_026c5c_ADDRESS;
	*p_tile_offset_out = 0xFFA0u;
	tile_offset = 0xE0u;
	r79 = 0u;
	load_wave_map_block(tile_offset, enemy, &ignored, p_column_count, p_row_count, p_copy_flags, p_tile_index, p_tile_offset_out, p_source_pointer, &source_pointer);
	io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) + 1u);
	reset_object_stream_buffer();
}

/* Resets the object's stream buffer to its initial state. */
void reset_object_stream_buffer(void)
{
}

/* Dispatches the boss wave state by index, spawning enemies or stepping the wave timer and motion flags. */
void dispatch_boss_wave_handler(uint16_t state_index, uint32_t boss, uint32_t *p_wave_state, uint32_t *p_result, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_wave_data)
{
	uint32_t wave_state = *p_wave_state;

	switch ((uint32_t)(int16_t)state_index)
	{
	case 0:
		*p_result = spawn_type_minus_74(boss);
		break;
	case 4:
		spawn_boss_wave(boss, &wave_state, p_result, p_speed_x, p_speed_y, p_wave_data);
		break;
	case 8:
		decrement_object_delay(boss);
		break;
	case 12:
		clear_motion_on_flag(boss);
		break;
	}
	*p_wave_state = (*p_wave_state & 0xFFFF0000u) | (wave_state & 0xFFFFu);
}

/* Loads the type 74 object data from its parts table, sets the object's position, flags and a word
   value, writes its state byte and returns the count. */
uint32_t spawn_type_minus_74(uint32_t table)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	unk_106158 = table;
	data_pointer = type_minus_74_parts_ADDRESS;
	load_object_data_from_table(table, &d4, &ignored, &data_pointer);
	io_write32(table + 0x4Cu, 0x38F64u);
	io_write8(table + 6u, 4u);
	io_write8(table + 0x86u, 4u);
	io_write8(table + 0x13u, 0x21u);
	io_write16(table + 0x72u, 0xF0u);
	io_write8(table + 0x31u, io_read8(table + 0x31u) + 1u);
	return d4;
}

/* Plays a sound and spawns two batches of enemies from script tables when the boss's wave timer expires. */
void spawn_boss_wave(uint32_t boss, uint32_t *p_wave_state, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t wave_state = *p_wave_state;
	uint32_t extend = 0;
	uint8_t sound_byte = 0;
	uint32_t entity = 0, ignored = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, table_address = 0;
	uint16_t t1 = 0;

	t1 = io_read16(boss + 0x72u);
	io_write16(boss + 0x72u, t1 - 1u);
	if (t1 != 1u)
		return;
	sound_byte = 3u;
	queue_or_play_sound(sound_byte, 0u);
	io_write32(boss + 0x4Cu, 0x30CCEu);
	io_write8(boss + 0x13u, 0u);
	io_write8(boss + 0x16u, 0u);
	io_write8(boss + 0x31u, io_read8(boss + 0x31u) + 1u);
	unk_105801 = 0x20u;
	io_write8(boss + 0x72u, 8u);
	table_address = child_script_026d16_ADDRESS;
	entity = boss;
	spawn_wave_from_entity(entity, &ignored, &wave_state, p_speed_x, p_speed_y, p_speed_z, &ignored_3, &ignored_4, &ignored_5, &table_address, &extend);
	table_address = 0x26D1Eu;
	entity = boss;
	spawn_wave_from_entity(entity, &ignored, &wave_state, p_speed_x, p_speed_y, p_speed_z, &ignored_3, &ignored_4, p_wave_data, &table_address, &extend);
	*p_wave_state = (*p_wave_state & 0xFFFF0000u) | (wave_state & 0xFFFFu);
}

/* Decrements the object's delay counter and, when it reaches one, increments the state counter and sets
   a flag on a shared object. */
void decrement_object_delay(uint32_t object)
{
	uint32_t a1 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
		a1 = unk_10615C;
		r49 = a1;
		mem_write8(a1 + 0x40u, 1u);
	}
}

/* Dispatches the boss type handler by index, spawning enemies, clearing flash flags, or setting the
   animation flip flag. */
uint32_t dispatch_boss_type_handler(uint32_t return_value, uint16_t state_index, uint32_t boss)
{
	switch ((uint32_t)(int16_t)state_index)
	{
	case 0:
		return spawn_type_minus_76(boss);
	case 4:
		clear_boss_flash_flag(boss);
		return return_value;
	case 8:
		set_animation_flip_flag(boss);
		return return_value;
	case 12:
		clear_boss_flash_flag_alt(boss);
		return return_value;
	case 16:
		empty_stub_handler();
		return return_value;
	}
	unreachable();
}

/* Loads the type 76 object data from its parts table, sets the object's position and flags, writes its
   state byte and returns the loaded count. */
uint32_t spawn_type_minus_76(uint32_t table)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	unk_10615C = table;
	data_pointer = type_minus_76_parts_ADDRESS;
	load_object_data_from_table(table, &d4, &ignored, &data_pointer);
	io_write32(table + 0x4Cu, 0x38F64u);
	io_write8(table + 6u, 4u);
	io_write8(table + 0x86u, 4u);
	io_write8(table + 0x13u, 0x22u);
	io_write8(table + 0x31u, io_read8(table + 0x31u) + 1u);
	return d4;
}

/* Clears the boss's flash flag and plays sound four when the flag at offset 0x42 is set. */
void clear_boss_flash_flag(uint32_t boss)
{
	uint8_t sound_byte = 0;

	if (io_read8(boss + 0x42u) != 0u)
	{
		io_write8(boss + 0x42u, 0u);
		io_write8(boss + 0x16u, io_read8(boss + 0x16u) & ~4u);
		io_write8(boss + 0x96u, io_read8(boss + 0x96u) & ~4u);
		sound_byte = 4u;
		queue_or_play_sound(sound_byte, 0u);
		io_write8(boss + 0x31u, io_read8(boss + 0x31u) + 1u);
	}
}

/* Sets the animation flip flag on the object when its state flags have bit 2. */
void set_animation_flip_flag(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
}

/* Clears the boss's flash flag and plays sound five when the flag at offset 0x42 is set. */
void clear_boss_flash_flag_alt(uint32_t boss)
{
	uint8_t sound_byte = 0;

	if (io_read8(boss + 0x42u) == 0u)
	{
		empty_stub_handler();
		return;
	}
	io_write8(boss + 0x42u, 0u);
	io_write8(boss + 0x16u, io_read8(boss + 0x16u) & ~4u);
	io_write8(boss + 0x96u, io_read8(boss + 0x96u) & ~4u);
	sound_byte = 5u;
	queue_or_play_sound(sound_byte, 0u);
	io_write8(boss + 0x31u, io_read8(boss + 0x31u) + 1u);
	empty_stub_handler();
}

/* Does nothing at all; it is an empty handler left in the code. */
void empty_stub_handler(void)
{
}

/* Dispatches a train command: spawns a type-83 object or resets the enemy slot table. */
uint32_t dispatch_object_spawn_command(uint32_t result, uint16_t command, uint32_t table)
{
	switch ((uint32_t)(int16_t)command)
	{
	case 0:
		return spawn_type_minus_83(table);
	case 4:
		reset_enemy_slot_table(table);
		return result;
	}
	unreachable();
}

/* Loads the type 83 object data from its parts table, sets the object's position and its four sub-object
   flags, then returns the loaded count. */
uint32_t spawn_type_minus_83(uint32_t table)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	data_pointer = type_minus_83_parts_ADDRESS;
	load_object_data_from_table(table, &d4, &ignored, &data_pointer);
	io_write32(table + 0x4Cu, 0x38F64u);
	io_write8(table + 6u, 0x40u);
	io_write8(table + 0x86u, 0x40u);
	io_write8(table + 0x106u, 0x40u);
	io_write8(table + 0x186u, 0x40u);
	io_write8(table + 0x13u, 0x2Bu);
	io_write8(table + 0x31u, io_read8(table + 0x31u) + 1u);
	return d4;
}

/* Clears the enemy slot table at the given address when the global flag is set or the object's word at
   0x50 plus 0x30 is negative. */
void reset_enemy_slot_table(uint32_t table)
{
	if (unk_1060AD != 0u || (int16_t)(io_read16(table + 0x50u) + 0x30u) < 0)
		clear_enemy_slot_table(table);
}

/* Spawns the boss's sprite groups when its spawn state has no active group left, advancing the scroll
   and resetting the combat state. */
void boss_spawn_on_clear(uint32_t boss, uint32_t *p_sprite_flags, uint32_t *p_animation_link, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_flags_2, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t sprite_flags = *p_sprite_flags;
	uint32_t animation_link = *p_animation_link;
	uint32_t carry = 0;
	uint8_t d2 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, sprite_index = 0;
	uint16_t t1 = 0, t2 = 0;

	if (io_read8(boss + 0xFAu) != 0u)
	{
		if (io_read8(boss + 0xFAu) == 1u)
		{
			io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x8000u);
			io_write8(boss + 0x60u, 0u);
			io_write8(boss + 0x6Cu, 0u);
			io_write8(boss + 0x13u, 0u);
			sprite_flags = (sprite_flags & ~0xFFFFu) | io_read16(boss + 0x22u);
			t1 = sprite_flags & 0x4C06u;
			sprite_flags = (sprite_flags & ~0xFFFFu) | t1;
			if (t1 == 0u)
			{
				if (io_read8(boss + 0x2Cu) == 4u)
				{
					io_write8(boss + 6u, io_read8(boss + 0xE4u));
					io_write8(boss + 0x83u, io_read8(boss + 0x83u) & ~8u);
					io_write8(boss + 0x103u, io_read8(boss + 0x103u) & ~8u);
					io_write8(boss + 0x183u, io_read8(boss + 0x183u) & ~8u);
					io_write8(boss + 0x203u, io_read8(boss + 0x203u) & ~8u);
					io_write8(boss + 0x283u, io_read8(boss + 0x283u) & ~8u);
				}
				if ((io_read8(boss + 0x23u) & 1u) != 0u)
					carry = advance_sprite_scroll(boss);
				if ((io_read8(boss + 3u) & 0x20u) != 0u)
					boss_stage_enter_left(boss, &sprite_flags, &animation_link, p_sprite_index, p_sprite_attributes, &ignored_2, p_sprite_flags_2, &ignored_4, p_source_data, p_source_data_2, &carry);
				else
				{
					io_write8(boss + 0x31u, 5u);
					io_write8(boss + 0x35u, 0x43u);
					sprite_index = 0xAu;
					boss_spawn_first_group(boss, &sprite_index, &animation_link, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
					sprite_flags = 9u;
					boss_spawn_followup_group(boss, &sprite_flags, &animation_link, p_sprite_index, p_sprite_attributes, &ignored_2, p_sprite_flags_2, &ignored_4, p_source_data, p_source_data_2, &carry);
					io_write16(boss + 0x78u, 0x200u);
					io_write8(boss + 0xBu, 0u);
					io_write8(boss + 0x26u, 0x40u);
					io_write8(boss + 0xCCu, 0x40u);
					carry = reset_object_combat_state(boss);
					io_write8(boss + 2u, io_read8(boss + 2u) | 2u);
				}
			}
		}
		else
		{
			io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x8000u);
			io_write8(boss + 0x60u, 0u);
			io_write8(boss + 0x6Cu, 0u);
			io_write8(boss + 0x13u, 0u);
			sprite_flags = (sprite_flags & ~0xFFFFu) | io_read16(boss + 0x22u);
			t2 = sprite_flags & 0x6C06u;
			sprite_flags = (sprite_flags & ~0xFFFFu) | t2;
			if (t2 == 0u)
			{
				if (io_read8(boss + 0x2Cu) == 4u)
				{
					io_write8(boss + 6u, io_read8(boss + 0xE4u));
					io_write8(boss + 0x83u, io_read8(boss + 0x83u) & ~8u);
					io_write8(boss + 0x103u, io_read8(boss + 0x103u) & ~8u);
					io_write8(boss + 0x183u, io_read8(boss + 0x183u) & ~8u);
					io_write8(boss + 0x203u, io_read8(boss + 0x203u) & ~8u);
					io_write8(boss + 0x283u, io_read8(boss + 0x283u) & ~8u);
				}
				if ((io_read8(boss + 0x23u) & 1u) != 0u)
					carry = advance_sprite_scroll(boss);
				if ((io_read8(boss + 3u) & 0x20u) != 0u)
					boss_stage_enter_left(boss, &sprite_flags, &animation_link, p_sprite_index, p_sprite_attributes, &ignored_2, p_sprite_flags_2, &ignored_4, p_source_data, p_source_data_2, &carry);
				else
				{
					io_write8(boss + 0x31u, 5u);
					sprite_flags = (sprite_flags & ~0xFFu) | 0x4Fu;
					animation_link = (animation_link & ~0xFFFFu) | 0xFE00u;
					d2 = 0x10u;
					r70 = (r70 & ~0xFFu) | 0x10u;
					if (io_read16(boss + 0x54u) < 0x50u)
					{
						io_write8(boss + 0xBu, d2);
						io_write8(boss + 0x35u, sprite_flags);
						io_write16(boss + 0x78u, animation_link);
						sprite_index = 0xAu;
						boss_spawn_first_group(boss, &sprite_index, &animation_link, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
						sprite_flags = 9u;
						boss_spawn_followup_group(boss, &sprite_flags, &animation_link, p_sprite_index, p_sprite_attributes, &ignored_2, p_sprite_flags_2, &ignored_4, p_source_data, p_source_data_2, &carry);
						carry = reset_object_combat_state(boss);
					}
					else
					{
						sprite_flags = (sprite_flags & ~0xFFu) | (uint8_t)(sprite_flags + 1u);
						animation_link = (animation_link & ~0xFFFFu) | (uint16_t)(0u - animation_link);
						d2 = 0u;
						r70 &= ~0xFFu;
						if (io_read16(boss + 0x54u) < 0x90u)
						{
							io_write8(boss + 0xBu, d2);
							io_write8(boss + 0x35u, sprite_flags);
							io_write16(boss + 0x78u, animation_link);
							sprite_index = 0xAu;
							boss_spawn_first_group(boss, &sprite_index, &animation_link, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
							sprite_flags = 9u;
							boss_spawn_followup_group(boss, &sprite_flags, &animation_link, p_sprite_index, p_sprite_attributes, &ignored_2, p_sprite_flags_2, &ignored_4, p_source_data, p_source_data_2, &carry);
							carry = reset_object_combat_state(boss);
						}
						else
						{
							io_write8(boss + 0x35u, 0x54u);
							carry = reset_object_combat_state(boss);
							r67 = (r67 & ~0xFFu) | (animation_link & 0xFFu);
						}
					}
				}
			}
		}
	}
	*p_sprite_flags = sprite_flags;
	*p_animation_link = animation_link;
}

/* Checks the boss's action flags and spawn conditions, then spawns the boss or resets its state when the
   action sequence finishes. */
void check_boss_spawn_ready(uint32_t boss, uint32_t *p_action_flags, uint32_t *p_sprite_flags, uint32_t *p_y_position, uint32_t *p_sprite_word, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t action_flags = *p_action_flags;
	uint32_t sprite_flags = *p_sprite_flags;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0;

	if ((unk_106119 & 0x20u) != 0u)
	{
		action_flags = (action_flags & ~0xFFFFu) | io_read16(boss + 0x22u);
		t1 = action_flags & 0x5E7Eu;
		action_flags = (action_flags & ~0xFFFFu) | t1;
		if (t1 == 0u)
		{
			io_write8(boss + 0x60u, 0u);
			io_write8(boss + 0x6Cu, 0u);
			io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x8000u);
			io_write8(boss + 0x13u, 0u);
			if (io_read8(boss + 0x2Eu) != 0u)
				init_boss_from_spawn_params(boss, &action_flags, &sprite_flags, p_y_position, p_sprite_word, p_active_flag, p_source_data, p_source_data_2);
			else if ((io_read8(boss + 3u) & 0x20u) != 0u)
				boss_stage_enter_left(boss, &action_flags, &sprite_flags, p_y_position, p_sprite_word, &ignored, p_active_flag, &ignored_2, p_source_data, p_source_data_2, &carry);
			else
			{
				io_write8(boss + 0x31u, 5u);
				io_write8(boss + 0x6Cu, 0u);
				io_write8(boss + 0x35u, 0x57u);
			}
		}
	}
	else if ((unk_104302 & 0x80u) != 0u)
	{
		io_write8(boss + 0x60u, 0u);
		io_write8(boss + 0x6Cu, 0u);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x8000u);
		action_flags = (action_flags & ~0xFFFFu) | io_read16(boss + 0x22u);
		sprite_flags = (sprite_flags & ~0xFFFFu) | (uint16_t)action_flags;
		t2 = sprite_flags & 0x402u;
		sprite_flags = (sprite_flags & ~0xFFFFu) | t2;
		r67 = sprite_flags;
		if (t2 != 0u)
		{
			sprite_flags = (sprite_flags & ~0xFFu) | 0x10u;
			r67 = (r67 & ~0xFFu) | (sprite_flags & 0xFFu);
			if ((int16_t)io_read16(boss + 0x78u) < 0)
				io_write8(boss + 0xBu, sprite_flags);
			else if (io_read16(boss + 0x78u) != 0u)
			{
				sprite_flags &= ~0xFFu;
				r67 &= ~0xFFu;
				io_write8(boss + 0xBu, sprite_flags);
			}
			if (unk_104300 == 5u && io_read16(boss + 0x78u) == 0u)
				io_write8(boss + 0xBu, 0u);
		}
		t3 = action_flags & 0x5E7Eu;
		action_flags = (action_flags & ~0xFFFFu) | t3;
		if (t3 == 0u)
			reset_boss_after_spawn(boss, &action_flags, &sprite_flags, p_y_position, p_sprite_word, p_active_flag, p_source_data, p_source_data_2);
	}
	else if ((unk_1060AD & 1u) != 0u)
	{
		if (unk_104318 == 0u)
			io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0x7FFFu);
		else
		{
			io_write8(boss + 0x60u, 0u);
			io_write8(boss + 0x6Cu, 0u);
			io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x8000u);
			action_flags = (action_flags & ~0xFFFFu) | io_read16(boss + 0x22u);
			sprite_flags = (sprite_flags & ~0xFFFFu) | (uint16_t)action_flags;
			t2 = sprite_flags & 0x402u;
			sprite_flags = (sprite_flags & ~0xFFFFu) | t2;
			r67 = sprite_flags;
			if (t2 != 0u)
			{
				sprite_flags = (sprite_flags & ~0xFFu) | 0x10u;
				r67 = (r67 & ~0xFFu) | (sprite_flags & 0xFFu);
				if ((int16_t)io_read16(boss + 0x78u) < 0)
					io_write8(boss + 0xBu, sprite_flags);
				else if (io_read16(boss + 0x78u) != 0u)
				{
					sprite_flags &= ~0xFFu;
					r67 &= ~0xFFu;
					io_write8(boss + 0xBu, sprite_flags);
				}
				if (unk_104300 == 5u && io_read16(boss + 0x78u) == 0u)
					io_write8(boss + 0xBu, 0u);
			}
			t3 = action_flags & 0x5E7Eu;
			action_flags = (action_flags & ~0xFFFFu) | t3;
			if (t3 == 0u)
				reset_boss_after_spawn(boss, &action_flags, &sprite_flags, p_y_position, p_sprite_word, p_active_flag, p_source_data, p_source_data_2);
		}
	}
	*p_action_flags = action_flags;
	*p_sprite_flags = sprite_flags;
}

/* Resets the boss's spawn flag and either spawns the initial group or sets the boss's action to idle. */
void reset_boss_after_spawn(uint32_t boss, uint32_t *p_action_flags, uint32_t *p_sprite_flags, uint32_t *p_y_position, uint32_t *p_sprite_word, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	io_write8(boss + 0x13u, 0u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x8000u);
	if (io_read8(boss + 0x2Eu) != 0u)
		init_boss_from_spawn_params(boss, p_action_flags, p_sprite_flags, p_y_position, p_sprite_word, p_active_flag, p_source_data, p_source_data_2);
	else if ((io_read8(boss + 0x36u) & 4u) == 0u || (io_read8(boss + 3u) & 0x20u) == 0u)
	{
		io_write8(boss + 0x31u, 5u);
		io_write8(boss + 0x6Cu, 0u);
		io_write8(boss + 0x35u, 0x2Du);
	}
	else
		boss_stage_enter_left(boss, p_action_flags, p_sprite_flags, p_y_position, p_sprite_word, &ignored, p_active_flag, &ignored_2, p_source_data, p_source_data_2, &carry);
}

/* Spawns the boss's initial sprite group by calling select_sprite_index_and_spawn_boss_groups with the
   boss's action parameters. */
void init_boss_from_spawn_params(uint32_t boss, uint32_t *p_action_type, uint32_t *p_sprite_word, uint32_t *p_y_position, uint32_t *p_sprite_flags, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	select_sprite_index_and_spawn_boss_groups(boss, p_action_type, p_sprite_word, p_y_position, p_sprite_flags, &ignored, p_active_flag, &ignored_2, p_source_data, p_source_data_2, &carry);
}

/* Sets the object's word at offset 0x54 to a walk speed from a table, indexed by the object's direction
   at offset 0x20. */
void set_horse_walk_speed(uint32_t object)
{
	io_write16(object + 0x54u, mem_read16(TABLE32(data_067a76, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104300 << 2)) + (uint16_t)((io_read8(object + 0x20u) & 3u) << 1)));
}

/* Decrements the boss's timer each frame, plays a sound and returns when it reaches zero, otherwise
   ticks the boss's action. */
void decrement_boss_timer_and_tick(uint32_t boss, uint32_t *p_timer, uint32_t *p_sprite_flags, uint32_t *p_y_position, uint32_t *p_sprite_word, uint32_t *p_unused_data, uint32_t *p_unused_data_a3, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t timer = *p_timer;
	uint8_t sound_byte = 0;
	uint32_t a1 = 0;

	if ((uint8_t)timer == 0u)
	{
		a1 = io_read32(boss + 0xE6u);
		mem_write8(a1, mem_read8(a1) + 1u);
		sound_byte = 0x6Eu;
		*p_source_data_2 = queue_or_play_sound(sound_byte, *p_source_data_2);
		return;
	}
	timer = (timer & ~0xFFu) | (uint8_t)(timer - 1u);
	*p_timer = timer;
	horse_rider_leave_mount(boss, p_timer, p_sprite_flags, p_y_position, p_sprite_word, p_unused_data, p_unused_data_a3, p_source_data, p_source_data_2);
}

/* Dismounts a horse rider by type: spawns the dismount animation, plays the sound, sets the priority
   flags, and updates the rider's sprite and animation state. */
void horse_rider_leave_mount(uint32_t horse_rider, uint32_t *p_dismount_type, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_table, uint32_t *p_sprite_data, uint32_t *p_sound_handle)
{
	uint32_t dismount_type = *p_dismount_type;
	uint32_t sound_handle = *p_sound_handle;
	uint32_t carry = 0, extend = 0;
	uint8_t d6 = 0, score_flags = 0, sound_byte = 0;
	uint32_t a1 = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0;
	uint16_t t1 = 0;

	io_write8(horse_rider + 0x6Fu, 0u);
	if ((uint8_t)dismount_type < 2u)
	{
		stack = (dismount_type & ~0xFF00u) | (r65 & 0xFF00u);
		set_sprite_priority_flags(horse_rider);
		sound_byte = 0x5Du;
		sound_handle = queue_or_play_sound(sound_byte, sound_handle);
		dismount_type = stack;
		d6 = 6u;
		if ((uint8_t)dismount_type != 0u)
			d6 = 0xAu;
		dismount_type = (dismount_type & ~0xFFu) | io_read8(horse_rider + 0xFFu);
		dismount_type = dismount_type & ~0xFFFCu;
		r65 = dismount_type;
		carry = (uint8_t)(dismount_type + 4u) < (uint8_t)dismount_type;
		extend = carry;
		dismount_type = (dismount_type & ~0xFFu) | (uint8_t)(dismount_type + 4u);
		score_flags = (uint8_t)(m68k_shift(M68K_LSL, 1u, (uint8_t)dismount_type, extend, 8) + d6);
		update_bonus_score_display(score_flags, p_animation_link, p_sprite_flags, p_sprite_attributes, p_sprite_data, &sound_handle);
	}
	else if ((uint8_t)dismount_type != 2u)
	{
		if ((io_read8(horse_rider + 0x27u) & 2u) != 0u)
		{
			set_sprite_priority_flags(horse_rider);
			sound_byte = 0x18u;
			sound_handle = queue_or_play_sound(sound_byte, sound_handle);
			d6 = 9u;
			dismount_type = (dismount_type & ~0xFFu) | io_read8(horse_rider + 0xFFu);
			dismount_type = dismount_type & ~0xFFFCu;
			r65 = dismount_type;
			carry = (uint8_t)(dismount_type + 4u) < (uint8_t)dismount_type;
			extend = carry;
			dismount_type = (dismount_type & ~0xFFu) | (uint8_t)(dismount_type + 4u);
			score_flags = (uint8_t)(m68k_shift(M68K_LSL, 1u, (uint8_t)dismount_type, extend, 8) + d6);
			update_bonus_score_display(score_flags, p_animation_link, p_sprite_flags, p_sprite_attributes, p_sprite_data, &sound_handle);
		}
		else
		{
			io_write8(horse_rider + 0x27u, io_read8(horse_rider + 0x27u) | 2u);
			if (io_read8(horse_rider + 0x31u) != 5u && io_read8(horse_rider + 0x2Cu) != 0u && io_read8(horse_rider + 0x2Eu) == 0u && io_read8(horse_rider + 0x75u) != 5u)
			{
				dismount_type = (dismount_type & ~0xFFFFu) | io_read16(horse_rider + 0x22u);
				t1 = dismount_type & 0xF824u;
				dismount_type = (dismount_type & ~0xFFFFu) | t1;
				r65 = dismount_type;
				if (t1 == 0u)
					horse_rider_update_animation(horse_rider, &dismount_type, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored, &ignored_2, p_sprite_table, p_sprite_data, &sound_handle);
			}
			dismount_type = (dismount_type & ~0xFFu) | io_read8(horse_rider + 0x1Bu);
			dismount_type = (dismount_type & ~0xFFu) | (uint8_t)(dismount_type << 1);
			io_write8(horse_rider + 0x1Bu, dismount_type);
			a1 = io_read32(horse_rider + 0xE6u);
			mem_write8(a1 + 0x11u, io_read8(horse_rider + 0x27u));
			mem_write8(a1 + 0x14u, io_read8(horse_rider + 0x1Bu));
			set_sprite_priority_flags(horse_rider);
			sound_byte = 0x18u;
			sound_handle = queue_or_play_sound(sound_byte, sound_handle);
		}
	}
	else if ((io_read8(horse_rider + 0x27u) & 1u) != 0u)
	{
		set_sprite_priority_flags(horse_rider);
		sound_byte = 0x18u;
		sound_handle = queue_or_play_sound(sound_byte, sound_handle);
		d6 = 9u;
		dismount_type = (dismount_type & ~0xFFu) | io_read8(horse_rider + 0xFFu);
		dismount_type = dismount_type & ~0xFFFCu;
		r65 = dismount_type;
		carry = (uint8_t)(dismount_type + 4u) < (uint8_t)dismount_type;
		extend = carry;
		dismount_type = (dismount_type & ~0xFFu) | (uint8_t)(dismount_type + 4u);
		score_flags = (uint8_t)(m68k_shift(M68K_LSL, 1u, (uint8_t)dismount_type, extend, 8) + d6);
		update_bonus_score_display(score_flags, p_animation_link, p_sprite_flags, p_sprite_attributes, p_sprite_data, &sound_handle);
	}
	else
	{
		io_write8(horse_rider + 0x27u, io_read8(horse_rider + 0x27u) | 1u);
		a1 = io_read32(horse_rider + 0xE6u);
		mem_write8(a1 + 0x11u, io_read8(horse_rider + 0x27u));
		mem_write8(a1 + 0x14u, io_read8(horse_rider + 0x1Bu));
		set_sprite_priority_flags(horse_rider);
		sound_byte = 0x18u;
		sound_handle = queue_or_play_sound(sound_byte, sound_handle);
	}
	*p_dismount_type = dismount_type;
	*p_sound_handle = sound_handle;
}

/* Loads the horse rider's state byte and delegates to the common state machine runner to execute the
   current step. */
void run_horse_rider_state_step(uint32_t *p_action_word, uint32_t *p_sprite_count, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_closest_distance, uint32_t *p_source_data_2, uint32_t *p_horse_rider, uint32_t *p_source_data, uint32_t *p_object_slot)
{
	uint32_t carry = 0;
	uint32_t action_table = 0, ignored = 0, ignored_2 = 0;

	action_table = code_table_051f60_ADDRESS;
	*p_action_word = (*p_action_word & ~0xFFu) | io_read8(*p_horse_rider + 0x70u);
	run_object_action_dispatch(action_table, p_action_word, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_closest_distance, &ignored, p_source_data_2, p_horse_rider, &ignored_2, p_source_data, p_object_slot, &carry);
}

/* Updates the horse rider each frame, handling dismount, sprite loading, boss group spawning, scroll and
   mount animation. */
void handle_horse_rider_frame(uint32_t horse_rider, uint32_t *p_facing_direction, uint32_t *p_action_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_pointer, uint32_t *p_carry)
{
	uint32_t facing_direction = *p_facing_direction;
	uint32_t action_flags = *p_action_flags;
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, sprite_index = 0;
	uint32_t stack = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	if (io_read8(horse_rider + 0x2Cu) == 4u)
	{
		facing_direction = (facing_direction & ~0xFFu) | io_read8(horse_rider + 0xBu);
		facing_direction = (facing_direction & ~0xFFu) | (uint8_t)(facing_direction + 8u);
		facing_direction = (facing_direction & ~0xFFu) | (uint8_t)(facing_direction << 3);
		clamp_horse_anim_frame((uint8_t)facing_direction, horse_rider);
		io_write8(horse_rider + 0x12u, 0u);
		io_write8(horse_rider + 0x32u, 0u);
		carry = apply_scroll_speed_offset(horse_rider);
	}
	else
	{
		facing_direction = (facing_direction & ~0xFFFFu) | io_read16(horse_rider + 0x22u);
		action_flags = (action_flags & ~0xFFFFu) | (uint16_t)facing_direction;
		r67 = action_flags;
		t1 = facing_direction & 0xE804u;
		carry = 0u;
		facing_direction = (facing_direction & ~0xFFFFu) | t1;
		r65 = facing_direction;
		if (t1 == 0u)
		{
			carry = 0u;
			facing_direction = (facing_direction & ~0xFFFFu) | (uint16_t)action_flags;
			r65 = facing_direction;
			if ((action_flags & 0x100u) != 0u)
			{
				if ((action_flags & 0x10u) != 0u)
					horse_rider_reset_dismount_timer(horse_rider, &facing_direction, &action_flags, p_sprite_flags, p_sprite_attributes, &sprite_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_pointer, &carry);
				else
				{
					t2 = action_flags & 0x28u;
					carry = 0u;
					action_flags = (action_flags & ~0xFFFFu) | t2;
					r67 = action_flags;
					if (t2 == 0u)
					{
						carry = 0u;
						if (io_read8(horse_rider + 0x2Eu) == 0u)
						{
							carry = 0u;
							if (io_read8(horse_rider + 0x75u) == 0u)
							{
								t3 = io_read16(horse_rider + 0xD6u);
								carry = t3 == 0u;
								io_write16(horse_rider + 0xD6u, t3 - 1u);
								if (t3 == 1u)
								{
									io_write8(horse_rider + 0x75u, 7u);
									if (io_read8(horse_rider + 0x2Du) == 2u)
									{
										io_write8(horse_rider + 0x2Cu, io_read8(horse_rider + 0x2Du));
										io_write8(horse_rider + 0x75u, io_read8(horse_rider + 0x75u) + 1u);
										io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) | 0x1000u);
										horse_rider_load_sprites(horse_rider, &ignored_5, &sprite_count, &ignored_3, &ignored_4, &ignored_6);
										facing_direction = 0x11u;
										boss_spawn_next_wave(horse_rider, &facing_direction, &action_flags, p_sprite_flags, p_sprite_attributes, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_pointer, &carry);
									}
									else
									{
										horse_rider_load_sprites(horse_rider, &ignored_5, &sprite_count, &ignored_3, &ignored_4, &ignored_6);
										facing_direction = 0x25u;
										boss_spawn_followup_group(horse_rider, &facing_direction, &action_flags, p_sprite_flags, p_sprite_attributes, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_pointer, &carry);
									}
								}
							}
						}
					}
				}
			}
			else if ((action_flags & 8u) != 0u)
			{
				t4 = facing_direction & 0x402u;
				facing_direction = (facing_direction & ~0xFFFFu) | t4;
				r65 = facing_direction;
				if (t4 != 0u)
				{
					io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & ~0x81u);
					t5 = action_flags & 0x200u;
					carry = 0u;
					action_flags = (action_flags & ~0xFFFFu) | t5;
					r67 = action_flags;
					if (t5 == 0u)
					{
						io_write8(horse_rider + 0xCCu, 0x40u);
						spawn_boss_group_with_wraparound(horse_rider, p_sprite_attributes, p_active_flag, p_pointer);
						spawn_boss_group_with_sprite_data(horse_rider, &facing_direction, &action_flags, p_sprite_flags, p_sprite_attributes, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_pointer, &carry);
					}
				}
				else
				{
					if ((action_flags & 0x200u) == 0u)
					{
						io_write8(horse_rider + 0xCCu, 0x40u);
						spawn_boss_group_from_direction(horse_rider, p_sprite_attributes, p_active_flag, p_pointer);
						spawn_boss_group_with_sprite_data(horse_rider, &facing_direction, &action_flags, p_sprite_flags, p_sprite_attributes, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_pointer, &carry);
					}
					io_write16(horse_rider + 0x7Au, 0u);
					io_write16(horse_rider + 0x78u, 0u);
					carry = 0u;
					io_write16(horse_rider + 0x7Eu, 0u);
					io_write16(horse_rider + 0x7Cu, 0u);
				}
			}
			else if ((action_flags & 0x10u) != 0u)
			{
				if ((action_flags & 0x200u) == 0u)
				{
					io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) | 0x100u);
					carry = reset_object_combat_state(horse_rider);
					spawn_boss_group_from_timer(horse_rider, &facing_direction, &action_flags, p_sprite_flags, p_sprite_attributes, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_pointer);
					carry = advance_sprite_scroll(horse_rider);
					io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & ~0x81u);
					io_write16(horse_rider + 0x7Au, 0u);
					io_write16(horse_rider + 0x78u, 0u);
					carry = horse_rider_set_mount_anim(horse_rider);
				}
			}
			else
			{
				t6 = facing_direction & 0x402u;
				facing_direction = (facing_direction & ~0xFFFFu) | t6;
				r65 = facing_direction;
				if (t6 != 0u)
				{
					io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & ~0x81u);
					t7 = action_flags & 0x200u;
					carry = 0u;
					action_flags = (action_flags & ~0xFFFFu) | t7;
					r67 = action_flags;
					if (t7 == 0u)
					{
						if (io_read16(horse_rider + 0x78u) != 0u)
						{
							if ((int16_t)io_read16(horse_rider + 0x78u) >= 0)
							{
								facing_direction = (facing_direction & ~0xFFu) | io_read8(horse_rider + 0xCCu);
								if ((uint8_t)facing_direction >= 0x81u)
								{
									io_write8(horse_rider + 0x12u, 0u);
									io_write8(horse_rider + 0xCCu, 0u - io_read8(horse_rider + 0xCCu));
									facing_direction = (facing_direction & ~0xFFu) | io_read8(horse_rider + 0xCCu);
									action_flags |= (uint8_t)facing_direction;
									r67 |= action_flags & 0xFFu;
									io_write8(horse_rider + 0x26u, facing_direction);
									facing_direction = (facing_direction & ~0xFFu) | ((uint8_t)facing_direction >> 5);
									io_write8(horse_rider + 0x25u, facing_direction);
									io_write8(horse_rider + 0xBu, 0u);
									if ((uint8_t)action_flags >= 0x81u)
										io_write8(horse_rider + 0xBu, 0x10u);
								}
							}
							else
							{
								facing_direction = (facing_direction & ~0xFFu) | io_read8(horse_rider + 0xCCu);
								facing_direction = (facing_direction & ~0xFFu) | (uint8_t)(facing_direction - 1u);
								if ((uint8_t)facing_direction < 0x7Fu)
								{
									io_write8(horse_rider + 0x12u, 0u);
									io_write8(horse_rider + 0xCCu, 0u - io_read8(horse_rider + 0xCCu));
									facing_direction = (facing_direction & ~0xFFu) | io_read8(horse_rider + 0xCCu);
									action_flags |= (uint8_t)facing_direction;
									r67 |= action_flags & 0xFFu;
									io_write8(horse_rider + 0x26u, facing_direction);
									facing_direction = (facing_direction & ~0xFFu) | ((uint8_t)facing_direction >> 5);
									io_write8(horse_rider + 0x25u, facing_direction);
									io_write8(horse_rider + 0xBu, 0u);
									if ((uint8_t)action_flags >= 0x81u)
										io_write8(horse_rider + 0xBu, 0x10u);
								}
							}
						}
						facing_direction = (facing_direction & ~0xFFu) | io_read8(horse_rider + 0x25u);
						stack = facing_direction;
						carry = horse_rider_set_mount_anim(horse_rider);
						facing_direction = stack;
						r65 = facing_direction;
						carry = (uint8_t)facing_direction < 2u;
						if ((uint8_t)facing_direction != 2u)
						{
							carry = (uint8_t)facing_direction < 6u;
							if ((uint8_t)facing_direction != 6u)
								boss_group_spawner(horse_rider, &facing_direction, &action_flags, p_sprite_flags, p_sprite_attributes, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_pointer, &carry);
						}
					}
				}
				else if ((action_flags & 0x20u) != 0u)
				{
					io_write16(horse_rider + 0x7Eu, 0u);
					io_write16(horse_rider + 0x7Cu, 0u);
					carry = advance_sprite_scroll(horse_rider);
					io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & ~0x81u);
					io_write16(horse_rider + 0x7Au, 0u);
					io_write16(horse_rider + 0x78u, 0u);
					carry = horse_rider_set_mount_anim(horse_rider);
				}
				else
				{
					carry = 0u;
					if (io_read8(horse_rider + 0x2Eu) == 0u)
					{
						if ((action_flags & 0x200u) != 0u)
						{
							io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & ~0x80u);
							io_write16(horse_rider + 0x7Eu, 0u);
							io_write16(horse_rider + 0x7Cu, 0u);
							io_write16(horse_rider + 0x7Au, 0u);
							io_write16(horse_rider + 0x78u, 0u);
							if ((action_flags & 1u) != 0u)
								carry = reset_horse_anim_state(horse_rider);
							else
							{
								facing_direction = 1u;
								r65 = 1u;
								if (io_read8(horse_rider + 0x25u) == 0u)
								{
									facing_direction = 0x45u;
									r65 = 0x45u;
								}
								spawn_boss_group_plain(horse_rider, &facing_direction, &action_flags, p_sprite_flags, p_sprite_attributes, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_pointer);
								carry = reset_horse_anim_state(horse_rider);
							}
						}
						else
						{
							spawn_boss_group_with_facing(horse_rider, &facing_direction, &action_flags, p_sprite_flags, p_sprite_attributes, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_pointer);
							io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) | 0x100u);
							io_write16(horse_rider + 0x7Eu, 0u);
							io_write16(horse_rider + 0x7Cu, 0u);
							carry = advance_sprite_scroll(horse_rider);
							io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & ~0x81u);
							io_write16(horse_rider + 0x7Au, 0u);
							io_write16(horse_rider + 0x78u, 0u);
							carry = horse_rider_set_mount_anim(horse_rider);
						}
					}
					else if ((action_flags & 0x200u) == 0u)
					{
						sprite_index = 0x1Fu;
						boss_spawn_first_group(horse_rider, &sprite_index, &action_flags, &ignored, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, p_pointer);
						boss_group_spawn_facing_right(horse_rider, &facing_direction, p_sprite_flags, p_sprite_attributes, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_pointer, &carry);
						io_write16(horse_rider + 0x64u, 6u);
						io_write16(horse_rider + 0x66u, 0x15u);
						io_write16(horse_rider + 0x68u, 0u);
						io_write16(horse_rider + 0x6Au, 0u);
						io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) | 0x100u);
						io_write16(horse_rider + 0x7Eu, 0u);
						io_write16(horse_rider + 0x7Cu, 0u);
						carry = advance_sprite_scroll(horse_rider);
						io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & ~0x81u);
						io_write16(horse_rider + 0x7Au, 0u);
						io_write16(horse_rider + 0x78u, 0u);
						carry = horse_rider_set_mount_anim(horse_rider);
					}
				}
			}
		}
	}
	*p_facing_direction = facing_direction;
	*p_action_flags = action_flags;
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
	*p_carry = carry;
}

/* Derives the mount animation parameters from the rider's direction byte and resets the horse's
   animation state. */
uint32_t horse_rider_set_mount_anim(uint32_t horse_rider)
{
	io_write8(horse_rider + 0xCCu, (io_read8(horse_rider + 0xBu) + 8u) << 3);
	io_write8(horse_rider + 0x25u, (io_read8(horse_rider + 0xBu) >> 2) + 2u);
	return reset_horse_anim_state(horse_rider);
}

/* Resets the object's animation state by clearing its bytes at offsets 0x12, 0x32, and setting offset
   0x26 from a bit of the byte at offset 0x0B. */
uint32_t reset_horse_anim_state(uint32_t object)
{
	uint32_t carry = 0;

	io_write8(object + 0x12u, 0u);
	io_write8(object + 0x32u, 0u);
	carry = 0u;
	io_write8(object + 0x26u, ((io_read8(object + 0xBu) & 0x10u) + 8u) << 3);
	return carry;
}

/* Clamps the animation frame value stored at offset 0xF3 and the difference from offset 0xCC to a range
   of 0 to 4, writing the result to offset 0xF5. */
void clamp_horse_anim_frame(uint8_t frame, uint32_t object)
{
	uint8_t d1 = 0, d2 = 0;

	io_write8(object + 0xF3u, frame);
	d1 = io_read8(object + 0xCCu);
	d2 = (uint8_t)d1;
	d1 -= frame;
	frame -= d2;
	if (frame <= d1)
	{
		if (d1 >= 4u)
			d1 = 4u;
		io_write8(object + 0xF5u, d1);
		r70 = d2;
		return;
	}
	if (frame >= 4u)
		frame = 4u;
	io_write8(object + 0xF5u, 0u - frame);
	r70 = d2;
}

/* Spawns a boss group with fixed sprite data, sets the boss's facing direction and animation state, then
   clears the spawn signal. */
void spawn_boss_group_with_sprite_data(uint32_t boss, uint32_t *p_sprite_data, uint32_t *p_sprite_flags, uint32_t *p_count_out, uint32_t *p_sprite_attributes, uint32_t *p_count_3_2, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	*p_sprite_data = 0x1120101u;
	r65 = 0x1120101u;
	boss_group_spawn_with_direction(boss, p_sprite_data, p_sprite_flags, p_count_out, p_sprite_attributes, p_count_3_2, p_active_flag, p_source_data, p_object_slot, p_source_data_2, &carry);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x100u);
	io_write8(boss + 0x26u, 0x40u);
	io_write8(boss + 0x25u, 2u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x81u);
	io_write8(boss + 0x12u, 0u);
	carry = 0u;
	io_write8(boss + 0x32u, 0u);
	*p_carry = carry;
}

/* Updates the horse rider's state each frame, handling dismount, facing direction, spawn group
   selection, and animation transitions. */
void horse_rider_update_state(uint32_t horse_rider, uint32_t *p_direction_flags, uint32_t *p_state_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_flags, uint32_t *p_sprite_count, uint32_t *p_source_data, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry_flag, uint32_t *p_carry)
{
	uint32_t direction_flags = *p_direction_flags;
	uint32_t state_flags = *p_state_flags;
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = *p_carry;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint8_t t2 = 0, t3 = 0;
	uint16_t t1 = 0, t4 = 0, t5 = 0, t6 = 0;

	if (io_read8(horse_rider + 0x2Cu) == 4u)
	{
		direction_flags &= ~0xFFu;
		clamp_horse_anim_frame((uint8_t)direction_flags, horse_rider);
		io_write8(horse_rider + 0x12u, 1u);
		io_write8(horse_rider + 0x32u, 0u);
		carry = apply_scroll_speed_offset(horse_rider);
	}
	else
	{
		direction_flags = (direction_flags & ~0xFFFFu) | io_read16(horse_rider + 0x22u);
		state_flags = (state_flags & ~0xFFFFu) | (uint16_t)direction_flags;
		r67 = state_flags;
		t1 = direction_flags & 0xE804u;
		carry = 0u;
		direction_flags = (direction_flags & ~0xFFFFu) | t1;
		r65 = direction_flags;
		if (t1 == 0u)
		{
			if ((state_flags & 0x10u) != 0u)
			{
				if ((state_flags & 0x200u) == 0u)
				{
					t2 = io_read8(horse_rider + 0x12u);
					carry = t2 == 0u;
					if (t2 != 1u)
					{
						horse_rider_tick_if_dismounted(horse_rider, &direction_flags, &ignored_6, &ignored, p_sprite_flags, &sprite_count, p_source_data, &ignored_2, &ignored_3, &ignored_4, p_carry_flag, &carry);
						io_write8(horse_rider + 0x2Cu, io_read8(horse_rider + 0x2Du));
						direction_flags = (direction_flags & ~0xFFFFu) | 0x13Fu;
						r65 = direction_flags;
						spawn_boss_group_plain(horse_rider, &direction_flags, &ignored_6, &ignored, p_sprite_flags, p_source_data, &ignored_2, &ignored_3, &ignored_4, p_carry_flag);
						direction_flags = (direction_flags & ~0xFFFFu) | 0x140u;
						r65 = direction_flags;
						boss_group_spawn_facing_left(horse_rider, &direction_flags, &state_flags, p_sprite_attributes, p_sprite_flags, p_source_data, p_active_flag, p_object_slot, p_source_data_2, p_carry_flag);
						io_write8(horse_rider + 0x25u, 0u);
						carry = horse_rider_reset_after_mount(horse_rider);
						io_write16(horse_rider + 0x7Au, 0u);
						io_write16(horse_rider + 0x78u, 0u);
						carry = 0u;
						io_write16(horse_rider + 0x7Eu, 0u);
						io_write16(horse_rider + 0x7Cu, 0u);
					}
				}
			}
			else if ((state_flags & 0x20u) != 0u || (io_read8(horse_rider + 0xC0u) & 0x80u) != 0u)
				boss_turn_and_charge(horse_rider, &direction_flags, &state_flags, p_sprite_attributes, p_sprite_flags, p_source_data, p_active_flag, p_object_slot, p_source_data_2, p_carry_flag, &carry);
			else
			{
				t3 = io_read8(horse_rider + 0x12u);
				carry = t3 == 0u;
				if (t3 != 1u)
				{
					if ((state_flags & 8u) != 0u)
					{
						direction_flags = (direction_flags & ~0xFFFFu) | (uint16_t)state_flags;
						t4 = direction_flags & 0x402u;
						direction_flags = (direction_flags & ~0xFFFFu) | t4;
						r65 = direction_flags;
						if (t4 != 0u)
						{
							io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & ~0x180u);
							t5 = state_flags & 0x200u;
							carry = 0u;
							state_flags = (state_flags & ~0xFFFFu) | t5;
							r67 = state_flags;
							if (t5 == 0u)
							{
								io_write8(horse_rider + 0xCCu, 0u);
								spawn_boss_group_with_wraparound(horse_rider, p_sprite_flags, p_source_data, p_carry_flag);
								spawn_boss_group_alt_sprite(horse_rider, &direction_flags, &state_flags, p_sprite_attributes, p_sprite_flags, p_source_data, p_active_flag, p_object_slot, p_source_data_2, p_carry_flag, &carry);
							}
						}
						else if ((state_flags & 0x200u) != 0u)
						{
							io_write16(horse_rider + 0x7Au, 0u);
							io_write16(horse_rider + 0x78u, 0u);
							carry = 0u;
							io_write16(horse_rider + 0x7Eu, 0u);
							io_write16(horse_rider + 0x7Cu, 0u);
						}
						else
						{
							io_write8(horse_rider + 0xCCu, 0u);
							spawn_boss_group_from_direction(horse_rider, p_sprite_flags, p_source_data, p_carry_flag);
							spawn_boss_group_alt_sprite(horse_rider, &direction_flags, &state_flags, p_sprite_attributes, p_sprite_flags, p_source_data, p_active_flag, p_object_slot, p_source_data_2, p_carry_flag, &carry);
							io_write16(horse_rider + 0x7Au, 0u);
							io_write16(horse_rider + 0x78u, 0u);
							carry = 0u;
							io_write16(horse_rider + 0x7Eu, 0u);
							io_write16(horse_rider + 0x7Cu, 0u);
						}
					}
					else if (io_read8(horse_rider + 0x2Eu) != 0u)
					{
						if ((state_flags & 0x200u) != 0u)
						{
							io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & ~0x180u);
							io_write8(horse_rider + 0x32u, 0u);
							io_write8(horse_rider + 0x26u, 0u);
							io_write8(horse_rider + 0xCCu, 0u);
							carry = 0u;
							io_write8(horse_rider + 0x25u, 0u);
						}
						else
						{
							if ((state_flags & 0x402u) == 0u)
							{
								count = 1u;
								r65 = 1u;
								spawn_boss_group_plain(horse_rider, &count, &state_flags, &ignored, p_sprite_flags, p_source_data, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
								clear_horse_anim_fields(horse_rider);
							}
							else
							{
								count = 0x14u;
								r65 = 0x14u;
								spawn_boss_group_plain(horse_rider, &count, &state_flags, &ignored, p_sprite_flags, p_source_data, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
								set_object_scroll_position(horse_rider);
							}
							direction_flags = 0x2Eu;
							boss_spawn_followup_group(horse_rider, &direction_flags, &state_flags, p_sprite_attributes, p_sprite_flags, p_source_data, p_active_flag, p_object_slot, p_source_data_2, p_carry_flag, &carry);
							io_write8(horse_rider + 0x25u, 0u);
							carry = horse_rider_reset_after_mount(horse_rider);
						}
					}
					else if ((state_flags & 0x200u) != 0u)
					{
						t6 = state_flags & 0x402u;
						state_flags = (state_flags & ~0xFFFFu) | t6;
						r67 = state_flags;
						if (t6 == 0u)
						{
							clear_horse_anim_fields(horse_rider);
							io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & ~0x180u);
							io_write8(horse_rider + 0x32u, 0u);
							io_write8(horse_rider + 0x26u, 0u);
							io_write8(horse_rider + 0xCCu, 0u);
							carry = 0u;
							io_write8(horse_rider + 0x25u, 0u);
						}
						else
						{
							io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & ~0x180u);
							io_write8(horse_rider + 0x32u, 0u);
							io_write8(horse_rider + 0x26u, 0u);
							io_write8(horse_rider + 0xCCu, 0u);
							carry = 0u;
							io_write8(horse_rider + 0x25u, 0u);
						}
					}
					else if (io_read8(horse_rider + 0x2Cu) != 0u)
					{
						if ((state_flags & 0x402u) != 0u)
						{
							count = 0x46u;
							r65 = 0x46u;
							spawn_boss_group_plain(horse_rider, &count, &ignored_6, &ignored, p_sprite_flags, p_source_data, &ignored_2, &ignored_3, &ignored_4, p_carry_flag);
							set_object_scroll_position(horse_rider);
						}
						else
						{
							count = 0x45u;
							r65 = 0x45u;
							spawn_boss_group_plain(horse_rider, &count, &ignored_6, &ignored, p_sprite_flags, p_source_data, &ignored_2, &ignored_3, &ignored_4, p_carry_flag);
							clear_horse_anim_fields(horse_rider);
						}
						io_write8(horse_rider + 0x25u, 0u);
						direction_flags = 0x660042u;
						r65 = 0x660042u;
						boss_group_spawn_with_direction(horse_rider, &direction_flags, &state_flags, p_sprite_attributes, p_sprite_flags, p_source_data, p_active_flag, p_object_slot, p_source_data_2, p_carry_flag, &carry);
						horse_rider_tick_if_dismounted(horse_rider, &direction_flags, &state_flags, p_sprite_attributes, p_sprite_flags, &sprite_count, p_source_data, p_active_flag, p_object_slot, p_source_data_2, p_carry_flag, &carry);
						carry = horse_rider_reset_after_mount(horse_rider);
					}
					else
					{
						if ((state_flags & 0x402u) == 0u)
						{
							count = 1u;
							r65 = 1u;
							spawn_boss_group_plain(horse_rider, &count, &state_flags, &ignored, p_sprite_flags, p_source_data, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
							load_boss_sprites_set_state(horse_rider, &direction_flags, &state_flags, p_sprite_attributes, p_sprite_flags, &sprite_count, p_source_data, p_active_flag, p_object_slot, p_source_data_2, p_carry_flag);
							clear_horse_anim_fields(horse_rider);
						}
						else
						{
							count = 0x14u;
							r65 = 0x14u;
							spawn_boss_group_plain(horse_rider, &count, &state_flags, &ignored, p_sprite_flags, p_source_data, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
							load_boss_sprites_set_state(horse_rider, &direction_flags, &state_flags, p_sprite_attributes, p_sprite_flags, &sprite_count, p_source_data, p_active_flag, p_object_slot, p_source_data_2, p_carry_flag);
							set_object_scroll_position(horse_rider);
						}
						carry = advance_sprite_scroll(horse_rider);
						io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & ~0x181u);
						io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & ~0x180u);
						io_write8(horse_rider + 0x32u, 0u);
						io_write8(horse_rider + 0x26u, 0u);
						io_write8(horse_rider + 0xCCu, 0u);
						carry = 0u;
						io_write8(horse_rider + 0x25u, 0u);
					}
				}
			}
		}
	}
	*p_direction_flags = direction_flags;
	*p_state_flags = state_flags;
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
	*p_carry = carry;
}

/* Advances the sprite scroll, then clears the rider's animation state, scroll source, and direction
   flags to prepare for the dismounted state. */
uint32_t horse_rider_reset_after_mount(uint32_t horse_rider)
{
	uint32_t carry = 0;

	carry = advance_sprite_scroll(horse_rider);
	io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & ~0x181u);
	io_write8(horse_rider + 0x12u, 1u);
	io_write8(horse_rider + 0xCCu, 0u);
	io_write8(horse_rider + 0x32u, 0u);
	carry = 0u;
	io_write8(horse_rider + 0x26u, 0u);
	return carry;
}

/* Spawns a boss group with alternate fixed sprite data, sets the boss's facing direction and animation
   state, then clears the spawn signal. */
void spawn_boss_group_alt_sprite(uint32_t boss, uint32_t *p_sprite_data, uint32_t *p_sprite_flags, uint32_t *p_count_out, uint32_t *p_sprite_attributes, uint32_t *p_count_3_2, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	*p_sprite_data = 0x10A00FBu;
	r65 = 0x10A00FBu;
	boss_group_spawn_with_direction(boss, p_sprite_data, p_sprite_flags, p_count_out, p_sprite_attributes, p_count_3_2, p_active_flag, p_source_data, p_object_slot, p_source_data_2, &carry);
	io_write8(boss + 0x26u, 0u);
	io_write8(boss + 0x25u, 0u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x181u);
	io_write8(boss + 0x12u, 1u);
	carry = 0u;
	io_write8(boss + 0x32u, 0u);
	*p_carry = carry;
}

/* Advances the boss's riding animation, then either turns him to face right and spawn a charge group or
   turns him to face left and resets his riding state. */
void boss_turn_and_charge(uint32_t boss, uint32_t *p_frame_index, uint32_t *p_animation_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint16_t d0 = 0;

	if (io_read8(boss + 0x25u) != 0u)
		boss_handle_riding_frame(boss, p_frame_index, p_animation_index, p_sprite_flags, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_source_data_2, p_object_slot);
	carry = check_horse_facing_right(boss);
	if (carry)
	{
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0xA0u);
		d0 = 0x200u;
		if ((io_read8(boss + 0xBu) & 0x10u) != 0u)
			d0 = (uint16_t)(0u - d0);
		io_write16(boss + 0x78u, d0);
		io_write16(boss + 0x7Au, 0u);
		io_write8(boss + 0x32u, 0u);
		io_write32(boss + 0xE0u, io_read32(boss + 0x54u));
		io_write16(boss + 0xB6u, io_read16(boss + 0x36u));
		io_write8(boss + 0x26u, 0x40u);
		io_write8(boss + 0xCCu, 0x40u);
		io_write8(boss + 0x25u, 2u);
		boss_spawn_group_with_sound(boss, p_frame_index, p_animation_index, p_sprite_flags, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_source_data_2, p_object_slot, &carry);
	}
	else
	{
		io_write16(boss + 0x7Cu, 0x180u);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0xEFFFu);
		io_write8(boss + 0x25u, 0u);
		io_write8(boss + 0x12u, 1u);
		io_write8(boss + 0xCCu, 0u);
		io_write8(boss + 0x32u, 0u);
		carry = 0u;
		io_write8(boss + 0x26u, 0u);
	}
	*p_carry = carry;
}

/* Loads the boss's sprite sequence when it is moving or already spawned, otherwise spawns its first
   group. */
void boss_load_sprites_or_spawn(uint32_t boss, uint32_t *p_direction, uint32_t *p_flags, uint32_t *p_sprite_count, uint32_t *p_sprite_attributes, uint32_t *p_sprite_data, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_sprite_table, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t sprite_data = *p_sprite_data;

	if ((*p_flags & 0x80u) != 0u || (io_read8(boss + 0x2Eu) != 0u && (io_read8(boss + 0x22u) & 2u) != 0u))
		horse_rider_load_sprites(boss, p_direction, &sprite_data, p_sprite_table, p_source_data, p_source_data_2);
	else
	{
		*p_direction = 0u;
		boss_spawn_first_group(boss, p_direction, p_flags, p_sprite_count, p_sprite_attributes, p_count_3, p_active_flag, p_sprite_table, p_source_data, p_source_data_2);
	}
	*p_sprite_data = (*p_sprite_data & 0xFFFF0000u) | (sprite_data & 0xFFFFu);
}

/* Loads the boss's sprite sequence for the next wave and sets the boss state byte to nine. */
void load_boss_sprites_set_state(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t sprite_count = *p_sprite_count;

	boss_load_sprites_next_wave(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &sprite_count, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	io_write8(boss + 0x75u, 9u);
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
}

/* Reads the boss's wave word and either spawns group 0x6E, sets a script pointer when bit seven is set,
   or spawns a follow-up group with a sprite value chosen from the boss's state. */
void spawn_boss_group_6e_phase(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t animation_link = *p_animation_link;
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = 0;

	animation_link = (animation_link & ~0xFFFFu) | io_read16(boss + 0x22u);
	if (io_read8(boss + 0x2Cu) != 0u)
	{
		r67 = (r67 & ~0xFFu) | (animation_link & 0xFFu);
		boss_spawn_group_6e(boss, &sprite_index, &animation_link, p_sprite_flags, p_sprite_attributes, &sprite_count, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	}
	else if ((animation_link & 0x80u) != 0u)
	{
		r67 = (r67 & ~0xFFu) | (animation_link & 0xFFu);
		set_script_pointer_from_index(boss);
	}
	else
	{
		sprite_index = 0x24u;
		if (io_read8(boss + 0x20u) == 2u && (io_read8(boss + 0x27u) & 2u) != 0u)
			sprite_index = (uint8_t)(sprite_index + 1u);
		boss_spawn_followup_group(boss, &sprite_index, &animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
	}
	*p_sprite_index = sprite_index;
	*p_animation_link = animation_link;
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
}

/* Reads the boss's wave word into the full register and either spawns group 0x6E or selects the boss
   group facing direction. */
void spawn_boss_group_6e_direction(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t sprite_count = *p_sprite_count;

	*p_animation_link = io_read16(boss + 0x22u);
	r67 = *p_animation_link;
	if (io_read8(boss + 0x2Cu) != 0u)
		boss_spawn_group_6e(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &sprite_count, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	else
		select_boss_group_facing_direction(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
}

/* Spawns a follow-up boss group with sprite value 0x2E when the phase counter is set, otherwise spawns
   group 0x6E after ticking the horse rider. */
void boss_spawn_group_6e(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t animation_link = *p_animation_link;
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint16_t t1 = 0;

	if (io_read8(boss + 0x2Eu) != 0u)
	{
		if ((io_read8(boss + 0x22u) & 2u) == 0u)
		{
			sprite_index = (sprite_index & ~0xFFu) | 0x2Eu;
			boss_spawn_followup_group(boss, &sprite_index, &animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
		}
	}
	else
	{
		t1 = animation_link & 0x1000u;
		animation_link = (animation_link & ~0xFFFFu) | t1;
		r67 = animation_link;
		if (t1 == 0u)
		{
			horse_rider_tick_if_dismounted(boss, &ignored, &ignored_2, &ignored_3, p_sprite_attributes, &sprite_count, p_count, &ignored_4, &ignored_5, &ignored_6, p_object_slot, &carry);
			sprite_index = 0x6E0000u;
			r65 = 0x6E0000u;
			boss_group_spawn_with_direction(boss, &sprite_index, &animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
		}
	}
	*p_sprite_index = sprite_index;
	*p_animation_link = animation_link;
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
}

/* Reads the boss's wave word and either spawns group 0x6A, updates the facing byte when bit twelve is
   set, sets a script pointer when bit seven is set, or spawns a follow-up group. */
void spawn_boss_group_6a_phase(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t animation_link = *p_animation_link;
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = 0;

	animation_link = (animation_link & ~0xFFFFu) | io_read16(boss + 0x22u);
	if (io_read8(boss + 0x2Cu) != 0u)
	{
		r67 = (r67 & ~0xFFu) | (animation_link & 0xFFu);
		boss_spawn_group_6a(boss, p_sprite_index, &animation_link, p_sprite_flags, p_sprite_attributes, &sprite_count, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	}
	else if ((animation_link & 0x1000u) != 0u)
		r67 = (r67 & ~0xFFu) | (animation_link & 0xFFu);
	else if ((animation_link & 0x80u) != 0u)
	{
		r67 = (r67 & ~0xFFu) | (animation_link & 0xFFu);
		set_script_pointer_from_index(boss);
	}
	else
	{
		*p_sprite_index = 0x24u;
		boss_spawn_followup_group(boss, p_sprite_index, &animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
	}
	*p_animation_link = animation_link;
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
}

/* Reads the boss's wave word into the full register and either spawns group 0x6A or selects the boss
   group facing direction when bit twelve is clear. */
void spawn_boss_group_6a_direction(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t sprite_count = *p_sprite_count;
	uint32_t d1 = 0;

	d1 = io_read16(boss + 0x22u);
	r67 = d1;
	if (io_read8(boss + 0x2Cu) != 0u)
		boss_spawn_group_6a(boss, p_sprite_index, &d1, p_sprite_flags, p_sprite_attributes, &sprite_count, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	else if ((d1 & 0x1000u) == 0u)
		select_boss_group_facing_direction(boss, p_sprite_index, &d1, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	*p_animation_link = d1;
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
}

/* Spawns a follow-up boss group with sprite value 0x2E when the phase counter is set, otherwise spawns
   group 0x6A after ticking the horse rider. */
void boss_spawn_group_6a(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t animation_link = *p_animation_link;
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint16_t t1 = 0;

	if (io_read8(boss + 0x2Eu) != 0u)
	{
		if ((io_read8(boss + 0x22u) & 2u) == 0u)
		{
			sprite_index = (sprite_index & ~0xFFu) | 0x2Eu;
			boss_spawn_followup_group(boss, &sprite_index, &animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
		}
	}
	else
	{
		t1 = animation_link & 0x1000u;
		animation_link = (animation_link & ~0xFFFFu) | t1;
		r67 = animation_link;
		if (t1 == 0u)
		{
			horse_rider_tick_if_dismounted(boss, &ignored, &ignored_2, &ignored_3, p_sprite_attributes, &sprite_count, p_count, &ignored_4, &ignored_5, &ignored_6, p_object_slot, &carry);
			sprite_index = 0x6A0047u;
			r65 = 0x6A0047u;
			boss_group_spawn_with_direction(boss, &sprite_index, &animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
		}
	}
	*p_sprite_index = sprite_index;
	*p_animation_link = animation_link;
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
}

/* Reads the boss's wave word and either spawns group 0x72, updates the facing byte when bit twelve is
   set, sets a script pointer when bit seven is set, or spawns a follow-up group. */
void spawn_boss_group_72_phase(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t animation_link = *p_animation_link;
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = 0;

	animation_link = (animation_link & ~0xFFFFu) | io_read16(boss + 0x22u);
	if (io_read8(boss + 0x2Cu) != 0u)
	{
		r67 = (r67 & ~0xFFu) | (animation_link & 0xFFu);
		boss_spawn_group_72(boss, p_sprite_index, &animation_link, p_sprite_flags, p_sprite_attributes, &sprite_count, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	}
	else if ((animation_link & 0x1000u) != 0u)
		r67 = (r67 & ~0xFFu) | (animation_link & 0xFFu);
	else if ((animation_link & 0x80u) != 0u)
	{
		r67 = (r67 & ~0xFFu) | (animation_link & 0xFFu);
		set_script_pointer_from_index(boss);
	}
	else
	{
		*p_sprite_index = 0x24u;
		boss_spawn_followup_group(boss, p_sprite_index, &animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
	}
	*p_animation_link = animation_link;
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
}

/* Reads the boss state word and, depending on the phase flag, either spawns the follow-up group or
   selects the boss group facing direction. */
void spawn_boss_phase_group(uint32_t boss, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_spawn_offset)
{
	uint32_t sprite_data = *p_sprite_data;
	uint32_t sprite_index = 0;

	sprite_index = io_read16(boss + 0x22u);
	r67 = sprite_index;
	if (io_read8(boss + 0x2Cu) != 0u)
		boss_spawn_group_72(boss, p_sprite_flags, &sprite_index, p_sprite_attributes, p_sprite_count, &sprite_data, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_offset);
	else if ((sprite_index & 0x1000u) == 0u)
		select_boss_group_facing_direction(boss, p_sprite_flags, &sprite_index, p_sprite_attributes, p_sprite_count, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_offset);
	*p_sprite_index = sprite_index;
	*p_sprite_data = (*p_sprite_data & 0xFFFF0000u) | (sprite_data & 0xFFFFu);
}

/* Spawns a follow-up boss group with sprite value 0x2E when the phase counter is set, otherwise spawns
   group 0x72 after ticking the horse rider. */
void boss_spawn_group_72(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t animation_link = *p_animation_link;
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint16_t t1 = 0;

	if (io_read8(boss + 0x2Eu) != 0u)
	{
		if ((io_read8(boss + 0x22u) & 2u) == 0u)
		{
			sprite_index = (sprite_index & ~0xFFu) | 0x2Eu;
			boss_spawn_followup_group(boss, &sprite_index, &animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
		}
	}
	else
	{
		t1 = animation_link & 0x1000u;
		animation_link = (animation_link & ~0xFFFFu) | t1;
		r67 = animation_link;
		if (t1 == 0u)
		{
			horse_rider_tick_if_dismounted(boss, &ignored, &ignored_2, &ignored_3, p_sprite_attributes, &sprite_count, p_count, &ignored_4, &ignored_5, &ignored_6, p_object_slot, &carry);
			sprite_index = 0x72004Cu;
			r65 = 0x72004Cu;
			boss_group_spawn_with_direction(boss, &sprite_index, &animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
		}
	}
	*p_sprite_index = sprite_index;
	*p_animation_link = animation_link;
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
}

/* Decrements the horse rider's dismount timer and, once it reaches three, calls horse_rider_update if
   the rider is still active. */
void horse_rider_tick_if_dismounted(uint32_t horse_rider, uint32_t *p_state_byte, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_count, uint32_t *p_source_data, uint32_t *p_sprite_table, uint32_t *p_sprite_data, uint32_t *p_source_data_2, uint32_t *p_carry_flag, uint32_t *p_carry)
{
	uint32_t state_byte = *p_state_byte;
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = *p_carry;

	state_byte = (state_byte & ~0xFFu) | io_read8(horse_rider + 0x75u);
	state_byte = (state_byte & ~0xFFu) | (uint8_t)(state_byte - 1u);
	carry = (uint8_t)state_byte < 3u;
	if ((uint8_t)state_byte >= 3u)
	{
		carry = 0u;
		if (io_read8(horse_rider + 0x2Cu) != 0u)
			horse_rider_update(horse_rider, &state_byte, p_sprite_index, p_animation_link, p_sprite_flags, &sprite_count, p_source_data, p_sprite_table, p_sprite_data, p_source_data_2, p_carry_flag, &carry);
	}
	*p_state_byte = state_byte;
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
	*p_carry = carry;
}

/* Resets the horse rider's dismount counter from offset 0x2D, decrements it, and once it reaches three
   calls horse_rider_update unconditionally. */
void horse_rider_reset_dismount_timer(uint32_t horse_rider, uint32_t *p_state_byte, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_count, uint32_t *p_source_data, uint32_t *p_sprite_table, uint32_t *p_sprite_data, uint32_t *p_source_data_2, uint32_t *p_carry_flag, uint32_t *p_carry)
{
	uint32_t state_byte = *p_state_byte;
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = *p_carry;

	state_byte = (state_byte & ~0xFFu) | io_read8(horse_rider + 0x75u);
	state_byte = (state_byte & ~0xFFu) | (uint8_t)(state_byte - 1u);
	carry = (uint8_t)state_byte < 3u;
	if ((uint8_t)state_byte >= 3u)
	{
		io_write8(horse_rider + 0x2Cu, io_read8(horse_rider + 0x2Du));
		horse_rider_update(horse_rider, &state_byte, p_sprite_index, p_animation_link, p_sprite_flags, &sprite_count, p_source_data, p_sprite_table, p_sprite_data, p_source_data_2, p_carry_flag, &carry);
	}
	*p_state_byte = state_byte;
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
	*p_carry = carry;
}

/* Computes a script table entry from the object's index field and stores the address, then copies a byte
   into the object. */
void set_script_pointer_from_index(uint32_t object)
{
	io_write32(object + 0xC8u, steve_scripts_36_ADDRESS + (uint16_t)(((io_read16(object + 0xECu) - 5u) & 7u) << 2));
	io_write8(object + 0x17u, io_read8(object + 0xAu));
}

/* Replaces the low byte of direction with the object's facing byte and resets the object's timer when
   the direction does not match the expected one. */
uint32_t check_direction_and_reset_timer(uint8_t expected_direction, uint32_t direction, uint32_t object)
{
	direction = (direction & ~0xFFu) | io_read8(object + 0xBu);
	if ((uint8_t)direction != expected_direction)
		io_write16(object + 0x78u, 0u);
	return direction;
}

/* Reads the boss's facing direction, picks a script table, calls spawn_boss_group, and sets the boss's
   animation timing fields. */
void spawn_boss_group_from_direction(uint32_t boss, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_source_data_2)
{
	uint8_t d2_2 = 0;
	uint16_t d1 = 0, d2 = 0, d3 = 0;
	uint32_t a1 = 0, d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0;

	d0 = io_read16(boss + 0xECu);
	d1 = (uint16_t)(d0 - 0x11Eu);
	if (d1 < 8u)
	{
		d2 = 0xCDu;
		if ((io_read8(boss + 0x27u) & 2u) != 0u)
			d2 = 0x12Fu;
		d0 = (uint16_t)(d1 + d2);
	}
	a1 = steve_scripts_81_ADDRESS;
	d2 = 0x12Fu;
	d3 = 0xCDu;
	if ((io_read8(boss + 0x27u) & 2u) == 0u && (io_read8(boss + 0x20u) != 2u || io_read8(boss + 0xCCu) != 0xE0u))
	{
		a1 = 0x66188u;
		d2 = 0xCDu;
		d3 = 0x12Fu;
	}
	if ((uint16_t)(d0 - d2) >= 8u)
		d0 = (uint16_t)(d0 - d3 + d2);
	r67 = io_read8(boss + 0xAu);
	stack_C = d0;
	stack_8 = d2;
	stack = a1;
	r65 = d0;
	spawn_boss_group(boss, &d0, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
	d2_2 = (uint8_t)stack_8;
	io_write32(boss + 0x48u, stack + (uint16_t)(((stack_C - d2_2 + 1u) & 7u) << 2));
	io_write16(boss + 0x64u, 8u);
	io_write16(boss + 0x66u, 0xBu);
	io_write16(boss + 0x68u, 0u);
	io_write16(boss + 0x6Au, 0x21u);
	r70 = (r70 & ~0xFFu) | (d2_2 & 0xFFu);
}

/* Reads the boss's facing direction with wrapping, calls spawn_boss_group, and sets the boss's animation
   timing fields using a different script table. */
void spawn_boss_group_wrap_direction(uint32_t boss, uint32_t *p_direction, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_source_data_2)
{
	uint32_t direction = *p_direction;
	uint16_t d1 = 0, d2 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	direction = (direction & ~0xFFFFu) | io_read16(boss + 0xECu);
	d2 = 0xCDu;
	r70 = 0xCDu;
	if ((io_read8(boss + 0x27u) & 2u) != 0u)
	{
		d2 = 0x12Fu;
		r70 = 0x12Fu;
	}
	d1 = (uint16_t)(direction - d2);
	if (d1 < 8u)
		direction = (direction & ~0xFFFFu) | (uint16_t)(d1 + 0x11Eu);
	r67 = io_read8(boss + 0xAu);
	r65 = direction;
	spawn_boss_group(boss, &direction, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
	direction = (direction & ~0xFFFFu) | io_read16(boss + 0xECu);
	direction = (direction & ~0xFFFFu) | (uint16_t)(direction - 0x11Eu);
	direction = (direction & ~0xFFFFu) | (uint16_t)(direction + 1u);
	direction = direction & ~0xFFF8u;
	direction = (direction & ~0xFFFFu) | (uint16_t)(direction << 2);
	io_write32(boss + 0x48u, steve_scripts_74_ADDRESS + (uint16_t)direction);
	io_write16(boss + 0x64u, 8u);
	io_write16(boss + 0x66u, 6u);
	io_write16(boss + 0x68u, 2u);
	io_write16(boss + 0x6Au, 0x12u);
	*p_direction = direction;
}

/* Reads the boss's timer, applies a wraparound adjustment when a condition is met, then spawns a boss
   group with the result as sprite data. */
void spawn_boss_group_with_wraparound(uint32_t boss, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_source_data_2)
{
	uint16_t d2 = 0, d3 = 0;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	d0 = io_read16(boss + 0xECu);
	d2 = 0x12Du;
	d3 = 0xCBu;
	if ((io_read8(boss + 0x27u) & 2u) == 0u && (io_read8(boss + 0x2Du) != 2u || io_read8(boss + 0xCCu) != 0xE0u))
	{
		d2 = 0xCBu;
		d3 = 0x12Du;
	}
	if ((uint16_t)(d0 - d2) >= 2u)
		d0 = (uint16_t)(d0 - d3 + d2);
	r65 = d0;
	r70 = (r70 & ~0xFFu) | (d2 & 0xFFu);
	spawn_boss_group_plain(boss, &d0, &ignored, &ignored_2, p_sprite_attributes, p_count_3, &ignored_3, &ignored_4, &ignored_5, p_source_data_2);
}

/* Draws a background scroll layer or finds the closest sprite for a target, depending on the game mode. */
void draw_scroll_or_find_sprite(uint32_t scroll_object, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_result_carry, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	if (unk_104300 != 3u)
		draw_background_scroll_layer(scroll_object, p_tile_index, p_tile_offset, p_scroll_offset, p_tile_position, p_tile_data_table, p_tile_pattern_table, p_result_carry, &carry);
	else
		find_closest_sprite_for_target(scroll_object, p_tile_index, p_scroll_offset, p_tile_position, p_tile_data_table, p_tile_pattern_table, &carry);
	*p_carry = carry;
}

/* When the boss is active, calls boss_countdown_spawn_projectile and adjusts vertical speed on the last
   two frames; otherwise clears the boss's active flag. */
void boss_projectile_and_vertical_step(uint8_t direction, uint32_t boss, uint32_t *p_vertical_speed, uint32_t *p_attack_timer, uint32_t *p_sprite_flags, uint32_t *p_sound_data, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t vertical_speed = *p_vertical_speed;
	uint32_t attack_timer = *p_attack_timer;
	uint32_t carry = *p_carry;

	if (io_read8(boss + 0x2Eu) == 0u || (io_read8(boss + 0x22u) & 2u) == 0u)
	{
		io_write16(boss + 0x78u, (direction & ~0xFF00u) | (r65 & 0xFF00u));
		boss_countdown_spawn_projectile(boss, &attack_timer, p_sprite_flags, p_sound_data, p_source_data_2);
		io_write16(boss + 0x7Cu, 0u);
		vertical_speed = (vertical_speed & ~0xFFFFu) | io_read16(boss + 0x36u);
		vertical_speed = vertical_speed & ~0xFFF8u;
		vertical_speed = (vertical_speed & ~0xFFFFu) | (uint16_t)(vertical_speed - 1u);
		r67 = vertical_speed;
		carry = (uint16_t)vertical_speed == 0u;
		if ((uint16_t)vertical_speed == 1u)
		{
			vertical_speed = 0xFE80u;
			set_object_vertical_speed(boss, &vertical_speed, &carry);
		}
		else if ((uint16_t)vertical_speed == 0u)
		{
			vertical_speed = 0x180u;
			set_object_vertical_speed(boss, &vertical_speed, &carry);
		}
	}
	else
	{
		carry = 0u;
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x80u);
	}
	*p_vertical_speed = vertical_speed;
	*p_attack_timer = (*p_attack_timer & 0xFFFF0000u) | (attack_timer & 0xFFFFu);
	*p_carry = carry;
}

/* Counts down the boss's attack timer each frame and, when it reaches zero, spawns a projectile and
   plays a sound. */
void boss_countdown_spawn_projectile(uint32_t boss, uint32_t *p_sprite_flags, uint32_t *p_sprite_priority, uint32_t *p_sound_number, uint32_t *p_sound_data)
{
	uint32_t sprite_flags = *p_sprite_flags;
	uint8_t x_high_byte = 0;
	uint16_t y_high_byte = 0;
	uint32_t ignored = 0;
	uint8_t t1 = 0;

	if ((io_read16(boss + 0x36u) & 7u) != 4u)
		return;
	t1 = io_read8(boss + 0x32u);
	io_write8(boss + 0x32u, t1 - 1u);
	if (t1 != 1u)
		return;
	x_high_byte = 0x80u;
	r65 = 0x80u;
	y_high_byte = 0xCu;
	spawn_boss_projectile_type2(x_high_byte, y_high_byte, boss, &sprite_flags, p_sprite_priority, &ignored, p_sound_data);
	io_write8(boss + 0x32u, 0xCu);
	*p_sound_number = 0x14u;
	*p_sound_data = queue_or_play_sound((uint8_t)*p_sound_number, *p_sound_data);
	*p_sprite_flags = (*p_sprite_flags & 0xFFFF0000u) | (sprite_flags & 0xFFFFu);
}

/* Adds the stored scroll speed to the object's scroll position and resets the scroll source to the
   default value. */
uint32_t advance_sprite_scroll(uint32_t object)
{
	uint32_t carry = 0;
	uint16_t d0 = 0;

	d0 = (uint16_t)(io_read16(object + 0xAEu) + 0x21u);
	io_write16(object + 0x54u, io_read16(object + 0x54u) + d0);
	carry = 0u;
	io_write16(object + 0xAEu, 0xFFDFu);
	r65 = d0;
	return carry;
}

/* Reads the scroll speed offset from the table selected by the object's index, applies it to the scroll
   position, and stores the pointer to the offset for later use. */
uint32_t apply_scroll_speed_offset(uint32_t object)
{
	uint32_t carry = 0;
	uint16_t d0 = 0, d1 = 0;
	uint32_t a1 = 0, a2 = 0;

	d0 = (io_read8(object + 0xCCu) >> 3) & 0x1Eu;
	a1 = io_read32(object + 0xDCu);
	mem_write32(a1 + 0x40u, object);
	a2 = data_0483b4_ADDRESS + d0;
	io_write16(object + 0x50u, mem_read16(a1 + 0x50u) + (int8_t)DATA8(a2));
	a2++;
	d0 = (uint16_t)(int8_t)DATA8(a2);
	d1 = (uint16_t)(mem_read16(a1 + 0x54u) + d0);
	carry = 0u;
	io_write16(object + 0x54u, d1);
	r50 = a2;
	r65 = d0;
	r67 = d1 & 0xFFu;
	return carry;
}

/* Looks up sprite data and flags from a table indexed by the boss's state, applies flip and priority,
   then spawns a boss group facing right. */
void spawn_boss_group_with_phase_data(uint32_t boss, uint32_t *p_sprite_data, uint32_t *p_sprite_flags, uint32_t *p_count_out, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint16_t flags = 0;
	uint32_t a2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	a2 = data_053e22_ADDRESS + ((io_read8(boss + 0xCCu) >> 2) & 0x3Cu);
	flags = DATA16(a2);
	a2 += 2u;
	set_sprite_flip_priority(flags, boss);
	*p_sprite_data = DATA16(a2);
	r65 = *p_sprite_data;
	spawn_boss_group_plain(boss, p_sprite_data, p_sprite_flags, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
	boss_group_spawn_facing_right(boss, p_sprite_data, p_count_out, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2, &carry);
	r50 = a2;
	*p_carry = carry;
}

/* Sets the sprite flip flag on the object and its sub-objects, and when the flag is set copies the
   priority byte from the scroll data. */
void set_sprite_flip_priority(uint16_t flags, uint32_t object)
{
	uint8_t d0 = 0;

	if ((flags & 0x8000u) != 0u)
	{
		io_write8(object + 0xBu, (uint8_t)flags);
		io_write8(object + 0x83u, io_read8(object + 0x83u) | 8u);
		io_write8(object + 0x103u, io_read8(object + 0x103u) | 8u);
		io_write8(object + 0x183u, io_read8(object + 0x183u) | 8u);
		io_write8(object + 0x203u, io_read8(object + 0x203u) | 8u);
		io_write8(object + 0x283u, io_read8(object + 0x283u) | 8u);
		d0 = io_read8(object + 0xE4u);
		io_write8(object + 0x86u, d0);
		io_write8(object + 0x106u, d0);
		io_write8(object + 0x186u, d0);
		io_write8(object + 0x206u, d0);
		io_write8(object + 0x286u, d0);
		io_write8(object + 6u, mem_read8(io_read32(object + 0xDCu) + 6u) >> 1);
		return;
	}
	io_write8(object + 0xBu, (uint8_t)flags);
	io_write8(object + 0x83u, io_read8(object + 0x83u) & ~8u);
	io_write8(object + 0x103u, io_read8(object + 0x103u) & ~8u);
	io_write8(object + 0x183u, io_read8(object + 0x183u) & ~8u);
	io_write8(object + 0x203u, io_read8(object + 0x203u) & ~8u);
	io_write8(object + 0x283u, io_read8(object + 0x283u) & ~8u);
	io_write8(object + 6u, io_read8(object + 0xE4u));
}

/* Sets the boss's state for entering from the right, then calls boss_stage_enter_action and
   reset_object_combat_state. */
void boss_enter_right(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	io_write8(boss + 0x35u, 0x11u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x4000u);
	io_write16(boss + 0x36u, io_read16(boss + 0x36u) & 0xEFFFu);
	io_write16(boss + 0xB4u, 0x280u);
	io_write16(boss + 0xACu, io_read16(boss + 0x54u) + 8u);
	boss_stage_enter_action(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	carry = reset_object_combat_state(boss);
	*p_carry = carry;
}

/* Clears the sprite index and animation link, sets the scroll index to two, and calls
   boss_reappear_with_group to reposition the boss and spawn a group. */
void boss_reappear_setup_group(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	*p_sprite_index = 0u;
	*p_animation_link = 0u;
	r70 = (r70 & ~0xFFu) | 2u;
	boss_reappear_with_group(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
	*p_carry = carry;
}

/* Spawns a rider group around the boss only when the boss is not already in the process of spawning one. */
void boss_spawn_riders_if_ready(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	if ((io_read8(boss + 0x23u) & 0x20u) == 0u)
	{
		*p_sprite_index = 0u;
		r65 = 0u;
		boss_spawn_rider_group(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
	}
	*p_carry = carry;
}

/* Sets the spawn flags from the carry value and calls boss_spawn_rider_group, clearing the flags when
   the boss is off screen and no special spawn condition is met. */
void boss_spawn_riders_with_flags(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	uint32_t spawn_flags = *p_spawn_flags;
	uint32_t carry = *p_carry;

	spawn_flags = (spawn_flags & ~0xFFFFu) | 0x200u;
	r65 = spawn_flags;
	if ((unk_106118 & 8u) == 0u || (unk_106009 & 1u) != 0u || io_read32(boss + 0x54u) < 0xC90000u)
		boss_spawn_rider_group(boss, &spawn_flags, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_object_slot, p_carry_data, &carry);
	else
	{
		spawn_flags &= ~0xFFFFu;
		r65 = spawn_flags;
		boss_spawn_rider_group(boss, &spawn_flags, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_object_slot, p_carry_data, &carry);
	}
	*p_spawn_flags = spawn_flags;
	*p_carry = carry;
}

/* Sets the boss's facing to a second direction variant and then spawns its rider group. */
void set_direction_two_and_spawn(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	carry = set_object_direction_two(boss);
	clear_state_and_spawn_riders(boss, p_spawn_flags, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_object_slot, p_carry_data, &carry);
	*p_carry = carry;
}

/* Sets the boss to face left and then spawns its rider group. */
void set_facing_left_and_spawn(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	carry = set_object_facing_left(boss);
	clear_state_and_spawn_riders(boss, p_spawn_flags, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_object_slot, p_carry_data, &carry);
	*p_carry = carry;
}

/* Clears the boss's byte at offset 0xB, sets the spawn flags to 0x200, and then spawns its rider group. */
void clear_state_and_spawn_riders(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	*p_spawn_flags = 0x200u;
	io_write8(boss + 0xBu, 0u);
	r70 = (r70 & ~0xFFu) | 1u;
	boss_reappear_center_right(boss, p_spawn_flags, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_object_slot, p_carry_data, &carry);
	*p_carry = carry;
}

/* Sets a direction flag in the spawn data, checks a game state condition and the boss's timer, and then
   spawns the rider group with the appropriate direction. */
void spawn_riders_with_direction_check(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	uint32_t spawn_flags = *p_spawn_flags;
	uint32_t carry = *p_carry;

	spawn_flags = (spawn_flags & ~0xFFFFu) | 0xFE00u;
	r65 = spawn_flags;
	if ((unk_106118 & 8u) == 0u || (unk_106009 & 1u) == 0u || io_read32(boss + 0x54u) < 0xC90000u)
		boss_spawn_rider_group(boss, &spawn_flags, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_object_slot, p_carry_data, &carry);
	else
	{
		spawn_flags &= ~0xFFFFu;
		r65 = spawn_flags;
		boss_spawn_rider_group(boss, &spawn_flags, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_object_slot, p_carry_data, &carry);
	}
	*p_spawn_flags = spawn_flags;
	*p_carry = carry;
}

/* Spawns a group of riders or guards around the boss, resetting its scroll and throw state, playing a
   sound, and firing a projectile when facing right. */
void boss_spawn_rider_group(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	uint32_t spawn_flags = *p_spawn_flags;
	uint32_t carry = *p_carry;
	bool L_054F7E = false;
	uint8_t sound_byte = 0;
	uint16_t d0 = 0, d1 = 0, d2 = 0;
	uint32_t a1 = 0, a2 = 0, d0_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, stack_10 = 0;

	clear_object_walk_counter(boss);
	if ((io_read8(boss + 0x23u) & 8u) != 0u)
	{
		io_write16(boss + 0x78u, (spawn_flags & ~0xFF00u) | (r65 & 0xFF00u));
		io_write16(boss + 0x7Au, 0u);
		io_write8(boss + 0x32u, 0u);
		if ((io_read8(boss + 0x23u) & 1u) != 0u)
		{
			d1 = 0x107u;
			a1 = data_05506a_ADDRESS;
			d2 = 0x11Au;
			r70 = 0x11Au;
			a2 = data_05509a_ADDRESS;
			r50 = data_05509a_ADDRESS;
			d0 = (uint16_t)(io_read16(boss + 0x62u) - 0xECu);
			L_054F7E = d0 < 3u;
			if (!L_054F7E)
			{
				d1 = 0x104u;
				a1 = data_05505a_ADDRESS;
				d2 = 0x116u;
				r70 = 0x116u;
				a2 = data_05508a_ADDRESS;
				r50 = data_05508a_ADDRESS;
				d0 -= 0x90u;
				L_054F7E = d0 < 3u;
				if (!L_054F7E)
				{
					d1 = 0xE3u;
					a1 = data_05504a_ADDRESS;
					d2 = 0xEFu;
					r70 = 0xEFu;
					a2 = data_05507a_ADDRESS;
					r50 = data_05507a_ADDRESS;
					d0 -= 3u;
					L_054F7E = d0 < 3u;
				}
			}
			if (L_054F7E)
			{
				if ((io_read8(boss + 0x27u) & 2u) != 0u)
				{
					d1 = (uint16_t)d2;
					a1 = a2;
				}
				stack_8 = d1;
				stack = a1;
				stack_10 = (uint16_t)(d0 + d1);
				stack_C = io_read8(boss + 0x17u);
				spawn_boss_group_from_direction(boss, p_sprite_attributes, p_active_flag, p_carry_data);
				d0_2 = stack_10;
				r65 = d0_2;
				r67 = stack_C;
				spawn_boss_group_continuation(boss, &d0_2, &ignored, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, p_carry_data, &carry);
				d1 = (uint16_t)stack_8;
				a1 = stack;
				if (io_read8(boss + 0x17u) != 0u)
				{
					d0 = (uint16_t)(io_read16(boss + 0x62u) - d1);
					d0 = (uint16_t)((d0 & ~0xFFu) | (uint8_t)(d0 + 1u));
					if ((uint8_t)d0 == 3u)
						d0 = 0u;
					io_write32(boss + 0xC8u, DATA32(a1 + (uint16_t)((io_read8(boss + 0x20u) & 3u) << 2)) + (int16_t)((uint32_t)d0 << 2));
				}
			}
		}
		sound_byte = 0x1Cu;
		*p_carry_data = queue_or_play_sound(sound_byte, *p_carry_data);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 2u);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x181u);
		io_write8(boss + 0x35u, 0x16u);
		io_write16(boss + 0x7Cu, 0x480u);
		io_write16(boss + 0x7Eu, 0xFFC0u);
		io_write32(boss + 0xE0u, io_read32(boss + 0x54u));
		io_write16(boss + 0xB6u, io_read16(boss + 0x36u));
		spawn_flags = 0x12D00CBu;
		r65 = 0x12D00CBu;
		spawn_boss_group_with_special_flip(boss, &spawn_flags, p_sprite_flags, p_sprite_attributes, p_active_flag, p_carry_data);
		spawn_boss_group_with_position(boss, &spawn_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_object_slot, p_carry_data);
		clear_explosion_object(boss);
		boss_fire_projectile(boss, p_sprite_index, p_sprite_attributes, p_count, p_carry_data);
		io_write16(boss + 0x64u, 0xAu);
		io_write16(boss + 0x66u, 0xAu);
		io_write16(boss + 0x68u, 0xFFF8u);
		carry = 0u;
		io_write16(boss + 0x6Au, 0x2Au);
	}
	else if ((io_read8(boss + 0x23u) & 1u) == 0u || (io_read8(boss + 0x22u) & 2u) == 0u)
	{
		io_write16(boss + 0x78u, (spawn_flags & ~0xFF00u) | (r65 & 0xFF00u));
		io_write8(boss + 0x32u, 0u);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 2u);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x181u);
		io_write8(boss + 0x35u, 1u);
		boss_spawn_group_with_sound(boss, &spawn_flags, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_object_slot, p_carry_data, &carry);
	}
	else
	{
		io_write16(boss + 0xB2u, (spawn_flags & ~0xFF00u) | (r65 & 0xFF00u));
		io_write8(boss + 0x13u, 1u);
		carry = 0u;
		io_write8(boss + 0x35u, 0x1Au);
	}
	*p_spawn_flags = spawn_flags;
	*p_carry = carry;
}

/* Sets the boss's facing to a third direction variant and then spawns its rider group. */
void set_direction_three_and_spawn(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	carry = set_object_direction_three(boss);
	boss_face_right_reappear(boss, p_spawn_flags, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_object_slot, p_carry_data, &carry);
	*p_carry = carry;
}

/* Sets the boss to face right and then spawns its rider group. */
void set_facing_right_and_spawn(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	carry = set_object_facing_right(boss);
	boss_face_right_reappear(boss, p_spawn_flags, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_object_slot, p_carry_data, &carry);
	*p_carry = carry;
}

/* Sets the boss to face right, places it at the right edge of the screen, and reappears it with a group. */
void boss_face_right_reappear(uint32_t boss, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	*p_x_position = 0xFE00u;
	io_write8(boss + 0xBu, 0x10u);
	r70 = (r70 & ~0xFFu) | 1u;
	boss_reappear_center_right(boss, p_x_position, p_y_position, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_source_data, p_object_slot, p_carry_data, &carry);
	*p_carry = carry;
}

/* Resets the object's walk or action counter at offset 0x2C to zero if it equals four. */
void clear_object_walk_counter(uint32_t object)
{
	if (io_read8(object + 0x2Cu) == 4u)
		io_write8(object + 0x2Cu, 0u);
}

/* During the boss fight it dispatches the wave-spawning sub-state; when the game state equals 2 it
   checks player input and forces the decrement phase if a button is pressed. */
void update_boss_wave_state(uint32_t *p_wave_entity, uint32_t *p_spawn_delay, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_wave_table)
{
	uint32_t spawn_delay = *p_spawn_delay;
	uint32_t speed_x = *p_speed_x;
	uint8_t sound_byte = 0;
	uint32_t input_flags = 0;

	if (unk_106157 != 2u)
	{
		switch ((uint32_t)(int8_t)unk_10400B)
		{
		case 0:
			spawn_boss_wave_group(p_wave_entity, &spawn_delay, &speed_x, p_speed_y, p_wave_table);
			break;
		case 1:
			update_boss_wave_spawner(p_wave_entity, &spawn_delay, &speed_x, p_speed_y, p_wave_table);
			break;
		case 2:
			countdown_wave_spawn_timer();
			break;
		case 3:
			trigger_boss_spawn_sound();
			break;
		case 4:
			decrement_global_counter();
			break;
		}
	}
	else
	{
		update_player23_input_flags(&input_flags, &spawn_delay);
		speed_x = (speed_x & ~0xFFu) | (r76 & 0xFFu);
		if ((uint8_t)r67 != 0u || (uint8_t)input_flags != 0u || (uint8_t)spawn_delay != 0u || (uint8_t)speed_x != 0u)
		{
			if (unk_10400B < 4u)
			{
				sound_byte = 0xFEu;
				queue_or_play_sound(sound_byte, 0u);
				unk_10400A = 0x70u;
				unk_10400B = 4u;
			}
		}
		else
		{
			switch ((uint32_t)(int8_t)unk_10400B)
			{
			case 0:
				spawn_boss_wave_group(p_wave_entity, &spawn_delay, &speed_x, p_speed_y, p_wave_table);
				break;
			case 1:
				update_boss_wave_spawner(p_wave_entity, &spawn_delay, &speed_x, p_speed_y, p_wave_table);
				break;
			case 2:
				countdown_wave_spawn_timer();
				break;
			case 3:
				trigger_boss_spawn_sound();
				break;
			case 4:
				decrement_global_counter();
				break;
			}
		}
	}
	*p_spawn_delay = (*p_spawn_delay & 0xFFFF0000u) | (spawn_delay & 0xFFFFu);
	*p_speed_x = speed_x;
}

/* Activates the four boss sprites, spawns the first wave of enemies from the wave entity, sets a spawn
   delay, and plays a sound. */
void spawn_boss_wave_group(uint32_t *p_wave_entity, uint32_t *p_spawn_data, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_table_address)
{
	uint32_t spawn_data = *p_spawn_data;
	uint32_t extend = 0;
	uint8_t sound_byte = 0;
	uint32_t a4 = 0, a6 = 0, enemy = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	unk_106157 = 1u;
	enemy = SPRITE_RAM + 0x1C80u;
	set_enemy_state_to_five(enemy);
	enemy = SPRITE_RAM + 0x1F80u;
	set_enemy_state_to_five(enemy);
	enemy = SPRITE_RAM + 0x2280u;
	set_enemy_state_to_five(enemy);
	r49 = SPRITE_RAM + 0x2580u;
	enemy = SPRITE_RAM + 0x2580u;
	set_enemy_state_to_five(enemy);
	unk_10400A = 1u;
	unk_106185 = 0u;
	unk_10400B++;
	a4 = unk_10615C;
	*p_wave_entity = a4;
	if (a4 == 0u)
	{
		unk_106157 = 0u;
		return;
	}
	a6 = 0x5B356u;
	spawn_wave_from_entity(a4, p_wave_entity, &spawn_data, p_speed_x, p_speed_y, &ignored, &ignored_2, &ignored_3, p_table_address, &a6, &extend);
	unk_10400C = 0x14u;
	sound_byte = 0x8Bu;
	queue_or_play_sound(sound_byte, a6);
	*p_spawn_data = (*p_spawn_data & 0xFFFF0000u) | (spawn_data & 0xFFFFu);
}

/* Sets the enemy's state byte at offset 0x31 to 5 and its byte at offset 0x35 to 0x5B when the enemy is
   active. */
void set_enemy_state_to_five(uint32_t enemy)
{
	if (io_read8(enemy + 2u) != 0u)
	{
		io_write8(enemy + 0x31u, 5u);
		io_write8(enemy + 0x35u, 0x5Bu);
	}
}

/* Counts down the spawn delay, spawns the next boss wave when it expires, and cycles through three wave
   groups before advancing the boss phase counter. */
void update_boss_wave_spawner(uint32_t *p_command_stream, uint32_t *p_wave_state, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_table_address)
{
	uint32_t wave_state = *p_wave_state;
	uint32_t extend = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;
	uint8_t t1 = 0;

	spawn_boss_delayed_wave(p_command_stream, &wave_state, p_speed_x, p_speed_y, p_table_address);
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		a4 = unk_10615C;
		*p_command_stream = a4;
		if (a4 == 0u)
			unk_106157 = 0u;
		else
		{
			table_address = child_script_05b34e_ADDRESS;
			spawn_wave_from_entity(a4, p_command_stream, &wave_state, p_speed_x, p_speed_y, &ignored, &ignored_2, &ignored_3, p_table_address, &table_address, &extend);
			unk_10400A = 0x20u;
			unk_106185++;
			if (unk_106185 == 3u)
			{
				unk_106185 = 0u;
				unk_10400A = 0x14u;
				unk_10400C = 0x14u;
				unk_10400B++;
			}
		}
	}
	*p_wave_state = (*p_wave_state & 0xFFFF0000u) | (wave_state & 0xFFFFu);
}

/* Counts down a spawn delay and when it reaches one, spawns the next wave of enemies from the wave
   entity. */
void spawn_boss_delayed_wave(uint32_t *p_wave_entity, uint32_t *p_spawn_data, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_table_address)
{
	uint32_t spawn_data = *p_spawn_data;
	uint32_t extend = 0;
	uint32_t entity = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;
	uint8_t t1 = 0;

	if (unk_10400C == 0u)
		return;
	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 != 1u)
		return;
	entity = unk_10615C;
	table_address = 0x5B35Eu;
	spawn_wave_from_entity(entity, p_wave_entity, &spawn_data, p_speed_x, p_speed_y, &ignored, &ignored_2, &ignored_3, p_table_address, &table_address, &extend);
	*p_spawn_data = (*p_spawn_data & 0xFFFF0000u) | (spawn_data & 0xFFFFu);
}

/* Unused: Counts down a spawn delay and when it reaches one, plays a sound. */
void unreached_05b332(void)
{
	uint8_t sound_byte = 0;
	uint8_t t1 = 0;

	if (unk_10400C != 0u)
	{
		t1 = unk_10400C;
		unk_10400C = t1 - 1u;
		if (t1 == 1u)
		{
			sound_byte = 0x8Bu;
			queue_or_play_sound(sound_byte, 0u);
		}
	}
}

/* Counts down a spawn timer and when it reaches one, plays a sound and increments a wave counter. */
void countdown_wave_spawn_timer(void)
{
	uint8_t sound_byte = 0;
	uint8_t t1 = 0;

	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		sound_byte = 0x68u;
		queue_or_play_sound(sound_byte, 0u);
		unk_10400B++;
	}
}

/* When a boss spawn flag is set, plays a sound and resets the spawn timer and wave counter. */
void trigger_boss_spawn_sound(void)
{
	uint8_t sound_byte = 0;

	if (unk_106185 != 0u)
	{
		sound_byte = 0xFEu;
		queue_or_play_sound(sound_byte, 0u);
		unk_10400A = 0x70u;
		unk_10400B = 4u;
	}
}

/* Decrements a global counter and clears a separate flag variable when the counter reaches 1. */
void decrement_global_counter(void)
{
	uint8_t t1 = 0;

	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
		unk_106157 = 0u;
}

/* Activates the boss sprites with offset values in phase zero or clears the active sprite flag in phase
   one, based on the current boss phase counter. */
void process_boss_group_state(void)
{
	switch ((uint32_t)(int8_t)unk_10400B)
	{
	case 0:
		activate_boss_with_offset();
		return;
	case 1:
		clear_active_sprite_flag();
		return;
	}
}

/* Sets the four boss sprites to an active state with offset-based values, increments the wave counter,
   and plays a sound. */
void activate_boss_with_offset(void)
{
	uint8_t sound_byte = 0;
	uint32_t enemy = 0;

	enemy = SPRITE_RAM + 0x1C80u;
	set_enemy_state_with_offset(enemy);
	enemy = SPRITE_RAM + 0x1F80u;
	set_enemy_state_with_offset(enemy);
	enemy = SPRITE_RAM + 0x2280u;
	set_enemy_state_with_offset(enemy);
	r49 = SPRITE_RAM + 0x2580u;
	enemy = SPRITE_RAM + 0x2580u;
	set_enemy_state_with_offset(enemy);
	unk_10400B++;
	sound_byte = 0x95u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Sets the enemy's state byte at offset 0x31 to 5 and its byte at offset 0x35 to 0x3C or 0x3F depending
   on whether the byte at offset 0xC1 is zero. */
void set_enemy_state_with_offset(uint32_t enemy)
{
	uint8_t d0 = 0;

	if (io_read8(enemy + 2u) == 0u)
		return;
	d0 = 0x3Cu;
	if (io_read8(enemy + 0xC1u) == 0u)
		d0 = 0x3Fu;
	io_write8(enemy + 0x31u, 5u);
	io_write8(enemy + 0x35u, d0);
}

/* Scans four sprite slots for one that is not yet active, leaving it selected, or clears the active flag
   if all are active. */
void clear_active_sprite_flag(void)
{
	uint32_t carry = 0;
	uint32_t object = 0;

	r49 = SPRITE_RAM + 0x1C80u;
	object = SPRITE_RAM + 0x1C80u;
	carry = check_sprite_active(object);
	if (carry == 0u)
	{
		r49 = SPRITE_RAM + 0x1F80u;
		object = SPRITE_RAM + 0x1F80u;
		carry = check_sprite_active(object);
		if (carry == 0u)
		{
			r49 = SPRITE_RAM + 0x2280u;
			object = SPRITE_RAM + 0x2280u;
			carry = check_sprite_active(object);
			if (carry == 0u)
			{
				r49 = SPRITE_RAM + 0x2580u;
				object = SPRITE_RAM + 0x2580u;
				carry = check_sprite_active(object);
				if (carry == 0u)
					unk_106157 = 0u;
			}
		}
	}
}

/* Checks whether the sprite object is active and its sprite slot is still available. */
uint32_t check_sprite_active(uint32_t object)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint8_t t1 = 0;

	carry = 0u;
	if (io_read8(object + 2u) == 0u)
		return carry;
	t1 = io_read8(object + 0x35u);
	carry = t1 < 0x28u;
	if (t1 != 0x28u)
	{
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		return carry;
	}
	carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	return carry;
}
