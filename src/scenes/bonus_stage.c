/**
 *    Name:        scenes/bonus_stage.c
 *    Description: the bonus stage
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Initializes the bonus stage by building the palette lookup table, setting layer priorities, resetting
   scroll and stage state, setting up wave spawns, and playing the bonus stage sound. */
void init_bonus_stage(void)
{
	uint32_t entry_list = 0, ignored = 0, ignored_2 = 0;

	if (unk_104136 == 0u)
	{
		unk_104007++;
		entry_list = colour_cycles_010da4_ADDRESS;
		build_palette_lookup_table(entry_list);
		build_current_palette_table();
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x25u);
		io_write8(PRIORITY_5C070B, 0x26u);
		unk_1040A0 &= 0xFu;
		io_write8(IO_1C0301, unk_1040A0);
		init_scroll_state(&ignored, &ignored_2);
		reset_scroll_and_stage_state();
		setup_wave_spawn_table();
		play_bonus_stage_sound();
	}
}

/* Triggers the camera event and increments the score beep counter if the camera event is not active. */
void advance_camera_after_event(void)
{
	trigger_camera_event();
	if (unk_106043 == 0u)
		unk_104007++;
}

/* Loads waveform data, writes a start value into the wave buffer, sets the waveform state flag, and
   initialises the sound sequence counters. */
void start_waveform_sequence(void)
{
	uint16_t value = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	draw_third_score_digit_row(&ignored, &ignored_2, &ignored_3, &ignored_4);
	load_waveform_data();
	if (unk_10418C != 0u)
	{
		value = 0xF43u;
		advance_wave_buffer(value);
		unk_104006 = 0x60u;
	}
	else
	{
		value = 0xF49u;
		advance_wave_buffer(value);
		unk_104006 = 0u;
		unk_105858 = 0x3840u;
	}
	unk_104005++;
	unk_104007 = 0u;
	unk_104009 = 0u;
}

/* Loads a waveform table from program ROM into the sound buffer for the sound CPU. */
void load_waveform_data(void)
{
	uint32_t wave_table = 0;

	wave_table = queued_words_004ffe_ADDRESS;
	load_wave_from_table(wave_table);
}

/* Looks up a sound number from the bonus stage table and plays it when the bonus stage is active. */
void play_bonus_stage_sound(void)
{
	uint8_t d7 = 0;

	d7 = unk_104300;
	if (unk_10418C != 0u)
	{
		d7 = (uint8_t)TABLE16(data_00502e, (uint32_t)(int16_t)((uint32_t)(int8_t)d7 << 1));
		unk_104305 = d7;
		queue_or_play_sound(d7, 0u);
		return;
	}
}

/* Stops the bonus stage by clearing the display RAM, disabling wave channels, filling test patterns, and
   resetting the stage and scroll state variables. */
void stop_bonus_stage(void)
{
	clear_all_display_ram();
	unk_10418C = 0u;
	fill_all_test_patterns();
	unk_104171 = 0u;
	unk_104170 = 0u;
	unk_104001 = 1u;
	unk_104002 = (unk_104002 & 0xFF00u) | 0x7u;
	unk_104005 = 0u;
	unk_104007 = 0u;
	unk_104009 = 0u;
}

/* Dispatches the bonus stage phase: runs the phase step, increments the frame counter, handles the wave
   state transition, or checks for a wave timeout. */
void run_bonus_stage_phase_dispatch(void)
{
	switch ((uint32_t)(int8_t)unk_104007)
	{
	case 0:
		run_bonus_stage_phase();
		return;
	case 1:
		increment_frame_counter_four();
		return;
	case 2:
		handle_wave_state_transition();
		return;
	case 3:
		check_wave_timeout();
		return;
	}
}

/* Runs the bonus stage phase step chosen by the phase counter, from first frame setup through wave state
   to block transitions and reset. */
