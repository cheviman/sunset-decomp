/**
 *    Name:        game_32.c
 *    Description: the game's functions, part 32 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Writes an OR-combined wave value into the buffer at the current pointer and flags the buffer as dirty. */
void queue_or_wave_data(uint16_t wave_value)
{
	wave_value |= 0x1500u;
	advance_wave_buffer(wave_value);
	unk_1060AC = 1u;
}

/* Unused: Writes a fixed wave value into the buffer, flags the buffer as dirty, and sets a second dirty
   flag. */
void unreached_05ae1e(void)
{
	uint16_t value = 0;

	value = 0x1513u;
	advance_wave_buffer(value);
	unk_1060AC = 1u;
	unk_1061AB = 1u;
}

/* Adds a sound command to the wave buffer and flags that a wave sound is pending. */
void play_wave_sound(uint16_t sound_number)
{
	sound_number |= 0x1600u;
	advance_wave_buffer(sound_number);
	unk_1060AC = 1u;
}

/* Clears the scroll layer tile RAM by writing zero values across rows of tile data and resetting the
   tracking variables. */
void clear_scroll_layer_tiles(uint16_t count)
{
	uint8_t d0 = 0, d2 = 0;
	uint32_t a3 = 0, a4 = 0;
	uint16_t t1 = 0;

	io_write8(TILES_603900, 0u);
	unk_106118 &= ~4u;
	unk_106119 &= ~4u;
	d0 = 0u;
	d2 = 0u;
	unk_106132 = 0u;
	unk_10613E = 0u;
	unk_106136 = 0u;
	unk_106142 = 0u;
	unk_10613A = 0u;
	unk_106146 = 0u;
	unk_10612A = 0u;
	unk_10612C = 0u;
	unk_10612A = 0u;
	unk_10612C = 0u;
	count = (uint16_t)((count & ~0xFFu) | 0x1Fu);
	a3 = TILES_603400;
	a4 = TILES_603401;
	do
	{
		io_write8(a3, d0);
		io_write8(a3 + 2u, d0);
		io_write8(a4, d2);
		io_write8(a4 + 2u, d2);
		a4 += 0x20u;
		t1 = count - 1u;
		count = t1;
		a3 += 0x20u;
	} while (t1 != 0xFFFFu);
	r51 = a3;
}

/* Fills 31 blocks of tile RAM with a repeating colour pattern of two alternating pixel values. */
uint32_t init_tile_ram_pattern(void)
{
	uint16_t count = 0;
	uint32_t a6 = 0, d1 = 0, d2 = 0;
	uint16_t t1 = 0;

	a6 = TILE_RAM;
	d1 = 0u;
	d2 = 0x90909090u;
	count = 0x1Fu;
	do
	{
		io_write8(a6, d1 >> 24);
		io_write8(a6 + 2u, d1 >> 16);
		io_write8(a6 + 4u, d1 >> 8);
		io_write8(a6 + 6u, d1);
		io_write8(a6 + 1u, d2 >> 24);
		io_write8(a6 + 3u, d2 >> 16);
		io_write8(a6 + 5u, d2 >> 8);
		io_write8(a6 + 7u, d2);
		io_write8(a6 + 8u, d1 >> 24);
		io_write8(a6 + 0xAu, d1 >> 16);
		io_write8(a6 + 0xCu, d1 >> 8);
		io_write8(a6 + 0xEu, d1);
		io_write8(a6 + 9u, d2 >> 24);
		io_write8(a6 + 0xBu, d2 >> 16);
		io_write8(a6 + 0xDu, d2 >> 8);
		io_write8(a6 + 0xFu, d2);
		io_write8(a6 + 0x10u, d1 >> 24);
		io_write8(a6 + 0x12u, d1 >> 16);
		io_write8(a6 + 0x14u, d1 >> 8);
		io_write8(a6 + 0x16u, d1);
		io_write8(a6 + 0x11u, d2 >> 24);
		io_write8(a6 + 0x13u, d2 >> 16);
		io_write8(a6 + 0x15u, d2 >> 8);
		io_write8(a6 + 0x17u, d2);
		io_write8(a6 + 0x18u, d1 >> 8);
		io_write8(a6 + 0x1Au, d1);
		io_write8(a6 + 0x19u, d2 >> 8);
		io_write8(a6 + 0x1Bu, d2);
		io_write8(a6 + 0x64u, d1 >> 24);
		io_write8(a6 + 0x66u, d1 >> 16);
		io_write8(a6 + 0x68u, d1 >> 8);
		io_write8(a6 + 0x6Au, d1);
		io_write8(a6 + 0x65u, d2 >> 24);
		io_write8(a6 + 0x67u, d2 >> 16);
		io_write8(a6 + 0x69u, d2 >> 8);
		io_write8(a6 + 0x6Bu, d2);
		io_write8(a6 + 0x6Cu, d1 >> 24);
		io_write8(a6 + 0x6Eu, d1 >> 16);
		io_write8(a6 + 0x70u, d1 >> 8);
		io_write8(a6 + 0x72u, d1);
		io_write8(a6 + 0x6Du, d2 >> 24);
		io_write8(a6 + 0x6Fu, d2 >> 16);
		io_write8(a6 + 0x71u, d2 >> 8);
		io_write8(a6 + 0x73u, d2);
		io_write8(a6 + 0x74u, d1 >> 24);
		io_write8(a6 + 0x76u, d1 >> 16);
		io_write8(a6 + 0x78u, d1 >> 8);
		io_write8(a6 + 0x7Au, d1);
		io_write8(a6 + 0x75u, d2 >> 24);
		io_write8(a6 + 0x77u, d2 >> 16);
		io_write8(a6 + 0x79u, d2 >> 8);
		io_write8(a6 + 0x7Bu, d2);
		io_write8(a6 + 0x7Cu, d1 >> 8);
		io_write8(a6 + 0x7Eu, d1);
		io_write8(a6 + 0x7Du, d2 >> 8);
		io_write8(a6 + 0x7Fu, d2);
		a6 += 0x80u;
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	r67 = d1;
	r70 = d2;
	r74 = count;
	return a6;
}

/* Copies a graphics data table from ROM into work RAM in interleaved row blocks and stores the table
   pointers. */
void load_graphics_table(uint32_t *p_count, uint32_t *p_source_address)
{
	uint16_t count_2 = 0;
	uint32_t a4 = 0, count = 0, source_address = 0;
	uint16_t t1 = 0, t2 = 0;

	a4 = data_05d4fe;
	count_2 = 0x1Bu;
	source_address = 0x5D502u;
	do
	{
		count = 0x23u;
		do
		{
			mem_write8(a4, DATA8(source_address));
			source_address++;
			a4++;
			mem_write8(a4, DATA8(source_address));
			t1 = count - 1u;
			count = t1;
			source_address++;
			a4++;
		} while (t1 != 0xFFFFu);
		t2 = count_2 - 1u;
		count_2 = t2;
		a4 += 0x38u;
	} while (t2 != 0xFFFFu);
	unk_104136 = 0u;
	r52 = a4;
	r64 = count;
	r65 = count;
	r67 = count_2;
	*p_count = count;
	*p_source_address = source_address;
}

/* Raises the interrupt mask, stops sound, computes a block checksum and sends wave parameters and wave
   table data to the sound CPU, then restores the interrupt mask and video mode. */
void send_wave_intro_data(uint32_t *p_command_byte, uint32_t *p_data_pointer, uint32_t *p_next_state)
{
	uint32_t carry = 0;
	uint8_t parameter_four = 0, parameter_three = 0;
	uint32_t a1 = 0, d6 = 0, data_table = 0;

	set_interrupt_mask_six();
	unk_1040A1 &= ~4u;
	io_write8(TILES_603A00, unk_1040A1);
	send_sound_stop_command();
	a1 = unk_106400_ADDRESS;
	compute_block_checksum(&d6, &a1);
	parameter_three = (uint8_t)(r50 & 0xFFu);
	parameter_four = (uint8_t)(r51 & 0xFFu);
	send_sound_wave_parameters((uint8_t)d6, 0u, (uint8_t)a1, parameter_three, parameter_four);
	wait_for_vblank_status();
	r52 = 0x5AF9Cu;
	data_table = unk_106400_ADDRESS;
	send_sound_wave_table(data_table);
	wait_for_vblank_status();
	*p_next_state = 0x5AFAEu;
	send_sound_wave_data(p_command_byte, p_data_pointer, &carry);
	set_interrupt_mask_zero();
	unk_1040A1 |= 4u;
	io_write8(TILES_603A00, unk_1040A1);
	unk_104136 = 0u;
}

/* Raises the supervisor interrupt mask, clears a flag, stores the command id, and calls the wave command
   processing routine with the protection word and the command stream. */
void run_wave_command_handler(uint16_t command_id, uint32_t *p_command_stream, uint32_t *p_table_address, uint32_t *p_result)
{
	uint16_t test_mode = 0;
	uint32_t test_page_address = 0;

	set_interrupt_mask_six();
	unk_1040A1 &= ~4u;
	io_write8(TILES_603A00, unk_1040A1);
	unk_105A0A = command_id;
	unk_1058FC = 0u;
	test_mode = io_read16(PROTECTION_1C0800);
	test_page_address = set_scroll_priority_ADDRESS;
	read_dip_switches_for_test(test_mode, test_page_address, p_command_stream, p_table_address, p_result);
}

/* Stores a priority value and updates the K053251 layer priority register, optionally incrementing the
   value. */
void set_scroll_priority(uint8_t priority, uint32_t carry)
{
	if (carry)
		priority++;
	unk_106200 = priority;
	set_interrupt_mask_zero();
	unk_1040A1 |= 4u;
	io_write8(TILES_603A00, unk_1040A1);
	unk_104136 = 0u;
}

/* Runs the wave setup initialisation and then calls dispatch_wave_command to process the current wave
   command. */
void dispatch_wave_setup_phase(uint32_t *p_command_stream, uint32_t *p_table_address, uint32_t *p_result)
{
	if (1u)
		reset_and_setup_display_a(p_command_stream, p_table_address);
	dispatch_wave_command_phase(p_command_stream, p_table_address, p_result);
}

/* Runs the wave command pre-check and then calls dispatch_wave_command to process the current wave
   command. */
void dispatch_wave_command_phase(uint32_t *p_command_stream, uint32_t *p_table_address, uint32_t *p_result)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	if (1u)
		reset_and_setup_display_b(p_command_stream, p_table_address);
	dispatch_wave_command(p_command_stream, &ignored, &ignored_2, &ignored_3, p_table_address, p_result);
}

