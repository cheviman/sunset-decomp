/**
 *    Name:        stage/setup.c
 *    Description: a stage's set-up: its scenes, scenery and display
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Dispatches the stage-setup state machine covering stage initialization, player joins, bonus phase, and
   wave display, then resets the wave on start. */
void dispatch_stage_setup_state(uint32_t input_byte, uint32_t input_word, uint32_t input_word_high, uint32_t input_word_mid, uint32_t input_word_low)
{
	switch ((uint32_t)(int8_t)unk_104005)
	{
	case 0:
		dispatch_stage_init_state();
		break;
	case 1:
		reset_player_join_state();
		break;
	case 2:
		dispatch_bonus_phase();
		break;
	case 3:
		process_wave_init_sequence();
		break;
	case 4:
		run_main_game_loop(input_word_high, input_word_mid, input_word_low);
		break;
	case 5:
		update_bounty_screen_state(input_byte, input_word, input_word_high, input_word_mid, input_word_low);
		break;
	case 6:
		begin_wave_display();
		break;
	case 7:
		dispatch_wave_main_phase();
		break;
	case 8:
		run_bonus_stage_phase_dispatch();
		break;
	}
	reset_wave_on_start();
}

/* Resets the wave state to zero when the start flag is set and the state is not already reset. */
void reset_wave_on_start(void)
{
	if ((unk_104070 & 0x80u) != 0u && unk_104001 != 3u)
	{
		unk_104001 = 3u;
		unk_104002 = 0u;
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
}

/* Dispatches the current wave state to either the plain command dispatch or the masked dispatch,
   depending on the phase byte. */
void dispatch_wave_state_by_phase(void)
{
	switch ((uint8_t)unk_104002)
	{
	case 0:
		dispatch_wave_state_command();
		return;
	case 1:
		dispatch_wave_state_with_mask();
		return;
	}
}

/* Writes a value into the wave buffer at the current pointer and advances the pointer, wrapping to the
   buffer start. */
void advance_wave_buffer(uint16_t value)
{
	uint32_t a6 = 0;

	a6 = unk_104010;
	mem_write16(a6, value);
	a6 += 2u;
	if (a6 > 0x1046FFu)
		a6 = 0x104540u;
	unk_104010 = a6;
}

/* Reads sixteen-bit values from the table at the given address and writes each into the wave buffer
   until it hits the end sentinel. */
void load_wave_from_table(uint32_t wave_table)
{
	uint16_t d7 = 0;

	for (;;)
	{
		d7 = mem_read16(wave_table);
		wave_table += 2u;
		if (d7 == 0xFFFFu)
			break;
		advance_wave_buffer(d7);
	}
}

/* Unused: Clears the wave state flag and the wave buffer start, then returns from exception. */
void unreached_002690(void)
{
	unk_104000 = 0u;
	unk_1041B0 = 0u;
	return_from_exception();
}

/* Updates wave timers, syncs the trigger byte to the hardware, checks enemy wave triggers, then
   processes up to four wave steps and four score counters based on the active trigger flags. */
void process_wave_triggers(void)
{
	uint8_t counter_index = 0, d0 = 0, wave_index = 0;
	uint32_t accumulator_a = 0, accumulator_b = 0, score_pointer = 0, step_counter = 0, timer_record = 0, unused = 0, value_pointer = 0;

	timer_record = unk_104034_ADDRESS;
	update_wave_timer(timer_record);
	d0 = unk_1040A0 & ~1u;
	if (unk_104034 != 0u)
		d0 |= 1u;
	unk_1040A0 = d0;
	io_write8(IO_1C0301, d0);
	timer_record = unk_104037_ADDRESS;
	update_wave_timer(timer_record);
	d0 = unk_1040A0 & ~2u;
	if (unk_104037 != 0u)
		d0 |= 2u;
	unk_1040A0 = d0;
	io_write8(IO_1C0301, d0);
	check_enemy_wave_trigger();
	if ((unk_10404E & 1u) != 0u)
	{
		step_counter = 0x104020u;
		unused = unk_104034_ADDRESS;
		accumulator_a = unk_104044_ADDRESS;
		accumulator_b = unk_104200_ADDRESS;
		wave_index = 0u;
		update_wave_step(wave_index, step_counter, unused, accumulator_a, accumulator_b);
	}
	if ((unk_10404E & 2u) != 0u)
	{
		step_counter = 0x104025u;
		unused = unk_104034_ADDRESS;
		accumulator_a = unk_104046_ADDRESS;
		accumulator_b = unk_104240_ADDRESS;
		wave_index = 1u;
		update_wave_step(wave_index, step_counter, unused, accumulator_a, accumulator_b);
	}
	if ((unk_10404E & 4u) != 0u)
	{
		step_counter = 0x10402Au;
		unused = unk_104034_ADDRESS;
		accumulator_a = unk_104048_ADDRESS;
		accumulator_b = unk_104280_ADDRESS;
		wave_index = 2u;
		update_wave_step(wave_index, step_counter, unused, accumulator_a, accumulator_b);
	}
	if ((unk_10404E & 8u) != 0u)
	{
		step_counter = 0x10402Fu;
		unused = unk_104034_ADDRESS;
		accumulator_a = unk_10404A_ADDRESS;
		accumulator_b = unk_1042C0_ADDRESS;
		wave_index = 3u;
		update_wave_step(wave_index, step_counter, unused, accumulator_a, accumulator_b);
	}
	if ((unk_10404E & 0x10u) != 0u)
	{
		score_pointer = unk_104044_ADDRESS;
		value_pointer = unk_104200_ADDRESS;
		counter_index = 0u;
		advance_score_counter(counter_index, score_pointer, value_pointer);
	}
	if ((unk_10404E & 0x20u) != 0u)
	{
		score_pointer = unk_104046_ADDRESS;
		value_pointer = unk_104240_ADDRESS;
		counter_index = 1u;
		advance_score_counter(counter_index, score_pointer, value_pointer);
	}
	if ((unk_10404E & 0x40u) != 0u)
	{
		score_pointer = unk_104048_ADDRESS;
		value_pointer = unk_104280_ADDRESS;
		counter_index = 2u;
		advance_score_counter(counter_index, score_pointer, value_pointer);
	}
	if ((unk_10404E & 0x80u) != 0u)
	{
		score_pointer = unk_10404A_ADDRESS;
		value_pointer = unk_1042C0_ADDRESS;
		counter_index = 3u;
		advance_score_counter(counter_index, score_pointer, value_pointer);
	}
}

/* Decrements a wave timer byte, resets it to a lower value when it expires and a counter is still
   positive, and clears the timer's active flag when it reaches a threshold. */
void update_wave_timer(uint32_t timer_record)
{
	uint8_t d0 = 0;
	uint8_t t1 = 0;

	t1 = mem_read8(timer_record + 2u);
	d0 = t1;
	if (t1 == 0u)
	{
		if (mem_read8(timer_record + 1u) != 0u)
		{
			mem_write8(timer_record + 1u, mem_read8(timer_record + 1u) - 1u);
			mem_write8(timer_record, 1u);
			mem_write8(timer_record + 2u, 0x3Cu);
		}
	}
	else
	{
		d0--;
		mem_write8(timer_record + 2u, d0);
		if (d0 == 0x1Eu)
			mem_write8(timer_record, 0u);
	}
}

/* Computes the combined trigger mask from the enemy states and sends a sound command when a trigger
   fires and the game is not in demo mode. */
void check_enemy_wave_trigger(void)
{
	uint8_t d0 = 0, value = 0;

	unk_10404E = 0u;
	if (unk_104001 != 3u)
	{
		d0 = ~(unk_104041 | unk_104042) & unk_104040;
		unk_10404E = d0;
		if (d0 != 0u && unk_104001 != 3u)
		{
			if (unk_10418C != 0u)
			{
				value = 1u;
				enqueue_sound_byte(value);
			}
			else
			{
				value = 1u;
				enqueue_sound_byte(value);
			}
		}
	}
}

/* Increments a wave step counter, and when it reaches the target adds a wave value (scaled or direct) to
   one of two accumulators, clamping at 255, then marks the wave as fired. */
void update_wave_step(uint8_t wave_index, uint32_t step_counter, uint32_t unused, uint32_t accumulator_a, uint32_t accumulator_b)
{
	uint32_t carry = 0;
	uint8_t d7 = 0;
	uint16_t d2 = 0, d3 = 0;
	uint8_t t1 = 0, t2 = 0;

	d2 = 1u;
	d3 = 2u;
	if (unk_104381 != 0u && (unk_10404F & shl32(1u, (int)(wave_index))) != 0u)
	{
		d2 = 3u;
		d3 = 4u;
	}
	unk_104035++;
	mem_write8(step_counter, mem_read8(step_counter) + 1u);
	if (mem_read8(step_counter) != mem_read8(step_counter + d2))
		return;
	if ((unk_10404D & shl32(1u, (int)(wave_index))) == 0u)
	{
		unk_10404C |= shl32(1u, (int)(wave_index));
		d7 = mem_read8(step_counter + d3);
		t1 = mem_read8(accumulator_a);
		carry = (uint8_t)(d7 + t1) < d7;
		d7 += t1;
		if (carry)
			d7 = 0xFFu;
		mem_write8(accumulator_a, d7);
	}
	else
	{
		d7 = (uint8_t)((uint32_t)unk_104390 * mem_read8(step_counter + d3));
		t2 = mem_read8(accumulator_b);
		carry = (uint8_t)(d7 + t2) < (uint8_t)d7;
		d7 += t2;
		if (carry)
			d7 = 0xFFu;
		mem_write8(accumulator_b, d7);
	}
	mem_write8(step_counter, 0u);
	unk_10404F |= shl32(1u, (int)(wave_index));
}

/* Increments a score digit at the given pointer, or adds a value from another pointer, depending on
   which flag bit is set for the counter index. */
void advance_score_counter(uint8_t counter_index, uint32_t score_pointer, uint32_t value_pointer)
{
	uint32_t carry = 0;
	uint8_t d7 = 0;
	uint8_t t1 = 0;

	if ((unk_10404D & shl32(1u, (int)(counter_index))) == 0u)
	{
		unk_10404C |= shl32(1u, (int)(counter_index));
		d7 = mem_read8(score_pointer);
		carry = (uint8_t)(d7 + 1u) < d7;
		d7++;
		if (carry)
			d7 = 0xFFu;
		mem_write8(score_pointer, d7);
	}
	else
	{
		d7 = unk_104390;
		t1 = mem_read8(value_pointer);
		carry = (uint8_t)(d7 + t1) < d7;
		d7 += t1;
		if (carry)
			d7 = 0xFFu;
		mem_write8(value_pointer, d7);
	}
	unk_10404F |= shl32(1u, (int)(counter_index));
}

/* Resets the score display counters to zero and advances the low byte of the main counter. */
void reset_score_display(void)
{
	unk_104002 = (unk_104002 & 0xFF00u) | ((uint8_t)unk_104002 + 1u & 0xFFu);
	unk_104005 = 0u;
	unk_104007 = 0u;
	unk_104009 = 0u;
}

/* Dispatches the wave display step, loading the stage data or advancing to the next wave sub-step. */
void dispatch_wave_display_step(void)
{
	switch ((uint32_t)(int8_t)unk_104005)
	{
	case 0:
		dispatch_display_state();
		return;
	case 1:
		load_stage_display_data();
		return;
	case 2:
		dispatch_wave_substep();
		return;
	}
}

/* Dispatches the display state to start the sequence or reset layer priority when the wave is idle. */
void dispatch_display_state(void)
{
	switch ((uint32_t)(int8_t)unk_104007)
	{
	case 0:
		start_sequence_if_idle();
		return;
	case 1:
		reset_layer_priority_on_wave_done();
		return;
	}
}

/* If the display sequence is not already running, clears the display RAM, advances the sequence, resets
   the wave counter, and plays sound command zero. */
void start_sequence_if_idle(void)
{
	uint8_t sound_byte = 0;
	uint16_t value = 0;

	if (unk_104136 != 0u)
		return;
	clear_all_display_ram();
	unk_104136++;
	value = 7u;
	advance_wave_buffer(value);
	unk_104007++;
	sound_byte = 0u;
	play_sound_if_enabled(sound_byte, 0u);
}

/* Resets the layer priorities, scroll state and step counters when the wave playback counter is zero, or
   advances the step counter if enemies are still active. */
void reset_layer_priority_on_wave_done(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	if (unk_104136 != 0u)
		return;
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x25u);
	io_write8(PRIORITY_5C070B, 0x26u);
	unk_1040A0 &= 0xFu;
	io_write8(IO_1C0301, unk_1040A0);
	init_scroll_state(&ignored, &ignored_2);
	set_scroll_direction();
	if ((unk_104044 | unk_104046 | unk_104048 | unk_10404A | unk_104380) == 0u)
	{
		unk_104002 = (unk_104002 & 0xFF00u) | ((uint8_t)unk_104002 + 1u & 0xFFu);
		unk_104005 = 0u;
		unk_104007 = 0u;
		return;
	}
	unk_104005++;
	unk_104007 = 0u;
}