void run_bonus_stage_phase(void)
{
	switch ((uint32_t)(int8_t)unk_104009)
	{
	case 0:
		begin_bonus_stage_first_frame();
		return;
	case 1:
		setup_first_display_block();
		return;
	case 2:
		run_wave_state_step();
		return;
	case 3:
		advance_to_next_block();
		return;
	case 4:
		setup_second_display_block();
		return;
	case 5:
		reset_frame_and_clear_state();
		return;
	}
}

/* Begins the first frame of the bonus stage by incrementing the round counter, clearing the display RAM,
   and writing a wave buffer value. */
void begin_bonus_stage_first_frame(void)
{
	uint16_t value = 0;

	if (unk_104136 == 0u)
	{
		unk_104009++;
		clear_all_display_ram();
		unk_104136++;
		value = 7u;
		advance_wave_buffer(value);
	}
}

/* When the first block is not yet done, advances the frame counter, sets layer priorities and scroll
   mode, resets the scroll state, and copies the palette from the first record. */
void setup_first_display_block(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, record = 0;

	if (unk_104136 == 0u)
	{
		unk_104009++;
		unk_10400B = 0u;
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x25u);
		io_write8(PRIORITY_5C070B, 0x26u);
		unk_1040A0 &= 0xFu;
		io_write8(IO_1C0301, unk_1040A0);
		init_scroll_state(&ignored, &ignored_2);
		record = palette_record_00e056_ADDRESS;
		copy_palette_from_record(record, &ignored_3, &ignored_4, &ignored_5);
	}
}

/* Dispatches the current wave state step and then updates the scroll accumulators and active sprite
   objects. */
void run_wave_state_step(void)
{
	uint8_t d1 = 0, sound_byte = 0;

	if (unk_106185 != 0u)
	{
		d1 = 0x10u;
		if ((unk_104058 & 0x10u) != 0u || (unk_104059 & d1) != 0u || (unk_10405A & d1) != 0u || (unk_10405B & d1) != 0u)
		{
			sound_byte = 0u;
			play_sound_if_enabled(sound_byte, 0u);
			unk_104009++;
			return;
		}
	}
	switch ((uint32_t)(int8_t)unk_10400B)
	{
	case 0:
		play_stage_start_cue();
		break;
	case 1:
	case 8:
	case 20:
		append_wave_stop_command();
		break;
	case 2:
	case 9:
	case 21:
		clear_frame_transition_flag();
		break;
	case 3:
	case 10:
	case 22:
		advance_palette_wave();
		break;
	case 4:
	case 11:
	case 23:
		play_wave_sound_command();
		break;
	case 5:
		apply_wave_fade_palette();
		break;
	case 6:
		flush_wave_sprite_ram();
		break;
	case 7:
		finish_wave_colour_cycle();
		break;
	case 12:
		start_wave_colour_cycle();
		break;
	case 13:
		advance_display_list_countdown();
		break;
	case 14:
		update_text_scroll_position();
		break;
	case 15:
		advance_wave_text_display();
		break;
	case 16:
		flush_sprite_text_and_advance();
		break;
	case 17:
		advance_wave_palette_display();
		break;
	case 18:
		build_and_display_next_text_line();
		break;
	case 19:
		advance_wave_fade_display();
		break;
	case 24:
		init_wave_display();
		break;
	case 25:
		run_stage_wave_handler();
		break;
	case 26:
		tick_wave_scroll_sequence();
		break;
	case 27:
		run_stage_wave_handler_alt();
		break;
	case 28:
		tick_wave_wait_clear();
		break;
	case 29:
		update_wave_sprite_scroll();
		break;
	}
	update_scroll_accumulators();
	update_active_sprite_objects();
}

/* Advances the frame counter, marks the first block as done, pushes a wave-buffer marker, and clears all
   display RAM. */
void advance_to_next_block(void)
{
	uint16_t value = 0;

	unk_104009++;
	unk_104136++;
	value = 7u;
	advance_wave_buffer(value);
	clear_all_display_ram();
}

/* When the first block is not yet done, advances the frame counter, resets a counter, sets layer
   priorities and scroll mode, resets the scroll state, and copies the palette from the second record. */
