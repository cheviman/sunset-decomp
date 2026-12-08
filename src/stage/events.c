/**
 *    Name:        stage/events.c
 *    Description: a stage's events as it scrolls: the commands that bring in objects and change its state
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Dispatches the current wave state through start_wave_playback, advance_wave_step_when_idle, or
   update_player_countdown, then resets the wave on start. */
void dispatch_wave_state(void)
{
	switch ((uint32_t)(int8_t)(uint8_t)unk_104002)
	{
	case 0:
		start_wave_playback();
		break;
	case 1:
		advance_wave_step_when_idle();
		break;
	case 2:
		update_player_countdown();
		break;
	}
	reset_wave_on_start();
}

/* Resets the scroll and wave state, sends the sound command for the wave, and writes the first wave
   value into the buffer. */
void start_wave_playback(void)
{
	uint8_t value = 0;
	uint16_t value_2 = 0;

	unk_1040A4 = 0u;
	io_write8(TILES_603E00, 0u);
	io_write8(TILES_603B00, 0u);
	set_scroll_direction();
	unk_10418C = 0u;
	value = 0xFAu;
	if (unk_104394 != 0u)
		value = 0xFBu;
	enqueue_sound_byte(value);
	unk_104164 = 1u;
	unk_104002 = (unk_104002 & 0xFF00u) | ((uint8_t)unk_104002 + 1u & 0xFFu);
	unk_104136++;
	value_2 = 1u;
	advance_wave_buffer(value_2);
}

/* Advances the wave step counter when the wave playback counter is zero, and sets the ready flag. */
void advance_wave_step_when_idle(void)
{
	if (unk_104136 == 0u)
	{
		set_flag_one();
		unk_104002 = (unk_104002 & 0xFF00u) | ((uint8_t)unk_104002 + 1u & 0xFFu);
	}
}

/* Sets a single-byte work-RAM flag to one, marking a state or condition for later use. */
void set_flag_one(void)
{
	unk_104004 = 1u;
}

/* Decrements the player countdown; when it reaches one, or the game is not waiting, or a scroll
   condition holds, it advances the frame counter and clears the low byte of the state word. */
void update_player_countdown(void)
{
	uint8_t t1 = 0;

	t1 = unk_104004;
	unk_104004 = t1 - 1u;
	if (t1 == 1u || unk_10404C != 0u || (((unk_104058 | unk_104059 | unk_10405A | unk_10405B) & 0x30u) != 0u && unk_104380 != 0u))
	{
		unk_104001++;
		unk_104002 &= 0xFF00u;
		return;
	}
}

/* Sets the scroll direction and flips the sprite display mode, toggling between normal and reversed scan
   order for the background and sprite layers. */
void set_scroll_direction(void)
{
	uint8_t d6 = 0, d7 = 0;

	d7 = unk_1040A7 & ~1u;
	d6 = unk_1040AC & ~3u;
	io_write8(0x5A0000u, 3u);
	io_write8(SPRITE_CONTROL_5A0001, 0xA3u);
	io_write8(SPRITE_CONTROL_5A0004, 2u);
	io_write8(SPRITE_CONTROL_5A0005, 0xF9u);
	if (unk_10439E != 0u)
	{
		d7 ^= 1u;
		d6 ^= 3u;
		io_write8(0x5A0000u, 0u);
		io_write8(SPRITE_CONTROL_5A0001, 0x5Du);
		io_write8(SPRITE_CONTROL_5A0004, 3u);
		io_write8(SPRITE_CONTROL_5A0005, 0xF9u);
	}
	unk_1040A7 = d7;
	io_write8(TILES_603D00, d7);
	unk_1040AC = d6;
	io_write8(SPRITE_CONTROL_5A0009, d6);
}

/* Dispatches the score-screen state machine, processes player wave input, and advances to the next
   screen state when the transition flag is set. */
void dispatch_score_screen_state(uint32_t input_byte, uint32_t input_word, uint32_t input_word_high, uint32_t input_word_mid, uint32_t input_word_low)
{
	uint8_t sound_byte = 0;

	switch ((uint32_t)(int8_t)(uint8_t)unk_104002)
	{
	case 0:
		reset_score_display();
		break;
	case 1:
		dispatch_wave_display_step();
		break;
	case 2:
		advance_score_display_counter();
		break;
	case 3:
		reset_score_state_if_needed();
		break;
	case 4:
		dispatch_wave_screen_state();
		break;
	case 5:
		dispatch_wave_main_state(input_byte, input_word, input_word_high, input_word_mid, input_word_low);
		break;
	case 6:
		tick_score_display_subcounter();
		break;
	case 7:
		run_score_state_machine();
		break;
	case 8:
		run_wave_progress_phase();
		break;
	case 9:
		run_wave_state();
		break;
	}
	process_wave_player_input();
	if (unk_1041E0 != 0u)
	{
		sound_byte = 0u;
		queue_or_play_sound(sound_byte, 0u);
		unk_104002 &= 0xFF00u;
		unk_104005 = 0u;
		unk_104007 = 0u;
		unk_104009 = 0u;
		unk_104001++;
	}
	reset_wave_on_start();
}

/* Dispatches the wave state, clearing score and sound when the score flag is set. */
void run_wave_state(void)
{
	if (unk_10404C != 0u)
	{
		clear_score_and_sound();
		return;
	}
	switch ((uint32_t)(int8_t)unk_104005)
	{
	case 0:
		advance_display_sequence();
		return;
	case 1:
		restart_scroll_when_wave_idle();
		return;
	case 2:
		reset_player_countdown();
		return;
	}
}

/* Clears the display RAM, advances the display sequence counter, queues a wave buffer entry, and
   increments the display step counter. */
void advance_display_sequence(void)
{
	uint16_t value = 0;

	clear_all_display_ram();
	unk_104136++;
	value = 7u;
	advance_wave_buffer(value);
	unk_104005++;
}

/* Reinitialises the scroll state and advances the wave step counter when the wave playback counter is
   zero. */
void restart_scroll_when_wave_idle(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	if (unk_104136 == 0u)
	{
		init_scroll_state(&ignored, &ignored_2);
		set_flag_one();
		unk_104005++;
	}
}

/* Decrements the player countdown and when it reaches one, clears the low byte of the state word and
   zeroes all four player position fields. */
void reset_player_countdown(void)
{
	uint8_t t1 = 0;

	t1 = unk_104004;
	unk_104004 = t1 - 1u;
	if (t1 == 1u)
	{
		unk_104002 &= 0xFF00u;
		unk_104005 = 0u;
		unk_104007 = 0u;
		unk_104009 = 0u;
		unk_10400B = 0u;
	}
}

/* Resets the scroll tile pointers to the base address, zeroes the scroll offsets and tile map layer
   registers, and clears the scroll state variables. */
void init_scroll_state(uint32_t *p_scroll_index, uint32_t *p_map_index)
{
	io_write8(TILES_603900, 0u);
	AT32(unk_1040C8, -3) = 0x60000u;
	unk_1040D8 = 0x60000u;
	unk_1040CC = 0u;
	unk_1040DC = 0u;
	unk_1040D0 = 0x60000u;
	unk_1040D4 = 0u;
	unk_1040E0 = 0x60000u;
	unk_1040F0 = 0x60000u;
	unk_1040E4 = 0u;
	unk_1040F4 = 0u;
	unk_1040E8 = 0x60000u;
	unk_1040EC = 0u;
	unk_104080 = 0x60000u;
	unk_104090 = 0x60000u;
	unk_104084 = 0u;
	unk_104094 = 0u;
	unk_104088 = 0x60000u;
	unk_10408C = 0u;
	unk_1040F8 = 0u;
	unk_1040FC = 0u;
	unk_104100 = 0u;
	unk_104104 = 0u;
	unk_104108 = 0u;
	unk_10410C = 0u;
	unk_104110 = 0u;
	unk_104112 = 0u;
	unk_104114 = 0u;
	unk_104116 = 0u;
	unk_104118 = 0u;
	unk_10411A = 0u;
	io_write8(TILES_603400, 6u);
	*p_scroll_index = 0u;
	io_write8(TILES_603402, 0u);
	io_write8(TILES_603018, 0u);
	io_write8(TILES_603401, 6u);
	*p_map_index = 0u;
	io_write8(TILES_603403, 0u);
	r74 = 0u;
	io_write8(TILES_603019, 0u);
}

/* Resets the wave animation state variables and sound counter, and cycles the wave palette index to
   begin a new wave sequence. */
void restart_wave_sequence(void)
{
	uint8_t sound_byte = 0;

	unk_104195++;
	if (unk_104195 >= 2u)
		unk_104195 = 0u;
	sound_byte = 0u;
	queue_or_play_sound(sound_byte, 0u);
	unk_104171 = 0u;
	unk_104170 = 0u;
	unk_104172 = 0u;
	unk_104173 = 0u;
	unk_104002 = (unk_104002 & 0xFF00u) | ((uint8_t)unk_104002 + 1u & 0xFFu);
	unk_104005 = 0u;
	unk_104007 = 0u;
	unk_104009 = 0u;
	unk_10400B = 0u;
}

/* Advances the score display sub-counter and clears the score and sound when the score is being reset,
   otherwise checks the sub-counter and ticks the low score byte. */
void tick_score_display_subcounter(void)
{
	if (unk_10404C != 0u)
	{
		clear_score_and_sound();
		return;
	}
	switch ((uint32_t)(int8_t)unk_104005)
	{
	case 0:
		break;
	}
	advance_score_counter_low();
}

/* Advances the low byte of the main score counter and resets the score display sub-counters to zero. */
void advance_score_counter_low(void)
{
	unk_104002 = (unk_104002 & 0xFF00u) | ((uint8_t)unk_104002 + 1u & 0xFFu);
	unk_104005 = 0u;
	unk_104007 = 0u;
	unk_104009 = 0u;
}

/* Runs the score-entry state machine, dispatching one of seven states each frame or clearing the display
   when the reset flag is active. */
void run_score_state_machine(void)
{
	if (unk_10404C != 0u)
	{
		clear_score_and_sound();
		return;
	}
	switch ((uint32_t)(int8_t)unk_104005)
	{
	case 0:
		advance_wave_frame();
		break;
	case 1:
		init_scroll_on_score_reset();
		break;
	case 2:
		advance_player_timer();
		break;
	case 3:
		increment_timer_counter();
		break;
	case 4:
		advance_timer_when_active();
		break;
	case 5:
		run_high_score_phase();
		break;
	case 6:
		reset_short_timer_counters();
		break;
	}
}

/* Clears the display, increments the wave frame counter, advances the wave buffer with a step value, and
   increments the main frame counter. */
void advance_wave_frame(void)
{
	uint16_t value = 0;

	clear_all_display_ram();
	unk_104136++;
	value = 7u;
	advance_wave_buffer(value);
	unk_104005++;
}

/* Increments the score display sub-counter and reinitialises the scroll state when the scroll reset flag
   is not set. */
void init_scroll_on_score_reset(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	if (unk_104136 == 0u)
	{
		unk_104005++;
		set_scroll_direction();
		init_scroll_state(&ignored, &ignored_2);
	}
}

/* Increments the low byte of the player timer counter. */
void advance_player_timer(void)
{
	unk_104005++;
}

/* Increments the low byte of the player timer counter. */
void increment_timer_counter(void)
{
	unk_104005++;
}

/* Increments the player timer counter only when the active flag is zero. */
void advance_timer_when_active(void)
{
	if (unk_104136 == 0u)
		unk_104005++;
}

/* Dispatches the high-score phase: initialises the display or draws the next high-score entry depending
   on the phase counter. */
void run_high_score_phase(void)
{
	skip_score_screen_step();
	switch ((uint32_t)(int8_t)unk_104009)
	{
	case 0:
		handle_wave_init_state();
		return;
	case 1:
		process_and_draw_high_scores();
		return;
	}
}

/* Increments the high byte of the timer counter and clears four short timer bytes. */
void reset_short_timer_counters(void)
{
	unk_104002 = (unk_104002 & 0xFF00u) | ((uint8_t)unk_104002 + 1u & 0xFFu);
	unk_104005 = 0u;
	unk_104007 = 0u;
	unk_104009 = 0u;
	unk_10400B = 0u;
}

/* Runs the wave progress phase: clears the score and sound when the flag is set, otherwise resets
   progress, advances the timer, or runs the stage setup step. */
void run_wave_progress_phase(void)
{
	if (unk_10404C != 0u)
	{
		clear_score_and_sound();
		return;
	}
	switch ((uint32_t)(int8_t)unk_104005)
	{
	case 0:
		reset_wave_progress();
		break;
	case 1:
		advance_timer_if_inactive();
		break;
	case 2:
		run_stage_setup_with_timers();
		break;
	}
}

/* Resets the wave state by clearing timers and display RAM when not paused, or only resets timers when
   the pause flag is set. */
void reset_wave_progress(void)
{
	uint16_t value = 0;

	if (unk_104160 != 0u)
	{
		reset_long_timer_counters();
		return;
	}
	unk_104136++;
	value = 7u;
	advance_wave_buffer(value);
	clear_all_display_ram();
	clear_sprite_ram_pattern();
	unk_104005++;
	unk_104006 = 0u;
	unk_104007 = 0u;
	unk_104008 = 0u;
	unk_104009 = 0u;
	unk_10400A = 0u;
	unk_10400B = 0u;
	unk_10400C = 0u;
	unk_10400D = 0u;
	unk_10400E = 0u;
	unk_10400F = 0u;
}

/* Increments the player timer counter only when the active flag is zero. */
void advance_timer_if_inactive(void)
{
	if (unk_104136 == 0u)
		unk_104005++;
}

/* Runs the current stage setup step, then resets the long timer counters when the timer flag is clear. */
void run_stage_setup_with_timers(void)
{
	run_stage_setup_step();
	if (unk_106157 != 0u)
		return;
	reset_long_timer_counters();
}

/* Increments the high byte of the timer counter and clears twelve timer bytes. */
void reset_long_timer_counters(void)
{
	unk_104002 = (unk_104002 & 0xFF00u) | ((uint8_t)unk_104002 + 1u & 0xFFu);
	unk_104004 = 0u;
	unk_104005 = 0u;
	unk_104006 = 0u;
	unk_104007 = 0u;
	unk_104008 = 0u;
	unk_104009 = 0u;
	unk_10400A = 0u;
	unk_10400B = 0u;
	unk_10400C = 0u;
	unk_10400D = 0u;
	unk_10400E = 0u;
	unk_10400F = 0u;
}

/* Resets stage object counters and sets up wave spawn table pointers and shift values from the current
   stage index. */
void init_wave_spawn_pointers(void)
{
	uint16_t d7 = 0;

	reset_stage_object_counters();
	d7 = (uint16_t)((uint32_t)(int8_t)unk_104300 << 3);
	unk_105A00 = TABLE32(spawn_lists, (uint32_t)(int16_t)d7);
	unk_105A04 = TABLE32(spawn_lists, 0x4u + (uint32_t)(int16_t)d7);
	d7 = (uint16_t)((uint32_t)(int8_t)unk_104300 << 1);
	unk_105A08 = TABLE8(spawn_list_shifts, (uint32_t)(int16_t)d7);
	unk_105A09 = TABLE8(spawn_list_shifts, 0x1u + (uint32_t)(int16_t)d7);
}

/* Allocates wave entries for the stage, placing a foreground wave and optionally a background wave into
   the entry table. */
void allocate_initial_wave_entries(uint32_t *p_object_type, uint32_t *p_shift_amount, uint32_t *p_available_space, uint32_t *p_wave_flags, uint32_t *p_wave_data, uint32_t *p_entry_table)
{
	uint32_t object_type = *p_object_type;
	uint8_t shift_amount = (uint8_t)*p_shift_amount;
	uint32_t available_space = *p_available_space;
	uint32_t wave_data = *p_wave_data;
	uint32_t entry_table = *p_entry_table;
	uint32_t carry = 0, extend = 0;
	uint32_t d4 = 0, entry_table_2 = 0;

	wave_data = (wave_data & ~0xFFFFu) | 0x75Cu;
	unk_105A0A = wave_data;
	unk_1058FC = 0x100Bu;
	wave_data = (wave_data & ~0xFFFFu) | io_read16(PROTECTION_1C0800);
	if (io_read16(PROTECTION_1C0800) == 0x64u)
	{
		entry_table_2 = 0x105A10u;
		d4 = 0xFu;
		r76 = 0xFu;
		entry_table = unk_105A00;
		available_space = AT32(unk_106032, -2);
		carry = available_space + 0x100000u < available_space;
		extend = carry;
		available_space += 0x100000u;
		r79 = available_space;
		shift_amount = unk_105A08;
		object_type = 0u;
		r70 = 0u;
		allocate_wave_entry((uint8_t)object_type, shift_amount, available_space, extend, &d4, p_wave_flags, &wave_data, &entry_table_2, &entry_table);
		unk_105A00 = entry_table;
		if ((int16_t)((d4 & ~0xFF00u) | (r76 & 0xFF00u)) >= 0)
		{
			entry_table = unk_105A04;
			available_space = unk_106036;
			carry = available_space + 0x100000u < available_space;
			extend = carry;
			available_space += 0x100000u;
			r79 = available_space;
			shift_amount = unk_105A09;
			object_type = 0x40u;
			allocate_wave_entry((uint8_t)object_type, shift_amount, available_space, extend, &d4, p_wave_flags, &wave_data, &entry_table_2, &entry_table);
			unk_105A04 = entry_table;
		}
	}
	*p_object_type = object_type;
	*p_shift_amount = (*p_shift_amount & 0xFFFFFF00u) | shift_amount;
	*p_available_space = available_space;
	*p_wave_data = wave_data;
	*p_entry_table = entry_table;
}

/* Walks the wave data table and fills free entries with wave records, advancing through the data and
   stopping when the table is full or the data runs out. */
void allocate_wave_entry(uint8_t object_type, uint8_t shift_amount, uint32_t available_space, uint32_t extend, uint32_t *p_count, uint32_t *p_remaining_value, uint32_t *p_wave_flags, uint32_t *p_entry_table, uint32_t *p_wave_data)
{
	uint16_t count = (uint16_t)*p_count;
	uint32_t entry_table = *p_entry_table;
	uint32_t wave_data = *p_wave_data;
	uint32_t carry = 0;
	uint32_t remaining_value = 0, wave_flags = 0;
	uint16_t t2 = 0, t3 = 0;
	uint32_t t1 = 0;

	for (;;)
	{
		wave_flags = mem_read16(wave_data) & 0xFFC0u;
		wave_flags = m68k_shift(M68K_LSR, wave_flags, shift_amount & 0x3Fu, extend, 16);
		wave_flags = (wave_flags << 16) | (wave_flags >> 16);
		t1 = available_space & ~0xFFFFu;
		carry = t1 < wave_flags;
		extend = carry;
		remaining_value = t1 - wave_flags;
		if (t1 < wave_flags)
			break;
		wave_flags |= mem_read8(wave_data + 3u);
		if (((wave_flags & 1u) == 0u || unk_1041A1 >= 2u) && ((wave_flags & 2u) == 0u || unk_1041A1 >= 3u) && ((wave_flags & 4u) == 0u || unk_1041A1 >= 4u) && ((wave_flags & 8u) == 0u || unk_10430B != 0u))
		{
			while (mem_read8(entry_table) != 0u)
			{
				entry_table += 0x20u;
				t2 = ((count & ~0xFF00u) | (r76 & 0xFF00u)) - 1u;
				count = t2;
				r76 = count;
				if (t2 != 0xFFFFu)
					continue;
				r82 = remaining_value;
				r84 = remaining_value;
				*p_count = (*p_count & 0xFFFF0000u) | count;
				*p_remaining_value = remaining_value;
				*p_wave_flags = wave_flags;
				*p_entry_table = entry_table;
				*p_wave_data = wave_data;
				return;
			}
			mem_write8(entry_table, 3u);
			mem_write8(entry_table + 1u, object_type);
			remaining_value = 0u - remaining_value;
			mem_write32(entry_table + 0x12u, remaining_value);
			mem_write32(entry_table + 4u, remaining_value + 0x1B00000u);
			remaining_value = mem_read16(wave_data) & 0x3Fu;
			remaining_value = (uint16_t)(remaining_value << 3);
			wave_data += 2u;
			if (remaining_value >= 0x180u)
				remaining_value = (uint16_t)(int8_t)remaining_value;
			remaining_value = (remaining_value << 16) | (remaining_value >> 16);
			mem_write32(entry_table + 8u, remaining_value);
			wave_flags = (wave_flags & ~0xFFFFu) | mem_read16(wave_data);
			remaining_value |= (uint8_t)wave_flags;
			carry = ((uint16_t)wave_flags >> 5) & 1u;
			extend = carry;
			wave_flags = (wave_flags & ~0xFFFFu) | (uint16_t)((int16_t)wave_flags >> 6);
			mem_write16(entry_table + 0x16u, wave_flags);
			remaining_value = remaining_value & ~0xC0u;
			mem_write8(entry_table + 0x10u, remaining_value);
			mem_write8(entry_table + 2u, 0u);
			mem_write8(entry_table + 3u, 0u);
			entry_table += 0x20u;
			t3 = ((count & ~0xFF00u) | (r76 & 0xFF00u)) - 1u;
			count = t3;
			r76 = count;
			wave_data += 2u;
			if (t3 != 0xFFFFu)
				continue;
			break;
		}
		wave_data += 4u;
	}
	r82 = remaining_value;
	r84 = remaining_value;
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_remaining_value = remaining_value;
	*p_wave_flags = wave_flags;
	*p_entry_table = entry_table;
	*p_wave_data = wave_data;
}

/* Processes timed spawns and wave entries, then iterates the sprite RAM slots applying group speed
   offsets, updating wave entities, and dispatching each object's state handler. */