/* Increments the display step, loads the stage palette from its record, builds the palette lookup table,
   clears sprite RAM, and loads the wave table into the wave buffer. */
void load_stage_display_data(void)
{
	uint32_t entry_list = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, record = 0, wave_table = 0;

	unk_104005++;
	unk_104007 = 0u;
	record = palette_record_00dbbc_ADDRESS;
	copy_palette_from_record(record, &ignored, &ignored_2, &ignored_3);
	entry_list = colour_cycles_010da4_ADDRESS;
	build_palette_lookup_table(entry_list);
	clear_sprite_ram_pattern();
	wave_table = queued_words_002c88_ADDRESS;
	load_wave_from_table(wave_table);
}

/* Dispatches the wave sub-step, writing wave sprites and loading the wave buffer or updating the score
   display timer. */
void dispatch_wave_substep(void)
{
	switch ((uint32_t)(int8_t)unk_104007)
	{
	case 0:
		write_wave_sprites_and_load();
		return;
	case 1:
		update_score_display_timer();
		return;
	}
}

/* Writes sprite table entries for each active wave slot into sprite RAM, loads the wave buffer from a
   table when no wave is queued, and resets the wave state. */
void write_wave_sprites_and_load(void)
{
	uint32_t dest_address = 0, source_table = 0, wave_table = 0;

	if ((unk_104044 | unk_104380) != 0u)
	{
		source_table = sprite_list_002b66_ADDRESS;
		dest_address = 0x180000u;
		write_sprite_table_entries(dest_address, source_table);
	}
	if ((unk_104046 | unk_104380) != 0u)
	{
		source_table = sprite_list_002b84_ADDRESS;
		dest_address = SPRITE_RAM + 0x100u;
		write_sprite_table_entries(dest_address, source_table);
	}
	if ((unk_104048 | unk_104380) != 0u)
	{
		source_table = sprite_list_002ba2_ADDRESS;
		dest_address = SPRITE_RAM + 0x200u;
		write_sprite_table_entries(dest_address, source_table);
	}
	if ((unk_10404A | unk_104380) != 0u)
	{
		source_table = sprite_list_002bc0_ADDRESS;
		dest_address = SPRITE_RAM + 0x300u;
		write_sprite_table_entries(dest_address, source_table);
	}
	if (unk_104160 == 0u)
	{
		wave_table = queued_words_002c94_ADDRESS;
		load_wave_from_table(wave_table);
	}
	unk_104004 = 0xEu;
	unk_104006 = 0u;
	unk_104007++;
}

/* Decrements a countdown timer when the display is active, otherwise processes the display list, fills
   sprite RAM with zeros, and advances the display page counter each time the timer expires. */
void update_score_display_timer(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t t1 = 0;

	if (unk_10404C != 0u)
	{
		unk_104007--;
		return;
	}
	process_display_list(0u);
	draw_third_score_digit_row(&ignored, &ignored_2, &ignored_3, &ignored_4);
	if ((unk_104176 & 0x3Fu) == 0u)
	{
		t1 = unk_104004;
		unk_104004 = t1 - 1u;
		if (t1 == 1u)
		{
			fill_sprite_ram_zeros();
			unk_104002 = (unk_104002 & 0xFF00u) | ((uint8_t)unk_104002 + 1u & 0xFFu);
			unk_104005 = 0u;
			unk_104007 = 0u;
		}
	}
}

/* Clears the score display fields, writes a masked value to the sound command register, and resets the
   main counter. */
void clear_score_and_sound(void)
{
	uint8_t d7 = 0;

	d7 = unk_1040A0 & 0x8Fu;
	unk_1040A0 = d7;
	io_write8(IO_1C0301, d7);
	unk_104005 = 0u;
	unk_104007 = 0u;
	unk_104009 = 0u;
	unk_10400B = 0u;
	unk_104002 = (unk_104002 & 0xFF00u) | 0x1u;
}

/* Increments the score display sub-counter when the score is active, or clears the score and sound when
   the score is being reset. */
void advance_score_display_counter(void)
{
	if (unk_10404C != 0u)
	{
		clear_score_and_sound();
		return;
	}
	unk_104002 = (unk_104002 & 0xFF00u) | ((uint8_t)unk_104002 + 1u & 0xFFu);
	unk_104005 = 0u;
	unk_104007 = 0u;
}

/* Checks the score-entry state: clears the score display and sound when the reset flag is set, otherwise
   resets the score state variables or dispatches the current state. */
void reset_score_state_if_needed(void)
{
	if (unk_10404C != 0u)
	{
		clear_score_and_sound();
		return;
	}
	if (unk_104161 == 0u)
	{
		switch ((uint32_t)(int8_t)unk_104005)
		{
		case 0:
			dispatch_score_state();
			break;
		}
		return;
	}
	unk_104002 = (unk_104002 & 0xFF00u) | 0x5u;
	unk_104005 = 0u;
	unk_104007 = 0u;
	unk_104009 = 0u;
	unk_10400B = 0u;
	unk_10400D = 0u;
	unk_10400F = 0u;
}

/* Dispatches the current score state from the state variable, then clears the score entry counters. */
void dispatch_score_state(void)
{
	switch ((uint32_t)(int8_t)unk_104007)
	{
	case 0:
		break;
	}
	dispatch_and_clear_scores();
}

/* Dispatches the current wave state, then clears the score entry counters when the score-entry flag is
   inactive. */
void dispatch_and_clear_scores(void)
{
	dispatch_wave_sequence();
	if (unk_106157 == 0u)
	{
		unk_104002 = (unk_104002 & 0xFF00u) | ((uint8_t)unk_104002 + 1u & 0xFFu);
		unk_104005 = 0u;
		unk_104007 = 0u;
		unk_104009 = 0u;
		unk_10400B = 0u;
		unk_10400D = 0u;
		unk_10400F = 0u;
	}
}