/* Looks up the wave command from the current command index and dispatches to the matching sub-handler
   for spawning, counting, or sprite management. */
void dispatch_wave_command(uint32_t *p_command_stream, uint32_t *p_wave_state, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_table_address, uint32_t *p_result)
{
	uint32_t wave_state = *p_wave_state;
	uint32_t a6 = 0;

	a6 = TABLE32(code_table_05b03e, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_10400B << 2));
	switch (a6)
	{
	case spawn_wave_boss_group_ADDRESS:
		a6 = spawn_wave_boss_group(a6);
		break;
	case spawn_wave_from_table_ADDRESS:
		spawn_wave_from_table(p_command_stream, &wave_state, p_speed_x, p_speed_y, p_table_address, &a6);
		break;
	case advance_wave_editor_frame_ADDRESS:
		advance_wave_editor_frame();
		break;
	case check_object_and_increment_ADDRESS:
		check_object_and_increment();
		break;
	case update_wave_sprite_counter_ADDRESS:
		update_wave_sprite_counter();
		break;
	case check_enemy_state_seven_ADDRESS:
		check_enemy_state_seven();
		break;
	case reset_sprite_states_ADDRESS:
		reset_sprite_states();
		break;
	case clear_ready_sprite_flag_ADDRESS:
		clear_ready_sprite_flag();
		break;
	}
	*p_wave_state = (*p_wave_state & 0xFFFF0000u) | (wave_state & 0xFFFFu);
	*p_result = a6;
}

/* Resets the wave-spawn flag, clears four sprite RAM slots at fixed offsets, increments the stage
   counter and plays a sound command. */
uint32_t spawn_wave_boss_group(uint32_t unused_data)
{
	uint8_t sound_byte = 0;
	uint32_t object = 0;

	unk_106157 = 1u;
	object = SPRITE_RAM + 0x1C80u;
	set_object_sprite_config(object);
	object = SPRITE_RAM + 0x1F80u;
	set_object_sprite_config(object);
	object = SPRITE_RAM + 0x2280u;
	set_object_sprite_config(object);
	r49 = SPRITE_RAM + 0x2580u;
	object = SPRITE_RAM + 0x2580u;
	set_object_sprite_config(object);
	unk_10400B++;
	sound_byte = 0x8Du;
	return queue_or_play_sound(sound_byte, unused_data);
}

/* Sets the object's sprite configuration bytes to fixed values when the object's active flag is set. */
void set_object_sprite_config(uint32_t object)
{
	if (io_read8(object + 2u) != 0u)
	{
		io_write8(object + 0x31u, 5u);
		io_write8(object + 0x35u, 0x1Au);
	}
}

/* Reads the wave entity table, and when it is non-zero spawns a wave of enemies from it, increments the
   stage counter and stores the updated spawn data; when zero, clears the wave-spawn flag. */
void spawn_wave_from_table(uint32_t *p_wave_index, uint32_t *p_spawn_data, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_table_address, uint32_t *p_command_stream)
{
	uint32_t spawn_data = *p_spawn_data;
	uint32_t extend = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	a4 = unk_10615C;
	*p_wave_index = a4;
	r64 = *p_wave_index;
	r65 = *p_wave_index;
	if (a4 == 0u)
	{
		unk_106157 = 0u;
		r52 = a4;
		return;
	}
	*p_command_stream = child_script_05b0ca_ADDRESS;
	spawn_wave_from_entity(a4, p_wave_index, &spawn_data, p_speed_x, p_speed_y, &ignored, &ignored_2, &ignored_3, p_table_address, p_command_stream, &extend);
	unk_10400B++;
	r52 = a4;
	*p_spawn_data = (*p_spawn_data & 0xFFFF0000u) | (spawn_data & 0xFFFFu);
}

/* Increments the global frame counter used to track game timing. */
void advance_wave_editor_frame(void)
{
	unk_10400B++;
}

/* Increments the frame counter when the current object's state byte equals three, then stores the object
   pointer. */
void check_object_and_increment(void)
{
	uint32_t a1 = 0;

	a1 = unk_106158;
	if (mem_read8(a1 + 0x31u) == 3u)
		unk_10400B++;
	r49 = a1;
}

/* Finds an idle sprite slot and advances the wave sprite's animation counter, resetting the wave state
   when no slot is found. */
void update_wave_sprite_counter(void)
{
	uint32_t zero = 0;
	uint32_t sprite_slot = 0;

	find_idle_sprite_slot(&sprite_slot, &zero);
	r49 = sprite_slot;
	if (zero)
	{
		unk_106157 = 0u;
		return;
	}
	if ((io_read8(r49 + 0x36u) & 8u) != 0u)
		io_write8(r49 + 0x35u, 0x28u);
	io_write8(r49 + 0x35u, io_read8(r49 + 0x35u) + 1u);
	unk_10400B++;
}

/* Searches four sprite RAM slots in order and stores the first idle one found, or the last slot if all
   are busy. */
void find_idle_sprite_slot(uint32_t *p_sprite_slot, uint32_t *p_zero)
{
	uint32_t zero = *p_zero;
	uint32_t a1 = 0;

	a1 = SPRITE_RAM + 0x1F80u;
	zero = is_object_idle(a1);
	if (zero)
	{
		a1 = SPRITE_RAM + 0x1C80u;
		zero = is_object_idle(a1);
		if (zero)
		{
			a1 = SPRITE_RAM + 0x2280u;
			zero = is_object_idle(a1);
			if (zero)
			{
				a1 = SPRITE_RAM + 0x2580u;
				zero = is_object_idle(a1);
			}
		}
	}
	*p_sprite_slot = a1;
	*p_zero = zero;
}

/* Returns whether the object is idle by checking that its active flag is zero or its secondary state is
   zero. */
uint32_t is_object_idle(uint32_t object)
{
	uint32_t zero = 0;
	uint8_t t1 = 0;

	t1 = io_read8(object + 2u);
	zero = t1 == 0u;
	if (t1 != 0u)
		zero = io_read8(object + 0xC1u) == 0u;
	return zero;
}

/* Increments a counter when the enemy at the stored address has state byte equal to 7, then stores that
   address. */
void check_enemy_state_seven(void)
{
	uint32_t a1 = 0;

	a1 = unk_106158;
	if (mem_read8(a1 + 0x31u) == 7u)
		unk_10400B++;
	r49 = a1;
}

/* Resets the state byte at offset 0x35 for four sprite slots and increments a sprite reset counter. */
void reset_sprite_states(void)
{
	uint32_t enemy = 0;

	enemy = SPRITE_RAM + 0x1C80u;
	set_enemy_state_byte_35(enemy);
	enemy = SPRITE_RAM + 0x1F80u;
	set_enemy_state_byte_35(enemy);
	enemy = SPRITE_RAM + 0x2280u;
	set_enemy_state_byte_35(enemy);
	r49 = SPRITE_RAM + 0x2580u;
	enemy = SPRITE_RAM + 0x2580u;
	set_enemy_state_byte_35(enemy);
	unk_10400B++;
}

/* Sets the enemy's byte at offset 0x35 to 0x23 when the enemy's state byte at offset 2 is not zero. */
void set_enemy_state_byte_35(uint32_t enemy)
{
	if (io_read8(enemy + 2u) != 0u)
		io_write8(enemy + 0x35u, 0x23u);
}

/* Scans four sprite slots for one whose threshold byte is still below the ready mark, leaving it
   selected, or clears the ready flag if all are ready. */
void clear_ready_sprite_flag(void)
{
	uint32_t carry = 0;
	uint32_t enemy = 0;

	r49 = SPRITE_RAM + 0x1C80u;
	enemy = SPRITE_RAM + 0x1C80u;
	carry = check_enemy_below_threshold(enemy);
	if (carry == 0u)
	{
		r49 = SPRITE_RAM + 0x1F80u;
		enemy = SPRITE_RAM + 0x1F80u;
		carry = check_enemy_below_threshold(enemy);
		if (carry == 0u)
		{
			r49 = SPRITE_RAM + 0x2280u;
			enemy = SPRITE_RAM + 0x2280u;
			carry = check_enemy_below_threshold(enemy);
			if (carry == 0u)
			{
				r49 = SPRITE_RAM + 0x2580u;
				enemy = SPRITE_RAM + 0x2580u;
				carry = check_enemy_below_threshold(enemy);
				if (carry == 0u)
					unk_106157 = 0u;
			}
		}
	}
}

