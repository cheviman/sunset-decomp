/**
 *    Name:        system/sound_editor.c
 *    Description: a sound and text editor left in the program: its scripts, font and entries
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    09-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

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
	value = mem_read16(wave_table + 2u + (uint16_t)((uint32_t)test_item_cursor << 2));
	advance_wave_buffer(value);
}

/* Dispatches on the wave command index and calls the matching handler to advance the sequence, copy
   fonts, reset playback, load palettes, or update wave state. */
void run_wave_script_command(void)
{
	uint32_t jump_target = 0;

	if (jobs_pending != 0u)
	{
		skip_wave_command();
		return;
	}
	jump_target = code_table_01821c[scene_step];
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

	scene_step++;
	test_item_cursor = 0u;
	value = 0x1941u;
	advance_wave_buffer(value);
	load_waveform_fonts();
	table_index = test_item_cursor;
	load_wave_sample_pair(table_index);
}

/* Runs the wave editor and font decoder commands from a data table, dispatching each entry to the
   matching font or waveform routine, then advances the wave buffer. */
void run_font_decode_script(void)
{
	uint8_t font_decode_flags = 0;
	uint16_t count = 0, value = 0, waveform_sample = 0, waveform_sample_index = 0;
	uint32_t command_table_cursor = 0, font_glyph_pointer = 0, script_cursor = 0, waveform_data_base = 0;
	uint16_t remaining_commands = 0;
	uint32_t jump_target = 0;

	run_wave_editor_command();
	load_waveform_fonts();
	count = 4u;
	waveform_data_base = sound_wave_block_ADDRESS;
	command_table_cursor = data_01905c_ADDRESS;
	do
	{
		script_cursor = DATA32(command_table_cursor);
		font_glyph_pointer = mem_read32(script_cursor);
		script_cursor += 4u;
		waveform_sample_index = mem_read16(script_cursor);
		font_decode_flags = 0x60u;
		waveform_sample = sound_wave_block((uint32_t)(int16_t)waveform_sample_index);
		command_table_cursor += 4u;
		script_cursor += 2u;
		if (waveform_sample != TABLE8(data_019a52, (uint32_t)(int16_t)waveform_sample_index))
			font_decode_flags = 0x20u;
		waveform_sample = (uint16_t)waveform_sample;
		jump_target = mem_read32(script_cursor);
		switch (jump_target)
		{
		case draw_single_font_char_ADDRESS:
			draw_single_font_char(font_decode_flags, (uint8_t)waveform_sample, font_glyph_pointer);
			break;
		case draw_extended_font_char_ADDRESS:
			draw_extended_font_char(font_decode_flags, (uint8_t)waveform_sample, font_glyph_pointer);
			break;
		case draw_indexed_font_char_ADDRESS:
			draw_indexed_font_char(font_decode_flags, waveform_sample, font_glyph_pointer);
			break;
		case clear_font_state_ADDRESS:
			clear_font_state();
			break;
		case draw_conditional_font_char_ADDRESS:
			draw_conditional_font_char(font_decode_flags, (uint8_t)waveform_sample, font_glyph_pointer);
			break;
		case decode_font_set_ADDRESS:
			decode_font_set(font_decode_flags, (uint8_t)waveform_sample, font_glyph_pointer);
			break;
		case decode_font_set_two_ADDRESS:
			decode_font_set_two(font_decode_flags, (uint8_t)waveform_sample, font_glyph_pointer);
			break;
		case reset_text_buffer_ADDRESS:
			reset_text_buffer();
			break;
		case decode_font_by_variant_ADDRESS:
			decode_font_by_variant(font_decode_flags, (uint8_t)waveform_sample, font_glyph_pointer);
			break;
		case clear_wave_state_ADDRESS:
			clear_wave_state();
			break;
		case decode_font_and_append_char_and_byte_ADDRESS:
			decode_font_and_append_char_and_byte(font_decode_flags, (uint8_t)waveform_sample, font_glyph_pointer);
			break;
		case build_waveform_entry_ADDRESS:
			build_waveform_entry(font_decode_flags, font_glyph_pointer);
			break;
		case build_waveform_entry_b_ADDRESS:
			build_waveform_entry_b(font_decode_flags, font_glyph_pointer);
			break;
		}
		remaining_commands = count - 1u;
		count = remaining_commands;
	} while (remaining_commands != 0xFFFFu);
	value = 0x1998u;
	if (test_item_cursor >= 5u)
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

	if (sound_wave_block(0) != 0u)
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
	uint8_t coin_extra = 0;
	uint32_t source = 0;

	if (sound_wave_block(0) != 0u || coin_slots_linked == 0u)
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
	coin_extra = start_coins_extra;
	mem_write8(destination, character);
	mem_write8(destination + 1u, coin_extra);
}

