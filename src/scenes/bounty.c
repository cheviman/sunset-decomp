/**
 *    Name:        scenes/bounty.c
 *    Description: the WANTED posters and the bounty's tally between stages
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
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

	if (unk_104136 == 0u)
	{
		value = 0x600u;
		advance_wave_buffer(value);
		draw_third_score_digit_row(&ignored, &ignored_2, &ignored_3, &ignored_4);
		unk_104005 = 5u;
		unk_104007 = 0u;
	}
}

/* Advances each of the four wave channels whose enable bit is set in the wave channel mask. */
void tick_wave_channels(void)
{
	uint32_t channel = 0;

	if (unk_10418C == 0u)
		return;
	if ((unk_104170 & 1u) != 0u)
	{
		channel = unk_104200_ADDRESS;
		advance_wave_channel(channel);
	}
	if ((unk_104170 & 2u) != 0u)
	{
		channel = unk_104240_ADDRESS;
		advance_wave_channel(channel);
	}
	if ((unk_104170 & 4u) != 0u)
	{
		channel = unk_104280_ADDRESS;
		advance_wave_channel(channel);
	}
	if ((unk_104170 & 8u) != 0u)
	{
		channel = unk_1042C0_ADDRESS;
		advance_wave_channel(channel);
	}
}

/* Advances the wave channel's step counter and sample pointer, plays the channel's step sound when the
   counter wraps, and reloads the sample pointer from the current wave table. */
void advance_wave_channel(uint32_t channel)
{
	uint32_t carry = 0;
	uint8_t d7 = 0, sound_byte = 0;

	if (mem_read8(channel + 0xAu) >= 2u || mem_read32(channel + 6u) < mem_read32(channel + 2u))
		return;
	d7 = mem_read8(channel);
	carry = (uint8_t)(d7 + 1u) < d7;
	d7++;
	if (carry == 0u)
	{
		mem_write8(channel, d7);
		sound_byte = 0x6Eu;
		queue_or_play_sound(sound_byte, 0u);
	}
	d7 = mem_read8(channel + 0xAu);
	carry = (uint8_t)(d7 + 1u) < d7;
	d7++;
	if (carry == 0u)
		mem_write8(channel + 0xAu, d7);
	mem_write32(channel + 2u, (((uint32_t)unk_104396 << 24u) | ((uint32_t)unk_104397 << 16u) | ((uint32_t)unk_104398 << 8u) | unk_104399));
}

/* Unused: Adds a four-digit BCD value to a five-digit BCD number stored in memory at the given address,
   propagating the carry into a fifth digit. */
void unreached_005818(uint32_t bcd_number)
{
	uint32_t carry = 0, extend = 0;
	uint32_t a5 = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0;

	extend = 0u;
	t1 = unk_104399;
	a5 = bcd_number + 5u;
	t2 = mem_read8(a5);
	t3 = m68k_abcd(t2, t1, extend);
	carry = m68k_abcd_cy(t2, t1, extend);
	extend = carry;
	mem_write8(a5, t3);
	t4 = unk_104398;
	a5--;
	t5 = mem_read8(a5);
	t6 = m68k_abcd(t5, t4, extend);
	carry = m68k_abcd_cy(t5, t4, extend);
	extend = carry;
	mem_write8(a5, t6);
	t7 = unk_104397;
	a5--;
	t8 = mem_read8(a5);
	t9 = m68k_abcd(t8, t7, extend);
	carry = m68k_abcd_cy(t8, t7, extend);
	extend = carry;
	mem_write8(a5, t9);
	t10 = unk_104396;
	a5--;
	t11 = mem_read8(a5);
	carry = m68k_abcd_cy(t11, t10, extend);
	mem_write8(a5, m68k_abcd(t11, t10, extend));
	if (carry)
		mem_write32(a5, 0xFFFFFFFFu);
}

/* Processes the display list and player joins, then dispatches the bounty screen state to the sound
   effect sequence, title display, or wave sequence. */
void update_bounty_screen_state(uint32_t player_flags, uint32_t display_state, uint32_t high_score_table, uint32_t score_slot_count, uint32_t extra)
{
	score_slot_count = process_display_list(score_slot_count);
	propagate_pending_flag();
	process_player_joins(&player_flags, &display_state, &score_slot_count, &extra);
	switch ((uint32_t)(int8_t)unk_104007)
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
	if (unk_10418C != 0u)
	{
		unk_104007++;
		unk_104009 = 0u;
		unk_10400B = 0u;
		unk_10400D = 0u;
		return;
	}
	unk_104005 = 8u;
	unk_104007 = 0u;
	unk_104009 = 0u;
	unk_10400B = 0u;
	unk_10400D = 0u;
}

/* Sets the wave sequence to the next stage entry or to the end, plays the start sound, and resets the
   wave display state. */
void start_wave_sequence(void)
{
	uint8_t sound_byte = 0;

	unk_1040AD |= 0x10u;
	io_write8(IO_1C0201, unk_1040AD);
	io_write8(PRIORITY_5C070D, 0x32u);
	sound_byte = 0u;
	queue_or_play_sound(sound_byte, 0u);
	if (unk_10418C != 0u)
	{
		unk_104300++;
		if (unk_104300 == 8u)
		{
			unk_104005 = 8u;
			unk_104007 = 0u;
			unk_104009 = 0u;
			unk_10400B = 0u;
			unk_10400D = 0u;
			return;
		}
		unk_104172 = unk_104170;
		unk_104307 = 0u;
		unk_104005 = 2u;
		unk_104007 = 0u;
		unk_104009 = 0u;
		unk_10400B = 0u;
		unk_10400D = 0u;
		return;
	}
	unk_104005 = 8u;
	unk_104007 = 0u;
	unk_104009 = 0u;
	unk_10400B = 0u;
	unk_10400D = 0u;
}

/* Processes the display list, checks player joins, and advances the wave display. */
void begin_wave_display(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	process_display_list(0u);
	draw_third_score_digit_row(&ignored, &ignored_2, &ignored_3, &ignored_4);
	process_player_joins(&ignored_5, &ignored_6, &ignored, &ignored_2);
	switch ((uint32_t)(int8_t)unk_104007)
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

	unk_105801 = 0u;
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x25u);
	unk_104307 = 1u;
	sound_byte = 0u;
	queue_or_play_sound(sound_byte, 0u);
	if (unk_10418C != 0u)
	{
		unk_1041A2 = 1u;
		unk_104005++;
		unk_104007 = 0u;
		return;
	}
	unk_104174 = 0u;
	unk_104005 = 8u;
	unk_104007 = 0u;
	unk_104009 = 0u;
	unk_10400B = 0u;
	unk_10400D = 0u;
}