/* Dispatches the wave screen state, clearing score and sound when the score flag is set. */
void dispatch_wave_screen_state(void)
{
	if (unk_10404C != 0u)
	{
		clear_score_and_sound();
		return;
	}
	switch ((uint32_t)(int8_t)unk_104005)
	{
	case 0:
		reset_display_for_transition();
		break;
	case 1:
		init_display_if_idle();
		break;
	case 2:
		step_wave_animation();
		break;
	case 3:
		update_display_countdown();
		break;
	case 4:
		reset_score_scroll_state();
		break;
	}
}

/* Increments the display step and sequence counters, queues a wave buffer entry, and clears the display
   RAM for a scene transition. */
void reset_display_for_transition(void)
{
	uint16_t value = 0;

	unk_104005++;
	unk_104136++;
	value = 7u;
	advance_wave_buffer(value);
	clear_all_display_ram();
}

/* When the display sequence is idle, resets the scroll state and priority register, loads the stage
   palette, clears sprite RAM, and zeroes the display counters. */
void init_display_if_idle(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, record = 0;

	if (unk_104136 == 0u)
	{
		unk_1040A0 &= 0xFu;
		io_write8(IO_1C0301, unk_1040A0);
		init_scroll_state(&ignored, &ignored_2);
		record = palette_record_00dde0_ADDRESS;
		copy_palette_from_record(record, &ignored_3, &ignored_4, &ignored_5);
		clear_sprite_ram_pattern();
		unk_104005++;
		unk_104006 = 0u;
		unk_104007 = 0u;
	}
}

/* Steps the wave animation sequence by processing the display list and advancing through the sprite,
   star position, star scale and palette initialisation phases. */
void step_wave_animation(void)
{
	process_display_list(0u);
	if (unk_104160 != 0u)
	{
		unk_104004 = 1u;
		unk_104005++;
		return;
	}
	switch ((uint32_t)(int8_t)unk_104007)
	{
	case 0:
		load_wave_sprite_table();
		return;
	case 1:
		update_star_sprite_position();
		return;
	case 2:
		animate_star_scale();
		return;
	case 3:
		init_wave_palette_and_sprites();
		return;
	}
}

/* Processes the display list, decrements the countdown timer, and when it reaches one, advances the
   display sequence and clears the display RAM. */
void update_display_countdown(void)
{
	uint16_t value = 0;
	uint8_t t1 = 0;

	process_display_list(0u);
	t1 = unk_104004;
	unk_104004 = t1 - 1u;
	if (t1 != 1u)
		return;
	unk_104005++;
	unk_104136++;
	value = 7u;
	advance_wave_buffer(value);
	clear_all_display_ram();
}

/* Increments the score display sub-counter and resets the scroll state and counters when the scroll
   reset flag is not set. */
void reset_score_scroll_state(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	if (unk_104136 != 0u)
		return;
	unk_104002 = (unk_104002 & 0xFF00u) | ((uint8_t)unk_104002 + 1u & 0xFFu);
	unk_104005 = 0u;
	unk_104007 = 0u;
	unk_104009 = 0u;
	init_scroll_state(&ignored, &ignored_2);
}

/* Loads a sprite table into the sprite RAM buffer from a fixed list and increments the wave frame
   counter. */
void load_wave_sprite_table(void)
{
	uint32_t source_table = 0;

	source_table = sprite_list_002f2e_ADDRESS;
	load_sprite_table_to_buffer(source_table);
	unk_104007++;
}

/* Moves two star sprites apart horizontally by two pixels each frame, and advances a frame counter when
   one reaches its position. */
void update_star_sprite_position(void)
{
	io_write16(SPRITES_18000C, io_read16(SPRITES_18000C) - 2u);
	io_write16(SPRITES_18008C, io_read16(SPRITES_18008C) + 2u);
	if (io_read16(SPRITES_18000C) == 0x80u)
	{
		unk_104007++;
		unk_104006 = 0u;
	}
}

/* Animates two star sprites by scaling them from lookup tables based on a frame counter, advancing the
   counter each frame. */
void animate_star_scale(void)
{
	uint16_t d2 = 0, d3 = 0, d4 = 0, d5 = 0, d6 = 0, d7 = 0;

	d7 = (uint16_t)((uint32_t)unk_104006 << 1);
	d4 = scale_steps_003012[d7 / 2u];
	d2 = (uint16_t)(((int16_t)d4 * 0x40u) >> 5);
	d5 = scale_steps_003042[d7 / 2u];
	d3 = (uint16_t)(((int16_t)d5 * 0x35u) >> 5);
	io_write16(SPRITES_18000C, 0x100u - d2);
	io_write16(SPRITES_180008, 0xC5u - d3);
	io_write16(SPRITES_18008C, 0x100u + d2);
	io_write16(SPRITES_180088, 0xC5u - d3);
	d6 = (uint16_t)((uint32_t)d4 << 1);
	io_write16(SPRITES_180014, TABLE16(scale_table, (uint32_t)(int16_t)d6));
	io_write16(SPRITES_180094, TABLE16(scale_table, (uint32_t)(int16_t)d6));
	d7 = (uint16_t)((uint32_t)d5 << 1);
	io_write16(SPRITES_180010, TABLE16(scale_table, (uint32_t)(int16_t)d7));
	io_write16(SPRITES_180090, TABLE16(scale_table, (uint32_t)(int16_t)d7));
	unk_104006++;
	if (unk_104006 >= 0x18u)
		unk_104007++;
}

/* Builds the palette lookup table, loads the sprite table and wave buffer, then resets all wave state
   variables for a fresh sequence. */
void init_wave_palette_and_sprites(void)
{
	uint32_t entry_list = 0, source_table = 0, wave_table = 0;

	entry_list = colour_cycles_01116a_ADDRESS;
	build_palette_lookup_table(entry_list);
	source_table = sprite_list_0030a8_ADDRESS;
	load_sprite_table_to_buffer(source_table);
	wave_table = queued_words_0030d4_ADDRESS;
	load_wave_from_table(wave_table);
	unk_104004 = 0xFFu;
	unk_104005++;
	unk_104006 = 0u;
	unk_104007 = 0u;
}

/* Dispatches the wave main state to its handler, or clears the score and sound when the clear flag is
   set. */
void dispatch_wave_main_state(uint32_t sound_number, uint32_t text_number, uint32_t stage_counter, uint32_t scroll_value, uint32_t direction)
{
	if (unk_10404C != 0u)
	{
		clear_score_and_sound();
		return;
	}
	switch ((uint32_t)(int8_t)unk_104005)
	{
	case 0:
		initialize_wave_stage();
		return;
	case 8:
		restart_wave_sequence();
		return;
	case 1:
		reset_player_join_state();
		return;
	case 2:
		dispatch_bonus_phase();
		return;
	case 3:
		process_wave_init_sequence();
		return;
	case 4:
		run_main_game_loop(stage_counter, scroll_value, direction);
		return;
	case 5:
		update_bounty_screen_state(sound_number, text_number, stage_counter, scroll_value, direction);
		return;
	case 6:
		begin_wave_display();
		return;
	case 7:
		dispatch_wave_main_phase();
		return;
	}
}

/* Clears the display, fills work RAM with test patterns, sets up wave buffer pointers, loads demo data
   for the current stage, and resets wave state variables. */
void initialize_wave_stage(void)
{
	uint16_t d7 = 0;
	uint32_t a6 = 0, ignored = 0, ignored_3 = 0;

	clear_all_display_ram();
	fill_work_ram_pattern();
	fill_first_data_block(&ignored, &ignored_3);
	fill_second_data_block(&ignored, &ignored_3);
	fill_third_data_block(&ignored, &ignored_3);
	fill_fourth_data_block(&ignored, &ignored_3);
	unk_107000 = 0x107004u;
	unk_107400 = 0x107404u;
	unk_107800 = 0x107804u;
	unk_107C00 = 0x107C04u;
	d7 = (uint16_t)((uint32_t)unk_104195 << 2);
	a6 = demos[d7 / 4u];
	unk_104300 = mem_read8(a6);
	unk_104171 = 1u;
	unk_104170 = mem_read8(a6 + 1u);
	unk_104172 = mem_read8(a6 + 1u);
	unk_104200 = mem_read8(a6 + 2u);
	unk_104240 = mem_read8(a6 + 3u);
	unk_104280 = mem_read8(a6 + 4u);
	unk_1042C0 = mem_read8(a6 + 5u);
	unk_1041A4 = mem_read8(a6 + 6u);
	unk_1041A5 = mem_read8(a6 + 7u);
	unk_1041A6 = mem_read8(a6 + 8u);
	unk_1041A7 = mem_read8(a6 + 9u);
	unk_104173 = 0u;
	d7 = (uint16_t)((uint32_t)d7 << 2);
	unk_10417C = demo_inputs[d7 / 4u];
	unk_104180 = rom_00326A[d7 / 4u];
	unk_104184 = rom_00326E[d7 / 4u];
	unk_104188 = rom_003272[d7 / 4u];
	unk_104178 = 1u;
	unk_104179 = 1u;
	unk_10417A = 1u;
	unk_10417B = 1u;
	unk_104176 = 0u;
	unk_104192 = 0u;
	unk_104005++;
	unk_104007 = 0u;
}

/* Dispatches the stage initialization state and then processes player joins. */
void dispatch_stage_init_state(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	switch ((uint32_t)(int8_t)unk_104007)
	{
	case 0:
		begin_stage_initialization();
		break;
	case 1:
		reset_scroll_and_clear_state();
		break;
	}
	process_player_joins(&ignored, &ignored_2, &ignored_3, &ignored_4);
}

/* On the first frame, clears the display, fills work RAM, advances the wave buffer, and disables
   interrupts to start the stage. */