/* Writes a waveform entry with its colour and two sample flags into the decoded font buffer. */
void build_waveform_entry(uint8_t colour, uint32_t destination)
{
	uint8_t coin_count = 0, coin_icon_flag = 0, d3 = 0, d4 = 0;
	uint32_t source = 0;

	if (sound_wave_block(0) != 0u)
		return;
	source = data_01929c_ADDRESS;
	destination = decode_font_encoding(colour, destination, source);
	destination -= 0x22u;
	coin_icon_flag = 0x10u;
	coin_count = (uint8_t)(coin_a_coins + start_coins_extra);
	if (coin_count != 1u)
		coin_icon_flag = 0x23u;
	mem_write8(destination, colour);
	destination++;
	mem_write8(destination, coin_count);
	destination += 0xBu;
	mem_write8(destination, colour);
	destination++;
	mem_write8(destination, coin_icon_flag);
	destination += 3u;
	d3 = 0x10u;
	d4 = coin_a_credits;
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
	uint8_t d3 = 0, d4 = 0, waveform_sample_count = 0, waveform_type = 0;
	uint32_t source = 0;

	if (sound_wave_block(0) != 0u)
		return;
	source = data_01929c_ADDRESS;
	destination = decode_font_encoding(colour, destination, source);
	destination -= 0x22u;
	waveform_type = 0x10u;
	waveform_sample_count = coin_b_coins;
	if (waveform_sample_count != 1u)
		waveform_type = 0x23u;
	mem_write8(destination, colour);
	destination++;
	mem_write8(destination, waveform_sample_count);
	destination += 0xBu;
	mem_write8(destination, colour);
	destination++;
	mem_write8(destination, waveform_type);
	destination += 3u;
	d3 = 0x10u;
	d4 = coin_b_credits;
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

	if (sound_wave_block(0) != 0u)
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
	if (test_item_cursor == 2u)
		colour = 0x80u;
	decode_font_encoding(colour, destination, source);
	if (coin_slots_linked != 0u)
	{
		destination = TILE_RAM + 0x624u;
		source = data_01934a_ADDRESS;
		colour = 0u;
		if (test_item_cursor == 3u)
			colour = 0x80u;
		decode_font_encoding(colour, destination, source);
		destination = TILE_RAM + 0x724u;
		source = data_019358_ADDRESS;
		colour = 0u;
		if (test_item_cursor == 4u)
			colour = 0x80u;
		decode_font_encoding(colour, destination, source);
		return;
	}
	destination = TILE_RAM + 0x624u;
	source = data_01932e_ADDRESS;
	colour = 0u;
	if (test_item_cursor == 3u)
		colour = 0x80u;
	decode_font_encoding(colour, destination, source);
	destination = TILE_RAM + 0x724u;
	source = data_01933c_ADDRESS;
	colour = 0u;
	if (test_item_cursor == 4u)
		colour = 0x80u;
	decode_font_encoding(colour, destination, source);
	destination = TILE_RAM + 0x51Eu;
	source = data_019316_ADDRESS;
	colour = 0u;
	decode_font_encoding(colour, destination, source);
}

/* Runs one wave editor command by reading the command word and index, resetting the wave timer, toggling
   the wave effect or display, cycling waveform samples, or loading a sound CPU table. */
void run_wave_editor_command(void)
{
	uint8_t cursor_mask = 0, direction = 0, input_copy = 0;
	uint16_t d0 = 0, test_input = 0;
	uint32_t source_table = 0, wave_block_object = 0;
	uint8_t button_group = 0, cursor_bits = 0;

	test_input = test_pressed_inputs;
	input_copy = (uint8_t)test_input;
	if (test_input == 0u)
	{
		reset_wave_timer();
		return;
	}
	button_group = test_input & 0xCu;
	d0 = button_group;
	if (button_group != 0u)
	{
		switch (d0)
		{
		case 4:
			wave_step_down_complex();
			return;
		case 8:
			cycle_wave_samples();
			return;
		case 0:
		case 12:
		case 16:
			reset_wave_timer();
			return;
		}
	}
	cursor_mask = 3u;
	if (test_item_cursor >= 5u)
		cursor_mask = 0x10u;
	cursor_bits = input_copy & cursor_mask;
	direction = cursor_bits;
	if (cursor_bits == 0u)
	{
		reset_wave_timer();
		return;
	}
	wave_block_object = sound_wave_block_ADDRESS;
	source_table = data_019a52_ADDRESS;
	switch (test_item_cursor)
	{
	case 6:
		advance_frame_counter_fast();
		return;
	case 7:
		advance_frame_counter_slow();
		return;
	case 0:
		toggle_wave_effect(wave_block_object);
		return;
	case 1:
		toggle_waveform_display(wave_block_object);
		return;
	case 2:
		cycle_waveform_sample(direction, wave_block_object);
		return;
	case 3:
		step_wave_sample_index(direction, wave_block_object);
		return;
	case 4:
		update_wave_position(direction, wave_block_object);
		return;
	case 5:
		load_sound_cpu_table(source_table, wave_block_object);
		return;
	}
}

/* Decrements the wave index with wrapping and uses a flag to choose between loading a wave sample pair
   or a sample at the current index. */
void wave_step_down_complex(void)
{
	uint8_t previous_cursor = 0;
	uint8_t old_cursor = 0;

	previous_cursor = test_item_cursor;
	old_cursor = test_item_cursor;
	test_item_cursor = old_cursor - 1u;
	if (old_cursor == 0u)
		test_item_cursor = 7u;
	if (test_item_cursor == 4u)
	{
		if (sound_wave_block(0) == 0u)
		{
			load_wave_sample_pair(previous_cursor);
			return;
		}
		load_wave_sample_at_index(previous_cursor);
		return;
	}
	if (test_item_cursor != 3u)
	{
		if (test_item_cursor != 2u)
		{
			if (test_item_cursor != 1u)
			{
				load_wave_sample_pair(previous_cursor);
				return;
			}
			test_item_cursor = 0u;
			load_wave_sample_pair(previous_cursor);
			return;
		}
		if (sound_wave_block(0) != 0u)
		{
			load_wave_sample_at_index(previous_cursor);
			return;
		}
		if (coin_slots_linked != 0u)
		{
			load_wave_sample_pair(previous_cursor);
			return;
		}
		test_item_cursor--;
		load_wave_sample_pair(previous_cursor);
		return;
	}
	if (sound_wave_block(0) != 0u)
	{
		load_wave_sample_at_index(previous_cursor);
		return;
	}
	if (coin_slots_linked == 0u)
	{
		load_wave_sample_pair(previous_cursor);
		return;
	}
	test_item_cursor--;
	load_wave_sample_pair(previous_cursor);
}