/* Dispatches to one of ten wave main-phase handlers based on the current phase counter, covering display
   steps, countdowns, frame state, and stopping the bonus stage. */
void dispatch_wave_main_phase(void)
{
	switch ((uint32_t)(int8_t)unk_104007)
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
	unk_104007++;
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
	if (unk_10418C == 0u)
	{
		unk_104174 = 0u;
		unk_104005 = 8u;
		unk_104007 = 0u;
		unk_104009 = 0u;
		unk_10400B = 0u;
		unk_10400D = 0u;
		return;
	}
	unk_104006 = 0x14u;
	unk_104008 = 0u;
	unk_10400A = 0u;
	unk_10400C = 0x50u;
	unk_1040A0 |= 0x70u;
	io_write8(IO_1C0301, unk_1040A0);
	clear_text_area();
	unk_104007++;
	unk_104009 = 0u;
}

/* Dispatches to one of two wave secondary-phase handlers based on the subphase counter: finishing the
   wave display or initializing the wave sequence. */
void dispatch_wave_secondary_phase(void)
{
	switch ((uint32_t)(int8_t)unk_104009)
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
	uint8_t d7 = 0, sound_byte = 0;
	uint16_t value = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;
	uint8_t t1 = 0, t2 = 0;

	process_display_text_entries();
	process_player_joins(&ignored, &ignored_2, &ignored_3, &ignored_4);
	draw_third_score_digit_row(&ignored_3, &ignored_4, &ignored_5, &ignored_6);
	if (unk_105801 == 0u)
	{
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x25u);
	}
	else
	{
		unk_105801--;
		t1 = d7;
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
	if ((unk_104176 & 0x3Fu) == 0u)
		unk_105801 = 2u;
	if (unk_10400C != 0u)
	{
		t2 = unk_10400C;
		unk_10400C = t2 - 1u;
		if (t2 == 1u)
		{
			sound_byte = 0x85u;
			queue_or_play_sound(sound_byte, 0u);
		}
	}
	if (unk_104170 != 0u)
	{
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x25u);
		unk_1040A0 &= 0x8Fu;
		io_write8(IO_1C0301, unk_1040A0);
		unk_1041A2 = 0u;
		unk_104006 = 0u;
		unk_104008 = 0u;
		unk_10400A = 0u;
		unk_10400C = 0u;
		unk_105801 = 0u;
		unk_104136++;
		value = 1u;
		advance_wave_buffer(value);
		sound_byte = 0u;
		queue_or_play_sound(sound_byte, ignored_7);
		unk_104005 = 7u;
		unk_104007 = 2u;
		unk_104009 = 1u;
		return;
	}
	if (unk_104175 != 0u)
		return;
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x25u);
	unk_1040A0 &= 0x8Fu;
	io_write8(IO_1C0301, unk_1040A0);
	unk_104007++;
	unk_104009 = 0u;
	unk_1041A2 = 0u;
	unk_104006 = 0u;
	unk_104008 = 0u;
	unk_10400A = 0u;
	unk_10400C = 0u;
	unk_105801 = 0u;
	sound_byte = 0u;
	queue_or_play_sound(sound_byte, ignored_7);
	fill_sprite_ram_zeros();
	clear_main_video_ram();
	clear_sprite_ram_pattern();
	value = 0x200u;
	advance_wave_buffer(value);
	unk_104136++;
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
	uint8_t t1 = 0;

	process_display_text_entries();
	if (unk_104136 != 0u)
		return;
	value = 0x200u;
	advance_wave_buffer(value);
	unk_104174 = 0u;
	value = 0x601u;
	advance_wave_buffer(value);
	draw_third_score_digit_row(&ignored, &ignored_2, &ignored_3, &ignored_4);
	unk_104303 &= ~3u;
	unk_104308 = 0u;
	unk_104317 = 0u;
	t1 = unk_104305;
	sound_byte = t1;
	if (t1 != 0u)
		queue_or_play_sound(sound_byte, 0u);
	unk_104005 = 4u;
	unk_104007 = 0u;
	unk_104009 = 0u;
}

/* Processes display text entries and, when the wave is idle, resets the wave state and plays a sound
   command. */