void run_wave_entity_step_loop(uint32_t *p_spawn_flags, uint32_t *p_level_data_ptr, uint32_t *p_level_flags, uint32_t *p_count, uint32_t *p_return_value, uint32_t *p_speed_y, uint32_t *p_group_speed_offset, uint32_t *p_spawn_table_ptr)
{
	uint32_t spawn_flags = *p_spawn_flags;
	uint32_t count = *p_count;
	uint32_t return_value = *p_return_value;
	uint32_t a0 = 0, d0 = 0, d6 = 0, d7 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t jump_target = 0;

	process_timed_spawns(p_level_data_ptr, p_level_flags, &count, p_speed_y, &d6, p_spawn_table_ptr);
	allocate_initial_wave_entries(p_level_flags, &count, p_speed_y, &d6, p_group_speed_offset, p_spawn_table_ptr);
	process_wave_spawn_slots(&spawn_flags, p_level_data_ptr, p_level_flags, &count, p_speed_y, &d6, p_group_speed_offset, p_spawn_table_ptr);
	a0 = SPRITE_RAM;
	do
	{
		if (io_read8(a0 + 2u) == 0u)
			a0 += 0x80u;
		else
		{
			apply_group_speed_offset(*p_group_speed_offset, a0);
			update_wave_entity(a0, &spawn_flags, p_level_data_ptr, p_level_flags, &d6);
			d7 = (uint16_t)((uint32_t)(int8_t)io_read8(a0 + 0x31u) << 2);
			r49 = a0 + 0x80u;
			jump_target = TABLE32(data_014f98, (uint32_t)(int16_t)((uint32_t)(int8_t)io_read8(a0 + 0x20u) << 2));
			switch (jump_target)
			{
			case run_object_state_handler_ADDRESS:
				return_value = run_object_state_handler(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_state_table_ADDRESS:
				return_value = dispatch_state_table(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_state_variant_ADDRESS:
				return_value = dispatch_state_variant(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_state_alt_ADDRESS:
				return_value = dispatch_state_alt(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_wave_phase_ADDRESS:
				dispatch_wave_phase((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_wave_action_state_ADDRESS:
				dispatch_wave_action_state((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_boss_phase_ADDRESS:
				return_value = dispatch_boss_phase(return_value, (uint16_t)d7, a0);
				break;
			case enemy_step_dispatch_ADDRESS:
				enemy_step_dispatch(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dark_horse_step_dispatch_ADDRESS:
				dark_horse_step_dispatch(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_load_type_14_ADDRESS:
				return_value = dispatch_load_type_14(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_load_type_15_ADDRESS:
				return_value = dispatch_load_type_15(return_value, (uint16_t)d7, a0);
				break;
			case load_boss_and_check_bounds_ADDRESS:
				return_value = load_boss_and_check_bounds(return_value, (uint16_t)d7, a0);
				break;
			case spawn_object_and_check_bounds_ADDRESS:
				return_value = spawn_object_and_check_bounds(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_load_type_16_ADDRESS:
				return_value = dispatch_load_type_16(return_value, (uint16_t)d7, a0);
				break;
			case handle_state_a_ADDRESS:
				return_value = handle_state_a(return_value, (uint16_t)d7, a0);
				break;
			case handle_state_b_ADDRESS:
				return_value = handle_state_b(return_value, (uint16_t)d7, a0);
				break;
			case set_object_by_variant_ADDRESS:
				set_object_by_variant((uint16_t)d7, a0);
				break;
			case dark_horse_state_dispatch_ADDRESS:
				return_value = dark_horse_state_dispatch(return_value, (uint16_t)d7, a0);
				break;
			case step_object_phase_ADDRESS:
				return_value = step_object_phase(return_value, (uint16_t)d7, a0);
				break;
			case run_boss_state_handler_ADDRESS:
				return_value = run_boss_state_handler(return_value, (uint16_t)d7, a0);
				break;
			case type_45_physics_update_ADDRESS:
				return_value = type_45_physics_update(return_value, (uint16_t)d7, a0);
				break;
			case type_46_physics_update_ADDRESS:
				return_value = type_46_physics_update(return_value, (uint16_t)d7, a0);
				break;
			case configure_group_spawn_part_ADDRESS:
				configure_group_spawn_part((uint16_t)d7, a0, &return_value, p_speed_y, &d6);
				break;
			case spawn_handler_dispatch_ADDRESS:
				return_value = spawn_handler_dispatch(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_group_part_action_ADDRESS:
				return_value = dispatch_group_part_action(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_boss_state_ADDRESS:
				return_value = dispatch_boss_state(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_group_part_four_states_ADDRESS:
				dispatch_group_part_four_states(count, d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_group_part_five_states_ADDRESS:
				dispatch_group_part_five_states(count, d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case update_group_part_sprite_collision_ADDRESS:
				update_group_part_sprite_collision(count, d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_group_part_c_states_ADDRESS:
				dispatch_group_part_c_states(count, d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_group_part_d_states_ADDRESS:
				dispatch_group_part_d_states(count, d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_group_part_e_states_ADDRESS:
				dispatch_group_part_e_states(count, d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_group_part_type_f_state_ADDRESS:
				dispatch_group_part_type_f_state(count, d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_group_part_type_e_state_ADDRESS:
				dispatch_group_part_type_e_state(count, d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_group_part_directional_state_ADDRESS:
				dispatch_group_part_directional_state(count, d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_group_part_type_b_state_ADDRESS:
				dispatch_group_part_type_b_state(count, a0, &return_value, p_speed_y, &d6, &d7, p_spawn_table_ptr);
				break;
			case dispatch_enemy_type_0x0e_state_ADDRESS:
				dispatch_enemy_type_0x0e_state((uint16_t)d7, a0, &return_value, p_speed_y, &d6);
				break;
			case dispatch_enemy_type_0x0f_state_ADDRESS:
				dispatch_enemy_type_0x0f_state((uint16_t)d7, a0, &return_value, p_speed_y, &d6);
				break;
			case dispatch_group_part_state_table_ADDRESS:
				dispatch_group_part_state_table((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_group_part_walk_ADDRESS:
				dispatch_group_part_walk((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_group_part_large_step_ADDRESS:
				dispatch_group_part_large_step((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_group_part_init_ADDRESS:
				dispatch_group_part_init((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_group_part_medium_step_ADDRESS:
				dispatch_group_part_medium_step((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_group_part_init_from_table_ADDRESS:
				dispatch_group_part_init_from_table((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_object_spawn_states_ADDRESS:
				dispatch_object_spawn_states((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_load_from_part_records_ADDRESS:
				return_value = dispatch_load_from_part_records(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_load_first_variant_ADDRESS:
				return_value = dispatch_load_first_variant(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_load_next_variant_ADDRESS:
				return_value = dispatch_load_next_variant(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_load_variant_two_ADDRESS:
				return_value = dispatch_load_variant_two(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_type_33_state_ADDRESS:
				return_value = dispatch_type_33_state(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_scroll_enemy_states_ADDRESS:
				dispatch_scroll_enemy_states((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_hit_enemy_states_ADDRESS:
				dispatch_hit_enemy_states((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_stumble_enemy_states_ADDRESS:
				dispatch_stumble_enemy_states((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_rider_state_table_ADDRESS:
				dispatch_rider_state_table((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_enemy_group_action_ADDRESS:
				dispatch_enemy_group_action(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_explosion_state_ADDRESS:
				return_value = dispatch_explosion_state(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_blood_effect_state_ADDRESS:
				dispatch_blood_effect_state(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_dust_effect_state_ADDRESS:
				dispatch_dust_effect_state(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_debris_effect_state_ADDRESS:
				dispatch_debris_effect_state((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_type_minus_62_state_ADDRESS:
				return_value = dispatch_type_minus_62_state(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_type_minus_46_state_ADDRESS:
				return_value = dispatch_type_minus_46_state(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_type_minus_67_state_ADDRESS:
				return_value = dispatch_type_minus_67_state(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_type_minus_73_state_ADDRESS:
				return_value = dispatch_type_minus_73_state(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_type_80_state_ADDRESS:
				dispatch_type_80_state((uint16_t)d7, a0, p_level_data_ptr, p_level_flags, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case run_type_80_state_handler_ADDRESS:
				run_type_80_state_handler((uint16_t)d7, a0, p_level_data_ptr, p_level_flags, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case run_type_80_flagged_state_handler_ADDRESS:
				run_type_80_flagged_state_handler((uint16_t)d7, a0, p_level_data_ptr, p_level_flags, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_wave_state_handler_ADDRESS:
				dispatch_wave_state_handler((uint16_t)d7, a0, p_level_data_ptr, p_level_flags, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_type_82_handler_ADDRESS:
				dispatch_type_82_handler((uint16_t)d7, a0, p_level_data_ptr, p_level_flags, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_enemy_44_handler_ADDRESS:
				dispatch_enemy_44_handler((uint16_t)d7, a0, p_level_data_ptr, p_level_flags, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_flagged_enemy_handler_ADDRESS:
				dispatch_flagged_enemy_handler((uint16_t)d7, a0, p_level_data_ptr, p_level_flags, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case spawn_or_update_type_46_ADDRESS:
				return_value = spawn_or_update_type_46(return_value, (uint16_t)d7, a0);
				break;
			case spawn_or_update_type_47_ADDRESS:
				return_value = spawn_or_update_type_47(return_value, (uint16_t)d7, a0);
				break;
			case spawn_or_update_type_48_ADDRESS:
				return_value = spawn_or_update_type_48(return_value, (uint16_t)d7, a0);
				break;
			case spawn_or_update_type_minus_89_ADDRESS:
				return_value = spawn_or_update_type_minus_89(return_value, (uint16_t)d7, a0);
				break;
			case spawn_or_update_type_minus_90_ADDRESS:
				return_value = spawn_or_update_type_minus_90(return_value, (uint16_t)d7, a0);
				break;
			case scenery_step_handler_ADDRESS:
				scenery_step_handler((uint16_t)d7, a0, p_level_data_ptr, p_level_flags, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case stage_step_handler_ADDRESS:
				stage_step_handler((uint16_t)d7, a0, p_level_data_ptr, p_level_flags, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case part_scenery_step_handler_ADDRESS:
				return_value = part_scenery_step_handler(return_value, (uint16_t)d7, a0);
				break;
			case type_minus_97_step_handler_ADDRESS:
				return_value = type_minus_97_step_handler(return_value, (uint16_t)d7, a0);
				break;
			case scenery_state_handler_one_ADDRESS:
				return_value = scenery_state_handler_one(return_value, (uint16_t)d7, a0);
				break;
			case handle_scenery_spawn_state_ADDRESS:
				return_value = handle_scenery_spawn_state(return_value, (uint16_t)d7, a0);
				break;
			case scenery_state_handler_three_ADDRESS:
				return_value = scenery_state_handler_three(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_scenery_state_ADDRESS:
				return_value = dispatch_scenery_state(return_value, (uint16_t)d7, a0);
				break;
			case run_scenery_b28_state_handler_ADDRESS:
				run_scenery_b28_state_handler(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case run_scenery_94_state_handler_ADDRESS:
				run_scenery_94_state_handler(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case run_type_minus_94_state_handler_ADDRESS:
				run_type_minus_94_state_handler(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_scenery_type_1_state_ADDRESS:
				dispatch_scenery_type_1_state(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_scenery_type_2_state_ADDRESS:
				dispatch_scenery_type_2_state(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case run_scenery_type_3_states_ADDRESS:
				run_scenery_type_3_states(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case run_scenery_type_4_states_ADDRESS:
				run_scenery_type_4_states(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case run_scenery_type_5_states_ADDRESS:
				run_scenery_type_5_states(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case run_scenery_type_6_states_ADDRESS:
				run_scenery_type_6_states(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case run_generic_object_states_ADDRESS:
				run_generic_object_states(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_scenery_state_table_ADDRESS:
				dispatch_scenery_state_table(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case run_rider_scenery_states_ADDRESS:
				run_rider_scenery_states(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_scenery_state_handler_ADDRESS:
				dispatch_scenery_state_handler(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_scenery_left_step_ADDRESS:
				dispatch_scenery_left_step((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_scenery_up_step_ADDRESS:
				dispatch_scenery_up_step((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_entity_event_ADDRESS:
				return_value = dispatch_entity_event(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_spawn_type_four_ADDRESS:
				return_value = dispatch_spawn_type_four(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_spawn_type_one_ADDRESS:
				return_value = dispatch_spawn_type_one(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_spawn_type_two_ADDRESS:
				return_value = dispatch_spawn_type_two(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_train_car_state_ADDRESS:
				dispatch_train_car_state((uint16_t)d7, a0, p_level_flags, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_wave_entity_action_ADDRESS:
				return_value = dispatch_wave_entity_action(return_value, (uint16_t)d7, a0);
				break;
			case run_state_handler_ADDRESS:
				run_state_handler(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_effect_step_ADDRESS:
				return_value = dispatch_effect_step(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_type_72_handler_ADDRESS:
				dispatch_type_72_handler((uint16_t)d7, a0, p_level_data_ptr, p_level_flags, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_boss_wave_handler_ADDRESS:
				dispatch_boss_wave_handler((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_boss_type_handler_ADDRESS:
				return_value = dispatch_boss_type_handler(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_object_spawn_command_ADDRESS:
				return_value = dispatch_object_spawn_command(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_train_stage_handler_ADDRESS:
				dispatch_train_stage_handler((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case run_train_part_state_ADDRESS:
				run_train_part_state((uint16_t)d7, a0, &return_value, p_speed_y, &d6);
				break;
			case run_train_car_state_ADDRESS:
				run_train_car_state((uint16_t)d7, a0, &return_value, p_speed_y, &d6);
				break;
			case spawn_train_dispatch_object_ADDRESS:
				return_value = spawn_train_dispatch_object(return_value, (uint16_t)d7, a0);
				break;
			case spawn_explosion_dispatch_object_ADDRESS:
				return_value = spawn_explosion_dispatch_object(return_value, (uint16_t)d7, a0);
				break;
			case spawn_dust_dispatch_object_ADDRESS:
				return_value = spawn_dust_dispatch_object(return_value, (uint16_t)d7, a0);
				break;
			case spawn_smoke_dispatch_object_ADDRESS:
				return_value = spawn_smoke_dispatch_object(return_value, (uint16_t)d7, a0);
				break;
			case spawn_spark_dispatch_object_ADDRESS:
				return_value = spawn_spark_dispatch_object(return_value, (uint16_t)d7, a0);
				break;
			case boss_part_spawn_or_init_ADDRESS:
				return_value = boss_part_spawn_or_init(return_value, (uint16_t)d7, a0);
				break;
			case boss_part_smoke_or_init_ADDRESS:
				return_value = boss_part_smoke_or_init(return_value, (uint16_t)d7, a0);
				break;
			case boss_part_origin_or_init_ADDRESS:
				return_value = boss_part_origin_or_init(return_value, (uint16_t)d7, a0);
				break;
			case run_boss_part_up_state_ADDRESS:
				run_boss_part_up_state((uint16_t)d7, a0, &return_value, p_speed_y, &d6);
				break;
			case run_boss_part_down_state_ADDRESS:
				run_boss_part_down_state((uint16_t)d7, a0, &return_value, p_speed_y, &d6);
				break;
			case handle_boss_part_state_ADDRESS:
				return_value = handle_boss_part_state(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_hawkeye_hank_state_ADDRESS:
				return_value = dispatch_hawkeye_hank_state(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_type_minus_22_ADDRESS:
				return_value = dispatch_type_minus_22(return_value, (uint16_t)d7, a0);
				break;
			case run_brother_left_state_ADDRESS:
				return_value = run_brother_left_state(return_value, (uint16_t)d7, a0);
				break;
			case run_brother_right_state_ADDRESS:
				return_value = run_brother_right_state(return_value, (uint16_t)d7, a0);
				break;
			case handle_boss_phase_ADDRESS:
				return_value = handle_boss_phase(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_brother_state_handler_ADDRESS:
				dispatch_brother_state_handler(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_scenery_state_b_ADDRESS:
				dispatch_scenery_state_b(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_part_state_ADDRESS:
				return_value = dispatch_part_state(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_variant_a_state_ADDRESS:
				return_value = dispatch_variant_a_state(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_variant_b_state_ADDRESS:
				return_value = dispatch_variant_b_state(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_player_slide_state_ADDRESS:
				dispatch_player_slide_state((uint8_t)spawn_flags, count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_rider_jump_table_ADDRESS:
				dispatch_rider_jump_table((uint8_t)spawn_flags, count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_step_handler_ADDRESS:
				return_value = dispatch_step_handler(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_richard_rose_state_ADDRESS:
				return_value = dispatch_richard_rose_state(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_type_minus_77_state_ADDRESS:
				return_value = dispatch_type_minus_77_state(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_platform_snap_state_ADDRESS:
				dispatch_platform_snap_state(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_state_handler_ADDRESS:
				return_value = dispatch_state_handler(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_type_35_state_a_ADDRESS:
				return_value = dispatch_type_35_state_a(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_type_35_state_b_ADDRESS:
				return_value = dispatch_type_35_state_b(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_type_35_state_c_ADDRESS:
				return_value = dispatch_type_35_state_c(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_type_9_handler_ADDRESS:
				return_value = dispatch_type_9_handler(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_boss_action_ADDRESS:
				return_value = dispatch_boss_action(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_type_31_handler_ADDRESS:
				return_value = dispatch_type_31_handler(return_value, (uint16_t)d7, a0);
				break;
			case init_spawned_object_ADDRESS:
				return_value = init_spawned_object(return_value, (uint16_t)d7, a0);
				break;
			case spawn_or_update_object_ADDRESS:
				spawn_or_update_object((uint16_t)d7, a0, &return_value, &d6);
				break;
			case spawn_or_update_type_38_ADDRESS:
				spawn_or_update_type_38((uint16_t)d7, a0, &return_value, &d6);
				break;
			case setup_or_update_type_38_ADDRESS:
				setup_or_update_type_38((uint16_t)d7, a0, &return_value, &d6);
				break;
			case dispatch_type_43_action_ADDRESS:
				dispatch_type_43_action((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6);
				break;
			case dispatch_type_4_handler_ADDRESS:
				dispatch_type_4_handler((uint16_t)d7, a0, &return_value, &d6);
				break;
			case dispatch_type_17_handler_ADDRESS:
				dispatch_type_17_handler((uint16_t)d7, a0, &return_value, &d6);
				break;
			case dispatch_type_18_handler_ADDRESS:
				return_value = dispatch_type_18_handler(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_type_19_handler_ADDRESS:
				return_value = dispatch_type_19_handler(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_type_20_handler_ADDRESS:
				return_value = dispatch_type_20_handler(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_type_21_variant_a_ADDRESS:
				dispatch_type_21_variant_a((uint16_t)d7, a0, &return_value, &d6);
				break;
			case dispatch_type_21_variant_b_ADDRESS:
				dispatch_type_21_variant_b((uint16_t)d7, a0, &return_value, &d6);
				break;
			case update_type_22_object_ADDRESS:
				return_value = update_type_22_object(return_value, (uint16_t)d7, a0);
				break;
			case update_type_23_object_ADDRESS:
				return_value = update_type_23_object(return_value, (uint16_t)d7, a0);
				break;
			case update_type_24_object_ADDRESS:
				return_value = update_type_24_object(return_value, (uint16_t)d7, a0);
				break;
			case process_enemy_wave_step_ADDRESS:
				process_enemy_wave_step((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case update_type_26_object_ADDRESS:
				return_value = update_type_26_object(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_type_30_state_ADDRESS:
				dispatch_type_30_state(spawn_flags, (uint16_t)d7, p_level_data_ptr, p_level_flags, &count, &return_value, p_speed_y, &d6, &a0, p_spawn_table_ptr);
				break;
			case process_type_39_step_ADDRESS:
				process_type_39_step((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_type_40_script_step_ADDRESS:
				dispatch_type_40_script_step(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case init_or_update_type_41_ADDRESS:
				return_value = init_or_update_type_41(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_type_41_command_ADDRESS:
				return_value = dispatch_type_41_command(return_value, (uint16_t)d7, a0);
				break;
			case init_or_update_type_50_ADDRESS:
				return_value = init_or_update_type_50(return_value, (uint16_t)d7, a0);
				break;
			case handle_type_51_state_ADDRESS:
				return_value = handle_type_51_state(return_value, (uint16_t)d7, a0);
				break;
			case handle_type_51_alt_state_ADDRESS:
				return_value = handle_type_51_alt_state(return_value, (uint16_t)d7, a0);
				break;
			case run_group_spawn_or_idle_ADDRESS:
				return_value = run_group_spawn_or_idle(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_type_41_script_step_ADDRESS:
				dispatch_type_41_script_step((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case update_simple_part_group_ADDRESS:
				return_value = update_simple_part_group(return_value, (uint16_t)d7, a0);
				break;
			case run_group_script_step_ADDRESS:
				return_value = run_group_script_step(return_value, (uint16_t)d7, a0);
				break;
			case update_animated_part_group_ADDRESS:
				return_value = update_animated_part_group(return_value, (uint16_t)d7, a0);
				break;
			case process_group_object_step_ADDRESS:
				process_group_object_step((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_state_handler_a_ADDRESS:
				dispatch_state_handler_a((uint16_t)d7, a0, p_level_flags, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case update_four_segment_object_ADDRESS:
				return_value = update_four_segment_object(return_value, (uint16_t)d7, a0);
				break;
			case update_seven_segment_group_ADDRESS:
				update_seven_segment_group((uint16_t)d7, a0, &return_value, p_speed_y, &d6);
				break;
			}
			update_wave_spawner_objects(a0, &d0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
			dispatch_object_step(&d0, p_level_data_ptr, p_level_flags, &count, &return_value, p_speed_y, &d6, &a0, p_spawn_table_ptr);
			apply_object_frame(&d0, p_level_data_ptr, p_level_flags, &count, &return_value, p_speed_y, &d6, &a0, &ignored, &ignored_2, p_spawn_table_ptr, &ignored_3);
			*p_group_speed_offset = update_entity_scroll_position(a0);
			if ((io_read8(a0 + 2u) & 2u) == 0u)
				check_entity_group_bounds(a0);
			update_group_members(&spawn_flags, &d6, p_group_speed_offset, &a0);
		}
	} while (a0 < SPRITE_RAM + 0x1C80u);
	*p_spawn_flags = spawn_flags;
	*p_count = count;
	*p_return_value = return_value;
}

/* Iterates over the wave spawn slots, processes commands or allocates level objects, and updates the
   wave state and data pointers. */
void process_wave_spawn_slots(uint32_t *p_count, uint32_t *p_object_index, uint32_t *p_spawn_flags, uint32_t *p_object_type, uint32_t *p_wave_flags, uint32_t *p_scroll_offset, uint32_t *p_position_offset, uint32_t *p_data_pointer)
{
	uint32_t spawn_flags = *p_spawn_flags;
	uint32_t object_type = *p_object_type;
	uint32_t wave_flags = *p_wave_flags;
	uint32_t scroll_offset = *p_scroll_offset;
	uint32_t position_offset = *p_position_offset;
	uint32_t data_pointer = *p_data_pointer;
	bool L_012A88 = false, L_012A92 = false, L_012ACC = false;
	uint8_t d4 = 0;
	uint16_t count = 0;
	uint32_t a3 = 0, d7 = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0;
	uint16_t t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	a3 = 0x105A10u;
	count = 0xFu;
	do
	{
		d4 = mem_read8(a3);
		spawn_flags = (spawn_flags & ~0xFFu) | mem_read8(a3 + 1u);
		r70 = (r70 & ~0xFFu) | (spawn_flags & 0xFFu);
		if ((d4 & 1u) != 0u)
		{
			do
			{
				if (L_012ACC || (d4 & 2u) == 0u)
				{
					if (L_012ACC || (spawn_flags & 8u) == 0u || unk_104317 == 0u)
					{
						if (!L_012ACC)
						{
							scroll_offset = (scroll_offset & ~0xFFFFu) | unk_104112;
							r82 = scroll_offset;
							if ((d4 & 0x20u) != 0u)
							{
								scroll_offset = (scroll_offset & ~0xFFFFu) | unk_104116;
								r82 = scroll_offset;
							}
							if ((d4 & 0x80u) == 0u)
								mem_write16(a3 + 8u, mem_read16(a3 + 8u) + scroll_offset);
							position_offset = LINKED(position_offset, unk_104110);
							if ((d4 & 0x20u) != 0u)
								position_offset = LINKED(position_offset, unk_104114);
							if ((d4 & 0x40u) == 0u)
							{
								position_offset = LINKED(position_offset, (uint16_t)(0u - position_offset));
								mem_write16(a3 + 4u, mem_read16(a3 + 4u) + position_offset);
							}
						}
						do
						{
							if (L_012A88 || L_012ACC || (d4 & 4u) != 0u)
							{
								if (L_012A88 || L_012ACC || (spawn_flags & 0x20u) == 0u || unk_104318 == 0u)
								{
									do
									{
										if (L_012A88 || L_012A88 || L_012ACC || (spawn_flags & 0x10u) == 0u)
										{
											if (L_012A88 || L_012A88 || !L_012ACC)
											{
												L_012A88 = false;
												t1 = mem_read8(a3 + 3u);
												mem_write8(a3 + 3u, t1 - 1u);
											}
											if (L_012ACC || t1 == 1u)
											{
												do
												{
													if (L_012A92 || !L_012ACC)
													{
														if (!L_012A92)
															data_pointer = mem_read32(a3 + 0xCu);
														L_012A92 = false;
														d4 = mem_read8(data_pointer);
														data_pointer++;
														t2 = mem_read8(data_pointer);
														r67 = (r67 & ~0xFFu) | t2;
														data_pointer++;
														if (t2 == 0u)
														{
															position_offset = IN_PAGE(position_offset, mem_read8(data_pointer));
															position_offset = LINKED(position_offset, (uint16_t)(int8_t)position_offset);
															position_offset = LINKED(position_offset, (uint16_t)(position_offset << 2));
															data_pointer++;
															switch ((uint32_t)(int16_t)position_offset)
															{
															case 0:
																set_unused_flag();
																break;
															case 4:
																clear_unused_flag();
																break;
															case 8:
																enable_wave_spawning();
																break;
															case 12:
																disable_wave_spawning();
																break;
															case 16:
																set_wave_state_flag();
																break;
															case 20:
																play_saloon_scene_audio();
																break;
															case 24:
																reset_wave_stage_counters();
																break;
															}
														}
														else
														{
															spawn_flags = (spawn_flags & ~0xFFu) | mem_read8(data_pointer);
															data_pointer++;
															spawn_flags = (spawn_flags & ~0xFFFFu) | (uint16_t)(spawn_flags << 8) | mem_read8(data_pointer);
															r70 = (uint16_t)((int16_t)spawn_flags >> 6);
															unk_105841 = mem_read8(a3 + 1u);
															unk_105844 = mem_read32(a3 + 4u);
															unk_105848 = mem_read32(a3 + 8u);
															allocate_level_objects(d4, p_object_index, &spawn_flags, &object_type, &wave_flags, &scroll_offset, &position_offset, &data_pointer);
														}
														t3 = mem_read8(a3 + 2u);
														mem_write8(a3 + 2u, t3 - 1u);
													}
													if (!L_012ACC && t3 == 1u)
														mem_write16(a3, 0u);
													else
													{
														if (!L_012ACC)
														{
															mem_write8(a3 + 3u, mem_read8(data_pointer));
															data_pointer++;
															mem_write32(a3 + 0xCu, data_pointer);
														}
														L_012ACC = false;
														L_012A92 = mem_read8(a3 + 3u) == 0u;
													}
												} while (L_012A92);
											}
										}
										else
										{
											data_pointer = mem_read32(a3 + 0xCu);
											position_offset = IN_PAGE(position_offset, mem_read8(data_pointer));
											position_offset = (position_offset & ~0xFFu) | ((uint8_t)position_offset >> 4);
											t4 = position_offset & 7u;
											position_offset = LINKED(position_offset, t4);
											L_012A88 = t4 == 0u || unk_105CA0((uint16_t)position_offset) == 0u;
										}
									} while (L_012A88);
								}
							}
							else
							{
								t5 = position_offset | scroll_offset;
								position_offset = LINKED(position_offset, t5);
								L_012A88 = t5 != 0u;
							}
						} while (L_012A88);
					}
					else
						mem_write16(a3, 0u);
				}
				else
				{
					position_offset = mem_read16(a3 + 0x16u);
					position_offset = (uint16_t)(position_offset << 2);
					data_pointer = DATA32(0x15FECu + (int16_t)position_offset);
					wave_flags = (wave_flags & ~0xFFu) | mem_read8(data_pointer);
					r79 = wave_flags;
					data_pointer++;
					object_type = (object_type & ~0xFFu) | mem_read8(data_pointer);
					data_pointer++;
					if ((mem_read16(a3 + 0x12u) == 0u || (wave_flags & 0x10u) != 0u) && ((object_type & 8u) == 0u || unk_104317 == 0u))
					{
						position_offset = IN_PAGE(position_offset, (uint8_t)object_type);
						t6 = position_offset & 7u;
						position_offset = t6;
						if (t6 == 0u || unk_105CA0(position_offset) == 0u)
						{
							if ((wave_flags & 8u) != 0u)
							{
								d4 |= 8u;
								mem_write16(a3 + 4u, mem_read16(a3 + 4u) - 0x160u);
							}
							if ((wave_flags & 0x80u) != 0u)
								d4 |= 0x80u;
							if ((wave_flags & 0x40u) != 0u)
								d4 |= 0x40u;
							if ((wave_flags & 0x20u) != 0u)
								d4 |= 0x20u;
							if ((wave_flags & 4u) != 0u)
								d4 |= 4u;
							d7 = (uint8_t)object_type;
							d7 = d7 & 7u;
							spawn_flags = spawn_flags | d7;
							r70 = (r70 & ~0xFFu) | (spawn_flags & 0xFFu);
							if ((object_type & 0x20u) != 0u)
							{
								spawn_flags |= 0x20u;
								r70 = (r70 & ~0xFFu) | (spawn_flags & 0xFFu);
							}
							if ((object_type & 0x10u) != 0u)
							{
								spawn_flags |= 0x10u;
								r70 = (r70 & ~0xFFu) | (spawn_flags & 0xFFu);
							}
							if ((object_type & 8u) != 0u)
							{
								spawn_flags |= 8u;
								r70 = (r70 & ~0xFFu) | (spawn_flags & 0xFFu);
							}
							d4 &= ~2u;
							mem_write8(a3, d4);
							mem_write8(a3 + 1u, spawn_flags);
							position_offset = mem_read16(data_pointer);
							mem_write8(a3 + 2u, position_offset);
							data_pointer += 2u;
							mem_write8(a3 + 3u, mem_read8(data_pointer));
							data_pointer++;
							mem_write32(a3 + 0xCu, data_pointer);
							L_012ACC = true;
						}
						if (!L_012ACC)
							mem_write16(a3, 0u);
					}
					else
						mem_write16(a3, 0u);
				}
			} while (L_012ACC);
		}
		t7 = count - 1u;
		count = t7;
		a3 += 0x20u;
	} while (t7 != 0xFFFFu);
	r65 = count;
	r76 = d4;
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_spawn_flags = spawn_flags;
	*p_object_type = (*p_object_type & 0xFFFF0000u) | (object_type & 0xFFFFu);
	*p_wave_flags = wave_flags;
	*p_scroll_offset = scroll_offset;
	*p_position_offset = position_offset;
	*p_data_pointer = data_pointer;
}

/* Sets the unused state flag to mark a section as unused. */
void set_unused_flag(void)
{
	enable_unused_flag();
}

/* Clears the unused state flag to mark a section as active. */
void clear_unused_flag(void)
{
	disable_unused_flag();
}

/* Sets the wave spawning flag to enable wave spawning. */
void enable_wave_spawning(void)
{
	unk_104318 = 1u;
}

/* Clears the wave spawning flag to stop wave spawning. */
void disable_wave_spawning(void)
{
	unk_104318 = 0u;
}

/* Sets a wave-related state flag to one. */
void set_wave_state_flag(void)
{
	unk_10432B = 1u;
}

/* Sets the saloon scene flag and state, then queues the sound command for the saloon scene. */
void play_saloon_scene_audio(void)
{
	trigger_saloon_scene_sound();
}

/* Resets the stage counters used for tracking wave spawning state. */
void reset_wave_stage_counters(void)
{
	reset_stage_counters();
}

/* Allocates and initializes objects for a level, reading object data from the level table, setting up
   object slots with coordinates and properties, and returning the updated state. */
void allocate_level_objects(uint8_t level_flags, uint32_t *p_object_index, uint32_t *p_object_type, uint32_t *p_count, uint32_t *p_unused_value, uint32_t *p_unused_data, uint32_t *p_level_data, uint32_t *p_level_data_ptr)
{
	uint32_t object_index = *p_object_index;
	uint32_t object_type = *p_object_type;
	uint16_t count = (uint16_t)*p_count;
	uint32_t unused_value = *p_unused_value;
	uint32_t unused_data = *p_unused_data;
	uint32_t level_data = *p_level_data;
	uint32_t level_data_ptr = *p_level_data_ptr;
	uint8_t d7 = 0;
	uint16_t d7_2 = 0;
	uint32_t a2 = 0, a4 = 0, a6 = 0, d7_3 = 0;
	uint32_t stack = 0;
	uint8_t t1 = 0, t36 = 0;
	uint16_t t35 = 0, t70 = 0;
	uint32_t t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0, t20 = 0, t21 = 0, t22 = 0, t23 = 0, t24 = 0, t25 = 0, t26 = 0, t27 = 0, t28 = 0, t29 = 0, t30 = 0, t31 = 0, t32 = 0, t33 = 0, t34 = 0, t37 = 0, t38 = 0, t39 = 0, t40 = 0, t41 = 0, t42 = 0, t43 = 0, t44 = 0, t45 = 0, t46 = 0, t47 = 0, t48 = 0, t49 = 0, t50 = 0, t51 = 0, t52 = 0, t53 = 0, t54 = 0, t55 = 0, t56 = 0, t57 = 0, t58 = 0, t59 = 0, t60 = 0, t61 = 0, t62 = 0, t63 = 0, t64 = 0, t65 = 0, t66 = 0, t67 = 0, t68 = 0, t69 = 0;

	if ((level_flags & 0x80u) != 0u)
	{
		level_data = IN_PAGE(level_data, level_flags);
		level_data = LINKED(level_data, level_data & 0xFu);
		level_data = LINKED(level_data, (uint16_t)(level_data << 3));
		a4 = rom_013FB8[(uint16_t)level_data / 4u] - 0x80u;
		stack = object_slots[(uint16_t)level_data / 4u] - 0x80u;
		if (unk_104308 != 0u)
		{
			level_data_ptr += 2u;
			*p_level_data = level_data;
			*p_level_data_ptr = level_data_ptr;
			return;
		}
		object_index = (uint16_t)(int8_t)r67;
		a6 = 0x15128u + (int16_t)object_index;
		object_index = (object_index << 16) | (object_index >> 16) | (uint16_t)r70;
		r67 = object_index;
		object_type = DATA8(a6);
		r70 = object_type;
		d7 = (uint8_t)object_type;
		for (;;)
		{
			if ((mem_read8(a4 + 2u) & 1u) != 0u)
				d7 = (uint8_t)object_type;
			else
			{
				t1 = d7;
				d7 = (uint8_t)(t1 - 1u);
				if (t1 == 1u)
					break;
			}
			a4 -= 0x80u;
			if (stack < a4)
				continue;
			level_data = (object_index << 16) | (object_index >> 16);
			if ((uint16_t)level_data != 0x1Du && (uint16_t)level_data != 0x2Cu && (uint16_t)level_data != 0xFFBFu && (uint16_t)level_data != 0xFFB5u)
			{
				level_data_ptr += 2u;
				*p_object_index = object_index;
				*p_object_type = object_type;
				*p_level_data = level_data;
				*p_level_data_ptr = level_data_ptr;
				return;
			}
			a4 = rom_013FB8[(level_flags & 0xFu) * 2u] - 0x80u;
			a6 = a4;
			do
			{
				mem_write16(a6 + 2u, 0u);
				mem_write16(a6, 0u);
				mem_write16(a6 + 6u, 0u);
				mem_write16(a6 + 4u, 0u);
				mem_write16(a6 + 0x62u, 0u);
				mem_write16(a6 + 0x60u, 0u);
				a6 -= 0x80u;
			} while (stack < a6);
			d7 = (uint8_t)object_type;
			continue;
		}
		count = (uint16_t)object_type;
		unused_data = 0u;
		unused_value = 0u;
		a2 = 0u;
		do
		{
			level_data = a2;
			t2 = a4 + 0x80u - 4u;
			mem_write16(t2 + 2u, a2);
			mem_write16(t2, a2 >> 16);
			t3 = t2 - 4u;
			mem_write16(t3 + 2u, level_data);
			mem_write16(t3, level_data >> 16);
			t4 = t3 - 4u;
			mem_write16(t4 + 2u, unused_data);
			mem_write16(t4, unused_data >> 16);
			t5 = t4 - 4u;
			mem_write16(t5 + 2u, unused_value);
			mem_write16(t5, unused_value >> 16);
			t6 = t5 - 4u;
			mem_write16(t6 + 2u, a2);
			mem_write16(t6, a2 >> 16);
			t7 = t6 - 4u;
			mem_write16(t7 + 2u, level_data);
			mem_write16(t7, level_data >> 16);
			t8 = t7 - 4u;
			mem_write16(t8 + 2u, unused_data);
			mem_write16(t8, unused_data >> 16);
			t9 = t8 - 4u;
			mem_write16(t9 + 2u, unused_value);
			mem_write16(t9, unused_value >> 16);
			t10 = t9 - 4u;
			mem_write16(t10 + 2u, a2);
			mem_write16(t10, a2 >> 16);
			t11 = t10 - 4u;
			mem_write16(t11 + 2u, level_data);
			mem_write16(t11, level_data >> 16);
			t12 = t11 - 4u;
			mem_write16(t12 + 2u, unused_data);
			mem_write16(t12, unused_data >> 16);
			t13 = t12 - 4u;
			mem_write16(t13 + 2u, unused_value);
			mem_write16(t13, unused_value >> 16);
			t14 = t13 - 4u;
			mem_write16(t14 + 2u, a2);
			mem_write16(t14, a2 >> 16);
			t15 = t14 - 4u;
			mem_write16(t15 + 2u, level_data);
			mem_write16(t15, level_data >> 16);
			t16 = t15 - 4u;
			mem_write16(t16 + 2u, unused_data);
			mem_write16(t16, unused_data >> 16);
			t17 = t16 - 4u;
			mem_write16(t17 + 2u, unused_value);
			mem_write16(t17, unused_value >> 16);
			t18 = t17 - 4u;
			mem_write16(t18 + 2u, a2);
			mem_write16(t18, a2 >> 16);
			t19 = t18 - 4u;
			mem_write16(t19 + 2u, level_data);
			mem_write16(t19, level_data >> 16);
			t20 = t19 - 4u;
			mem_write16(t20 + 2u, unused_data);
			mem_write16(t20, unused_data >> 16);
			t21 = t20 - 4u;
			mem_write16(t21 + 2u, unused_value);
			mem_write16(t21, unused_value >> 16);
			t22 = t21 - 4u;
			mem_write16(t22 + 2u, a2);
			mem_write16(t22, a2 >> 16);
			t23 = t22 - 4u;
			mem_write16(t23 + 2u, level_data);
			mem_write16(t23, level_data >> 16);
			t24 = t23 - 4u;
			mem_write16(t24 + 2u, unused_data);
			mem_write16(t24, unused_data >> 16);
			t25 = t24 - 4u;
			mem_write16(t25 + 2u, unused_value);
			mem_write16(t25, unused_value >> 16);
			t26 = t25 - 4u;
			mem_write16(t26 + 2u, a2);
			mem_write16(t26, a2 >> 16);
			t27 = t26 - 4u;
			mem_write16(t27 + 2u, level_data);
			mem_write16(t27, level_data >> 16);
			t28 = t27 - 4u;
			mem_write16(t28 + 2u, unused_data);
			mem_write16(t28, unused_data >> 16);
			t29 = t28 - 4u;
			mem_write16(t29 + 2u, unused_value);
			mem_write16(t29, unused_value >> 16);
			t30 = t29 - 4u;
			mem_write16(t30 + 2u, a2);
			mem_write16(t30, a2 >> 16);
			t31 = t30 - 4u;
			mem_write16(t31 + 2u, level_data);
			mem_write16(t31, level_data >> 16);
			t32 = t31 - 4u;
			mem_write16(t32 + 2u, unused_data);
			mem_write16(t32, unused_data >> 16);
			t33 = t32 - 4u;
			mem_write16(t33 + 2u, unused_value);
			mem_write16(t33, unused_value >> 16);
			mem_write8(a4 + 2u, 1u);
			mem_write16(a4 + 0x22u, object_index);
			object_index = (object_index << 16) | (object_index >> 16);
			mem_write8(a4 + 0x20u, object_index);
			object_index = (object_index << 16) | (object_index >> 16);
			r67 = object_index;
			mem_write8(a4 + 0x21u, object_type);
			if ((uint8_t)count == object_type)
			{
				a6 = unk_105CA0_ADDRESS;
				d7_2 = level_flags & 0x70u;
				d7_2 = d7_2 >> 4;
				mem_write8(a4 + 0x2Cu, (uint8_t)d7_2);
				if (unk_105CA0(d7_2) != 0xFFu)
				{
					t34 = a6 + d7_2;
					mem_write8(t34, mem_read8(t34) + 1u);
				}
				mem_write8(a4 + 3u, unk_105841 & 0x40u);
				d7_3 = (uint16_t)((uint32_t)mem_read8(level_data_ptr) << 8);
				level_data_ptr++;
				d7_3 = (uint16_t)((uint32_t)(int8_t)((d7_3 | mem_read8(level_data_ptr)) >> 6) << 1) & 0xFFFCu;
				mem_write32(a4 + 0x50u, ((d7_3 << 16) | (d7_3 >> 16)) + unk_105844);
				level_data = (uint16_t)((uint32_t)(int8_t)((uint32_t)mem_read8(level_data_ptr) << 1) << 1);
				level_data = ((level_data << 16) | (level_data >> 16)) + unk_105848;
				mem_write32(a4 + 0x54u, level_data);
				level_data_ptr++;
			}
			t35 = count;
			count = (uint16_t)(t35 - 1u);
			a4 += 0x80u;
		} while (t35 != 1u);
		r50 = a2;
		r74 = count;
		r79 = unused_value;
		r82 = unused_data;
		r84 = unused_data;
		*p_object_index = object_index;
		*p_object_type = object_type;
		*p_count = (*p_count & 0xFFFF0000u) | count;
		*p_unused_value = unused_value;
		*p_unused_data = unused_data;
		*p_level_data = level_data;
		*p_level_data_ptr = level_data_ptr;
		return;
	}
	level_data = IN_PAGE(level_data, level_flags);
	level_data = LINKED(level_data, level_data & 0xFu);
	level_data = LINKED(level_data, (uint16_t)(level_data << 3));
	a4 = object_slots[(uint16_t)level_data / 4u];
	stack = rom_013FB8[(uint16_t)level_data / 4u];
	if (unk_104308 != 0u)
	{
		level_data_ptr += 2u;
		*p_level_data = level_data;
		*p_level_data_ptr = level_data_ptr;
		return;
	}
	object_index = (uint16_t)(int8_t)r67;
	a6 = 0x15128u + (int16_t)object_index;
	object_index = (object_index << 16) | (object_index >> 16) | (uint16_t)r70;
	r67 = object_index;
	object_type = DATA8(a6);
	r70 = object_type;
	d7 = (uint8_t)object_type;
	for (;;)
	{
		if ((mem_read8(a4 + 2u) & 1u) != 0u)
			d7 = (uint8_t)object_type;
		else
		{
			t36 = d7;
			d7 = (uint8_t)(t36 - 1u);
			if (t36 == 1u)
				break;
		}
		a4 += 0x80u;
		if (a4 < stack)
			continue;
		level_data = (object_index << 16) | (object_index >> 16);
		if ((uint16_t)level_data != 0x1Du && (uint16_t)level_data != 0x2Cu && (uint16_t)level_data != 0xFFBFu && (uint16_t)level_data != 0xFFB5u)
		{
			level_data_ptr += 2u;
			*p_object_index = object_index;
			*p_object_type = object_type;
			*p_level_data = level_data;
			*p_level_data_ptr = level_data_ptr;
			return;
		}
		a4 = object_slots[(level_flags & 0xFu) * 2u];
		a6 = a4;
		do
		{
			mem_write16(a6 + 2u, 0u);
			mem_write16(a6, 0u);
			mem_write16(a6 + 6u, 0u);
			mem_write16(a6 + 4u, 0u);
			mem_write16(a6 + 0x62u, 0u);
			mem_write16(a6 + 0x60u, 0u);
			a6 += 0x80u;
		} while (a6 < stack);
		d7 = (uint8_t)object_type;
		continue;
	}
	count = (uint16_t)(object_type - 1u);
	unused_data = 0u;
	unused_value = 0u;
	a2 = 0u;
	do
	{
		level_data = a2;
		t37 = a4 + 0x80u - 4u;
		mem_write16(t37 + 2u, a2);
		mem_write16(t37, a2 >> 16);
		t38 = t37 - 4u;
		mem_write16(t38 + 2u, level_data);
		mem_write16(t38, level_data >> 16);
		t39 = t38 - 4u;
		mem_write16(t39 + 2u, unused_data);
		mem_write16(t39, unused_data >> 16);
		t40 = t39 - 4u;
		mem_write16(t40 + 2u, unused_value);
		mem_write16(t40, unused_value >> 16);
		t41 = t40 - 4u;
		mem_write16(t41 + 2u, a2);
		mem_write16(t41, a2 >> 16);
		t42 = t41 - 4u;
		mem_write16(t42 + 2u, level_data);
		mem_write16(t42, level_data >> 16);
		t43 = t42 - 4u;
		mem_write16(t43 + 2u, unused_data);
		mem_write16(t43, unused_data >> 16);
		t44 = t43 - 4u;
		mem_write16(t44 + 2u, unused_value);
		mem_write16(t44, unused_value >> 16);
		t45 = t44 - 4u;
		mem_write16(t45 + 2u, a2);
		mem_write16(t45, a2 >> 16);
		t46 = t45 - 4u;
		mem_write16(t46 + 2u, level_data);
		mem_write16(t46, level_data >> 16);
		t47 = t46 - 4u;
		mem_write16(t47 + 2u, unused_data);
		mem_write16(t47, unused_data >> 16);
		t48 = t47 - 4u;
		mem_write16(t48 + 2u, unused_value);
		mem_write16(t48, unused_value >> 16);
		t49 = t48 - 4u;
		mem_write16(t49 + 2u, a2);
		mem_write16(t49, a2 >> 16);
		t50 = t49 - 4u;
		mem_write16(t50 + 2u, level_data);
		mem_write16(t50, level_data >> 16);
		t51 = t50 - 4u;
		mem_write16(t51 + 2u, unused_data);
		mem_write16(t51, unused_data >> 16);
		t52 = t51 - 4u;
		mem_write16(t52 + 2u, unused_value);
		mem_write16(t52, unused_value >> 16);
		t53 = t52 - 4u;
		mem_write16(t53 + 2u, a2);
		mem_write16(t53, a2 >> 16);
		t54 = t53 - 4u;
		mem_write16(t54 + 2u, level_data);
		mem_write16(t54, level_data >> 16);
		t55 = t54 - 4u;
		mem_write16(t55 + 2u, unused_data);
		mem_write16(t55, unused_data >> 16);
		t56 = t55 - 4u;
		mem_write16(t56 + 2u, unused_value);
		mem_write16(t56, unused_value >> 16);
		t57 = t56 - 4u;
		mem_write16(t57 + 2u, a2);
		mem_write16(t57, a2 >> 16);
		t58 = t57 - 4u;
		mem_write16(t58 + 2u, level_data);
		mem_write16(t58, level_data >> 16);
		t59 = t58 - 4u;
		mem_write16(t59 + 2u, unused_data);
		mem_write16(t59, unused_data >> 16);
		t60 = t59 - 4u;
		mem_write16(t60 + 2u, unused_value);
		mem_write16(t60, unused_value >> 16);
		t61 = t60 - 4u;
		mem_write16(t61 + 2u, a2);
		mem_write16(t61, a2 >> 16);
		t62 = t61 - 4u;
		mem_write16(t62 + 2u, level_data);
		mem_write16(t62, level_data >> 16);
		t63 = t62 - 4u;
		mem_write16(t63 + 2u, unused_data);
		mem_write16(t63, unused_data >> 16);
		t64 = t63 - 4u;
		mem_write16(t64 + 2u, unused_value);
		mem_write16(t64, unused_value >> 16);
		t65 = t64 - 4u;
		mem_write16(t65 + 2u, a2);
		mem_write16(t65, a2 >> 16);
		t66 = t65 - 4u;
		mem_write16(t66 + 2u, level_data);
		mem_write16(t66, level_data >> 16);
		t67 = t66 - 4u;
		mem_write16(t67 + 2u, unused_data);
		mem_write16(t67, unused_data >> 16);
		t68 = t67 - 4u;
		mem_write16(t68 + 2u, unused_value);
		mem_write16(t68, unused_value >> 16);
		mem_write8(a4 + 2u, 1u);
		mem_write16(a4 + 0x22u, object_index);
		object_index = (object_index << 16) | (object_index >> 16);
		mem_write8(a4 + 0x20u, object_index);
		object_index = (object_index << 16) | (object_index >> 16);
		r67 = object_index;
		mem_write8(a4 + 0x21u, object_type);
		if ((uint8_t)count == 0u)
		{
			a6 = unk_105CA0_ADDRESS;
			d7_2 = level_flags & 0x70u;
			d7_2 = d7_2 >> 4;
			mem_write8(a4 + 0x2Cu, (uint8_t)d7_2);
			if (unk_105CA0(d7_2) != 0xFFu)
			{
				t69 = a6 + d7_2;
				mem_write8(t69, mem_read8(t69) + 1u);
			}
			mem_write8(a4 + 3u, unk_105841 & 0x40u);
			d7_3 = (uint16_t)((uint32_t)mem_read8(level_data_ptr) << 8);
			level_data_ptr++;
			d7_3 = (uint16_t)((uint32_t)(int8_t)((d7_3 | mem_read8(level_data_ptr)) >> 6) << 1) & 0xFFFCu;
			mem_write32(a4 + 0x50u, ((d7_3 << 16) | (d7_3 >> 16)) + unk_105844);
			level_data = (uint16_t)((uint32_t)(int8_t)((uint32_t)mem_read8(level_data_ptr) << 1) << 1);
			level_data = ((level_data << 16) | (level_data >> 16)) + unk_105848;
			mem_write32(a4 + 0x54u, level_data);
			level_data_ptr++;
		}
		t70 = count - 1u;
		count = t70;
		a4 -= 0x80u;
	} while (t70 != 0xFFFFu);
	r50 = a2;
	r74 = count;
	r79 = unused_value;
	r82 = unused_data;
	r84 = unused_data;
	*p_object_index = object_index;
	*p_object_type = object_type;
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_unused_value = unused_value;
	*p_unused_data = unused_data;
	*p_level_data = level_data;
	*p_level_data_ptr = level_data_ptr;
}

/* Reads the header fields of a level's object block from the level data and calls allocate_level_objects
   to fill the object slots. */
void read_level_object_block_header(uint32_t *p_object_index, uint32_t *p_level_flags, uint32_t *p_count, uint32_t *p_unused_data, uint32_t *p_unused_value, uint32_t *p_level_data_ptr)
{
	uint32_t level_flags = *p_level_flags;
	uint32_t count = *p_count;
	uint32_t level_data_ptr = *p_level_data_ptr;
	uint8_t level_flags_2 = 0;
	uint32_t ignored = 0;

	unk_105844 = (unk_105844 & 0xFFFFu) | ((mem_read16(level_data_ptr) & 0xFFFFu) << 16u);
	unk_105844 &= 0xFFFF0000u;
	level_data_ptr += 2u;
	unk_105848 = (unk_105848 & 0xFFFFu) | ((mem_read16(level_data_ptr) & 0xFFFFu) << 16u);
	unk_105848 &= 0xFFFF0000u;
	level_data_ptr += 2u;
	unk_105841 = mem_read8(level_data_ptr);
	level_data_ptr++;
	level_flags_2 = mem_read8(level_data_ptr);
	level_data_ptr++;
	r67 = (r67 & ~0xFFu) | mem_read8(level_data_ptr);
	level_data_ptr++;
	level_flags = (level_flags & ~0xFFu) | mem_read8(level_data_ptr);
	level_data_ptr++;
	level_flags = (level_flags & ~0xFFFFu) | (uint16_t)(level_flags << 8) | mem_read8(level_data_ptr);
	level_flags = (level_flags & ~0xFFFFu) | (uint16_t)((int16_t)level_flags >> 6);
	r70 = (level_flags & ~0xFFu) | (level_flags & 0xFFu);
	allocate_level_objects(level_flags_2, p_object_index, &level_flags, &count, p_unused_data, p_unused_value, &ignored, &level_data_ptr);
	*p_level_flags = level_flags;
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
	*p_level_data_ptr = level_data_ptr;
}

/* Resets a stage object counter to zero and copies a stage value into the adjacent counter. */
void reset_stage_object_counters(void)
{
	unk_104314 = 0u;
	unk_104326 = unk_106032;
}

/* Increments the spawn timer and triggers timed enemy waves by reading level object block headers at
   fixed timer thresholds. */
void process_timed_spawns(uint32_t *p_level_data_ptr, uint32_t *p_level_flags, uint32_t *p_count, uint32_t *p_spawn_timer, uint32_t *p_spawn_flags, uint32_t *p_spawn_table_ptr)
{
	uint32_t count = *p_count;
	uint32_t spawn_timer = *p_spawn_timer;
	uint32_t spawn_flags = *p_spawn_flags;
	uint32_t spawn_table_ptr = *p_spawn_table_ptr;
	uint16_t d7 = 0;

	d7 = unk_106032;
	spawn_flags = (spawn_flags & ~0xFFFFu) | unk_104326;
	r82 = spawn_flags;
	spawn_timer = (spawn_timer & ~0xFFFFu) | unk_104314;
	r79 = spawn_timer;
	unk_104326 = d7;
	unk_104314 = 0u;
	if (d7 == (uint16_t)spawn_flags && area_bytes_012fbc[unk_104300] != 0u && unk_104007 == 0u && unk_104318 == 0u)
	{
		spawn_timer = (spawn_timer & ~0xFFFFu) | (uint16_t)(spawn_timer + 1u);
		r79 = spawn_timer;
		unk_104314 = spawn_timer;
		if (unk_10432B != 0u || unk_1060AD != 0u)
		{
			if ((uint16_t)spawn_timer >= 0x3840u)
			{
				spawn_table_ptr = timed_spawn_016214_ADDRESS;
				read_level_object_block_header(p_level_data_ptr, p_level_flags, &count, &spawn_timer, &spawn_flags, &spawn_table_ptr);
				unk_104314 = 0u;
			}
		}
		else if ((uint16_t)spawn_timer == 0x384u)
		{
			spawn_table_ptr = timed_spawn_0161ec_ADDRESS;
			read_level_object_block_header(p_level_data_ptr, p_level_flags, &count, &spawn_timer, &spawn_flags, &spawn_table_ptr);
		}
		else if ((uint16_t)spawn_timer == 0x708u)
		{
			spawn_table_ptr = timed_spawn_0161f6_ADDRESS;
			read_level_object_block_header(p_level_data_ptr, p_level_flags, &count, &spawn_timer, &spawn_flags, &spawn_table_ptr);
		}
		else if ((uint16_t)spawn_timer == 0xA8Cu)
		{
			spawn_table_ptr = timed_spawn_016200_ADDRESS;
			read_level_object_block_header(p_level_data_ptr, p_level_flags, &count, &spawn_timer, &spawn_flags, &spawn_table_ptr);
		}
		else if ((uint16_t)spawn_timer >= 0xE10u)
		{
			spawn_table_ptr = timed_spawn_01620a_ADDRESS;
			read_level_object_block_header(p_level_data_ptr, p_level_flags, &count, &spawn_timer, &spawn_flags, &spawn_table_ptr);
			unk_104314 = 0u;
		}
	}
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
	*p_spawn_timer = spawn_timer;
	*p_spawn_flags = spawn_flags;
	*p_spawn_table_ptr = spawn_table_ptr;
}

/* Writes a protection command word to the protection device register. */
void write_protection_word(void)
{
	io_write32(PROTECTION_1C0800, 0xC6012FDEu);
}

/* Runs the object's script step loop, reading each command from the wave data and dispatching it to the
   matching handler until the loop ends. */
void dispatch_object_step(uint32_t *p_speed_x, uint32_t *p_return_value, uint32_t *p_extra_value, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_speeds, uint32_t *p_wave_data, uint32_t *p_object, uint32_t *p_tile_pointer)
{
	uint32_t wave_data = *p_wave_data;
	uint32_t object = *p_object;
	uint32_t a2 = 0, a6 = 0, d7 = 0;
	uint32_t jump_target = 0;

	io_write8(object + 0x1Bu, io_read8(object + 0x1Bu) & 0xFu);
	do
	{
		unk_105804 = 0u;
		if (io_read16(object + 2u) == 0u || io_read16(object + 0x22u) == 0u)
			break;
		a6 = DATA32(0x1B826u + (int16_t)((uint32_t)io_read16(object + 0x22u) << 2));
		d7 = mem_read16(a6 + 4u + (int16_t)((uint32_t)(int8_t)io_read8(object + 0x71u) << 1));
		if ((int16_t)d7 < 0)
			break;
		a2 = mem_read32(a6) + (int16_t)d7;
		r50 = a2 + 4u;
		jump_target = mem_read32(a2);
		switch (jump_target)
		{
		case run_rider_direction_handler_ADDRESS:
			run_rider_direction_handler(object, p_speed_x, p_speed_y, p_speed_z, p_speeds, &wave_data, p_tile_pointer);
			break;
		case run_box_message_frame_ADDRESS:
			run_box_message_frame(object, p_speed_x, p_speed_y, p_speed_z, p_speeds, &wave_data, p_tile_pointer);
			break;
		case rider_run_box_handler_ADDRESS:
			rider_run_box_handler(object, p_speed_x, p_speed_y, p_speed_z, p_speeds, &wave_data, p_tile_pointer);
			break;
		case run_group_part_type_b_handler_ADDRESS:
			run_group_part_type_b_handler(object, p_speed_x, p_speed_y, p_speed_z, p_speeds, &wave_data, p_tile_pointer);
			break;
		case dispatch_boss_step_state_ADDRESS:
			dispatch_boss_step_state(object, p_speed_x, p_speed_y, p_speed_z, p_speeds, &wave_data, p_tile_pointer);
			break;
		case dispatch_object_script_step_ADDRESS:
			dispatch_object_script_step(p_speed_x, p_return_value, p_extra_value, p_speed_y, p_speed_z, p_speeds, &wave_data, &object, p_tile_pointer);
			break;
		case dispatch_enemy_step_state_ADDRESS:
			dispatch_enemy_step_state(object, p_speed_x, p_speed_y, p_speed_z, p_speeds, &wave_data, p_tile_pointer);
			break;
		case dispatch_enemy_combat_action_ADDRESS:
			dispatch_enemy_combat_action(*p_speed_y, object, p_speed_z, p_speeds, &wave_data, p_tile_pointer);
			break;
		case enemy_spawn_check_ADDRESS:
			wave_data = enemy_spawn_check(wave_data, object);
			break;
		case update_enemy_horse_state_ADDRESS:
			update_enemy_horse_state(object);
			break;
		case clear_enemy_slot_table_ADDRESS:
			clear_enemy_slot_table(object);
			break;
		case spawn_enemy_type_0x1c_ADDRESS:
			wave_data = spawn_enemy_type_0x1c(wave_data, object);
			break;
		case spawn_enemy_type_0x1b_ADDRESS:
			wave_data = spawn_enemy_type_0x1b(wave_data, object);
			break;
		case spawn_enemy_horse_ADDRESS:
			spawn_enemy_horse(object);
			break;
		case advance_enemy_sprite_slot_ADDRESS:
			advance_enemy_sprite_slot(object);
			break;
		case set_enemy_speed_ADDRESS:
			set_enemy_speed(object);
			break;
		case update_dying_enemy_fall_ADDRESS:
			update_dying_enemy_fall(object, p_speed_x, p_speed_y, p_speed_z, p_speeds, &wave_data, p_tile_pointer);
			break;
		case update_enemy_death_or_move_ADDRESS:
			update_enemy_death_or_move(object, p_speed_x, p_speed_y, p_speed_z, p_speeds, &wave_data, p_tile_pointer);
			break;
		case update_enemy_death_timer_ADDRESS:
			update_enemy_death_timer(object);
			break;
		case init_enemy_spawn_object_ADDRESS:
			init_enemy_spawn_object(object);
			break;
		case update_enemy_spawn_direction_ADDRESS:
			update_enemy_spawn_direction(object);
			break;
		case update_stream_position_ADDRESS:
			update_stream_position(object);
			break;
		case set_object_state_four_ADDRESS:
			set_object_state_four(object);
			break;
		case tick_wave_timer_and_load_ADDRESS:
			tick_wave_timer_and_load(object, p_speed_x, p_return_value, p_extra_value, p_speed_y, p_speeds, &wave_data, p_tile_pointer);
			break;
		case advance_wave_command_ADDRESS:
			advance_wave_command(object, p_speed_x, p_return_value, p_extra_value, p_speed_y, p_speeds, &wave_data, p_tile_pointer);
			break;
		case parse_delayed_wave_command_ADDRESS:
			parse_delayed_wave_command(object, p_speed_x, p_return_value, p_extra_value, p_speed_y, p_speeds, &wave_data, p_tile_pointer);
			break;
		case advance_frame_if_running_ADDRESS:
			advance_frame_if_running(object);
			break;
		case initialise_wave_from_enemy_ADDRESS:
			initialise_wave_from_enemy(object, p_speed_x, p_speed_y, p_speed_z, p_speeds, &wave_data, p_tile_pointer);
			break;
		case clear_bit_four_advance_frame_ADDRESS:
			clear_bit_four_advance_frame(object);
			break;
		case count_down_frame_delay_ADDRESS:
			count_down_frame_delay(object);
			break;
		case check_flags_advance_frame_ADDRESS:
			check_flags_advance_frame(object);
			break;
		case set_offsets_to_value_ADDRESS:
			*p_return_value = set_offsets_to_value(object);
			break;
		case check_collision_flag_ADDRESS:
			check_collision_flag(object);
			break;
		case check_scroll_range_ADDRESS:
			check_scroll_range(object, p_speeds, &wave_data);
			break;
		case spawn_random_projectile_ADDRESS:
			wave_data = spawn_random_projectile(wave_data, d7, object);
			break;
		case tick_wave_facing_ADDRESS:
			tick_wave_facing(object, p_speed_y, p_speed_z, p_speeds, &wave_data);
			break;
		case advance_enemy_timer_ADDRESS:
			advance_enemy_timer(object);
			break;
		case set_object_flag_and_step_timer_ADDRESS:
			set_object_flag_and_step_timer(object);
			break;
		case advance_object_timer_ADDRESS:
			advance_object_timer(object);
			break;
		case count_down_object_repeat_timer_ADDRESS:
			count_down_object_repeat_timer(object);
			break;
		case dispatch_rider_state_machine_ADDRESS:
			dispatch_rider_state_machine(object, p_speed_x, p_return_value, p_speed_y, p_speed_z, p_speeds, &wave_data);
			break;
		case dispatch_object_state_machine_ADDRESS:
			dispatch_object_state_machine(object, p_speed_x, p_speed_y, p_speed_z, p_speeds, &wave_data, p_tile_pointer);
			break;
		case enemy_init_from_data_ADDRESS:
			enemy_init_from_data(object, p_speed_x, &wave_data);
			break;
		case dispatch_rider_phase_ADDRESS:
			dispatch_rider_phase(object, p_speed_x, p_return_value, p_speed_y, p_speed_z, p_speeds, &wave_data);
			break;
		case update_rider_main_state_ADDRESS:
			update_rider_main_state(object, p_speed_x, p_return_value, p_extra_value, p_speed_y, p_speed_z, p_speeds, &wave_data, p_tile_pointer);
			break;
		case dispatch_hit_effect_state_ADDRESS:
			dispatch_hit_effect_state(object, p_speed_x, p_speed_y, p_speed_z, p_speeds, &wave_data, p_tile_pointer);
			break;
		case advance_object_data_pointer_ADDRESS:
			advance_object_data_pointer(object);
			break;
		case init_object_sprite_group_ADDRESS:
			wave_data = init_object_sprite_group(object);
			break;
		case setup_enemy_group_ADDRESS:
			wave_data = setup_enemy_group(object);
			break;
		case spawn_group_from_data_ADDRESS:
			spawn_group_from_data(d7, object, p_speed_y, &wave_data);
			break;
		case check_group_x_bounds_ADDRESS:
			wave_data = check_group_x_bounds(wave_data, object);
			break;
		case check_group_x_and_advance_ADDRESS:
			wave_data = check_group_x_and_advance(wave_data, object);
			break;
		case update_group_sprite_speeds_ADDRESS:
			update_group_sprite_speeds(object, p_speed_x, p_speed_y, p_speed_z, p_speeds, &wave_data);
			break;
		case group_check_member_flag_ADDRESS:
			group_check_member_flag(object);
			break;
		case spawn_group_facing_player_ADDRESS:
			spawn_group_facing_player(object, p_speeds, &wave_data);
			break;
		case clear_group_member_flags_ADDRESS:
			clear_group_member_flags(object);
			break;
		case group_check_member_flag_no_advance_ADDRESS:
			group_check_member_flag_no_advance(object);
			break;
		case set_object_state_and_delay_ADDRESS:
			set_object_state_and_delay(object);
			break;
		case set_object_script_flag_ADDRESS:
			set_object_script_flag(object);
			break;
		case clear_object_flag_with_delay_ADDRESS:
			clear_object_flag_with_delay(object);
			break;
		case clear_flag_advance_script_ADDRESS:
			clear_flag_advance_script(object);
			break;
		case stagger_group_spacing_ADDRESS:
			stagger_group_spacing(object, p_speeds, &wave_data);
			break;
		case load_delay_and_count_down_ADDRESS:
			load_delay_and_count_down(object);
			break;
		case update_sprite_direction_frame_ADDRESS:
			update_sprite_direction_frame(object, p_speeds, &wave_data);
			break;
		case dispatch_rider_physics_state_ADDRESS:
			dispatch_rider_physics_state(object, p_speed_x, p_speed_y, p_speed_z, p_speeds, &wave_data, p_tile_pointer);
			break;
		case route_rider_collision_state_ADDRESS:
			route_rider_collision_state(object, p_speed_x, p_speed_y, p_speed_z, p_speeds, &wave_data, p_tile_pointer);
			break;
		case dispatch_enemy_action_state_ADDRESS:
			dispatch_enemy_action_state(object, p_speed_x, p_speed_y, p_speed_z, p_speeds, &wave_data, p_tile_pointer);
			break;
		case dispatch_rider_state_collision_ADDRESS:
			dispatch_rider_state_collision(object, p_speed_x, p_speed_y, p_speed_z, p_speeds, &wave_data, p_tile_pointer);
			break;
		}
	} while ((unk_105804 & 1u) != 0u);
	*p_wave_data = wave_data;
	*p_object = object;
}

/* Reads the object's frame data and applies it to its fields, then loops over the frames calling the
   frame routine until the frame runs out or the loop ends. */
void apply_object_frame(uint32_t *p_flags, uint32_t *p_value, uint32_t *p_extra, uint32_t *p_extra_two, uint32_t *p_extra_three, uint32_t *p_extra_four, uint32_t *p_extra_five, uint32_t *p_object, uint32_t *p_data, uint32_t *p_frame_object, uint32_t *p_extra_six, uint32_t *p_extra_seven)
{
	uint32_t object = *p_object;
	uint32_t d7 = 0, left_caller = 0;
	uint16_t t2 = 0;
	uint32_t t1 = 0;

	memory_sp = memory_sp - 4u;
	if (io_read8(object + 2u) == 0u)
		memory_sp = memory_sp + 4u;
	else
	{
		t1 = io_read32(object + 0x4Cu);
		d7 = t1;
		if (t1 == 0u)
			memory_sp = memory_sp + 4u;
		else
		{
			*p_data = mem_read32(d7 + (uint16_t)((uint32_t)io_read8(object + 0x13u) << 2));
			r51 = *p_data;
			*p_flags = (*p_flags & ~0xFFu) | io_read8(object + 0x16u);
			io_write8(object + 0x1Bu, io_read8(object + 0x1Bu) & ~0xFu);
			*p_value = io_read8(object + 0x21u);
			r67 = (uint16_t)(*p_value - 1u);
			*p_frame_object = object;
			for (;;)
			{
				left_caller = 0u;
				run_stage_script(p_flags, p_value, p_extra, p_extra_two, p_extra_three, p_extra_four, p_extra_five, &object, p_data, p_frame_object, p_extra_six, p_extra_seven, &left_caller);
				if (left_caller != 0u)
					break;
				t2 = r67 - 1u;
				r67 = t2;
				*p_frame_object += 0x80u;
				if (t2 == 0xFFFFu)
				{
					memory_sp = memory_sp + 4u;
					break;
				}
			}
		}
	}
	*p_object = object;
}

/* Runs a stage script, parsing frames from the level data, dispatching stream handlers by address, and
   saving or restoring CPU context for nested calls. */
void run_stage_script(uint32_t *p_saved_d0, uint32_t *p_saved_d1, uint32_t *p_saved_d2, uint32_t *p_saved_d3, uint32_t *p_saved_d4, uint32_t *p_saved_d5, uint32_t *p_saved_d6, uint32_t *p_object, uint32_t *p_saved_a3, uint32_t *p_layer, uint32_t *p_stream_pointer, uint32_t *p_saved_a6, uint32_t *p_left_caller)
{
	uint32_t saved_d0 = *p_saved_d0;
	uint32_t saved_d1 = *p_saved_d1;
	uint32_t saved_d2 = *p_saved_d2;
	uint32_t saved_d3 = *p_saved_d3;
	uint32_t saved_d4 = *p_saved_d4;
	uint32_t object = *p_object;
	uint32_t saved_a3 = *p_saved_a3;
	uint32_t layer = *p_layer;
	uint32_t saved_a6 = *p_saved_a6;
	uint32_t left_caller = *p_left_caller;
	uint8_t t3 = 0;
	uint32_t t1 = 0, t2 = 0, jump_target = 0;

	memory_sp = memory_sp - 4u;
	if ((saved_d0 & 8u) == 0u)
	{
		io_write8(object + 0x16u, io_read8(object + 0x16u) | 8u);
		t1 = (saved_a3 & ~0xFFFFu) | (r51 & 0xFFFFu);
		saved_a3 = ((saved_a3 & ~0xFFFFu) | (r51 & 0xFFFFu)) + 2u;
		r51 = saved_a3;
		if ((int16_t)mem_read16(t1) >= 0)
		{
			io_write8(layer + 0x16u, 8u);
			saved_a3 -= 2u;
			t2 = saved_a3;
			saved_a3 += 4u;
			r51 = saved_a3;
			io_write32(layer + 0x1Cu, mem_read32(t2) & 0xFFFFFFu);
			io_write8(layer + 0x17u, 1u);
		}
	}
	if ((io_read8(layer + 0x16u) & 4u) != 0u || io_read8(layer + 0x17u) == 0u)
	{
		if ((io_read8(layer + 0x16u) & 3u) == 0u)
			memory_sp = memory_sp + 4u;
		else
		{
			memory_sp = memory_sp + 4u;
			parse_stage_object_frame(object, layer, &saved_d3, p_saved_d5, p_saved_d6, p_stream_pointer, &saved_a6);
		}
	}
	else
	{
		t3 = io_read8(layer + 0x17u);
		io_write8(layer + 0x17u, t3 - 1u);
		if (t3 != 1u)
		{
			if ((io_read8(layer + 0x16u) & 3u) == 0u)
				memory_sp = memory_sp + 4u;
			else
			{
				memory_sp = memory_sp + 4u;
				parse_stage_object_frame(object, layer, &saved_d3, p_saved_d5, p_saved_d6, p_stream_pointer, &saved_a6);
			}
		}
		else
		{
			saved_a6 = io_read32(layer + 0x1Cu);
			for (;;)
			{
				saved_d3 = (saved_d3 & ~0xFFu) | mem_read8(saved_a6);
				saved_a6++;
				saved_d2 = (saved_d2 & ~0xFFu) | mem_read8(saved_a6);
				r70 = (r70 & ~0xFFu) | (saved_d2 & 0xFFu);
				saved_a6++;
				if ((uint8_t)saved_d3 != 0u)
				{
					mem_write8(layer + 0x1Au, saved_d2);
					mem_write8(layer + 0x17u, saved_d3);
					mem_write32(layer + 0x1Cu, saved_a6);
					parse_stage_object_frame(object, layer, &saved_d3, p_saved_d5, p_saved_d6, p_stream_pointer, &saved_a6);
					memory_sp = memory_sp + 4u;
					break;
				}
				mem_write8(object + 0x1Bu, mem_read8(object + 0x1Bu) | (saved_d2 & 7u));
				if ((saved_d2 & 8u) != 0u)
				{
					mem_write8(object + 0x13u, (uint8_t)mem_read16(saved_a6));
					mem_write8(object + 0x16u, 0u);
					memory_sp = memory_sp + 8u;
					saved_a6 += 2u;
					apply_object_frame(&saved_d0, &saved_d1, &saved_d2, &saved_d3, &saved_d4, p_saved_d5, p_saved_d6, &object, &saved_a3, &layer, p_stream_pointer, &saved_a6);
					left_caller = 1u;
					break;
				}
				if ((saved_d2 & 0x10u) != 0u)
				{
					mem_write16(layer + 2u, mem_read16(saved_a6));
					saved_a6 += 2u;
					mem_write8(layer + 6u, mem_read8(saved_a6));
					saved_a6++;
					mem_write8(layer + 7u, mem_read8(saved_a6));
					saved_a6++;
					mem_write8(layer + 0xFu, (uint8_t)mem_read16(saved_a6));
					saved_a6 += 2u;
					if ((mem_read8(layer + 3u) & 0x80u) != 0u)
					{
						mem_write8(layer + 0x65u, mem_read8(saved_a6));
						saved_a6++;
						mem_write8(layer + 0x67u, mem_read8(saved_a6));
						saved_a6++;
					}
					if ((mem_read8(layer + 3u) & 0x40u) != 0u)
					{
						mem_write8(layer + 0x69u, mem_read8(saved_a6));
						saved_a6++;
						mem_write8(layer + 0x6Bu, mem_read8(saved_a6));
						saved_a6++;
					}
					if ((mem_read8(layer + 3u) & 0xC0u) != 0u)
					{
						mem_write16(layer + 0xAu, mem_read16(saved_a6));
						saved_a6 += 2u;
					}
					mem_write16(layer + 0x14u, 0u);
					mem_write8(layer + 0x18u, 0u);
				}
				if ((saved_d2 & 0x20u) != 0u)
				{
					saved_a6 += 4u;
					mem_write32(memory_sp - 0x2Cu, (saved_d0 & ~0xFF00u) | (r65 & 0xFF00u));
					mem_write32(memory_sp - 0x28u, (saved_d1 & ~0xFFFFu) | (r67 & 0xFFFFu));
					mem_write32(memory_sp - 0x24u, (saved_d2 & ~0xFF00u) | (r70 & 0xFF00u));
					mem_write32(memory_sp - 0x20u, (saved_d3 & ~0xFF00u) | (r74 & 0xFF00u));
					mem_write32(memory_sp - 0x1Cu, (saved_d4 & ~0xFFFFu) | (r76 & 0xFFFFu));
					mem_write32(memory_sp - 0x18u, object);
					mem_write32(memory_sp - 0x14u, r49);
					mem_write32(memory_sp - 0x10u, r50);
					mem_write32(memory_sp - 0xCu, (saved_a3 & ~0xFFFFu) | (r51 & 0xFFFFu));
					mem_write32(memory_sp - 8u, layer);
					mem_write32(memory_sp - 4u, *p_stream_pointer);
					left_caller = 0u;
					memory_sp = memory_sp - 0x2Cu;
					jump_target = mem_read32(saved_a6 - 4u);
					switch (jump_target)
					{
					case stream_handler_013652_ADDRESS:
						stream_handler_013652(object);
						break;
					case stream_handler_013668_ADDRESS:
						stream_handler_013668(layer, p_stream_pointer, &saved_a6);
						break;
					case stream_handler_013688_ADDRESS:
						saved_a6 = stream_handler_013688(layer, saved_a6);
						break;
					case stream_handler_013690_ADDRESS:
						saved_a6 = stream_handler_013690(layer, saved_a6);
						break;
					case stream_handler_01369a_ADDRESS:
						stream_handler_01369a(layer);
						break;
					case stream_handler_0136a2_ADDRESS:
						stream_handler_0136a2(layer);
						break;
					case stream_handler_0136aa_ADDRESS:
						stream_handler_0136aa(layer);
						break;
					case stream_handler_0136b2_ADDRESS:
						stream_handler_0136b2(layer);
						break;
					case stream_handler_0136ba_ADDRESS:
						stream_handler_0136ba(layer);
						break;
					case stream_handler_0136c2_ADDRESS:
						stream_handler_0136c2(layer);
						break;
					case stream_handler_0136ca_ADDRESS:
						stream_handler_0136ca(layer);
						break;
					case stream_handler_0136d2_ADDRESS:
						stream_handler_0136d2(layer);
						break;
					case stream_handler_0136da_ADDRESS:
						stream_handler_0136da(layer);
						break;
					case stream_handler_0136e2_ADDRESS:
						saved_a6 = stream_handler_0136e2(object, saved_a6);
						break;
					case stream_handler_0136f4_ADDRESS:
						saved_a6 = stream_handler_0136f4(layer, saved_a6);
						break;
					case stream_handler_013706_ADDRESS:
						stream_handler_013706(p_stream_pointer, &saved_a6);
						break;
					case stream_handler_013714_ADDRESS:
						stream_handler_013714(p_saved_d5, p_stream_pointer, &saved_a6);
						break;
					case stream_handler_01372a_ADDRESS:
						saved_a6 = stream_handler_01372a(layer, saved_a6);
						break;
					case stream_handler_013732_ADDRESS:
						saved_a6 = stream_handler_013732(layer, saved_a6);
						break;
					case stream_handler_01373a_ADDRESS:
						stream_handler_01373a(layer);
						break;
					case stream_handler_013742_ADDRESS:
						stream_handler_013742(layer);
						break;
					case stream_handler_01374a_ADDRESS:
						stream_handler_01374a(object, p_saved_d6, p_stream_pointer, &saved_a6);
						break;
					case stream_handler_0137c4_ADDRESS:
						stream_handler_0137c4(object, p_saved_d6, p_stream_pointer, &saved_a6);
						break;
					case stream_handler_013818_ADDRESS:
						stream_handler_013818(object);
						break;
					case stream_handler_01382e_ADDRESS:
						stream_handler_01382e(&saved_d0, &saved_d1, &saved_d2, &saved_d3, &saved_d4, p_saved_d5, p_saved_d6, &object, &saved_a3, &layer, p_stream_pointer, &saved_a6, &left_caller);
						break;
					case stream_handler_023d3c_ADDRESS:
						stream_handler_023d3c(object, p_saved_d6, p_stream_pointer, &saved_a6);
						break;
					case stream_handler_023db0_ADDRESS:
						stream_handler_023db0(object, layer);
						break;
					case stream_handler_023db4_ADDRESS:
						stream_handler_023db4(layer);
						break;
					case stream_handler_023dba_ADDRESS:
						stream_handler_023dba(layer);
						break;
					case stream_handler_0247fa_ADDRESS:
						stream_handler_0247fa(object, &saved_d0, &saved_d3, &saved_d4, p_saved_d5, p_saved_d6, &saved_a3, &layer, p_stream_pointer);
						break;
					case stream_handler_025a44_ADDRESS:
						stream_handler_025a44(object, layer);
						break;
					case stream_handler_025a4c_ADDRESS:
						stream_handler_025a4c(layer, p_stream_pointer, &saved_a6);
						break;
					case stream_handler_025a5a_ADDRESS:
						stream_handler_025a5a(layer);
						break;
					case stream_handler_0260dc_ADDRESS:
						stream_handler_0260dc(layer);
						break;
					case stream_handler_026908_ADDRESS:
						saved_d0 = stream_handler_026908(saved_d0, object);
						break;
					case stream_handler_028506_ADDRESS:
						saved_d0 = stream_handler_028506(saved_d0, object, layer);
						break;
					case stream_handler_028580_ADDRESS:
						stream_handler_028580(object, layer);
						break;
					case stream_handler_02859a_ADDRESS:
						stream_handler_02859a(object, layer);
						break;
					case stream_handler_028bd0_ADDRESS:
						saved_d0 = stream_handler_028bd0(saved_d0, object);
						break;
					case stream_handler_028bd6_ADDRESS:
						saved_d0 = stream_handler_028bd6(saved_d0, object);
						break;
					case stream_handler_02b314_ADDRESS:
						stream_handler_02b314(object, &saved_d0, &saved_d3, &saved_d4, p_saved_d5, p_saved_d6, &saved_a3, &layer, p_stream_pointer);
						break;
					}
					if (left_caller != 0u)
					{
						left_caller = 0u;
						break;
					}
					saved_d0 = mem_read32(memory_sp);
					r65 = saved_d0;
					saved_d1 = mem_read32(memory_sp + 4u);
					r67 = saved_d1;
					saved_d2 = mem_read32(memory_sp + 8u);
					r70 = saved_d2;
					saved_d3 = mem_read32(memory_sp + 0xCu);
					r74 = saved_d3;
					saved_d4 = mem_read32(memory_sp + 0x10u);
					r76 = saved_d4;
					object = mem_read32(memory_sp + 0x14u);
					r49 = mem_read32(memory_sp + 0x18u);
					r50 = mem_read32(memory_sp + 0x1Cu);
					saved_a3 = mem_read32(memory_sp + 0x20u);
					r51 = saved_a3;
					layer = mem_read32(memory_sp + 0x24u);
					*p_stream_pointer = mem_read32(memory_sp + 0x28u);
					memory_sp = memory_sp + 0x2Cu;
				}
				if ((saved_d2 & 0x40u) == 0u)
				{
					if ((saved_d2 & 0x80u) != 0u)
						mem_write8(layer + 0x16u, mem_read8(layer + 0x16u) | 4u);
					saved_d3 = mem_read8(saved_a6);
					saved_a6++;
					saved_d2 = (saved_d2 & ~0xFFu) | mem_read8(saved_a6);
					r70 = (r70 & ~0xFFu) | (saved_d2 & 0xFFu);
					saved_a6++;
					mem_write8(layer + 0x1Au, saved_d2);
					mem_write8(layer + 0x17u, saved_d3);
					mem_write32(layer + 0x1Cu, saved_a6);
					parse_stage_object_frame(object, layer, &saved_d3, p_saved_d5, p_saved_d6, p_stream_pointer, &saved_a6);
					memory_sp = memory_sp + 4u;
					break;
				}
				saved_a6 = mem_read32(saved_a6);
			}
		}
	}
	*p_saved_d0 = saved_d0;
	*p_saved_d1 = saved_d1;
	*p_saved_d2 = saved_d2;
	*p_saved_d3 = saved_d3;
	*p_saved_d4 = saved_d4;
	*p_object = object;
	*p_saved_a3 = saved_a3;
	*p_layer = layer;
	*p_saved_a6 = saved_a6;
	*p_left_caller = left_caller;
}

/* Parses one frame of a stage object's animation data from the level ROM, setting its direction, speed,
   animation frame, position and hitbox fields, and advances the data pointer. */
void parse_stage_object_frame(uint32_t level_data, uint32_t object, uint32_t *p_frame_offset, uint32_t *p_extra_offset, uint32_t *p_flags, uint32_t *p_next_data, uint32_t *p_last_block)
{
	uint32_t flags = *p_flags;
	uint32_t carry = 0, extend = 0;
	uint8_t d7 = 0;
	uint16_t d0 = 0, d1 = 0, d2 = 0, d4 = 0, d7_2 = 0, extra_offset = 0;
	uint32_t a6 = 0, frame_offset = 0, last_block = 0, next_data = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t6 = 0;
	uint32_t t5 = 0, t7 = 0;

	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~1u);
	next_data = mem_read32(mem_read32(io_read32(level_data + 0x4Cu) - 4u + (int16_t)(0u - ((io_read8(object + 0x16u) & 0x10u) >> 2))) + (uint16_t)((uint32_t)io_read8(object + 0x1Au) << 2));
	t1 = mem_read8(next_data);
	d7 = t1;
	next_data++;
	if ((int8_t)t1 < 0)
		d7 = (uint8_t)(0u - d7);
	io_write8(object + 0x24u, d7);
	io_write8(object + 0x2Eu, mem_read8(next_data));
	t2 = io_read8(object + 0x24u);
	d7 = t2;
	next_data++;
	if (t2 != 0u)
	{
		a6 = direction_steps_ADDRESS + (uint16_t)((uint32_t)d7 << 1);
		d7 = io_read8(object + 0x26u);
		if (io_read8(level_data + 0x2Bu) != 0u)
			d7 = (uint8_t)(0u - d7);
		d7 -= io_read8(object + 0x2Eu);
		t3 = DATA8(a6);
		carry = (uint8_t)(d7 + t3) < d7;
		extend = carry;
		flags = (flags & ~0xFFu) | DATA8(a6 + 1u);
		io_write8(object + 0x25u, m68k_shift(M68K_LSR, (uint8_t)(d7 + t3), flags & 0x3Fu, extend, 8));
	}
	frame_offset = io_read8(object + 0x25u);
	d4 = (uint16_t)(frame_offset << 1);
	extra_offset = (uint16_t)((uint32_t)d4 << 1);
	if ((int8_t)mem_read8(next_data - 2u) < 0)
	{
		d0 = io_read8(object + 0x24u);
		d1 = (uint16_t)((uint32_t)d0 << 1);
		d2 = (uint16_t)((uint32_t)d1 << 1);
		d7 = mem_read8(next_data + frame_offset);
		if (io_read8(level_data + 0x2Bu) != 0u)
			d7 ^= 0x10u;
		io_write8(object, d7);
		next_data += d0;
		a6 = next_data;
		d7_2 = 0x19u;
		flags = (flags & ~0xFFu) | io_read8(object + 0x61u);
		if ((flags & 0x10u) == 0u && (io_read8(object + 3u) & 0x80u) == 0u && (io_read8(object + 0x2Fu) != 0u || io_read8(level_data + 0x2Fu) != 0u))
			d7_2 = 0xEu;
		if ((io_read8(object + 0x16u) & 0x20u) != 0u)
			flags = (flags & ~0xFFu) | mem_read8(a6 + frame_offset);
		else
		{
			t4 = io_read8(object + 0x6Cu);
			flags = (flags & ~0xFFu) | t4;
			if (t4 == 0u)
				flags = (flags & ~0xFFu) | mem_read8(a6 + frame_offset);
		}
		if ((io_read8(level_data + 2u) & 4u) != 0u)
		{
			t5 = object + d7_2;
			io_write8(t5, io_read8(t5) & 0x60u);
			flags = flags & ~0x60u;
			flags = flags | io_read8(object + d7_2);
		}
		io_write8(object + d7_2, flags);
		next_data += d0;
		io_write16(object + 4u, mem_read16(next_data + d4));
		next_data += d1;
		a6 = next_data;
		if ((io_read8(object + 0x16u) & 0x40u) == 0u)
			io_write8(object + 0xFu, mem_read8(a6 + frame_offset));
		next_data += d0;
		io_write8(object + 7u, mem_read8(next_data + frame_offset));
		next_data += d0;
		a6 = next_data;
		if ((io_read8(object + 0x16u) & 0x80u) == 0u)
		{
			d7_2 = (uint16_t)(int8_t)mem_read8(a6 + d4);
			if (io_read8(level_data + 0x2Bu) != 0u)
				d7_2 = (uint16_t)(0u - d7_2);
			io_write16(object + 0x58u, d7_2);
			d7_2 = (uint16_t)(int8_t)mem_read8(a6 + 1u + d4);
			io_write16(object + 0x5Au, d7_2);
			if (io_read8(object + 0xFu) != 0x20u)
			{
				r84 = 0u;
				flags = io_read8(object + 0xFu);
				io_write16(object + 0x5Au, ((int16_t)d7_2 * flags) >> 5);
				io_write16(object + 0x58u, ((int16_t)io_read16(object + 0x58u) * flags) >> 5);
			}
		}
		next_data += d1;
		if ((io_read8(object) & 0x40u) != 0u)
			io_write16(object + 0x10u, scale_table[io_read8(object + 0xFu)]);
		last_block = next_data;
		d7_2 = mem_read8(last_block + extra_offset);
		io_write16(object + 0x64u, d7_2);
		d7_2 = mem_read8(last_block + 1u + extra_offset);
		io_write16(object + 0x66u, d7_2);
		d7_2 = (uint16_t)(int8_t)mem_read8(last_block + 2u + extra_offset);
		if (io_read8(level_data + 0x2Bu) != 0u)
			d7_2 = (uint16_t)(0u - d7_2);
		io_write16(object + 0x68u, d7_2);
		io_write16(object + 0x6Au, (int8_t)mem_read8(last_block + 3u + extra_offset));
		next_data += d2;
		r70 = d2;
		r74 = frame_offset;
		r76 = d4;
		r79 = extra_offset;
		r82 = flags;
	}
	else
	{
		d7 = mem_read8(mem_read32(next_data) + frame_offset);
		next_data += 4u;
		if (io_read8(level_data + 0x2Bu) != 0u)
			d7 ^= 0x10u;
		io_write8(object, d7);
		a6 = mem_read32(next_data);
		d7_2 = 0x19u;
		flags = (flags & ~0xFFu) | io_read8(object + 0x61u);
		next_data += 4u;
		if ((flags & 0x10u) == 0u && (io_read8(object + 3u) & 0x80u) == 0u && (io_read8(object + 0x2Fu) != 0u || io_read8(level_data + 0x2Fu) != 0u))
			d7_2 = 0xEu;
		if ((io_read8(object + 0x16u) & 0x20u) != 0u)
			flags = (flags & ~0xFFu) | mem_read8(a6 + frame_offset);
		else
		{
			t6 = io_read8(object + 0x6Cu);
			flags = (flags & ~0xFFu) | t6;
			if (t6 == 0u)
				flags = (flags & ~0xFFu) | mem_read8(a6 + frame_offset);
		}
		if ((io_read8(level_data + 2u) & 4u) != 0u)
		{
			t7 = object + d7_2;
			io_write8(t7, io_read8(t7) & 0x60u);
			flags = flags & ~0x60u;
			flags = flags | io_read8(object + d7_2);
		}
		io_write8(object + d7_2, flags);
		io_write16(object + 4u, mem_read16(mem_read32(next_data) + d4));
		next_data += 4u;
		a6 = mem_read32(next_data);
		next_data += 4u;
		if ((io_read8(object + 0x16u) & 0x40u) == 0u)
			io_write8(object + 0xFu, mem_read8(a6 + frame_offset));
		a6 = mem_read32(next_data);
		next_data += 4u;
		if ((io_read8(object + 0x16u) & 0x80u) == 0u)
		{
			d7_2 = (uint16_t)(int8_t)mem_read8(a6 + d4);
			if (io_read8(level_data + 0x2Bu) != 0u)
				d7_2 = (uint16_t)(0u - d7_2);
			io_write16(object + 0x58u, d7_2);
			d7_2 = (uint16_t)(int8_t)mem_read8(a6 + 1u + d4);
			io_write16(object + 0x5Au, d7_2);
			if (io_read8(object + 0xFu) != 0x20u)
			{
				r84 = 0u;
				flags = io_read8(object + 0xFu);
				io_write16(object + 0x5Au, ((int16_t)d7_2 * flags) >> 5);
				io_write16(object + 0x58u, ((int16_t)io_read16(object + 0x58u) * flags) >> 5);
			}
		}
		if ((io_read8(object) & 0x40u) != 0u)
			io_write16(object + 0x10u, scale_table[io_read8(object + 0xFu)]);
		io_write8(object + 7u, mem_read8(mem_read32(next_data) + frame_offset));
		next_data += 4u;
		last_block = mem_read32(next_data);
		d7_2 = mem_read8(last_block + extra_offset);
		io_write16(object + 0x64u, d7_2);
		d7_2 = mem_read8(last_block + 1u + extra_offset);
		io_write16(object + 0x66u, d7_2);
		d7_2 = (uint16_t)(int8_t)mem_read8(last_block + 2u + extra_offset);
		next_data += 4u;
		if (io_read8(level_data + 0x2Bu) != 0u)
			d7_2 = (uint16_t)(0u - d7_2);
		io_write16(object + 0x68u, d7_2);
		io_write16(object + 0x6Au, (int8_t)mem_read8(last_block + 3u + extra_offset));
		r74 = frame_offset;
		r76 = d4;
		r79 = extra_offset;
		r82 = flags;
	}
	*p_frame_offset = frame_offset;
	*p_extra_offset = (*p_extra_offset & 0xFFFF0000u) | extra_offset;
	*p_flags = flags;
	*p_next_data = next_data;
	*p_last_block = last_block;
}

/* Unused: Writes a bullet direction byte to every member of the group starting at the object. */
void unreached_0135d0(uint8_t direction, uint32_t object)
{
	uint16_t count = 0;
	uint32_t a6 = 0;
	uint16_t t1 = 0;

	count = (uint16_t)(mem_read8(object + 0x21u) - 1u);
	a6 = object;
	do
	{
		mem_write8(a6 + 0x25u, direction);
		t1 = count - 1u;
		count = t1;
		a6 += 0x80u;
	} while (t1 != 0xFFFFu);
}

/* Unused: Reads a direction step table entry and updates the bullet direction of one group member if it
   changed. */
void unreached_0135e8(uint32_t object)
{
	uint32_t carry = 0, extend = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0;
	uint8_t t1 = 0, t2 = 0;

	a4 = object;
	t1 = mem_read8(a4 + 0x24u);
	d7 = t1;
	if (t1 != 0u)
	{
		a6 = direction_steps_ADDRESS + (uint16_t)((uint32_t)d7 << 1);
		d7 = (uint8_t)(mem_read8(a4 + 0x26u) - mem_read8(a4 + 0x2Eu));
		t2 = DATA8(a6);
		carry = (uint8_t)(d7 + t2) < d7;
		extend = carry;
		d7 = m68k_shift(M68K_LSR, (uint8_t)(d7 + t2), DATA8(a6 + 1u) & 0x3Fu, extend, 8);
		if (d7 != mem_read8(a4 + 0x25u))
		{
			mem_write8(a4 + 0x16u, mem_read8(a4 + 0x16u) | 1u);
			mem_write8(a4 + 0x25u, d7);
		}
	}
}

/* Unused: Sets bit 0 in the flags of every member of the group starting at the object. */
void unreached_01361e(uint32_t object)
{
	uint16_t count = 0;
	uint32_t a6 = 0;
	uint16_t t1 = 0;

	count = (uint16_t)(mem_read8(object + 0x21u) - 1u);
	a6 = object;
	do
	{
		mem_write8(a6 + 0x16u, mem_read8(a6 + 0x16u) | 1u);
		t1 = count - 1u;
		count = t1;
		a6 += 0x80u;
	} while (t1 != 0xFFFFu);
}

/* Clears bit 2 in the flags of every member of the group starting at the object. */
void clear_group_bullet_active(uint32_t object)
{
	uint16_t count = 0;
	uint32_t a6 = 0;
	uint16_t t1 = 0;

	a6 = object;
	count = (uint16_t)(io_read8(object + 0x21u) - 1u);
	do
	{
		io_write8(a6 + 0x16u, io_read8(a6 + 0x16u) & ~4u);
		t1 = count - 1u;
		count = t1;
		a6 += 0x80u;
	} while (t1 != 0xFFFFu);
}

/* Resets a stream object by clearing its fields at offsets 0, 2, 6, 7 and 0x60 to zero. */
void stream_handler_013652(uint32_t object)
{
	io_write16(object + 2u, 0u);
	io_write16(object + 0x60u, 0u);
	io_write16(object, 0u);
	io_write8(object + 7u, 0u);
	io_write8(object + 6u, 0u);
}

/* Reads two scale-table indices from the data stream and writes them as word values into the object. */
void stream_handler_013668(uint32_t object, uint32_t *p_scale_table_pointer, uint32_t *p_data_pointer)
{
	uint32_t data_pointer = *p_data_pointer;

	*p_scale_table_pointer = scale_table_ADDRESS;
	io_write16(object + 0x14u, scale_table[mem_read8(data_pointer)]);
	data_pointer++;
	io_write16(object + 0x10u, scale_table[mem_read8(data_pointer)]);
	data_pointer++;
	*p_data_pointer = data_pointer;
}

/* ORs a 16-bit mask from the data stream into the object's flag byte and advances the stream pointer. */
uint32_t stream_handler_013688(uint32_t object, uint32_t flag_data)
{
	io_write8(object + 0x16u, io_read8(object + 0x16u) | mem_read16(flag_data));
	flag_data += 2u;
	return flag_data;
}

/* ANDs the complement of a 16-bit mask from the data stream into the object's flag byte and advances the
   stream pointer. */
uint32_t stream_handler_013690(uint32_t object, uint32_t flag_data)
{
	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~mem_read16(flag_data));
	flag_data += 2u;
	return flag_data;
}

/* Sets bits 6 and 7 of the object's byte at offset 0x60 by ORing with 0xC0. */
void stream_handler_01369a(uint32_t object)
{
	io_write8(object + 0x60u, io_read8(object + 0x60u) | 0xC0u);
}

/* Clears bits 6 and 7 of the object's byte at offset 0x60 by ANDing with 0x3F. */
void stream_handler_0136a2(uint32_t object)
{
	io_write8(object + 0x60u, io_read8(object + 0x60u) & 0x3Fu);
}

/* Sets bit 7 of the object's byte at offset 0x60 by ORing with 0x80. */
void stream_handler_0136aa(uint32_t object)
{
	io_write8(object + 0x60u, io_read8(object + 0x60u) | 0x80u);
}

/* Clears bit 7 of the object's byte at offset 0x60 by ANDing with 0x7F. */
void stream_handler_0136b2(uint32_t object)
{
	io_write8(object + 0x60u, io_read8(object + 0x60u) & 0x7Fu);
}

/* Sets bit 6 of the object's byte at offset 0x60. */
void stream_handler_0136ba(uint32_t object)
{
	io_write8(object + 0x60u, io_read8(object + 0x60u) | 0x40u);
}

/* Sets bit 6 of the object's byte at offset 2. */
void stream_handler_0136c2(uint32_t object)
{
	io_write8(object + 2u, io_read8(object + 2u) | 0x40u);
}

/* Clears bit 6 of the object's byte at offset 2. */
void stream_handler_0136ca(uint32_t object)
{
	io_write8(object + 2u, io_read8(object + 2u) & 0xBFu);
}

/* Sets bit 7 of the object's byte at offset 0x16. */
void stream_handler_0136d2(uint32_t object)
{
	io_write8(object + 0x16u, io_read8(object + 0x16u) | 0x80u);
}

/* Sets bit 6 of the object's byte at offset 0x16. */
void stream_handler_0136da(uint32_t object)
{
	io_write8(object + 0x16u, io_read8(object + 0x16u) | 0x40u);
}

/* Adds signed bytes from the data at the pointer to the object's 16-bit fields at offsets 0x50 and 0x54,
   then returns the pointer advanced by two. */
uint32_t stream_handler_0136e2(uint32_t object, uint32_t data_pointer)
{
	io_write16(object + 0x50u, io_read16(object + 0x50u) + (int8_t)mem_read8(data_pointer));
	data_pointer++;
	io_write16(object + 0x54u, io_read16(object + 0x54u) + (int8_t)mem_read8(data_pointer));
	data_pointer++;
	return data_pointer;
}

/* Reads two signed byte deltas from the stream and adds them to the layer's horizontal and vertical
   scroll positions. */
uint32_t stream_handler_0136f4(uint32_t layer, uint32_t stream)
{
	io_write16(layer + 0xCu, io_read16(layer + 0xCu) + (int8_t)mem_read8(stream));
	stream++;
	io_write16(layer + 8u, io_read16(layer + 8u) + (int8_t)mem_read8(stream));
	stream++;
	return stream;
}

/* Reads a sound command byte from the stream data, advances the stream pointer, and queues or plays the
   sound. */
void stream_handler_013706(uint32_t *p_stream_read, uint32_t *p_stream_write)
{
	uint32_t stream_write = *p_stream_write;
	uint8_t sound_byte = 0;

	sound_byte = (uint8_t)mem_read16(stream_write);
	*p_stream_read = stream_write + 2u;
	queue_or_play_sound(sound_byte, stream_write);
	stream_write = *p_stream_read;
	*p_stream_write = stream_write;
}

/* Reads the sound byte from the stream data, plays it through the sound queue, resets the sprite write
   position, and advances the stream pointer past the sound command. */
void stream_handler_013714(uint32_t *p_sprite_write_position, uint32_t *p_data_pointer, uint32_t *p_stream_data)
{
	uint32_t stream_data = *p_stream_data;
	uint8_t sound_byte = 0;
	uint32_t data_pointer = 0;

	sound_byte = (uint8_t)mem_read16(stream_data);
	data_pointer = stream_data + 2u;
	queue_or_play_sound(sound_byte, stream_data);
	data_pointer += 4u;
	*p_sprite_write_position = reset_sprite_write_position();
	stream_data = data_pointer;
	*p_data_pointer = data_pointer;
	*p_stream_data = stream_data;
}

/* Reads a word from the stream and stores it as the layer's scroll speed at offset 0x18. */
uint32_t stream_handler_01372a(uint32_t layer, uint32_t stream)
{
	io_write8(layer + 0x18u, (uint8_t)mem_read16(stream));
	stream += 2u;
	return stream;
}

/* Reads a word from the stream and stores it as the layer's scroll position at offset 6. */
uint32_t stream_handler_013732(uint32_t layer, uint32_t stream)
{
	io_write8(layer + 6u, (uint8_t)mem_read16(stream));
	stream += 2u;
	return stream;
}

/* Sets bit 7 of the layer's control byte at offset 3, raising its display priority. */
void stream_handler_01373a(uint32_t layer)
{
	io_write8(layer + 3u, io_read8(layer + 3u) | 0x80u);
}

/* Clears bit 7 of the layer's control byte at offset 3, lowering its display priority. */
void stream_handler_013742(uint32_t layer)
{
	io_write8(layer + 3u, io_read8(layer + 3u) & 0x7Fu);
}

/* Reads a word from the stream, indexes into a colour table, and writes the result as colour values at
   four offsets in the layer, with a small offset difference depending on the layer's mode byte. */
void stream_handler_01374a(uint32_t layer, uint32_t *p_result, uint32_t *p_table, uint32_t *p_stream)
{
	uint16_t result = 0;

	*p_table = data_013792_ADDRESS;
	result = (uint16_t)((uint32_t)mem_read16(*p_stream) << 2);
	*p_stream += 2u;
	if (io_read8(layer + 0x13u) == 0xBu)
	{
		io_write16(layer + 0x5Cu, TABLE16(data_013792, (uint32_t)(int16_t)result));
		io_write16(layer + 0x15Cu, TABLE16(data_013792, (uint32_t)(int16_t)result));
		io_write16(layer + 0x1DCu, TABLE16(data_013792, (uint32_t)(int16_t)result));
		io_write16(layer + 0x25Cu, TABLE16(data_013792, (uint32_t)(int16_t)result));
		r82 = result;
	}
	else
	{
		io_write16(layer + 0x5Cu, TABLE16(data_013792, (uint32_t)(int16_t)result));
		io_write16(layer + 0x15Cu, TABLE16(data_013792, (uint32_t)(int16_t)result));
		io_write16(layer + 0x1DCu, TABLE16(data_013792, 0x2u + (uint32_t)(int16_t)result));
		io_write16(layer + 0x25Cu, TABLE16(data_013792, 0x2u + (uint32_t)(int16_t)result));
		r82 = result;
	}
	*p_result = (*p_result & 0xFFFF0000u) | result;
}

/* Reads a two-byte entry from the data stream, scales it by four, and writes it as a lookup value into
   the object's five scroll offsets, storing the low byte for the active object. */
void stream_handler_0137c4(uint32_t object, uint32_t *p_scroll_index, uint32_t *p_table_address, uint32_t *p_data_stream)
{
	uint16_t scroll_index = 0;

	*p_table_address = data_013792_ADDRESS;
	scroll_index = (uint16_t)((uint32_t)mem_read16(*p_data_stream) << 2);
	*p_data_stream += 2u;
	if (io_read8(object + 0x13u) == 0xAu)
	{
		io_write16(object + 0x5Cu, TABLE16(data_013792, (uint32_t)(int16_t)scroll_index));
		io_write16(object + 0x35Cu, TABLE16(data_013792, (uint32_t)(int16_t)scroll_index));
		io_write16(object + 0x3DCu, TABLE16(data_013792, (uint32_t)(int16_t)scroll_index));
		io_write16(object + 0x45Cu, TABLE16(data_013792, (uint32_t)(int16_t)scroll_index));
		io_write16(object + 0x4DCu, TABLE16(data_013792, (uint32_t)(int16_t)scroll_index));
		r82 = scroll_index;
	}
	else
	{
		io_write16(object + 0x5Cu, TABLE16(data_013792, (uint32_t)(int16_t)scroll_index));
		io_write16(object + 0x35Cu, TABLE16(data_013792, (uint32_t)(int16_t)scroll_index));
		io_write16(object + 0x3DCu, TABLE16(data_013792, 0x2u + (uint32_t)(int16_t)scroll_index));
		io_write16(object + 0x45Cu, TABLE16(data_013792, 0x2u + (uint32_t)(int16_t)scroll_index));
		io_write16(object + 0x4DCu, TABLE16(data_013792, 0x2u + (uint32_t)(int16_t)scroll_index));
		r82 = scroll_index;
	}
	*p_scroll_index = (*p_scroll_index & 0xFFFF0000u) | scroll_index;
}

/* Clears all five scroll offset fields of the object to zero. */
void stream_handler_013818(uint32_t object)
{
	io_write16(object + 0x5Cu, 0u);
	io_write16(object + 0x35Cu, 0u);
	io_write16(object + 0x3DCu, 0u);
	io_write16(object + 0x45Cu, 0u);
	io_write16(object + 0x4DCu, 0u);
}

/* Restores the saved CPU context and level data pointer from the stack, then calls
   parse_stage_object_frame to continue the stage object's animation. */
void stream_handler_01382e(uint32_t *p_saved_program_counter, uint32_t *p_saved_status_register, uint32_t *p_saved_data, uint32_t *p_frame_offset, uint32_t *p_saved_return_address, uint32_t *p_extra_offset, uint32_t *p_object_flags, uint32_t *p_object, uint32_t *p_saved_link, uint32_t *p_saved_object, uint32_t *p_frame_data_ptr, uint32_t *p_frame_data, uint32_t *p_left_caller)
{
	uint32_t object = *p_object;
	uint32_t frame_data = *p_frame_data;
	uint8_t d3 = 0;
	uint32_t a6 = 0, extra_offset = 0, saved_data = 0, saved_object = 0;

	a6 = mem_read32(frame_data) + (int16_t)((io_read8(object + 0x9Au) - 8u) << 1);
	*p_saved_program_counter = mem_read32(memory_sp);
	r65 = *p_saved_program_counter;
	*p_saved_status_register = mem_read32(memory_sp + 4u);
	r67 = *p_saved_status_register;
	saved_data = mem_read32(memory_sp + 8u);
	r70 = saved_data;
	*p_saved_return_address = mem_read32(memory_sp + 0x10u);
	object = mem_read32(memory_sp + 0x14u);
	r49 = mem_read32(memory_sp + 0x18u);
	r50 = mem_read32(memory_sp + 0x1Cu);
	*p_saved_link = mem_read32(memory_sp + 0x20u);
	r51 = *p_saved_link;
	saved_object = mem_read32(memory_sp + 0x24u);
	a6++;
	saved_data = (saved_data & ~0xFFu) | mem_read8(a6);
	r70 = (r70 & ~0xFFu) | (saved_data & 0xFFu);
	d3 = mem_read8(object + 0x97u);
	memory_sp = memory_sp + 0x2Cu;
	a6++;
	mem_write8(saved_object + 0x1Au, saved_data);
	mem_write8(saved_object + 0x17u, d3);
	mem_write32(saved_object + 0x1Cu, a6);
	parse_stage_object_frame(object, saved_object, p_frame_offset, &extra_offset, p_object_flags, p_frame_data_ptr, &a6);
	*p_left_caller = 1u;
	memory_sp = memory_sp + 4u;
	*p_saved_data = saved_data;
	*p_extra_offset = (*p_extra_offset & 0xFFFF0000u) | (extra_offset & 0xFFFFu);
	*p_object = object;
	*p_saved_object = saved_object;
	*p_frame_data = a6;
}

/* Unused: Sets the object's byte at offset 0x36 to zero. */
void unreached_013852(uint32_t object)
{
	mem_write8(object + 0x36u, 0u);
}

/* Looks up the current wave state index in a command table and dispatches to the matching handler to
   clear the display, tick the wave, run a script command, or reset the buffer. */
void dispatch_wave_state_command(void)
{
	uint32_t jump_target = 0;

	jump_target = code_table_0179e8[unk_104005];
	switch (jump_target)
	{
	case clear_display_for_stage_ADDRESS:
		clear_display_for_stage();
		return;
	case clear_sprites_and_queue_sound_ADDRESS:
		clear_sprites_and_queue_sound();
		return;
	case apply_video_layer_settings_ADDRESS:
		apply_video_layer_settings();
		return;
	case reset_sound_command_state_ADDRESS:
		reset_sound_command_state();
		return;
	case tick_wave_state_ADDRESS:
		tick_wave_state();
		return;
	case run_wave_command_ADDRESS:
		run_wave_command();
		return;
	case run_wave_script_command_ADDRESS:
		run_wave_script_command();
		return;
	case run_wave_mode_handler_ADDRESS:
		run_wave_mode_handler();
		return;
	case dispatch_wave_command_table_one_ADDRESS:
		dispatch_wave_command_table_one();
		return;
	case dispatch_wave_command_table_two_ADDRESS:
		dispatch_wave_command_table_two();
		return;
	case dispatch_wave_editor_command_ADDRESS:
		dispatch_wave_editor_command();
		return;
	case dispatch_wave_editor_command_alt_ADDRESS:
		dispatch_wave_editor_command_alt();
		return;
	case reset_wave_buffer_pointer_ADDRESS:
		reset_wave_buffer_pointer();
		return;
	}
}

/* Clears the entire display, resets the scroll state and tile layers, and plays a sound to prepare for a
   new stage or scene. */
void clear_display_for_stage(void)
{
	uint8_t d6 = 0, sound_byte = 0;
	uint32_t d7 = 0, ignored = 0, ignored_2 = 0;

	if (unk_104136 != 0u)
		return;
	unk_104005++;
	d6 = unk_104391;
	unk_104391 = 0xFFu;
	sound_byte = 0xF9u;
	send_sound_command_byte(sound_byte);
	unk_104391 = d6;
	d7 = clear_all_display_ram();
	clear_scroll_layer_tiles((uint16_t)d7);
	init_scroll_state(&ignored, &ignored_2);
}

/* Increments frame counters, fills sprite RAM with zeros, and queues a sound command through the wave
   buffer. */
void clear_sprites_and_queue_sound(void)
{
	uint16_t value = 0;

	unk_104005++;
	fill_sprite_ram_zeros();
	unk_104136++;
	value = 7u;
	advance_wave_buffer(value);
}

/* Writes priority and tile configuration registers to set up the display layers, running once while a
   flag is clear. */
void apply_video_layer_settings(void)
{
	if (unk_104136 == 0u)
	{
		io_write8(PRIORITY_5C0709, 0x34u);
		io_write8(PRIORITY_5C0707, 0x2Cu);
		io_write8(TILES_603B00, 0x10u);
		io_write8(TILES_603E00, 0x32u);
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x25u);
		unk_104005++;
	}
}

/* Reads dip switch settings, increments a counter byte, sets a flag, clears several state variables, and
   calls an empty placeholder. */
void reset_sound_command_state(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	read_dip_switch_settings(&ignored, &ignored_2);
	unk_104002 = (unk_104002 & 0xFF00u) | ((uint8_t)unk_104002 + 1u & 0xFFu);
	unk_1061A3 = 1u;
	unk_104004 = 0u;
	unk_104005 = 0u;
	unk_104006 = 0u;
	unk_104007 = 0u;
	skip_wave_command();
}

/* An empty function that does nothing, present as a stub in the video setup area. */
void skip_wave_command(void)
{
}

/* Unused: Copies a table of 32-bit entries from program data into a work RAM buffer, transferring 32
   longs in a loop. */
void unreached_017ab0(void)
{
	uint16_t count = 0;
	uint32_t a1 = 0, a2 = 0;
	uint16_t t2 = 0;
	uint32_t t1 = 0;

	a1 = unk_104380_ADDRESS;
	a2 = data_019a52_ADDRESS;
	count = 0x1Fu;
	do
	{
		t1 = a1;
		a1 += 4u;
		mem_write32(t1, DATA32(a2));
		t2 = count - 1u;
		count = t2;
		a2 += 4u;
	} while (t2 != 0xFFFFu);
}

/* Computes a masked value, then looks up the current wave state index in the command table and
   dispatches to the matching handler, as for the plain dispatch but with an extra mask step. */
void dispatch_wave_state_with_mask(void)
{
	uint32_t jump_target = 0;

	compute_masked_value();
	jump_target = code_table_017aea[unk_104005];
	switch (jump_target)
	{
	case clear_display_for_stage_ADDRESS:
		clear_display_for_stage();
		return;
	case clear_sprites_and_queue_sound_ADDRESS:
		clear_sprites_and_queue_sound();
		return;
	case apply_video_layer_settings_ADDRESS:
		apply_video_layer_settings();
		return;
	case reset_sound_command_state_ADDRESS:
		reset_sound_command_state();
		return;
	case tick_wave_state_ADDRESS:
		tick_wave_state();
		return;
	case run_wave_command_ADDRESS:
		run_wave_command();
		return;
	case run_wave_script_command_ADDRESS:
		run_wave_script_command();
		return;
	case run_wave_mode_handler_ADDRESS:
		run_wave_mode_handler();
		return;
	case dispatch_wave_command_table_one_ADDRESS:
		dispatch_wave_command_table_one();
		return;
	case dispatch_wave_command_table_two_ADDRESS:
		dispatch_wave_command_table_two();
		return;
	case dispatch_wave_editor_command_ADDRESS:
		dispatch_wave_editor_command();
		return;
	case dispatch_wave_editor_command_alt_ADDRESS:
		dispatch_wave_editor_command_alt();
		return;
	case reset_wave_buffer_pointer_ADDRESS:
		reset_wave_buffer_pointer();
		return;
	}
}

/* Computes a masked result by XORing a stored value with a byte and then ANDing with the same byte,
   storing the outcome. */
void compute_masked_value(void)
{
	uint8_t d0 = 0;

	d0 = unk_104058;
	unk_1061A4 = (unk_10405C ^ d0) & d0;
}

/* Dispatches the wave state machine: sets up the stage wave and palette, dispatches a sound command
   tick, or advances the wave sequence depending on the current state. */
void tick_wave_state(void)
{
	switch (unk_104007)
	{
	case 1:
		setup_stage_wave_and_palette();
		return;
	case 2:
		dispatch_sound_command_tick();
		return;
	case 0:
		advance_wave_counter_and_buffer();
		return;
	}
}

/* Resets the stage counters, loads the palette from its record, enqueues the wave data entries and a
   sound command, and sets up the initial wave buffer pointer. */
void setup_stage_wave_and_palette(void)
{
	uint8_t value_2 = 0;
	uint16_t d7 = 0, value = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, record = 0;

	if (unk_104136 != 0u)
		return;
	unk_104004 = 0u;
	unk_104006 = 0u;
	unk_104007++;
	record = palette_record_00e19a_ADDRESS;
	copy_palette_from_record(record, &ignored, &ignored_2, &ignored_3);
	value = 0x1927u;
	advance_wave_buffer(value);
	value = 0x1928u;
	advance_wave_buffer(value);
	value = 0x192Au;
	advance_wave_buffer(value);
	value = 0x192Cu;
	advance_wave_buffer(value);
	value = 0x192Eu;
	advance_wave_buffer(value);
	value = 0x1930u;
	advance_wave_buffer(value);
	value = 0x1932u;
	advance_wave_buffer(value);
	value = 0x1934u;
	advance_wave_buffer(value);
	value = 0x1936u;
	advance_wave_buffer(value);
	value_2 = 0xFAu;
	if (unk_104394 != 0u)
		value_2 = 0xFBu;
	enqueue_sound_byte(value_2);
	value_2 = 0xF9u;
	enqueue_sound_byte(value_2);
	d7 = unk_1061A3;
	d7 = (uint16_t)(((uint8_t)((uint32_t)d7 << 1) + 0x27u) | 0x1900u);
	advance_wave_buffer(d7);
}

/* Dispatches a sound command based on the lower bits of a state variable: sends a countdown command,
   advances a wave sequence, or stores a value depending on the mode. */
void dispatch_sound_command_tick(void)
{
	uint8_t d0 = 0;

	d0 = unk_1061A4 & 0x1Cu;
	if ((d0 & 0x10u) != 0u)
	{
		unk_104005 = unk_1061A3;
		unk_104007 = 0u;
		return;
	}
	switch (d0 & 0xCu)
	{
	case 0:
	case 12:
		skip_wave_command();
		return;
	case 4:
		send_countdown_sound_command();
		return;
	case 8:
		advance_wave_command_sequence();
		return;
	}
}

/* Decrements a countdown timer and sends a sound command pair each tick, resetting the timer to eight
   when it reaches one. */
void send_countdown_sound_command(void)
{
	uint8_t command_value = 0;
	uint8_t t1 = 0;

	command_value = unk_1061A3;
	t1 = unk_1061A3;
	unk_1061A3 = t1 - 1u;
	if (t1 != 1u)
	{
		send_sound_command_pair(command_value);
		return;
	}
	unk_1061A3 = 8u;
	send_sound_command_pair(command_value);
}

/* Reads the next value from a cycling counter, sends it as a sound command pair, and wraps the counter
   back to one after reaching nine. */
void advance_wave_command_sequence(void)
{
	uint8_t command_value = 0;

	command_value = unk_1061A3;
	unk_1061A3++;
	if (unk_1061A3 != 9u)
	{
		send_sound_command_pair(command_value);
		return;
	}
	unk_1061A3 = 1u;
	send_sound_command_pair(command_value);
}

/* Sends two sound commands through the wave buffer, each combining the command value with fixed high
   bytes and a global parameter. */
void send_sound_command_pair(uint16_t command_value)
{
	command_value = (uint16_t)command_value;
	command_value = (uint16_t)(((uint8_t)((uint32_t)command_value << 1) + 0x26u) | 0x1900u);
	advance_wave_buffer(command_value);
	command_value = (uint16_t)((command_value & ~0xFFu) | unk_1061A3);
	command_value = (uint16_t)((((command_value & ~0xFFu) | (uint8_t)((uint32_t)command_value << 1)) + 0x27u) | 0x1900u);
	advance_wave_buffer(command_value);
}

/* Dispatches the current wave command opcode to the matching handler, or returns early when the wave is
   busy. */
void run_wave_command(void)
{
	uint32_t jump_target = 0;

	if (unk_104136 != 0u)
	{
		skip_wave_command();
		return;
	}
	jump_target = code_table_017c8c[unk_104007];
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

/* Increments two wave counters and writes a value of seven into the wave buffer. */
void advance_wave_counter_and_buffer(void)
{
	uint16_t value = 0;

	unk_104136++;
	value = 7u;
	advance_wave_buffer(value);
	unk_104007++;
}

/* Increments a frame or tick counter and clears a related state flag. */
void bump_wave_tick_counter(void)
{
	unk_104007++;
	unk_106202 = 0u;
}

/* Copies a block of 31 longwords from a source table to a destination buffer, advancing a running
   counter each time. */
void copy_font_table(void)
{
	uint16_t count = 0;
	uint32_t a0 = 0, a1 = 0;
	uint16_t t2 = 0;
	uint32_t t1 = 0;

	unk_104007++;
	a0 = unk_104380_ADDRESS;
	a1 = unk_106400_ADDRESS;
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

/* Starts the wave loop by writing a base value into the wave buffer, resetting the wave index, and
   advancing from it. */
void start_wave_loop(void)
{
	uint8_t wave_index = 0;
	uint16_t value = 0;

	unk_104007++;
	unk_1061A5 = 0u;
	value = 0x1940u;
	advance_wave_buffer(value);
	wave_index = unk_1061A5;
	advance_wave_from_index(wave_index);
}

/* Decrements the wave timer and, when it reaches one, loads the next map block and advances the wave
   step. */
void tick_wave_timer_and_load(uint32_t wave, uint32_t *p_table_base, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_tile_index, uint32_t *p_palette, uint32_t *p_source_data)
{
	uint8_t tile_offset = 0;
	uint32_t source_pointer = 0;
	uint8_t t1 = 0;

	t1 = io_read8(wave + 0x32u);
	io_write8(wave + 0x32u, t1 - 1u);
	if (t1 != 1u)
		return;
	source_pointer = mem_read32(mem_read32(r50) + (uint16_t)((uint32_t)io_read8(wave + 0x43u) << 2));
	*p_palette = palettes_00fff0_ADDRESS;
	tile_offset = 0x20u;
	r79 = 0u;
	r50 += 4u;
	load_wave_map_block(tile_offset, wave, p_table_base, p_column_count, p_row_count, p_copy_flags, p_tile_index, p_palette, p_source_data, &source_pointer);
	io_write8(wave + 0x71u, io_read8(wave + 0x71u) + 1u);
}

/* Reads the next wave command from the entity's command stream at the current index, parses it, and
   increments the command index for the next call. */
void advance_wave_command(uint32_t wave_entity, uint32_t *p_command_result, uint32_t *p_table_base, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_tile_index, uint32_t *p_source_data)
{
	uint32_t command_data = 0, d0 = 0;

	d0 = io_read8(wave_entity + 0x35u);
	d0 = (uint16_t)(d0 << 2);
	command_data = mem_read32(mem_read32(r50) + d0);
	r50 += 4u;
	parse_wave_command(wave_entity, command_data, &d0, p_table_base, p_column_count, p_row_count, p_copy_flags, p_tile_index, p_source_data);
	io_write8(wave_entity + 0x71u, io_read8(wave_entity + 0x71u) + 1u);
	*p_command_result = d0;
}

/* Decrements the wave entity's countdown counter and parses a wave command when the counter reaches one. */
void parse_delayed_wave_command(uint32_t wave_entity, uint32_t *p_table_base, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_copy_flags_2, uint32_t *p_tile_index, uint32_t *p_source_data)
{
	uint32_t command_data = 0;
	uint8_t t1 = 0;

	t1 = io_read8(wave_entity + 0x32u);
	io_write8(wave_entity + 0x32u, t1 - 1u);
	if (t1 != 1u)
		return;
	command_data = io_read32(wave_entity + 0x40u);
	parse_wave_command(wave_entity, command_data, p_table_base, p_column_count, p_row_count, p_copy_flags, p_copy_flags_2, p_tile_index, p_source_data);
}

/* Reads a wave command from the data stream, loads the map block, or ends the wave if the command is a
   terminator. */
void parse_wave_command(uint32_t wave, uint32_t command_data, uint32_t *p_table_base, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_tile_index, uint32_t *p_palette, uint32_t *p_source_data)
{
	uint32_t table_base = *p_table_base;
	uint8_t tile_offset = 0;

	table_base = (table_base & ~0xFFFFu) | mem_read16(command_data);
	io_write16(wave + 0x32u, table_base);
	command_data += 2u;
	if ((uint8_t)table_base == 0xFFu)
	{
		io_write8(wave + 0x71u, io_read8(wave + 0x71u) + 1u);
		r65 = table_base;
	}
	else
	{
		*p_palette = (uint16_t)(int8_t)mem_read8(command_data);
		command_data++;
		tile_offset = (uint8_t)(uint16_t)(int8_t)mem_read8(command_data);
		command_data++;
		r79 = mem_read16(command_data);
		command_data += 2u;
		load_wave_map_block(tile_offset, wave, &table_base, p_column_count, p_row_count, p_copy_flags, p_tile_index, p_palette, p_source_data, &command_data);
		io_write32(wave + 0x40u, command_data);
	}
	*p_table_base = table_base;
}

/* Reads the enemy's map offsets, combines them with the running tile offset, and loads a map block with
   copy flags set to two. */
void load_wave_map_block(uint8_t tile_offset, uint32_t enemy, uint32_t *p_table_base, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_tile_index, uint32_t *p_tile_offset_out, uint32_t *p_source_data_pointer, uint32_t *p_source_pointer)
{
	uint32_t saved_r50 = 0;

	saved_r50 = r50;
	*p_tile_offset_out = (uint16_t)(*p_tile_offset_out + io_read16(enemy + 0x50u));
	tile_offset += io_read16(enemy + 0x54u);
	*p_tile_index = r79 & 0xFFu;
	load_map_block_copy(tile_offset, p_table_base, p_column_count, p_row_count, p_copy_flags, p_tile_index, p_tile_offset_out, p_source_data_pointer, p_source_pointer);
	r50 = saved_r50;
}

/* Advances the object's frame counter when the game is running and the start flag is set. */
void advance_frame_if_running(uint32_t object)
{
	if (unk_104318 == 0u && unk_1060AD != 0u)
		io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
}

/* Reads wave data from the enemy's pointer and initialises the next batch of enemies with their speeds,
   then increments the enemy's counter if the returned mode is nonzero. */
void initialise_wave_from_enemy(uint32_t enemy, uint32_t *p_mode_out, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_extend)
{
	uint32_t y_position = *p_y_position;
	uint32_t extend = 0;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;
	uint32_t stack = 0;
	uint8_t t1 = 0;

	table_address = mem_read32(r50);
	stack = r50 + 4u;
	initialise_wave_batch(enemy, table_address, &ignored, &y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_extend, &extend);
	d0 = r64 & 0xFFu;
	r50 = stack;
	t1 = d0 & 0xFu;
	*p_mode_out = t1;
	if (t1 != 0u)
		io_write8(enemy + 0x71u, io_read8(enemy + 0x71u) + 1u);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Checks a flag at offset 0x39, advances the frame counter if the flag's bit 4 is set, clears that bit,
   and advances the frame counter again. */
void clear_bit_four_advance_frame(uint32_t object)
{
	uint16_t d7 = 0;
	uint32_t t1 = 0;

	d7 = mem_read16(r50);
	r50 += 2u;
	if ((io_read8(object + 0x39u + (int16_t)d7) & 0x10u) != 0u)
		io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
	t1 = object + 0x39u + (int16_t)d7;
	io_write8(t1, io_read8(t1) & 0xEFu);
	io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
}

/* Counts down a delay timer at offset 0x74, loading a value from a table when it reaches zero, and
   advances the frame counter when the timer expires. */
void count_down_frame_delay(uint32_t object)
{
	uint8_t t1 = 0;

	if (io_read8(object + 0x74u) == 0u)
	{
		io_write8(object + 0x74u, TABLE8(rank_pairs_01593c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		return;
	}
	t1 = io_read8(object + 0x74u);
	io_write8(object + 0x74u, t1 - 1u);
	if (t1 == 1u)
		io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
}

/* Dispatches the object's state for a type 80 object to spawn it, update it, load the stage background,
   set walk or death states, check an explosion hit, or clear enemy slots. */
void dispatch_type_80_state(uint16_t state_index, uint32_t object, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_tile_offset, uint32_t *p_spawn_type, uint32_t *p_source_data_pointer)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_024cf4, 0x18u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case spawn_type_80_with_activation_ADDRESS:
		*p_collision_tile = spawn_type_80_with_activation(object);
		break;
	case update_type_80_object_ADDRESS:
		update_type_80_object(object);
		break;
	case set_state_0x25_decrement_counter_ADDRESS:
		set_state_0x25_decrement_counter(object);
		break;
	case load_stage_background_ADDRESS:
		load_stage_background(object, p_column_count, p_row_count, p_tile_number, p_tile_offset, p_spawn_type, p_source_data_pointer);
		break;
	case set_enemy_walk_left_state_ADDRESS:
		set_enemy_walk_left_state(object);
		break;
	case set_enemy_death_state_ADDRESS:
		set_enemy_death_state(object);
		break;
	case check_explosion_hit_ADDRESS:
		check_explosion_hit(*p_tile_number, object, p_collision_tile, p_tile_offset, p_spawn_type, p_source_data_pointer);
		break;
	case clear_type_80_enemy_slots_ADDRESS:
		clear_type_80_enemy_slots(object);
		break;
	}
}

/* Dispatches a type-80 enemy's state to the matching handler, such as spawning, updating, walking left,
   or dying. */
void run_type_80_state_handler(uint16_t state_index, uint32_t object, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_result, uint32_t *p_tile_offset, uint32_t *p_source_data, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_024d20, 0x18u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case spawn_type_80_object_ADDRESS:
		*p_result = spawn_type_80_object(object);
		break;
	case update_type_80_object_ADDRESS:
		update_type_80_object(object);
		break;
	case set_state_0x25_decrement_counter_ADDRESS:
		set_state_0x25_decrement_counter(object);
		break;
	case load_stage_background_ADDRESS:
		load_stage_background(object, p_column_count, p_row_count, p_copy_flags, p_tile_offset, p_source_data, p_target_slot);
		break;
	case set_enemy_walk_left_state_ADDRESS:
		set_enemy_walk_left_state(object);
		break;
	case set_enemy_death_state_ADDRESS:
		set_enemy_death_state(object);
		break;
	case check_explosion_hit_ADDRESS:
		check_explosion_hit(*p_copy_flags, object, p_result, p_tile_offset, p_source_data, p_target_slot);
		break;
	case clear_type_80_enemy_slots_ADDRESS:
		clear_type_80_enemy_slots(object);
		break;
	}
}

/* Dispatches a flagged type-80 enemy's state to the matching handler, such as spawning with a flag,
   walking right, or dying. */
void run_type_80_flagged_state_handler(uint16_t state_index, uint32_t object, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_result, uint32_t *p_tile_offset, uint32_t *p_source_data, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_024d4c, 0x18u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case spawn_type_80_with_flag_ADDRESS:
		*p_result = spawn_type_80_with_flag(object);
		break;
	case update_type_80_object_alt_ADDRESS:
		update_type_80_object_alt(object);
		break;
	case set_state_0x26_decrement_counter_ADDRESS:
		set_state_0x26_decrement_counter(object);
		break;
	case load_stage_background_ADDRESS:
		load_stage_background(object, p_column_count, p_row_count, p_copy_flags, p_tile_offset, p_source_data, p_target_slot);
		break;
	case set_enemy_walk_right_state_ADDRESS:
		set_enemy_walk_right_state(object);
		break;
	case set_enemy_death_state_ADDRESS:
		set_enemy_death_state(object);
		break;
	case check_explosion_hit_ADDRESS:
		check_explosion_hit(*p_copy_flags, object, p_result, p_tile_offset, p_source_data, p_target_slot);
		break;
	case clear_type_80_enemy_slots_ADDRESS:
		clear_type_80_enemy_slots(object);
		break;
	}
}

/* Sets the object's activation flag and initialises it as a type 80 object. */
uint32_t spawn_type_80_with_activation(uint32_t object)
{
	uint8_t object_type = 0;

	io_write8(object + 0x2Bu, 1u);
	object_type = 0x23u;
	return init_type_80_object(object_type, object);
}

/* Initialises the object as a type 80 object without changing any flags. */
uint32_t spawn_type_80_object(uint32_t object)
{
	uint8_t object_type = 0;

	object_type = 0x23u;
	return init_type_80_object(object_type, object);
}

/* Sets a flag on the object and initialises it as a type 80 object. */
uint32_t spawn_type_80_with_flag(uint32_t object)
{
	uint8_t object_type = 0;

	object_type = 0x24u;
	io_write8(object + 0x18u, 1u);
	return init_type_80_object(object_type, object);
}

/* Initialises a type 80 object with the given type, loads its sprite parts from the parts table, sets
   the animation timer, and advances the object state. */
uint32_t init_type_80_object(uint8_t object_type, uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x38F64u);
	io_write8(object + 0x13u, object_type);
	io_write8(object + 6u, 0x10u);
	io_write8(object + 0x86u, 0x10u);
	io_write8(object + 0x106u, 0x10u);
	data_pointer = type_minus_80_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x72u, 0xC0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Sets the flash flag and clears animation flags for a type 80 object, then checks if the active enemy
   is in state 1 and forces the object state to 0xFD. */
void update_type_80_object(uint32_t object)
{
	uint32_t a1 = 0;

	set_flash_flag_if_noise_active(object);
	clear_animation_flags_and_tick_timer(object);
	if (unk_106158 != 0u)
	{
		a1 = unk_106158;
		r49 = a1;
		if (mem_read8(a1 + 0x41u) == 1u)
			io_write8(object + 0x31u, 0xFDu);
	}
}

/* Sets a byte at offset 0x60 of the object to a flash flag when the noise flag is active. */
void set_flash_flag_if_noise_active(uint32_t object)
{
	if (unk_1060AD != 0u)
		io_write8(object + 0x60u, 0x40u);
}

/* Sets the flash flag and clears the animation flag for a type 80 object, then checks if the active
   enemy is in state 1 and forces the object state to 0xFD. */
void update_type_80_object_alt(uint32_t object)
{
	uint32_t a1 = 0;

	set_flash_flag_if_noise_active(object);
	clear_anim_flag_and_tick_timer(object);
	if (unk_106158 != 0u)
	{
		a1 = unk_106158;
		r49 = a1;
		if (mem_read8(a1 + 0x41u) == 1u)
			io_write8(object + 0x31u, 0xFDu);
	}
}

/* Decrements a timer at offset 0x72 by 0x20, clearing animation-related flags at offsets 0x16 and 0x116
   when the timer reaches 0xC0. */
void clear_animation_flags_and_tick_timer(uint32_t object)
{
	uint16_t d0 = 0;

	d0 = io_read8(object + 0x72u);
	if (d0 < io_read16(object + 0xAu))
		return;
	if (d0 == 0xC0u)
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
	io_write8(object + 0x72u, io_read8(object + 0x72u) - 0x20u);
}

/* Decrements a timer at offset 0x72 by 0x20, clearing the animation flag at offset 0x96 when the timer
   reaches 0xC0. */
void clear_anim_flag_and_tick_timer(uint32_t object)
{
	uint16_t d0 = 0;

	d0 = io_read8(object + 0x72u);
	if (d0 < io_read16(object + 0xAu))
		return;
	if (d0 == 0xC0u)
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
	io_write8(object + 0x72u, io_read8(object + 0x72u) - 0x20u);
}

/* Sets the object's state byte at offset 0x13 to 0x25, clears offset 0x16, and decrements a counter at
   offset 0x31. */
void set_state_0x25_decrement_counter(uint32_t object)
{
	io_write8(object + 0x13u, 0x25u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
}

/* Sets the object's state byte at offset 0x13 to 0x26, clears offset 0x16, and decrements a counter at
   offset 0x31. */
void set_state_0x26_decrement_counter(uint32_t object)
{
	io_write8(object + 0x13u, 0x26u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
}

/* Loads three map blocks from fixed data tables for the stage background, sets the object's byte at 0x31
   to a stage marker, and returns the tile offset. */
void load_stage_background(uint32_t object, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_table_index, uint32_t *p_tile_offset, uint32_t *p_source_data_pointer)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, source_pointer = 0, tile_index = 0, tile_offset = 0;

	mem_write8(unk_106158 + 0x41u, 1u);
	source_pointer = data_024eca_ADDRESS;
	tile_index = 0xC8u;
	tile_offset = 0x20u;
	load_map_block_with_source(source_pointer, &ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &tile_index, &tile_offset, &ignored_6);
	source_pointer = data_024ed4_ADDRESS;
	tile_index = 0xC8u;
	tile_offset = 0xE0u;
	load_map_block_with_source(source_pointer, &ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &tile_index, &tile_offset, &ignored_6);
	source_pointer = data_024ed4_ADDRESS;
	*p_tile_offset = 0x128u;
	tile_offset = 0xE0u;
	load_map_block_with_source(source_pointer, &ignored, p_column_count, p_row_count, p_copy_flags, p_table_index, p_tile_offset, &tile_offset, p_source_data_pointer);
	io_write8(object + 0x31u, 0xFAu);
}

/* Sets the enemy's animation to the left-walk frames, clears its action flag, and decrements its state
   timer. */
void set_enemy_walk_left_state(uint32_t enemy)
{
	io_write8(enemy + 0x13u, 0x27u);
	io_write8(enemy + 0x16u, 0u);
	io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) - 1u);
}

/* Sets the enemy's animation to the right-walk frames, clears its action flag, and decrements its state
   timer. */
void set_enemy_walk_right_state(uint32_t enemy)
{
	io_write8(enemy + 0x13u, 0x28u);
	io_write8(enemy + 0x16u, 0u);
	io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) - 1u);
}

/* Decrements the enemy's state timer, sets its facing direction to face left, positions its sprite
   offsets, and sets its animation frame to the death pose. */
void set_enemy_death_state(uint32_t enemy)
{
	io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) - 1u);
	io_write8(enemy + 0x60u, io_read8(enemy + 0x60u) | 0x80u);
	io_write16(enemy + 0x7Eu, 0xFFD0u);
	io_write8(enemy + 6u, 0x40u);
	io_write8(enemy + 0x86u, 0x40u);
	io_write8(enemy + 0x106u, 0x40u);
	io_write8(enemy + 0x72u, 8u);
}

/* Checks the object for a hit, and on contact it adjusts the position, clears the velocities, decrements
   the hit counter and sets the knockdown state, after a countdown. */
void check_explosion_hit(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t y_position = 0;
	uint8_t t1 = 0;

	clamp_object_y_position(object);
	if (io_read8(object + 0x72u) != 0u)
	{
		t1 = io_read8(object + 0x72u);
		io_write8(object + 0x72u, t1 - 1u);
		if (t1 == 1u)
		{
			*p_y_position = 0u;
			r82 = 0u;
			r84 = 0u;
			y_position = palettes_00fff0_ADDRESS;
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position, p_target_slot, &carry, &extend);
			r76 = *p_collision_tile;
			if (carry && (r76 & 0x800u) == 0u)
			{
				io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
				clear_object_velocities(object);
				io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
				io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
				io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
				io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
				io_write8(object + 0x6Eu, 4u);
			}
		}
		return;
	}
	*p_y_position = 0u;
	r82 = 0u;
	r84 = 0u;
	y_position = palettes_00fff0_ADDRESS;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry && (r76 & 0x800u) == 0u)
	{
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		clear_object_velocities(object);
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
		io_write8(object + 0x6Eu, 4u);
	}
}

/* Clears the enemy slot table for the object when its animation flag bit 2 is set. */
void clear_type_80_enemy_slots(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) == 0u)
		return;
	clear_enemy_slot_table(object);
}

/* Dispatches the wave entity's current state to the matching handler, which initialises the object,
   finds a nearby sprite, spawns a batch of enemies, or scrolls the background. */
void dispatch_wave_state_handler(uint16_t state, uint32_t object, uint32_t *p_result, uint32_t *p_flags, uint32_t *p_tile_index, uint32_t *p_tile_index_2, uint32_t *p_tile_offset, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_024f8a, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case init_type_81_object_ADDRESS:
		*p_tile_index_2 = init_type_81_object(object);
		return;
	case find_sprite_in_window_if_close_ADDRESS:
		find_sprite_in_window_if_close(object, p_tile_index, p_tile_offset, p_source_data, p_source_data_2);
		return;
	case spawn_wave_batch_three_ADDRESS:
		spawn_wave_batch_three(object, p_tile_index, p_tile_index_2, p_tile_offset, p_source_data, p_source_data_2);
		return;
	case start_wave_scroll_sequence_ADDRESS:
		start_wave_scroll_sequence(object, p_result, p_flags, p_tile_index, p_tile_offset, p_source_data, p_source_data_2);
		return;
	}
}

/* Initialises a type 81 object with type 0x29, loads its sprite parts from the parts table, and advances
   the object state. */
uint32_t init_type_81_object(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x38F64u);
	io_write8(object + 0x13u, 0x29u);
	io_write8(object + 6u, 2u);
	io_write8(object + 0x86u, 2u);
	io_write8(object + 0x106u, 2u);
	data_pointer = type_minus_81_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Finds a visible sprite in the object's window if the object is close enough to the screen edge, and
   copies the results back. */
void find_sprite_in_window_if_close(uint32_t object, uint32_t *p_y_range, uint32_t *p_x_range, uint32_t *p_y_distance, uint32_t *p_sprite_slot)
{
	uint16_t y_range = (uint16_t)*p_y_range;
	uint32_t x_range = *p_x_range;
	uint32_t y_distance = *p_y_distance;
	uint32_t d3 = 0, window = 0;

	if (io_read16(object + 0x50u) >= 0x198u)
		return;
	window = object;
	find_visible_sprite_in_window(window, &d3, &x_range, &y_distance, p_sprite_slot);
	*p_y_range = (*p_y_range & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_x_range = (*p_x_range & 0xFFFF0000u) | (x_range & 0xFFFFu);
	*p_y_distance = (*p_y_distance & 0xFFFF0000u) | (y_distance & 0xFFFFu);
}

/* Sets the entity's state byte to twelve, flags the spawn, then spawns three enemy waves from child
   scripts and decrements the entity's wave counter. */
void spawn_wave_batch_three(uint32_t entity, uint32_t *p_wave_data, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_object_pointer)
{
	uint32_t wave_data = *p_wave_data;
	uint32_t extend = 0;
	uint32_t entity_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, table_address = 0;

	io_write8(entity + 0x72u, 0xCu);
	unk_104317 = 1u;
	unk_104318 = 1u;
	table_address = child_script_02503e_ADDRESS;
	entity_2 = entity;
	spawn_wave_from_entity(entity_2, &ignored, &wave_data, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
	table_address = 0x25046u;
	entity_2 = entity;
	spawn_wave_from_entity(entity_2, &ignored, &wave_data, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
	table_address = 0x2504Eu;
	entity_2 = entity;
	spawn_wave_from_entity(entity_2, &ignored, &wave_data, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_object_pointer, &table_address, &extend);
	io_write8(entity + 0x31u, io_read8(entity + 0x31u) - 1u);
	*p_wave_data = (*p_wave_data & 0xFFFF0000u) | (wave_data & 0xFFFFu);
}

/* Ticks the wave timer and, when it expires, scrolls the background, loads the map block, clears the
   enemy table, and flashes sprites. */
void start_wave_scroll_sequence(uint32_t wave, uint32_t *p_result, uint32_t *p_flags, uint32_t *p_tile_index, uint32_t *p_tile_index_2, uint32_t *p_tile_offset, uint32_t *p_source_data)
{
	uint8_t colour = 0, tile_offset = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, source_pointer = 0, tile_offset_out = 0;
	uint8_t t1 = 0;

	t1 = io_read8(wave + 0x72u);
	io_write8(wave + 0x72u, t1 - 1u);
	if (t1 != 1u)
		return;
	source_pointer = data_0250c2_ADDRESS;
	tile_offset_out = 0u;
	tile_offset = 0x10u;
	scroll_map_block(tile_offset, wave, source_pointer, &ignored, &ignored_2, &ignored_3, &tile_offset_out, &ignored_4);
	source_pointer = data_0250d0_ADDRESS;
	*p_tile_offset = 0x60u;
	tile_offset = 0xD0u;
	load_wave_map_block(tile_offset, wave, &ignored_5, &ignored_6, &ignored, p_tile_index, p_tile_index_2, p_tile_offset, p_source_data, &source_pointer);
	clear_enemy_slot_table(wave);
	unk_104317 = 0u;
	colour = 1u;
	r70 = 0x20u;
	*p_flags = 0x20u;
	*p_result = flash_three_sprites(colour, (uint8_t)*p_flags);
}

/* Writes a colour value to three sprite slots at fixed intervals in sprite RAM and ORs the given flags
   into the global flash state. */
uint32_t flash_three_sprites(uint8_t colour, uint8_t flags)
{
	uint32_t a1 = 0, count = 0;
	uint16_t t1 = 0;

	count = 3u;
	a1 = SPRITE_RAM + 0x1C80u;
	do
	{
		if (io_read8(a1 + 2u) != 0u)
			io_write8(a1 + 0xFAu, colour);
		a1 += 0x300u;
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	unk_106118 |= flags;
	r49 = a1;
	r67 = count;
	return count;
}

/* Adds the object's horizontal and vertical scroll offsets to the tile position and loads a map block
   with source data for a scrolling background section. */
void scroll_map_block(uint32_t tile_offset, uint32_t object, uint32_t source_pointer, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_table_index, uint32_t *p_tile_offset_out, uint32_t *p_source_data_pointer)
{
	uint32_t ignored = 0, ignored_2 = 0;

	*p_tile_offset_out = (uint16_t)(*p_tile_offset_out + io_read16(object + 0x50u));
	tile_offset = (uint16_t)(tile_offset + io_read16(object + 0x54u));
	load_map_block_with_source(source_pointer, &ignored, &ignored_2, p_row_count, p_copy_flags, p_table_index, p_tile_offset_out, &tile_offset, p_source_data_pointer);
}

/* Dispatches a type 82 object's state through its handler table, calling init, sprite search, wave
   spawn, countdown, or slot clear. */
void dispatch_type_82_handler(uint16_t state_index, uint32_t object, uint32_t *p_flash_result, uint32_t *p_flash_flags, uint32_t *p_y_range, uint32_t *p_spawn_result, uint32_t *p_x_range, uint32_t *p_y_distance, uint32_t *p_sprite_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0250e0, 0xCu + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case init_type_82_object_ADDRESS:
		*p_spawn_result = init_type_82_object(object);
		return;
	case find_sprite_in_window_ADDRESS:
		find_sprite_in_window(object, p_y_range, p_x_range, p_y_distance, p_sprite_slot);
		return;
	case spawn_wave_batch_two_ADDRESS:
		spawn_wave_batch_two(object, p_y_range, p_spawn_result, p_x_range, p_y_distance, p_sprite_slot);
		return;
	case countdown_load_scroll_map_ADDRESS:
		countdown_load_scroll_map(object, p_flash_result, p_flash_flags, p_y_range, p_x_range, p_y_distance, p_sprite_slot);
		return;
	case clear_enemy_slots_if_flag_ADDRESS:
		clear_enemy_slots_if_flag(object);
		return;
	}
}

/* Initialises a type 82 object with type 0x2A, adjusts its x position by the scroll difference, stores
   it as the active enemy, loads its sprite parts, and advances the object state. */
uint32_t init_type_82_object(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write16(object + 0x54u, io_read16(object + 0x54u) + ((uint16_t)(unk_106186 >> 16u) - (uint16_t)(unk_106016 >> 16u)));
	unk_10615C = object;
	io_write32(object + 0x4Cu, 0x38F64u);
	io_write8(object + 0x13u, 0x2Au);
	io_write8(object + 6u, 2u);
	io_write8(object + 0x86u, 2u);
	io_write8(object + 0x106u, 2u);
	io_write8(object + 0x186u, 2u);
	data_pointer = type_minus_82_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Finds a visible sprite matching the object's window criteria and copies the y range, x range, y
   distance, and sprite slot back to the caller. */
void find_sprite_in_window(uint32_t object, uint32_t *p_y_range, uint32_t *p_x_range, uint32_t *p_y_distance, uint32_t *p_sprite_slot)
{
	uint32_t x_range = *p_x_range;
	uint32_t y_distance = *p_y_distance;
	uint32_t d3 = 0, window = 0;

	window = object;
	find_visible_sprite_in_window(window, &d3, &x_range, &y_distance, p_sprite_slot);
	*p_y_range = (*p_y_range & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_x_range = (*p_x_range & 0xFFFF0000u) | (x_range & 0xFFFFu);
	*p_y_distance = (*p_y_distance & 0xFFFF0000u) | (y_distance & 0xFFFFu);
}

/* Sets the entity's state byte to twelve, flags the spawn, then spawns two enemy waves from child
   scripts and decrements the entity's wave counter. */
void spawn_wave_batch_two(uint32_t entity, uint32_t *p_wave_data, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_object_pointer)
{
	uint32_t wave_data = *p_wave_data;
	uint32_t extend = 0;
	uint32_t entity_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, table_address = 0;

	io_write8(entity + 0x72u, 0xCu);
	unk_104317 = 1u;
	unk_104318 = 1u;
	table_address = child_script_0251a4_ADDRESS;
	entity_2 = entity;
	spawn_wave_from_entity(entity_2, &ignored, &wave_data, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
	table_address = 0x251ACu;
	entity_2 = entity;
	spawn_wave_from_entity(entity_2, &ignored, &wave_data, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_object_pointer, &table_address, &extend);
	io_write8(entity + 0x31u, io_read8(entity + 0x31u) - 1u);
	*p_wave_data = (*p_wave_data & 0xFFFF0000u) | (wave_data & 0xFFFFu);
}

/* Decrements the object's countdown byte, and when it reaches one clears flags, loads two scroll map
   blocks, resets the scroll trigger, and flashes sprites. */
void countdown_load_scroll_map(uint32_t object, uint32_t *p_flash_result, uint32_t *p_flash_flags, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_tile_offset, uint32_t *p_source_data)
{
	uint8_t colour = 0, tile_offset = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, source_pointer = 0, tile_offset_out = 0;
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(object + 2u, io_read8(object + 2u) & 0x7Fu);
	io_write8(object + 0x82u, io_read8(object + 0x82u) & 0x7Fu);
	io_write8(object + 0x102u, io_read8(object + 0x102u) & 0x7Fu);
	io_write8(object + 0x182u, io_read8(object + 0x182u) & 0x7Fu);
	source_pointer = data_02520a_ADDRESS;
	tile_offset_out = palettes_00ff70_ADDRESS;
	tile_offset = 0xC8u;
	scroll_map_block(tile_offset, object, source_pointer, &ignored, &ignored_2, &ignored_3, &tile_offset_out, &ignored_4);
	source_pointer = data_025216_ADDRESS;
	*p_tile_offset = 0x10u;
	tile_offset = 0x28u;
	scroll_map_block(tile_offset, object, source_pointer, &ignored, p_row_count, p_copy_flags, p_tile_offset, p_source_data);
	unk_104317 = 0u;
	io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
	colour = 2u;
	r70 = (r70 & ~0xFFu) | 0x10u;
	*p_flash_flags = r70 & 0xFFu;
	*p_flash_result = flash_three_sprites(colour, (uint8_t)*p_flash_flags);
}

/* Clears the enemy slot table when a flag is not set, otherwise resets the slot counter. */
void clear_enemy_slots_if_flag(uint32_t table)
{
	if ((unk_106118 & 0x10u) == 0u)
	{
		unk_10615C = 0u;
		clear_enemy_slot_table(table);
	}
}

/* Dispatches an enemy object's state, spawning enemy type 44, updating its blink cycle, or spawning
   waves and loading map blocks. */
void dispatch_enemy_44_handler(uint16_t state_index, uint32_t object, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_spawn_result, uint32_t *p_speed_x, uint32_t *p_table_index, uint32_t *p_tile_offset)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_025252, 0x4u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case spawn_enemy_type_44_ADDRESS:
		*p_spawn_result = spawn_enemy_type_44(object);
		break;
	case update_enemy_blink_cycle_ADDRESS:
		update_enemy_blink_cycle(object);
		break;
	case spawn_wave_and_load_map_ADDRESS:
		spawn_wave_and_load_map(object, p_column_count, p_row_count, p_copy_flags, p_spawn_result, p_speed_x, p_table_index, p_tile_offset);
		break;
	}
}

/* Dispatches a flagged enemy object's state, spawning enemy type 44 with a flag set, updating its blink
   cycle, or spawning waves and loading map blocks. */
void dispatch_flagged_enemy_handler(uint16_t state_index, uint32_t object, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_spawn_result, uint32_t *p_speed_x, uint32_t *p_table_index, uint32_t *p_tile_offset)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_02526a, 0x4u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case spawn_enemy_44_with_flag_ADDRESS:
		*p_spawn_result = spawn_enemy_44_with_flag(object);
		break;
	case update_enemy_blink_cycle_ADDRESS:
		update_enemy_blink_cycle(object);
		break;
	case spawn_wave_and_load_map_ADDRESS:
		spawn_wave_and_load_map(object, p_column_count, p_row_count, p_copy_flags, p_spawn_result, p_speed_x, p_table_index, p_tile_offset);
		break;
	}
}

/* Sets the object's byte at offset 0x40 to 1 and then spawns enemy type 44. */
uint32_t spawn_enemy_44_with_flag(uint32_t object)
{
	io_write8(object + 0x40u, 1u);
	return spawn_enemy_type_44(object);
}

/* Sets up and loads parts for enemy type 44, then increments its animation counter. */
uint32_t spawn_enemy_type_44(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x38F64u);
	io_write8(object + 0x13u, 0x2Cu);
	io_write8(object + 6u, 0x10u);
	io_write8(object + 0x86u, 0x10u);
	data_pointer = part_records_0252aa_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Resets the enemy's facing direction when near the left edge, advances its blink counter, and toggles
   its facing-direction bit every four frames. */
void update_enemy_blink_cycle(uint32_t enemy)
{
	if (io_read16(enemy + 0x50u) < 0x180u)
		io_write8(enemy + 0x60u, 0x40u);
	io_write8(enemy + 0x72u, io_read8(enemy + 0x72u) + 1u);
	if ((io_read8(enemy + 0x72u) & 7u) < 4u)
	{
		io_write8(enemy + 0x82u, io_read8(enemy + 0x82u) & 0x7Fu);
		return;
	}
	io_write8(enemy + 0x82u, io_read8(enemy + 0x82u) | 0x80u);
}

/* Spawns multiple enemy waves from entity tables and loads map blocks, with a conditional branch that
   skips some waves and loads a different map block set. */
void spawn_wave_and_load_map(uint32_t object, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_speed_x, uint32_t *p_table_index, uint32_t *p_tile_offset, uint32_t *p_source_data)
{
	uint32_t extend = 0;
	uint8_t tile_offset = 0;
	uint32_t entity = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0, ignored_9 = 0, source_pointer = 0, table_address = 0, tile_offset_out = 0;

	unk_1061AA = io_read8(object + 0x61u) & 0xFu;
	table_address = child_script_0253da_ADDRESS;
	entity = object;
	spawn_wave_from_entity(entity, &ignored, &ignored_2, p_speed_x, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &table_address, &extend);
	table_address = 0x253E2u;
	entity = object;
	spawn_wave_from_entity(entity, &ignored, &ignored_2, p_speed_x, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &table_address, &extend);
	table_address = 0x253EAu;
	entity = object;
	spawn_wave_from_entity(entity, &ignored, &ignored_2, p_speed_x, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &table_address, &extend);
	table_address = 0x253FAu;
	entity = object;
	spawn_wave_from_entity(entity, &ignored, &ignored_2, p_speed_x, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &table_address, &extend);
	table_address = 0x25402u;
	entity = object;
	spawn_wave_from_entity(entity, &ignored, &ignored_2, p_speed_x, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &table_address, &extend);
	table_address = 0x2540Au;
	entity = object;
	spawn_wave_from_entity(entity, &ignored, &ignored_2, p_speed_x, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &table_address, &extend);
	table_address = 0x25412u;
	entity = object;
	spawn_wave_from_entity(entity, &ignored, &ignored_2, p_speed_x, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &table_address, &extend);
	if (io_read8(object + 0x40u) != 0u)
	{
		table_address = 0x25422u;
		entity = object;
		spawn_wave_from_entity(entity, &ignored, &ignored_2, p_speed_x, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &table_address, &extend);
		source_pointer = data_025444_ADDRESS;
		*p_tile_offset = 0xFFC0u;
		tile_offset = 0x88u;
		scroll_map_block_no_base(tile_offset, object, source_pointer, p_column_count, p_row_count, p_copy_flags, p_table_index, p_tile_offset, p_source_data);
		clear_enemy_slot_table(object);
		return;
	}
	table_address = 0x253F2u;
	entity = object;
	spawn_wave_from_entity(entity, &ignored, &ignored_2, p_speed_x, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &table_address, &extend);
	table_address = 0x2541Au;
	entity = object;
	spawn_wave_from_entity(entity, &ignored, &ignored_2, p_speed_x, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &table_address, &extend);
	source_pointer = data_02542a_ADDRESS;
	tile_offset_out = 0xFFC0u;
	tile_offset = 0x88u;
	scroll_map_block_no_base(tile_offset, object, source_pointer, &ignored_8, &ignored_9, &ignored_2, &ignored_3, &tile_offset_out, &ignored_7);
	source_pointer = data_02543e_ADDRESS;
	*p_tile_offset = 0xFFE0u;
	tile_offset = 0x28u;
	scroll_map_block_no_base(tile_offset, object, source_pointer, p_column_count, p_row_count, p_copy_flags, p_table_index, p_tile_offset, p_source_data);
	clear_enemy_slot_table(object);
}

/* Adds the object's scroll offsets to the tile offset and loads a map block without a base address for a
   scrolling background section. */
void scroll_map_block_no_base(uint8_t tile_offset, uint32_t object, uint32_t source_pointer, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_table_index, uint32_t *p_tile_offset_out, uint32_t *p_source_data_pointer)
{
	*p_tile_offset_out = (uint16_t)(*p_tile_offset_out + io_read16(object + 0x50u));
	tile_offset += io_read16(object + 0x54u);
	load_map_block_no_base(tile_offset, source_pointer, p_column_count, p_row_count, p_copy_flags, p_table_index, p_tile_offset_out, p_source_data_pointer);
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

/* Resets the stage object tables, plays a sound and a wave cue, and advances the stage sequence counter. */
void play_stage_start_cue(void)
{
	uint8_t sound_byte = 0;
	uint16_t sound_number = 0;

	unk_106157 = 0x10u;
	unk_106185 = 0u;
	unk_10615C = object_frames_06afc0_ADDRESS;
	sound_byte = 0x94u;
	queue_or_play_sound(sound_byte, 0u);
	sound_number = 0u;
	play_wave_sound(sound_number);
	unk_10400B++;
}

/* Appends a wave command value to the sound buffer when the wave buffer is empty, and increments a
   related counter. */
void append_wave_stop_command(void)
{
	uint16_t value = 0;

	if (unk_1060AC == 0u)
	{
		unk_104136++;
		value = 6u;
		advance_wave_buffer(value);
		unk_10400B++;
	}
}

/* Clears the frame transition flag and increments the frame counter when no transition is active. */
void clear_frame_transition_flag(void)
{
	if (unk_104136 == 0u)
	{
		unk_105800 = 0u;
		unk_10400B++;
	}
}

/* Advances the palette wave index, copying the next palette record, and queues new wave data when the
   record wraps around. */
void advance_palette_wave(void)
{
	uint32_t carry = 0;
	uint16_t wave_value = 0;
	uint32_t palette_record_index = 0;

	palette_record_index = unk_106157;
	copy_next_palette_record(&palette_record_index, &carry);
	if (carry == 0u)
	{
		wave_value = unk_106157;
		queue_or_wave_data(wave_value);
		unk_10400B++;
	}
}

/* Plays a wave sound effect when the wave is not busy and advances the wave step counter. */
void play_wave_sound_command(void)
{
	uint16_t sound_number = 0;

	if (unk_1060AC == 0u)
	{
		sound_number = 0x81u;
		play_wave_sound(sound_number);
		unk_10400B++;
	}
}

/* Decodes palette entries from the fade table when the wave is not busy and advances the wave step
   counter. */
void apply_wave_fade_palette(void)
{
	uint32_t entry_list = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	if (unk_1060AC == 0u)
	{
		entry_list = fade_06f27e_ADDRESS;
		decode_palette_entries(entry_list, &ignored, &ignored_2, &ignored_3, &ignored_4);
		unk_10400B++;
	}
}

/* Copies sprite RAM words into video RAM and, when all are flushed, builds the palette lookup table and
   starts the colour cycle countdown. */
void flush_wave_sprite_ram(void)
{
	uint32_t carry = 0;
	uint32_t entry_list = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	update_sprite_ram_words(&ignored, &ignored_2, &ignored_3, &carry);
	if (carry)
	{
		entry_list = colour_cycles_010f7a_ADDRESS;
		build_palette_lookup_table(entry_list);
		unk_10400A = 0xB0u;
		unk_10400B++;
	}
}

/* Processes the display list, and when the colour cycle countdown expires, removes the palette lookup
   entry, plays a sound, and advances the wave step. */
void finish_wave_colour_cycle(void)
{
	uint16_t sound_number = 0;
	uint32_t entry_list = 0;
	uint8_t t1 = 0;

	process_display_list(0u);
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 != 1u)
		return;
	entry_list = colour_cycles_010f7a_ADDRESS;
	remove_palette_lookup_entry(entry_list);
	unk_106157++;
	sound_number = 0u;
	play_wave_sound(sound_number);
	unk_10400B++;
}

/* Builds the palette lookup table from the colour cycle table when the wave is not busy, then starts the
   command list countdown. */
void start_wave_colour_cycle(void)
{
	uint32_t entry_list = 0;

	if (unk_1060AC == 0u)
	{
		entry_list = colour_cycles_011074_ADDRESS;
		build_palette_lookup_table(entry_list);
		unk_10400C = 1u;
		unk_10400D = 0x42u;
		unk_10400B++;
	}
}

/* Processes the display list, sets scroll speeds and enemy facing, then loads the next stage object
   batch and resets the wave countdown when it expires. */
void run_stage_wave_handler(void)
{
	uint32_t display_base = 0, enemy = 0, ignored = 0, ignored_3 = 0, object_ram_base = 0, object_table = 0;
	uint8_t t1 = 0;

	process_display_list(0u);
	set_all_scroll_speeds();
	enemy = 0x180000u;
	set_enemy_facing_state(enemy);
	enemy = SPRITE_RAM + 0x180u;
	set_enemy_facing_state(enemy);
	enemy = SPRITE_RAM + 0x300u;
	set_enemy_facing_state(enemy);
	enemy = SPRITES_180480;
	set_enemy_facing_state(enemy);
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		object_table = object_list_069dc0_ADDRESS;
		object_ram_base = SPRITE_RAM + 0x300u;
		r52 = SPRITE_RAM + 0x300u;
		r82 = 7u;
		load_stage_object_batch(object_table, object_ram_base, &ignored, &ignored_3);
		display_base = SPRITE_RAM + 0x300u;
		clear_text_rows(display_base);
		set_all_scroll_speeds();
		unk_10400B++;
		unk_10400A = 0x1Fu;
	}
}

/* Processes the display list, sets scroll speeds and enemy facing for sprite rows, then when the
   countdown expires loads a new object batch and clears the text rows. */
void tick_wave_scroll_sequence(void)
{
	uint32_t display_base = 0, enemy = 0, ignored = 0, ignored_3 = 0, object_table = 0;
	uint8_t t1 = 0;

	process_display_list(0u);
	set_all_scroll_speeds();
	enemy = 0x180000u;
	set_enemy_facing_state(enemy);
	enemy = SPRITE_RAM + 0x180u;
	set_enemy_facing_state(enemy);
	enemy = SPRITE_RAM + 0x300u;
	set_enemy_facing_state(enemy);
	enemy = SPRITES_180480;
	set_enemy_facing_state(enemy);
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		object_table = object_list_069d8c_ADDRESS;
		load_stage_object_batch_setup(object_table, &ignored, &ignored_3);
		display_base = 0x180000u;
		clear_text_rows(display_base);
		set_all_scroll_speeds();
		unk_10400B++;
		unk_10400A = 0x23u;
	}
}

/* Processes the display list, sets scroll speeds and enemy facing, then loads the next stage object
   batch and resets the wave countdown when it expires. */
void run_stage_wave_handler_alt(void)
{
	uint32_t display_base = 0, enemy = 0, ignored = 0, ignored_3 = 0, object_ram_base = 0, object_table = 0;
	uint8_t t1 = 0;

	process_display_list(0u);
	set_all_scroll_speeds();
	enemy = 0x180000u;
	set_enemy_facing_state(enemy);
	enemy = SPRITE_RAM + 0x180u;
	set_enemy_facing_state(enemy);
	enemy = SPRITE_RAM + 0x300u;
	set_enemy_facing_state(enemy);
	enemy = SPRITES_180480;
	set_enemy_facing_state(enemy);
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		object_table = object_list_069dda_ADDRESS;
		object_ram_base = SPRITES_180480;
		r52 = SPRITES_180480;
		r82 = 0xAu;
		load_stage_object_batch(object_table, object_ram_base, &ignored, &ignored_3);
		display_base = SPRITES_180480;
		clear_text_rows(display_base);
		set_all_scroll_speeds();
		unk_10400B++;
		unk_10400A = 0x3Cu;
	}
}

/* Processes the display list and updates sprites, then when the countdown expires and a sprite slot is
   clear, clears sprite RAM and loads a new object batch. */
void tick_wave_wait_clear(void)
{
	uint32_t enemy = 0, ignored = 0, ignored_3 = 0, object_table = 0;
	uint8_t t1 = 0;

	process_display_list(0u);
	set_all_scroll_speeds();
	enemy = 0x180000u;
	set_enemy_facing_state(enemy);
	enemy = SPRITE_RAM + 0x180u;
	set_enemy_facing_state(enemy);
	enemy = SPRITE_RAM + 0x300u;
	set_enemy_facing_state(enemy);
	enemy = SPRITES_180480;
	set_enemy_facing_state(enemy);
	if (io_read8(SPRITES_180480) == 0u)
	{
		t1 = unk_10400A;
		unk_10400A = t1 - 1u;
		if (t1 == 1u)
		{
			clear_all_sprite_ram();
			object_table = object_list_069df4_ADDRESS;
			load_stage_object_batch_setup(object_table, &ignored, &ignored_3);
			io_write8(SPRITES_18000F, 4u);
			io_write16(SPRITES_180072, 0x400u);
			unk_10400A = 0xFFu;
			unk_10400B++;
		}
	}
}

/* Sets scroll speeds for all four scroll layers by computing speed from a table lookup and writing the
   result into each layer's scroll object. */
void set_all_scroll_speeds(void)
{
	uint32_t scroll_object = 0;

	scroll_object = 0x180000u;
	set_scroll_speed(scroll_object);
	scroll_object = SPRITE_RAM + 0x180u;
	set_scroll_speed(scroll_object);
	scroll_object = SPRITE_RAM + 0x300u;
	set_scroll_speed(scroll_object);
	r49 = SPRITES_180480;
	scroll_object = SPRITES_180480;
	set_scroll_speed(scroll_object);
}

/* Computes a scroll speed from a table lookup and a stored offset, then writes the resulting speed
   values into the scroll object's fields. */
void set_scroll_speed(uint32_t scroll_object)
{
	uint8_t d1 = 0;
	uint16_t d5 = 0;
	uint32_t d1_2 = 0, d4 = 0;
	uint16_t t1 = 0;

	if (io_read8(scroll_object) == 0u)
		return;
	t1 = io_read16(scroll_object + 0x54u);
	d5 = (uint16_t)(t1 - 0x58u);
	if (t1 >= 0x58u)
		d5 = 0u;
	d5 = (uint16_t)(0u - d5);
	r79 = d5;
	if (d5 >= 0x59u)
	{
		d5 = 0x58u;
		r79 = 0x58u;
	}
	r50 = data_05caea_ADDRESS;
	d1 = TABLE8(data_05caea, (uint32_t)(int16_t)d5);
	io_write8(scroll_object + 0xFu, d1);
	io_write8(scroll_object + 0x8Fu, d1);
	io_write8(scroll_object + 0x10Fu, d1);
	d1_2 = ((uint32_t)(int16_t)io_read16(scroll_object + 0x70u) * (int16_t)d5) << 8;
	r67 = d1_2;
	d4 = io_read16(scroll_object + 0x72u);
	d4 = ((d4 << 16) | (d4 >> 16)) + d1_2;
	r76 = d4;
	io_write32(scroll_object + 0x50u, d4);
	io_write32(scroll_object + 0xD0u, d4);
	io_write32(scroll_object + 0x150u, d4);
}

/* Sets the enemy's facing direction based on its state and timer, and clears its animation fields when
   the timer is high enough. */
void set_enemy_facing_state(uint32_t enemy)
{
	uint16_t count = 0;
	uint32_t a2 = 0;
	uint16_t t1 = 0;

	if (io_read8(enemy) == 0u)
		return;
	if (io_read16(enemy + 0x54u) < 0x10u)
	{
		if (io_read16(enemy + 0x54u) < 0x58u)
			return;
		a2 = enemy;
		count = 0x5Fu;
		do
		{
			io_write16(a2 + 2u, 0u);
			io_write16(a2, 0u);
			t1 = count - 1u;
			count = t1;
			a2 += 4u;
		} while (t1 != 0xFFFFu);
		return;
	}
	if (io_read16(enemy + 0x7Cu) < 0x31u)
	{
		io_write16(enemy + 0x7Eu, 0u);
		io_write16(enemy + 0xFEu, 0u);
		io_write16(enemy + 0x17Eu, 0u);
		if (io_read16(enemy + 0x54u) < 0x58u)
			return;
		a2 = enemy;
		count = 0x5Fu;
		do
		{
			io_write16(a2 + 2u, 0u);
			io_write16(a2, 0u);
			t1 = count - 1u;
			count = t1;
			a2 += 4u;
		} while (t1 != 0xFFFFu);
		return;
	}
	if (io_read16(enemy + 0x54u) >= 0x20u)
	{
		io_write16(enemy + 0x7Eu, 0xFFFFu);
		io_write16(enemy + 0xFEu, 0xFFFFu);
		io_write16(enemy + 0x17Eu, 0xFFFFu);
		if (io_read16(enemy + 0x54u) < 0x58u)
			return;
		a2 = enemy;
		count = 0x5Fu;
		do
		{
			io_write16(a2 + 2u, 0u);
			io_write16(a2, 0u);
			t1 = count - 1u;
			count = t1;
			a2 += 4u;
		} while (t1 != 0xFFFFu);
		return;
	}
	io_write16(enemy + 0x7Eu, 0xFFFEu);
	io_write16(enemy + 0xFEu, 0xFFFEu);
	io_write16(enemy + 0x17Eu, 0xFFFEu);
	if (io_read16(enemy + 0x54u) < 0x58u)
		return;
	a2 = enemy;
	count = 0x5Fu;
	do
	{
		io_write16(a2 + 2u, 0u);
		io_write16(a2, 0u);
		t1 = count - 1u;
		count = t1;
		a2 += 4u;
	} while (t1 != 0xFFFFu);
}

/* Processes the display list and updates the wave sprite scroll position each frame; on the final tick
   removes palette lookup entries and increments the wave stage counter. */
void update_wave_sprite_scroll(void)
{
	uint32_t a1 = 0, entry_list = 0;
	uint8_t t1 = 0;

	process_display_list(0u);
	a1 = SPRITE_RAM;
	if (io_read8(SPRITES_18000F) < 0x20u)
	{
		io_write16(a1 + 0x72u, io_read16(a1 + 0x72u) + 0x40u);
		io_write8(a1 + 0xFu, io_read8(a1 + 0x72u));
		return;
	}
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 != 1u)
		return;
	entry_list = colour_cycles_011086_ADDRESS;
	remove_palette_lookup_entry(entry_list);
	unk_104009++;
}