void setup_second_display_block(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, record = 0;

	if (unk_104136 == 0u)
	{
		unk_104009++;
		unk_105801 = 0u;
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x25u);
		io_write8(PRIORITY_5C070B, 0x26u);
		unk_1040A0 &= 0xFu;
		io_write8(IO_1C0301, unk_1040A0);
		init_scroll_state(&ignored, &ignored_2);
		record = palette_record_00d1aa_ADDRESS;
		copy_palette_from_record(record, &ignored_3, &ignored_4, &ignored_5);
	}
}

/* Increments the global frame counter and clears the eight following state bytes to zero. */
void reset_frame_and_clear_state(void)
{
	unk_104007++;
	unk_104008 = 0u;
	unk_104009 = 0u;
	unk_10400A = 0u;
	unk_10400B = 0u;
	unk_10400C = 0u;
	unk_10400D = 0u;
	unk_10400E = 0u;
	unk_10400F = 0u;
}

/* Increments the global frame counter by one. */
void increment_frame_counter_four(void)
{
	unk_104007++;
}

/* Resets the wave counters and queues a sound when the wave has not started, otherwise restarts the wave
   buffer and queues the next sound command. */
void handle_wave_state_transition(void)
{
	uint8_t sound_byte = 0;
	uint16_t value = 0;
	uint32_t ignored = 0;

	if (unk_104164 == 0u)
	{
		sound_byte = 0u;
		queue_or_play_sound(sound_byte, 0u);
		unk_104300 = 0u;
		unk_104304 = 0u;
		unk_10432C = 0u;
		unk_104172 = unk_104170;
		unk_104307 = 0u;
		unk_104005 = 2u;
		unk_104007 = 0u;
		unk_104009 = 0u;
		unk_10400B = 0u;
		unk_10400D = 0u;
		return;
	}
	if (unk_10430B == 0u)
	{
		unk_10430B = 8u;
		sound_byte = 0u;
		queue_or_play_sound(sound_byte, 0u);
		unk_104300 = 0u;
		unk_104304 = 0u;
		unk_10432C = 0u;
		unk_104172 = unk_104170;
		unk_104307 = 0u;
		unk_104005 = 2u;
		unk_104007 = 0u;
		unk_104009 = 0u;
		unk_10400B = 0u;
		unk_10400D = 0u;
		return;
	}
	sound_byte = 0u;
	queue_or_play_sound(sound_byte, 0u);
	unk_104174 = 0u;
	unk_104200 = 0u;
	unk_104240 = 0u;
	unk_104280 = 0u;
	unk_1042C0 = 0u;
	unk_10404D = 0u;
	value = 0xF41u;
	advance_wave_buffer(value);
	unk_104006 = 0xF0u;
	unk_104007++;
	sound_byte = 0x86u;
	queue_or_play_sound(sound_byte, ignored);
}

/* Checks if player buttons are pressed or a timer has expired; when the timer reaches one or a button is
   pressed, it resets the wave state variables and queues a sound command. */