void update_wave_idle(void)
{
	uint8_t sound_byte = 0;
	uint16_t value = 0;

	process_display_text_entries();
	if (unk_104136 == 0u)
	{
		unk_1040A0 &= 0x8Fu;
		io_write8(IO_1C0301, unk_1040A0);
		unk_104006 = 0xF0u;
		value = 0xF41u;
		advance_wave_buffer(value);
		unk_104174 = 0u;
		unk_104007++;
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
	uint8_t t1 = 0;

	process_display_text_entries();
	update_player23_input_flags(&input_flags, &player3_flags);
	if ((uint8_t)((r67 & 0xFFu) | input_flags | player3_flags | (r76 & 0xFFu)) == 0u)
	{
		t1 = unk_104006;
		unk_104006 = t1 - 1u;
		if (t1 == 1u)
		{
			unk_104007++;
			sound_byte = 0u;
			queue_or_play_sound(sound_byte, 0u);
		}
		return;
	}
	unk_104007++;
	sound_byte = 0u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Increments the global frame counter by one. */
void increment_frame_counter_two(void)
{
	unk_104007++;
}

/* Increments the global frame counter by one. */
void increment_frame_counter_three(void)
{
	unk_104007++;
}

/* Increments the global frame counter and clears the eight following state bytes to zero. */
void reset_frame_counter_and_clear_state(void)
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

/* Updates scroll layer values then dispatches to the wave state handler or a secondary routine based on
   the current frame state. */
void dispatch_wave_frame_state(void)
{
	update_scroll_layer_values(0u);
	skip_score_screen_step();
	switch ((uint32_t)(int8_t)unk_104009)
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
	switch ((uint32_t)(int8_t)unk_10400B)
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
	switch ((uint32_t)(int8_t)unk_10400D)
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

	unk_104136++;
	value = 7u;
	advance_wave_buffer(value);
	clear_all_display_ram();
	unk_10432C++;
	unk_10400D++;
}

/* When the first block is not yet done, sets the scroll mode, resets the scroll state, copies two
   palette records, builds the palette lookup table, and pushes a wave-buffer marker. */
void setup_fourth_display_block(void)
{
	uint8_t d7 = 0;
	uint16_t value = 0;
	uint32_t entry_list = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, record = 0;

	if (unk_104136 == 0u)
	{
		io_write8(PRIORITY_5C070B, 0x26u);
		d7 = (unk_1040A0 & 0xFu) | 0x70u;
		unk_1040A0 = d7;
		io_write8(IO_1C0301, d7);
		init_scroll_state(&ignored, &ignored_2);
		unk_10400D++;
		record = palette_record_00d1bc_ADDRESS;
		copy_palette_from_record(record, &ignored_3, &ignored_4, &ignored_5);
		record = palette_record_06cff2_ADDRESS;
		copy_palette_from_record(record, &ignored_3, &ignored_4, &ignored_5);
		entry_list = colour_cycles_010da4_ADDRESS;
		build_palette_lookup_table(entry_list);
		unk_10400C = 0x50u;
		value = 0xF5Fu;
		advance_wave_buffer(value);
	}
}

/* Decrements a wave countdown timer and, when it expires, loads a new sequence of wave buffer values and
   sets a wave-active flag. */
void check_wave_countdown(void)
{
	uint16_t value = 0;
	uint8_t t1 = 0;

	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 != 1u)
		return;
	unk_10400D++;
	value = 0xFDFu;
	advance_wave_buffer(value);
	value = 0x601u;
	advance_wave_buffer(value);
	value = 0x1A00u;
	advance_wave_buffer(value);
	unk_1060AC = 1u;
}

/* Starts the wave display by setting up sprite configurations, running sprite handlers, and playing a
   sound when the wave display is not already active. */
void start_wave_display_sequence(uint32_t flags, uint32_t extra_one, uint32_t extra_two, uint32_t sound_number)
{
	uint8_t sound_byte = 0;
	uint32_t a5 = 0, ignored = 0;

	draw_third_score_digit_row(&extra_two, &sound_number, &ignored, &a5);
	if (unk_1060AC == 0u)
	{
		unk_10400D++;
		unk_10400C = 0x20u;
		setup_four_sprites_high_priority();
		setup_two_sprites_link_one();
		setup_four_player_sprites();
		init_sprite_slots();
		run_sprite_ram_handlers(flags, extra_one, extra_two, sound_number, a5);
		sound_byte = 0x8Cu;
		queue_or_play_sound(sound_byte, 0u);
	}
}

/* Decrements the wave display countdown timer, resets a secondary counter when the timer expires, and
   runs sprite RAM handlers. */
void tick_wave_display_timer(uint32_t flags, uint32_t extra_one, uint32_t extra_two, uint32_t sound_number)
{
	uint32_t a5 = 0, ignored = 0;
	uint8_t t1 = 0;

	draw_third_score_digit_row(&extra_two, &sound_number, &ignored, &a5);
	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 == 1u)
	{
		unk_10400B++;
		unk_10400D = 0u;
	}
	run_sprite_ram_handlers(flags, extra_one, extra_two, sound_number, a5);
}

/* Dispatches to the appropriate wave display step handler based on the current step counter, advancing
   through sprite sequence setup, countdowns, explosions, buffer writes, and timers. */
void advance_wave_display_step(uint32_t flags, uint32_t extra_one, uint32_t extra_two, uint32_t sound_number)
{
	uint32_t a5 = 0, ignored = 0;

	draw_third_score_digit_row(&extra_two, &sound_number, &ignored, &a5);
	switch ((uint32_t)(int8_t)unk_10400D)
	{
	case 0:
		start_wave_sprite_sequence(flags, extra_one, extra_two, sound_number, a5);
		return;
	case 1:
		tick_wave_sprite_countdown(flags, extra_one, extra_two, sound_number, a5);
		return;
	case 2:
		tick_wave_explosion_delay(flags, extra_one, extra_two, sound_number, a5);
		return;
	case 3:
		tick_wave_buffer_advance(flags, extra_one, extra_two, sound_number, a5);
		return;
	case 4:
		tick_sprite_wave_timer(flags, extra_one, extra_two, sound_number, a5);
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
	unk_10400D++;
	unk_10400C = 0x80u;
	run_sprite_ram_handlers(flags, extra_one, extra_two, sound_number, next_object);
}

/* Decrements the wave countdown and, when it expires, configures sprite RAM pairs and runs the sprite
   RAM handlers. */
void tick_wave_sprite_countdown(uint32_t flags, uint32_t extra_one, uint32_t extra_two, uint32_t sound_number, uint32_t next_object)
{
	uint8_t t1 = 0;

	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 != 1u)
		return;
	io_write8(SPRITES_180031, 1u);
	io_write8(SPRITES_180027, 0u);
	io_write8(SPRITES_180131, 1u);
	io_write8(SPRITES_180127, 1u);
	io_write8(SPRITES_180231, 1u);
	io_write8(SPRITES_180227, 2u);
	io_write8(SPRITES_180331, 1u);
	io_write8(SPRITES_180327, 0u);
	io_write8(SPRITES_180431, 1u);
	io_write8(SPRITES_180427, 1u);
	io_write8(SPRITES_180531, 1u);
	io_write8(SPRITES_180527, 2u);
	io_write8(SPRITES_180631, 1u);
	io_write8(SPRITES_180627, 0u);
	io_write8(SPRITES_180731, 1u);
	io_write8(SPRITES_180727, 2u);
	unk_10400D++;
	unk_10400C = 1u;
	run_sprite_ram_handlers(flags, extra_one, extra_two, sound_number, next_object);
}

/* Decrements the wave countdown and, when it expires, sets up an explosion sprite pair and runs the
   sprite RAM handlers. */
void tick_wave_explosion_delay(uint32_t flags, uint32_t extra_one, uint32_t extra_two, uint32_t sound_number, uint32_t next_object)
{
	uint8_t t1 = 0;

	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 == 1u)
	{
		setup_explosion_sprite_pair();
		unk_10400D++;
		unk_10400C = 0xF8u;
	}
	run_sprite_ram_handlers(flags, extra_one, extra_two, sound_number, next_object);
}

/* Decrements the wave countdown and, when it expires, writes a wave buffer value, increments a sprite
   field, and runs the sprite RAM handlers. */
