/**
 *    Name:        scenes/bonus_stage.c
 *    Description: the bonus stage
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    09-12-2026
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

	if (jobs_pending == 0u)
	{
		scene_step++;
		entry_list = colour_cycles_010da4_ADDRESS;
		build_palette_lookup_table(entry_list);
		build_current_palette_table();
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x25u);
		io_write8(PRIORITY_5C070B, 0x26u);
		board_output &= 0xFu;
		io_write8(IO_1C0301, board_output);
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
	if (stage_intro_active == 0u)
		scene_step++;
}

/* Loads waveform data, writes a start value into the wave buffer, sets the waveform state flag, and
   initialises the sound sequence counters. */
void start_waveform_sequence(void)
{
	uint16_t value = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	draw_third_score_digit_row(&ignored, &ignored_2, &ignored_3, &ignored_4);
	load_waveform_data();
	if (game_on != 0u)
	{
		value = 0xF43u;
		advance_wave_buffer(value);
		scene_timer = 0x60u;
	}
	else
	{
		value = 0xF49u;
		advance_wave_buffer(value);
		scene_timer = 0u;
		scene_timeout = 0x3840u;
	}
	game_scene++;
	scene_step = 0u;
	scene_substep = 0u;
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
	uint8_t bonus_stage_sound_number = 0, d7 = 0;

	bonus_stage_sound_number = stage_number;
	if (game_on != 0u)
	{
		d7 = (uint8_t)TABLE16(data_00502e, (uint32_t)(int16_t)((uint32_t)(int8_t)bonus_stage_sound_number << 1));
		stage_music = d7;
		queue_or_play_sound(d7, 0u);
		return;
	}
}

/* Stops the bonus stage by clearing the display RAM, disabling wave channels, filling test patterns, and
   resetting the stage and scroll state variables. */
void stop_bonus_stage(void)
{
	clear_all_display_ram();
	game_on = 0u;
	fill_all_test_patterns();
	gameplay_started = 0u;
	players_playing = 0u;
	game_mode = 1u;
	mode_step = (mode_step & 0xFF00u) | 0x7u;
	game_scene = 0u;
	scene_step = 0u;
	scene_substep = 0u;
}

/* Dispatches the bonus stage phase: runs the phase step, increments the frame counter, handles the wave
   state transition, or checks for a wave timeout. */
void run_bonus_stage_phase_dispatch(void)
{
	switch ((uint32_t)(int8_t)scene_step)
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
	switch ((uint32_t)(int8_t)scene_substep)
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

	if (jobs_pending == 0u)
	{
		scene_substep++;
		clear_all_display_ram();
		jobs_pending++;
		value = 7u;
		advance_wave_buffer(value);
	}
}

/* When the first block is not yet done, advances the frame counter, sets layer priorities and scroll
   mode, resets the scroll state, and copies the palette from the first record. */
void setup_first_display_block(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, record = 0;

	if (jobs_pending == 0u)
	{
		scene_substep++;
		scene_subsubstep = 0u;
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x25u);
		io_write8(PRIORITY_5C070B, 0x26u);
		board_output &= 0xFu;
		io_write8(IO_1C0301, board_output);
		init_scroll_state(&ignored, &ignored_2);
		record = palette_record_00e056_ADDRESS;
		copy_palette_from_record(record, &ignored_3, &ignored_4, &ignored_5);
	}
}

/* Dispatches the current wave state step and then updates the scroll accumulators and active sprite
   objects. */
void run_wave_state_step(void)
{
	uint8_t player_input_mask = 0, sound_byte = 0;

	if (boss_helper_count != 0u)
	{
		player_input_mask = 0x10u;
		if ((p1_controls & 0x10u) != 0u || (p2_controls & player_input_mask) != 0u || (p3_controls & player_input_mask) != 0u || (p4_controls & player_input_mask) != 0u)
		{
			sound_byte = 0u;
			play_sound_if_enabled(sound_byte, 0u);
			scene_substep++;
			return;
		}
	}
	switch ((uint32_t)(int8_t)scene_subsubstep)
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

	scene_substep++;
	jobs_pending++;
	value = 7u;
	advance_wave_buffer(value);
	clear_all_display_ram();
}

/* When the first block is not yet done, advances the frame counter, resets a counter, sets layer
   priorities and scroll mode, resets the scroll state, and copies the palette from the second record. */