void begin_stage_initialization(void)
{
	uint16_t value = 0;

	if (unk_104136 == 0u)
	{
		clear_all_display_ram();
		fill_work_ram_pattern();
		unk_104007++;
		unk_104136++;
		value = 7u;
		advance_wave_buffer(value);
		disable_interrupts();
	}
}

/* Resets the scroll layers to their base and zeroes the scroll state variables when the reset flag is
   clear. */
void reset_scroll_and_clear_state(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	if (unk_104136 == 0u)
	{
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x25u);
		io_write8(PRIORITY_5C070B, 0x26u);
		unk_1040A0 &= 0xFu;
		io_write8(IO_1C0301, unk_1040A0);
		init_scroll_state(&ignored, &ignored_2);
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
}

/* Resets the player slot flags to their initial values and processes player joins for the current
   screen. */
void reset_player_join_state(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	unk_1041A4 = 0u;
	unk_1041A5 = 1u;
	unk_1041A6 = 2u;
	unk_1041A7 = 3u;
	unk_104005++;
	process_player_joins(&ignored, &ignored_2, &ignored_3, &ignored_4);
}

/* Steps the bonus stage phase, triggering a score beep, dispatching the stage display state, or
   resetting the round state, then checks for player joins. */
void dispatch_bonus_phase(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	switch ((uint32_t)(int8_t)unk_104007)
	{
	case 0:
		trigger_score_beep();
		break;
	case 1:
		dispatch_stage_display_state();
		break;
	case 2:
		reset_round_state();
		break;
	}
	process_player_joins(&ignored, &ignored_2, &ignored_3, &ignored_4);
}

/* Increments the score beep counter, clears the beep phase, and plays the score beep sound. */
void trigger_score_beep(void)
{
	uint8_t sound_byte = 0;

	unk_104007++;
	unk_104009 = 0u;
	sound_byte = 0x8Eu;
	queue_or_play_sound(sound_byte, 0u);
}

/* Stops the main loop and dispatches the stage display state through its steps. */
void dispatch_stage_display_state(void)
{
	stop_main_loop();
	switch ((uint32_t)(int8_t)unk_104009)
	{
	case 0:
		advance_stage_step();
		return;
	case 1:
		reset_scroll_and_increment_timer();
		return;
	case 2:
		advance_palette_and_scroll();
		return;
	case 3:
		decode_current_palette_block();
		return;
	case 4:
		tick_score_beep_timer();
		return;
	}
}

/* Advances the stage initialization step, clears the display, and increments the stage counter. */
void advance_stage_step(void)
{
	uint16_t value = 0;

	unk_104136++;
	value = 7u;
	advance_wave_buffer(value);
	clear_all_display_ram();
	unk_104009++;
}

/* Resets the scroll layers to their base, clears one state variable, and increments the scroll event
   counter when the reset flag is clear. */
void reset_scroll_and_increment_timer(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	if (unk_104136 == 0u)
	{
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x25u);
		io_write8(PRIORITY_5C070B, 0x26u);
		unk_1040A0 &= 0xFu;
		io_write8(IO_1C0301, unk_1040A0);
		init_scroll_state(&ignored, &ignored_2);
		unk_105800 = 0u;
		unk_104009++;
	}
}

/* Advances the palette bank, queues a scroll wave value, clears sprite RAM, and increments the stage
   counter. */
void advance_palette_and_scroll(void)
{
	uint32_t carry = 0;
	uint16_t d7 = 0;

	carry = load_next_palette_bank();
	if (carry)
		return;
	d7 = unk_104300;
	if (d7 >= 5u)
		d7 = 4u;
	queue_scroll_wave_data(d7);
	clear_sprite_ram_pattern();
	load_current_sprite_table();
	unk_104009++;
}

/* Looks up the sprite table index for the current block and loads its entries into the sprite RAM
   buffer. */
void load_current_sprite_table(void)
{
	uint16_t d7 = 0;
	uint32_t source_table = 0;
	uint8_t t1 = 0;

	d7 = unk_104300;
	t1 = area_bytes_004cf4[d7];
	d7 = t1;
	if ((int8_t)t1 < 0)
		return;
	source_table = sprite_list_table_004cfc[d7 & 0x3FFFu];
	load_sprite_table_to_buffer(source_table);
}

/* If the palette decode flag is clear, sets the pending flag and decodes the palette entries for the
   current block into video RAM. */
void decode_current_palette_block(void)
{
	uint32_t entry_list = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	if (unk_1060AC != 0u)
		return;
	unk_104009++;
	unk_10400A = 1u;
	unk_10400B = 0x10u;
	entry_list = palette_table_00d8e2[unk_104300];
	decode_palette_entries(entry_list, &ignored, &ignored_2, &ignored_3, &ignored_4);
}

/* Decrements the score beep countdown each frame, plays the beep when it reaches zero, and checks for
   player input to cancel it early. */
void tick_score_beep_timer(void)
{
	uint32_t carry = 0;
	uint8_t d4 = 0, sound_byte = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, input_flags = 0, player3_flags = 0;
	uint16_t t1 = 0;
	uint32_t unk_10400A_halfword = 0, unk_10400A_halfword_2 = 0;

	if ((((uint32_t)unk_10400A << 8u) | unk_10400B) <= 0x100u)
		update_sprite_ram_words(&ignored, &ignored_2, &ignored_3, &carry);
	if ((((uint32_t)unk_10400A << 8u) | unk_10400B) <= 0xD0u && unk_10418C != 0u)
	{
		update_player23_input_flags(&input_flags, &player3_flags);
		d4 = (uint8_t)(r76 & 0xFFu);
		if ((r67 & 0xFFu) == 0u && (uint8_t)input_flags == 0u && (uint8_t)player3_flags == 0u && d4 == 0u)
		{
			t1 = (((uint32_t)unk_10400A << 8u) | unk_10400B);
			unk_10400A_halfword = t1 - 1u;
			unk_10400A = (uint8_t)(unk_10400A_halfword >> 8u);
			unk_10400B = (uint8_t)unk_10400A_halfword;
			if (t1 == 1u)
			{
				sound_byte = 0xFDu;
				queue_or_play_sound(sound_byte, 0u);
				unk_104007++;
				unk_104009 = 0u;
				unk_10400A = 0u;
				unk_10400B = 0u;
			}
			return;
		}
		sound_byte = 0xFDu;
		queue_or_play_sound(sound_byte, 0u);
		unk_104007++;
		unk_104009 = 0u;
		unk_10400A = 0u;
		unk_10400B = 0u;
		return;
	}
	t1 = (((uint32_t)unk_10400A << 8u) | unk_10400B);
	unk_10400A_halfword_2 = t1 - 1u;
	unk_10400A = (uint8_t)(unk_10400A_halfword_2 >> 8u);
	unk_10400B = (uint8_t)unk_10400A_halfword_2;
	if (t1 == 1u)
	{
		sound_byte = 0xFDu;
		queue_or_play_sound(sound_byte, 0u);
		unk_104007++;
		unk_104009 = 0u;
		unk_10400A = 0u;
		unk_10400B = 0u;
	}
}

/* Resets the per-round variables and clears a block of eight work-RAM bytes to zero. */
void reset_round_state(void)
{
	unk_104005++;
	unk_104007 = 0u;
	unk_104009 = 0u;
	unk_104303 = 0u;
	unk_104305 = 0u;
	unk_105CA0(0) = 0u;
	unk_105CA1 = 0u;
	unk_105CA2 = 0u;
	unk_105CA3 = 0u;
	unk_105CA4 = 0u;
	unk_105CA5 = 0u;
	unk_105CA6 = 0u;
	unk_105CA7 = 0u;
}

/* Propagates the pending flag, runs the wave initialization sub-step, then processes player joins. */
void process_wave_init_sequence(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	propagate_pending_flag();
	switch ((uint32_t)(int8_t)unk_104007)
	{
	case 0:
		init_stage_frame_data();
		break;
	case 1:
		init_stage_palette();
		break;
	case 2:
		advance_palette_bank_step();
		break;
	case 3:
		init_bonus_stage();
		break;
	case 4:
		advance_camera_after_event();
		break;
	case 5:
		start_waveform_sequence();
		break;
	}
	process_player_joins(&ignored, &ignored_2, &ignored_3, &ignored_4);
}

/* On the first frame, clears the display, zeroes all per-player state fields, and plays a sound. */
void init_stage_frame_data(void)
{
	uint8_t sound_byte = 0;
	uint16_t value = 0;

	if (unk_104136 == 0u)
	{
		unk_104136++;
		value = 7u;
		advance_wave_buffer(value);
		clear_all_display_ram();
		unk_104308 = 0u;
		unk_104318 = 0u;
		unk_10432B = 0u;
		unk_104317 = 0u;
		unk_104068 = 0u;
		unk_10406C = 0u;
		unk_104069 = 0u;
		unk_10406D = 0u;
		unk_10406A = 0u;
		unk_10406E = 0u;
		unk_10406B = 0u;
		unk_10406F = 0u;
		unk_104007++;
		sound_byte = 0u;
		queue_or_play_sound(sound_byte, 0u);
	}
}

/* On the first frame, loads the stage's palette from its record and resets the palette bank counter. */
void init_stage_palette(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, record = 0;

	if (unk_104136 == 0u)
	{
		unk_104007++;
		record = palette_record_00d1bc_ADDRESS;
		copy_palette_from_record(record, &ignored, &ignored_2, &ignored_3);
		unk_105800 = 0u;
	}
}

/* Advances the palette bank step counter, or increments the stage counter and sets the scroll direction
   when the alternate palette table is exhausted. */
void advance_palette_bank_step(void)
{
	uint32_t carry = 0;

	carry = load_next_palette_bank_alt();
	if (carry == 0u)
	{
		unk_104007++;
		set_scroll_direction();
	}
}