void tick_wave_buffer_advance(uint32_t flags, uint32_t extra_one, uint32_t extra_two, uint32_t sound_number, uint32_t next_object)
{
	uint16_t value = 0;
	uint8_t t1 = 0;

	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 == 1u)
	{
		value = 0xFE0u;
		advance_wave_buffer(value);
		increment_sprite_field();
		unk_10400D++;
	}
	run_sprite_ram_handlers(flags, extra_one, extra_two, sound_number, next_object);
}

/* Counts down a frame timer and, when it expires, loads the next sprite pointer or decrements the scroll
   counter, then runs the sprite handlers. */
void tick_sprite_wave_timer(uint32_t palette_value, uint32_t sprite_flags, uint32_t extra_one, uint32_t extra_two, uint32_t next_object)
{
	uint8_t t1 = 0;

	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 > 1u)
	{
		run_sprite_ram_handlers(palette_value, sprite_flags, extra_one, extra_two, next_object);
		return;
	}
	if (unk_1040A0 <= 0xFu)
	{
		load_sprite_pointer_from_table();
		unk_10400B++;
		unk_10400D = 0u;
	}
	else
	{
		unk_1040A0 -= 0x10u;
		io_write8(IO_1C0301, unk_1040A0);
		unk_10400C = 8u;
	}
	run_sprite_ram_handlers(palette_value, sprite_flags, extra_one, extra_two, next_object);
}

/* Dispatches to one of three wave frame substate handlers based on the substate counter, each running
   sprite handlers with different timer and scroll logic. */
void advance_wave_frame_substate(uint32_t flags, uint32_t extra_one, uint32_t extra_two, uint32_t sound_number)
{
	uint16_t d7 = 0;
	uint32_t a5 = 0, ignored = 0;

	draw_third_score_digit_row(&extra_two, &sound_number, &ignored, &a5);
	d7 = (uint16_t)((uint32_t)(int8_t)unk_10400D << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		run_normal_game_frame(flags, extra_one, extra_two, sound_number, d7, a5);
		return;
	case 4:
		run_game_frame_with_timer(flags, extra_one, extra_two, sound_number, d7, a5);
		return;
	case 8:
		run_frame_and_countdown(flags, extra_one, extra_two, sound_number, a5);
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
	uint8_t t1 = 0;

	palette_value = update_scroll_layer_values(palette_value);
	load_sprite_block_data();
	schedule_next_wave_event(event_data);
	run_sprite_ram_handlers(palette_value, sprite_flags, extra_one, extra_two, next_object);
	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 == 1u)
	{
		unk_10400D++;
		unk_10400C = 0x40u;
		sound_byte = 0xFEu;
		queue_or_play_sound(sound_byte, 0u);
	}
}

/* Runs the sprite handlers then decrements a frame timer, advancing a counter and resetting the timer
   when it expires. */
void run_frame_and_countdown(uint32_t palette_value, uint32_t sprite_flags, uint32_t extra_one, uint32_t extra_two, uint32_t next_object)
{
	uint8_t t1 = 0;

	run_sprite_ram_handlers(palette_value, sprite_flags, extra_one, extra_two, next_object);
	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 == 1u)
	{
		unk_10400B++;
		unk_10400D = 0u;
	}
}

/* Unused: Delays briefly, sets a flag, then dispatches one of the wave score display or step commands
   based on a control value. */
