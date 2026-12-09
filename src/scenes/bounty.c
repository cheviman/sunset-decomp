/**
 *    Name:        scenes/bounty.c
 *    Description: the WANTED posters and the bounty's tally between stages
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    09-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Stops the waveform sequence by writing a stop value into the wave buffer and resetting the sequence
   counter, but only when the sequence is not already stopped. */
void stop_waveform_sequence(void)
{
	uint16_t value = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	if (jobs_pending == 0u)
	{
		value = 0x600u;
		advance_wave_buffer(value);
		draw_third_score_digit_row(&ignored, &ignored_2, &ignored_3, &ignored_4);
		game_scene = 5u;
		scene_step = 0u;
	}
}

/* Advances each of the four wave channels whose enable bit is set in the wave channel mask. */
void tick_wave_channels(void)
{
	uint32_t channel = 0;

	if (game_on == 0u)
		return;
	if ((players_playing & 1u) != 0u)
	{
		channel = p1_lives_ADDRESS;
		advance_wave_channel(channel);
	}
	if ((players_playing & 2u) != 0u)
	{
		channel = p2_lives_ADDRESS;
		advance_wave_channel(channel);
	}
	if ((players_playing & 4u) != 0u)
	{
		channel = p3_lives_ADDRESS;
		advance_wave_channel(channel);
	}
	if ((players_playing & 8u) != 0u)
	{
		channel = p4_lives_ADDRESS;
		advance_wave_channel(channel);
	}
}

/* Advances the wave channel's step counter and sample pointer, plays the channel's step sound when the
   counter wraps, and reloads the sample pointer from the current wave table. */
void advance_wave_channel(uint32_t channel)
{
	uint32_t carry = 0;
	uint8_t d7 = 0, sound_byte = 0, step_counter_byte = 0;

	if (mem_read8(channel + 0xAu) >= 2u || mem_read32(channel + 6u) < mem_read32(channel + 2u))
		return;
	step_counter_byte = mem_read8(channel);
	carry = (uint8_t)(step_counter_byte + 1u) < step_counter_byte;
	step_counter_byte++;
	if (carry == 0u)
	{
		mem_write8(channel, step_counter_byte);
		sound_byte = 0x6Eu;
		queue_or_play_sound(sound_byte, 0u);
	}
	d7 = mem_read8(channel + 0xAu);
	carry = (uint8_t)(d7 + 1u) < d7;
	d7++;
	if (carry == 0u)
		mem_write8(channel + 0xAu, d7);
	mem_write32(channel + 2u, (((uint32_t)further_extend_top << 24u) | ((uint32_t)further_extend_high << 16u) | ((uint32_t)further_extend_mid << 8u) | further_extend_low));
}

/* Unused: Adds a four-digit BCD value to a five-digit BCD number stored in memory at the given address,
   propagating the carry into a fifth digit. */
void unreached_005818(uint32_t bcd_number)
{
	uint32_t carry = 0, extend = 0;
	uint32_t bcd_digit_address = 0;
	uint8_t least_significant_digit = 0, ones_digit_bcd = 0, ones_digit_sum = 0, second_least_significant_digit = 0, tens_digit_bcd = 0, tens_digit_sum = 0, third_least_significant_digit = 0, hundreds_digit_bcd = 0, hundreds_digit_sum = 0, most_significant_digit = 0, fifth_digit_bcd = 0;

	extend = 0u;
	least_significant_digit = further_extend_low;
	bcd_digit_address = bcd_number + 5u;
	ones_digit_bcd = mem_read8(bcd_digit_address);
	ones_digit_sum = m68k_abcd(ones_digit_bcd, least_significant_digit, extend);
	carry = m68k_abcd_cy(ones_digit_bcd, least_significant_digit, extend);
	extend = carry;
	mem_write8(bcd_digit_address, ones_digit_sum);
	second_least_significant_digit = further_extend_mid;
	bcd_digit_address--;
	tens_digit_bcd = mem_read8(bcd_digit_address);
	tens_digit_sum = m68k_abcd(tens_digit_bcd, second_least_significant_digit, extend);
	carry = m68k_abcd_cy(tens_digit_bcd, second_least_significant_digit, extend);
	extend = carry;
	mem_write8(bcd_digit_address, tens_digit_sum);
	third_least_significant_digit = further_extend_high;
	bcd_digit_address--;
	hundreds_digit_bcd = mem_read8(bcd_digit_address);
	hundreds_digit_sum = m68k_abcd(hundreds_digit_bcd, third_least_significant_digit, extend);
	carry = m68k_abcd_cy(hundreds_digit_bcd, third_least_significant_digit, extend);
	extend = carry;
	mem_write8(bcd_digit_address, hundreds_digit_sum);
	most_significant_digit = further_extend_top;
	bcd_digit_address--;
	fifth_digit_bcd = mem_read8(bcd_digit_address);
	carry = m68k_abcd_cy(fifth_digit_bcd, most_significant_digit, extend);
	mem_write8(bcd_digit_address, m68k_abcd(fifth_digit_bcd, most_significant_digit, extend));
	if (carry)
		mem_write32(bcd_digit_address, 0xFFFFFFFFu);
}

/* Processes the display list and player joins, then dispatches the bounty screen state to the sound
   effect sequence, title display, or wave sequence. */
void update_bounty_screen_state(uint32_t player_flags, uint32_t display_state, uint32_t high_score_table, uint32_t score_slot_count, uint32_t extra)
{
	score_slot_count = process_display_list(score_slot_count);
	propagate_pending_flag();
	process_player_joins(&player_flags, &display_state, &score_slot_count, &extra);
	switch ((uint32_t)(int8_t)scene_step)
	{
	case 0:
		start_sound_effect_sequence();
		return;
	case 1:
		dispatch_event_handler(player_flags, display_state, high_score_table, score_slot_count, extra);
		return;
	case 2:
		start_wave_sequence();
		return;
	}
}

/* Loads waveform data, plays sound command zero, and initialises the sound effect sequence counters;
   when the active flag is set it only advances the sub-counter. */
void start_sound_effect_sequence(void)
{
	uint8_t sound_byte = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	draw_third_score_digit_row(&ignored, &ignored_2, &ignored_3, &ignored_4);
	sound_byte = 0u;
	queue_or_play_sound(sound_byte, 0u);
	if (game_on != 0u)
	{
		scene_step++;
		scene_substep = 0u;
		scene_subsubstep = 0u;
		scene_minor_step = 0u;
		return;
	}
	game_scene = 8u;
	scene_step = 0u;
	scene_substep = 0u;
	scene_subsubstep = 0u;
	scene_minor_step = 0u;
}

/* Sets the wave sequence to the next stage entry or to the end, plays the start sound, and resets the
   wave display state. */
void start_wave_sequence(void)
{
	uint8_t sound_byte = 0;

	eeprom_port_latch |= 0x10u;
	io_write8(IO_1C0201, eeprom_port_latch);
	io_write8(PRIORITY_5C070D, 0x32u);
	sound_byte = 0u;
	queue_or_play_sound(sound_byte, 0u);
	if (game_on != 0u)
	{
		stage_number++;
		if (stage_number == 8u)
		{
			game_scene = 8u;
			scene_step = 0u;
			scene_substep = 0u;
			scene_subsubstep = 0u;
			scene_minor_step = 0u;
			return;
		}
		players_entering = players_playing;
		status_advanced = 0u;
		game_scene = 2u;
		scene_step = 0u;
		scene_substep = 0u;
		scene_subsubstep = 0u;
		scene_minor_step = 0u;
		return;
	}
	game_scene = 8u;
	scene_step = 0u;
	scene_substep = 0u;
	scene_subsubstep = 0u;
	scene_minor_step = 0u;
}

/* Processes the display list, checks player joins, and advances the wave display. */
void begin_wave_display(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	process_display_list(0u);
	draw_third_score_digit_row(&ignored, &ignored_2, &ignored_3, &ignored_4);
	process_player_joins(&ignored_5, &ignored_6, &ignored, &ignored_2);
	switch ((uint32_t)(int8_t)scene_step)
	{
	case 0:
		break;
	}
	advance_wave_display();
}

/* Resets the wave display layer, plays the advance sound, and moves the wave sequence forward or ends it
   when the two-player flag is clear. */
void advance_wave_display(void)
{
	uint8_t sound_byte = 0;

	screen_flash_timer = 0u;
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x25u);
	status_advanced = 1u;
	sound_byte = 0u;
	queue_or_play_sound(sound_byte, 0u);
	if (game_on != 0u)
	{
		status_screen_shown = 1u;
		game_scene++;
		scene_step = 0u;
		return;
	}
	players_dying = 0u;
	game_scene = 8u;
	scene_step = 0u;
	scene_substep = 0u;
	scene_subsubstep = 0u;
	scene_minor_step = 0u;
}

/* Dispatches to one of ten wave main-phase handlers based on the current phase counter, covering display
   steps, countdowns, frame state, and stopping the bonus stage. */