/* Returns whether the enemy's byte at offset 0x35 is below 0x28, but only when the enemy's state byte at
   offset 2 is nonzero. */
uint32_t check_enemy_below_threshold(uint32_t enemy)
{
	uint32_t carry = 0;

	carry = 0u;
	if (io_read8(enemy + 2u) != 0u)
		carry = io_read8(enemy + 0x35u) < 0x28u;
	return carry;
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

/* Dispatches the current wave state handler by index, then updates the scroll accumulators and active
   sprite objects. */
void dispatch_wave_sequence(void)
{
	switch ((uint32_t)(int8_t)unk_10400B)
	{
	case 0:
		play_round_start_sequence();
		break;
	case 1:
	case 12:
	case 19:
	case 25:
	case 31:
	case 37:
	case 43:
	case 49:
	case 55:
	case 64:
	case 70:
	case 78:
	case 88:
	case 96:
	case 104:
		queue_wave_six_and_advance();
		break;
	case 2:
	case 13:
	case 20:
	case 26:
	case 32:
	case 38:
	case 44:
	case 50:
	case 56:
	case 65:
	case 71:
	case 79:
	case 89:
	case 97:
	case 105:
		reset_timer_if_stopped();
		break;
	case 3:
	case 14:
	case 21:
	case 27:
	case 33:
	case 39:
	case 45:
	case 51:
	case 57:
	case 66:
	case 72:
	case 80:
	case 90:
	case 98:
	case 106:
		advance_boss_palette_phase();
		break;
	case 4:
	case 15:
	case 22:
	case 28:
	case 34:
	case 40:
	case 46:
	case 52:
	case 58:
	case 67:
	case 73:
	case 81:
	case 91:
	case 99:
	case 107:
		play_wave_completion_sound();
		break;
	case 5:
		load_wave_fade_palette();
		break;
	case 6:
		flush_sprites_and_set_delay();
		break;
	case 7:
		start_wave_scene();
		break;
	case 8:
		advance_boss_countdown_timer();
		break;
	case 9:
		start_picture_script_step();
		break;
	case 10:
		advance_wave_step_or_reset();
		break;
	case 11:
	case 18:
	case 24:
	case 30:
	case 63:
	case 77:
	case 87:
	case 95:
		advance_wave_timer();
		break;
	case 16:
		start_wave_timer();
		break;
	case 17:
		tick_wave_timer();
		break;
	case 23:
		set_explosion_sprite_position();
		break;
	case 29:
		play_stage_clear_sound();
		break;
	case 35:
	case 74:
	case 82:
	case 92:
		advance_explosion_animation_step();
		break;
	case 36:
		advance_wave_step_and_sound();
		break;
	case 41:
	case 68:
		reset_explosion_frames();
		break;
	case 42:
	case 69:
		run_wave_sequence_step();
		break;
	case 47:
		set_explosion_sprite_colors();
		break;
	case 48:
		update_wave_countdown();
		break;
	case 53:
		set_explosion_sprite_size();
		break;
	case 54:
		run_wave_substate();
		break;
	case 59:
		set_explosion_animation_delay();
		break;
	case 60:
		start_second_script_step();
		break;
	case 61:
		advance_wave_step_or_fade();
		break;
	case 62:
		draw_steve_name_digits();
		break;
	case 75:
		run_wave_step_one();
		break;
	case 76:
		draw_billy_name_digits();
		break;
	case 83:
		advance_wave_sequence_two();
		break;
	case 84:
		draw_bob_name_digits();
		break;
	case 85:
		show_bob_name_transition();
		break;
	case 86:
		flush_sprites_and_set_short_delay();
		break;
	case 93:
		advance_wave_sequence_three();
		break;
	case 94:
		draw_cormano_name_digits();
		break;
	case 100:
		start_colour_cycle_phase();
		break;
	case 101:
		tick_wave_display_sequence();
		break;
	case 102:
		process_display_list_and_clear_sprites();
		break;
	case 103:
		end_colour_cycle_phase();
		break;
	case 108:
		init_scroll_layer_pointers();
		break;
	case 109:
		advance_boss_countdown_phase();
		break;
	case 110:
		advance_boss_name_phase();
		break;
	case 111:
		play_countdown_and_advance_wave();
		break;
	case 112:
		play_countdown_and_advance_wave_variant();
		break;
	case 113:
		countdown_and_remove_palette_entry();
		break;
	}
	update_scroll_accumulators();
	update_active_sprite_objects();
}

/* Plays the round-start sound, sets the animation table, plays wave sound zero, and increments the game
   state counter. */
void play_round_start_sequence(void)
{
	uint8_t sound_byte = 0;
	uint16_t sound_number = 0;

	sound_byte = 0x5Cu;
	queue_or_play_sound(sound_byte, 0u);
	unk_10615C = object_frames_07086e_ADDRESS;
	unk_106157 = 1u;
	sound_number = 0u;
	play_wave_sound(sound_number);
	unk_10400B++;
}

/* Resets the timer counter and advances the phase when the timer is not running. */
void reset_timer_if_stopped(void)
{
	if (unk_104136 == 0u)
	{
		unk_105800 = 0u;
		unk_10400B++;
	}
}

/* Unused: Copies the next palette record, writes the palette index and a protection register value,
   queues a wave data word, and advances the boss sub-state when the palette cycle completes. */
void unreached_05b6a4(void)
{
	uint32_t carry = 0;
	uint16_t wave_value = 0;
	uint32_t d7 = 0;

	d7 = unk_106157;
	copy_next_palette_record(&d7, &carry);
	if (carry == 0u)
	{
		d7 = (d7 & ~0xFFu) | unk_106157;
		unk_105A0A = d7;
		unk_1058FC = 0x6007u;
		wave_value = io_read16(PROTECTION_1C0800);
		queue_or_wave_data(wave_value);
		unk_10400B++;
	}
}

/* Decodes the fade palette entries into video RAM when the wave is not active. */
void load_wave_fade_palette(void)
{
	uint32_t entry_list = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	if (unk_1060AC == 0u)
	{
		entry_list = fade_06d83a_ADDRESS;
		decode_palette_entries(entry_list, &ignored, &ignored_2, &ignored_3, &ignored_4);
		unk_10400B++;
	}
}

/* Flushes the sprite RAM buffer and, when it was pending, sets a delay counter to fifty-six and advances
   the scene step. */
void flush_sprites_and_set_delay(void)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	update_sprite_ram_words(&ignored, &ignored_2, &ignored_3, &carry);
	if (carry)
	{
		unk_10400A = 0x38u;
		unk_10400B++;
	}
}

/* Counts down to the end of the wave and then starts the wave scene, setting up the scroll lists and
   playing a sound. */
void start_wave_scene(void)
{
	uint8_t sound_byte = 0;
	uint8_t t1 = 0;

	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		sound_byte = 0x93u;
		play_sound_if_enabled(sound_byte, 0u);
		unk_1040F8 = 0xFFFCCC00u;
		unk_104100 = 0xFFFCCC00u;
		AT32(unk_106032, -2) = scroll_list_07039e_ADDRESS;
		unk_106036 = scroll_list_0703ea_ADDRESS;
		unk_10400A = 0x5Au;
		unk_10400B++;
	}
}

/* Renders the scroll tile layers and counts down a frame timer; when it expires it clears the scroll
   positions and text pointers, reloads the timer, and advances the boss sub-state. */
void advance_boss_countdown_timer(void)
{
	uint8_t t1 = 0;

	render_scroll_tile_layers();
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		unk_1040F8 = 0u;
		unk_104100 = 0u;
		unk_106012 &= 0xFFFF0000u;
		unk_10601A &= 0xFFFF0000u;
		unk_10400A = 0x1Eu;
		unk_10400B++;
	}
}

/* Unused: Clears a sprite's attribute word when the sprite's priority or flip flag is set. */
void unreached_05b78e(void)
{
	uint32_t a1 = 0;

	a1 = SPRITE_RAM + 0x80u;
	if (io_read16(SPRITES_180084) != 0u)
		io_write16(a1 + 0x78u, 0xFF00u);
}

/* Unused: Clears the sprite attribute words at the start of sprite RAM and at offset 0x80. */
void unreached_05b7a2(void)
{
	uint32_t object = 0;

	object = 0x180000u;
	clear_sprite_if_inactive(object);
	object = SPRITE_RAM + 0x80u;
	clear_sprite_if_inactive(object);
}

/* Clears the sprite's attribute word when the object's active flag is zero. */
void clear_sprite_if_inactive(uint32_t object)
{
	if (io_read8(object + 0x17u) == 0u)
		io_write16(object + 0x78u, 0u);
}

/* Decrements the wave step counter and, when it reaches one, parses the next command from the first
   picture script and advances the step index. */
void start_picture_script_step(void)
{
	uint32_t command_stream = 0, ignored = 0, ignored_2 = 0;
	uint8_t t1 = 0;

	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		command_stream = picture_script_06fc9c_ADDRESS;
		parse_map_block_command(&ignored, &ignored_2, &command_stream);
		unk_10400B++;
	}
}

