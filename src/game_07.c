/**
 *    Name:        game_07.c
 *    Description: the game's functions, part 07 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs one wave editor command by reading the command word and index, resetting the wave timer, toggling
   the wave effect or display, cycling waveform samples, or loading a sound CPU table. */
void run_wave_editor_command(void)
{
	uint8_t d1 = 0, d2 = 0, direction = 0;
	uint16_t d0 = 0;
	uint32_t a6 = 0, source_table = 0;
	uint8_t t1 = 0, t2 = 0;

	d0 = unk_1061A4;
	d1 = (uint8_t)d0;
	if (d0 == 0u)
	{
		reset_wave_timer();
		return;
	}
	t1 = d0 & 0xCu;
	d0 = t1;
	if (t1 != 0u)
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
	d2 = 3u;
	if (unk_1061A5 >= 5u)
		d2 = 0x10u;
	t2 = d1 & d2;
	direction = t2;
	if (t2 == 0u)
	{
		reset_wave_timer();
		return;
	}
	a6 = unk_106400_ADDRESS;
	source_table = data_019a52_ADDRESS;
	switch (unk_1061A5)
	{
	case 6:
		advance_frame_counter_fast();
		return;
	case 7:
		advance_frame_counter_slow();
		return;
	case 0:
		toggle_wave_effect(a6);
		return;
	case 1:
		toggle_waveform_display(a6);
		return;
	case 2:
		cycle_waveform_sample(direction, a6);
		return;
	case 3:
		step_wave_sample_index(direction, a6);
		return;
	case 4:
		update_wave_position(direction, a6);
		return;
	case 5:
		load_sound_cpu_table(source_table, a6);
		return;
	}
}

/* Decrements the wave index with wrapping and uses a flag to choose between loading a wave sample pair
   or a sample at the current index. */
void wave_step_down_complex(void)
{
	uint8_t d7 = 0;
	uint8_t t1 = 0;

	d7 = unk_1061A5;
	t1 = unk_1061A5;
	unk_1061A5 = t1 - 1u;
	if (t1 == 0u)
		unk_1061A5 = 7u;
	if (unk_1061A5 == 4u)
	{
		if (unk_106400(0) == 0u)
		{
			load_wave_sample_pair(d7);
			return;
		}
		load_wave_sample_at_index(d7);
		return;
	}
	if (unk_1061A5 != 3u)
	{
		if (unk_1061A5 != 2u)
		{
			if (unk_1061A5 != 1u)
			{
				load_wave_sample_pair(d7);
				return;
			}
			unk_1061A5 = 0u;
			load_wave_sample_pair(d7);
			return;
		}
		if (unk_106400(0) != 0u)
		{
			load_wave_sample_at_index(d7);
			return;
		}
		if (unk_106406 != 0u)
		{
			load_wave_sample_pair(d7);
			return;
		}
		unk_1061A5--;
		load_wave_sample_pair(d7);
		return;
	}
	if (unk_106400(0) != 0u)
	{
		load_wave_sample_at_index(d7);
		return;
	}
	if (unk_106406 == 0u)
	{
		load_wave_sample_pair(d7);
		return;
	}
	unk_1061A5--;
	load_wave_sample_pair(d7);
}

/* Resets the wave sample counter to zero and loads the wave sample pair for the given index. */
void load_wave_sample_at_index(uint8_t wave_index)
{
	unk_1061A5 = 0u;
	load_wave_sample_pair(wave_index);
}

/* Unused: Loads a wave sample at the given index if a flag is set, otherwise loads the wave sample pair. */
void unreached_018596(uint8_t wave_index)
{
	if (unk_106400(0) != 0u)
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

	table_index = unk_1061A5;
	unk_1061A5++;
	if (unk_1061A5 >= 8u)
		unk_1061A5 = 0u;
	if (unk_1061A5 == 1u)
	{
		if (unk_106400(0) != 0u)
		{
			unk_1061A5 = 5u;
			load_wave_sample_pair(table_index);
			return;
		}
		unk_1061A5++;
		load_wave_sample_pair(table_index);
		return;
	}
	if (unk_1061A5 != 2u)
	{
		if (unk_1061A5 != 3u)
		{
			if (unk_1061A5 != 4u)
			{
				load_wave_sample_pair(table_index);
				return;
			}
			if (unk_106400(0) != 0u)
			{
				unk_1061A5 = 5u;
				load_wave_sample_pair(table_index);
				return;
			}
			load_wave_sample_pair(table_index);
			return;
		}
		if (unk_106400(0) != 0u)
		{
			unk_1061A5 = 5u;
			load_wave_sample_pair(table_index);
			return;
		}
		if (unk_106406 == 0u)
		{
			load_wave_sample_pair(table_index);
			return;
		}
		unk_1061A5++;
		load_wave_sample_pair(table_index);
		return;
	}
	if (unk_106400(0) != 0u)
	{
		unk_1061A5 = 5u;
		load_wave_sample_pair(table_index);
		return;
	}
	if (unk_106406 != 0u)
	{
		load_wave_sample_pair(table_index);
		return;
	}
	unk_1061A5++;
	load_wave_sample_pair(table_index);
}

/* Resets the wave sound timer to zero. */
void reset_wave_timer(void)
{
}

/* Toggles a wave sound effect flag by inverting all its bits. */
void toggle_wave_effect(uint32_t unused)
{
	unk_106400(0) ^= 0xFFu;
}

/* Toggles the waveform display on or off, resetting the timer and loading the first sample when turned
   on. */
void toggle_waveform_display(uint32_t sample_index)
{
	unk_106406 ^= 0xFFu;
	unk_106401 = 0u;
	if (unk_106406 == 0u)
	{
		reset_wave_timer();
		return;
	}
	unk_106407 = unk_106408;
	load_wave_sample(sample_index);
}

/* Steps the waveform sample index up or down, wrapping around at the sample count. */
void cycle_waveform_sample(uint8_t direction, uint32_t sample_index)
{
	uint8_t t1 = 0;

	if ((direction & 1u) != 0u)
	{
		t1 = unk_106401;
		unk_106401 = t1 - 1u;
		if (t1 != 0u)
		{
			reset_wave_timer();
			return;
		}
		unk_106401 = 4u;
		return;
	}
	unk_106401++;
	if (unk_106401 < 5u)
	{
		reset_wave_timer();
		return;
	}
	unk_106401 = 0u;
}

/* Increments or decrements the wave sample index (wrapping at sixteen) and loads the next waveform
   sample from the table. */
void step_wave_sample_index(uint8_t direction, uint32_t table)
{
	uint8_t t1 = 0;

	if ((direction & 1u) != 0u)
	{
		t1 = unk_106407;
		unk_106407 = t1 - 1u;
		if (t1 != 0u)
		{
			load_wave_sample(table);
			return;
		}
		unk_106407 = 0xFu;
		load_wave_sample(table);
		return;
	}
	unk_106407++;
	if (unk_106407 < 0x10u)
	{
		load_wave_sample(table);
		return;
	}
	unk_106407 = 0u;
	load_wave_sample(table);
}

/* Loads the next waveform sample from a data table into the sound hardware using an index. */
void load_wave_sample(uint32_t unused)
{
	AT16(unk_106402, -1) = data_01879e[unk_106407];
}

/* Steps the wave position counter up or down with wrapping, copies it to the sample index when active,
   and writes the table entry into the wave buffer. */
void update_wave_position(uint8_t direction, uint32_t table)
{
	uint8_t t1 = 0, t2 = 0;

	if (unk_106406 != 0u)
	{
		if ((direction & 1u) != 0u)
		{
			t1 = unk_106408;
			unk_106408 = t1 - 1u;
			if (t1 == 0u)
				unk_106408 = 0xFu;
		}
		else
		{
			unk_106408++;
			if (unk_106408 >= 0x10u)
				unk_106408 = 0u;
		}
		unk_106407 = unk_106408;
		load_wave_sample(table);
	}
	else if ((direction & 1u) != 0u)
	{
		t2 = unk_106408;
		unk_106408 = t2 - 1u;
		if (t2 == 0u)
			unk_106408 = 0xFu;
	}
	else
	{
		unk_106408++;
		if (unk_106408 >= 0x10u)
			unk_106408 = 0u;
	}
	AT16(unk_106404, -1) = data_01879e[unk_106408];
}

/* Copies four 32-bit words from a source table into the sound CPU's table at the current bank offset. */
void load_sound_cpu_table(uint32_t source_table, uint32_t destination_table)
{
	AT32(unk_106400(0), -3) = mem_read32(source_table);
	AT32(unk_106404, -3) = mem_read32(source_table + 4u);
	AT32(unk_106408, -3) = mem_read32(source_table + 8u);
	unk_10640C = mem_read32(source_table + 0xCu);
}

/* Reads the low and high words from a waveform data table at the given index and advances the wave
   buffer with each. */
void load_wave_sample_pair(uint32_t table_index)
{
	uint32_t d7 = 0, table = 0;

	table = data_0193f4_ADDRESS;
	table_index = table_index & 0xFFu;
	table_index = read_table_word_low(table_index, table);
	advance_wave_buffer((uint16_t)table_index);
	d7 = unk_1061A5;
	d7 = read_table_word_high(d7, table);
	advance_wave_buffer((uint16_t)d7);
}

/* Reads a 16-bit word from a table at an index-scaled offset, with hardcoded overrides for indices three
   and four when the alternate bank is active. */