void setup_second_display_block(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, record = 0;

	if (jobs_pending == 0u)
	{
		scene_substep++;
		screen_flash_timer = 0u;
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x25u);
		io_write8(PRIORITY_5C070B, 0x26u);
		board_output &= 0xFu;
		io_write8(IO_1C0301, board_output);
		init_scroll_state(&ignored, &ignored_2);
		record = palette_record_00d1aa_ADDRESS;
		copy_palette_from_record(record, &ignored_3, &ignored_4, &ignored_5);
	}
}

/* Increments the global frame counter and clears the eight following state bytes to zero. */
void reset_frame_and_clear_state(void)
{
	scene_step++;
	step_timer = 0u;
	scene_substep = 0u;
	substep_timer = 0u;
	scene_subsubstep = 0u;
	subsubstep_timer = 0u;
	scene_minor_step = 0u;
	minor_step_timer = 0u;
	scene_last_step = 0u;
}

/* Increments the global frame counter by one. */
void increment_frame_counter_four(void)
{
	scene_step++;
}

/* Resets the wave counters and queues a sound when the wave has not started, otherwise restarts the wave
   buffer and queues the next sound command. */
void handle_wave_state_transition(void)
{
	uint8_t sound_byte = 0;
	uint16_t value = 0;
	uint32_t ignored = 0;

	if (power_on_shown == 0u)
	{
		sound_byte = 0u;
		queue_or_play_sound(sound_byte, 0u);
		stage_number = 0u;
		round_marker = 0u;
		bounty_index = 0u;
		players_entering = players_playing;
		status_advanced = 0u;
		game_scene = 2u;
		scene_step = 0u;
		scene_substep = 0u;
		scene_subsubstep = 0u;
		scene_minor_step = 0u;
		return;
	}
	if (second_loop == 0u)
	{
		second_loop = 8u;
		sound_byte = 0u;
		queue_or_play_sound(sound_byte, 0u);
		stage_number = 0u;
		round_marker = 0u;
		bounty_index = 0u;
		players_entering = players_playing;
		status_advanced = 0u;
		game_scene = 2u;
		scene_step = 0u;
		scene_substep = 0u;
		scene_subsubstep = 0u;
		scene_minor_step = 0u;
		return;
	}
	sound_byte = 0u;
	queue_or_play_sound(sound_byte, 0u);
	players_dying = 0u;
	p1_lives = 0u;
	p2_lives = 0u;
	p3_lives = 0u;
	p4_lives = 0u;
	players_in_game = 0u;
	value = 0xF41u;
	advance_wave_buffer(value);
	scene_timer = 0xF0u;
	scene_step++;
	sound_byte = 0x86u;
	queue_or_play_sound(sound_byte, ignored);
}

/* Checks if player buttons are pressed or a timer has expired; when the timer reaches one or a button is
   pressed, it resets the wave state variables and queues a sound command. */
void check_wave_timeout(void)
{
	uint8_t sound_byte = 0;
	uint32_t input_flags = 0, player3_flags = 0;
	uint8_t wave_countdown = 0;

	if (jobs_pending != 0u)
		return;
	update_player23_input_flags(&input_flags, &player3_flags);
	if ((uint8_t)((probe_y_0_15 & 0xFFu) | input_flags | player3_flags | (probe_tile_kind_0_15 & 0xFFu)) == 0u)
	{
		wave_countdown = scene_timer;
		scene_timer = wave_countdown - 1u;
		if (wave_countdown != 1u)
			return;
	}
	game_scene = 7u;
	scene_step = 6u;
	scene_substep = 0u;
	sound_byte = 0u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Sets up the bonus stage scene: plays a sound, fills the sprite rows, copies the palette, sets the
   layer priorities, clears sprite RAM and initialises the text layers. */
void init_bonus_stage_scene(void)
{
	uint8_t sound_byte = 0, sprite_priority = 0;
	uint16_t count = 0, source_offset = 0, x_position = 0;
	uint32_t ignored = 0, ignored_3 = 0, ignored_4 = 0, object = 0, record = 0, source_data = 0, sprite_row_base = 0, table_pointer = 0;
	uint16_t rows_left = 0;

	sound_byte = 0x98u;
	queue_or_play_sound(sound_byte, 0u);
	table_pointer = data_05df9a_ADDRESS;
	fill_sprite_row_normal(table_pointer);
	bonus_stage_timer = 0x4B0;
	p1_character = 0u;
	p2_character = 1u;
	p3_character = 2u;
	p4_character = 3u;
	record = palette_record_00dcce_ADDRESS;
	copy_palette_from_record(record, &ignored, &ignored_3, &ignored_4);
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x25u);
	scene_minor_step = 1u;
	substep_timer = 0u;
	subsubstep_timer = 0u;
	scene_subsubstep++;
	sprite_priority = 0u;
	object = SPRITE_RAM;
	do
	{
		OBJECT(object)->sprite_priority = sprite_priority;
		object += 0x80u;
		sprite_priority++;
	} while (sprite_priority < 0x80u);
	sprite_row_base = 0x180000u;
	source_data = data_05d24c_ADDRESS;
	source_offset = 0x94u;
	x_position = 0x68u;
	count = 3u;
	do
	{
		source_data = write_sprite_entry(source_offset, x_position, source_data, sprite_row_base);
		source_offset += 0x48u;
		sprite_row_base += 0x100u;
		rows_left = count - 1u;
		count = rows_left;
	} while (rows_left != 0xFFFFu);
	init_text_layer_sprites();
}