/* Dispatches a scenery object step by type, spawning part records, loading the layer background, or
   counting down the object's timer. */
void scenery_step_handler(uint16_t step, uint32_t object, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_result, uint32_t *p_table_index, uint32_t *p_tile_offset, uint32_t *p_source_data)
{
	switch ((uint32_t)(int16_t)step)
	{
	case 0:
		*p_result = spawn_scenery_part_object(object);
		break;
	case 4:
		load_layer_background(object, p_column_count, p_row_count, p_copy_flags, p_table_index, p_tile_offset, p_source_data);
		break;
	case 8:
		clear_enemy_slot_on_expiry(object);
		break;
	}
}

/* Dispatches a stage object step by type, spawning part records, loading stage map blocks, or counting
   down the object's timer. */
void stage_step_handler(uint16_t step, uint32_t object, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_result, uint32_t *p_table_index, uint32_t *p_tile_offset, uint32_t *p_source_data)
{
	switch ((uint32_t)(int16_t)step)
	{
	case 0:
		*p_result = spawn_scenery_part_object(object);
		break;
	case 4:
		load_stage_map_blocks(object, p_column_count, p_row_count, p_copy_flags, p_table_index, p_tile_offset, p_source_data);
		break;
	case 8:
		clear_enemy_slot_on_expiry(object);
		break;
	}
}

/* Spawns an object from a part record table, setting its scroll position, size, and animation state,
   then increments the object count. */
uint32_t spawn_scenery_part_object(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x38F64u);
	io_write8(object + 0x13u, 0x2Du);
	io_write8(object + 6u, 2u);
	io_write8(object + 0x86u, 2u);
	data_pointer = part_records_0256be_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write16(object + 0x78u, 0x80u);
	io_write16(object + 0x7Cu, 0xFF40u);
	io_write8(object + 0x74u, 0x20u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Loads four map blocks at fixed offsets from the object's scroll position to build a multi-layer
   background, then advances the stage counter and resets the timer. */
void load_layer_background(uint32_t object, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_table_index, uint32_t *p_tile_offset, uint32_t *p_source_data_pointer)
{
	uint8_t tile_offset = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, source_pointer = 0, tile_index = 0, tile_offset_3 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x74u);
	io_write8(object + 0x74u, t1 - 1u);
	if (t1 != 1u)
		return;
	source_pointer = data_025746_ADDRESS;
	tile_offset = 0xA0u;
	tile_index = (uint16_t)(0xFFD0u + io_read16(object + 0x50u));
	load_map_block_no_base(tile_offset, source_pointer, &ignored, &ignored_2, &ignored_3, &ignored_4, &tile_index, &ignored_5);
	source_pointer = data_02574e_ADDRESS;
	tile_offset = 0x80u;
	tile_index = (uint16_t)(0xFFF0u + io_read16(object + 0x50u));
	load_map_block_no_base(tile_offset, source_pointer, &ignored, &ignored_2, &ignored_3, &ignored_4, &tile_index, &ignored_5);
	source_pointer = data_025762_ADDRESS;
	tile_offset = 0x60u;
	tile_index = (uint16_t)(0x50u + io_read16(object + 0x50u));
	load_map_block_no_base(tile_offset, source_pointer, &ignored, &ignored_2, &ignored_3, &ignored_4, &tile_index, &ignored_5);
	source_pointer = data_025768_ADDRESS;
	tile_offset_3 = 0x20u;
	*p_tile_offset = (uint16_t)(0xFFD0u + io_read16(object + 0x50u));
	load_map_block_with_source(source_pointer, &ignored_6, p_column_count, p_row_count, p_copy_flags, p_table_index, p_tile_offset, &tile_offset_3, p_source_data_pointer);
	io_write8(object + 0x82u, io_read8(object + 0x82u) & 0x7Fu);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write8(object + 0x74u, 0x20u);
}

/* When the countdown reaches one, loads five map blocks from their tables at offsets from the scroll
   position, clears a flag, steps the object, and resets the countdown. */
void load_stage_map_blocks(uint32_t object, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_table_index, uint32_t *p_tile_offset, uint32_t *p_source_data_pointer)
{
	uint8_t tile_offset = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, source_pointer = 0, tile_index = 0, tile_offset_3 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x74u);
	io_write8(object + 0x74u, t1 - 1u);
	if (t1 != 1u)
		return;
	source_pointer = data_025804_ADDRESS;
	tile_offset = 0xA0u;
	tile_index = (uint16_t)(0xFFD0u + io_read16(object + 0x50u));
	load_map_block_no_base(tile_offset, source_pointer, &ignored, &ignored_2, &ignored_3, &ignored_4, &tile_index, &ignored_5);
	source_pointer = data_02580c_ADDRESS;
	tile_offset = 0x80u;
	tile_index = (uint16_t)(0xFFF0u + io_read16(object + 0x50u));
	load_map_block_no_base(tile_offset, source_pointer, &ignored, &ignored_2, &ignored_3, &ignored_4, &tile_index, &ignored_5);
	source_pointer = data_025814_ADDRESS;
	tile_offset = 0x80u;
	tile_index = (uint16_t)(0x10u + io_read16(object + 0x50u));
	load_map_block_no_base(tile_offset, source_pointer, &ignored, &ignored_2, &ignored_3, &ignored_4, &tile_index, &ignored_5);
	source_pointer = data_025822_ADDRESS;
	tile_offset = 0x80u;
	tile_index = (uint16_t)(0x50u + io_read16(object + 0x50u));
	load_map_block_no_base(tile_offset, source_pointer, &ignored, &ignored_2, &ignored_3, &ignored_4, &tile_index, &ignored_5);
	source_pointer = data_025826_ADDRESS;
	tile_offset_3 = 0x20u;
	*p_tile_offset = (uint16_t)(0xFFD0u + io_read16(object + 0x50u));
	load_map_block_with_source(source_pointer, &ignored_6, p_column_count, p_row_count, p_copy_flags, p_table_index, p_tile_offset, &tile_offset_3, p_source_data_pointer);
	io_write8(object + 0x82u, io_read8(object + 0x82u) & 0x7Fu);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write8(object + 0x74u, 0x20u);
}

/* Decrements the object's timer byte at offset 0x74 and clears its enemy slot table when the timer
   reaches zero. */
void clear_enemy_slot_on_expiry(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x74u);
	io_write8(object + 0x74u, t1 - 1u);
	if (t1 == 1u)
		clear_enemy_slot_table(object);
}

/* Dispatches a part scenery object step, loading part records or clearing hidden enemies, then checks
   the object against the group bounds. */
uint32_t part_scenery_step_handler(uint32_t result, uint16_t step, uint32_t object)
{
	uint32_t bounds = 0;

	switch ((uint32_t)(int16_t)step)
	{
	case 0:
		result = load_part_records(object);
		break;
	case 4:
		clear_enemy_position_if_hidden(object);
		break;
	}
	bounds = box_01449e_ADDRESS;
	check_group_bounds(object, bounds);
	return result;
}

/* Dispatches a type-minus-97 scenery object step, loading its parts or clearing hidden enemies, then
   checks the object against the group bounds. */
uint32_t type_minus_97_step_handler(uint32_t result, uint16_t step, uint32_t object)
{
	uint32_t bounds = 0;

	switch ((uint32_t)(int16_t)step)
	{
	case 0:
		result = spawn_type_minus_97_parts(object);
		break;
	case 4:
		clear_enemy_position_if_hidden(object);
		break;
	}
	bounds = box_01449e_ADDRESS;
	check_group_bounds(object, bounds);
	return result;
}

/* Loads object data from the part records table into the object and marks the scenery wave complete. */
uint32_t load_part_records(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	data_pointer = part_records_0258d2_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	spawn_scenery_wave_complete(object);
	return d4;
}

/* Loads object data from the type-minus-97 parts table, sets a flag from the global value, and marks the
   scenery wave complete. */
uint32_t spawn_type_minus_97_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	data_pointer = type_minus_97_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x61u, io_read8(object + 0x61u) | unk_1061AA);
	spawn_scenery_wave_complete(object);
	return d4;
}

/* Sets the entity's state byte to twelve, increments its wave counter, plays sound three, and resets the
   wave timer if it has expired. */
void spawn_scenery_wave_complete(uint32_t entity)
{
	uint8_t sound_byte = 0;

	io_write32(entity + 0x4Cu, 0x309CCu);
	io_write8(entity + 6u, 0x40u);
	io_write8(entity + 0x86u, 0x40u);
	unk_105801 = 0x20u;
	io_write8(entity + 0x31u, io_read8(entity + 0x31u) + 1u);
	sound_byte = 3u;
	queue_or_play_sound(sound_byte, 0u);
	if ((int8_t)unk_10619D >= 0)
	{
		unk_10619D = 0x30u;
		unk_106184 = 1u;
	}
}

/* Clears the enemy's position, speed, and related fields when its hidden flag is set, effectively
   removing it from play. */
void clear_enemy_position_if_hidden(uint32_t enemy)
{
	if ((io_read8(enemy + 0x16u) & 4u) != 0u)
	{
		io_write16(enemy, 0u);
		io_write16(enemy + 2u, 0u);
		io_write16(enemy + 0x60u, 0u);
		io_write16(enemy + 6u, 0u);
		io_write16(enemy + 0x22u, 0u);
	}
}

/* Dispatches the scenery object's state to spawn_scenery_state_one or to an empty handler, returning the
   result. */