uint32_t read_table_word_low(uint32_t index, uint32_t table)
{
	if (unk_106406 != 0u)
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
	if (unk_106406 != 0u)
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
	uint32_t a0 = 0, a1 = 0;
	uint16_t t3 = 0;
	uint32_t t1 = 0, t2 = 0;

	a0 = unk_104380_ADDRESS;
	a1 = unk_106400_ADDRESS;
	count = 0x1Fu;
	for (;;)
	{
		t1 = mem_read32(a0);
		t2 = a1;
		a1 += 4u;
		a0 += 4u;
		if (mem_read32(t2) != t1)
			break;
		t3 = count - 1u;
		count = t3;
		if (t3 == 0xFFFFu)
		{
			unk_106202 = 0u;
			unk_104004 = 0u;
			unk_104005 = 0u;
			unk_104006 = 0u;
			unk_104007 = 0u;
			return;
		}
	}
	if (unk_106202 != 0u)
	{
		unk_106202 = 0u;
		unk_104004 = 0u;
		unk_104005 = 0u;
		unk_104006 = 0u;
		unk_104007 = 0u;
		return;
	}
	unk_106202 = 0xFFu;
	unk_104007++;
	if (unk_1061A5 != 6u)
	{
		unk_1061A5 = 0u;
		value = 0x1948u;
		advance_wave_buffer(value);
		value = 0x1943u;
		advance_wave_buffer(value);
		wave_index = unk_1061A5;
		advance_wave_from_secondary_table(wave_index);
		return;
	}
	unk_1061A5 = 0u;
	value = 0x195Au;
	advance_wave_buffer(value);
	value = 0x1943u;
	advance_wave_buffer(value);
	wave_index = unk_1061A5;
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
	uint8_t d0 = 0, d1 = 0;
	uint16_t d0_2 = 0, value = 0;
	uint16_t t1 = 0;

	d0 = unk_1061A4;
	d1 = (uint8_t)d0;
	if (d0 == 0u)
	{
		reset_wave_timer();
		return;
	}
	t1 = d0 & 3u;
	d0_2 = t1;
	if (t1 != 0u)
	{
		switch ((uint16_t)((uint32_t)d0_2 << 2))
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
	if ((d1 & 0x10u) == 0u)
	{
		reset_wave_timer();
		return;
	}
	if (unk_1061A5 == 0u)
	{
		unk_104007++;
		value = 0x19C3u;
		advance_wave_buffer(value);
		return;
	}
	unk_104007 += 6u;
	value = 0x19C3u;
	advance_wave_buffer(value);
	value = 0x1976u;
	advance_wave_buffer(value);
	unk_104006 = 0x78u;
}

/* Decrements the wave index and advances the wave buffer from the secondary table, wrapping the index to
   one when it reaches zero. */
void step_wave_index_down(void)
{
	uint8_t wave_index = 0;
	uint8_t t1 = 0;

	wave_index = unk_1061A5;
	t1 = unk_1061A5;
	unk_1061A5 = t1 - 1u;
	if (t1 != 0u)
	{
		advance_wave_from_secondary_table(wave_index);
		return;
	}
	unk_1061A5 = 1u;
	advance_wave_from_secondary_table(wave_index);
}

/* Increments the wave index and advances the wave buffer from the secondary table, wrapping the index to
   zero when it reaches two. */
void step_wave_index_up(void)
{
	uint8_t wave_index = 0;

	wave_index = unk_1061A5;
	unk_1061A5++;
	if (unk_1061A5 < 2u)
	{
		advance_wave_from_secondary_table(wave_index);
		return;
	}
	unk_1061A5 = 0u;
	advance_wave_from_secondary_table(wave_index);
}

/* Resets the wave state, writes a reset value into the wave buffer, and copies thirty-two longwords from
   the wave table to the active wave bank. */
void copy_wave_table_and_reset(void)
{
	uint16_t count = 0, value = 0;
	uint32_t a0 = 0, a1 = 0;
	uint16_t t2 = 0;
	uint32_t t1 = 0;

	unk_104007++;
	value = 0x1963u;
	advance_wave_buffer(value);
	unk_106201 = 3u;
	a0 = unk_106400_ADDRESS;
	a1 = unk_104380_ADDRESS;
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

/* Resets the wave state, sets the wave stop flag, and writes a stop value into the wave buffer. */
void set_wave_stop_flag(void)
{
	uint16_t value = 0;

	unk_104007++;
	unk_104136 = 1u;
	value = 0x1D00u;
	advance_wave_buffer(value);
}

/* Sets the wave stop flag and writes a stop value into the wave buffer, but only if the wave is not
   already stopped. */
void trigger_wave_stop(void)
{
	uint16_t value = 0;

	if (unk_104136 != 0u)
		return;
	unk_106200 = 0u;
	unk_104007++;
	unk_104136 = 1u;
	value = 0x1E00u;
	advance_wave_buffer(value);
}

/* Steps the wave buffer position forward by two, or resets it to the buffer start when a countdown
   finishes. */
void advance_wave_position(void)
{
	uint16_t value = 0;
	uint8_t t1 = 0;

	if (unk_104136 != 0u)
		return;
	if (unk_106200 != 0u)
	{
		t1 = unk_106201;
		unk_106201 = t1 - 1u;
		if (t1 == 1u)
		{
			value = 0x1F00u;
			advance_wave_buffer(value);
			return;
		}
		unk_104007 -= 2u;
		return;
	}
	unk_104007++;
}

/* Increments the score counter and sets the score-active flag. */
void set_score_flag(void)
{
	unk_104007++;
	unk_104006 = 1u;
}

/* Counts down a wave timer and, when it reaches zero, disables the scroll layer and clears the wave
   counters. */
void reset_wave_sequence(void)
{
	uint8_t enable_flag = 0;
	uint8_t t1 = 0;

	t1 = unk_104006;
	unk_104006 = t1 - 1u;
	if (t1 == 1u)
	{
		enable_flag = unk_10439E;
		set_scroll_layer_enable(enable_flag);
		unk_106202 = 0u;
		unk_104004 = 0u;
		unk_104005 = 0u;
		unk_104006 = 0u;
		unk_104007 = 0u;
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

	if (unk_104136 != 0u)
	{
		skip_wave_command();
		return;
	}
	jump_target = code_table_018a58[unk_104007];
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

	unk_104007++;
	record = palette_record_00e174_ADDRESS;
	copy_palette_from_record(record, &ignored, &ignored_2, &ignored_3);
	unk_104136 = 1u;
	value = 0x1C00u;
	advance_wave_buffer(value);
}

/* Clears the score counter and active flags when the score-display mode bit is set. */
void clear_score_flags(void)
{
	if ((unk_1061A4 & 0x10u) != 0u)
	{
		unk_104004 = 0u;
		unk_104005 = 0u;
		unk_104006 = 0u;
		unk_104007 = 0u;
	}
}

/* Dispatches the command at the current wave script index through the second command table, running the
   matching wave, font, or display routine. */
void dispatch_wave_command_table_two(void)
{
	uint32_t jump_target = 0;

	if (unk_104136 != 0u)
	{
		skip_wave_command();
		return;
	}
	jump_target = code_table_018aa6[unk_104007];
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

	unk_104007++;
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

	if (unk_104136 != 0u)
	{
		skip_wave_command();
		return;
	}
	jump_target = code_table_018ae2[unk_104007];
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

	unk_104007++;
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
	uint8_t d0 = 0, d7 = 0, pattern_index = 0;
	uint32_t byte_value = 0, destination = 0, io_address = 0, io_base_address = 0;

	if (unk_104136 != 0u)
		return;
	if ((uint8_t)((unk_104058 & 0x10u) | ((unk_104059 & 0x10u) << 1)) == 0x30u)
	{
		unk_104004 = 0u;
		unk_104005 = 0u;
		unk_104006 = 0u;
		unk_104007 = 0u;
		return;
	}
	io_base_address = TILE_RAM + 0x52Au;
	destination = TILE_RAM + 0x31Eu;
	d0 = unk_104058;
	d7 = unk_104054 >> 4;
	pattern_index = (uint8_t)d0;
	write_wave_bits_to_io(d0, d7, io_base_address);
	copy_tile_pattern_to_vram(pattern_index, destination);
	io_base_address = TILE_RAM + 0x53Cu;
	destination = TILE_RAM + 0x330u;
	d0 = unk_104059;
	d7 = d7 >> 1;
	pattern_index = (uint8_t)d0;
	write_wave_bits_to_io(d0, d7, io_base_address);
	copy_tile_pattern_to_vram(pattern_index, destination);
	io_base_address = TILE_RAM + 0x54Eu;
	destination = TILE_RAM + 0x342u;
	d0 = unk_10405A;
	d7 = d7 >> 1;
	pattern_index = (uint8_t)d0;
	write_wave_bits_to_io(d0, d7, io_base_address);
	copy_tile_pattern_to_vram(pattern_index, destination);
	io_base_address = TILE_RAM + 0x560u;
	destination = TILE_RAM + 0x354u;
	d0 = unk_10405B;
	d7 = d7 >> 1;
	pattern_index = (uint8_t)d0;
	write_wave_bits_to_io(d0, d7, io_base_address);
	copy_tile_pattern_to_vram(pattern_index, destination);
	byte_value = unk_104054;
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
	uint8_t d2 = 0;

	carry = byte_value & 1u;
	extend = carry;
	byte_value = (uint8_t)byte_value >> 1;
	d2 = m68k_shift(M68K_ROXL, 0u, 1u, extend, 8);
	io_write8(io_address, (uint32_t)d2 << 5);
	io_write8(io_address + 1u, d2);
	io_address += 0x80u;
	*p_byte_value = (*p_byte_value & 0xFFFFFF00u) | byte_value;
	*p_io_address = io_address;
}

/* Copies a 16-byte tile pattern from a lookup table to video RAM at the given destination, with gaps
   between groups. */
void copy_tile_pattern_to_vram(uint8_t pattern_index, uint32_t destination)
{
	uint32_t a3 = 0;

	a3 = data_018c50[pattern_index & 0xFu];
	io_write8(destination, mem_read8(a3));
	a3++;
	destination++;
	io_write8(destination, mem_read8(a3));
	a3++;
	destination++;
	io_write8(destination, mem_read8(a3));
	a3++;
	destination++;
	io_write8(destination, mem_read8(a3));
	a3++;
	destination++;
	io_write8(destination, mem_read8(a3));
	a3++;
	destination++;
	io_write8(destination, mem_read8(a3));
	a3++;
	destination += 0x7Bu;
	for (uint32_t repeat = 0; repeat < 15u; repeat++)
	{
		io_write8(destination, mem_read8(a3));
		a3++;
		destination++;
	}
	io_write8(destination, mem_read8(a3));
	a3++;
	destination += 0x71u;
	io_write8(destination, mem_read8(a3));
	a3++;
	destination++;
	io_write8(destination, mem_read8(a3));
	a3++;
	destination++;
	io_write8(destination, mem_read8(a3));
	a3++;
	destination++;
	io_write8(destination, mem_read8(a3));
	a3++;
	destination++;
	io_write8(destination, mem_read8(a3));
	io_write8(destination + 1u, mem_read8(a3 + 1u));
}

/* Dispatches the current wave editor command from the alternate command table, or returns early when the
   editor is busy. */
void dispatch_wave_editor_command_alt(void)
{
	uint32_t jump_target = 0;

	if (unk_104136 != 0u)
	{
		skip_wave_command();
		return;
	}
	jump_target = code_table_018e5a[unk_104007];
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

	unk_104007++;
	record = palette_record_00e19a_ADDRESS;
	copy_palette_from_record(record, &ignored, &ignored_2, &ignored_3);
	value = 0x1979u;
	advance_wave_buffer(value);
	unk_1061A7 = 0u;
	unk_1061A6 = 0u;
	unk_1061A8 = 0u;
	unk_1061A9 = 0u;
	base_value = unk_1061A6;
	queue_wave_frequency_pair(base_value);
	draw_wave_counter_digits();
}

/* Resets the wave counters when the wave is stopped, otherwise cycles the frequency and sends start,
   stop, or frequency commands to the sound CPU based on the wave state. */
void update_wave_state(void)
{
	if ((unk_1061A4 & 0x10u) != 0u)
	{
		unk_104004 = 0u;
		unk_104005 = 0u;
		unk_104006 = 0u;
		unk_104007 = 0u;
		return;
	}
	cycle_wave_frequency();
	switch ((uint16_t)((unk_1061A6 & 3u) << 2))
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
	uint8_t base_value = 0, d0 = 0;
	uint8_t t1 = 0, t2 = 0;

	base_value = unk_1061A6;
	t1 = unk_1061A4 & 0xCu;
	d0 = t1;
	if (t1 == 0u)
		return;
	if ((d0 & 4u) != 0u)
	{
		t2 = unk_1061A6;
		unk_1061A6 = t2 - 1u;
		if (t2 == 0u)
			unk_1061A6 = 2u;
	}
	else
	{
		unk_1061A6++;
		if (unk_1061A6 >= 3u)
			unk_1061A6 = 0u;
	}
	unk_1061A7 = 0u;
	unk_1061A9 = 0u;
	queue_wave_frequency_pair(base_value);
}

/* Builds two frequency words from a base value and queues them into the wave sound buffer. */
void queue_wave_frequency_pair(uint16_t base_value)
{
	base_value = (uint16_t)base_value;
	base_value = (uint16_t)(((uint8_t)((uint32_t)base_value << 1) + 0x7Au) | 0x1900u);
	advance_wave_buffer(base_value);
	base_value = (uint16_t)((base_value & ~0xFFu) | unk_1061A6);
	base_value = (uint16_t)((((base_value & ~0xFFu) | (uint8_t)((uint32_t)base_value << 1)) + 0x7Bu) | 0x1900u);
	advance_wave_buffer(base_value);
}

/* Sends the wave start sound command byte to the sound CPU if the wave has not already been started. */
void send_wave_start_command(void)
{
	uint8_t sound_byte = 0;

	if (unk_1061A7 == 0u)
	{
		sound_byte = 0x97u;
		send_sound_command_byte(sound_byte);
		unk_1061A7 = 1u;
	}
}

/* Sends the wave stop sound command byte to the sound CPU if the wave has not already been stopped. */
void send_wave_stop_command(void)
{
	uint8_t sound_byte = 0;

	if (unk_1061A7 == 0u)
	{
		sound_byte = 0xF9u;
		send_sound_command_byte(sound_byte);
		unk_1061A7 = 1u;
	}
}

/* Updates the wave frequency timer and, when the wave sound is not yet pending, sends a sound command
   byte with the wave parameter to the sound CPU. */
void send_wave_sound_command(void)
{
	uint8_t sound_byte = 0;

	update_wave_frequency_timer();
	if (unk_1061A7 != 0u)
		return;
	unk_1061A7 = 1u;
	sound_byte = 0xF9u;
	send_sound_command_byte(sound_byte);
	sound_byte = unk_1061A8;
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
	uint8_t d0 = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	t1 = unk_1061A4 & 3u;
	d0 = t1;
	if (t1 != 0u)
	{
		t2 = d0 & 1u;
		d0 = t2;
		if (t2 == 0u)
			d0 = 0xFFu;
		unk_1061A8 -= d0;
		unk_1061A7 = 0u;
		unk_1061A9 = 0x1Eu;
		draw_wave_counter_digits();
		return;
	}
	t3 = unk_104058 & 3u;
	d0 = t3;
	if (t3 == 0u)
		return;
	t4 = unk_1061A9;
	unk_1061A9 = t4 - 1u;
	if (t4 != 1u)
		return;
	t5 = d0 & 1u;
	d0 = t5;
	if (t5 == 0u)
		d0 = 0xFFu;
	unk_1061A8 -= d0;
	unk_1061A7 = 0u;
	unk_1061A9 = 8u;
	draw_wave_counter_digits();
}

/* Writes three hex digits of a score value as ASCII characters into tile RAM at a fixed position. */
void draw_wave_counter_digits(void)
{
	uint8_t digit = 0, value = 0;
	uint16_t d7 = 0;
	uint32_t destination = 0;

	destination = TILE_RAM + 0x5C6u;
	d7 = unk_1061A8;
	value = 0u;
	digit = (uint8_t)d7;
	destination = write_hex_digit_pair(value, digit, destination);
	digit = d7 >> 4;
	destination = write_hex_digit_pair(value, digit, destination);
	digit = (uint8_t)(d7 >> 8);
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

/* Reads all dip switch settings in a loop of 128 entries, storing each switch value into a buffer and
   returning the count and table address. */
void read_dip_switch_settings(uint32_t *p_switch_values, uint32_t *p_table_address)
{
	uint16_t count = 0, d7 = 0;
	uint32_t a0 = 0, ignored = 0, switch_value = 0;
	uint16_t t1 = 0;

	a0 = unk_104380_ADDRESS;
	d7 = 0u;
	count = 0x7Fu;
	*p_table_address = 0x1944Au;
	do
	{
		read_dip_switches(d7, &ignored, &switch_value, p_switch_values);
		r67 = switch_value & 0xFF00u;
		mem_write8(a0, switch_value);
		d7 += 0x200u;
		t1 = count - 1u;
		count = t1;
		a0++;
	} while (t1 != 0xFFFFu);
}

/* Reads the dip switch banks for a test mode, sums them, compares against the stored values, and
   dispatches to the matching test page handler. */
void read_dip_switches_for_test(uint16_t test_mode, uint32_t test_page_address, uint32_t *p_dip_count, uint32_t *p_extra_switches, uint32_t *p_test_table_address)
{
	bool L_0195D4 = false;
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint16_t d3 = 0, d5 = 0, d7 = 0, score_high = 0, score_low = 0, score_mid = 0, wave_value = 0;
	uint32_t a1 = 0, count = 0, d1 = 0, d7_2 = 0, ignored = 0, ignored_2 = 0, switch_value = 0;
	uint8_t t1 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0;
	uint16_t t2 = 0;

	a1 = (int16_t)test_mode;
	d7 = 0u;
	count = 0x7Fu;
	d5 = 0u;
	do
	{
		read_dip_switches(d7, &ignored, &switch_value, &ignored_2);
		t1 = io_read8(IO_1C0401);
		d5 += switch_value;
		d7 += 0x200u;
		t2 = count - 1u;
		count = t2;
	} while (t2 != 0xFFFFu);
	wave_value = 0xFC00u;
	read_dip_switches(wave_value, &ignored, &switch_value, &ignored_2);
	t3 = io_read8(IO_1C0401);
	d3 = (uint8_t)switch_value;
	wave_value = 0xFE00u;
	*p_test_table_address = 0x195C0u;
	read_dip_switches(wave_value, p_dip_count, &d1, p_extra_switches);
	t4 = io_read8(IO_1C0401);
	d3 = (uint16_t)((uint32_t)d3 << 8);
	d1 = (d1 & 0xFFu) | d3;
	r67 = d1;
	L_0195D4 = d5 != d1;
	if (!L_0195D4)
	{
		wave_value = 0xF000u;
		read_dip_switches(wave_value, p_dip_count, &switch_value, p_extra_switches);
		r67 = switch_value;
		t5 = io_read8(IO_1C0401);
		*p_test_table_address = test_values_001dc6_ADDRESS;
		d3 |= test_values_001dc6;
		L_0195D4 = (uint8_t)d3 != (uint8_t)r67;
		if (!L_0195D4)
		{
			wave_value = 0xF200u;
			read_dip_switches(wave_value, p_dip_count, &switch_value, p_extra_switches);
			r67 = switch_value;
			t6 = io_read8(IO_1C0401);
			*p_test_table_address = rom_001DC7_ADDRESS;
			d3 = (uint16_t)((d3 & ~0xFFu) | rom_001DC7);
			L_0195D4 = (uint8_t)d3 != (uint8_t)r67;
			if (!L_0195D4)
			{
				wave_value = 0xF400u;
				read_dip_switches(wave_value, p_dip_count, &switch_value, p_extra_switches);
				r67 = switch_value;
				t7 = io_read8(IO_1C0401);
				*p_test_table_address = rom_001DC8_ADDRESS;
				d3 = (uint16_t)((d3 & ~0xFFu) | rom_001DC8);
				L_0195D4 = (uint8_t)d3 != (uint8_t)r67;
				if (!L_0195D4)
				{
					wave_value = 0xF600u;
					read_dip_switches(wave_value, p_dip_count, &switch_value, p_extra_switches);
					r67 = switch_value;
					t8 = io_read8(IO_1C0401);
					*p_test_table_address = rom_001DC9_ADDRESS;
					d3 = (uint16_t)((d3 & ~0xFFu) | rom_001DC9);
					L_0195D4 = (uint8_t)d3 != (uint8_t)r67;
					if (!L_0195D4)
					{
						wave_value = 0xF800u;
						read_dip_switches(wave_value, p_dip_count, &switch_value, p_extra_switches);
						r67 = switch_value;
						t9 = io_read8(IO_1C0401);
						*p_test_table_address = rom_001DCA_ADDRESS;
						d3 = (uint16_t)((d3 & ~0xFFu) | rom_001DCA);
						L_0195D4 = (uint8_t)d3 != (uint8_t)r67;
						if (!L_0195D4)
						{
							wave_value = 0xFA00u;
							read_dip_switches(wave_value, p_dip_count, &switch_value, p_extra_switches);
							r67 = switch_value;
							t10 = io_read8(IO_1C0401);
							*p_test_table_address = rom_001DCB_ADDRESS;
							d3 = (uint16_t)((d3 & ~0xFFu) | rom_001DCB);
							L_0195D4 = (uint8_t)d3 != (uint8_t)r67;
							if (!L_0195D4)
							{
								d7_2 = a1;
								r47 = d7_2;
								carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
								switch (test_page_address)
								{
								case enable_sprite_display_ADDRESS:
									enable_sprite_display((uint8_t)d7_2, p_dip_count, p_extra_switches, p_test_table_address);
									return;
								case check_eeprom_and_display_ADDRESS:
									r74 = d3;
									r84 = count;
									check_eeprom_and_display(carry, p_dip_count, p_extra_switches, p_test_table_address);
									return;
								case eeprom_init_check_screen_ADDRESS:
									r49 = a1;
									r74 = d3;
									eeprom_init_check_screen(p_dip_count, p_extra_switches, p_test_table_address);
									return;
								case setup_score_display_ADDRESS:
									score_low = (uint16_t)(r70 & 0xFFFFu);
									d7_2 = (d7_2 & 0xFFFFu) | (r47 & ~0xFFFFu);
									score_mid = (uint16_t)(r50 & 0xFFFFu);
									score_high = (uint16_t)(r52 & 0xFFFFu);
									setup_score_display(score_low, d7_2, score_mid, score_high, carry, p_dip_count, p_extra_switches, p_test_table_address);
									return;
								case set_scroll_priority_ADDRESS:
									break;
								}
							}
						}
					}
				}
			}
		}
	}
	if (L_0195D4)
	{
		carry = 0u;
		d7_2 = a1;
		r47 = d7_2;
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		switch (test_page_address)
		{
		case enable_sprite_display_ADDRESS:
			enable_sprite_display((uint8_t)d7_2, p_dip_count, p_extra_switches, p_test_table_address);
			return;
		case check_eeprom_and_display_ADDRESS:
			r74 = d3;
			r84 = count;
			check_eeprom_and_display(carry, p_dip_count, p_extra_switches, p_test_table_address);
			return;
		case eeprom_init_check_screen_ADDRESS:
			r49 = a1;
			r74 = d3;
			eeprom_init_check_screen(p_dip_count, p_extra_switches, p_test_table_address);
			return;
		case setup_score_display_ADDRESS:
			score_low = (uint16_t)(r70 & 0xFFFFu);
			d7_2 = (d7_2 & 0xFFFFu) | (r47 & ~0xFFFFu);
			score_mid = (uint16_t)(r50 & 0xFFFFu);
			score_high = (uint16_t)(r52 & 0xFFFFu);
			setup_score_display(score_low, d7_2, score_mid, score_high, carry, p_dip_count, p_extra_switches, p_test_table_address);
			return;
		case set_scroll_priority_ADDRESS:
			break;
		}
	}
	r49 = a1;
	r74 = d3;
	r79 = d5;
	r82 = count;
	r84 = count;
	set_scroll_priority((uint8_t)d7_2, carry);
}

/* Waits for a number of frames by polling the VBlank status bit and writing to the sound command port
   each iteration. */
void delay_frames(void)
{
	uint32_t carry = 0;
	uint8_t d4 = 0;
	uint16_t t1 = 0;

	do
	{
		d4 = 2u;
		carry = (uint16_t)r67 >> 15;
		r67 = (uint16_t)(r67 << 1);
		if (carry)
			d4 |= 1u;
		d4 |= 0x10u;
		io_write8(IO_1C0201, d4);
		io_write8(IO_1C0201, d4 | 4u | 0x10u);
		t1 = ((r64 & 0xFFu) | (r65 & 0xFF00u)) - 1u;
		r64 = t1;
		r65 = r64;
	} while (t1 != 0xFFFFu);
}

/* Sends clock pulses to the parallel I/O chip to read the dip switch settings, returning the switch
   value and count. */
void read_dip_switches(uint16_t wave_value, uint32_t *p_count, uint32_t *p_switch_value, uint32_t *p_next_stage)
{
	uint32_t carry = 0;
	uint32_t count = 0, switch_value = 0;
	uint16_t t1 = 0;

	r64 = 5u;
	r65 = 5u;
	r67 = 0x6000u;
	delay_frames();
	r64 = 6u;
	r65 = 6u;
	r67 = wave_value;
	delay_frames();
	count = 7u;
	switch_value = 0u;
	do
	{
		io_write8(IO_1C0201, 0x12u);
		carry = delay_loop();
		switch_value = (uint16_t)(switch_value << 1);
		io_write8(IO_1C0201, 0x16u);
		carry = delay_loop();
		if ((io_read8(IO_1C0103) & 1u) != 0u)
		{
			switch_value = (switch_value & ~0xFFu) | (uint8_t)(switch_value + 1u);
		}
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	io_write8(IO_1C0201, 0x12u);
	carry = delay_loop();
	io_write8(IO_1C0201, 0x14u);
	carry = delay_loop();
	io_write8(IO_1C0201, 0x10u);
	*p_next_stage = 0x1974Eu;
	carry = delay_loop();
	r64 = count;
	r65 = count;
	*p_count = count;
	*p_switch_value = switch_value;
}

/* Counts down from 5 in a tight loop without touching hardware, acting as a short CPU delay. */
uint32_t delay_loop(void)
{
	uint32_t carry = 0;
	uint16_t count = 0;
	uint16_t t1 = 0;

	carry = 0u;
	count = 5u;
	do
	{
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	r76 = count;
	return carry;
}

/* Unused: Sends a wave sound command to the sound CPU with a fixed data value, using send_sound_command. */
void unreached_019758(uint16_t command_byte)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;

	io_write8(IO_1C0201, 0x10u);
	carry = delay_loop();
	command_byte = (uint16_t)((command_byte & ~0xFFu) | 0xCu);
	r64 = command_byte;
	r65 = command_byte;
	r67 = 0x4800u;
	delay_frames();
	send_sound_command(&ignored, &carry);
}

/* Sends a sound stop command to the sound CPU by setting the command and data registers and calling
   send_sound_command. */
void send_sound_stop_command(void)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;

	io_write8(IO_1C0201, 0x10u);
	carry = delay_loop();
	r64 = 0xCu;
	r65 = 0xCu;
	r67 = 0x4C00u;
	delay_frames();
	send_sound_command(&ignored, &carry);
}

/* Writes a sequence of command bytes to the sound command port to send a command to the sound CPU. */
void send_sound_command(uint32_t *p_next_stage, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	io_write8(IO_1C0201, 0x12u);
	carry = delay_loop();
	io_write8(IO_1C0201, 0x10u);
	carry = delay_loop();
	io_write8(IO_1C0201, 0x14u);
	carry = delay_loop();
	*p_next_stage = 0x197DCu;
	io_write8(IO_1C0201, 0x10u);
	carry = delay_loop();
	*p_carry = carry;
}

/* Sets the sound command and data registers for a wave sound and sends the command via
   send_sound_command. */
void send_sound_wave_data(uint32_t *p_command_byte, uint32_t *p_data_pointer, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	*p_command_byte = 0xCu;
	r64 = 0xCu;
	r65 = 0xCu;
	r67 = 0x4000u;
	delay_frames();
	send_sound_command(p_data_pointer, &carry);
	*p_carry = carry;
}

/* Delays for a number of frames then shifts out a byte bit by bit to the sound command port, one bit per
   pair of command writes. */
void send_sound_data_bits(uint16_t wave_value)
{
	uint32_t carry = 0;
	uint8_t d3 = 0;
	uint16_t count = 0;
	uint16_t t1 = 0;

	r64 = 5u;
	r65 = 5u;
	r67 = 0x7000u;
	delay_frames();
	r64 = 6u;
	r65 = 6u;
	r67 = (uint16_t)wave_value;
	delay_frames();
	count = 7u;
	do
	{
		d3 = 2u;
		carry = (uint8_t)r82 >> 7;
		r82 = (uint8_t)(r82 << 1);
		if (carry)
			d3 |= 1u;
		d3 |= 0x10u;
		io_write8(IO_1C0201, d3);
		carry = delay_loop();
		io_write8(IO_1C0201, d3 | 4u | 0x10u);
		carry = delay_loop();
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	io_write8(IO_1C0201, 0x12u);
	carry = delay_loop();
	io_write8(IO_1C0201, 0x10u);
	carry = delay_loop();
	io_write8(IO_1C0201, 0x14u);
	carry = delay_loop();
	io_write8(IO_1C0201, 0x10u);
	carry = delay_loop();
	wait_for_vblank();
}

/* Spins in a loop until the VBlank interrupt flag is set in the status register. */
void wait_for_vblank(void)
{
	do
	{
	} while ((io_read8(IO_1C0103) & 2u) == 0u);
}

/* Spins in a loop until the VBlank interrupt flag is set in the status register. */
void wait_for_vblank_status(void)
{
	do
	{
	} while ((io_read8(IO_1C0103) & 2u) == 0u);
}

/* Sends four wave parameters to the sound CPU one at a time using send_sound_data_bits, reading the
   status register after each. */
uint32_t send_sound_wave_parameters(uint8_t parameter_one, uint32_t base_value, uint8_t parameter_two, uint8_t parameter_three, uint8_t parameter_four)
{
	uint8_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	base_value = (base_value & ~0xFFFFu) | 0xFC00u;
	r82 = parameter_one;
	send_sound_data_bits((uint16_t)base_value);
	t1 = io_read8(IO_1C0401);
	base_value = (base_value & ~0xFFFFu) | 0xFE00u;
	r82 = (uint16_t)parameter_two;
	send_sound_data_bits((uint16_t)base_value);
	t2 = io_read8(IO_1C0401);
	base_value = (base_value & ~0xFFFFu) | 0xEC00u;
	r82 = parameter_three;
	send_sound_data_bits((uint16_t)base_value);
	t3 = io_read8(IO_1C0401);
	base_value = (base_value & ~0xFFFFu) | 0xEE00u;
	r82 = parameter_four;
	send_sound_data_bits((uint16_t)base_value);
	t4 = io_read8(IO_1C0401);
	return base_value;
}

/* Sums 127 bytes of a data block, stores the two's complement as a 16-bit checksum, and advances the
   pointer past the block. */
void compute_block_checksum(uint32_t *p_checksum, uint32_t *p_data_pointer)
{
	uint32_t data_pointer = *p_data_pointer;
	uint16_t checksum = 0, count = 0, d0 = 0, d1 = 0;
	uint16_t t1 = 0;

	d0 = 0u;
	d1 = 0u;
	count = 0x7Fu;
	do
	{
		d0 = mem_read8(data_pointer);
		d1 += d0;
		t1 = count - 1u;
		count = t1;
		data_pointer++;
	} while (t1 != 0xFFFFu);
	d0 = (uint16_t)(0xFFFFu - d1);
	checksum = d1 >> 8;
	data_pointer = (int16_t)d1;
	r51 = (int16_t)d0;
	r50 = d0 >> 8;
	r70 = count;
	*p_checksum = (*p_checksum & 0xFFFF0000u) | checksum;
	*p_data_pointer = data_pointer;
}

/* Sums 119 bytes of a data table and 5 test-mode values, stores the 16-bit checksum in the low half of
   the argument, and returns the updated value. */
uint32_t checksum_test_values(uint32_t checksum)
{
	uint16_t count = 0, d0 = 0, d1 = 0;
	uint32_t a1 = 0;
	uint16_t t1 = 0, t2 = 0;

	a1 = data_019a52_ADDRESS;
	d0 = 0u;
	d1 = 0u;
	count = 0x77u;
	do
	{
		d0 = DATA8(a1);
		d1 += d0;
		t1 = count - 1u;
		count = t1;
		a1++;
	} while (t1 != 0xFFFFu);
	a1 = test_values_001dc6_ADDRESS;
	count = 5u;
	do
	{
		d0 = DATA8(a1);
		d1 += d0;
		t2 = count - 1u;
		count = t2;
		a1++;
	} while (t2 != 0xFFFFu);
	d0 = data_019ad0;
	d1 += d0;
	d0 = rom_019AD1;
	d1 += d0;
	d0 = (uint16_t)(0xFFFFu - d1);
	checksum = (checksum & ~0xFFFFu) | d1;
	checksum = (checksum & ~0xFFFFu) | ((uint16_t)checksum >> 8);
	r49 = (int16_t)d1;
	r51 = (int16_t)d0;
	r50 = d0 >> 8;
	r70 = count;
	return checksum;
}

/* Sends a block of wave data bytes from a table to the sound CPU, then a short trailer, using
   send_sound_data_bits. */
void send_sound_wave_table(uint32_t data_table)
{
	uint16_t count = 0, d7 = 0;
	uint8_t t1 = 0, t3 = 0;
	uint16_t t2 = 0, t4 = 0;

	d7 = 0u;
	count = 0x75u;
	do
	{
		r82 = mem_read8(data_table);
		data_table++;
		send_sound_data_bits(d7);
		t1 = io_read8(IO_1C0401);
		d7 += 0x200u;
		t2 = count - 1u;
		count = t2;
	} while (t2 != 0xFFFFu);
	d7 += 0x400u;
	data_table += 2u;
	count = 5u;
	do
	{
		r82 = mem_read8(data_table);
		data_table++;
		send_sound_data_bits(d7);
		t3 = io_read8(IO_1C0401);
		d7 += 0x200u;
		t4 = count - 1u;
		count = t4;
	} while (t4 != 0xFFFFu);
	r49 = data_table;
	r79 = count;
}

/* Sends the default wave data from a built-in table and a short trailer to the sound CPU using
   send_sound_data_bits. */
void send_sound_wave_default(void)
{
	uint16_t count = 0, d7 = 0;
	uint32_t a1 = 0;
	uint8_t t1 = 0, t3 = 0;
	uint16_t t2 = 0, t4 = 0;

	a1 = data_019a52_ADDRESS;
	d7 = 0u;
	count = 0x75u;
	do
	{
		r82 = DATA8(a1);
		a1++;
		send_sound_data_bits(d7);
		t1 = io_read8(IO_1C0401);
		d7 += 0x200u;
		t2 = count - 1u;
		count = t2;
	} while (t2 != 0xFFFFu);
	d7 += 0x400u;
	a1 = test_values_001dc6_ADDRESS;
	count = 5u;
	do
	{
		r82 = DATA8(a1);
		a1++;
		send_sound_data_bits(d7);
		t3 = io_read8(IO_1C0401);
		d7 += 0x200u;
		t4 = count - 1u;
		count = t4;
	} while (t4 != 0xFFFFu);
	r79 = count;
}

/* Unused: Copies tile data from a table into video RAM at a destination address, writing each byte
   followed by a spacing byte derived from the data or a fixed value. */
void unreached_0199fe(uint16_t tile_index, uint32_t dest_address)
{
	uint8_t d6 = 0, d7 = 0;
	uint32_t a0 = 0, a4 = 0;

	tile_index = (uint16_t)((uint32_t)tile_index << 2);
	if ((tile_index & 0x200u) != 0u)
	{
		a4 = TABLE32(data_019ad2, tile_index & 0x1FFu);
		for (;;)
		{
			a0 = mem_read32(a4);
			a4 += 4u;
			d6 = mem_read8(a4);
			a4++;
			for (;;)
			{
				d7 = mem_read8(a4);
				a4++;
				if (d7 == 0x7Eu)
				{
					invalid_jump(dest_address);
					return;
				}
				if (d7 == 0x7Fu)
					break;
				mem_write8(a0, d6);
				a0++;
				mem_write8(a0, 0x10u);
				a0++;
			}
		}
	}
	a4 = TABLE32(data_019ad2, (uint32_t)(int16_t)tile_index);
	for (;;)
	{
		a0 = mem_read32(a4);
		a4 += 4u;
		d6 = mem_read8(a4);
		a4++;
		for (;;)
		{
			d7 = mem_read8(a4);
			a4++;
			if (d7 == 0x7Eu)
			{
				invalid_jump(dest_address);
				return;
			}
			if (d7 == 0x7Fu)
				break;
			mem_write8(a0, d6);
			a0++;
			mem_write8(a0, d7 - 0x30u);
			a0++;
		}
	}
}

/* Unused: Traps execution by jumping to an invalid address. */
void unreached_019a50(uint32_t dest_address)
{
	invalid_jump(dest_address);
}

/* Runs the rider direction handler by calling the generic handler with the rider's direction box and
   code table. */
void run_rider_direction_handler(uint32_t object, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_code_table)
{
	uint32_t tile_number = *p_tile_number;
	uint32_t position_data = 0;

	position_data = box_01bdd0_ADDRESS;
	*p_code_table = code_table_01bdd8_ADDRESS;
	run_rider_state_dispatch(object, position_data, p_x_position, &tile_number, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Checks map and sprite collisions for a rider, then sets the player's state based on the collision
   result or increments a frame counter when no collision is active. */
void update_rider_map_collisions(uint16_t x_position, uint32_t tile_number, uint32_t player, uint32_t *p_collision_tile, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t jump_x = 0, y_position = 0;
	uint32_t d6 = 0, ignored = 0, y_position_2 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, player, p_collision_tile, p_tile_line, &d6, &ignored, p_target_slot);
	if (io_read8(player + 0x73u) != 0u)
	{
		d6 = (uint16_t)r70;
		r82 = d6;
		y_position_2 = (uint16_t)((tile_number & ~0xFF00u) | (r74 & 0xFF00u));
		check_sprite_collision(tile_number, player, 0u, p_collision_tile, p_tile_line, &d6, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry || (uint8_t)r76 == 1u || (uint8_t)r76 == 2u)
		{
			if ((uint8_t)r76 != 3u)
			{
				d6 = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
				r82 = d6;
				y_position_2 = (uint16_t)r67;
				check_sprite_collision(tile_number, player, 0u, p_collision_tile, p_tile_line, &d6, &y_position_2, p_target_slot, &carry, &extend);
				r76 = *p_collision_tile;
				if (carry == 0u)
					set_player_state_6(player);
				else
				{
					switch ((uint32_t)(int8_t)r76)
					{
					case 3:
						jump_x = (uint16_t)(r70 & 0xFFFFu);
						tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
						check_player_jump_collision(jump_x, tile_number, player, p_collision_tile, p_tile_line, &d6, p_target_slot);
						break;
					case 1:
						set_player_state_3_or_2(player);
						break;
					case 2:
						set_player_state_2_or_3(player);
						break;
					case 5:
						set_player_state_6(player);
						break;
					case 0:
					case 4:
					case 6:
					case 7:
					case 8:
					case 9:
					case 10:
					case 11:
					case 12:
					case 13:
					case 14:
					case 15:
						set_player_state_1(player);
						break;
					}
				}
			}
			else
			{
				io_write16(player + 0x54u, io_read16(player + 0x54u) + ((*p_tile_line & ~0xFFu) | (r79 & 0xFFu)));
				jump_x = (uint16_t)(r70 & 0xFFFFu);
				tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
				check_player_jump_collision(jump_x, tile_number, player, p_collision_tile, p_tile_line, &d6, p_target_slot);
			}
		}
		else
			set_player_state_5(player);
	}
	else
	{
		io_write8(player + 0x73u, io_read8(player + 0x73u) + 1u);
		io_write8(player + 0x13u, 2u);
		io_write8(player + 0x16u, 0u);
	}
	*p_y_distance = (*p_y_distance & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Sets the player's state byte to 5 and clears their state counter and velocities. */
void set_player_state_5(uint32_t player)
{
	io_write8(player + 0x2Au, 5u);
	clear_player_state_and_velocities(player);
}

/* Checks for a collision at the player's jumping position and sets their state to four or, on hitting a
   special tile, toggles a flag and sets state one. */
void check_player_jump_collision(uint16_t jump_x, uint32_t jump_y, uint32_t player, uint32_t *p_collision_tile, uint32_t *p_tile_line, uint32_t *p_jump_x_result, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t jump_x_result = 0, y_position = 0;

	jump_x_result = jump_x;
	r82 = jump_x_result;
	y_position = (uint16_t)(jump_y + 0x48u);
	r74 = jump_y;
	check_sprite_collision(jump_y, player, 0u, p_collision_tile, p_tile_line, &jump_x_result, &y_position, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u || (uint8_t)r76 != 3u)
		set_player_state_4(player);
	else
	{
		io_write8(player + 0x2Bu, io_read8(player + 0x2Bu) ^ 1u);
		set_player_state_1(player);
	}
	*p_jump_x_result = (*p_jump_x_result & 0xFFFF0000u) | (jump_x_result & 0xFFFFu);
}

/* Sets the player's state byte to 4 and clears their state counter and velocities. */
void set_player_state_4(uint32_t player)
{
	io_write8(player + 0x2Au, 4u);
	clear_player_state_and_velocities(player);
}

/* Sets the player's state to 3 if the flag at offset 0x2B is set, otherwise to 2, then clears state
   counter and velocities. */
void set_player_state_3_or_2(uint32_t player)
{
	if (io_read8(player + 0x2Bu) != 0u)
	{
		io_write8(player + 0x2Au, 3u);
		clear_player_state_and_velocities(player);
		return;
	}
	io_write8(player + 0x2Au, 2u);
	clear_player_state_and_velocities(player);
}

/* Sets the player's state to 2 if the flag at offset 0x2B is set, otherwise to 3, then clears state
   counter and velocities. */
void set_player_state_2_or_3(uint32_t player)
{
	if (io_read8(player + 0x2Bu) != 0u)
	{
		io_write8(player + 0x2Au, 2u);
		clear_player_state_and_velocities(player);
		return;
	}
	io_write8(player + 0x2Au, 3u);
	clear_player_state_and_velocities(player);
}

/* Sets the player's state byte to 6 and clears their state counter and velocities. */
void set_player_state_6(uint32_t player)
{
	io_write8(player + 0x2Au, 6u);
	clear_player_state_and_velocities(player);
}

/* Sets the player's state byte to 1 and clears their state counter and velocities. */
void set_player_state_1(uint32_t player)
{
	io_write8(player + 0x2Au, 1u);
	clear_player_state_and_velocities(player);
}

/* Checks for map and sprite collisions around the player riding and sets their state, applies position
   offsets, and adjusts the y position. */
void resolve_player_rider_collisions(uint16_t x_position, uint32_t tile_number, uint32_t player, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t jump_x = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, y_position_3 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, player, p_collision_tile, p_y_distance, p_y_position, &ignored, &ignored_2);
	if (io_read8(player + 0x73u) == 0u)
	{
		*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_y_position;
		y_position_3 = (uint16_t)r67;
		check_sprite_collision(tile_number, player, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u)
		{
			set_player_state_6(player);
			return;
		}
		io_write8(player + 0x73u, io_read8(player + 0x73u) + 1u);
		io_write16(player + 0x54u, io_read16(player + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		aim_sprite_with_direction(player, p_y_distance, p_y_position);
		return;
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)r70;
	r82 = *p_y_position;
	y_position_3 = (uint16_t)((tile_number & ~0xFF00u) | (r74 & 0xFF00u));
	check_sprite_collision(tile_number, player, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u && (uint8_t)r76 != 1u && (uint8_t)r76 != 2u)
	{
		set_player_state_5(player);
		return;
	}
	if ((uint8_t)r76 == 3u)
	{
		io_write16(player + 0x54u, io_read16(player + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		jump_x = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		check_player_jump_collision(jump_x, tile_number, player, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = *p_y_position;
	y_position_3 = (uint16_t)r67;
	check_sprite_collision(tile_number, player, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		set_player_state_6(player);
		return;
	}
	*p_collision_tile = (*p_collision_tile & ~0xFFu) | (r76 & 0xFFu);
	apply_offset_to_position((uint8_t)*p_collision_tile, player, *p_target_slot);
	io_write16(player + 0x54u, io_read16(player + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
	switch ((uint32_t)(int8_t)r76)
	{
	case 5:
		set_player_state_5(player);
		return;
	case 3:
		jump_x = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		check_player_jump_collision(jump_x, tile_number, player, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 1:
		set_player_state_3_or_2(player);
		return;
	case 2:
		set_player_state_2_or_3(player);
		return;
	case 0:
	case 4:
	case 6:
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		skip_rider_collision_check();
		return;
	}
}

/* An empty function that does nothing. */
void skip_rider_collision_check(void)
{
}

/* Checks map and sprite collisions around a rider and fires a downward shot when one is found, otherwise
   sets the rider's state from the tile hit. */
void handle_rider_downward_shooting(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t jump_x = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, y_position_2 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, &ignored, &ignored_2);
	if (io_read8(rider + 0x73u) == 0u)
	{
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_updated_x_position;
		y_position_2 = (uint16_t)r67;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u || (uint8_t)r76 == 5u)
		{
			set_player_state_6(rider);
			return;
		}
		io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
		io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		launch_enemy_downward_shot(rider, p_y_distance, p_updated_x_position);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)r70;
	r82 = *p_updated_x_position;
	y_position_2 = (uint16_t)((tile_number & ~0xFF00u) | (r74 & 0xFF00u));
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, &ignored_2, &carry, &extend);
	if (carry && (uint8_t)*p_collision_tile == 3u)
	{
		jump_x = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		check_player_jump_collision(jump_x, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = *p_updated_x_position;
	y_position_2 = (uint16_t)r67;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		set_player_state_6(rider);
		return;
	}
	io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
	switch ((uint32_t)(int8_t)r76)
	{
	case 3:
		set_player_state_4(rider);
		return;
	case 5:
		set_player_state_6(rider);
		return;
	case 0:
	case 4:
	case 6:
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		set_player_state_1(rider);
		return;
	case 1:
		begin_state_three_if_active(rider);
		return;
	case 2:
		begin_state_three_if_inactive(rider);
		return;
	}
}

/* If the object's byte at 0x2B is nonzero, sets its state to 3 and clears its velocities. */
void begin_state_three_if_active(uint32_t object)
{
	if (io_read8(object + 0x2Bu) == 0u)
		return;
	io_write8(object + 0x2Au, 3u);
	clear_player_state_and_velocities(object);
}

/* If the object's byte at 0x2B is zero, sets its state to 3 and clears its velocities. */
void begin_state_three_if_inactive(uint32_t object)
{
	if (io_read8(object + 0x2Bu) == 0u)
	{
		io_write8(object + 0x2Au, 3u);
		clear_player_state_and_velocities(object);
		return;
	}
}

/* Checks map and sprite collisions around a rider and fires an upward shot when one is found, otherwise
   sets the rider's state from the tile hit. */
void handle_rider_upward_shooting(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t jump_x = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, y_position_2 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, &ignored, &ignored_2);
	if (io_read8(rider + 0x73u) == 0u)
	{
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_updated_x_position;
		y_position_2 = (uint16_t)r67;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u || (uint8_t)r76 == 5u)
		{
			set_player_state_6(rider);
			return;
		}
		io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
		io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		launch_enemy_upward_shot(rider, p_y_distance, p_updated_x_position);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)r70;
	r82 = *p_updated_x_position;
	y_position_2 = (uint16_t)((tile_number & ~0xFF00u) | (r74 & 0xFF00u));
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, &ignored_2, &carry, &extend);
	if (carry && (uint8_t)*p_collision_tile == 3u)
	{
		jump_x = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		check_player_jump_collision(jump_x, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = *p_updated_x_position;
	y_position_2 = (uint16_t)r67;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		set_player_state_6(rider);
		return;
	}
	io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
	switch ((uint32_t)(int8_t)r76)
	{
	case 3:
		jump_x = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		check_player_jump_collision(jump_x, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 5:
		set_player_state_6(rider);
		return;
	case 0:
	case 4:
	case 6:
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		set_player_state_1(rider);
		return;
	case 1:
		begin_state_two_if_inactive(rider);
		return;
	case 2:
		begin_state_two_if_active(rider);
		return;
	}
}

/* If the object's byte at 0x2B is zero, sets its state to 2 and clears its velocities. */
void begin_state_two_if_inactive(uint32_t object)
{
	if (io_read8(object + 0x2Bu) != 0u)
		return;
	io_write8(object + 0x2Au, 2u);
	clear_player_state_and_velocities(object);
}

/* If the object's byte at 0x2B is nonzero, sets its state to 2 and clears its velocities. */
void begin_state_two_if_active(uint32_t object)
{
	if (io_read8(object + 0x2Bu) != 0u)
	{
		io_write8(object + 0x2Au, 2u);
		clear_player_state_and_velocities(object);
		return;
	}
}

/* Updates the rider's map direction, then checks for a ledge bounce, ground, or landing collision based
   on the object's state. */
void rider_collision_bounce_check(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t landing_y = 0, y_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		player_jump_ledge_bounce(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		enemy_fall_ground_check(x_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		landing_y = (uint16_t)(r67 & 0xFFFFu);
		check_player_landing_collision(x_position, landing_y, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Checks for a sprite collision at the player's jumping position and, on a hit, bounces the player off
   the ledge. */
void player_jump_ledge_bounce(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t player, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_jump_x_result, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t x_position_2 = 0;
	uint32_t y_position_2 = 0;

	*p_jump_x_result = (*p_jump_x_result & ~0xFFFFu) | (uint16_t)x_position;
	r82 = *p_jump_x_result;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, player, 0u, p_collision_tile, p_y_distance, p_jump_x_result, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		set_player_state_6(player);
		return;
	}
	io_write8(player + 0x73u, io_read8(player + 0x73u) + 1u);
	io_write16(player + 0x54u, io_read16(player + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
	io_write8(player + 0x13u, 4u);
	x_position_2 = (uint16_t)(r70 & 0xFFFFu);
	tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
	bounce_off_ledge(x_position_2, tile_number, player, p_collision_tile, p_y_distance, p_jump_x_result, p_target_slot);
}

/* Clamps the enemy's vertical offset, checks the ground beneath when falling, and re-checks above to
   decide whether to stop or keep height. */
void enemy_fall_ground_check(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint16_t y_position = (uint16_t)*p_y_position;
	uint16_t distance = 0, x_position_2 = 0;
	uint32_t d6 = 0, ignored = 0, ignored_2 = 0;

	clamp_object_y_position(enemy);
	if ((int16_t)io_read16(enemy + 0x7Cu) >= 0)
		return;
	x_position_2 = (uint16_t)(r70 & 0xFFFFu);
	tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
	check_enemy_ground_collision(x_position_2, tile_number, enemy, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	distance = (uint16_t)(r67 & 0xFFFFu);
	collide_check_above(x_position, distance, tile_number, enemy, p_collision_tile, p_y_distance, &d6, p_target_slot);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Checks for a collision at the player's landing position, adjusts the vertical offset, and sets state
   six or seven based on the tile type hit. */
void check_player_landing_collision(uint16_t landing_x, uint16_t landing_y, uint32_t jump_y, uint32_t player, uint32_t *p_collision_tile, uint32_t *p_tile_line, uint32_t *p_landing_x_result, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t landing_x_result = 0, y_position = 0;

	landing_x_result = (uint16_t)landing_x;
	r82 = landing_x_result;
	y_position = landing_y;
	check_sprite_collision(jump_y, player, 0u, p_collision_tile, p_tile_line, &landing_x_result, &y_position, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
		set_player_state_6(player);
	else
	{
		io_write16(player + 0x54u, io_read16(player + 0x54u) + ((*p_tile_line & ~0xFFu) | (r79 & 0xFFu)));
		switch ((uint32_t)(int8_t)r76)
		{
		case 5:
			set_player_state_6(player);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 4:
		case 6:
		case 7:
		case 8:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_state_seven(player);
			break;
		}
	}
	*p_landing_x_result = (*p_landing_x_result & 0xFFFF0000u) | (landing_x_result & 0xFFFFu);
}

/* Sets the object's state to 7 and clears its velocities. */
void set_state_seven(uint32_t object)
{
	io_write8(object + 0x2Au, 7u);
	clear_player_state_and_velocities(object);
}

/* Updates the rider's map direction, then checks for ground, landing, or sets the player's direction
   away from an obstacle based on state. */
void rider_collision_direction_check(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t landing_y = 0, y_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 1:
		enemy_fall_ground_check(x_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		landing_y = (uint16_t)(r67 & 0xFFFFu);
		check_player_landing_collision(x_position, landing_y, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		player_jump_set_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Checks for a sprite collision at the player's jumping position and, on a hit, sets the player's
   direction and speed away from the obstacle. */
void player_jump_set_direction(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t player, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_jump_x_result, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t angle = 0;
	uint32_t y_position_2 = 0;

	*p_jump_x_result = (*p_jump_x_result & ~0xFFFFu) | (uint16_t)x_position;
	r82 = *p_jump_x_result;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, player, 0u, p_collision_tile, p_y_distance, p_jump_x_result, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		set_player_state_6(player);
		return;
	}
	io_write8(player + 0x73u, io_read8(player + 0x73u) + 1u);
	io_write16(player + 0x54u, io_read16(player + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
	io_write8(player + 0x13u, 4u);
	angle = (uint16_t)(r70 & 0xFFFFu);
	tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
	collide_and_set_direction(angle, tile_number, player, p_collision_tile, p_y_distance, p_jump_x_result, p_target_slot);
}

/* Updates the rider's map direction, then checks for landing collision, resets knockback, or checks for
   ground below based on state. */
void rider_collision_knockback_check(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t distance = 0, landing_y = 0, y_position = 0;
	uint32_t d6 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &d6, p_target_slot);
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		landing_y = (uint16_t)(r67 & 0xFFFFu);
		check_player_landing_collision(x_position, landing_y, tile_number, object, p_collision_tile, p_y_distance, &d6, p_target_slot);
		break;
	case 0:
		reset_object_knockback(object);
		break;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		distance = (uint16_t)(r67 & 0xFFFFu);
		collide_check_below(x_position, distance, tile_number, object, p_collision_tile, p_y_distance, &d6, p_target_slot);
		break;
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Advances the object's animation frame, sets its state to 5, clears its velocities and sets its
   vertical speed to fall. */
void reset_object_knockback(uint32_t object)
{
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x13u, 5u);
	io_write8(object + 0x16u, 0u);
	clear_object_velocities(object);
	io_write16(object + 0x7Eu, 0xFFC0u);
}

/* Updates the rider's map animations, then checks for a platform collision or applies a jump collision
   response based on state. */
void rider_platform_jump_collision_check(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t platform_y = 0, y_position = 0;
	uint32_t d6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		platform_y = (uint16_t)(r67 & 0xFFFFu);
		check_player_platform_collision(x_position, platform_y, tile_number, object, p_collision_tile, p_y_distance, &d6, p_target_slot);
		break;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		player_jump_collision_response(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &d6, p_target_slot);
		break;
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Clears velocities and checks for a platform collision, applying a positional offset and advancing a
   counter when a valid platform is found, or setting state six when none is. */
void check_player_platform_collision(uint16_t platform_x, uint16_t platform_y, uint32_t platform_y_base, uint32_t player, uint32_t *p_collision_tile, uint32_t *p_tile_line, uint32_t *p_platform_x_result, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t carry = 0, extend = 0;
	uint32_t platform_x_result = 0, y_position = 0;

	clear_object_velocities(player);
	platform_x_result = (uint16_t)platform_x;
	r82 = platform_x_result;
	y_position = platform_y;
	check_sprite_collision(platform_y_base, player, 0u, &collision_tile, p_tile_line, &platform_x_result, &y_position, p_target_slot, &carry, &extend);
	r76 = collision_tile;
	if (carry == 0u || (uint8_t)r76 == 5u)
		set_player_state_6(player);
	else
	{
		collision_tile = (collision_tile & ~0xFFu) | (r76 & 0xFFu);
		apply_offset_to_position((uint8_t)collision_tile, player, *p_target_slot);
		io_write8(player + 0x73u, io_read8(player + 0x73u) + 1u);
		io_write16(player + 0x54u, io_read16(player + 0x54u) + ((*p_tile_line & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(player + 0x13u, 5u);
		io_write8(player + 0x16u, 0u);
	}
	*p_collision_tile = collision_tile;
	*p_platform_x_result = (*p_platform_x_result & 0xFFFF0000u) | (platform_x_result & 0xFFFFu);
}

/* Checks for a collision at the player's jumping position and, on a hit, sets the player's state based
   on the collision direction. */
void player_jump_collision_response(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t player, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_jump_x_result, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t jump_x = 0;
	uint32_t d6 = 0, y_position_2 = 0;

	check_collision_apply_offset(x_position, y_position, tile_number, player, 0u, p_collision_tile, p_y_distance, &d6, p_target_slot);
	if ((io_read8(player + 0x16u) & 4u) != 0u)
	{
		d6 = (uint16_t)x_position;
		r82 = d6;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, player, 0u, p_collision_tile, p_y_distance, &d6, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u)
			set_player_state_6(player);
		else
		{
			io_write16(player + 0x54u, io_read16(player + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
			switch ((uint32_t)(int8_t)r76)
			{
			case 3:
				jump_x = (uint16_t)(r70 & 0xFFFFu);
				tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
				check_player_jump_collision(jump_x, tile_number, player, p_collision_tile, p_y_distance, &d6, p_target_slot);
				break;
			case 1:
				set_player_state_3_or_2(player);
				break;
			case 2:
				set_player_state_2_or_3(player);
				break;
			case 5:
				set_player_state_6(player);
				break;
			case 0:
			case 4:
			case 6:
			case 7:
			case 8:
			case 9:
			case 10:
			case 11:
			case 12:
			case 13:
			case 14:
			case 15:
				set_player_state_1(player);
				break;
			}
		}
	}
	*p_jump_x_result = (*p_jump_x_result & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Updates the rider's state by advancing its position and dispatching to the correct handler for
   walking, jumping, landing, or map collision. */
void process_rider_physics(uint32_t object, uint32_t *p_jump_flag, uint32_t *p_tile_position, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_position, uint32_t *p_target_slot)
{
	uint32_t jump_flag = *p_jump_flag;
	uint32_t tile_position = *p_tile_position;
	uint16_t y_position = 0;

	r67 = (uint16_t)(r67 + 0x10u);
	tile_position = (tile_position & ~0xFFFFu) | (uint16_t)(((tile_position & ~0xFF00u) | (r74 & 0xFF00u)) + 0x10u);
	r74 = tile_position;
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 0:
		rider_apply_offset_and_reset(tile_position, object, &jump_flag, p_collision_tile, p_y_distance, p_updated_position, p_target_slot);
		break;
	case 1:
		player_jump_set_vector((uint16_t)jump_flag, tile_position, object, p_collision_tile, p_y_distance, p_updated_position, p_target_slot);
		break;
	case 2:
		y_position = (uint16_t)r67;
		resolve_physics_landing(jump_flag, y_position, tile_position, object, p_collision_tile, p_y_distance, p_updated_position, p_target_slot);
		break;
	case 3:
		resolve_rider_platform_contact(jump_flag, tile_position, object, p_collision_tile, p_y_distance, p_updated_position, p_target_slot);
		break;
	}
	*p_jump_flag = jump_flag;
	*p_tile_position = (*p_tile_position & 0xFFFF0000u) | (tile_position & 0xFFFFu);
}

/* Updates the rider's map animations, advances the object's state, applies a positional offset, and
   resets the object's vertical motion and velocity fields. */
void rider_apply_offset_and_reset(uint32_t tile_number, uint32_t object, uint32_t *p_jump_flag, uint32_t *p_object_type, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t jump_flag = (uint16_t)*p_jump_flag;
	uint32_t object_type = *p_object_type;
	uint16_t y_position = 0;
	uint32_t d0 = 0, ignored = 0, updated_x_position = 0;

	jump_flag = (uint16_t)((jump_flag & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(jump_flag, y_position, tile_number, object, &object_type, p_y_distance, &updated_x_position, &ignored, p_target_slot);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	object_type = (object_type & ~0xFFu) | (r76 & 0xFFu);
	apply_offset_to_position((uint8_t)object_type, object, *p_target_slot);
	d0 = 0u;
	r65 = 0u;
	if (io_read16(object + 0x50u) < 0x120u)
		d0 = (uint8_t)(d0 + 1u);
	io_write8(object + 0x2Bu, d0);
	io_write8(object + 0x13u, 8u);
	io_write8(object + 0x16u, 0u);
	*p_jump_flag = d0;
	*p_object_type = object_type;
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks for a collision at the player's jumping position and, on a hit, sets the player's direction
   vector and upward velocity. */
void player_jump_set_vector(uint16_t x_position, uint32_t tile_number, uint32_t player, uint32_t *p_collision_direction, uint32_t *p_collision_speed, uint32_t *p_target_slot, uint32_t *p_target_slot_result)
{
	uint32_t collision_direction = *p_collision_direction;
	uint32_t collision_speed = *p_collision_speed;
	uint16_t y_position = 0;
	uint32_t object = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	check_collision_apply_offset(x_position, y_position, tile_number, player, 0u, &collision_direction, &collision_speed, p_target_slot, p_target_slot_result);
	if ((io_read8(player + 0x16u) & 4u) != 0u)
	{
		io_write8(player + 0x73u, io_read8(player + 0x73u) + 1u);
		collision_direction = (collision_direction & ~0xFFu) | 0x18u;
		if (io_read8(player + 0x2Bu) == 0u)
			collision_direction = (collision_direction & ~0xFFu) | (uint8_t)(0u - collision_direction);
		collision_speed = (collision_speed & ~0xFFFFu) | 0x400u;
		r79 = collision_speed;
		io_write16(player + 0x7Au, 0u);
		io_write16(player + 0x7Eu, 0xFFC0u);
		object = player;
		*p_target_slot = set_sprite_direction_vector((uint8_t)collision_direction, (uint16_t)collision_speed, object);
	}
	*p_collision_direction = collision_direction;
	*p_collision_speed = collision_speed;
}

/* Resolves the rider's landing by checking collision and map direction, clamping the object's Y position
   and settling it on the ground tile below. */
void resolve_physics_landing(uint32_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint32_t y_distance = *p_y_distance;
	uint32_t carry = 0, extend = 0;
	uint16_t speed = 0, x_position_2 = 0;
	uint32_t d6 = 0, ignored = 0, ignored_2 = 0, y_position_2 = 0;
	uint16_t stack = 0;

	x_position = (x_position & ~0xFF00u) | (r65 & 0xFF00u);
	speed = (uint16_t)(r70 & 0xFFFFu);
	x_position = apply_rider_sprite_offset(x_position, speed, object);
	r65 = x_position;
	x_position = (x_position & ~0xFF00u) | (r65 & 0xFF00u);
	check_collision_apply_offset((uint16_t)x_position, y_position, tile_number, object, 0u, p_collision_tile, &y_distance, &ignored, p_target_slot);
	x_position = (x_position & ~0xFF00u) | (r65 & 0xFF00u);
	update_rider_map_direction((uint16_t)x_position, y_position, tile_number, object, p_collision_tile, &y_distance, &d6, p_target_slot);
	clamp_object_y_position(object);
	if ((int16_t)io_read16(object + 0x7Cu) < 0)
	{
		io_write8(object + 0x13u, 9u);
		io_write8(object + 0x16u, 0u);
		x_position_2 = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		check_enemy_ground_collision(x_position_2, tile_number, object, p_collision_tile, &y_distance, &ignored, &ignored_2);
		d6 = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = d6;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, &y_distance, &d6, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry)
		{
			if ((uint8_t)r76 == 0xBu || (uint8_t)r76 == 0xCu)
			{
				io_write16(object + 0x54u, io_read16(object + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
				clear_object_velocities(object);
				io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
				d6 = 0xB0Au;
				r82 = 0xB0Au;
				if (io_read8(object + 0x43u) != 0xEu)
				{
					d6 = d6 >> 8;
					r82 = d6;
				}
				io_write8(object + 0x13u, d6);
				io_write8(object + 0x16u, 0u);
			}
			else if ((uint8_t)r76 < 8u && (uint8_t)r76 != 5u)
			{
				if ((uint8_t)r76 != 3u)
				{
					io_write16(object + 0x54u, io_read16(object + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
					clear_object_velocities(object);
					io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
					d6 = 0xB0Au;
					r82 = 0xB0Au;
					if (io_read8(object + 0x43u) != 0xEu)
					{
						d6 = d6 >> 8;
						r82 = d6;
					}
					io_write8(object + 0x13u, d6);
					io_write8(object + 0x16u, 0u);
				}
				else
				{
					stack = (y_distance & ~0xFFu) | (r79 & 0xFFu);
					d6 = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
					r82 = d6;
					y_position_2 = (uint16_t)(y_position - 8u);
					check_sprite_collision(tile_number, object, 0u, p_collision_tile, &y_distance, &d6, &y_position_2, p_target_slot, &carry, &extend);
					r76 = *p_collision_tile;
					if (carry == 0u || (uint8_t)r76 != 3u)
					{
						y_distance = (y_distance & ~0xFFFFu) | stack;
						r79 = y_distance;
						io_write16(object + 0x54u, io_read16(object + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
						clear_object_velocities(object);
						io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
						d6 = 0xB0Au;
						r82 = 0xB0Au;
						if (io_read8(object + 0x43u) != 0xEu)
						{
							d6 = d6 >> 8;
							r82 = d6;
						}
						io_write8(object + 0x13u, d6);
						io_write8(object + 0x16u, 0u);
					}
					else
					{
						y_distance = (y_distance & ~0xFFFFu) | stack;
						r79 = y_distance;
					}
				}
			}
		}
	}
	*p_y_distance = y_distance;
	*p_updated_y_position = (*p_updated_y_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Resolves the rider's map collision by checking sprite collision with offset, updating map animations
   and visibility flags, and advancing a frame counter when a specific flag is set. */
void resolve_rider_platform_contact(uint32_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint16_t speed = 0, y_position = 0;
	uint32_t d6 = 0, ignored = 0, ignored_2 = 0;

	x_position = (x_position & ~0xFF00u) | (r65 & 0xFF00u);
	speed = (uint16_t)(r70 & 0xFFFFu);
	x_position = apply_rider_sprite_offset(x_position, speed, object);
	r65 = x_position;
	x_position = (x_position & ~0xFF00u) | (r65 & 0xFF00u);
	y_position = (uint16_t)(r67 & 0xFFFFu);
	check_collision_apply_offset((uint16_t)x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &ignored, p_target_slot);
	x_position = (x_position & ~0xFF00u) | (r65 & 0xFF00u);
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations((uint16_t)x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &d6, &ignored_2, p_target_slot);
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
		io_write8(object + 0x75u, 0u);
		io_write8(object + 6u, 8u);
	}
	*p_updated_y_position = (*p_updated_y_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Adjusts the position and speed by a small offset that depends on the object's facing direction, to
   centre the sprite on the character. */
uint32_t apply_rider_sprite_offset(uint32_t coord, uint16_t speed, uint32_t object)
{
	uint16_t d6 = 0;

	d6 = 0x10u;
	if (io_read8(object + 0x2Bu) != 0u)
		d6 = (uint16_t)(0u - d6);
	coord = (coord & ~0xFFFFu) | (uint16_t)(coord + d6);
	speed -= d6;
	d6 = 0xFu;
	if (io_read8(object + 0x2Bu) == 0u)
		d6 = (uint16_t)(0u - d6);
	coord = (coord & ~0xFFFFu) | (uint16_t)(coord + d6);
	r70 = (uint16_t)(speed + d6);
	return coord;
}

/* Runs the rider collision handler by calling the generic handler with the rider's collision box and
   code table. */
void run_rider_collision_handler(uint32_t object, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_code_table)
{
	uint32_t tile_number = *p_tile_number;
	uint32_t ignored = 0, position_data = 0;

	position_data = box_01c4d0_ADDRESS;
	*p_code_table = code_table_01c4d8_ADDRESS;
	run_rider_state_logic(object, position_data, &ignored, &tile_number, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Empty function with no body; a placeholder or stub with no effect. */
void empty_placeholder_one(void)
{
}

/* Empty function with no body; a placeholder or stub with no effect. */
void empty_placeholder_two(void)
{
}

/* Dispatches a rider direction action by the state byte at offset 0x73: knockback resolve, flag clear,
   or map step state. */
void dispatch_rider_direction_action(uint8_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_code_table)
{
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 0:
		resolve_rider_direction_knockback(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	case 1:
		resolve_rider_direction_clear_flag(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	case 2:
		*p_target_slot = r84 & ~0xFFFFu;
		update_object_map_step_state(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	}
}

/* Resolves the rider's map direction, clears knockback state, and sets the object's animation state
   based on whether a flag at offset 0x40 is zero or not. */
void resolve_rider_direction_knockback(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t d6 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &d6, p_target_slot);
	clear_object_knockback(object);
	if (io_read8(object + 0x40u) == 0u)
		io_write8(object + 0x13u, 5u);
	else
		io_write8(object + 0x13u, 0xBu);
	*p_updated_y_position = (*p_updated_y_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Resolves the rider's map direction and clears a flag bit when set, advancing the frame counter and
   setting a Y-position threshold to 0x3F. */
void resolve_rider_direction_clear_flag(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t d6 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &d6, p_target_slot);
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		if (io_read8(object + 0x40u) == 0u)
			io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
		else
			io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x74u, 0x3Fu);
	}
	*p_updated_y_position = (*p_updated_y_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Dispatches a rider collision action by the state byte at offset 0x73: knockback, bounce, map step
   collision, or Y collision. */
void dispatch_rider_collision_action(uint8_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_code_table)
{
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 0:
		rider_map_step_knockback(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	case 1:
		rider_map_step_bounce(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	case 2:
		check_object_map_step_collision(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	case 3:
		check_object_step_collision_y(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	case 4:
		*p_target_slot = r84 & ~0xFFFFu;
		update_object_map_step_state(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	}
}

/* Checks the map collision for the rider, clears its knockback, and sets its speed with a direction
   based on the facing flag. */
void rider_map_step_knockback(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint8_t d7 = 0;
	uint16_t y_position = 0;
	uint32_t d6 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &d6, p_target_slot_out);
	clear_object_knockback(object);
	d7 = 0x40u;
	if ((io_read8(object + 0x6Fu) & 0x80u) != 0u)
		d7 = (uint8_t)(0u - d7);
	io_write8(object + 0x26u, d7);
	if (io_read8(object + 0x40u) == 0u)
	{
		io_write8(object + 0x126u, d7);
		io_write8(object + 0x13u, 6u);
	}
	else
	{
		io_write8(object + 0xA6u, d7);
		io_write8(object + 0x13u, 0xCu);
	}
	*p_target_slot = (*p_target_slot & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Checks the map collision for the rider and, if the bounce flag is set, increments a counter, clears
   the flag, and reverses the speed. */
void rider_map_step_bounce(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint16_t y_position = 0;
	uint32_t d6 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &d6, p_target_slot_out);
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		clear_object_bit_two(object);
		io_write16(object + 0x7Eu, 0xFFC0u);
	}
	*p_target_slot = (*p_target_slot & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Clamps the object's Y position and checks map and sprite collisions along its direction, stopping it
   and incrementing its counter when a collision is found. */
void check_object_map_step_collision(uint8_t direction, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_carry_extend)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_distance = *p_y_distance;
	uint32_t target_slot = *p_target_slot;
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, object_2 = 0, y_position = 0;
	uint16_t stack = 0, saved_r76 = 0;

	clamp_object_y_position(object);
	if ((int8_t)io_read8(object + 0x7Cu) >= 0)
		map_step_direction(direction, tile_number, object, &collision_tile, &y_distance, &target_slot, p_carry_extend);
	else
	{
		map_step_direction(direction, tile_number, object, &collision_tile, &y_distance, &target_slot, &ignored);
		target_slot = (target_slot & ~0xFFFFu) | (uint16_t)((direction & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = target_slot;
		y_position = palettes_00fff0_ADDRESS;
		check_sprite_collision(tile_number, object, 0u, &collision_tile, &y_distance, &target_slot, &y_position, p_carry_extend, &carry, &extend);
		r76 = collision_tile;
		if (carry && (uint8_t)r76 < 8u)
		{
			io_write16(object + 0x78u, 0u);
			saved_r76 = r76;
			stack = (y_distance & ~0xFFu) | (r79 & 0xFFu);
			target_slot = (target_slot & ~0xFFFFu) | (uint16_t)((direction & ~0xFF00u) | (r65 & 0xFF00u));
			r82 = target_slot;
			y_position = 0xFFE8u;
			check_sprite_collision(tile_number, object, 0u, &collision_tile, &y_distance, &target_slot, &y_position, p_carry_extend, &carry, &extend);
			if (carry == 0u || (uint8_t)collision_tile != 3u)
			{
				collision_tile = (int16_t)saved_r76;
				y_distance = (int16_t)stack;
				io_write16(object + 0x54u, io_read16(object + 0x54u) + y_distance);
				clear_object_velocities(object);
				clear_object_bit_two(object);
				io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
				io_write16(object + 0x7Eu, 0xFFC0u);
				collision_tile &= ~0xFFu;
				y_distance = (y_distance & ~0xFFFFu) | 0x240u;
				r79 = y_distance;
				object_2 = object;
				target_slot = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object_2);
			}
			else
			{
				collision_tile = (int16_t)saved_r76;
				r76 = collision_tile;
				y_distance = (int16_t)stack;
				r79 = y_distance;
			}
		}
	}
	*p_collision_tile = collision_tile;
	*p_y_distance = y_distance;
	*p_target_slot = target_slot;
}

/* Checks the map collision at the object's position and updates its facing direction, forwarding the
   target slot result. */
void map_step_direction(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint32_t d6 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	check_map_collision_direction(x_position, tile_number, object, p_collision_tile, p_y_distance, &d6, p_target_slot_out);
	*p_target_slot = (*p_target_slot & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Checks map and sprite collisions along the object's direction and stops it with a timer when a
   collision tile is found. */
void check_object_step_collision_y(uint8_t direction, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_carry_extend)
{
	uint32_t y_distance = *p_y_distance;
	uint32_t carry = 0, extend = 0;
	uint32_t target_slot = 0, y_position = 0;
	uint16_t stack = 0;

	map_step_direction(direction, tile_number, object, p_collision_tile, &y_distance, &target_slot, p_carry_extend);
	clamp_object_y_position(object);
	if ((int8_t)io_read8(object + 0x7Cu) < 0)
	{
		target_slot = (uint16_t)((direction & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = target_slot;
		y_position = palettes_00fff0_ADDRESS;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, &y_distance, &target_slot, &y_position, p_carry_extend, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry && (uint8_t)r76 < 8u)
		{
			if ((uint8_t)r76 != 3u)
			{
				io_write16(object + 0x54u, io_read16(object + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
				clear_object_velocities(object);
				clear_object_bit_two(object);
				io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
				io_write16(object + 0x74u, 0x3Fu);
			}
			else
			{
				stack = (y_distance & ~0xFFu) | (r79 & 0xFFu);
				target_slot = (uint16_t)((direction & ~0xFF00u) | (r65 & 0xFF00u));
				r82 = target_slot;
				y_position = 0xFFE8u;
				check_sprite_collision(tile_number, object, 0u, p_collision_tile, &y_distance, &target_slot, &y_position, p_carry_extend, &carry, &extend);
				r76 = *p_collision_tile;
				if (carry == 0u || (uint8_t)r76 != 3u)
				{
					y_distance = (y_distance & ~0xFFFFu) | stack;
					r79 = y_distance;
					io_write16(object + 0x54u, io_read16(object + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
					clear_object_velocities(object);
					clear_object_bit_two(object);
					io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
					io_write16(object + 0x74u, 0x3Fu);
				}
				else
				{
					y_distance = (y_distance & ~0xFFFFu) | stack;
					r79 = y_distance;
				}
			}
		}
	}
	*p_y_distance = y_distance;
	*p_target_slot = (*p_target_slot & 0xFFFF0000u) | (target_slot & 0xFFFFu);
}

/* Steps the object along its map direction, updates its visibility flags from a bit-mask table, and
   clears its fields when the step timer expires. */
void update_object_map_step_state(uint8_t direction, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_carry_extend)
{
	uint32_t target_slot = *p_target_slot;
	uint8_t d7 = 0;
	uint16_t t1 = 0;

	map_step_direction(direction, tile_number, object, p_collision_tile, p_y_distance, &target_slot, p_carry_extend);
	target_slot = LINKED(target_slot, io_read16(object + 0x74u));
	d7 = (uint8_t)(uint16_t)target_slot;
	target_slot = LINKED(target_slot, (uint16_t)target_slot >> 4);
	target_slot = LINKED(target_slot, (uint16_t)(target_slot << 1));
	target_slot = LINKED(target_slot, bit_masks_01e57a[(uint16_t)target_slot / 2u]);
	if ((target_slot & shl32(1u, (int)(d7 & 0xFu))) != 0u)
	{
		io_write8(object + 2u, io_read8(object + 2u) | 0x80u);
		if (io_read8(object + 0x40u) == 0u)
			io_write8(object + 0x102u, io_read8(object + 0x102u) | 0x80u);
		else
			io_write8(object + 0x82u, io_read8(object + 0x82u) | 0x80u);
	}
	else
	{
		io_write8(object + 2u, io_read8(object + 2u) & 0x7Fu);
		if (io_read8(object + 0x40u) == 0u)
			io_write8(object + 0x102u, io_read8(object + 0x102u) & 0x7Fu);
		else
			io_write8(object + 0x82u, io_read8(object + 0x82u) & 0x7Fu);
	}
	t1 = io_read16(object + 0x74u);
	io_write16(object + 0x74u, t1 - 1u);
	if (t1 == 0u)
	{
		io_write16(object + 2u, 0u);
		io_write16(object + 0x60u, 0u);
		io_write16(object, 0u);
		io_write16(object + 6u, 0u);
	}
	r82 = target_slot;
	*p_target_slot = (*p_target_slot & 0xFFFF0000u) | (target_slot & 0xFFFFu);
}

/* Dispatches a rider step action by the state byte at offset 0x73: knockback speed, launch up,
   horizontal or vertical collision, or face and decay. */
void dispatch_rider_step_action(uint8_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_code_table)
{
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 0:
		rider_map_step_knockback_speed(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	case 1:
		rider_map_step_launch_up(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	case 2:
		resolve_horizontal_map_collision(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	case 3:
		resolve_vertical_map_collision(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	case 4:
		*p_target_slot = r84 & ~0xFFFFu;
		rider_step_face_and_decay(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	}
}