void dispatch_wave_main_phase(void)
{
	switch ((uint32_t)(int8_t)scene_step)
	{
	case 0:
		step_wave_display();
		return;
	case 1:
		reset_wave_display();
		return;
	case 2:
		dispatch_wave_secondary_phase();
		return;
	case 3:
		update_wave_idle();
		return;
	case 4:
		tick_wave_countdown();
		return;
	case 5:
		increment_frame_counter_two();
		return;
	case 6:
		increment_frame_counter_three();
		return;
	case 7:
		reset_frame_counter_and_clear_state();
		return;
	case 8:
		dispatch_wave_frame_state();
		return;
	case 9:
		stop_bonus_stage();
		return;
	}
}

/* Processes display text entries, checks player joins, increments the wave step counter, and advances
   the wave buffer with a fixed value. */
void step_wave_display(void)
{
	uint16_t value = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	process_display_text_entries();
	process_player_joins(&ignored, &ignored_2, &ignored_3, &ignored_4);
	draw_third_score_digit_row(&ignored_3, &ignored_4, &ignored_5, &ignored_6);
	scene_step++;
	value = 0xFC3u;
	advance_wave_buffer(value);
}

/* Processes display text entries and player joins; when the wave flag is clear it resets all wave state
   variables, otherwise it reinitialises the wave display and advances the step counter. */
void reset_wave_display(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	process_display_text_entries();
	process_player_joins(&ignored, &ignored_2, &ignored_3, &ignored_4);
	draw_third_score_digit_row(&ignored_3, &ignored_4, &ignored_5, &ignored_6);
	if (game_on == 0u)
	{
		players_dying = 0u;
		game_scene = 8u;
		scene_step = 0u;
		scene_substep = 0u;
		scene_subsubstep = 0u;
		scene_minor_step = 0u;
		return;
	}
	scene_timer = 0x14u;
	step_timer = 0u;
	substep_timer = 0u;
	subsubstep_timer = 0x50u;
	board_output |= 0x70u;
	io_write8(IO_1C0301, board_output);
	clear_text_area();
	scene_step++;
	scene_substep = 0u;
}

/* Dispatches to one of two wave secondary-phase handlers based on the subphase counter: finishing the
   wave display or initializing the wave sequence. */
void dispatch_wave_secondary_phase(void)
{
	switch ((uint32_t)(int8_t)scene_substep)
	{
	case 0:
		finish_wave_display();
		return;
	case 1:
		initialize_wave_sequence();
		return;
	}
}

/* Processes display text entries and player joins, manages layer priority and scroll, counts down a
   timer, then clears video and sprite RAM and advances the wave buffer. */
void finish_wave_display(void)
{
	uint8_t flash_priority_flag = 0, sound_byte = 0;
	uint16_t value = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;
	uint8_t flash_flag_copy = 0, remaining_flash_ticks = 0;

	process_display_text_entries();
	process_player_joins(&ignored, &ignored_2, &ignored_3, &ignored_4);
	draw_third_score_digit_row(&ignored_3, &ignored_4, &ignored_5, &ignored_6);
	if (screen_flash_timer == 0u)
	{
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x25u);
	}
	else
	{
		screen_flash_timer--;
		flash_flag_copy = flash_priority_flag;
		if (0u != 0u)
		{
			io_write8(PRIORITY_5C0713, 4u);
			io_write8(PRIORITY_5C0715, 0x25u);
		}
		else
		{
			io_write8(PRIORITY_5C0713, 0xCu);
			io_write8(PRIORITY_5C0715, 0x36u);
		}
	}
	if ((vblank_count & 0x3Fu) == 0u)
		screen_flash_timer = 2u;
	if (subsubstep_timer != 0u)
	{
		remaining_flash_ticks = subsubstep_timer;
		subsubstep_timer = remaining_flash_ticks - 1u;
		if (remaining_flash_ticks == 1u)
		{
			sound_byte = 0x85u;
			queue_or_play_sound(sound_byte, 0u);
		}
	}
	if (players_playing != 0u)
	{
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x25u);
		board_output &= 0x8Fu;
		io_write8(IO_1C0301, board_output);
		status_screen_shown = 0u;
		scene_timer = 0u;
		step_timer = 0u;
		substep_timer = 0u;
		subsubstep_timer = 0u;
		screen_flash_timer = 0u;
		jobs_pending++;
		value = 1u;
		advance_wave_buffer(value);
		sound_byte = 0u;
		queue_or_play_sound(sound_byte, ignored_7);
		game_scene = 7u;
		scene_step = 2u;
		scene_substep = 1u;
		return;
	}
	if (players_continuing != 0u)
		return;
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x25u);
	board_output &= 0x8Fu;
	io_write8(IO_1C0301, board_output);
	scene_step++;
	scene_substep = 0u;
	status_screen_shown = 0u;
	scene_timer = 0u;
	step_timer = 0u;
	substep_timer = 0u;
	subsubstep_timer = 0u;
	screen_flash_timer = 0u;
	sound_byte = 0u;
	queue_or_play_sound(sound_byte, ignored_7);
	fill_sprite_ram_zeros();
	clear_main_video_ram();
	clear_sprite_ram_pattern();
	value = 0x200u;
	advance_wave_buffer(value);
	jobs_pending++;
	value = 7u;
	advance_wave_buffer(value);
}

/* Processes display text entries, then writes initial wave buffer values, resets wave state variables,
   and optionally plays a sound before setting the frame state to wave mode. */
void initialize_wave_sequence(void)
{
	uint8_t sound_byte = 0;
	uint16_t value = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t stage_music_id = 0;

	process_display_text_entries();
	if (jobs_pending != 0u)
		return;
	value = 0x200u;
	advance_wave_buffer(value);
	players_dying = 0u;
	value = 0x601u;
	advance_wave_buffer(value);
	draw_third_score_digit_row(&ignored, &ignored_2, &ignored_3, &ignored_4);
	round_flags &= ~3u;
	boss_defeated = 0u;
	boss_death_cleanup = 0u;
	stage_music_id = stage_music;
	sound_byte = stage_music_id;
	if (stage_music_id != 0u)
		queue_or_play_sound(sound_byte, 0u);
	game_scene = 4u;
	scene_step = 0u;
	scene_substep = 0u;
}

/* Processes display text entries and, when the wave is idle, resets the wave state and plays a sound
   command. */
void update_wave_idle(void)
{
	uint8_t sound_byte = 0;
	uint16_t value = 0;

	process_display_text_entries();
	if (jobs_pending == 0u)
	{
		board_output &= 0x8Fu;
		io_write8(IO_1C0301, board_output);
		scene_timer = 0xF0u;
		value = 0xF41u;
		advance_wave_buffer(value);
		players_dying = 0u;
		scene_step++;
		sound_byte = 0x86u;
		queue_or_play_sound(sound_byte, 0u);
	}
}

/* Processes display text entries and player inputs, then ticks the wave timer and plays a sound when the
   timer expires or a button is pressed. */