/* Resets the wave sample counter to zero and loads the wave sample pair for the given index. */
void load_wave_sample_at_index(uint8_t wave_index)
{
	test_item_cursor = 0u;
	load_wave_sample_pair(wave_index);
}

/* Unused: Loads a wave sample at the given index if a flag is set, otherwise loads the wave sample pair. */
void unreached_018596(uint8_t wave_index)
{
	if (sound_wave_block(0) != 0u)
	{
		load_wave_sample_at_index(wave_index);
		return;
	}
	load_wave_sample_pair(wave_index);
}

/* Cycles through wave sample indices, skipping or jumping ahead based on playback flags, and loads the
   wave sample pair at each step. */
void cycle_wave_samples(void)
{
	uint8_t table_index = 0;

	table_index = test_item_cursor;
	test_item_cursor++;
	if (test_item_cursor >= 8u)
		test_item_cursor = 0u;
	if (test_item_cursor == 1u)
	{
		if (sound_wave_block(0) != 0u)
		{
			test_item_cursor = 5u;
			load_wave_sample_pair(table_index);
			return;
		}
		test_item_cursor++;
		load_wave_sample_pair(table_index);
		return;
	}
	if (test_item_cursor != 2u)
	{
		if (test_item_cursor != 3u)
		{
			if (test_item_cursor != 4u)
			{
				load_wave_sample_pair(table_index);
				return;
			}
			if (sound_wave_block(0) != 0u)
			{
				test_item_cursor = 5u;
				load_wave_sample_pair(table_index);
				return;
			}
			load_wave_sample_pair(table_index);
			return;
		}
		if (sound_wave_block(0) != 0u)
		{
			test_item_cursor = 5u;
			load_wave_sample_pair(table_index);
			return;
		}
		if (coin_slots_linked == 0u)
		{
			load_wave_sample_pair(table_index);
			return;
		}
		test_item_cursor++;
		load_wave_sample_pair(table_index);
		return;
	}
	if (sound_wave_block(0) != 0u)
	{
		test_item_cursor = 5u;
		load_wave_sample_pair(table_index);
		return;
	}
	if (coin_slots_linked != 0u)
	{
		load_wave_sample_pair(table_index);
		return;
	}
	test_item_cursor++;
	load_wave_sample_pair(table_index);
}

/* Resets the wave sound timer to zero. */
void reset_wave_timer(void)
{
}

/* Toggles a wave sound effect flag by inverting all its bits. */
void toggle_wave_effect(uint32_t unused)
{
	sound_wave_block(0) ^= 0xFFu;
}

/* Toggles the waveform display on or off, resetting the timer and loading the first sample when turned
   on. */
void toggle_waveform_display(uint32_t sample_index)
{
	coin_slots_linked ^= 0xFFu;
	start_coins_extra = 0u;
	if (coin_slots_linked == 0u)
	{
		reset_wave_timer();
		return;
	}
	coin_a_setting = coin_b_setting;
	load_wave_sample(sample_index);
}

/* Steps the waveform sample index up or down, wrapping around at the sample count. */
void cycle_waveform_sample(uint8_t direction, uint32_t sample_index)
{
	uint8_t current_sample = 0;

	if ((direction & 1u) != 0u)
	{
		current_sample = start_coins_extra;
		start_coins_extra = current_sample - 1u;
		if (current_sample != 0u)
		{
			reset_wave_timer();
			return;
		}
		start_coins_extra = 4u;
		return;
	}
	start_coins_extra++;
	if (start_coins_extra < 5u)
	{
		reset_wave_timer();
		return;
	}
	start_coins_extra = 0u;
}

/* Increments or decrements the wave sample index (wrapping at sixteen) and loads the next waveform
   sample from the table. */
void step_wave_sample_index(uint8_t direction, uint32_t table)
{
	uint8_t previous_wave_index = 0;

	if ((direction & 1u) != 0u)
	{
		previous_wave_index = coin_a_setting;
		coin_a_setting = previous_wave_index - 1u;
		if (previous_wave_index != 0u)
		{
			load_wave_sample(table);
			return;
		}
		coin_a_setting = 0xFu;
		load_wave_sample(table);
		return;
	}
	coin_a_setting++;
	if (coin_a_setting < 0x10u)
	{
		load_wave_sample(table);
		return;
	}
	coin_a_setting = 0u;
	load_wave_sample(table);
}

/* Loads the next waveform sample from a data table into the sound hardware using an index. */
void load_wave_sample(uint32_t unused)
{
	AT16(coin_a_coins, -1) = data_01879e[coin_a_setting];
}

/* Steps the wave position counter up or down with wrapping, copies it to the sample index when active,
   and writes the table entry into the wave buffer. */