/* Decrements a countdown and, when it reaches one, clears the camera scroll flag; otherwise updates the
   two map cursor sprites. */
void update_map_cursors(void)
{
	uint8_t check_match = 0, enabled = 0;
	uint16_t map_index = 0;
	uint32_t compare_byte = 0, current_direction = 0, direction_byte = 0, mask_byte = 0, sprite_ram = 0, transition_flag = 0;
	uint16_t map_countdown = 0;

	map_countdown = bonus_stage_timer;
	bonus_stage_timer = map_countdown - 1u;
	if (map_countdown == 1u)
	{
		clear_camera_scroll_flag();
		return;
	}
	direction_byte = p1_character_ADDRESS;
	current_direction = p2_character_ADDRESS;
	mask_byte = p1_controls_ADDRESS;
	compare_byte = p1_controls_last_ADDRESS;
	transition_flag = substep_timer_ADDRESS;
	sprite_ram = SPRITE_RAM + 0x80u;
	map_index = 0u;
	enabled = p1_lives;
	check_match = p2_lives;
	update_map_cursor_sprite(map_index, check_match, enabled, direction_byte, current_direction, mask_byte, compare_byte, transition_flag, sprite_ram);
	direction_byte = p2_character_ADDRESS;
	current_direction = p1_character_ADDRESS;
	mask_byte = p2_controls_ADDRESS;
	compare_byte = p2_controls_last_ADDRESS;
	transition_flag = subsubstep_timer_ADDRESS;
	sprite_ram = SPRITE_RAM + 0x180u;
	map_index = 1u;
	enabled = p2_lives;
	check_match = p1_lives;
	update_map_cursor_sprite(map_index, check_match, enabled, direction_byte, current_direction, mask_byte, compare_byte, transition_flag, sprite_ram);
}

/* Updates the map cursor sprite, cycling its direction when the joystick input matches, and triggers a
   transition sound and scroll clear when the cursor reaches a new edge. */
void update_map_cursor_sprite(uint16_t map_index, uint8_t check_match, uint8_t enabled, uint32_t direction_byte, uint32_t current_direction, uint32_t mask_byte, uint32_t compare_byte, uint32_t transition_flag, uint32_t sprite_ram)
{
	uint8_t input_mask = 0, pressed_direction = 0, sound_byte = 0;
	uint16_t cursor_direction = 0, x_position = 0, y_position = 0;
	uint32_t object = 0, source_data = 0;

	if (enabled == 0u)
	{
		noop_camera_placeholder();
		return;
	}
	if (mem_read8(transition_flag) != 0u)
	{
		cursor_direction = mem_read8(direction_byte) & 3u;
		y_position = (uint16_t)(cursor_direction * 0x48u + 0x94u);
		x_position = 0xB4u;
		source_data = data_05d25c_ADDRESS + (uint16_t)((uint32_t)map_index << 4) + (uint16_t)((uint32_t)cursor_direction << 2);
		write_sprite_entry(y_position, x_position, source_data, sprite_ram);
		init_text_layer_sprites();
		return;
	}
	input_mask = mem_read8(mask_byte);
	pressed_direction = (mem_read8(compare_byte) ^ input_mask) & input_mask;
	if ((pressed_direction & 0x30u) == 0u)
	{
		switch ((uint16_t)((pressed_direction & 3u) << 2))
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
		cursor_direction = mem_read8(direction_byte) & 3u;
		y_position = (uint16_t)(cursor_direction * 0x48u + 0x94u);
		x_position = 0xB4u;
		source_data = data_05d25c_ADDRESS + (uint16_t)((uint32_t)map_index << 4) + (uint16_t)((uint32_t)cursor_direction << 2);
		write_sprite_entry(y_position, x_position, source_data, sprite_ram);
		init_text_layer_sprites();
		return;
	}
	sound_byte = (uint8_t)data_05d1ec[mem_read8(direction_byte)];
	queue_or_play_sound(sound_byte, sprite_ram);
	object = 0x180000u + (int16_t)((uint32_t)mem_read8(direction_byte) << 8);
	OBJECT(object)->contact_mask |= 0x80u;
	mem_write8(transition_flag, 1u);
	if (check_match != 0u)
	{
		if ((uint8_t)(substep_timer + subsubstep_timer) < 2u)
			return;
		clear_camera_scroll_flag();
		return;
	}
	clear_camera_scroll_flag();
	if (map_index != 0u)
	{
		if (p1_lives != 0u)
			return;
		p1_character = (p2_character + 2u) & 3u;
		return;
	}
	if (p2_lives != 0u)
		return;
	p2_character = (p1_character + 2u) & 3u;
}