void tick_wave_countdown(void)
{
	uint8_t sound_byte = 0;
	uint32_t input_flags = 0, player3_flags = 0;
	uint8_t countdown_ticks_remaining = 0;

	process_display_text_entries();
	update_player23_input_flags(&input_flags, &player3_flags);
	if ((uint8_t)((probe_y_0_15 & 0xFFu) | input_flags | player3_flags | (probe_tile_kind_0_15 & 0xFFu)) == 0u)
	{
		countdown_ticks_remaining = scene_timer;
		scene_timer = countdown_ticks_remaining - 1u;
		if (countdown_ticks_remaining == 1u)
		{
			scene_step++;
			sound_byte = 0u;
			queue_or_play_sound(sound_byte, 0u);
		}
		return;
	}
	scene_step++;
	sound_byte = 0u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Increments the global frame counter by one. */
void increment_frame_counter_two(void)
{
	scene_step++;
}

/* Increments the global frame counter by one. */
void increment_frame_counter_three(void)
{
	scene_step++;
}

/* Increments the global frame counter and clears the eight following state bytes to zero. */
void reset_frame_counter_and_clear_state(void)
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

/* Updates scroll layer values then dispatches to the wave state handler or a secondary routine based on
   the current frame state. */
void dispatch_wave_frame_state(void)
{
	update_scroll_layer_values(0u);
	skip_score_screen_step();
	switch ((uint32_t)(int8_t)scene_substep)
	{
	case 0:
		handle_wave_state();
		return;
	case 1:
		refresh_score_screen();
		return;
	}
}

/* Calls the empty handler then dispatches to one of four wave display state handlers based on the
   current state counter, covering initialization, display steps, frame substates, and screen phases. */
void dispatch_wave_display_state(uint32_t extra_one, uint32_t extra_two, uint32_t extra_three, uint32_t extra_four)
{
	skip_score_screen_step();
	switch ((uint32_t)(int8_t)scene_subsubstep)
	{
	case 0:
		dispatch_wave_display(extra_one, extra_two, extra_three, extra_four);
		return;
	case 1:
		advance_wave_display_step(extra_one, extra_two, extra_three, extra_four);
		return;
	case 2:
		advance_wave_frame_substate(extra_one, extra_two, extra_three, extra_four);
		return;
	case 3:
		dispatch_screen_phase();
		return;
	}
}

/* Dispatches to the correct wave-display handler based on the current wave state, advancing blocks,
   setting up display, checking countdown, or starting and ticking the wave sequence. */
void dispatch_wave_display(uint32_t flags, uint32_t extra_one, uint32_t extra_two, uint32_t sound_number)
{
	switch ((uint32_t)(int8_t)scene_minor_step)
	{
	case 0:
		advance_score_block();
		return;
	case 1:
		setup_fourth_display_block();
		return;
	case 2:
		check_wave_countdown();
		return;
	case 3:
		start_wave_display_sequence(flags, extra_one, extra_two, sound_number);
		return;
	case 4:
		tick_wave_display_timer(flags, extra_one, extra_two, sound_number);
		return;
	}
}

/* Marks the first block as done, pushes a wave-buffer marker, clears all display RAM, and increments two
   counters. */
void advance_score_block(void)
{
	uint16_t value = 0;

	jobs_pending++;
	value = 7u;
	advance_wave_buffer(value);
	clear_all_display_ram();
	bounty_index++;
	scene_minor_step++;
}

/* When the first block is not yet done, sets the scroll mode, resets the scroll state, copies two
   palette records, builds the palette lookup table, and pushes a wave-buffer marker. */
void setup_fourth_display_block(void)
{
	uint8_t scroll_mode_flags = 0;
	uint16_t value = 0;
	uint32_t entry_list = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, record = 0;

	if (jobs_pending == 0u)
	{
		io_write8(PRIORITY_5C070B, 0x26u);
		scroll_mode_flags = (board_output & 0xFu) | 0x70u;
		board_output = scroll_mode_flags;
		io_write8(IO_1C0301, scroll_mode_flags);
		init_scroll_state(&ignored, &ignored_2);
		scene_minor_step++;
		record = palette_record_00d1bc_ADDRESS;
		copy_palette_from_record(record, &ignored_3, &ignored_4, &ignored_5);
		record = palette_record_06cff2_ADDRESS;
		copy_palette_from_record(record, &ignored_3, &ignored_4, &ignored_5);
		entry_list = colour_cycles_010da4_ADDRESS;
		build_palette_lookup_table(entry_list);
		subsubstep_timer = 0x50u;
		value = 0xF5Fu;
		advance_wave_buffer(value);
	}
}

/* Decrements a wave countdown timer and, when it expires, loads a new sequence of wave buffer values and
   sets a wave-active flag. */
void check_wave_countdown(void)
{
	uint16_t value = 0;
	uint8_t remaining_flash_ticks = 0;

	remaining_flash_ticks = subsubstep_timer;
	subsubstep_timer = remaining_flash_ticks - 1u;
	if (remaining_flash_ticks != 1u)
		return;
	scene_minor_step++;
	value = 0xFDFu;
	advance_wave_buffer(value);
	value = 0x601u;
	advance_wave_buffer(value);
	value = 0x1A00u;
	advance_wave_buffer(value);
	screen_building = 1u;
}

/* Starts the wave display by setting up sprite configurations, running sprite handlers, and playing a
   sound when the wave display is not already active. */
void start_wave_display_sequence(uint32_t flags, uint32_t extra_one, uint32_t extra_two, uint32_t sound_number)
{
	uint8_t sound_byte = 0;
	uint32_t ignored = 0, sprite_config_pointer = 0;

	draw_third_score_digit_row(&extra_two, &sound_number, &ignored, &sprite_config_pointer);
	if (screen_building == 0u)
	{
		scene_minor_step++;
		subsubstep_timer = 0x20u;
		setup_four_sprites_high_priority();
		setup_two_sprites_link_one();
		setup_four_player_sprites();
		init_sprite_slots();
		run_sprite_ram_handlers(flags, extra_one, extra_two, sound_number, sprite_config_pointer);
		sound_byte = 0x8Cu;
		queue_or_play_sound(sound_byte, 0u);
	}
}

/* Decrements the wave display countdown timer, resets a secondary counter when the timer expires, and
   runs sprite RAM handlers. */
void tick_wave_display_timer(uint32_t flags, uint32_t extra_one, uint32_t extra_two, uint32_t sound_number)
{
	uint32_t ignored = 0, sprite_config_pointer = 0;
	uint8_t countdown_ticks = 0;

	draw_third_score_digit_row(&extra_two, &sound_number, &ignored, &sprite_config_pointer);
	countdown_ticks = subsubstep_timer;
	subsubstep_timer = countdown_ticks - 1u;
	if (countdown_ticks == 1u)
	{
		scene_subsubstep++;
		scene_minor_step = 0u;
	}
	run_sprite_ram_handlers(flags, extra_one, extra_two, sound_number, sprite_config_pointer);
}

/* Dispatches to the appropriate wave display step handler based on the current step counter, advancing
   through sprite sequence setup, countdowns, explosions, buffer writes, and timers. */
void advance_wave_display_step(uint32_t flags, uint32_t extra_one, uint32_t extra_two, uint32_t sound_number)
{
	uint32_t ignored = 0, sprite_config_pointer = 0;

	draw_third_score_digit_row(&extra_two, &sound_number, &ignored, &sprite_config_pointer);
	switch ((uint32_t)(int8_t)scene_minor_step)
	{
	case 0:
		start_wave_sprite_sequence(flags, extra_one, extra_two, sound_number, sprite_config_pointer);
		return;
	case 1:
		tick_wave_sprite_countdown(flags, extra_one, extra_two, sound_number, sprite_config_pointer);
		return;
	case 2:
		tick_wave_explosion_delay(flags, extra_one, extra_two, sound_number, sprite_config_pointer);
		return;
	case 3:
		tick_wave_buffer_advance(flags, extra_one, extra_two, sound_number, sprite_config_pointer);
		return;
	case 4:
		tick_sprite_wave_timer(flags, extra_one, extra_two, sound_number, sprite_config_pointer);
		return;
	}
}

/* Writes a wave buffer value, resets the wave countdown, and runs the sprite RAM handlers for a new wave
   sequence. */
void start_wave_sprite_sequence(uint32_t flags, uint32_t extra_one, uint32_t extra_two, uint32_t sound_number, uint32_t next_object)
{
	uint16_t value = 0;

	value = 0xF60u;
	advance_wave_buffer(value);
	scene_minor_step++;
	subsubstep_timer = 0x80u;
	run_sprite_ram_handlers(flags, extra_one, extra_two, sound_number, next_object);
}

/* Decrements the wave countdown and, when it expires, configures sprite RAM pairs and runs the sprite
   RAM handlers. */
void tick_wave_sprite_countdown(uint32_t flags, uint32_t extra_one, uint32_t extra_two, uint32_t sound_number, uint32_t next_object)
{
	uint8_t countdown_ticks = 0;

	countdown_ticks = subsubstep_timer;
	subsubstep_timer = countdown_ticks - 1u;
	if (countdown_ticks != 1u)
		return;
	OBJECT(SPRITE_RAM)->state = 1u;
	OBJECT(SPRITE_RAM)->target_angle = 0u;
	OBJECT(SPRITE_RAM + 0x100u)->state = 1u;
	OBJECT(SPRITE_RAM + 0x100u)->target_angle = 1u;
	OBJECT(SPRITE_RAM + 0x200u)->state = 1u;
	OBJECT(SPRITE_RAM + 0x200u)->target_angle = 2u;
	OBJECT(SPRITE_RAM + 0x300u)->state = 1u;
	OBJECT(SPRITE_RAM + 0x300u)->target_angle = 0u;
	OBJECT(SPRITE_RAM + 0x400u)->state = 1u;
	OBJECT(SPRITE_RAM + 0x400u)->target_angle = 1u;
	OBJECT(SPRITE_RAM + 0x500u)->state = 1u;
	OBJECT(SPRITE_RAM + 0x500u)->target_angle = 2u;
	OBJECT(SPRITE_RAM + 0x600u)->state = 1u;
	OBJECT(SPRITE_RAM + 0x600u)->target_angle = 0u;
	OBJECT(SPRITE_RAM + 0x700u)->state = 1u;
	OBJECT(SPRITE_RAM + 0x700u)->target_angle = 2u;
	scene_minor_step++;
	subsubstep_timer = 1u;
	run_sprite_ram_handlers(flags, extra_one, extra_two, sound_number, next_object);
}

/* Decrements the wave countdown and, when it expires, sets up an explosion sprite pair and runs the
   sprite RAM handlers. */
void tick_wave_explosion_delay(uint32_t flags, uint32_t extra_one, uint32_t extra_two, uint32_t sound_number, uint32_t next_object)
{
	uint8_t countdown_ticks = 0;

	countdown_ticks = subsubstep_timer;
	subsubstep_timer = countdown_ticks - 1u;
	if (countdown_ticks == 1u)
	{
		setup_explosion_sprite_pair();
		scene_minor_step++;
		subsubstep_timer = 0xF8u;
	}
	run_sprite_ram_handlers(flags, extra_one, extra_two, sound_number, next_object);
}

/* Decrements the wave countdown and, when it expires, writes a wave buffer value, increments a sprite
   field, and runs the sprite RAM handlers. */
void tick_wave_buffer_advance(uint32_t flags, uint32_t extra_one, uint32_t extra_two, uint32_t sound_number, uint32_t next_object)
{
	uint16_t value = 0;
	uint8_t countdown_ticks = 0;

	countdown_ticks = subsubstep_timer;
	subsubstep_timer = countdown_ticks - 1u;
	if (countdown_ticks == 1u)
	{
		value = 0xFE0u;
		advance_wave_buffer(value);
		increment_sprite_field();
		scene_minor_step++;
	}
	run_sprite_ram_handlers(flags, extra_one, extra_two, sound_number, next_object);
}

/* Counts down a frame timer and, when it expires, loads the next sprite pointer or decrements the scroll
   counter, then runs the sprite handlers. */
void tick_sprite_wave_timer(uint32_t palette_value, uint32_t sprite_flags, uint32_t extra_one, uint32_t extra_two, uint32_t next_object)
{
	uint8_t countdown_ticks = 0;

	countdown_ticks = subsubstep_timer;
	subsubstep_timer = countdown_ticks - 1u;
	if (countdown_ticks > 1u)
	{
		run_sprite_ram_handlers(palette_value, sprite_flags, extra_one, extra_two, next_object);
		return;
	}
	if (board_output <= 0xFu)
	{
		load_sprite_pointer_from_table();
		scene_subsubstep++;
		scene_minor_step = 0u;
	}
	else
	{
		board_output -= 0x10u;
		io_write8(IO_1C0301, board_output);
		subsubstep_timer = 8u;
	}
	run_sprite_ram_handlers(palette_value, sprite_flags, extra_one, extra_two, next_object);
}

/* Dispatches to one of three wave frame substate handlers based on the substate counter, each running
   sprite handlers with different timer and scroll logic. */
void advance_wave_frame_substate(uint32_t flags, uint32_t extra_one, uint32_t extra_two, uint32_t sound_number)
{
	uint16_t step_byte_offset = 0;
	uint32_t ignored = 0, sprite_config_pointer = 0;

	draw_third_score_digit_row(&extra_two, &sound_number, &ignored, &sprite_config_pointer);
	step_byte_offset = (uint16_t)((uint32_t)(int8_t)scene_minor_step << 2);
	switch ((uint32_t)(int16_t)step_byte_offset)
	{
	case 0:
		run_normal_game_frame(flags, extra_one, extra_two, sound_number, step_byte_offset, sprite_config_pointer);
		return;
	case 4:
		run_game_frame_with_timer(flags, extra_one, extra_two, sound_number, step_byte_offset, sprite_config_pointer);
		return;
	case 8:
		run_frame_and_countdown(flags, extra_one, extra_two, sound_number, sprite_config_pointer);
		return;
	}
}

/* Updates the scroll layers, loads sprite block data, advances the wave sequence, and runs the sprite
   handlers for a normal game frame. */
void run_normal_game_frame(uint32_t palette_value, uint32_t sprite_flags, uint32_t extra_one, uint32_t extra_two, uint16_t event_data, uint32_t next_object)
{
	palette_value = update_scroll_layer_values(palette_value);
	load_sprite_block_data();
	schedule_next_wave_event(event_data);
	run_sprite_ram_handlers(palette_value, sprite_flags, extra_one, extra_two, next_object);
}

/* Runs a normal game frame then counts down a timer, playing a sound and resetting the timer when it
   reaches one. */
void run_game_frame_with_timer(uint32_t palette_value, uint32_t sprite_flags, uint32_t extra_one, uint32_t extra_two, uint16_t event_data, uint32_t next_object)
{
	uint8_t sound_byte = 0;
	uint8_t countdown_ticks = 0;

	palette_value = update_scroll_layer_values(palette_value);
	load_sprite_block_data();
	schedule_next_wave_event(event_data);
	run_sprite_ram_handlers(palette_value, sprite_flags, extra_one, extra_two, next_object);
	countdown_ticks = subsubstep_timer;
	subsubstep_timer = countdown_ticks - 1u;
	if (countdown_ticks == 1u)
	{
		scene_minor_step++;
		subsubstep_timer = 0x40u;
		sound_byte = 0xFEu;
		queue_or_play_sound(sound_byte, 0u);
	}
}

/* Runs the sprite handlers then decrements a frame timer, advancing a counter and resetting the timer
   when it expires. */
void run_frame_and_countdown(uint32_t palette_value, uint32_t sprite_flags, uint32_t extra_one, uint32_t extra_two, uint32_t next_object)
{
	uint8_t countdown_ticks = 0;

	run_sprite_ram_handlers(palette_value, sprite_flags, extra_one, extra_two, next_object);
	countdown_ticks = subsubstep_timer;
	subsubstep_timer = countdown_ticks - 1u;
	if (countdown_ticks == 1u)
	{
		scene_subsubstep++;
		scene_minor_step = 0u;
	}
}

/* Unused: Delays briefly, sets a flag, then dispatches one of the wave score display or step commands
   based on a control value. */
void unreached_00b8d0(void)
{
	uint16_t count = 0;
	uint16_t delay_count = 0;

	count = 0xFFu;
	do
	{
		delay_count = count - 1u;
		count = delay_count;
	} while (delay_count != 0xFFFFu);
	if (sprite_editor_code_step == 0u)
		sprite_editor_code_step = 1u;
	switch ((uint32_t)(int16_t)((uint32_t)sprite_editor_page << 2))
	{
	case 0:
		dispatch_wave_score_display_command();
		return;
	case 4:
		dispatch_wave_score_adjust_command();
		return;
	case 8:
		dispatch_wave_score_addsubtract_command();
		return;
	case 12:
		dispatch_wave_score_word_command();
		return;
	case 16:
		dispatch_wave_score_byte_command();
		return;
	case 20:
		dispatch_wave_score_slot_command();
		return;
	case 24:
		dispatch_scroll_wave_score_step();
		return;
	case 28:
		dispatch_wave_score_display_step();
		return;
	case 32:
		dispatch_extra_score_display_step();
		return;
	case 36:
		dispatch_scroll_layer_display_step();
		return;
	case 40:
		dispatch_wave_display_countdown_step();
		return;
	}
}

/* Reads the scroll layer byte on first call, then dispatches the wave score display command: refresh,
   scroll forward or backward, increment counter, or reset counter to ten. */
void dispatch_wave_score_display_command(void)
{
	uint32_t extend = 0;
	uint32_t command_code = 0, command_operand = 0;

	if (sprite_editor_opened == 0u)
	{
		extend = read_scroll_layer_byte();
		sprite_editor_opened++;
	}
	command_code = colour_editor_keys_00b94a_ADDRESS;
	update_scroll_state(&command_operand, &command_code, &extend);
	switch (command_code)
	{
	case render_wave_score_screen_ADDRESS:
		render_wave_score_screen();
		return;
	case advance_scroll_position_forward_ADDRESS:
		advance_scroll_position_forward((uint8_t)command_operand);
		return;
	case advance_scroll_position_backward_ADDRESS:
		advance_scroll_position_backward((uint8_t)command_operand);
		return;
	case increment_scroll_with_refresh_ADDRESS:
		increment_scroll_with_refresh();
		return;
	case reset_scroll_counter_to_ten_ADDRESS:
		reset_scroll_counter_to_ten();
		return;
	}
}

/* Reads the scroll layer data, updates its position, and draws the wave score display onto the screen. */
void render_wave_score_screen(void)
{
	uint32_t scroll_wrapped = 0;

	scroll_wrapped = read_scroll_layer_data();
	scroll_wrapped = update_scroll_layer(scroll_wrapped);
	draw_wave_score_display(scroll_wrapped);
}

/* Advances the scroll position by the given amount and refreshes the display. */
void advance_scroll_position_forward(uint8_t amount)
{
	uint32_t scroll_wrapped = 0;

	scroll_wrapped = write_scroll_layer_byte();
	sprite_editor_index = (sprite_editor_index + amount) & 0x7Fu;
	scroll_wrapped = read_scroll_layer_data();
	scroll_wrapped = read_scroll_layer_byte();
	draw_wave_score_display(scroll_wrapped);
}

/* Moves the scroll position backward by the given amount and refreshes the display. */
void advance_scroll_position_backward(uint8_t amount)
{
	uint32_t scroll_wrapped = 0;

	scroll_wrapped = write_scroll_layer_byte();
	sprite_editor_index = (sprite_editor_index - amount) & 0x7Fu;
	scroll_wrapped = read_scroll_layer_data();
	scroll_wrapped = read_scroll_layer_byte();
	draw_wave_score_display(scroll_wrapped);
}

/* Increments a scroll counter by one with wraparound and refreshes the display. */
void increment_scroll_with_refresh(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t scroll_counter = 0;

	extend = write_scroll_layer_byte();
	scroll_counter = sprite_editor_page;
	carry = (uint16_t)(scroll_counter + 1u) < scroll_counter;
	extend = carry;
	sprite_editor_page = scroll_counter + 1u;
	sprite_editor_opened = 0u;
	draw_wave_score_display(extend);
}

/* Resets the scroll counter to ten and refreshes the display. */
void reset_scroll_counter_to_ten(void)
{
	uint32_t scroll_wrapped = 0;

	scroll_wrapped = write_scroll_layer_byte();
	sprite_editor_page = 0xAu;
	sprite_editor_opened = 0u;
	draw_wave_score_display(scroll_wrapped);
}

/* Dispatches the wave score adjust command: refresh display, adjust offset, set position, increment
   counter, or decrement counter. */
void dispatch_wave_score_adjust_command(void)
{
	uint32_t extend = 0;
	uint32_t command_code = 0, command_operand = 0;

	command_code = colour_editor_keys_00b9e4_ADDRESS;
	update_scroll_state(&command_operand, &command_code, &extend);
	switch (command_code)
	{
	case refresh_scroll_display_ADDRESS:
		refresh_scroll_display();
		return;
	case adjust_scroll_offset_ADDRESS:
		adjust_scroll_offset((uint8_t)command_operand);
		return;
	case set_scroll_position_ADDRESS:
		set_scroll_position((uint8_t)command_operand);
		return;
	case increment_scroll_adjust_ADDRESS:
		increment_scroll_adjust();
		return;
	case decrement_wave_scroll_counter_ADDRESS:
		decrement_wave_scroll_counter();
		return;
	}
}

/* Reads the scroll layer data and redraws the score display. */
void refresh_scroll_display(void)
{
	uint32_t scroll_wrapped = 0;

	scroll_wrapped = read_scroll_layer_data();
	draw_wave_score_display(scroll_wrapped);
}

/* Adjusts a scroll offset variable by the given amount and writes the updated scroll layer data. */
void adjust_scroll_offset(uint8_t amount)
{
	uint32_t scroll_wrapped = 0;

	sprite_editor_priority = (sprite_editor_priority + amount) & 0x7Fu;
	scroll_wrapped = write_scroll_layer_data();
	draw_wave_score_display(scroll_wrapped);
}

/* Subtracts an amount from the scroll position, writes the scroll layer data, then draws the wave score
   display. */
void set_scroll_position(uint8_t amount)
{
	uint32_t scroll_wrapped = 0;

	sprite_editor_priority = (sprite_editor_priority - amount) & 0x7Fu;
	scroll_wrapped = write_scroll_layer_data();
	draw_wave_score_display(scroll_wrapped);
}

/* Increments the scroll counter by one, passing the carry as the extend flag to the wave score display. */
void increment_scroll_adjust(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t scroll_counter = 0;

	scroll_counter = sprite_editor_page;
	carry = (uint16_t)(scroll_counter + 1u) < scroll_counter;
	extend = carry;
	sprite_editor_page = scroll_counter + 1u;
	draw_wave_score_display(extend);
}

/* Decrements the scroll counter by one, passing the borrow as the extend flag to the wave score display. */
void decrement_wave_scroll_counter(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t scroll_counter = 0;

	scroll_counter = sprite_editor_page;
	carry = scroll_counter == 0u;
	extend = carry;
	sprite_editor_page = scroll_counter - 1u;
	draw_wave_score_display(extend);
}

/* Dispatches the wave score add or subtract command: refresh display, add offset, subtract offset,
   increment counter with wrap, or decrement counter. */
void dispatch_wave_score_addsubtract_command(void)
{
	uint32_t extend = 0;
	uint32_t command_code = 0, command_operand = 0;

	command_code = colour_editor_keys_00ba54_ADDRESS;
	update_scroll_state(&command_operand, &command_code, &extend);
	switch (command_code)
	{
	case refresh_scroll_display_ADDRESS:
		refresh_scroll_display();
		return;
	case apply_wave_score_byte_offset_ADDRESS:
		apply_wave_score_byte_offset((uint8_t)command_operand);
		return;
	case subtract_byte_scroll_offset_ADDRESS:
		subtract_byte_scroll_offset((uint8_t)command_operand);
		return;
	case increment_scroll_counter_wrap_ADDRESS:
		increment_scroll_counter_wrap();
		return;
	case decrement_wave_score_counter_ADDRESS:
		decrement_wave_score_counter();
		return;
	}
}

/* Adds an amount to the scroll offset, writes the scroll layer data, then draws the wave score display. */
void apply_wave_score_byte_offset(uint8_t amount)
{
	uint32_t scroll_wrapped = 0;

	sprite_editor_attributes = (sprite_editor_attributes + amount) & 0xFFu;
	scroll_wrapped = write_scroll_layer_data();
	draw_wave_score_display(scroll_wrapped);
}

/* Subtracts an amount from the scroll offset, writes the scroll layer data, then draws the wave score
   display. */
void subtract_byte_scroll_offset(uint8_t amount)
{
	uint32_t scroll_wrapped = 0;

	sprite_editor_attributes = (sprite_editor_attributes - amount) & 0xFFu;
	scroll_wrapped = write_scroll_layer_data();
	draw_wave_score_display(scroll_wrapped);
}

/* Increments the scroll counter by one with a 16-bit wrap, passing the carry as the extend flag to the
   wave score display. */
void increment_scroll_counter_wrap(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t scroll_counter = 0;

	scroll_counter = sprite_editor_page;
	carry = (uint16_t)(scroll_counter + 1u) < scroll_counter;
	extend = carry;
	sprite_editor_page = scroll_counter + 1u;
	draw_wave_score_display(extend);
}

/* Decrements the scroll counter and redraws the wave score display. */
void decrement_wave_score_counter(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t scroll_counter = 0;

	scroll_counter = sprite_editor_page;
	carry = scroll_counter == 0u;
	extend = carry;
	sprite_editor_page = scroll_counter - 1u;
	draw_wave_score_display(extend);
}

/* Dispatches the wave score word command: refresh layer, add or subtract a word-sized offset (from a
   variable or a fixed amount), increment counter, or decrement counter with wrap. */
void dispatch_wave_score_word_command(void)
{
	uint32_t extend = 0;
	uint16_t offset = 0;
	uint32_t command_code = 0, scroll_state = 0;

	command_code = colour_editor_keys_00bace_ADDRESS;
	update_scroll_state(&scroll_state, &command_code, &extend);
	if ((uint16_t)scroll_state == 1u)
		offset = sprite_editor_code_step;
	else
		offset = 0x100u;
	switch (command_code)
	{
	case refresh_scroll_layer_ADDRESS:
		refresh_scroll_layer();
		return;
	case apply_wave_score_word_offset_ADDRESS:
		apply_wave_score_word_offset(offset);
		return;
	case subtract_masked_scroll_offset_ADDRESS:
		subtract_masked_scroll_offset(offset);
		return;
	case increment_scroll_word_ADDRESS:
		increment_scroll_word();
		return;
	case decrement_scroll_counter_wrap_ADDRESS:
		decrement_scroll_counter_wrap();
		return;
	}
}

/* Reads the scroll layer data and redraws the wave score display. */
void refresh_scroll_layer(void)
{
	uint32_t scroll_wrapped = 0;

	scroll_wrapped = read_scroll_layer_data();
	draw_wave_score_display(scroll_wrapped);
}

/* Adds an offset to the scroll position with the current mask, then writes the scroll layer and redraws
   the wave score display. */
void apply_wave_score_word_offset(uint16_t offset)
{
	uint32_t scroll_wrapped = 0;

	sprite_editor_code = (sprite_editor_code & (0u - sprite_editor_code_step)) + offset;
	scroll_wrapped = write_scroll_layer_data();
	draw_wave_score_display(scroll_wrapped);
}

/* Subtracts an offset from the scroll position with the current mask, then writes the scroll layer and
   redraws the wave score display. */
void subtract_masked_scroll_offset(uint16_t offset)
{
	uint32_t scroll_wrapped = 0;

	sprite_editor_code = (sprite_editor_code & (0u - sprite_editor_code_step)) - offset;
	scroll_wrapped = write_scroll_layer_data();
	draw_wave_score_display(scroll_wrapped);
}

/* Increments the scroll counter and redraws the wave score display. */
void increment_scroll_word(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t scroll_counter = 0;

	scroll_counter = sprite_editor_page;
	carry = (uint16_t)(scroll_counter + 1u) < scroll_counter;
	extend = carry;
	sprite_editor_page = scroll_counter + 1u;
	draw_wave_score_display(extend);
}

/* Decrements the scroll counter and redraws the wave score display. */
void decrement_scroll_counter_wrap(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t current_wave_count = 0;

	current_wave_count = sprite_editor_page;
	carry = current_wave_count == 0u;
	extend = carry;
	sprite_editor_page = current_wave_count - 1u;
	draw_wave_score_display(extend);
}

/* Dispatches the wave score byte command: refresh display, adjust byte up or down, increment wave
   counter, or decrement wave counter. */
void dispatch_wave_score_byte_command(void)
{
	uint32_t extend = 0;
	uint32_t command_address = 0, wave_score_byte = 0;

	command_address = colour_editor_keys_00bb4a_ADDRESS;
	update_scroll_state(&wave_score_byte, &command_address, &extend);
	switch (command_address)
	{
	case refresh_scroll_display_ADDRESS:
		refresh_scroll_display();
		return;
	case adjust_scroll_byte_up_ADDRESS:
		adjust_scroll_byte_up((uint8_t)wave_score_byte);
		return;
	case adjust_scroll_byte_down_ADDRESS:
		adjust_scroll_byte_down((uint8_t)wave_score_byte);
		return;
	case increment_wave_counter_ADDRESS:
		increment_wave_counter();
		return;
	case decrement_wave_counter_ADDRESS:
		decrement_wave_counter();
		return;
	}
}

/* Adds the amount to a byte scroll value, flushes the scroll layer to video memory, then redraws the
   wave score display. */
void adjust_scroll_byte_up(uint8_t amount)
{
	uint32_t scroll_wrapped = 0;

	sprite_editor_colour = (sprite_editor_colour + amount) & 0xFFu;
	scroll_wrapped = write_scroll_layer_data();
	draw_wave_score_display(scroll_wrapped);
}

/* Subtracts the amount from a byte scroll value, flushes the scroll layer to video memory, then redraws
   the wave score display. */
void adjust_scroll_byte_down(uint8_t amount)
{
	uint32_t scroll_wrapped = 0;

	sprite_editor_colour = (sprite_editor_colour - amount) & 0xFFu;
	scroll_wrapped = write_scroll_layer_data();
	draw_wave_score_display(scroll_wrapped);
}

/* Increments a 16-bit wave counter with carry and redraws the wave score display. */
void increment_wave_counter(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t current_wave_count = 0;

	current_wave_count = sprite_editor_page;
	carry = (uint16_t)(current_wave_count + 1u) < current_wave_count;
	extend = carry;
	sprite_editor_page = current_wave_count + 1u;
	draw_wave_score_display(extend);
}

/* Decrements a 16-bit wave counter with borrow and redraws the wave score display. */
void decrement_wave_counter(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t current_wave_count = 0;

	current_wave_count = sprite_editor_page;
	carry = current_wave_count == 0u;
	extend = carry;
	sprite_editor_page = current_wave_count - 1u;
	draw_wave_score_display(extend);
}

/* Dispatches the wave score slot command: refresh display, adjust word up or down, increase score slot,
   or decrease score slot. */
void dispatch_wave_score_slot_command(void)
{
	uint32_t extend = 0;
	uint32_t command_address = 0, wave_score_slot = 0;

	command_address = colour_editor_keys_00bbb2_ADDRESS;
	update_scroll_state(&wave_score_slot, &command_address, &extend);
	switch (command_address)
	{
	case refresh_scroll_display_ADDRESS:
		refresh_scroll_display();
		return;
	case adjust_scroll_word_up_ADDRESS:
		adjust_scroll_word_up((uint16_t)wave_score_slot);
		return;
	case adjust_scroll_word_down_ADDRESS:
		adjust_scroll_word_down((uint16_t)wave_score_slot);
		return;
	case increase_wave_score_slot_ADDRESS:
		increase_wave_score_slot();
		return;
	case decrease_wave_score_slot_ADDRESS:
		decrease_wave_score_slot();
		return;
	}
}

/* Adds the amount to a 10-bit scroll word value, flushes the scroll layer to video memory, then redraws
   the wave score display. */
void adjust_scroll_word_up(uint16_t amount)
{
	uint32_t scroll_wrapped = 0;

	sprite_editor_x = (sprite_editor_x + amount) & 0x3FFu;
	scroll_wrapped = write_scroll_layer_data();
	draw_wave_score_display(scroll_wrapped);
}

/* Subtracts the amount from a 10-bit scroll word value, flushes the scroll layer to video memory, then
   redraws the wave score display. */
void adjust_scroll_word_down(uint16_t amount)
{
	uint32_t scroll_wrapped = 0;

	sprite_editor_x = (sprite_editor_x - amount) & 0x3FFu;
	scroll_wrapped = write_scroll_layer_data();
	draw_wave_score_display(scroll_wrapped);
}

/* Increments the wave score slot counter with wraparound and draws the score digits for the new slot. */
void increase_wave_score_slot(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t current_wave_count = 0;

	current_wave_count = sprite_editor_page;
	carry = (uint16_t)(current_wave_count + 1u) < current_wave_count;
	extend = carry;
	sprite_editor_page = current_wave_count + 1u;
	draw_wave_score_display(extend);
}

/* Decrements the wave score slot counter with wraparound and draws the score digits for the new slot. */
void decrease_wave_score_slot(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t current_wave_count = 0;

	current_wave_count = sprite_editor_page;
	carry = current_wave_count == 0u;
	extend = carry;
	sprite_editor_page = current_wave_count - 1u;
	draw_wave_score_display(extend);
}

/* Dispatches a scroll and wave score step command from the control table, advancing, retreating, or
   adjusting the wave score slot without redrawing. */
void dispatch_scroll_wave_score_step(void)
{
	uint32_t extend = 0;
	uint32_t command_address = 0, scroll_amount = 0;

	command_address = colour_editor_keys_00bc1a_ADDRESS;
	update_scroll_state(&scroll_amount, &command_address, &extend);
	switch (command_address)
	{
	case refresh_scroll_display_ADDRESS:
		refresh_scroll_display();
		return;
	case advance_scroll_and_wave_score_ADDRESS:
		advance_scroll_and_wave_score((uint16_t)scroll_amount);
		return;
	case retreat_scroll_and_wave_score_ADDRESS:
		retreat_scroll_and_wave_score((uint16_t)scroll_amount);
		return;
	case increase_wave_score_slot_no_draw_ADDRESS:
		increase_wave_score_slot_no_draw();
		return;
	case decrease_wave_score_slot_and_draw_ADDRESS:
		decrease_wave_score_slot_and_draw();
		return;
	}
}

/* Advances the scroll position by the given amount, writes the scroll layer data, and draws the wave
   score display. */
void advance_scroll_and_wave_score(uint16_t amount)
{
	uint32_t scroll_wrapped = 0;

	sprite_editor_y = (sprite_editor_y + amount) & 0x3FFu;
	scroll_wrapped = write_scroll_layer_data();
	draw_wave_score_display(scroll_wrapped);
}

/* Moves the scroll position back by the given amount, writes the scroll layer data, and draws the wave
   score display. */
void retreat_scroll_and_wave_score(uint16_t amount)
{
	uint32_t scroll_wrapped = 0;

	sprite_editor_y = (sprite_editor_y - amount) & 0x3FFu;
	scroll_wrapped = write_scroll_layer_data();
	draw_wave_score_display(scroll_wrapped);
}

/* Increments the wave score slot counter with wraparound and draws the score digits, same as the other
   slot-increase routine. */
void increase_wave_score_slot_no_draw(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t current_wave_count = 0;

	current_wave_count = sprite_editor_page;
	carry = (uint16_t)(current_wave_count + 1u) < current_wave_count;
	extend = carry;
	sprite_editor_page = current_wave_count + 1u;
	draw_wave_score_display(extend);
}

/* Decrements the wave score slot counter with wraparound and draws the wave score display. */
void decrease_wave_score_slot_and_draw(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t current_wave_count = 0;

	current_wave_count = sprite_editor_page;
	carry = current_wave_count == 0u;
	extend = carry;
	sprite_editor_page = current_wave_count - 1u;
	draw_wave_score_display(extend);
}

/* Dispatches a wave score display command from the control table, scrolling the wave score up or down
   and incrementing or decrementing the wave score counter. */
void dispatch_wave_score_display_step(void)
{
	uint32_t extend = 0;
	uint32_t command_address = 0, wave_score_scroll_amount = 0;

	command_address = colour_editor_keys_00bc82_ADDRESS;
	update_scroll_state(&wave_score_scroll_amount, &command_address, &extend);
	switch (command_address)
	{
	case refresh_scroll_display_ADDRESS:
		refresh_scroll_display();
		return;
	case scroll_wave_score_up_ADDRESS:
		scroll_wave_score_up((uint16_t)wave_score_scroll_amount);
		return;
	case scroll_wave_score_down_ADDRESS:
		scroll_wave_score_down((uint16_t)wave_score_scroll_amount);
		return;
	case increment_wave_score_ADDRESS:
		increment_wave_score();
		return;
	case decrement_wave_score_ADDRESS:
		decrement_wave_score();
		return;
	}
}

/* Scrolls the wave score display forward by the given amount and redraws the digits. */
void scroll_wave_score_up(uint16_t amount)
{
	uint32_t scroll_wrapped = 0;

	sprite_editor_zoom_y = (sprite_editor_zoom_y + amount) & 0x1FFu;
	scroll_wrapped = write_scroll_layer_data();
	draw_wave_score_display(scroll_wrapped);
}

/* Scrolls the wave score display backward by the given amount and redraws the digits. */
void scroll_wave_score_down(uint16_t amount)
{
	uint32_t scroll_wrapped = 0;

	sprite_editor_zoom_y = (sprite_editor_zoom_y - amount) & 0x1FFu;
	scroll_wrapped = write_scroll_layer_data();
	draw_wave_score_display(scroll_wrapped);
}

/* Increments the wave score counter and redraws the score digits. */
void increment_wave_score(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t current_wave_count = 0;

	current_wave_count = sprite_editor_page;
	carry = (uint16_t)(current_wave_count + 1u) < current_wave_count;
	extend = carry;
	sprite_editor_page = current_wave_count + 1u;
	draw_wave_score_display(extend);
}

/* Decrements the wave score counter and redraws the score digits. */
void decrement_wave_score(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t current_wave_count = 0;

	current_wave_count = sprite_editor_page;
	carry = current_wave_count == 0u;
	extend = carry;
	sprite_editor_page = current_wave_count - 1u;
	draw_wave_score_display(extend);
}

/* Dispatches an extra score display command from the control table, scrolling the extra score up or down
   and advancing or retreating the wave score slot with redraw. */
void dispatch_extra_score_display_step(void)
{
	uint32_t extend = 0;
	uint32_t command_address = 0, extra_score_scroll_amount = 0;

	command_address = colour_editor_keys_00bcea_ADDRESS;
	update_scroll_state(&extra_score_scroll_amount, &command_address, &extend);
	switch (command_address)
	{
	case refresh_scroll_display_ADDRESS:
		refresh_scroll_display();
		return;
	case scroll_extra_score_up_ADDRESS:
		scroll_extra_score_up((uint16_t)extra_score_scroll_amount);
		return;
	case scroll_extra_score_down_ADDRESS:
		scroll_extra_score_down((uint16_t)extra_score_scroll_amount);
		return;
	case advance_wave_score_slot_ADDRESS:
		advance_wave_score_slot();
		return;
	case retreat_wave_score_slot_ADDRESS:
		retreat_wave_score_slot();
		return;
	}
}

/* Scrolls the extra score display forward by the given amount and redraws the digits. */
void scroll_extra_score_up(uint16_t amount)
{
	uint32_t scroll_wrapped = 0;

	sprite_editor_zoom_x = (sprite_editor_zoom_x + amount) & 0x1FFu;
	scroll_wrapped = write_scroll_layer_data();
	draw_wave_score_display(scroll_wrapped);
}

/* Scrolls the extra score display backward by the given amount and redraws the digits. */
void scroll_extra_score_down(uint16_t amount)
{
	uint32_t scroll_wrapped = 0;

	sprite_editor_zoom_x = (sprite_editor_zoom_x - amount) & 0x1FFu;
	scroll_wrapped = write_scroll_layer_data();
	draw_wave_score_display(scroll_wrapped);
}

/* Increments the wave score slot counter with carry and redraws the score display. */
void advance_wave_score_slot(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t score_slot_count = 0;

	score_slot_count = sprite_editor_page;
	carry = (uint16_t)(score_slot_count + 1u) < score_slot_count;
	extend = carry;
	sprite_editor_page = score_slot_count + 1u;
	draw_wave_score_display(extend);
}

/* Decrements the wave score slot counter with borrow and redraws the score display. */
void retreat_wave_score_slot(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t score_slot_count = 0;

	score_slot_count = sprite_editor_page;
	carry = score_slot_count == 0u;
	extend = carry;
	sprite_editor_page = score_slot_count - 1u;
	draw_wave_score_display(extend);
}

/* Dispatches a scroll layer display command from the control table, advancing or retreating the scroll
   layer index and adjusting the wave score slot with carry or zero checks. */
void dispatch_scroll_layer_display_step(void)
{
	uint32_t extend = 0;
	uint32_t command_code = 0, command_operand = 0;

	command_code = colour_editor_keys_00bd52_ADDRESS;
	update_scroll_state(&command_operand, &command_code, &extend);
	switch (command_code)
	{
	case refresh_scroll_display_ADDRESS:
		refresh_scroll_display();
		return;
	case advance_scroll_layer_ADDRESS:
		advance_scroll_layer((uint8_t)command_operand);
		return;
	case retreat_scroll_layer_ADDRESS:
		retreat_scroll_layer((uint8_t)command_operand);
		return;
	case advance_wave_score_slot_with_carry_ADDRESS:
		advance_wave_score_slot_with_carry();
		return;
	case retreat_wave_score_slot_with_zero_ADDRESS:
		retreat_wave_score_slot_with_zero();
		return;
	}
}

/* Advances the scroll layer index by a count, flushes the scroll layer data, and redraws the score
   display. */
void advance_scroll_layer(uint8_t count)
{
	uint32_t scroll_wrapped = 0;

	sprite_editor_effect = (sprite_editor_effect + count) & 3u;
	scroll_wrapped = write_scroll_layer_data();
	draw_wave_score_display(scroll_wrapped);
}

/* Retreats the scroll layer index by a count, flushes the scroll layer data, and redraws the score
   display. */
void retreat_scroll_layer(uint8_t count)
{
	uint32_t scroll_wrapped = 0;

	sprite_editor_effect = (sprite_editor_effect - count) & 3u;
	scroll_wrapped = write_scroll_layer_data();
	draw_wave_score_display(scroll_wrapped);
}

/* Increments the wave score slot counter and redraws the score display when the value wraps around. */
void advance_wave_score_slot_with_carry(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t score_slot_count = 0;

	score_slot_count = sprite_editor_page;
	carry = (uint16_t)(score_slot_count + 1u) < score_slot_count;
	extend = carry;
	sprite_editor_page = score_slot_count + 1u;
	draw_wave_score_display(extend);
}

/* Decrements the wave score slot counter and redraws the score display when the value reaches zero. */
void retreat_wave_score_slot_with_zero(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t score_slot_count = 0;

	score_slot_count = sprite_editor_page;
	carry = score_slot_count == 0u;
	extend = carry;
	sprite_editor_page = score_slot_count - 1u;
	draw_wave_score_display(extend);
}

/* Dispatches a wave display countdown command from the control table, stepping the wave display index
   forward or backward, clearing the countdown, or ticking it down. */
void dispatch_wave_display_countdown_step(void)
{
	uint32_t extend = 0;
	uint32_t command_code = 0, command_operand = 0;

	command_code = colour_editor_keys_00bdba_ADDRESS;
	update_scroll_state(&command_operand, &command_code, &extend);
	switch (command_code)
	{
	case refresh_scroll_display_ADDRESS:
		refresh_scroll_display();
		return;
	case advance_wave_display_index_ADDRESS:
		advance_wave_display_index((uint8_t)command_operand);
		return;
	case step_wave_display_back_ADDRESS:
		step_wave_display_back((uint8_t)command_operand);
		return;
	case clear_wave_display_countdown_ADDRESS:
		clear_wave_display_countdown(extend);
		return;
	case tick_wave_display_countdown_ADDRESS:
		tick_wave_display_countdown();
		return;
	}
}

/* Steps the wave display index forward by the given amount, wrapping at zero, then redraws the scroll
   layer and score display. */
void advance_wave_display_index(uint8_t step)
{
	uint32_t scroll_wrapped = 0;
	uint16_t next_index = 0;
	uint16_t stepped_index = 0;

	stepped_index = (sprite_editor_code_step + step) & 0xFFu;
	next_index = stepped_index;
	if (stepped_index == 0u)
		next_index = 1u;
	sprite_editor_code_step = next_index;
	scroll_wrapped = write_scroll_layer_data();
	draw_wave_score_display(scroll_wrapped);
}

/* Steps the wave display index backward by the given amount, wrapping at 255, then redraws the scroll
   layer and score display. */
void step_wave_display_back(uint8_t step)
{
	uint32_t scroll_wrapped = 0;
	uint16_t prev_index = 0;
	uint16_t stepped_index = 0;

	stepped_index = (sprite_editor_code_step - step) & 0xFFu;
	prev_index = stepped_index;
	if (stepped_index == 0u)
		prev_index = 0xFFu;
	sprite_editor_code_step = prev_index;
	scroll_wrapped = write_scroll_layer_data();
	draw_wave_score_display(scroll_wrapped);
}

/* Clears the wave display countdown to zero and redraws the score display. */
void clear_wave_display_countdown(uint32_t extend)
{
	sprite_editor_page = 0u;
	draw_wave_score_display(extend);
}

/* Decrements the wave display countdown and redraws the score display, passing one when the countdown
   was already zero. */
void tick_wave_display_countdown(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t wave_countdown = 0;

	wave_countdown = sprite_editor_page;
	carry = wave_countdown == 0u;
	extend = carry;
	sprite_editor_page = wave_countdown - 1u;
	draw_wave_score_display(extend);
}

/* Updates the scrolling layer's state from the control flags and fetches a value from the table. */
void update_scroll_state(uint32_t *p_scroll_state, uint32_t *p_table, uint32_t *p_extend)
{
	uint32_t extend = *p_extend;
	uint32_t carry = 0;
	uint16_t step_flags = 0;
	uint32_t scroll_step = 0;

	sprite_editor_blink = 0u;
	*p_scroll_state = 1u;
	scroll_step = 0u;
	update_layer_scroll_state(p_scroll_state, &scroll_step);
	step_flags = (uint16_t)scroll_step;
	carry = step_flags >> 14;
	extend = carry;
	*p_table = mem_read32(*p_table + (uint16_t)((uint32_t)step_flags << 2));
	*p_extend = extend;
}

/* Updates the scrolling layer's horizontal and vertical step from the control flags, cycling through
   different speeds when a direction bit is held. */
void update_layer_scroll_state(uint32_t *p_scroll_state, uint32_t *p_scroll_step)
{
	uint16_t scroll_state = (uint16_t)*p_scroll_state;
	uint16_t scroll_step = (uint16_t)*p_scroll_step;
	uint16_t repeat_count_slow = 0, repeat_count_medium = 0, repeat_count_fast = 0, repeat_count_fastest = 0;

	if ((p1_controls & 0x10u) != 0u)
		scroll_state = 0x10u;
	if ((p1_controls & 0x20u) != 0u)
		sprite_editor_blink = 1u;
	if ((p1_controls & 4u) != 0u)
	{
		if ((p1_controls_last & 4u) == 0u)
		{
			scroll_step = 1u;
			sprite_editor_repeat = 0xAu;
		}
		else
		{
			repeat_count_slow = sprite_editor_repeat;
			sprite_editor_repeat = repeat_count_slow - 1u;
			if (repeat_count_slow == 1u)
			{
				scroll_step = 1u;
				sprite_editor_repeat = 0xAu;
			}
		}
	}
	else if ((p1_controls & 8u) != 0u)
	{
		if ((p1_controls_last & 8u) == 0u)
		{
			scroll_step = 2u;
			sprite_editor_repeat = 0xAu;
		}
		else
		{
			repeat_count_medium = sprite_editor_repeat;
			sprite_editor_repeat = repeat_count_medium - 1u;
			if (repeat_count_medium == 1u)
			{
				scroll_step = 2u;
				sprite_editor_repeat = 0xAu;
			}
		}
	}
	else if ((p1_controls & 2u) != 0u)
	{
		if ((p1_controls_last & 2u) == 0u)
		{
			scroll_step = 3u;
			sprite_editor_repeat = 0xCu;
		}
		else
		{
			repeat_count_fast = sprite_editor_repeat;
			sprite_editor_repeat = repeat_count_fast - 1u;
			if (repeat_count_fast == 1u)
			{
				scroll_step = 3u;
				sprite_editor_repeat = 0xCu;
			}
		}
	}
	else if ((p1_controls & 1u) != 0u)
	{
		if ((p1_controls_last & 1u) == 0u)
		{
			scroll_step = 4u;
			sprite_editor_repeat = 0xCu;
		}
		else
		{
			repeat_count_fastest = sprite_editor_repeat;
			sprite_editor_repeat = repeat_count_fastest - 1u;
			if (repeat_count_fastest == 1u)
			{
				scroll_step = 4u;
				sprite_editor_repeat = 0xCu;
			}
		}
	}
	*p_scroll_state = (*p_scroll_state & 0xFFFF0000u) | scroll_state;
	*p_scroll_step = (*p_scroll_step & 0xFFFF0000u) | scroll_step;
}

/* Reads the scroll layer data from video memory into the shadow variables. */
uint32_t read_scroll_layer_data(void)
{
	uint32_t scroll_wrapped = 0;
	uint32_t scroll_address = 0;

	get_scroll_position(&scroll_address, &scroll_wrapped);
	sprite_editor_priority = (sprite_editor_priority & 0xFF00u) | (mem_read8(scroll_address + 1u) & 0xFFu);
	sprite_editor_attributes = (sprite_editor_attributes & 0xFF00u) | (mem_read8(scroll_address) & 0xFFu);
	sprite_editor_code = mem_read16(scroll_address + 4u);
	sprite_editor_colour = (sprite_editor_colour & 0xFF00u) | (mem_read8(scroll_address + 0x19u) & 0xFFu);
	sprite_editor_x = mem_read16(scroll_address + 0xCu);
	sprite_editor_y = mem_read16(scroll_address + 8u);
	sprite_editor_zoom_y = mem_read16(scroll_address + 0x10u);
	sprite_editor_zoom_x = mem_read16(scroll_address + 0x14u);
	sprite_editor_effect = (sprite_editor_effect & 0xFF00u) | (mem_read8(scroll_address + 0x18u) & 0xFFu);
	return scroll_wrapped;
}

/* Writes the scroll layer data from the shadow variables to video memory. */
uint32_t write_scroll_layer_data(void)
{
	uint32_t scroll_wrapped = 0;
	uint32_t scroll_address = 0;

	get_scroll_position(&scroll_address, &scroll_wrapped);
	mem_write8(scroll_address + 1u, (uint8_t)sprite_editor_priority);
	mem_write8(scroll_address, (uint8_t)sprite_editor_attributes);
	mem_write16(scroll_address + 4u, sprite_editor_code);
	mem_write8(scroll_address + 0x19u, (uint8_t)sprite_editor_colour);
	mem_write16(scroll_address + 0xCu, sprite_editor_x);
	mem_write16(scroll_address + 8u, sprite_editor_y);
	mem_write16(scroll_address + 0x10u, sprite_editor_zoom_y);
	mem_write16(scroll_address + 0x14u, sprite_editor_zoom_x);
	mem_write8(scroll_address + 0x18u, (uint8_t)sprite_editor_effect);
	return scroll_wrapped;
}

/* Reads a single byte from the scroll layer's video memory into the shadow variable. */
uint32_t read_scroll_layer_byte(void)
{
	uint32_t scroll_wrapped = 0;
	uint32_t scroll_address = 0;

	get_scroll_position(&scroll_address, &scroll_wrapped);
	sprite_editor_flags = mem_read8(scroll_address);
	return scroll_wrapped;
}

/* Writes the shadow byte to the scroll layer, or reads back the scroll position and toggles its high bit
   when the corresponding flag is set. */
uint32_t update_scroll_layer(uint32_t scroll_wrapped)
{
	uint32_t scroll_address = 0;

	if ((sprite_editor_flags & 0x80u) == 0u)
		return scroll_wrapped;
	if (sprite_editor_blink == 0u)
		return write_scroll_layer_byte();
	get_scroll_position(&scroll_address, &scroll_wrapped);
	mem_write8(scroll_address, mem_read8(scroll_address) & 0x7Fu);
	if ((vblank_count & 1u) != 0u)
		mem_write8(scroll_address, mem_read8(scroll_address) | 0x80u);
	return scroll_wrapped;
}

/* Writes the shadow byte value to the scroll layer's video memory. */
uint32_t write_scroll_layer_byte(void)
{
	uint32_t scroll_wrapped = 0;
	uint32_t scroll_address = 0;

	get_scroll_position(&scroll_address, &scroll_wrapped);
	mem_write8(scroll_address, sprite_editor_flags);
	return scroll_wrapped;
}

/* Calculates the scroll offset from the position counter and returns the corresponding tile address. */
void get_scroll_position(uint32_t *p_scroll_address, uint32_t *p_scroll_wrapped)
{
	uint32_t scroll_wrapped = *p_scroll_wrapped;
	uint32_t carry = 0;
	uint32_t scroll_position_counter = 0;

	scroll_position_counter = sprite_editor_index;
	carry = (scroll_position_counter >> 9) & 1u;
	scroll_wrapped = carry;
	scroll_position_counter = (uint16_t)(scroll_position_counter << 7);
	*p_scroll_address = 0x180000u + scroll_position_counter;
	*p_scroll_wrapped = scroll_wrapped;
}

/* Reads a hex format word from the data stream, then writes the score digits for the current wave into
   the display buffer at each slot position. */
void draw_wave_score_display(uint32_t extend)
{
	uint8_t digit = 0;
	uint16_t score_value = 0;
	uint32_t buffer_pointer = 0, data_pointer = 0, ignored = 0;

	data_pointer = text_00c1c8_ADDRESS;
	read_hex_word_from_data(&ignored, &data_pointer, &extend);
	if (sprite_editor_page != 0u || (vblank_count & 7u) != 0u)
	{
		score_value = sprite_editor_index;
		buffer_pointer = data_00c2b8;
		extend = write_score_digits(score_value, buffer_pointer);
	}
	if (sprite_editor_page != 1u || (vblank_count & 7u) != 0u)
	{
		score_value = sprite_editor_priority;
		buffer_pointer = data_00c2bc;
		extend = write_score_digits(score_value, buffer_pointer);
	}
	if (sprite_editor_page != 2u || (vblank_count & 7u) != 0u)
	{
		score_value = sprite_editor_attributes;
		buffer_pointer = data_00c2c0;
		extend = write_score_digits(score_value, buffer_pointer);
	}
	if (sprite_editor_page != 3u || (vblank_count & 7u) != 0u)
	{
		score_value = sprite_editor_code;
		buffer_pointer = data_00c2c4;
		write_wave_score_digits(score_value, buffer_pointer, extend);
	}
	if (sprite_editor_page != 4u || (vblank_count & 7u) != 0u)
	{
		score_value = sprite_editor_colour;
		buffer_pointer = data_00c2c8;
		extend = write_score_digits(score_value, buffer_pointer);
	}
	if (sprite_editor_page != 5u || (vblank_count & 7u) != 0u)
	{
		score_value = sprite_editor_x;
		buffer_pointer = data_00c2cc;
		write_score_high_byte(score_value, buffer_pointer);
	}
	if (sprite_editor_page != 6u || (vblank_count & 7u) != 0u)
	{
		score_value = sprite_editor_y;
		buffer_pointer = data_00c2d0;
		write_score_high_byte(score_value, buffer_pointer);
	}
	if (sprite_editor_page != 7u || (vblank_count & 7u) != 0u)
	{
		score_value = sprite_editor_zoom_y;
		buffer_pointer = data_00c2d4;
		write_score_high_byte(score_value, buffer_pointer);
	}
	if (sprite_editor_page != 8u || (vblank_count & 7u) != 0u)
	{
		score_value = sprite_editor_zoom_x;
		buffer_pointer = data_00c2d8;
		write_score_high_byte(score_value, buffer_pointer);
	}
	if (sprite_editor_page != 9u || (vblank_count & 7u) != 0u)
	{
		digit = (uint8_t)sprite_editor_effect;
		buffer_pointer = data_00c2dc;
		extend = write_bcd_digit_to_buffer(digit, buffer_pointer, extend);
	}
	if (sprite_editor_page != 0xAu || (vblank_count & 7u) != 0u)
	{
		score_value = sprite_editor_code_step;
		buffer_pointer = data_00c2e0;
		extend = write_score_digits(score_value, buffer_pointer);
	}
}