void update_wave_position(uint8_t direction, uint32_t table)
{
	uint8_t previous_wave_phase = 0, saved_wave_phase = 0;

	if (coin_slots_linked != 0u)
	{
		if ((direction & 1u) != 0u)
		{
			previous_wave_phase = coin_b_setting;
			coin_b_setting = previous_wave_phase - 1u;
			if (previous_wave_phase == 0u)
				coin_b_setting = 0xFu;
		}
		else
		{
			coin_b_setting++;
			if (coin_b_setting >= 0x10u)
				coin_b_setting = 0u;
		}
		coin_a_setting = coin_b_setting;
		load_wave_sample(table);
	}
	else if ((direction & 1u) != 0u)
	{
		saved_wave_phase = coin_b_setting;
		coin_b_setting = saved_wave_phase - 1u;
		if (saved_wave_phase == 0u)
			coin_b_setting = 0xFu;
	}
	else
	{
		coin_b_setting++;
		if (coin_b_setting >= 0x10u)
			coin_b_setting = 0u;
	}
	AT16(coin_b_coins, -1) = data_01879e[coin_b_setting];
}

/* Copies four 32-bit words from a source table into the sound CPU's table at the current bank offset. */
void load_sound_cpu_table(uint32_t source_table, uint32_t destination_table)
{
	AT32(sound_wave_block(0), -3) = mem_read32(source_table);
	AT32(coin_b_coins, -3) = mem_read32(source_table + 4u);
	AT32(coin_b_setting, -3) = mem_read32(source_table + 8u);
	coin_settings_tail = mem_read32(source_table + 0xCu);
}

/* Reads the low and high words from a waveform data table at the given index and advances the wave
   buffer with each. */
void load_wave_sample_pair(uint32_t table_index)
{
	uint32_t high_word = 0, table = 0;

	table = data_0193f4_ADDRESS;
	table_index = table_index & 0xFFu;
	table_index = read_table_word_low(table_index, table);
	advance_wave_buffer((uint16_t)table_index);
	high_word = test_item_cursor;
	high_word = read_table_word_high(high_word, table);
	advance_wave_buffer((uint16_t)high_word);
}

/* Reads a 16-bit word from a table at an index-scaled offset, with hardcoded overrides for indices three
   and four when the alternate bank is active. */
uint32_t read_table_word_low(uint32_t index, uint32_t table)
{
	if (coin_slots_linked != 0u)
	{
		index = (uint16_t)(index << 2);
		index = mem_read16(table + index);
		return index;
	}
	if (index == 3u)
	{
		index = 0x1952u;
		return index;
	}
	if (index == 4u)
	{
		index = 0x1912u;
		return index;
	}
	index = (uint16_t)(index << 2);
	index = mem_read16(table + index);
	return index;
}

/* Reads a 16-bit word from a table two bytes past the low-word offset, with hardcoded overrides for
   indices three and four when the alternate bank is active. */
uint32_t read_table_word_high(uint32_t index, uint32_t table)
{
	if (coin_slots_linked != 0u)
	{
		index = (uint16_t)(index << 2);
		index = mem_read16(table + 2u + index);
		return index;
	}
	if (index == 3u)
	{
		index = 0x1953u;
		return index;
	}
	if (index == 4u)
	{
		index = 0x1913u;
		return index;
	}
	index = (uint16_t)(index << 2);
	index = mem_read16(table + 2u + index);
	return index;
}

/* Compares the wave table against a copy each frame; when it changes, resets the wave index and advances
   the wave buffer with a starting frequency and a secondary table entry. */
void check_wave_table_change(void)
{
	uint8_t wave_index = 0;
	uint16_t count = 0, value = 0;
	uint32_t free_play_cursor = 0, wave_block_cursor = 0;
	uint16_t entries_remaining = 0;
	uint32_t saved_wave_entry = 0, wave_block_address = 0;

	free_play_cursor = free_play_ADDRESS;
	wave_block_cursor = sound_wave_block_ADDRESS;
	count = 0x1Fu;
	for (;;)
	{
		saved_wave_entry = mem_read32(free_play_cursor);
		wave_block_address = wave_block_cursor;
		wave_block_cursor += 4u;
		free_play_cursor += 4u;
		if (mem_read32(wave_block_address) != saved_wave_entry)
			break;
		entries_remaining = count - 1u;
		count = entries_remaining;
		if (entries_remaining == 0xFFFFu)
		{
			settings_changed = 0u;
			mode_timer = 0u;
			game_scene = 0u;
			scene_timer = 0u;
			scene_step = 0u;
			return;
		}
	}
	if (settings_changed != 0u)
	{
		settings_changed = 0u;
		mode_timer = 0u;
		game_scene = 0u;
		scene_timer = 0u;
		scene_step = 0u;
		return;
	}
	settings_changed = 0xFFu;
	scene_step++;
	if (test_item_cursor != 6u)
	{
		test_item_cursor = 0u;
		value = 0x1948u;
		advance_wave_buffer(value);
		value = 0x1943u;
		advance_wave_buffer(value);
		wave_index = test_item_cursor;
		advance_wave_from_secondary_table(wave_index);
		return;
	}
	test_item_cursor = 0u;
	value = 0x195Au;
	advance_wave_buffer(value);
	value = 0x1943u;
	advance_wave_buffer(value);
	wave_index = test_item_cursor;
	advance_wave_from_secondary_table(wave_index);
}

/* Advances the wave buffer using two values from a second data table at the given index. */
void advance_wave_from_secondary_table(uint8_t wave_index)
{
	uint32_t wave_table = 0;

	wave_table = data_019414_ADDRESS;
	advance_wave_from_table(wave_index, wave_table);
}