/* Sets up the four sprite text layers for scrolling and loads the digit font pattern data from a lookup
   table. */
void init_text_layer_sprites(void)
{
	uint8_t layer_slot_index = 0;
	uint16_t layer_colour = 0;
	uint32_t digit_font_source_cursor = 0, digit_font_write_cursor = 0, object = 0, scaled_stage_number = 0;
	uint32_t digit_pattern_byte = 0, digit_pattern_byte_1 = 0, digit_pattern_byte_2 = 0, digit_pattern_byte_3 = 0, digit_pattern_byte_4 = 0, digit_pattern_byte_5 = 0, digit_pattern_byte_6 = 0, digit_pattern_byte_7 = 0;

	object = SPRITE_RAM;
	layer_slot_index = 0u;
	do
	{
		if ((OBJECT(object)->contact_mask & 0x80u) == 0u || (vblank_count & 4u) != 0u)
			OBJECT(object)->sprite_flags |= 0x80u;
		else
			OBJECT(object)->sprite_flags &= 0x7Fu;
		if ((p1_lives == 0u || layer_slot_index != p1_character) && (p2_lives == 0u || layer_slot_index != p2_character))
		{
			OBJECT(object)->colour &= 0xE0u;
			OBJECT(object)->colour |= layer_slot_index + 0xCu;
			layer_colour = 0x80u;
		}
		else
		{
			OBJECT(object)->colour &= 0xE0u;
			OBJECT(object)->colour |= layer_slot_index + 4u;
			layer_colour = 0x40u;
		}
		OBJECT(object)->sprite_zoom_y = layer_colour;
		OBJECT(object)->sprite_zoom_x = layer_colour;
		layer_slot_index++;
		object += 0x100u;
	} while (layer_slot_index < 4u);
	scaled_stage_number = bonus_stage_timer;
	scaled_stage_number = 0x3Cu == 0u ? scaled_stage_number : scaled_stage_number / 0x3Cu;
	if (0x3Cu == 0u)
		halt_forever();
	digit_font_source_cursor = TABLE32(data_05dfe2, (uint32_t)(int16_t)(scaled_stage_number << 2));
	digit_font_write_cursor = mem_read32(digit_font_source_cursor);
	digit_pattern_byte = digit_font_write_cursor;
	digit_font_write_cursor++;
	digit_font_source_cursor += 4u;
	mem_write8(digit_pattern_byte, mem_read8(digit_font_source_cursor));
	digit_pattern_byte_1 = digit_font_write_cursor;
	digit_font_write_cursor++;
	digit_font_source_cursor++;
	mem_write8(digit_pattern_byte_1, mem_read8(digit_font_source_cursor));
	digit_pattern_byte_2 = digit_font_write_cursor;
	digit_font_write_cursor++;
	digit_font_source_cursor++;
	mem_write8(digit_pattern_byte_2, mem_read8(digit_font_source_cursor));
	digit_pattern_byte_3 = digit_font_write_cursor;
	digit_font_write_cursor++;
	digit_font_source_cursor++;
	mem_write8(digit_pattern_byte_3, mem_read8(digit_font_source_cursor));
	digit_pattern_byte_4 = digit_font_write_cursor;
	digit_font_write_cursor++;
	digit_font_source_cursor++;
	mem_write8(digit_pattern_byte_4, mem_read8(digit_font_source_cursor));
	digit_pattern_byte_5 = digit_font_write_cursor;
	digit_font_write_cursor++;
	digit_font_source_cursor++;
	mem_write8(digit_pattern_byte_5, mem_read8(digit_font_source_cursor));
	digit_pattern_byte_6 = digit_font_write_cursor;
	digit_font_write_cursor++;
	digit_font_source_cursor++;
	mem_write8(digit_pattern_byte_6, mem_read8(digit_font_source_cursor));
	digit_pattern_byte_7 = digit_font_write_cursor;
	digit_font_source_cursor++;
	mem_write8(digit_pattern_byte_7, mem_read8(digit_font_source_cursor));
	digit_font_source_cursor++;
	digit_font_write_cursor += 0x79u;
	mem_write8(digit_font_write_cursor, mem_read8(digit_font_source_cursor));
	digit_font_source_cursor++;
	digit_font_write_cursor++;
	mem_write8(digit_font_write_cursor, mem_read8(digit_font_source_cursor));
	digit_font_source_cursor++;
	digit_font_write_cursor++;
	mem_write8(digit_font_write_cursor, mem_read8(digit_font_source_cursor));
	digit_font_source_cursor++;
	digit_font_write_cursor++;
	mem_write8(digit_font_write_cursor, mem_read8(digit_font_source_cursor));
	digit_font_source_cursor++;
	digit_font_write_cursor++;
	mem_write8(digit_font_write_cursor, mem_read8(digit_font_source_cursor));
	digit_font_source_cursor++;
	digit_font_write_cursor++;
	mem_write8(digit_font_write_cursor, mem_read8(digit_font_source_cursor));
	digit_font_source_cursor++;
	digit_font_write_cursor++;
	mem_write8(digit_font_write_cursor, mem_read8(digit_font_source_cursor));
	mem_write8(digit_font_write_cursor + 1u, mem_read8(digit_font_source_cursor + 1u));
}