/* Executes the next map command and, when the wave is not active, resets the step counter to restart the
   wave sequence. */
void advance_wave_step_or_reset(void)
{
	execute_next_map_command();
	if ((uint8_t)unk_105900 == 0u)
	{
		unk_10400A = 0x1Cu;
		unk_10400B++;
	}
}

/* Dispatches the current wave sub-state handler and then triggers the wave sound effect. */
void run_wave_substate(void)
{
	dispatch_wave_substate();
	advance_wave_timer();
}

/* Counts down to the end of the wave and then increments the wave counter and plays a wave sound. */
void advance_wave_timer(void)
{
	uint16_t sound_number = 0;
	uint8_t t1 = 0;

	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		unk_106157++;
		sound_number = 0u;
		play_wave_sound(sound_number);
		unk_10400B++;
	}
}

/* When no scene transition is pending, queues the wave value six into the wave buffer and advances the
   scene step. */
void queue_wave_six_and_advance(void)
{
	uint16_t value = 0;

	if (unk_1060AC != 0u || unk_104136 != 0u)
		return;
	unk_104136++;
	value = 6u;
	advance_wave_buffer(value);
	unk_10400B++;
}

/* Copies the next palette record, writes the palette index and a protection register value, queues a
   wave data word, and advances the boss sub-state when the palette cycle completes. */
void advance_boss_palette_phase(void)
{
	uint32_t carry = 0;
	uint16_t wave_value = 0;
	uint32_t d7 = 0;

	d7 = unk_106157;
	copy_next_palette_record(&d7, &carry);
	if (carry == 0u)
	{
		d7 = (d7 & ~0xFFu) | unk_106157;
		unk_105A0A = d7;
		unk_1058FC = 0x6007u;
		wave_value = io_read16(PROTECTION_1C0800);
		queue_or_wave_data(wave_value);
		unk_10400B++;
	}
}

/* Plays wave sound number one when the wave is not active, signalling the wave is done. */
void play_wave_completion_sound(void)
{
	uint16_t sound_number = 0;

	if (unk_1060AC == 0u)
	{
		sound_number = 1u;
		play_wave_sound(sound_number);
		unk_10400B++;
	}
}

/* Starts the wave countdown timer and advances the phase when no wave is already running. */
void start_wave_timer(void)
{
	if (unk_1060AC == 0u)
	{
		unk_1040FC = 0x5C00u;
		unk_104104 = 0x5C00u;
		unk_10400A = 0x5Au;
		unk_10400B++;
	}
}

/* Decrements the wave countdown timer and resets it when it reaches zero, advancing the phase. */
void tick_wave_timer(void)
{
	uint8_t t1 = 0;

	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		unk_1040FC = 0u;
		unk_104104 = 0u;
		unk_10400A = 0x3Cu;
		unk_10400B++;
	}
}

/* Sets the explosion sprite's position and advances the animation step when no input is held. */
void set_explosion_sprite_position(void)
{
	if (unk_1060AC == 0u)
	{
		unk_10400A = 0x78u;
		unk_10400B++;
	}
}

/* Plays the stage-clear sound and sets the timer when the stage-clear condition is not already active. */
void play_stage_clear_sound(void)
{
	uint8_t sound_byte = 0;

	if (unk_1060AC == 0u)
	{
		sound_byte = 0x5Au;
		queue_or_play_sound(sound_byte, 0u);
		unk_10400A = 0xB4u;
		unk_10400B++;
	}
}

/* Increments the explosion animation step counter when no input is held. */
void advance_explosion_animation_step(void)
{
	if (unk_1060AC == 0u)
		unk_10400B++;
}

/* Executes the next map command and triggers a wave sound effect. */
void advance_wave_step_and_sound(void)
{
	execute_next_map_command();
	start_wave_sound();
}

/* Executes the next map command, runs the wave command list for palette and priority changes, then
   triggers a wave sound. */
void run_wave_sequence_step(void)
{
	uint32_t command_list = 0;

	execute_next_map_command();
	command_list = sequence_steps_05b928_ADDRESS;
	run_wave_command_list(command_list);
	start_wave_sound();
}

/* Plays a wave sound and advances the wave step when the wave is not already active. */
void start_wave_sound(void)
{
	uint16_t sound_number = 0;

	if ((uint8_t)unk_105900 != 0u)
		return;
	unk_106157++;
	sound_number = 0u;
	play_wave_sound(sound_number);
	unk_10400B++;
}

/* Resets the explosion animation to the start and sets its frame count when no input is held. */
void reset_explosion_frames(void)
{
	if (unk_1060AC == 0u)
	{
		unk_10400B++;
		unk_10400D = 0u;
		unk_10400C = 6u;
	}
}

/* Sets the explosion sprite's colour palette entries and animation parameters when no input is held. */
void set_explosion_sprite_colors(void)
{
	if (unk_1060AC == 0u)
	{
		unk_1040F8 = 0xFFFFA400u;
		unk_104100 = 0x200000u;
		unk_10400A = 0x5Au;
		unk_10400B++;
	}
}

/* Decrements the wave countdown timer and, when it reaches zero, resets wave state, plays a wave sound,
   and advances the wave step. */
void update_wave_countdown(void)
{
	uint16_t sound_number = 0;
	uint8_t t1 = 0;

	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 != 1u)
		return;
	unk_1040F8 = 0u;
	unk_104100 = 0u;
	unk_106157++;
	sound_number = 0u;
	play_wave_sound(sound_number);
	unk_10400B++;
}

/* Sets the explosion sprite's size, position, and tile data in sprite RAM and advances its animation
   step. */
void set_explosion_sprite_size(void)
{
	if (unk_1060AC == 0u)
	{
		unk_10400A = 0xB4u;
		unk_10400D = 0u;
		unk_10400C = 0x78u;
		io_write16(SPRITES_1801F8, 0x180u);
		io_write16(SPRITES_180278, 0x180u);
		io_write16(SPRITES_1801FE, 0xFFC0u);
		io_write16(SPRITES_18027E, 0xFFC0u);
		unk_10400B++;
		io_write8(SPRITES_1801AA, 1u);
		io_write8(SPRITES_18022A, 1u);
		io_write8(SPRITES_1801B2, 0xAu);
		io_write8(SPRITES_180232, 0xAu);
	}
}

/* Sets the explosion animation's delay counter and advances the animation step when no input is held. */
void set_explosion_animation_delay(void)
{
	if (unk_1060AC == 0u)
	{
		unk_10400A = 0x42u;
		unk_10400B++;
	}
}

/* Decrements the wave step counter and, when it reaches one, parses the next command from the second
   picture script and advances the step index. */
void start_second_script_step(void)
{
	uint32_t command_stream = 0, ignored = 0, ignored_2 = 0;
	uint8_t t1 = 0;

	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		command_stream = picture_script_06fcee_ADDRESS;
		parse_map_block_command(&ignored, &ignored_2, &command_stream);
		unk_10400B++;
	}
}

/* Executes the next map command and, when the wave is not active, decompresses a palette fade and
   advances the step index. */
void advance_wave_step_or_fade(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, source = 0;

	execute_next_map_command();
	if ((uint8_t)unk_105900 == 0u)
	{
		source = fade_06ee64_ADDRESS;
		decompress_palette_records(source, &ignored, &ignored_2, &ignored_3, &ignored_4);
		unk_10400B++;
	}
}

/* Executes the next map command, runs the wave command list, and decompresses palette records when no
   wave flag is set. */
void run_wave_step_one(void)
{
	uint32_t command_list = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, source = 0;

	execute_next_map_command();
	command_list = sequence_steps_05ba62_ADDRESS;
	run_wave_command_list(command_list);
	if ((uint8_t)unk_105900 == 0u)
	{
		source = fade_06ee7a_ADDRESS;
		decompress_palette_records(source, &ignored, &ignored_2, &ignored_3, &ignored_4);
		unk_10400B++;
	}
}

/* Executes the next map command, runs a second wave command list, and decompresses palette records when
   no wave flag is set. */
void advance_wave_sequence_two(void)
{
	uint32_t command_list = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, source = 0;

	execute_next_map_command();
	command_list = sequence_steps_05ba94_ADDRESS;
	run_wave_command_list(command_list);
	if ((uint8_t)unk_105900 == 0u)
	{
		source = fade_06eea2_ADDRESS;
		decompress_palette_records(source, &ignored, &ignored_2, &ignored_3, &ignored_4);
		unk_10400B++;
	}
}

/* Flushes sprite RAM and draws Steve's name text as digit sprites when the flush completes, then sets
   the timer. */
void draw_steve_name_digits(void)
{
	uint32_t carry = 0;
	uint32_t data_stream = 0, data_table = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	update_sprite_ram_words(&ignored, &ignored_2, &ignored_3, &carry);
	if (carry)
	{
		data_stream = steve_name_text_ADDRESS;
		data_table = font_0091b0_ADDRESS;
		draw_sprite_digits(data_table, &ignored_4, &data_stream);
		unk_10400A = 0xB4u;
		unk_10400B++;
	}
}

/* Flushes sprite RAM and draws Billy's name text as digit sprites when the flush completes, then sets
   the timer. */