uint32_t scenery_state_handler_one(uint32_t return_value, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_02591a, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_scenery_state_one_ADDRESS:
		return spawn_scenery_state_one(object);
	case placeholder_empty_a_ADDRESS:
		placeholder_empty_a();
		return return_value;
	case placeholder_empty_b_ADDRESS:
		placeholder_empty_b();
		return return_value;
	case placeholder_empty_c_ADDRESS:
		placeholder_empty_c();
		return return_value;
	}
	unreachable();
}

/* Looks up the state handler for the scenery object and spawns the type-minus-26 variant, then checks
   whether it has left the screen bounds. */
uint32_t handle_scenery_spawn_state(uint32_t result, uint16_t state, uint32_t object)
{
	uint32_t bounds = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_025932, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_type_minus_26_part2_ADDRESS:
		result = spawn_type_minus_26_part2(object);
		break;
	case placeholder_empty_a_ADDRESS:
		placeholder_empty_a();
		break;
	case placeholder_empty_b_ADDRESS:
		placeholder_empty_b();
		break;
	case placeholder_empty_c_ADDRESS:
		placeholder_empty_c();
		break;
	}
	bounds = box_025944_ADDRESS;
	check_group_bounds(object, bounds);
	return result;
}

/* Dispatches the scenery object's state to spawn_scenery_state_three or to an empty handler, returning
   the result. */
uint32_t scenery_state_handler_three(uint32_t return_value, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_025966, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_scenery_state_three_ADDRESS:
		return spawn_scenery_state_three(object);
	case placeholder_empty_a_ADDRESS:
		placeholder_empty_a();
		return return_value;
	case placeholder_empty_b_ADDRESS:
		placeholder_empty_b();
		return return_value;
	case placeholder_empty_c_ADDRESS:
		placeholder_empty_c();
		return return_value;
	}
	unreachable();
}

/* Dispatches the scenery object to its state handler, spawning the type-minus-26 variant for the first
   state and returning the result. */
uint32_t dispatch_scenery_state(uint32_t result, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_025982, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_animated_type_minus_26_ADDRESS:
		return spawn_animated_type_minus_26(object);
	case placeholder_empty_a_ADDRESS:
		placeholder_empty_a();
		return result;
	case placeholder_empty_b_ADDRESS:
		placeholder_empty_b();
		return result;
	case placeholder_empty_c_ADDRESS:
		placeholder_empty_c();
		return result;
	}
	unreachable();
}

/* Sets the scenery object's state field to one and spawns it as a type-minus-26 object. */
uint32_t spawn_scenery_state_one(uint32_t object)
{
	io_write8(object + 0x42u, 1u);
	return spawn_static_type_minus_26(object);
}

/* Spawns a type-minus-26 object variant by loading its parts from a table, setting its animation and
   scroll values, and incrementing the object count. */
uint32_t spawn_type_minus_26_part2(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 0x42u, 2u);
	io_write8(object + 0x43u, 0x4Du);
	io_write8(object + 0x13u, 1u);
	io_write32(object + 0x4Cu, 0x3AB8Au);
	data_pointer = type_minus_26_parts_2_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 0xF4u, 0x384u);
	return d4;
}

/* Sets the scenery object's state field to three and spawns it as a type-minus-26 object. */
uint32_t spawn_scenery_state_three(uint32_t object)
{
	io_write8(object + 0x42u, 3u);
	return spawn_static_type_minus_26(object);
}

/* Spawns a type-minus-26 object by loading its parts from a table, setting its animation and scroll
   values, and incrementing the object count. */
uint32_t spawn_static_type_minus_26(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 0x43u, 0x4Du);
	io_write8(object + 0x13u, 1u);
	io_write32(object + 0x4Cu, 0x3AB8Au);
	data_pointer = type_minus_26_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 0xF4u, 0x384u);
	return d4;
}

/* Spawns a type-minus-26 enemy by loading its data from the parts table, sets its animation, and
   advances the object's state. */
uint32_t spawn_animated_type_minus_26(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 0x43u, 0x4Cu);
	io_write8(object + 0x13u, 2u);
	io_write32(object + 0x4Cu, 0x3AB8Au);
	data_pointer = type_minus_26_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 0xF4u, 0x384u);
	return d4;
}

/* Empty function that does nothing. */
void placeholder_empty_a(void)
{
}

/* Empty function that does nothing. */
void placeholder_empty_b(void)
{
}

/* Empty function that does nothing. */
void placeholder_empty_c(void)
{
}

/* Copies the byte at offset 0x43 of the source object to offset 0x6C of the destination object. */
void stream_handler_025a44(uint32_t source_object, uint32_t destination_object)
{
	io_write8(destination_object + 0x6Cu, io_read8(source_object + 0x43u));
}

/* Plays sound twenty with the given data, then clears the object's spawn byte at offset 0x6C through
   stream_handler_025a5a. */
void stream_handler_025a4c(uint32_t object, uint32_t *p_data, uint32_t *p_sound_number)
{
	uint32_t sound_number = *p_sound_number;
	uint8_t sound_byte = 0;
	uint32_t a6 = 0;

	sound_byte = 0x14u;
	*p_data = sound_number;
	queue_or_play_sound(sound_byte, sound_number);
	a6 = *p_data;
	stream_handler_025a5a(object);
	*p_sound_number = a6;
}

/* Clears the byte at offset 0x6C of the destination object to zero. */
void stream_handler_025a5a(uint32_t destination_object)
{
	io_write8(destination_object + 0x6Cu, 0u);
}

/* Dispatches a scenery variant's state to the matching handler, such as spawning, checking train-car
   ground, or incrementing its timer. */
void run_scenery_b28_state_handler(uint32_t tile_number, uint16_t state_index, uint32_t object, uint32_t *p_result, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_target_slot)
{
	switch ((uint32_t)(int16_t)state_index)
	{
	case 0:
		*p_result = spawn_scenery_variant_b28(object);
		break;
	case 4:
		check_train_car_ground(tile_number, object, p_result, p_tile_line, p_y_distance, p_target_slot);
		break;
	case 8:
		advance_b28_timer(object);
		break;
	case 12:
		clear_object_group_state();
		break;
	}
}

/* Dispatches a scenery variant's state to the matching handler, such as spawning, checking train-car
   ground, or incrementing its timer. */
void run_scenery_94_state_handler(uint32_t tile_number, uint16_t state_index, uint32_t object, uint32_t *p_result, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_target_slot)
{
	switch ((uint32_t)(int16_t)state_index)
	{
	case 0:
		*p_result = spawn_scenery_variant_94(object);
		break;
	case 4:
		check_train_car_ground(tile_number, object, p_result, p_tile_line, p_y_distance, p_target_slot);
		break;
	case 8:
		advance_b28_timer(object);
		break;
	case 12:
		clear_object_group_state();
		break;
	}
}

/* Dispatches a type-minus-94 object's state to the matching handler, such as spawning, checking
   train-car ground, or incrementing its timer. */
void run_type_minus_94_state_handler(uint32_t tile_number, uint16_t state_index, uint32_t object, uint32_t *p_result, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_target_slot)
{
	switch ((uint32_t)(int16_t)state_index)
	{
	case 0:
		*p_result = spawn_type_minus_94(object);
		break;
	case 4:
		check_train_car_ground(tile_number, object, p_result, p_tile_line, p_y_distance, p_target_slot);
		break;
	case 8:
		advance_b28_timer(object);
		break;
	case 12:
		clear_object_group_state();
		break;
	}
}

/* Spawns a type-minus-26 scenery variant using the part records table. */
uint32_t spawn_scenery_variant_b28(uint32_t object)
{
	uint32_t parts_table = 0;

	parts_table = part_records_025b28_ADDRESS;
	return spawn_type_minus_26_variant(object, parts_table);
}

/* Spawns a type-minus-26 scenery variant using the parts table for type minus 94. */
uint32_t spawn_scenery_variant_94(uint32_t object)
{
	uint32_t parts_table = 0;

	parts_table = type_minus_94_parts_ADDRESS;
	return spawn_type_minus_26_variant(object, parts_table);
}

/* Spawns a type-minus-26 enemy variant using the given parts table, sets its velocity and scroll offset,
   and advances the object's state. */