/* Writes a single sprite entry into sprite RAM from source data at the given position, setting
   coordinates and colour attributes. */
uint32_t write_sprite_entry(uint16_t y_position, uint16_t x_position, uint32_t source_data, uint32_t sprite_ram)
{
	OBJECT(sprite_ram)->sprite_flags = mem_read8(source_data);
	source_data++;
	OBJECT(sprite_ram)->colour = mem_read8(source_data);
	source_data++;
	OBJECT(sprite_ram)->sprite_code = mem_read16(source_data);
	OBJECT(sprite_ram)->sprite_x = y_position;
	OBJECT(sprite_ram)->sprite_y = x_position;
	OBJECT(sprite_ram)->sprite_zoom_y = 0x40u;
	OBJECT(sprite_ram)->sprite_zoom_x = 0x40u;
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
	uint8_t raw_direction_byte = 0;

	sound_byte = 0x70u;
	queue_or_play_sound(sound_byte, 0u);
	do
	{
		raw_direction_byte = mem_read8(direction_byte);
		mem_write8(direction_byte, raw_direction_byte - 1u);
		if (raw_direction_byte == 0u)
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
	scene_minor_step = 0u;
}

/* Unused: Increments a camera scroll timer and resets a related counter to a fixed value. */
void unreached_05d22c(void)
{
	scene_subsubstep++;
	substep_timer = 0x28u;
}

/* Decrements the delay frame counter and clears the companion counter when it reaches one. */
void tick_delay_frame_counter(void)
{
	uint8_t current_delay_frame = 0;

	current_delay_frame = substep_timer;
	substep_timer = current_delay_frame - 1u;
	if (current_delay_frame == 1u)
		scene_minor_step = 0u;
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
	uint8_t colour = 0, colour_high_bits = 0, y_position = 0;
	uint16_t sprite_row_terminator = 0;
	uint32_t sprite_ram = 0;

	for (;;)
	{
		sprite_ram = mem_read32(table_pointer);
		table_pointer += 4u;
		colour_high_bits = (uint8_t)((uint32_t)mem_read16(table_pointer) << 5);
		table_pointer += 2u;
		for (;;)
		{
			sprite_row_terminator = mem_read16(table_pointer);
			table_pointer += 2u;
			if (sprite_row_terminator == 0xFFFFu)
				return;
			if (sprite_row_terminator == 0u)
				break;
			colour = mem_read8(table_pointer - 2u) | colour_high_bits;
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