void draw_billy_name_digits(void)
{
	uint32_t carry = 0;
	uint32_t data_stream = 0, data_table = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	update_sprite_ram_words(&ignored, &ignored_2, &ignored_3, &carry);
	if (carry)
	{
		data_stream = billy_name_text_ADDRESS;
		data_table = font_0091b0_ADDRESS;
		draw_sprite_digits(data_table, &ignored_4, &data_stream);
		unk_10400A = 0xB4u;
		unk_10400B++;
	}
}

/* Flushes sprite RAM and draws Bob's name text as digit sprites when the flush completes, then sets the
   timer. */
void draw_bob_name_digits(void)
{
	uint32_t carry = 0;
	uint32_t data_stream = 0, data_table = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	update_sprite_ram_words(&ignored, &ignored_2, &ignored_3, &carry);
	if (carry)
	{
		data_stream = bob_name_text_ADDRESS;
		data_table = font_0091b0_ADDRESS;
		draw_sprite_digits(data_table, &ignored_4, &data_stream);
		unk_10400A = 0xB4u;
		unk_10400B++;
	}
}

/* Decrements the transition timer and, when it expires, draws the Bob name text, decompresses a palette,
   and advances the wave step. */
void show_bob_name_transition(void)
{
	uint32_t data_stream = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, source = 0;
	uint8_t t1 = 0;

	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		data_stream = bob_name_text_ADDRESS;
		clear_sprites_to_terminator(&ignored, &data_stream);
		source = fade_06ebbc_ADDRESS;
		decompress_palette_records(source, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
		unk_10400B++;
		unk_10400A = 0x1Eu;
	}
}

/* Flushes the sprite RAM buffer and, when it was pending, sets a delay counter to thirty and advances
   the scene step. */
void flush_sprites_and_set_short_delay(void)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	update_sprite_ram_words(&ignored, &ignored_2, &ignored_3, &carry);
	if (carry)
	{
		unk_10400A = 0x1Eu;
		unk_10400B++;
	}
}

/* Executes the next map command and decompresses palette records when no wave flag is set, without
   running a wave command list. */
void advance_wave_sequence_three(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, source = 0;

	execute_next_map_command();
	if ((uint8_t)unk_105900 == 0u)
	{
		source = fade_06eeca_ADDRESS;
		decompress_palette_records(source, &ignored, &ignored_2, &ignored_3, &ignored_4);
		unk_10400B++;
	}
}

/* Flushes sprite RAM and draws Cormano's name text as digit sprites when the flush completes, then sets
   the timer. */
void draw_cormano_name_digits(void)
{
	uint32_t carry = 0;
	uint32_t data_stream = 0, data_table = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	update_sprite_ram_words(&ignored, &ignored_2, &ignored_3, &carry);
	if (carry)
	{
		data_stream = cormano_name_text_ADDRESS;
		data_table = font_0091b0_ADDRESS;
		draw_sprite_digits(data_table, &ignored_4, &data_stream);
		unk_10400A = 0xB4u;
		unk_10400B++;
	}
}

/* Builds the palette lookup table from colour cycles and sets the transition timer, extending it when a
   long-phase flag is set. */
void start_colour_cycle_phase(void)
{
	uint32_t entry_list = 0;

	if (unk_1060AC != 0u)
		return;
	entry_list = colour_cycles_010f70_ADDRESS;
	build_palette_lookup_table(entry_list);
	unk_10400A = 0x78u;
	if (unk_104160 != 0u)
		unk_10400A = 0xF0u;
	unk_10400B++;
}

/* Processes the display list, decrements the wave countdown, and when it expires loads a new object
   batch and positions sprite pairs for the next wave. */
void tick_wave_display_sequence(void)
{
	uint32_t ignored = 0, ignored_3 = 0, object_table = 0;
	uint8_t t1 = 0;

	process_display_list(0u);
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		unk_104100 = 0x6D40u;
		unk_10400A = 0x96u;
		object_table = object_list_070ce2_ADDRESS;
		load_stage_object_batch_setup(object_table, &ignored, &ignored_3);
		io_write16(SPRITES_180078, 0xFEB8u);
		io_write8(SPRITES_18000F, 0x10u);
		io_write16(SPRITES_1800F8, 0xFEB8u);
		io_write8(SPRITES_18008F, 0x10u);
		io_write16(SPRITES_180178, 0xFEB8u);
		io_write8(SPRITES_18010F, 0x10u);
		io_write16(SPRITES_1801F8, 0xFEB8u);
		io_write8(SPRITES_18018F, 0x10u);
		io_write16(SPRITES_180278, 0xFEB8u);
		io_write8(SPRITES_18020F, 0x10u);
		io_write16(SPRITES_1802F8, 0xFEB8u);
		io_write8(SPRITES_18028F, 0x10u);
		io_write16(SPRITES_180378, 0xFEB8u);
		io_write8(SPRITES_18030F, 0x10u);
		io_write16(SPRITES_1803F8, 0xFEB8u);
		io_write8(SPRITES_18038F, 0x10u);
		io_write16(SPRITES_180478, 0xFEB8u);
		io_write8(SPRITES_18040F, 0x10u);
		io_write16(SPRITES_1804F8, 0xFEB8u);
		io_write8(SPRITES_18048F, 0x10u);
		io_write16(SPRITES_180578, 0xFEB8u);
		io_write8(SPRITES_18050F, 0x10u);
		io_write16(SPRITES_1805F8, 0xFEB8u);
		io_write8(SPRITES_18058F, 0x10u);
		unk_10400B++;
	}
}

/* Processes the display list, decrements the delay counter, and when it reaches one clears sprite
   attribute words and resets the scene state. */
void process_display_list_and_clear_sprites(void)
{
	uint8_t t1 = 0;

	process_display_list(0u);
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 != 1u)
		return;
	unk_104100 = 0u;
	unk_10601A &= 0xFFFF0000u;
	unk_10400C = 0u;
	unk_10400D = 0x5Au;
	if (unk_104160 != 0u)
	{
		unk_10400C = 1u;
		unk_10400D = 0xEu;
	}
	io_write16(SPRITES_180078, 0u);
	io_write16(SPRITES_1800F8, 0u);
	io_write16(SPRITES_180178, 0u);
	io_write16(SPRITES_1801F8, 0u);
	io_write16(SPRITES_180278, 0u);
	io_write16(SPRITES_1802F8, 0u);
	io_write16(SPRITES_180378, 0u);
	io_write16(SPRITES_1803F8, 0u);
	io_write16(SPRITES_180478, 0u);
	io_write16(SPRITES_1804F8, 0u);
	io_write16(SPRITES_180578, 0u);
	io_write16(SPRITES_1805F8, 0u);
	unk_10400B++;
}

/* Processes the display list, decrements the phase timer, and when it expires removes the palette lookup
   entry, plays a wave sound, and advances the wave step. */
void end_colour_cycle_phase(void)
{
	uint16_t sound_number = 0;
	uint32_t entry_list = 0;
	uint16_t t1 = 0;
	uint32_t unk_10400C_halfword = 0;

	process_display_list(0u);
	t1 = (((uint32_t)unk_10400C << 8u) | unk_10400D);
	unk_10400C_halfword = t1 - 1u;
	unk_10400C = (uint8_t)(unk_10400C_halfword >> 8u);
	unk_10400D = (uint8_t)unk_10400C_halfword;
	if (t1 != 1u)
		return;
	entry_list = colour_cycles_010f70_ADDRESS;
	remove_palette_lookup_entry(entry_list);
	unk_106157++;
	sound_number = 0u;
	play_wave_sound(sound_number);
	unk_10400B++;
}

/* Sets up the scroll layer pointers and initial values when the layer is not yet active. */
void init_scroll_layer_pointers(void)
{
	if (unk_1060AC == 0u)
	{
		unk_1040F8 = 0xFFFB6DB0u;
		unk_1040FC = 0x4925u;
		AT32(unk_106032, -2) = scroll_list_070436_ADDRESS;
		unk_106036 = scroll_list_0707da_ADDRESS;
		unk_10400A = 0x38u;
		unk_10400B++;
		unk_10400C = 1u;
	}
}

/* Plays the countdown beep, renders the scroll tile layers, and counts down a frame timer; when it
   expires it sets the scroll position and text pointer to the stage name and advances the boss
   sub-state. */
void advance_boss_countdown_phase(void)
{
	uint8_t t1 = 0;

	play_countdown_beep();
	render_scroll_tile_layers();
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		unk_106012 &= 0xFFFF0000u;
		unk_106016 &= 0xFFFF0000u;
		unk_1040F8 = 0xFFFB13B0u;
		unk_1040FC = 0x4EC5u;
		unk_10400A = 0x34u;
		unk_10400B++;
	}
}

/* Plays the countdown beep, renders the scroll tile layers, and counts down a timer; when it expires it
   sets the scroll and text pointer to the tally name text and advances the boss sub-state. */
void advance_boss_name_phase(void)
{
	uint8_t t1 = 0;

	play_countdown_beep();
	render_scroll_tile_layers();
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		unk_106012 &= 0xFFFF0000u;
		unk_106016 &= 0xFFFF0000u;
		unk_1040F8 = 0xFFFAAAA8u;
		unk_1040FC = tally_name_texts_0_ADDRESS + 0xCu;
		unk_10400A = 0x30u;
		unk_10400B++;
	}
}