void unreached_00b8d0(void)
{
	uint16_t count = 0;
	uint16_t t1 = 0;

	count = 0xFFu;
	do
	{
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	if (unk_105D3C == 0u)
		unk_105D3C = 1u;
	switch ((uint32_t)(int16_t)((uint32_t)unk_105D22 << 2))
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
	uint32_t a6 = 0, d3 = 0;

	if (unk_105D26 == 0u)
	{
		extend = read_scroll_layer_byte();
		unk_105D26++;
	}
	a6 = colour_editor_keys_00b94a_ADDRESS;
	update_scroll_state(&d3, &a6, &extend);
	switch (a6)
	{
	case render_wave_score_screen_ADDRESS:
		render_wave_score_screen();
		return;
	case advance_scroll_position_forward_ADDRESS:
		advance_scroll_position_forward((uint8_t)d3);
		return;
	case advance_scroll_position_backward_ADDRESS:
		advance_scroll_position_backward((uint8_t)d3);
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
	uint32_t extend = 0;

	extend = read_scroll_layer_data();
	extend = update_scroll_layer(extend);
	draw_wave_score_display(extend);
}

/* Advances the scroll position by the given amount and refreshes the display. */
void advance_scroll_position_forward(uint8_t amount)
{
	uint32_t extend = 0;

	extend = write_scroll_layer_byte();
	unk_105D28 = (unk_105D28 + amount) & 0x7Fu;
	extend = read_scroll_layer_data();
	extend = read_scroll_layer_byte();
	draw_wave_score_display(extend);
}

/* Moves the scroll position backward by the given amount and refreshes the display. */
void advance_scroll_position_backward(uint8_t amount)
{
	uint32_t extend = 0;

	extend = write_scroll_layer_byte();
	unk_105D28 = (unk_105D28 - amount) & 0x7Fu;
	extend = read_scroll_layer_data();
	extend = read_scroll_layer_byte();
	draw_wave_score_display(extend);
}

/* Increments a scroll counter by one with wraparound and refreshes the display. */
void increment_scroll_with_refresh(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	extend = write_scroll_layer_byte();
	t1 = unk_105D22;
	carry = (uint16_t)(t1 + 1u) < t1;
	extend = carry;
	unk_105D22 = t1 + 1u;
	unk_105D26 = 0u;
	draw_wave_score_display(extend);
}

/* Resets the scroll counter to ten and refreshes the display. */
void reset_scroll_counter_to_ten(void)
{
	uint32_t extend = 0;

	extend = write_scroll_layer_byte();
	unk_105D22 = 0xAu;
	unk_105D26 = 0u;
	draw_wave_score_display(extend);
}

/* Dispatches the wave score adjust command: refresh display, adjust offset, set position, increment
   counter, or decrement counter. */
void dispatch_wave_score_adjust_command(void)
{
	uint32_t extend = 0;
	uint32_t a6 = 0, d3 = 0;

	a6 = colour_editor_keys_00b9e4_ADDRESS;
	update_scroll_state(&d3, &a6, &extend);
	switch (a6)
	{
	case refresh_scroll_display_ADDRESS:
		refresh_scroll_display();
		return;
	case adjust_scroll_offset_ADDRESS:
		adjust_scroll_offset((uint8_t)d3);
		return;
	case set_scroll_position_ADDRESS:
		set_scroll_position((uint8_t)d3);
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
	uint32_t extend = 0;

	extend = read_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Adjusts a scroll offset variable by the given amount and writes the updated scroll layer data. */
void adjust_scroll_offset(uint8_t amount)
{
	uint32_t extend = 0;

	unk_105D2A = (unk_105D2A + amount) & 0x7Fu;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Subtracts an amount from the scroll position, writes the scroll layer data, then draws the wave score
   display. */
void set_scroll_position(uint8_t amount)
{
	uint32_t extend = 0;

	unk_105D2A = (unk_105D2A - amount) & 0x7Fu;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Increments the scroll counter by one, passing the carry as the extend flag to the wave score display. */
void increment_scroll_adjust(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = (uint16_t)(t1 + 1u) < t1;
	extend = carry;
	unk_105D22 = t1 + 1u;
	draw_wave_score_display(extend);
}

/* Decrements the scroll counter by one, passing the borrow as the extend flag to the wave score display. */
void decrement_wave_scroll_counter(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = t1 == 0u;
	extend = carry;
	unk_105D22 = t1 - 1u;
	draw_wave_score_display(extend);
}

/* Dispatches the wave score add or subtract command: refresh display, add offset, subtract offset,
   increment counter with wrap, or decrement counter. */
void dispatch_wave_score_addsubtract_command(void)
{
	uint32_t extend = 0;
	uint32_t a6 = 0, d3 = 0;

	a6 = colour_editor_keys_00ba54_ADDRESS;
	update_scroll_state(&d3, &a6, &extend);
	switch (a6)
	{
	case refresh_scroll_display_ADDRESS:
		refresh_scroll_display();
		return;
	case apply_wave_score_byte_offset_ADDRESS:
		apply_wave_score_byte_offset((uint8_t)d3);
		return;
	case subtract_byte_scroll_offset_ADDRESS:
		subtract_byte_scroll_offset((uint8_t)d3);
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
	uint32_t extend = 0;

	unk_105D2C = (unk_105D2C + amount) & 0xFFu;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Subtracts an amount from the scroll offset, writes the scroll layer data, then draws the wave score
   display. */
void subtract_byte_scroll_offset(uint8_t amount)
{
	uint32_t extend = 0;

	unk_105D2C = (unk_105D2C - amount) & 0xFFu;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Increments the scroll counter by one with a 16-bit wrap, passing the carry as the extend flag to the
   wave score display. */
void increment_scroll_counter_wrap(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = (uint16_t)(t1 + 1u) < t1;
	extend = carry;
	unk_105D22 = t1 + 1u;
	draw_wave_score_display(extend);
}

/* Decrements the scroll counter and redraws the wave score display. */
void decrement_wave_score_counter(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = t1 == 0u;
	extend = carry;
	unk_105D22 = t1 - 1u;
	draw_wave_score_display(extend);
}

/* Dispatches the wave score word command: refresh layer, add or subtract a word-sized offset (from a
   variable or a fixed amount), increment counter, or decrement counter with wrap. */
void dispatch_wave_score_word_command(void)
{
	uint32_t extend = 0;
	uint16_t offset = 0;
	uint32_t a6 = 0, scroll_state = 0;

	a6 = colour_editor_keys_00bace_ADDRESS;
	update_scroll_state(&scroll_state, &a6, &extend);
	if ((uint16_t)scroll_state == 1u)
		offset = unk_105D3C;
	else
		offset = 0x100u;
	switch (a6)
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
	uint32_t extend = 0;

	extend = read_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Adds an offset to the scroll position with the current mask, then writes the scroll layer and redraws
   the wave score display. */
void apply_wave_score_word_offset(uint16_t offset)
{
	uint32_t extend = 0;

	unk_105D2E = (unk_105D2E & (0u - unk_105D3C)) + offset;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Subtracts an offset from the scroll position with the current mask, then writes the scroll layer and
   redraws the wave score display. */
void subtract_masked_scroll_offset(uint16_t offset)
{
	uint32_t extend = 0;

	unk_105D2E = (unk_105D2E & (0u - unk_105D3C)) - offset;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Increments the scroll counter and redraws the wave score display. */
void increment_scroll_word(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = (uint16_t)(t1 + 1u) < t1;
	extend = carry;
	unk_105D22 = t1 + 1u;
	draw_wave_score_display(extend);
}

/* Decrements the scroll counter and redraws the wave score display. */
void decrement_scroll_counter_wrap(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = t1 == 0u;
	extend = carry;
	unk_105D22 = t1 - 1u;
	draw_wave_score_display(extend);
}

/* Dispatches the wave score byte command: refresh display, adjust byte up or down, increment wave
   counter, or decrement wave counter. */
void dispatch_wave_score_byte_command(void)
{
	uint32_t extend = 0;
	uint32_t a6 = 0, d3 = 0;

	a6 = colour_editor_keys_00bb4a_ADDRESS;
	update_scroll_state(&d3, &a6, &extend);
	switch (a6)
	{
	case refresh_scroll_display_ADDRESS:
		refresh_scroll_display();
		return;
	case adjust_scroll_byte_up_ADDRESS:
		adjust_scroll_byte_up((uint8_t)d3);
		return;
	case adjust_scroll_byte_down_ADDRESS:
		adjust_scroll_byte_down((uint8_t)d3);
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
	uint32_t extend = 0;

	unk_105D30 = (unk_105D30 + amount) & 0xFFu;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Subtracts the amount from a byte scroll value, flushes the scroll layer to video memory, then redraws
   the wave score display. */
void adjust_scroll_byte_down(uint8_t amount)
{
	uint32_t extend = 0;

	unk_105D30 = (unk_105D30 - amount) & 0xFFu;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Increments a 16-bit wave counter with carry and redraws the wave score display. */
void increment_wave_counter(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = (uint16_t)(t1 + 1u) < t1;
	extend = carry;
	unk_105D22 = t1 + 1u;
	draw_wave_score_display(extend);
}

/* Decrements a 16-bit wave counter with borrow and redraws the wave score display. */
void decrement_wave_counter(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = t1 == 0u;
	extend = carry;
	unk_105D22 = t1 - 1u;
	draw_wave_score_display(extend);
}

/* Dispatches the wave score slot command: refresh display, adjust word up or down, increase score slot,
   or decrease score slot. */
void dispatch_wave_score_slot_command(void)
{
	uint32_t extend = 0;
	uint32_t a6 = 0, d3 = 0;

	a6 = colour_editor_keys_00bbb2_ADDRESS;
	update_scroll_state(&d3, &a6, &extend);
	switch (a6)
	{
	case refresh_scroll_display_ADDRESS:
		refresh_scroll_display();
		return;
	case adjust_scroll_word_up_ADDRESS:
		adjust_scroll_word_up((uint16_t)d3);
		return;
	case adjust_scroll_word_down_ADDRESS:
		adjust_scroll_word_down((uint16_t)d3);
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
	uint32_t extend = 0;

	unk_105D32 = (unk_105D32 + amount) & 0x3FFu;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Subtracts the amount from a 10-bit scroll word value, flushes the scroll layer to video memory, then
   redraws the wave score display. */
void adjust_scroll_word_down(uint16_t amount)
{
	uint32_t extend = 0;

	unk_105D32 = (unk_105D32 - amount) & 0x3FFu;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Increments the wave score slot counter with wraparound and draws the score digits for the new slot. */
void increase_wave_score_slot(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = (uint16_t)(t1 + 1u) < t1;
	extend = carry;
	unk_105D22 = t1 + 1u;
	draw_wave_score_display(extend);
}

/* Decrements the wave score slot counter with wraparound and draws the score digits for the new slot. */
void decrease_wave_score_slot(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = t1 == 0u;
	extend = carry;
	unk_105D22 = t1 - 1u;
	draw_wave_score_display(extend);
}

/* Dispatches a scroll and wave score step command from the control table, advancing, retreating, or
   adjusting the wave score slot without redrawing. */
void dispatch_scroll_wave_score_step(void)
{
	uint32_t extend = 0;
	uint32_t a6 = 0, d3 = 0;

	a6 = colour_editor_keys_00bc1a_ADDRESS;
	update_scroll_state(&d3, &a6, &extend);
	switch (a6)
	{
	case refresh_scroll_display_ADDRESS:
		refresh_scroll_display();
		return;
	case advance_scroll_and_wave_score_ADDRESS:
		advance_scroll_and_wave_score((uint16_t)d3);
		return;
	case retreat_scroll_and_wave_score_ADDRESS:
		retreat_scroll_and_wave_score((uint16_t)d3);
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
	uint32_t extend = 0;

	unk_105D34 = (unk_105D34 + amount) & 0x3FFu;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Moves the scroll position back by the given amount, writes the scroll layer data, and draws the wave
   score display. */
void retreat_scroll_and_wave_score(uint16_t amount)
{
	uint32_t extend = 0;

	unk_105D34 = (unk_105D34 - amount) & 0x3FFu;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Increments the wave score slot counter with wraparound and draws the score digits, same as the other
   slot-increase routine. */
void increase_wave_score_slot_no_draw(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = (uint16_t)(t1 + 1u) < t1;
	extend = carry;
	unk_105D22 = t1 + 1u;
	draw_wave_score_display(extend);
}

/* Decrements the wave score slot counter with wraparound and draws the wave score display. */
void decrease_wave_score_slot_and_draw(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = t1 == 0u;
	extend = carry;
	unk_105D22 = t1 - 1u;
	draw_wave_score_display(extend);
}

/* Dispatches a wave score display command from the control table, scrolling the wave score up or down
   and incrementing or decrementing the wave score counter. */
void dispatch_wave_score_display_step(void)
{
	uint32_t extend = 0;
	uint32_t a6 = 0, d3 = 0;

	a6 = colour_editor_keys_00bc82_ADDRESS;
	update_scroll_state(&d3, &a6, &extend);
	switch (a6)
	{
	case refresh_scroll_display_ADDRESS:
		refresh_scroll_display();
		return;
	case scroll_wave_score_up_ADDRESS:
		scroll_wave_score_up((uint16_t)d3);
		return;
	case scroll_wave_score_down_ADDRESS:
		scroll_wave_score_down((uint16_t)d3);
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
	uint32_t extend = 0;

	unk_105D36 = (unk_105D36 + amount) & 0x1FFu;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Scrolls the wave score display backward by the given amount and redraws the digits. */
void scroll_wave_score_down(uint16_t amount)
{
	uint32_t extend = 0;

	unk_105D36 = (unk_105D36 - amount) & 0x1FFu;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Increments the wave score counter and redraws the score digits. */
void increment_wave_score(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = (uint16_t)(t1 + 1u) < t1;
	extend = carry;
	unk_105D22 = t1 + 1u;
	draw_wave_score_display(extend);
}

/* Decrements the wave score counter and redraws the score digits. */
void decrement_wave_score(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = t1 == 0u;
	extend = carry;
	unk_105D22 = t1 - 1u;
	draw_wave_score_display(extend);
}

/* Dispatches an extra score display command from the control table, scrolling the extra score up or down
   and advancing or retreating the wave score slot with redraw. */
void dispatch_extra_score_display_step(void)
{
	uint32_t extend = 0;
	uint32_t a6 = 0, d3 = 0;

	a6 = colour_editor_keys_00bcea_ADDRESS;
	update_scroll_state(&d3, &a6, &extend);
	switch (a6)
	{
	case refresh_scroll_display_ADDRESS:
		refresh_scroll_display();
		return;
	case scroll_extra_score_up_ADDRESS:
		scroll_extra_score_up((uint16_t)d3);
		return;
	case scroll_extra_score_down_ADDRESS:
		scroll_extra_score_down((uint16_t)d3);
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
	uint32_t extend = 0;

	unk_105D38 = (unk_105D38 + amount) & 0x1FFu;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Scrolls the extra score display backward by the given amount and redraws the digits. */
void scroll_extra_score_down(uint16_t amount)
{
	uint32_t extend = 0;

	unk_105D38 = (unk_105D38 - amount) & 0x1FFu;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Increments the wave score slot counter with carry and redraws the score display. */
void advance_wave_score_slot(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = (uint16_t)(t1 + 1u) < t1;
	extend = carry;
	unk_105D22 = t1 + 1u;
	draw_wave_score_display(extend);
}

/* Decrements the wave score slot counter with borrow and redraws the score display. */
void retreat_wave_score_slot(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = t1 == 0u;
	extend = carry;
	unk_105D22 = t1 - 1u;
	draw_wave_score_display(extend);
}

/* Dispatches a scroll layer display command from the control table, advancing or retreating the scroll
   layer index and adjusting the wave score slot with carry or zero checks. */
void dispatch_scroll_layer_display_step(void)
{
	uint32_t extend = 0;
	uint32_t a6 = 0, d3 = 0;

	a6 = colour_editor_keys_00bd52_ADDRESS;
	update_scroll_state(&d3, &a6, &extend);
	switch (a6)
	{
	case refresh_scroll_display_ADDRESS:
		refresh_scroll_display();
		return;
	case advance_scroll_layer_ADDRESS:
		advance_scroll_layer((uint8_t)d3);
		return;
	case retreat_scroll_layer_ADDRESS:
		retreat_scroll_layer((uint8_t)d3);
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
	uint32_t extend = 0;

	unk_105D3A = (unk_105D3A + count) & 3u;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Retreats the scroll layer index by a count, flushes the scroll layer data, and redraws the score
   display. */
void retreat_scroll_layer(uint8_t count)
{
	uint32_t extend = 0;

	unk_105D3A = (unk_105D3A - count) & 3u;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Increments the wave score slot counter and redraws the score display when the value wraps around. */
void advance_wave_score_slot_with_carry(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = (uint16_t)(t1 + 1u) < t1;
	extend = carry;
	unk_105D22 = t1 + 1u;
	draw_wave_score_display(extend);
}

/* Decrements the wave score slot counter and redraws the score display when the value reaches zero. */
void retreat_wave_score_slot_with_zero(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = t1 == 0u;
	extend = carry;
	unk_105D22 = t1 - 1u;
	draw_wave_score_display(extend);
}

/* Dispatches a wave display countdown command from the control table, stepping the wave display index
   forward or backward, clearing the countdown, or ticking it down. */
void dispatch_wave_display_countdown_step(void)
{
	uint32_t extend = 0;
	uint32_t a6 = 0, d3 = 0;

	a6 = colour_editor_keys_00bdba_ADDRESS;
	update_scroll_state(&d3, &a6, &extend);
	switch (a6)
	{
	case refresh_scroll_display_ADDRESS:
		refresh_scroll_display();
		return;
	case advance_wave_display_index_ADDRESS:
		advance_wave_display_index((uint8_t)d3);
		return;
	case step_wave_display_back_ADDRESS:
		step_wave_display_back((uint8_t)d3);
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
	uint32_t extend = 0;
	uint16_t d7 = 0;
	uint16_t t1 = 0;

	t1 = (unk_105D3C + step) & 0xFFu;
	d7 = t1;
	if (t1 == 0u)
		d7 = 1u;
	unk_105D3C = d7;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Steps the wave display index backward by the given amount, wrapping at 255, then redraws the scroll
   layer and score display. */
void step_wave_display_back(uint8_t step)
{
	uint32_t extend = 0;
	uint16_t d7 = 0;
	uint16_t t1 = 0;

	t1 = (unk_105D3C - step) & 0xFFu;
	d7 = t1;
	if (t1 == 0u)
		d7 = 0xFFu;
	unk_105D3C = d7;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Clears the wave display countdown to zero and redraws the score display. */
void clear_wave_display_countdown(uint32_t extend)
{
	unk_105D22 = 0u;
	draw_wave_score_display(extend);
}

/* Decrements the wave display countdown and redraws the score display, passing one when the countdown
   was already zero. */
void tick_wave_display_countdown(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = t1 == 0u;
	extend = carry;
	unk_105D22 = t1 - 1u;
	draw_wave_score_display(extend);
}

/* Updates the scrolling layer's state from the control flags and fetches a value from the table. */
void update_scroll_state(uint32_t *p_scroll_state, uint32_t *p_table, uint32_t *p_extend)
{
	uint32_t extend = *p_extend;
	uint32_t carry = 0;
	uint16_t d7 = 0;
	uint32_t d4 = 0;

	unk_105D40 = 0u;
	*p_scroll_state = 1u;
	d4 = 0u;
	update_layer_scroll_state(p_scroll_state, &d4);
	d7 = (uint16_t)d4;
	carry = d7 >> 14;
	extend = carry;
	*p_table = mem_read32(*p_table + (uint16_t)((uint32_t)d7 << 2));
	*p_extend = extend;
}

/* Updates the scrolling layer's horizontal and vertical step from the control flags, cycling through
   different speeds when a direction bit is held. */
void update_layer_scroll_state(uint32_t *p_scroll_state, uint32_t *p_scroll_step)
{
	uint16_t scroll_state = (uint16_t)*p_scroll_state;
	uint16_t scroll_step = (uint16_t)*p_scroll_step;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	if ((unk_104058 & 0x10u) != 0u)
		scroll_state = 0x10u;
	if ((unk_104058 & 0x20u) != 0u)
		unk_105D40 = 1u;
	if ((unk_104058 & 4u) != 0u)
	{
		if ((unk_10405C & 4u) == 0u)
		{
			scroll_step = 1u;
			unk_105D24 = 0xAu;
		}
		else
		{
			t1 = unk_105D24;
			unk_105D24 = t1 - 1u;
			if (t1 == 1u)
			{
				scroll_step = 1u;
				unk_105D24 = 0xAu;
			}
		}
	}
	else if ((unk_104058 & 8u) != 0u)
	{
		if ((unk_10405C & 8u) == 0u)
		{
			scroll_step = 2u;
			unk_105D24 = 0xAu;
		}
		else
		{
			t2 = unk_105D24;
			unk_105D24 = t2 - 1u;
			if (t2 == 1u)
			{
				scroll_step = 2u;
				unk_105D24 = 0xAu;
			}
		}
	}
	else if ((unk_104058 & 2u) != 0u)
	{
		if ((unk_10405C & 2u) == 0u)
		{
			scroll_step = 3u;
			unk_105D24 = 0xCu;
		}
		else
		{
			t3 = unk_105D24;
			unk_105D24 = t3 - 1u;
			if (t3 == 1u)
			{
				scroll_step = 3u;
				unk_105D24 = 0xCu;
			}
		}
	}
	else if ((unk_104058 & 1u) != 0u)
	{
		if ((unk_10405C & 1u) == 0u)
		{
			scroll_step = 4u;
			unk_105D24 = 0xCu;
		}
		else
		{
			t4 = unk_105D24;
			unk_105D24 = t4 - 1u;
			if (t4 == 1u)
			{
				scroll_step = 4u;
				unk_105D24 = 0xCu;
			}
		}
	}
	*p_scroll_state = (*p_scroll_state & 0xFFFF0000u) | scroll_state;
	*p_scroll_step = (*p_scroll_step & 0xFFFF0000u) | scroll_step;
}

/* Reads the scroll layer data from video memory into the shadow variables. */
uint32_t read_scroll_layer_data(void)
{
	uint32_t extend = 0;
	uint32_t scroll_address = 0;

	get_scroll_position(&scroll_address, &extend);
	unk_105D2A = (unk_105D2A & 0xFF00u) | (io_read8(scroll_address + 1u) & 0xFFu);
	unk_105D2C = (unk_105D2C & 0xFF00u) | (io_read8(scroll_address) & 0xFFu);
	unk_105D2E = io_read16(scroll_address + 4u);
	unk_105D30 = (unk_105D30 & 0xFF00u) | (io_read8(scroll_address + 0x19u) & 0xFFu);
	unk_105D32 = io_read16(scroll_address + 0xCu);
	unk_105D34 = io_read16(scroll_address + 8u);
	unk_105D36 = io_read16(scroll_address + 0x10u);
	unk_105D38 = io_read16(scroll_address + 0x14u);
	unk_105D3A = (unk_105D3A & 0xFF00u) | (io_read8(scroll_address + 0x18u) & 0xFFu);
	return extend;
}

/* Writes the scroll layer data from the shadow variables to video memory. */
uint32_t write_scroll_layer_data(void)
{
	uint32_t extend = 0;
	uint32_t scroll_address = 0;

	get_scroll_position(&scroll_address, &extend);
	io_write8(scroll_address + 1u, (uint8_t)unk_105D2A);
	io_write8(scroll_address, (uint8_t)unk_105D2C);
	io_write16(scroll_address + 4u, unk_105D2E);
	io_write8(scroll_address + 0x19u, (uint8_t)unk_105D30);
	io_write16(scroll_address + 0xCu, unk_105D32);
	io_write16(scroll_address + 8u, unk_105D34);
	io_write16(scroll_address + 0x10u, unk_105D36);
	io_write16(scroll_address + 0x14u, unk_105D38);
	io_write8(scroll_address + 0x18u, (uint8_t)unk_105D3A);
	return extend;
}

/* Reads a single byte from the scroll layer's video memory into the shadow variable. */
uint32_t read_scroll_layer_byte(void)
{
	uint32_t extend = 0;
	uint32_t scroll_address = 0;

	get_scroll_position(&scroll_address, &extend);
	unk_105D3E = io_read8(scroll_address);
	return extend;
}

/* Writes the shadow byte to the scroll layer, or reads back the scroll position and toggles its high bit
   when the corresponding flag is set. */
uint32_t update_scroll_layer(uint32_t extend)
{
	uint32_t scroll_address = 0;

	if ((unk_105D3E & 0x80u) == 0u)
		return extend;
	if (unk_105D40 == 0u)
		return write_scroll_layer_byte();
	get_scroll_position(&scroll_address, &extend);
	io_write8(scroll_address, io_read8(scroll_address) & 0x7Fu);
	if ((unk_104176 & 1u) != 0u)
		io_write8(scroll_address, io_read8(scroll_address) | 0x80u);
	return extend;
}

/* Writes the shadow byte value to the scroll layer's video memory. */
uint32_t write_scroll_layer_byte(void)
{
	uint32_t extend = 0;
	uint32_t scroll_address = 0;

	get_scroll_position(&scroll_address, &extend);
	io_write8(scroll_address, unk_105D3E);
	return extend;
}

/* Calculates the scroll offset from the position counter and returns the corresponding tile address. */
void get_scroll_position(uint32_t *p_scroll_address, uint32_t *p_extend)
{
	uint32_t extend = *p_extend;
	uint32_t carry = 0;
	uint32_t d7 = 0;

	d7 = unk_105D28;
	carry = (d7 >> 9) & 1u;
	extend = carry;
	d7 = (uint16_t)(d7 << 7);
	*p_scroll_address = 0x180000u + d7;
	*p_extend = extend;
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
	if (unk_105D22 != 0u || (unk_104176 & 7u) != 0u)
	{
		score_value = unk_105D28;
		buffer_pointer = data_00c2b8;
		extend = write_score_digits(score_value, buffer_pointer);
	}
	if (unk_105D22 != 1u || (unk_104176 & 7u) != 0u)
	{
		score_value = unk_105D2A;
		buffer_pointer = data_00c2bc;
		extend = write_score_digits(score_value, buffer_pointer);
	}
	if (unk_105D22 != 2u || (unk_104176 & 7u) != 0u)
	{
		score_value = unk_105D2C;
		buffer_pointer = data_00c2c0;
		extend = write_score_digits(score_value, buffer_pointer);
	}
	if (unk_105D22 != 3u || (unk_104176 & 7u) != 0u)
	{
		score_value = unk_105D2E;
		buffer_pointer = data_00c2c4;
		write_wave_score_digits(score_value, buffer_pointer, extend);
	}
	if (unk_105D22 != 4u || (unk_104176 & 7u) != 0u)
	{
		score_value = unk_105D30;
		buffer_pointer = data_00c2c8;
		extend = write_score_digits(score_value, buffer_pointer);
	}
	if (unk_105D22 != 5u || (unk_104176 & 7u) != 0u)
	{
		score_value = unk_105D32;
		buffer_pointer = data_00c2cc;
		write_score_high_byte(score_value, buffer_pointer);
	}
	if (unk_105D22 != 6u || (unk_104176 & 7u) != 0u)
	{
		score_value = unk_105D34;
		buffer_pointer = data_00c2d0;
		write_score_high_byte(score_value, buffer_pointer);
	}
	if (unk_105D22 != 7u || (unk_104176 & 7u) != 0u)
	{
		score_value = unk_105D36;
		buffer_pointer = data_00c2d4;
		write_score_high_byte(score_value, buffer_pointer);
	}
	if (unk_105D22 != 8u || (unk_104176 & 7u) != 0u)
	{
		score_value = unk_105D38;
		buffer_pointer = data_00c2d8;
		write_score_high_byte(score_value, buffer_pointer);
	}
	if (unk_105D22 != 9u || (unk_104176 & 7u) != 0u)
	{
		digit = (uint8_t)unk_105D3A;
		buffer_pointer = data_00c2dc;
		extend = write_bcd_digit_to_buffer(digit, buffer_pointer, extend);
	}
	if (unk_105D22 != 0xAu || (unk_104176 & 7u) != 0u)
	{
		score_value = unk_105D3C;
		buffer_pointer = data_00c2e0;
		extend = write_score_digits(score_value, buffer_pointer);
	}
}