uint32_t spawn_type_minus_26_variant(uint32_t object, uint32_t parts_table)
{
	uint32_t d4 = 0, ignored = 0;

	load_object_data_from_table(object, &d4, &ignored, &parts_table);
	io_write32(object + 0x4Cu, 0x3AB8Au);
	io_write8(object + 6u, 0x40u);
	io_write16(object + 0x78u, 0xFF80u);
	io_write16(object + 0x7Cu, 0x300u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x7Eu, 0xFFC0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Spawns a type-minus-94 enemy by loading its data from the parts table, sets its velocity and scroll
   offset, and advances the object's state. */
uint32_t spawn_type_minus_94(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	data_pointer = type_minus_94_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write32(object + 0x4Cu, 0x3AB8Au);
	io_write8(object + 6u, 0x40u);
	io_write16(object + 0x78u, 0xFF00u);
	io_write16(object + 0x7Cu, 0x380u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x7Eu, 0xFFC0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Clamps the object's y position, checks for ground or sprite collision, and when the edge condition is
   met resets the object's speed and flags and plays a sound. */
void check_train_car_ground(uint32_t tile_number, uint32_t object, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint8_t sound_byte = 0;
	uint32_t y_position = 0;
	uint16_t t1 = 0, t2 = 0;

	if (io_read16(object + 0x7Cu) == 0u)
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	clamp_object_y_position(object);
	*p_x_position = 0u;
	r82 = 0u;
	r84 = 0u;
	y_position = 0xFFF7u;
	check_sprite_collision(tile_number, object, 0u, p_tile_line, p_y_distance, p_x_position, &y_position, p_target_slot, &carry, &extend);
	r76 = *p_tile_line;
	if (carry)
	{
		if ((io_read8(object + 3u) & 0x20u) == 0u)
		{
			t1 = r76 & 0x800u;
			r76 = t1;
			if (t1 == 0u)
			{
				io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
				io_write16(object + 0x7Au, 0u);
				io_write16(object + 0x78u, 0u);
				io_write16(object + 0x7Eu, 0u);
				io_write16(object + 0x7Cu, 0u);
				io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
				io_write8(object + 2u, io_read8(object + 2u) & 0x7Fu);
				io_write8(object + 0x82u, io_read8(object + 0x82u) & 0x7Fu);
				io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
				sound_byte = 0x15u;
				queue_or_play_sound(sound_byte, 0u);
			}
		}
		else
		{
			t2 = r76 & 0x800u;
			r76 = t2;
			if (t2 != 0u)
			{
				io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
				io_write16(object + 0x7Au, 0u);
				io_write16(object + 0x78u, 0u);
				io_write16(object + 0x7Eu, 0u);
				io_write16(object + 0x7Cu, 0u);
				io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
				io_write8(object + 2u, io_read8(object + 2u) & 0x7Fu);
				io_write8(object + 0x82u, io_read8(object + 0x82u) & 0x7Fu);
				io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
				sound_byte = 0x15u;
				queue_or_play_sound(sound_byte, 0u);
			}
		}
	}
}

/* Increments the byte at offset 0x31 of the object when bit 2 of the byte at offset 0x16 is set. */
void advance_b28_timer(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
}

/* Empty function; does nothing when called. */
void clear_object_group_state(void)
{
}

/* Dispatches the scenery object's state through the type 1 handler table, setting up the scenery or
   clearing its slot when it scrolls off screen. */
void dispatch_scenery_type_1_state(uint32_t tile_number, uint16_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_025bc6, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case setup_scenery_type_1_ADDRESS:
		setup_scenery_type_1(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case clear_slot_table_if_offscreen_ADDRESS:
		clear_slot_table_if_offscreen(object);
		break;
	}
}

/* Dispatches the scenery object's state through the type 2 handler table, setting up the scenery or
   clearing its slot when it scrolls off screen. */
void dispatch_scenery_type_2_state(uint32_t tile_number, uint16_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_025bde, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case setup_scenery_type_2_ADDRESS:
		setup_scenery_type_2(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case clear_slot_table_if_offscreen_ADDRESS:
		clear_slot_table_if_offscreen(object);
		break;
	}
}

/* Dispatches the object's state to set up scenery type 3 or to clear the slot table when the object is
   offscreen. */
void run_scenery_type_3_states(uint32_t tile_number, uint16_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_025bf6, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case setup_scenery_type_3_ADDRESS:
		setup_scenery_type_3(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case clear_slot_table_if_offscreen_ADDRESS:
		clear_slot_table_if_offscreen(object);
		break;
	}
}

/* Dispatches the object's state to set up scenery type 4 or to clear the slot table when the object is
   offscreen. */
void run_scenery_type_4_states(uint32_t tile_number, uint16_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_025c0e, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case setup_scenery_type_4_ADDRESS:
		setup_scenery_type_4(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case clear_slot_table_if_offscreen_ADDRESS:
		clear_slot_table_if_offscreen(object);
		break;
	}
}

/* Dispatches the object's state to set up scenery type 5 or to clear the slot table when the object is
   offscreen. */
void run_scenery_type_5_states(uint32_t tile_number, uint16_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_025c26, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case setup_scenery_type_5_ADDRESS:
		setup_scenery_type_5(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case clear_slot_table_if_offscreen_ADDRESS:
		clear_slot_table_if_offscreen(object);
		break;
	}
}

/* Dispatches the object's state to set up scenery type 6 or to clear the slot table when the object is
   offscreen. */
void run_scenery_type_6_states(uint32_t tile_number, uint16_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_025c3e, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case setup_scenery_type_6_ADDRESS:
		setup_scenery_type_6(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case clear_slot_table_if_offscreen_ADDRESS:
		clear_slot_table_if_offscreen(object);
		break;
	}
}

/* Dispatches the object's state to set up a generic scenery object or to clear the slot table when it is
   offscreen. */
void run_generic_object_states(uint32_t tile_number, uint16_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_025c56, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case setup_generic_object_ADDRESS:
		setup_generic_object(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case clear_slot_table_if_offscreen_ADDRESS:
		clear_slot_table_if_offscreen(object);
		break;
	}
}

/* Sets up a scenery object of type 1, loads its part data from the table, and updates its collision
   state. */
void setup_scenery_type_1(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_pointer = 0, ignored = 0;

	io_write8(object + 0x13u, 1u);
	io_write8(object + 0xFu, 0x20u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write32(object + 0x4Cu, 0x38F64u);
	data_pointer = part_records_025cfe_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_pointer);
	update_scenery_collision_state(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Sets up a scenery object of type 2, loads its part data from the table, and updates its collision
   state. */
void setup_scenery_type_2(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_pointer = 0, ignored = 0;

	io_write8(object + 0x13u, 2u);
	io_write8(object + 0xFu, 0x1Cu);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write32(object + 0x4Cu, 0x38F64u);
	data_pointer = part_records_025cfe_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_pointer);
	update_scenery_collision_state(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Sets up a scenery object of type 3, loads its part data from the table, and updates its collision
   state. */
void setup_scenery_type_3(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_pointer = 0, ignored = 0;

	io_write8(object + 0x13u, 3u);
	io_write8(object + 0xFu, 0x18u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write32(object + 0x4Cu, 0x38F64u);
	data_pointer = part_records_025cfe_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_pointer);
	update_scenery_collision_state(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Sets up a scenery object of type 4, loads its part data from the table, and updates its collision
   state. */
void setup_scenery_type_4(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_pointer = 0, ignored = 0;

	io_write8(object + 0x13u, 4u);
	io_write8(object + 0xFu, 0x14u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write32(object + 0x4Cu, 0x38F64u);
	data_pointer = part_records_025cfe_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_pointer);
	update_scenery_collision_state(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Sets up a scenery object of type 5, loads its part data from the table, and updates its collision
   state. */
void setup_scenery_type_5(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_pointer = 0, ignored = 0;

	io_write8(object + 0x13u, 5u);
	io_write8(object + 0xFu, 0x10u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write32(object + 0x4Cu, 0x38F64u);
	data_pointer = part_records_025cfe_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_pointer);
	update_scenery_collision_state(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Sets up a scenery object of type 6, loads its part data from the table, and updates its collision
   state. */
void setup_scenery_type_6(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_pointer = 0, ignored = 0;

	io_write8(object + 0x13u, 6u);
	io_write8(object + 0xFu, 0x24u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write32(object + 0x4Cu, 0x38F64u);
	data_pointer = part_records_025cfe_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_pointer);
	update_scenery_collision_state(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Loads object data from a scenery table, sets the object's state and animation counter, and updates its
   map collision. */
void setup_generic_object(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_pointer = 0, ignored = 0;

	io_write8(object + 0x13u, 7u);
	io_write8(object + 0xFu, 0x28u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write32(object + 0x4Cu, 0x38F64u);
	data_pointer = part_records_025cfe_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_pointer);
	update_scenery_collision_state(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Resets the y position and a register, checks map collision and updates the animation flags, then sets
   the object's facing byte based on its direction flag. */
void update_scenery_collision_state(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint8_t d0 = 0;
	uint32_t sprite_flags = 0;

	*p_y_position = 0u;
	r82 = 0u;
	r84 = 0u;
	sprite_flags = 0xFFDCu;
	update_map_collision_animations(tile_number, object, p_collision_tile, p_y_distance, p_y_position, &sprite_flags, p_target_slot);
	d0 = 0x10u;
	if ((io_read8(object + 3u) & 0x20u) == 0u)
		d0 = 0x40u;
	io_write8(object + 6u, d0);
}

/* Clears the enemy slot table when the object's scroll offset has moved it past the left edge of the
   screen. */
void clear_slot_table_if_offscreen(uint32_t object)
{
	if ((int16_t)(io_read16(object + 0x50u) + 0x10u) < 0)
		clear_enemy_slot_table(object);
}

/* Increments the object's timer at offset 0x71 only when its state byte at offset 0x31 equals 3. */
void advance_object_timer(uint32_t object)
{
	if (io_read8(object + 0x31u) == 3u)
		io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
}

/* Counts down the object's timer at offset 0x74; when it reaches zero it resets the timer to twelve and
   advances the counter at offset 0x71. */
void count_down_object_repeat_timer(uint32_t object)
{
	uint8_t t1 = 0;

	if (io_read8(object + 0x74u) == 0u)
	{
		io_write8(object + 0x74u, 0xCu);
		return;
	}
	t1 = io_read8(object + 0x74u);
	io_write8(object + 0x74u, t1 - 1u);
	if (t1 == 1u)
		io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
}

/* Unused: Decreases the object's word value at offset 0x50 by eighty, increments the byte at offset
   0x71, and sets a global flag. */
void unreached_025e00(uint32_t object)
{
	mem_write16(object + 0x50u, mem_read16(object + 0x50u) - 0x50u);
	mem_write8(object + 0x71u, mem_read8(object + 0x71u) + 1u);
	unk_105804 |= 1u;
}

/* Dispatches the scenery object's state to rider init, facing, scroll, or motion handlers, then checks
   group bounds. */
void dispatch_scenery_state_table(uint32_t tile_number, uint16_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t bounds = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_025e1a, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case init_rider_object_ADDRESS:
		init_rider_object(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case update_rider_facing_and_land_ADDRESS:
		update_rider_facing_and_land(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case advance_scenery_state_after_delay_ADDRESS:
		advance_scenery_state_after_delay(object);
		break;
	case update_object_scroll_motion_ADDRESS:
		update_object_scroll_motion(object);
		break;
	case update_scenery_scroll_state_ADDRESS:
		update_scenery_scroll_state(object);
		break;
	}
	bounds = box_025e2c_ADDRESS;
	check_group_bounds(object, bounds);
}

/* Copies the palette from the stored record and fills the screen tile background with the loaded palette
   colours. */
void load_palette_and_clear_screen(uint32_t *p_fill_mask, uint32_t *p_record_base)
{
	uint8_t clear_flags = 0;
	uint32_t ignored = 0, ignored_2 = 0, record = 0;

	record = palette_record_06d82c_ADDRESS;
	copy_palette_from_record(record, &ignored, &ignored_2, p_fill_mask);
	clear_flags = 0x81u;
	*p_record_base = fill_screen_tile_background(clear_flags);
	unk_1061AB = 0u;
}

/* Sets two work RAM pointers to the pose table at 0x8000. */
void set_pose_table_pointers(void)
{
	unk_104100 = pose_008000_ADDRESS;
	unk_104104 = pose_008000_ADDRESS;
}

/* Parses a map block command from the picture script at the first command stream address. */
void parse_picture_block_fc(uint32_t *p_map_block_result, uint32_t *p_record_base, uint32_t *p_command_stream)
{
	*p_command_stream = picture_script_06fcb6_ADDRESS;
	parse_map_block_command(p_map_block_result, p_record_base, p_command_stream);
}

/* Parses a map block command from the picture script at the second command stream address. */
void parse_picture_block_fd(uint32_t *p_map_block_result, uint32_t *p_record_base, uint32_t *p_command_stream)
{
	*p_command_stream = picture_script_06fcc0_ADDRESS;
	parse_map_block_command(p_map_block_result, p_record_base, p_command_stream);
}

/* Clears the palette RAM and then parses a map block command from the picture script at the third
   command stream address. */
void clear_and_parse_picture_block(uint32_t *p_map_block_result, uint32_t *p_record_base, uint32_t *p_command_stream)
{
	clear_palette_ram();
	*p_command_stream = picture_script_06fcd2_ADDRESS;
	parse_map_block_command(p_map_block_result, p_record_base, p_command_stream);
}

/* Sets the sprite RAM base and object count, then loads the stage objects from the first batch table. */
void load_first_object_batch(uint32_t *p_speed_result, uint32_t *p_data_pointer)
{
	uint32_t object_table = 0;

	object_table = object_list_070bf0_ADDRESS;
	load_stage_object_batch_setup(object_table, p_speed_result, p_data_pointer);
}

/* Sets the sprite RAM base and object count, then loads the stage objects from the second batch table. */
void load_second_object_batch(uint32_t *p_speed_result, uint32_t *p_data_pointer)
{
	uint32_t object_table = 0;

	object_table = object_list_070c12_ADDRESS;
	load_stage_object_batch_setup(object_table, p_speed_result, p_data_pointer);
}

/* Clears the palette RAM, sets the script pointer to the picture script, and parses the first map block
   command from the stream. */
void load_picture_script_with_palette_clear(uint32_t *p_command_stream, uint32_t *p_record_base, uint32_t *p_script_pointer)
{
	clear_palette_ram();
	*p_script_pointer = picture_script_06fd00_ADDRESS;
	parse_map_block_command(p_command_stream, p_record_base, p_script_pointer);
}

/* Clears the palette, sets the scene flags, parses the map block command from the picture script, then
   loads the stage objects from the third batch table. */
void load_third_object_batch(uint32_t *p_map_block_result, uint32_t *p_speed_result, uint32_t *p_data_pointer)
{
	uint32_t command_stream = 0, ignored = 0, object_table = 0;

	clear_palette_ram();
	unk_10400C = 4u;
	unk_10400D = 0u;
	command_stream = picture_script_06fd1c_ADDRESS;
	parse_map_block_command(p_map_block_result, &ignored, &command_stream);
	object_table = object_list_070c4e_ADDRESS;
	load_stage_object_batch_setup(object_table, p_speed_result, p_data_pointer);
}

/* Clears the palette, sets the scene flags, parses the map block command from the picture script, then
   loads the stage objects from the fourth batch table. */
void load_fourth_object_batch(uint32_t *p_map_block_result, uint32_t *p_speed_result, uint32_t *p_data_pointer)
{
	uint32_t command_stream = 0, ignored = 0, object_table = 0;

	clear_palette_ram();
	unk_10400C = 0x1Eu;
	unk_10400D = 0u;
	command_stream = picture_script_06fd52_ADDRESS;
	parse_map_block_command(p_map_block_result, &ignored, &command_stream);
	object_table = object_list_070cc0_ADDRESS;
	load_stage_object_batch_setup(object_table, p_speed_result, p_data_pointer);
}

/* Sets the script pointer to the picture script and parses the first map block command from the stream. */
void load_picture_script(uint32_t *p_command_stream, uint32_t *p_record_base, uint32_t *p_script_pointer)
{
	*p_script_pointer = picture_script_06fd88_ADDRESS;
	parse_map_block_command(p_command_stream, p_record_base, p_script_pointer);
}

/* Writes a wave value into the buffer at the current pointer and flags the buffer as dirty. */
void queue_scroll_wave_data(uint16_t wave_value)
{
	wave_value += 0x1400u;
	advance_wave_buffer(wave_value);
	unk_1060AC = 1u;
}

/* Unused: Writes a wave value into the buffer at the current pointer and flags the buffer as dirty. */
void unreached_05adce(uint16_t wave_value)
{
	wave_value += 0x1800u;
	advance_wave_buffer(wave_value);
	unk_1060AC = 1u;
}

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

/* Runs the current stage setup step chosen by the phase counter, then updates all active sprite objects. */
void run_stage_setup_step(void)
{
	switch ((uint32_t)(int8_t)unk_10400B)
	{
	case 0:
		setup_bonus_stage();
		break;
	case 1:
		load_stage_palette_on_ready();
		break;
	case 2:
		setup_stage_objects();
		break;
	case 3:
		advance_map_script_step();
		break;
	case 4:
		execute_final_map_command();
		break;
	case 5:
		tick_delay_frame_counter_b();
		break;
	}
	update_active_sprite_objects();
}

/* Resets scroll state, clears sprite RAM, sets tile layer priorities, and advances the wave buffer to
   begin the bonus stage. */
void setup_bonus_stage(void)
{
	uint16_t value = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	unk_106157 = 1u;
	io_write8(TILES_603B00, 0x70u);
	io_write8(TILES_603E00, 0x98u);
	init_scroll_state(&ignored, &ignored_2);
	clear_all_sprite_ram();
	unk_10615C = object_frames_06fc08_ADDRESS;
	unk_104136++;
	value = 7u;
	advance_wave_buffer(value);
	unk_10400B++;
}

/* Loads the stage palette and clears the palette bank when the stage-ready flag is set, then flags the
   display for update. */
void load_stage_palette_on_ready(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	if (unk_104136 == 0u)
	{
		unk_105800 = 0u;
		load_stage_palette();
		clear_palette_bank(&ignored, &ignored_2);
		unk_10400B++;
	}
}

/* Fills a block of tile RAM and loads a batch of stage objects from a list, then increments a stage
   counter. */
void setup_stage_objects(void)
{
	uint32_t ignored = 0, ignored_2 = 0, object_table = 0;

	fill_tile_ram_block();
	object_table = object_list_06fbe0_ADDRESS;
	load_stage_object_batch_setup(object_table, &ignored, &ignored_2);
	unk_10400B++;
	unk_10400D = 0u;
}

/* Fills a block of tile RAM starting at offset 0x1118 with alternating colour bytes in a nested loop. */
void fill_tile_ram_block(void)
{
	uint8_t d0 = 0, d1 = 0;
	uint16_t count = 0, count_2 = 0;
	uint32_t a3 = 0;
	uint16_t t1 = 0, t2 = 0;

	a3 = TILE_RAM + 0x1118u;
	d0 = 0u;
	d1 = 0x31u;
	count = 0x1Bu;
	do
	{
		count_2 = 0x27u;
		do
		{
			io_write8(a3, d0);
			a3++;
			io_write8(a3, d1);
			t1 = count_2 - 1u;
			count_2 = t1;
			a3++;
		} while (t1 != 0xFFFFu);
		a3 += 0x30u;
		t2 = count - 1u;
		count = t2;
	} while (t2 != 0xFFFFu);
}

/* Dispatches sprite scroll actions and, if none are pending, parses the next map block command from the
   picture script to continue the stage sequence. */
void advance_map_script_step(void)
{
	uint32_t carry = 0;
	uint32_t command_stream = 0, ignored = 0, ignored_2 = 0;

	carry = dispatch_sprite_scroll_action();
	if (carry == 0u)
	{
		command_stream = picture_script_0710a6_ADDRESS;
		parse_map_block_command(&ignored, &ignored_2, &command_stream);
		unk_10400B++;
	}
}

/* Executes the next map command and plays a sound effect to signal the end of the stage sequence when no
   further commands remain. */
void execute_final_map_command(void)
{
	uint8_t sound_byte = 0;

	execute_next_map_command();
	if ((uint8_t)unk_105900 == 0u)
	{
		sound_byte = 0x6Au;
		queue_or_play_sound(sound_byte, 0u);
		unk_10400A = 0x96u;
		unk_10400B++;
	}
}