/* Plays the countdown beep, renders the tile layers, and when the wave timer reaches one, reloads the
   timer, advances the wave counter, and resets the group speed fields. */
void play_countdown_and_advance_wave(void)
{
	uint8_t t1 = 0;

	play_countdown_beep();
	render_scroll_tile_layers();
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		unk_106012 &= 0xFFFF0000u;
		unk_106016 &= 0xFFFF0000u;
		unk_1040F8 = 0xFFFA2E88u;
		unk_1040FC = 0x5D18u;
		unk_10400A = 0x2Cu;
		unk_10400B++;
	}
}

/* Plays the countdown beep, renders the tile layers, and when the wave timer reaches one, reloads the
   timer with a different speed offset, advances the wave counter, and resets the group speed fields. */
void play_countdown_and_advance_wave_variant(void)
{
	uint8_t t1 = 0;

	play_countdown_beep();
	render_scroll_tile_layers();
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		unk_106012 &= 0xFFFF0000u;
		unk_106016 &= 0xFFFF0000u;
		unk_1040F8 = 0xFFF99998u;
		unk_1040FC = 0x6668u;
		unk_10400A = 0x28u;
		unk_10400B++;
	}
}

/* Plays the countdown beep, renders the tile layers, and when the wave timer reaches one, removes a
   palette lookup entry and clears the associated flag. */
void countdown_and_remove_palette_entry(void)
{
	uint32_t entry_list = 0;
	uint8_t t1 = 0;

	play_countdown_beep();
	render_scroll_tile_layers();
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 != 1u)
		return;
	entry_list = colour_cycles_010f70_ADDRESS;
	remove_palette_lookup_entry(entry_list);
	unk_106157 = 0u;
}

/* Decrements the countdown timer and, when it reaches one, plays a sound and reloads the timer to
   continue the countdown. */
void play_countdown_beep(void)
{
	uint8_t sound_byte = 0;
	uint8_t t1 = 0;

	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 == 1u)
	{
		sound_byte = 0x69u;
		queue_or_play_sound(sound_byte, 0u);
		unk_10400C = 0x24u;
	}
}

/* Copies the next palette record from the palette table into palette RAM, cycling through four records. */
void copy_next_palette_record(uint32_t *p_palette_record_index, uint32_t *p_carry)
{
	uint16_t palette_record_index = (uint16_t)*p_palette_record_index;
	uint32_t carry = *p_carry;
	uint32_t a6 = 0, d7 = 0, ignored = 0, ignored_2 = 0;

	a6 = palette_table_06d6c0[palette_record_index & 0x3FFFu];
	d7 = (uint16_t)(int8_t)unk_105800 * 6u;
	unk_105800++;
	a6 += (int16_t)d7;
	copy_palette_from_record(a6, &ignored, &d7, &ignored_2);
	carry = unk_105800 < 4u;
	*p_palette_record_index = d7;
	*p_carry = carry;
}

/* Sets the sprite RAM base address and object count, then calls load_stage_object_batch to load the
   stage objects from the given table. */
void load_stage_object_batch_setup(uint32_t object_table, uint32_t *p_speed_result, uint32_t *p_data_pointer)
{
	uint32_t object_ram_base = 0;

	object_ram_base = 0x180000u;
	r84 = 1u;
	r52 = 0x180000u;
	r82 = 1u;
	load_stage_object_batch(object_table, object_ram_base, p_speed_result, p_data_pointer);
}

/* Loads a batch of stage objects from a table, writing their positions and speeds into sprite RAM and
   advancing the object pointer. */