/* Reads the wave control byte and dispatches on it: resets the timer, steps the wave index up or down,
   or advances the wave buffer with a fixed pitch. */
void process_wave_control_byte(void)
{
	uint8_t wave_control_byte = 0, wave_control_copy = 0;
	uint16_t value = 0, wave_control_shifted = 0;
	uint16_t wave_direction_bits = 0;

	wave_control_byte = test_pressed_inputs;
	wave_control_copy = (uint8_t)wave_control_byte;
	if (wave_control_byte == 0u)
	{
		reset_wave_timer();
		return;
	}
	wave_direction_bits = wave_control_byte & 3u;
	wave_control_shifted = wave_direction_bits;
	if (wave_direction_bits != 0u)
	{
		switch ((uint16_t)((uint32_t)wave_control_shifted << 2))
		{
		case 0:
		case 12:
			reset_wave_timer();
			return;
		case 4:
			step_wave_index_down();
			return;
		case 8:
			step_wave_index_up();
			return;
		}
	}
	if ((wave_control_copy & 0x10u) == 0u)
	{
		reset_wave_timer();
		return;
	}
	if (test_item_cursor == 0u)
	{
		scene_step++;
		value = 0x19C3u;
		advance_wave_buffer(value);
		return;
	}
	scene_step += 6u;
	value = 0x19C3u;
	advance_wave_buffer(value);
	value = 0x1976u;
	advance_wave_buffer(value);
	scene_timer = 0x78u;
}

/* Decrements the wave index and advances the wave buffer from the secondary table, wrapping the index to
   one when it reaches zero. */
void step_wave_index_down(void)
{
	uint8_t wave_index = 0;
	uint8_t current_wave_index = 0;

	wave_index = test_item_cursor;
	current_wave_index = test_item_cursor;
	test_item_cursor = current_wave_index - 1u;
	if (current_wave_index != 0u)
	{
		advance_wave_from_secondary_table(wave_index);
		return;
	}
	test_item_cursor = 1u;
	advance_wave_from_secondary_table(wave_index);
}

/* Increments the wave index and advances the wave buffer from the secondary table, wrapping the index to
   zero when it reaches two. */
void step_wave_index_up(void)
{
	uint8_t wave_index = 0;

	wave_index = test_item_cursor;
	test_item_cursor++;
	if (test_item_cursor < 2u)
	{
		advance_wave_from_secondary_table(wave_index);
		return;
	}
	test_item_cursor = 0u;
	advance_wave_from_secondary_table(wave_index);
}

/* Resets the wave state, writes a reset value into the wave buffer, and copies thirty-two longwords from
   the wave table to the active wave bank. */
void copy_wave_table_and_reset(void)
{
	uint16_t count = 0, value = 0;
	uint32_t wave_bank_dest = 0, wave_table_source = 0;
	uint16_t entries_remaining = 0;
	uint32_t source_entry = 0;

	scene_step++;
	value = 0x1963u;
	advance_wave_buffer(value);
	settings_write_wait = 3u;
	wave_table_source = sound_wave_block_ADDRESS;
	wave_bank_dest = free_play_ADDRESS;
	count = 0x1Fu;
	do
	{
		source_entry = wave_bank_dest;
		wave_bank_dest += 4u;
		mem_write32(source_entry, mem_read32(wave_table_source));
		entries_remaining = count - 1u;
		count = entries_remaining;
		wave_table_source += 4u;
	} while (entries_remaining != 0xFFFFu);
}

/* Resets the wave state, sets the wave stop flag, and writes a stop value into the wave buffer. */
void set_wave_stop_flag(void)
{
	uint16_t value = 0;

	scene_step++;
	jobs_pending = 1u;
	value = 0x1D00u;
	advance_wave_buffer(value);
}

/* Sets the wave stop flag and writes a stop value into the wave buffer, but only if the wave is not
   already stopped. */
void trigger_wave_stop(void)
{
	uint16_t value = 0;

	if (jobs_pending != 0u)
		return;
	settings_write_status = 0u;
	scene_step++;
	jobs_pending = 1u;
	value = 0x1E00u;
	advance_wave_buffer(value);
}

/* Steps the wave buffer position forward by two, or resets it to the buffer start when a countdown
   finishes. */
void advance_wave_position(void)
{
	uint16_t value = 0;
	uint8_t settings_write_remaining = 0;

	if (jobs_pending != 0u)
		return;
	if (settings_write_status != 0u)
	{
		settings_write_remaining = settings_write_wait;
		settings_write_wait = settings_write_remaining - 1u;
		if (settings_write_remaining == 1u)
		{
			value = 0x1F00u;
			advance_wave_buffer(value);
			return;
		}
		scene_step -= 2u;
		return;
	}
	scene_step++;
}

/* Increments the score counter and sets the score-active flag. */
void set_score_flag(void)
{
	scene_step++;
	scene_timer = 1u;
}

/* Counts down a wave timer and, when it reaches zero, disables the scroll layer and clears the wave
   counters. */
void reset_wave_sequence(void)
{
	uint8_t enable_flag = 0;
	uint8_t current_scene_timer = 0;

	current_scene_timer = scene_timer;
	scene_timer = current_scene_timer - 1u;
	if (current_scene_timer == 1u)
	{
		enable_flag = flip_screen;
		set_scroll_layer_enable(enable_flag);
		settings_changed = 0u;
		mode_timer = 0u;
		game_scene = 0u;
		scene_timer = 0u;
		scene_step = 0u;
	}
}