void check_wave_timeout(void)
{
	uint8_t sound_byte = 0;
	uint32_t input_flags = 0, player3_flags = 0;
	uint8_t t1 = 0;

	if (unk_104136 != 0u)
		return;
	update_player23_input_flags(&input_flags, &player3_flags);
	if ((uint8_t)((r67 & 0xFFu) | input_flags | player3_flags | (r76 & 0xFFu)) == 0u)
	{
		t1 = unk_104006;
		unk_104006 = t1 - 1u;
		if (t1 != 1u)
			return;
	}
	unk_104005 = 7u;
	unk_104007 = 6u;
	unk_104009 = 0u;
	sound_byte = 0u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Sets up the bonus stage scene: plays a sound, fills the sprite rows, copies the palette, sets the
   layer priorities, clears sprite RAM and initialises the text layers. */
void init_bonus_stage_scene(void)
{
	uint8_t d0 = 0, sound_byte = 0;
	uint16_t count = 0, d1 = 0, x_position = 0;
	uint32_t a1 = 0, a6 = 0, ignored = 0, ignored_3 = 0, ignored_4 = 0, record = 0, source_data = 0, table_pointer = 0;
	uint16_t t1 = 0;

	sound_byte = 0x98u;
	queue_or_play_sound(sound_byte, 0u);
	table_pointer = data_05df9a_ADDRESS;
	fill_sprite_row_normal(table_pointer);
	unk_1061AC = 0x4B0u;
	unk_1041A4 = 0u;
	unk_1041A5 = 1u;
	unk_1041A6 = 2u;
	unk_1041A7 = 3u;
	record = palette_record_00dcce_ADDRESS;
	copy_palette_from_record(record, &ignored, &ignored_3, &ignored_4);
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x25u);
	unk_10400D = 1u;
	unk_10400A = 0u;
	unk_10400C = 0u;
	unk_10400B++;
	d0 = 0u;
	a1 = SPRITE_RAM;
	do
	{
		io_write8(a1 + 1u, d0);
		a1 += 0x80u;
		d0++;
	} while (d0 < 0x80u);
	a6 = 0x180000u;
	source_data = data_05d24c_ADDRESS;
	d1 = 0x94u;
	x_position = 0x68u;
	count = 3u;
	do
	{
		source_data = write_sprite_entry(d1, x_position, source_data, a6);
		d1 += 0x48u;
		a6 += 0x100u;
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	init_text_layer_sprites();
}

/* Decrements a countdown and, when it reaches one, clears the camera scroll flag; otherwise updates the
   two map cursor sprites. */
void update_map_cursors(void)
{
	uint8_t check_match = 0, enabled = 0;
	uint16_t map_index = 0;
	uint32_t compare_byte = 0, current_direction = 0, direction_byte = 0, mask_byte = 0, sprite_ram = 0, transition_flag = 0;
	uint16_t t1 = 0;

	t1 = unk_1061AC;
	unk_1061AC = t1 - 1u;
	if (t1 == 1u)
	{
		clear_camera_scroll_flag();
		return;
	}
	direction_byte = unk_1041A4_ADDRESS;
	current_direction = unk_1041A5_ADDRESS;
	mask_byte = unk_104058_ADDRESS;
	compare_byte = unk_10405C_ADDRESS;
	transition_flag = unk_10400A_ADDRESS;
	sprite_ram = SPRITE_RAM + 0x80u;
	map_index = 0u;
	enabled = unk_104200;
	check_match = unk_104240;
	update_map_cursor_sprite(map_index, check_match, enabled, direction_byte, current_direction, mask_byte, compare_byte, transition_flag, sprite_ram);
	direction_byte = unk_1041A5_ADDRESS;
	current_direction = unk_1041A4_ADDRESS;
	mask_byte = unk_104059_ADDRESS;
	compare_byte = unk_10405D_ADDRESS;
	transition_flag = unk_10400C_ADDRESS;
	sprite_ram = SPRITE_RAM + 0x180u;
	map_index = 1u;
	enabled = unk_104240;
	check_match = unk_104200;
	update_map_cursor_sprite(map_index, check_match, enabled, direction_byte, current_direction, mask_byte, compare_byte, transition_flag, sprite_ram);
}

/* Updates the map cursor sprite, cycling its direction when the joystick input matches, and triggers a
   transition sound and scroll clear when the cursor reaches a new edge. */
void update_map_cursor_sprite(uint16_t map_index, uint8_t check_match, uint8_t enabled, uint32_t direction_byte, uint32_t current_direction, uint32_t mask_byte, uint32_t compare_byte, uint32_t transition_flag, uint32_t sprite_ram)
{
	uint8_t d6 = 0, d7 = 0, sound_byte = 0;
	uint16_t d5 = 0, x_position = 0, y_position = 0;
	uint32_t a2 = 0, source_data = 0;

	if (enabled == 0u)
	{
		noop_camera_placeholder();
		return;
	}
	if (mem_read8(transition_flag) != 0u)
	{
		d5 = mem_read8(direction_byte) & 3u;
		y_position = (uint16_t)(d5 * 0x48u + 0x94u);
		x_position = 0xB4u;
		source_data = data_05d25c_ADDRESS + (uint16_t)((uint32_t)map_index << 4) + (uint16_t)((uint32_t)d5 << 2);
		write_sprite_entry(y_position, x_position, source_data, sprite_ram);
		init_text_layer_sprites();
		return;
	}
	d6 = mem_read8(mask_byte);
	d7 = (mem_read8(compare_byte) ^ d6) & d6;
	if ((d7 & 0x30u) == 0u)
	{
		switch ((uint16_t)((d7 & 3u) << 2))
		{
		case 0:
		case 12:
			noop_camera_placeholder();
			break;
		case 4:
			cycle_direction_backwards(check_match, direction_byte, current_direction);
			break;
		case 8:
			cycle_direction_forwards(check_match, direction_byte, current_direction);
			break;
		}
		d5 = mem_read8(direction_byte) & 3u;
		y_position = (uint16_t)(d5 * 0x48u + 0x94u);
		x_position = 0xB4u;
		source_data = data_05d25c_ADDRESS + (uint16_t)((uint32_t)map_index << 4) + (uint16_t)((uint32_t)d5 << 2);
		write_sprite_entry(y_position, x_position, source_data, sprite_ram);
		init_text_layer_sprites();
		return;
	}
	sound_byte = (uint8_t)data_05d1ec[mem_read8(direction_byte)];
	queue_or_play_sound(sound_byte, sprite_ram);
	a2 = 0x180000u + (int16_t)((uint32_t)mem_read8(direction_byte) << 8);
	io_write8(a2 + 3u, io_read8(a2 + 3u) | 0x80u);
	mem_write8(transition_flag, 1u);
	if (check_match != 0u)
	{
		if ((uint8_t)(unk_10400A + unk_10400C) < 2u)
			return;
		clear_camera_scroll_flag();
		return;
	}
	clear_camera_scroll_flag();
	if (map_index != 0u)
	{
		if (unk_104200 != 0u)
			return;
		unk_1041A4 = (unk_1041A5 + 2u) & 3u;
		return;
	}
	if (unk_104240 != 0u)
		return;
	unk_1041A5 = (unk_1041A4 + 2u) & 3u;
}

/* Sets up the four sprite text layers for scrolling and loads the digit font pattern data from a lookup
   table. */
void init_text_layer_sprites(void)
{
	uint8_t d5 = 0;
	uint16_t d6 = 0;
	uint32_t a1 = 0, a5 = 0, a6 = 0, d0 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0;

	a1 = SPRITE_RAM;
	d5 = 0u;
	do
	{
		if ((io_read8(a1 + 3u) & 0x80u) == 0u || (unk_104176 & 4u) != 0u)
			io_write8(a1, io_read8(a1) | 0x80u);
		else
			io_write8(a1, io_read8(a1) & 0x7Fu);
		if ((unk_104200 == 0u || d5 != unk_1041A4) && (unk_104240 == 0u || d5 != unk_1041A5))
		{
			io_write8(a1 + 0x19u, io_read8(a1 + 0x19u) & 0xE0u);
			io_write8(a1 + 0x19u, io_read8(a1 + 0x19u) | (d5 + 0xCu));
			d6 = 0x80u;
		}
		else
		{
			io_write8(a1 + 0x19u, io_read8(a1 + 0x19u) & 0xE0u);
			io_write8(a1 + 0x19u, io_read8(a1 + 0x19u) | (d5 + 4u));
			d6 = 0x40u;
		}
		io_write16(a1 + 0x10u, d6);
		io_write16(a1 + 0x14u, d6);
		d5++;
		a1 += 0x100u;
	} while (d5 < 4u);
	d0 = (int16_t)unk_1061AC;
	d0 = 0x3Cu == 0u ? d0 : d0 / 0x3Cu;
	if (0x3Cu == 0u)
		halt_forever();
	a6 = TABLE32(data_05dfe2, (uint32_t)(int16_t)(d0 << 2));
	a5 = mem_read32(a6);
	t1 = a5;
	a5++;
	a6 += 4u;
	mem_write8(t1, mem_read8(a6));
	t2 = a5;
	a5++;
	a6++;
	mem_write8(t2, mem_read8(a6));
	t3 = a5;
	a5++;
	a6++;
	mem_write8(t3, mem_read8(a6));
	t4 = a5;
	a5++;
	a6++;
	mem_write8(t4, mem_read8(a6));
	t5 = a5;
	a5++;
	a6++;
	mem_write8(t5, mem_read8(a6));
	t6 = a5;
	a5++;
	a6++;
	mem_write8(t6, mem_read8(a6));
	t7 = a5;
	a5++;
	a6++;
	mem_write8(t7, mem_read8(a6));
	t8 = a5;
	a6++;
	mem_write8(t8, mem_read8(a6));
	a6++;
	a5 += 0x79u;
	mem_write8(a5, mem_read8(a6));
	a6++;
	a5++;
	mem_write8(a5, mem_read8(a6));
	a6++;
	a5++;
	mem_write8(a5, mem_read8(a6));
	a6++;
	a5++;
	mem_write8(a5, mem_read8(a6));
	a6++;
	a5++;
	mem_write8(a5, mem_read8(a6));
	a6++;
	a5++;
	mem_write8(a5, mem_read8(a6));
	a6++;
	a5++;
	mem_write8(a5, mem_read8(a6));
	mem_write8(a5 + 1u, mem_read8(a6 + 1u));
}

/* Writes a single sprite entry into sprite RAM from source data at the given position, setting
   coordinates and colour attributes. */
uint32_t write_sprite_entry(uint16_t y_position, uint16_t x_position, uint32_t source_data, uint32_t sprite_ram)
{
	io_write8(sprite_ram, mem_read8(source_data));
	source_data++;
	io_write8(sprite_ram + 0x19u, mem_read8(source_data));
	source_data++;
	io_write16(sprite_ram + 4u, mem_read16(source_data));
	io_write16(sprite_ram + 0xCu, y_position);
	io_write16(sprite_ram + 8u, x_position);
	io_write16(sprite_ram + 0x10u, 0x40u);
	io_write16(sprite_ram + 0x14u, 0x40u);
	source_data += 2u;
	noop_camera_placeholder();
	return source_data;
}

/* An empty function that does nothing, likely a stub or placeholder for camera behaviour. */
void noop_camera_placeholder(void)
{
}

/* Plays a sound and decrements the direction byte, wrapping from zero to three, then writes a mapped
   direction to the current-direction byte, repeating until it differs or the match check is off. */
void cycle_direction_backwards(uint8_t check_match, uint32_t direction_byte, uint32_t current_direction)
{
	uint8_t sound_byte = 0;
	uint8_t t1 = 0;

	sound_byte = 0x70u;
	queue_or_play_sound(sound_byte, 0u);
	do
	{
		t1 = mem_read8(direction_byte);
		mem_write8(direction_byte, t1 - 1u);
		if (t1 == 0u)
			mem_write8(direction_byte, 3u);
		if (check_match == 0u)
		{
			mem_write8(current_direction, (mem_read8(direction_byte) + 2u) & 3u);
			return;
		}
	} while (mem_read8(current_direction) == mem_read8(direction_byte));
}

/* Plays a sound and increments the direction byte, wrapping from four to zero, then writes a mapped
   direction to the current-direction byte, repeating until it differs or the match check is off. */
void cycle_direction_forwards(uint8_t check_match, uint32_t direction_byte, uint32_t current_direction)
{
	uint8_t sound_byte = 0;

	sound_byte = 0x70u;
	queue_or_play_sound(sound_byte, 0u);
	do
	{
		mem_write8(direction_byte, mem_read8(direction_byte) + 1u);
		if (mem_read8(direction_byte) >= 4u)
			mem_write8(direction_byte, 0u);
		if (check_match == 0u)
		{
			mem_write8(current_direction, (mem_read8(direction_byte) + 2u) & 3u);
			return;
		}
	} while (mem_read8(current_direction) == mem_read8(direction_byte));
}

/* Resets the camera scroll direction flag to zero. */
void clear_camera_scroll_flag(void)
{
	unk_10400D = 0u;
}

/* Unused: Increments a camera scroll timer and resets a related counter to a fixed value. */
void unreached_05d22c(void)
{
	unk_10400B++;
	unk_10400A = 0x28u;
}

/* Decrements the delay frame counter and clears the companion counter when it reaches one. */
void tick_delay_frame_counter(void)
{
	uint8_t t1 = 0;

	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
		unk_10400D = 0u;
}

/* Fills sprite RAM from a data table in normal mode by calling fill_sprite_row_from_table with fill mode
   zero. */
void fill_sprite_row_normal(uint32_t table_pointer)
{
	uint8_t fill_mode = 0;

	fill_mode = 0u;
	fill_sprite_row_from_table(fill_mode, table_pointer);
}

/* Unused: Fills sprite RAM from a data table in inverted mode by calling fill_sprite_row_from_table with
   fill mode one. */
void unreached_05d2a0(uint32_t table_pointer)
{
	uint8_t fill_mode = 0;

	fill_mode = 0xFFu;
	fill_sprite_row_from_table(fill_mode, table_pointer);
}

/* Reads sprite row definitions from a data table and fills sprite RAM using fill_sprite_row_pair until a
   terminator is reached. */
void fill_sprite_row_from_table(uint8_t fill_mode, uint32_t table_pointer)
{
	uint8_t colour = 0, d4 = 0, y_position = 0;
	uint16_t d6 = 0;
	uint32_t sprite_ram = 0;

	for (;;)
	{
		sprite_ram = mem_read32(table_pointer);
		table_pointer += 4u;
		d4 = (uint8_t)((uint32_t)mem_read16(table_pointer) << 5);
		table_pointer += 2u;
		for (;;)
		{
			d6 = mem_read16(table_pointer);
			table_pointer += 2u;
			if (d6 == 0xFFFFu)
				return;
			if (d6 == 0u)
				break;
			colour = mem_read8(table_pointer - 2u) | d4;
			y_position = mem_read8(table_pointer - 1u);
			sprite_ram = fill_sprite_row_pair(fill_mode, colour, y_position, sprite_ram);
		}
	}
}

/* Writes sprite entries into sprite RAM, either a fixed blank pattern or a coloured pair of cells, and
   advances the pointer by four. */
uint32_t fill_sprite_row_pair(uint8_t fill_mode, uint8_t colour, uint8_t y_position, uint32_t sprite_ram)
{
	if ((uint8_t)fill_mode != 0u)
	{
		mem_write8(sprite_ram, 0u);
		mem_write8(sprite_ram + 1u, 0x10u);
		mem_write8(sprite_ram + 2u, 0u);
		mem_write8(sprite_ram + 3u, 0x10u);
		mem_write8(sprite_ram + 0x80u, 0u);
		mem_write8(sprite_ram + 0x81u, 0x10u);
		mem_write8(sprite_ram + 0x82u, 0u);
		mem_write8(sprite_ram + 0x83u, 0x10u);
		sprite_ram += 4u;
		return sprite_ram;
	}
	mem_write8(sprite_ram, colour);
	mem_write8(sprite_ram + 1u, y_position);
	y_position++;
	mem_write8(sprite_ram + 2u, colour);
	mem_write8(sprite_ram + 3u, y_position);
	y_position += 0xFu;
	mem_write8(sprite_ram + 0x80u, colour);
	mem_write8(sprite_ram + 0x81u, y_position);
	mem_write8(sprite_ram + 0x82u, colour);
	mem_write8(sprite_ram + 0x83u, y_position + 1u);
	sprite_ram += 4u;
	return sprite_ram;
}