void load_stage_object_batch(uint32_t object_table, uint32_t object_ram_base, uint32_t *p_speed_result, uint32_t *p_data_pointer)
{
	uint32_t count = 0, object = 0;
	uint16_t t1 = 0;

	count = mem_read16(object_table);
	object_table += 2u;
	do
	{
		mem_write16(((object_ram_base & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x50u, mem_read16(object_table));
		object_table += 2u;
		mem_write16(((object_ram_base & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x54u, mem_read16(object_table));
		mem_write8(((object_ram_base & ~0xFFFFu) | (r52 & 0xFFFFu)) + 2u, 1u);
		object_table += 2u;
		*p_data_pointer = mem_read32(object_table);
		object_ram_base = (object_ram_base & ~0xFFFFu) | (r52 & 0xFFFFu);
		object_table += 4u;
		load_stage_object_entry(object_ram_base, &count, p_data_pointer);
		mem_write8(((object_ram_base & ~0xFFFFu) | (r52 & 0xFFFFu)) + 1u, r82);
		r82 = (uint8_t)(r82 + 1u);
		object = (object_ram_base & ~0xFFFFu) | (r52 & 0xFFFFu);
		*p_speed_result = update_object_speed_fields(object);
		object_ram_base = ((object_ram_base & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x80u;
		r52 = object_ram_base;
		if (object_ram_base >= SPRITE_RAM + 0x1C80u)
			break;
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	r51 = object_table;
}

/* Iterates over all sprite RAM slots and for each active object applies its group speed offset, moves it
   by its speed, ticks its spawn timer, and updates its speed fields. */
void update_active_sprite_objects(void)
{
	uint32_t a0 = 0, ignored = 0;

	a0 = SPRITE_RAM;
	do
	{
		if (io_read8(a0 + 2u) != 0u)
		{
			apply_group_speed_offset(ignored, a0);
			move_object_by_speed(a0);
			tick_object_spawn_timer(a0);
			update_object_speed_fields(a0);
		}
		a0 += 0x80u;
	} while (a0 < SPRITE_RAM + 0x1C80u);
}

/* Moves an object by its speed values each frame, using a slower tick when the object is active, and
   updates its position. */
void move_object_by_speed(uint32_t object)
{
	uint16_t d6 = 0;
	uint32_t d7 = 0;
	uint8_t t1 = 0;
	uint32_t t2 = 0, t3 = 0;

	d6 = 1u;
	if (io_read8(object + 0x2Au) == 0u)
	{
		io_write16(object + 0x78u, io_read16(object + 0x78u) + io_read16(object + 0x7Au));
		io_write16(object + 0x7Cu, io_read16(object + 0x7Cu) + io_read16(object + 0x7Eu));
	}
	else
	{
		d6 = 0xAu;
		t1 = io_read8(object + 0x32u);
		io_write8(object + 0x32u, t1 - 1u);
		if (t1 == 1u)
		{
			io_write8(object + 0x32u, 0xAu);
			io_write16(object + 0x78u, io_read16(object + 0x78u) + io_read16(object + 0x7Au));
			io_write16(object + 0x7Cu, io_read16(object + 0x7Cu) + io_read16(object + 0x7Eu));
			d7 = (int16_t)io_read16(object + 0x78u);
			d7 = d6 == 0u ? d7 : m68k_divs(d7, d6);
			if (d6 == 0u)
				halt_forever();
			t2 = io_read32(object + 0x50u) + ((uint32_t)(int16_t)d7 << 8);
			io_write16(object + 0x52u, t2);
			io_write16(object + 0x50u, t2 >> 16);
			d7 = (int16_t)io_read16(object + 0x7Cu);
			d7 = d6 == 0u ? d7 : m68k_divs(d7, d6);
			if (d6 == 0u)
				halt_forever();
			t3 = io_read32(object + 0x54u) + ((uint32_t)(int16_t)d7 << 8);
			io_write16(object + 0x56u, t3);
			io_write16(object + 0x54u, t3 >> 16);
			return;
		}
	}
	d7 = (int16_t)io_read16(object + 0x78u);
	d7 = d6 == 0u ? d7 : m68k_divs(d7, d6);
	if (d6 == 0u)
		halt_forever();
	t2 = io_read32(object + 0x50u) + ((uint32_t)(int16_t)d7 << 8);
	io_write16(object + 0x52u, t2);
	io_write16(object + 0x50u, t2 >> 16);
	d7 = (int16_t)io_read16(object + 0x7Cu);
	d7 = d6 == 0u ? d7 : m68k_divs(d7, d6);
	if (d6 == 0u)
		halt_forever();
	t3 = io_read32(object + 0x54u) + ((uint32_t)(int16_t)d7 << 8);
	io_write16(object + 0x56u, t3);
	io_write16(object + 0x54u, t3 >> 16);
}

/* Decrements the object's spawn timer and loads the next stage object entry from the data table when the
   timer reaches one. */
void tick_object_spawn_timer(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, object_2 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x17u);
	io_write8(object + 0x17u, t1 - 1u);
	if (t1 != 1u)
		return;
	data_pointer = io_read32(object + 0x1Cu);
	object_2 = object;
	load_stage_object_entry(object_2, &ignored, &data_pointer);
}

/* Reads one entry from the stage data table, writing its flags and position into the object and
   optionally playing a sound. */
void load_stage_object_entry(uint32_t object, uint32_t *p_sound_number, uint32_t *p_data_pointer)
{
	uint16_t sound_number = (uint16_t)*p_sound_number;
	uint32_t data_pointer = *p_data_pointer;
	uint8_t d0 = 0, d1 = 0, d2 = 0;
	uint32_t a5 = 0;
	uint32_t stack = 0;
	uint32_t t1 = 0, t2 = 0;

	for (;;)
	{
		d0 = mem_read8(data_pointer);
		data_pointer++;
		d1 = mem_read8(data_pointer);
		data_pointer++;
		if ((d0 & 0x40u) == 0u)
			break;
		data_pointer = mem_read32(data_pointer);
	}
	if ((d0 & 0x20u) != 0u)
	{
		sound_number = mem_read16(data_pointer);
		stack = data_pointer + 2u;
		queue_or_play_sound((uint8_t)sound_number, data_pointer);
		data_pointer = stack;
	}
	io_write8(object + 0x16u, d0);
	io_write8(object + 0x17u, d1);
	if ((d0 & 0x80u) == 0u)
	{
		a5 = unk_10615C + (int16_t)((uint32_t)mem_read16(data_pointer) << 3);
		t1 = a5;
		a5++;
		io_write8(object, mem_read8(t1));
		t2 = a5;
		a5++;
		d2 = mem_read8(t2);
		data_pointer += 2u;
		if (d2 == 0x20u)
			io_write8(object + 0xFu, d2);
		io_write16(object + 4u, mem_read16(a5));
		a5 += 2u;
		io_write16(object + 0x18u, mem_read16(a5));
		a5 += 2u;
		io_write16(object + 0x58u, (int8_t)mem_read8(a5));
		io_write16(object + 0x5Au, (int8_t)mem_read8(a5 + 1u));
		io_write32(object + 0x1Cu, data_pointer);
	}
	r64 = d0;
	r67 = d1;
	*p_sound_number = (*p_sound_number & 0xFFFF0000u) | sound_number;
	*p_data_pointer = data_pointer;
}

/* Reads the object's speed fields, scales them by the object's speed byte, and writes the combined
   results back into the object. */
uint32_t update_object_speed_fields(uint32_t object)
{
	uint16_t d2 = 0;
	uint32_t a5 = 0, d3 = 0;

	a5 = scale_table_ADDRESS;
	d2 = scale_table[io_read8(object + 0xFu)];
	io_write16(object + 0x10u, d2);
	io_write16(object + 0x14u, d2);
	d2 = io_read16(object + 0x50u);
	d3 = io_read16(object + 0x58u);
	r74 = d3;
	d3 = scale_speed_by_object_speed(d3, object);
	io_write16(object + 0xCu, d2 + ((d3 & ~0xFF00u) | (r74 & 0xFF00u)));
	d2 = io_read16(object + 0x54u);
	d3 = io_read16(object + 0x5Au);
	r74 = d3;
	d3 = scale_speed_by_object_speed(d3, object);
	d2 += (d3 & ~0xFF00u) | (r74 & 0xFF00u);
	io_write16(object + 8u, d2);
	r70 = d2;
	return a5;
}

/* Scales a speed value by the object's byte at offset 0xF, storing the result and the raw value for
   later use. */
uint32_t scale_speed_by_object_speed(uint32_t speed, uint32_t object)
{
	uint16_t d4 = 0;

	d4 = io_read8(object + 0xFu);
	if (d4 != 0x20u)
	{
		speed = ((uint32_t)(int16_t)((speed & ~0xFF00u) | (r74 & 0xFF00u)) * d4) >> 5;
		r74 = speed;
	}
	r76 = d4;
	return speed;
}

/* Accumulates the scroll positions and speeds for the scroll layers, then ticks the camera and updates
   the scroll accumulators for the next frame. */
uint32_t update_scroll_accumulators(void)
{
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	unk_106012 += unk_1040F8;
	unk_106186 += unk_1040FC;
	unk_10601A += unk_104100;
	unk_10618A += unk_104104;
	unk_106122 += (uint32_t)(int16_t)unk_10612A << 8;
	unk_106164 += (uint32_t)(int16_t)unk_10612C << 8;
	unk_106126 += (uint32_t)(int16_t)unk_10612E << 8;
	unk_106168 += (uint32_t)(int16_t)unk_106130 << 8;
	tick_scroll_camera_position(&ignored, &ignored_2, &ignored_3);
	update_scroll_accumulator_pair(&d0, &ignored_2);
	return d0;
}

/* Loads the background tile layer and then draws the next tile layer if its scroll position is visible
   on screen. */
void render_scroll_tile_layers(void)
{
	uint32_t scroll_pointer = 0, scroll_position = 0, table_pointer = 0;

	load_background_layer();
	table_pointer = unk_106036_ADDRESS;
	scroll_position = unk_10601A;
	scroll_pointer = unk_104100_ADDRESS;
	load_tile_layer_if_visible(scroll_position, table_pointer, scroll_pointer);
}

/* Loads the background tile layer record from the stage table and draws it if the layer is visible on
   screen. */
void load_background_layer(void)
{
	uint32_t scroll_pointer = 0, scroll_position = 0, table_pointer = 0;

	table_pointer = unk_106032_ADDRESS;
	scroll_position = unk_106012;
	scroll_pointer = unk_1040F8_ADDRESS;
	load_tile_layer_if_visible(scroll_position, table_pointer, scroll_pointer);
}

/* Reads a tile layer record from a table and, if the layer's scroll position is on screen, fills the
   tile RAM layers with its data. */
void load_tile_layer_if_visible(uint32_t scroll_position, uint32_t table_pointer, uint32_t scroll_pointer)
{
	uint16_t count = 0, row_stride = 0, rows_per_plane = 0;
	uint32_t a1 = 0, a4 = 0, command_stream = 0, d1 = 0, source_data = 0, tile_ram_limit = 0;

	a1 = mem_read32(table_pointer);
	d1 = mem_read32(a1);
	a1 += 4u;
	if (d1 == 0xFFFFFFFFu)
		return;
	if ((int16_t)mem_read16(scroll_pointer) < 0)
	{
		if (scroll_position <= d1)
		{
			a4 = mem_read32(a1);
			a1 += 4u;
			tile_ram_limit = mem_read32(a1);
			a1 += 4u;
			source_data = mem_read32(a1);
			a1 += 4u;
			rows_per_plane = mem_read8(a1);
			a1++;
			count = mem_read8(a1);
			a1++;
			row_stride = mem_read16(a1);
			a1 += 2u;
			command_stream = mem_read32(a1);
			mem_write32(table_pointer, a1 + 4u);
			r52 = a4;
			r67 = 0u;
			fill_tile_ram_layers(tile_ram_limit, count, rows_per_plane, row_stride, a4, source_data, command_stream);
		}
	}
	else if (d1 <= scroll_position)
	{
		a4 = mem_read32(a1);
		a1 += 4u;
		tile_ram_limit = mem_read32(a1);
		a1 += 4u;
		source_data = mem_read32(a1);
		a1 += 4u;
		rows_per_plane = mem_read8(a1);
		a1++;
		count = mem_read8(a1);
		a1++;
		row_stride = mem_read16(a1);
		a1 += 2u;
		command_stream = mem_read32(a1);
		mem_write32(table_pointer, a1 + 4u);
		r52 = a4;
		r67 = 0u;
		fill_tile_ram_layers(tile_ram_limit, count, rows_per_plane, row_stride, a4, source_data, command_stream);
		return;
	}
}

/* Steps through a list of wave commands, executing each one (set priority, fill palette, or play a
   sound) when the countdown reaches one. */
void run_wave_command_list(uint32_t command_list)
{
	uint16_t d0 = 0;
	uint8_t t1 = 0;
	uint32_t jump_target = 0;

	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 == 1u)
	{
		command_list += unk_10400D * 6u;
		d0 = mem_read16(command_list);
		command_list += 2u;
		if (d0 != 0xFFFFu)
		{
			unk_10400C = (uint8_t)d0;
			jump_target = mem_read32(command_list);
			switch (jump_target)
			{
			case set_priority_layer_four_ADDRESS:
				set_priority_layer_four();
				break;
			case fill_palette_with_black_ADDRESS:
				fill_palette_with_black();
				break;
			case set_priority_layer_four_alt_ADDRESS:
				set_priority_layer_four_alt();
				break;
			case fill_palette_with_white_ADDRESS:
				fill_palette_with_white();
				break;
			case set_priority_layer_four_max_ADDRESS:
				set_priority_layer_four_max();
				break;
			}
			unk_10400D++;
		}
	}
}

/* Sets the K053251 priority register to layer 4 with value 0x25. */
void set_priority_layer_four(void)
{
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x25u);
}

/* Fills a range of palette entries with black and sets the video layer priorities. */
uint32_t fill_palette_with_black(void)
{
	uint32_t a4 = 0, colour = 0;

	colour = 0u;
	a4 = fill_palette_range(colour);
	io_write8(PRIORITY_5C0713, 0xCu);
	io_write8(PRIORITY_5C0715, 0x36u);
	return a4;
}

/* Sets the K053251 priority register to layer 4 with value 0x36. */
void set_priority_layer_four_alt(void)
{
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x36u);
}

/* Fills a range of palette entries with white and sets the video layer priorities. */
uint32_t fill_palette_with_white(void)
{
	uint32_t a4 = 0, colour = 0;

	colour = 0x7FFF7FFFu;
	a4 = fill_palette_range(colour);
	io_write8(PRIORITY_5C0713, 0xCu);
	io_write8(PRIORITY_5C0715, 0x36u);
	return a4;
}

/* Sets the K053251 priority register to layer 4 with value 0x3F. */
void set_priority_layer_four_max(void)
{
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x3Fu);
}

/* Fills 31 consecutive palette entries starting at offset 0xC00 with the given colour value. */
uint32_t fill_palette_range(uint32_t colour)
{
	uint16_t count = 0;
	uint32_t a4 = 0;
	uint16_t t1 = 0;

	a4 = PALETTE_RAM + 0xC00u;
	count = 0x1Fu;
	do
	{
		io_write32(a4, colour);
		a4 += 4u;
		io_write32(a4, colour);
		a4 += 4u;
		io_write32(a4, colour);
		a4 += 4u;
		io_write32(a4, colour);
		a4 += 4u;
		io_write32(a4, colour);
		a4 += 4u;
		io_write32(a4, colour);
		a4 += 4u;
		io_write32(a4, colour);
		a4 += 4u;
		io_write32(a4, colour);
		t1 = count - 1u;
		count = t1;
		a4 += 4u;
	} while (t1 != 0xFFFFu);
	return a4;
}

/* Reads compressed palette records from the source, expands each entry into multiple palette RAM writes,
   and returns the updated offsets and address. */
void decompress_palette_records(uint32_t source, uint32_t *p_count, uint32_t *p_palette_offset, uint32_t *p_result, uint32_t *p_palette_ram_address)
{
	uint16_t count = (uint16_t)*p_count;
	uint16_t palette_offset = (uint16_t)*p_palette_offset;
	uint32_t palette_ram_address = *p_palette_ram_address;
	uint32_t carry = 0, extend = 0;
	uint16_t count_2 = 0, d1 = 0, d4 = 0, d7 = 0;
	uint32_t a3 = 0, a4 = 0, a6 = 0, result = 0;
	uint16_t t1 = 0, t8 = 0, t9 = 0;
	uint32_t t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	result = clear_palette_banks(result);
	t1 = mem_read16(source);
	count_2 = t1;
	source += 2u;
	if (t1 != 0u)
	{
		carry = count_2 == 0u;
		extend = carry;
		count_2--;
		d1 = mem_read16(source);
		r67 = d1;
		unk_105802 = m68k_shift(M68K_LSL, 1u, d1 & 0x3Fu, extend, 16);
		a3 = source + 2u;
		a4 = 0x105300u;
		do
		{
			read_palette_record_entry(&a3, &palette_ram_address);
			a6 = mem_read32(a3);
			mem_write32(a4, palette_ram_address);
			count = 0xFu;
			a3 += 4u;
			a4 += 4u;
			do
			{
				result = mem_read16(a6);
				r82 = result;
				palette_offset = mem_read16(palette_ram_address);
				r79 = palette_offset;
				d7 = (result << 8) & 0x1F00u;
				d4 = ((uint32_t)palette_offset << 8) & 0x1F00u;
				t2 = a4;
				a4 += 2u;
				mem_write16(t2, d4);
				carry = d7 < d4;
				extend = carry;
				t3 = a4;
				a4 += 2u;
				mem_write16(t3, m68k_shift(M68K_ASR, (uint16_t)(d7 - d4), d1 & 0x3Fu, extend, 16));
				d7 = (result << 3) & 0x1F00u;
				d4 = ((uint32_t)palette_offset << 3) & 0x1F00u;
				t4 = a4;
				a4 += 2u;
				mem_write16(t4, d4);
				carry = d7 < d4;
				extend = carry;
				t5 = a4;
				a4 += 2u;
				mem_write16(t5, m68k_shift(M68K_ASR, (uint16_t)(d7 - d4), d1 & 0x3Fu, extend, 16));
				d7 = (result >> 2) & 0x1F00u;
				d4 = (palette_offset >> 2) & 0x1F00u;
				r76 = d4;
				t6 = a4;
				a4 += 2u;
				mem_write16(t6, d4);
				carry = d7 < d4;
				extend = carry;
				t7 = a4;
				a4 += 2u;
				mem_write16(t7, m68k_shift(M68K_ASR, (uint16_t)(d7 - d4), d1 & 0x3Fu, extend, 16));
				t8 = count - 1u;
				count = t8;
				r74 = count;
				a6 += 2u;
				palette_ram_address += 2u;
			} while (t8 != 0xFFFFu);
			t9 = count_2 - 1u;
			count_2 = t9;
		} while (t9 != 0xFFFFu);
	}
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_palette_offset = (*p_palette_offset & 0xFFFF0000u) | palette_offset;
	*p_result = (*p_result & 0xFFFF0000u) | (result & 0xFFFFu);
	*p_palette_ram_address = palette_ram_address;
}

/* Reads a palette record entry, stores the raw word, sets the palette mode, and computes the K053245
   palette RAM address from the record's colour bank and the protection word. */
void read_palette_record_entry(uint32_t *p_record_pointer, uint32_t *p_palette_ram_address)
{
	uint32_t record_pointer = *p_record_pointer;

	*p_palette_ram_address = TABLE32(palette_banks_05c358, (mem_read16(record_pointer) & 0x700u) >> 6);
	unk_105A0A = mem_read16(record_pointer);
	unk_1058FC = 0x6007u;
	*p_palette_ram_address += (int16_t)((uint32_t)io_read16(PROTECTION_1C0800) << 5);
	record_pointer += 2u;
	*p_record_pointer = record_pointer;
}

/* Clears a block of palette RAM entries starting at the palette bank base, writing zero words at each
   entry until the requested count is reached. */
uint32_t clear_palette_banks(uint32_t count)
{
	uint32_t a4 = 0, d7 = 0;
	uint16_t t1 = 0;

	a4 = 0x105300u;
	count = (count & ~0xFFFFu) | 5u;
	d7 = 0u;
	do
	{
		mem_write32(a4, d7);
		a4 += 0xC4u;
		t1 = count - 1u;
		count = (count & ~0xFFFFu) | t1;
	} while (t1 != 0xFFFFu);
	r82 = count;
	return count;
}

/* Dispatches to the current wave sub-state handler: sprite scroll timer, wave respawn, sprite position
   reset, or a no-op. */
void dispatch_wave_substate(void)
{
	switch ((uint32_t)(int8_t)unk_10400D)
	{
	case 0:
		tick_sprite_scroll_timer();
		return;
	case 1:
		respawn_wave_object_batch();
		return;
	case 2:
		reset_sprite_positions();
		return;
	case 3:
		empty_handler_placeholder();
		return;
	}
}

/* Decrements the sprite scroll timer and, when it expires, hides two sprite layers and increments the
   scroll phase counter. */
void tick_sprite_scroll_timer(void)
{
	uint8_t t1 = 0;

	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 == 1u)
	{
		io_write8(SPRITES_1801AA, 0u);
		io_write8(SPRITES_18022A, 0u);
		unk_10400D++;
	}
}

/* When the wave spawn counter drops below a threshold, clears several sprite slots, loads a new batch of
   stage objects, resets their positions and scroll offsets, and increments the wave counter. */
void respawn_wave_object_batch(void)
{
	uint32_t a4 = 0, a6 = 0, ignored = 0, ignored_2 = 0, object_table = 0;

	a6 = SPRITE_RAM + 0x180u;
	if ((int16_t)io_read16(SPRITES_1801D4) <= 0x70)
	{
		io_write16(a6 + 0x78u, 0u);
		io_write16(a6 + 0x7Eu, 0u);
		io_write16(a6 + 0x7Cu, 0u);
		io_write16(a6 + 0xF8u, 0u);
		io_write16(a6 + 0xFEu, 0u);
		io_write16(a6 + 0xFCu, 0u);
		object_table = object_list_070c3c_ADDRESS;
		io_write16(a6 + 0x40u, io_read16(a6 + 0x50u));
		a4 = a6;
		r52 = a4;
		r82 = 4u;
		load_stage_object_batch(object_table, a4, &ignored, &ignored_2);
		io_write16(SPRITES_1801D4, 0x70u);
		io_write16(SPRITES_180254, 0x70u);
		io_write16(SPRITES_1801D0, io_read16(SPRITES_1801C0));
		io_write16(SPRITES_180250, io_read16(SPRITES_1801C0));
		io_write16(SPRITES_1801FC, 0x240u);
		io_write16(SPRITES_18027C, 0x240u);
		io_write16(SPRITES_1801FE, 0xFFC0u);
		io_write16(SPRITES_18027E, 0xFFC0u);
		unk_10400D++;
	}
}

/* Resets sprite position and offset fields to default values and increments a frame counter, unless the
   sprite is already past a threshold. */
void reset_sprite_positions(void)
{
	uint32_t a6 = 0;

	a6 = SPRITE_RAM + 0x180u;
	if ((int16_t)io_read16(SPRITES_1801D4) > 0x70)
	{
		empty_handler_placeholder();
		return;
	}
	io_write16(a6 + 0x54u, 0x70u);
	io_write16(a6 + 0xD4u, 0x70u);
	io_write16(a6 + 0x78u, 0u);
	io_write16(a6 + 0x7Eu, 0u);
	io_write16(a6 + 0x7Cu, 0u);
	io_write16(a6 + 0xF8u, 0u);
	io_write16(a6 + 0xFEu, 0u);
	io_write16(a6 + 0xFCu, 0u);
	unk_10400D++;
	empty_handler_placeholder();
}

/* This handler holds no code at all, so it leaves the game state exactly as it was. */
void empty_handler_placeholder(void)
{
}