/* Calls the wave mode handler to switch on the wave mode byte and start, initialise, or update the wave
   sequence. */
void run_wave_mode_handler(void)
{
	dispatch_wave_mode_handler();
}

/* Dispatches the command at the current wave script index through the first command table, running the
   matching wave, font, or display routine. */
void dispatch_wave_command_table_one(void)
{
	uint32_t jump_target = 0;

	if (jobs_pending != 0u)
	{
		skip_wave_command();
		return;
	}
	jump_target = code_table_018a58[scene_step];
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

/* Advances the wave buffer, copies the first palette record into palette RAM, sets a wave flag, and
   queues a frequency pair. */
void load_wave_palette_one(void)
{
	uint16_t value = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, record = 0;

	scene_step++;
	record = palette_record_00e174_ADDRESS;
	copy_palette_from_record(record, &ignored, &ignored_2, &ignored_3);
	jobs_pending = 1u;
	value = 0x1C00u;
	advance_wave_buffer(value);
}

/* Clears the score counter and active flags when the score-display mode bit is set. */
void clear_score_flags(void)
{
	if ((test_pressed_inputs & 0x10u) != 0u)
	{
		mode_timer = 0u;
		game_scene = 0u;
		scene_timer = 0u;
		scene_step = 0u;
	}
}

/* Dispatches the command at the current wave script index through the second command table, running the
   matching wave, font, or display routine. */
void dispatch_wave_command_table_two(void)
{
	uint32_t jump_target = 0;

	if (jobs_pending != 0u)
	{
		skip_wave_command();
		return;
	}
	jump_target = code_table_018aa6[scene_step];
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

/* Advances the wave buffer, copies the second palette record into palette RAM, and queues two frequency
   values. */
void load_wave_palette_two(void)
{
	uint16_t value = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, record = 0;

	scene_step++;
	record = palette_record_00e260_ADDRESS;
	copy_palette_from_record(record, &ignored, &ignored_2, &ignored_3);
	value = 0x1977u;
	advance_wave_buffer(value);
	value = 0x1978u;
	advance_wave_buffer(value);
}

/* Dispatches the current wave editor command from the first command table, or returns early when the
   editor is busy. */
void dispatch_wave_editor_command(void)
{
	uint32_t jump_target = 0;

	if (jobs_pending != 0u)
	{
		skip_wave_command();
		return;
	}
	jump_target = code_table_018ae2[scene_step];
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

/* Advances the wave buffer, copies the third palette record into palette RAM, and queues two frequency
   values. */
void load_wave_palette_three(void)
{
	uint16_t value = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, record = 0;

	scene_step++;
	record = palette_record_00e19a_ADDRESS;
	copy_palette_from_record(record, &ignored, &ignored_2, &ignored_3);
	value = 0x1902u;
	advance_wave_buffer(value);
	value = 0x193Fu;
	advance_wave_buffer(value);
}

/* Writes dip switch settings to tile RAM and video RAM, updating the switch display tiles. */
void update_dip_switch_tile_display(void)
{
	uint8_t coin_and_service_bits = 0, d0 = 0, pattern_index = 0, player_controls = 0;
	uint32_t byte_value = 0, destination = 0, io_address = 0, io_base_address = 0;

	if (jobs_pending != 0u)
		return;
	if ((uint8_t)((p1_controls & 0x10u) | ((p2_controls & 0x10u) << 1)) == 0x30u)
	{
		mode_timer = 0u;
		game_scene = 0u;
		scene_timer = 0u;
		scene_step = 0u;
		return;
	}
	io_base_address = TILE_RAM + 0x52Au;
	destination = TILE_RAM + 0x31Eu;
	player_controls = p1_controls;
	coin_and_service_bits = system_inputs >> 4;
	pattern_index = (uint8_t)player_controls;
	write_wave_bits_to_io(player_controls, coin_and_service_bits, io_base_address);
	copy_tile_pattern_to_vram(pattern_index, destination);
	io_base_address = TILE_RAM + 0x53Cu;
	destination = TILE_RAM + 0x330u;
	d0 = p2_controls;
	coin_and_service_bits = coin_and_service_bits >> 1;
	pattern_index = (uint8_t)d0;
	write_wave_bits_to_io(d0, coin_and_service_bits, io_base_address);
	copy_tile_pattern_to_vram(pattern_index, destination);
	io_base_address = TILE_RAM + 0x54Eu;
	destination = TILE_RAM + 0x342u;
	d0 = p3_controls;
	coin_and_service_bits = coin_and_service_bits >> 1;
	pattern_index = (uint8_t)d0;
	write_wave_bits_to_io(d0, coin_and_service_bits, io_base_address);
	copy_tile_pattern_to_vram(pattern_index, destination);
	io_base_address = TILE_RAM + 0x560u;
	destination = TILE_RAM + 0x354u;
	d0 = p4_controls;
	coin_and_service_bits = coin_and_service_bits >> 1;
	pattern_index = (uint8_t)d0;
	write_wave_bits_to_io(d0, coin_and_service_bits, io_base_address);
	copy_tile_pattern_to_vram(pattern_index, destination);
	byte_value = system_inputs;
	io_address = TILE_RAM + 0xAC8u;
	write_bit_to_io(&byte_value, &io_address);
	write_bit_to_io(&byte_value, &io_address);
	write_bit_to_io(&byte_value, &io_address);
	write_bit_to_io(&byte_value, &io_address);
}

/* Writes a value and a second value as individual bits to a series of IO registers at spaced addresses. */
void write_wave_bits_to_io(uint32_t data_bits, uint8_t extra_bits, uint32_t io_base_address)
{
	uint32_t byte_value = 0;

	write_bit_to_io(&data_bits, &io_base_address);
	write_bit_to_io(&data_bits, &io_base_address);
	write_bit_to_io(&data_bits, &io_base_address);
	write_bit_to_io(&data_bits, &io_base_address);
	io_base_address += 0x80u;
	write_bit_to_io(&data_bits, &io_base_address);
	write_bit_to_io(&data_bits, &io_base_address);
	io_base_address += 0x80u;
	byte_value = extra_bits;
	write_bit_to_io(&byte_value, &io_base_address);
}

/* Shifts the least significant bit of a byte out, duplicates it across two IO registers at a base
   address, and advances the address by 0x80. */
void write_bit_to_io(uint32_t *p_byte_value, uint32_t *p_io_address)
{
	uint8_t byte_value = (uint8_t)*p_byte_value;
	uint32_t io_address = *p_io_address;
	uint32_t carry = 0, extend = 0;
	uint8_t shifted_byte = 0;

	carry = byte_value & 1u;
	extend = carry;
	byte_value = (uint8_t)byte_value >> 1;
	shifted_byte = m68k_shift(M68K_ROXL, 0u, 1u, extend, 8);
	io_write8(io_address, (uint32_t)shifted_byte << 5);
	io_write8(io_address + 1u, shifted_byte);
	io_address += 0x80u;
	*p_byte_value = (*p_byte_value & 0xFFFFFF00u) | byte_value;
	*p_io_address = io_address;
}

/* Copies a 16-byte tile pattern from a lookup table to video RAM at the given destination, with gaps
   between groups. */
void copy_tile_pattern_to_vram(uint8_t pattern_index, uint32_t destination)
{
	uint32_t source_address = 0;

	source_address = data_018c50[pattern_index & 0xFu];
	io_write8(destination, mem_read8(source_address));
	source_address++;
	destination++;
	io_write8(destination, mem_read8(source_address));
	source_address++;
	destination++;
	io_write8(destination, mem_read8(source_address));
	source_address++;
	destination++;
	io_write8(destination, mem_read8(source_address));
	source_address++;
	destination++;
	io_write8(destination, mem_read8(source_address));
	source_address++;
	destination++;
	io_write8(destination, mem_read8(source_address));
	source_address++;
	destination += 0x7Bu;
	for (uint32_t repeat = 0; repeat < 15u; repeat++)
	{
		io_write8(destination, mem_read8(source_address));
		source_address++;
		destination++;
	}
	io_write8(destination, mem_read8(source_address));
	source_address++;
	destination += 0x71u;
	io_write8(destination, mem_read8(source_address));
	source_address++;
	destination++;
	io_write8(destination, mem_read8(source_address));
	source_address++;
	destination++;
	io_write8(destination, mem_read8(source_address));
	source_address++;
	destination++;
	io_write8(destination, mem_read8(source_address));
	source_address++;
	destination++;
	io_write8(destination, mem_read8(source_address));
	io_write8(destination + 1u, mem_read8(source_address + 1u));
}

/* Dispatches the current wave editor command from the alternate command table, or returns early when the
   editor is busy. */
void dispatch_wave_editor_command_alt(void)
{
	uint32_t jump_target = 0;

	if (jobs_pending != 0u)
	{
		skip_wave_command();
		return;
	}
	jump_target = code_table_018e5a[scene_step];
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

/* Advances the wave buffer, copies the third palette record, clears the wave state bytes, queues a
   frequency pair, and draws the score digits. */
void load_wave_palette_four(void)
{
	uint8_t base_value = 0;
	uint16_t value = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, record = 0;

	scene_step++;
	record = palette_record_00e19a_ADDRESS;
	copy_palette_from_record(record, &ignored, &ignored_2, &ignored_3);
	value = 0x1979u;
	advance_wave_buffer(value);
	sound_test_sent = 0u;
	sound_test_mode = 0u;
	sound_test_code = 0u;
	sound_test_repeat = 0u;
	base_value = sound_test_mode;
	queue_wave_frequency_pair(base_value);
	draw_wave_counter_digits();
}

/* Resets the wave counters when the wave is stopped, otherwise cycles the frequency and sends start,
   stop, or frequency commands to the sound CPU based on the wave state. */
void update_wave_state(void)
{
	if ((test_pressed_inputs & 0x10u) != 0u)
	{
		mode_timer = 0u;
		game_scene = 0u;
		scene_timer = 0u;
		scene_step = 0u;
		return;
	}
	cycle_wave_frequency();
	switch ((uint16_t)((sound_test_mode & 3u) << 2))
	{
	case 0:
		send_wave_start_command();
		return;
	case 4:
		send_wave_stop_command();
		return;
	case 8:
		send_wave_sound_command();
		return;
	}
}

/* Cycles through a wave frequency pair, advancing or reversing the index based on direction flags, and
   queues the frequency into the wave sound buffer. */
void cycle_wave_frequency(void)
{
	uint8_t base_value = 0, test_button_flags = 0;
	uint8_t test_input_mask = 0, previous_test_mode = 0;

	base_value = sound_test_mode;
	test_input_mask = test_pressed_inputs & 0xCu;
	test_button_flags = test_input_mask;
	if (test_input_mask == 0u)
		return;
	if ((test_button_flags & 4u) != 0u)
	{
		previous_test_mode = sound_test_mode;
		sound_test_mode = previous_test_mode - 1u;
		if (previous_test_mode == 0u)
			sound_test_mode = 2u;
	}
	else
	{
		sound_test_mode++;
		if (sound_test_mode >= 3u)
			sound_test_mode = 0u;
	}
	sound_test_sent = 0u;
	sound_test_repeat = 0u;
	queue_wave_frequency_pair(base_value);
}

/* Builds two frequency words from a base value and queues them into the wave sound buffer. */
void queue_wave_frequency_pair(uint16_t base_value)
{
	base_value = (uint16_t)base_value;
	base_value = (uint16_t)(((uint8_t)((uint32_t)base_value << 1) + 0x7Au) | 0x1900u);
	advance_wave_buffer(base_value);
	base_value = (uint16_t)((base_value & ~0xFFu) | sound_test_mode);
	base_value = (uint16_t)((((base_value & ~0xFFu) | (uint8_t)((uint32_t)base_value << 1)) + 0x7Bu) | 0x1900u);
	advance_wave_buffer(base_value);
}

/* Sends the wave start sound command byte to the sound CPU if the wave has not already been started. */
void send_wave_start_command(void)
{
	uint8_t sound_byte = 0;

	if (sound_test_sent == 0u)
	{
		sound_byte = 0x97u;
		send_sound_command_byte(sound_byte);
		sound_test_sent = 1u;
	}
}

/* Sends the wave stop sound command byte to the sound CPU if the wave has not already been stopped. */
void send_wave_stop_command(void)
{
	uint8_t sound_byte = 0;

	if (sound_test_sent == 0u)
	{
		sound_byte = 0xF9u;
		send_sound_command_byte(sound_byte);
		sound_test_sent = 1u;
	}
}

/* Updates the wave frequency timer and, when the wave sound is not yet pending, sends a sound command
   byte with the wave parameter to the sound CPU. */
void send_wave_sound_command(void)
{
	uint8_t sound_byte = 0;

	update_wave_frequency_timer();
	if (sound_test_sent != 0u)
		return;
	sound_test_sent = 1u;
	sound_byte = 0xF9u;
	send_sound_command_byte(sound_byte);
	sound_byte = sound_test_code;
	send_sound_command_byte(sound_byte);
}

/* Sends a single byte into the circular sound command buffer for the sound CPU. */
void send_sound_command_byte(uint8_t sound_byte)
{
	enqueue_sound_byte(sound_byte);
}

/* Decrements the wave frequency timer and adjusts the frequency value when the timer expires, then
   redraws the score digits. */
void update_wave_frequency_timer(void)
{
	uint8_t button_direction = 0, d0 = 0;
	uint8_t raw_input_buttons = 0, button_bit = 0, raw_p1_buttons = 0, repeat_countdown = 0, repeat_bit = 0;

	raw_input_buttons = test_pressed_inputs & 3u;
	button_direction = raw_input_buttons;
	if (raw_input_buttons != 0u)
	{
		button_bit = button_direction & 1u;
		d0 = button_bit;
		if (button_bit == 0u)
			d0 = 0xFFu;
		sound_test_code -= d0;
		sound_test_sent = 0u;
		sound_test_repeat = 0x1Eu;
		draw_wave_counter_digits();
		return;
	}
	raw_p1_buttons = p1_controls & 3u;
	d0 = raw_p1_buttons;
	if (raw_p1_buttons == 0u)
		return;
	repeat_countdown = sound_test_repeat;
	sound_test_repeat = repeat_countdown - 1u;
	if (repeat_countdown != 1u)
		return;
	repeat_bit = d0 & 1u;
	d0 = repeat_bit;
	if (repeat_bit == 0u)
		d0 = 0xFFu;
	sound_test_code -= d0;
	sound_test_sent = 0u;
	sound_test_repeat = 8u;
	draw_wave_counter_digits();
}

/* Writes three hex digits of a score value as ASCII characters into tile RAM at a fixed position. */
void draw_wave_counter_digits(void)
{
	uint8_t digit = 0, value = 0;
	uint16_t wave_number = 0;
	uint32_t destination = 0;

	destination = TILE_RAM + 0x5C6u;
	wave_number = sound_test_code;
	value = 0u;
	digit = (uint8_t)wave_number;
	destination = write_hex_digit_pair(value, digit, destination);
	digit = wave_number >> 4;
	destination = write_hex_digit_pair(value, digit, destination);
	digit = (uint8_t)(wave_number >> 8);
	write_hex_digit_pair(value, digit, destination);
}

/* Writes two hex digits to video RAM at the destination, converting a value and a digit index into ASCII
   characters. */
uint32_t write_hex_digit_pair(uint8_t value, uint8_t digit, uint32_t destination)
{
	digit &= 0xFu;
	io_write8(destination, value);
	destination++;
	if (digit >= 0xAu)
		digit += 7u;
	io_write8(destination, digit);
	destination -= 3u;
	return destination;
}

/* Writes the value 0x2000 into the wave buffer at the current pointer position, resetting the pointer. */
void reset_wave_buffer_pointer(void)
{
	uint16_t value = 0;

	value = 0x2000u;
	advance_wave_buffer(value);
}
