/**
 *    Name:        stage/setup.c
 *    Description: a stage's set-up: its scenes, scenery and display
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    09-12-2026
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
	switch ((uint32_t)(int8_t)game_scene)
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
	if ((board_inputs & 0x80u) != 0u && game_mode != 3u)
	{
		game_mode = 3u;
		mode_step = 0u;
		mode_timer = 0u;
		game_scene = 0u;
		scene_timer = 0u;
		scene_step = 0u;
		step_timer = 0u;
		scene_substep = 0u;
		substep_timer = 0u;
		scene_subsubstep = 0u;
		subsubstep_timer = 0u;
		scene_minor_step = 0u;
		minor_step_timer = 0u;
		scene_last_step = 0u;
	}
}

/* Dispatches the current wave state to either the plain command dispatch or the masked dispatch,
   depending on the phase byte. */
void dispatch_wave_state_by_phase(void)
{
	switch ((uint8_t)mode_step)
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
	uint32_t wave_buffer_pointer = 0;

	wave_buffer_pointer = job_queue_write;
	mem_write16(wave_buffer_pointer, value);
	wave_buffer_pointer += 2u;
	if (wave_buffer_pointer > 0x1046FFu)
		wave_buffer_pointer = 0x104540u;
	job_queue_write = wave_buffer_pointer;
}

/* Reads sixteen-bit values from the table at the given address and writes each into the wave buffer
   until it hits the end sentinel. */
void load_wave_from_table(uint32_t wave_table)
{
	uint16_t wave_entry = 0;

	for (;;)
	{
		wave_entry = mem_read16(wave_table);
		wave_table += 2u;
		if (wave_entry == 0xFFFFu)
			break;
		advance_wave_buffer(wave_entry);
	}
}

/* Unused: Clears the wave state flag and the wave buffer start, then returns from exception. */
void unreached_002690(void)
{
	test_area_start = 0u;
	exception_pending = 0u;
	return_from_exception();
}

/* Updates wave timers, syncs the trigger byte to the hardware, checks enemy wave triggers, then
   processes up to four wave steps and four score counters based on the active trigger flags. */
void process_wave_triggers(void)
{
	uint8_t counter_index = 0, d0 = 0, output_trigger_flags = 0, wave_index = 0;
	uint32_t accumulator_a = 0, accumulator_b = 0, score_pointer = 0, step_counter = 0, timer_record = 0, unused = 0, value_pointer = 0;

	timer_record = coin_counter_1_on_ADDRESS;
	update_wave_timer(timer_record);
	output_trigger_flags = board_output & ~1u;
	if (coin_counter_1_on != 0u)
		output_trigger_flags |= 1u;
	board_output = output_trigger_flags;
	io_write8(IO_1C0301, output_trigger_flags);
	timer_record = coin_counter_2_on_ADDRESS;
	update_wave_timer(timer_record);
	d0 = board_output & ~2u;
	if (coin_counter_2_on != 0u)
		d0 |= 2u;
	board_output = d0;
	io_write8(IO_1C0301, d0);
	check_enemy_wave_trigger();
	if ((new_coins & 1u) != 0u)
	{
		step_counter = 0x104020u;
		unused = coin_counter_1_on_ADDRESS;
		accumulator_a = p1_credits_ADDRESS;
		accumulator_b = p1_lives_ADDRESS;
		wave_index = 0u;
		update_wave_step(wave_index, step_counter, unused, accumulator_a, accumulator_b);
	}
	if ((new_coins & 2u) != 0u)
	{
		step_counter = 0x104025u;
		unused = coin_counter_1_on_ADDRESS;
		accumulator_a = p2_credits_ADDRESS;
		accumulator_b = p2_lives_ADDRESS;
		wave_index = 1u;
		update_wave_step(wave_index, step_counter, unused, accumulator_a, accumulator_b);
	}
	if ((new_coins & 4u) != 0u)
	{
		step_counter = 0x10402Au;
		unused = coin_counter_1_on_ADDRESS;
		accumulator_a = p3_credits_ADDRESS;
		accumulator_b = p3_lives_ADDRESS;
		wave_index = 2u;
		update_wave_step(wave_index, step_counter, unused, accumulator_a, accumulator_b);
	}
	if ((new_coins & 8u) != 0u)
	{
		step_counter = 0x10402Fu;
		unused = coin_counter_1_on_ADDRESS;
		accumulator_a = p4_credits_ADDRESS;
		accumulator_b = p4_lives_ADDRESS;
		wave_index = 3u;
		update_wave_step(wave_index, step_counter, unused, accumulator_a, accumulator_b);
	}
	if ((new_coins & 0x10u) != 0u)
	{
		score_pointer = p1_credits_ADDRESS;
		value_pointer = p1_lives_ADDRESS;
		counter_index = 0u;
		advance_score_counter(counter_index, score_pointer, value_pointer);
	}
	if ((new_coins & 0x20u) != 0u)
	{
		score_pointer = p2_credits_ADDRESS;
		value_pointer = p2_lives_ADDRESS;
		counter_index = 1u;
		advance_score_counter(counter_index, score_pointer, value_pointer);
	}
	if ((new_coins & 0x40u) != 0u)
	{
		score_pointer = p3_credits_ADDRESS;
		value_pointer = p3_lives_ADDRESS;
		counter_index = 2u;
		advance_score_counter(counter_index, score_pointer, value_pointer);
	}
	if ((new_coins & 0x80u) != 0u)
	{
		score_pointer = p4_credits_ADDRESS;
		value_pointer = p4_lives_ADDRESS;
		counter_index = 3u;
		advance_score_counter(counter_index, score_pointer, value_pointer);
	}
}

/* Decrements a wave timer byte, resets it to a lower value when it expires and a counter is still
   positive, and clears the timer's active flag when it reaches a threshold. */
void update_wave_timer(uint32_t timer_record)
{
	uint8_t countdown = 0;
	uint8_t timer_byte = 0;

	timer_byte = mem_read8(timer_record + 2u);
	countdown = timer_byte;
	if (timer_byte == 0u)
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
		countdown--;
		mem_write8(timer_record + 2u, countdown);
		if (countdown == 0x1Eu)
			mem_write8(timer_record, 0u);
	}
}

/* Computes the combined trigger mask from the enemy states and sends a sound command when a trigger
   fires and the game is not in demo mode. */
void check_enemy_wave_trigger(void)
{
	uint8_t new_coin_mask = 0, value = 0;

	new_coins = 0u;
	if (game_mode != 3u)
	{
		new_coin_mask = ~(coin_inputs_last | coin_inputs_before) & coin_inputs;
		new_coins = new_coin_mask;
		if (new_coin_mask != 0u && game_mode != 3u)
		{
			if (game_on != 0u)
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
	uint8_t d7 = 0, wave_amount = 0;
	uint16_t step_match_offset = 0, wave_table_offset = 0;
	uint8_t accumulator_a_current = 0, accumulator_b_current = 0;

	step_match_offset = 1u;
	wave_table_offset = 2u;
	if (first_credit_extra_coins != 0u && (slots_credited & shl32(1u, (int)(wave_index))) != 0u)
	{
		step_match_offset = 3u;
		wave_table_offset = 4u;
	}
	coin_counter_1_pulses++;
	mem_write8(step_counter, mem_read8(step_counter) + 1u);
	if (mem_read8(step_counter) != mem_read8(step_counter + step_match_offset))
		return;
	if ((players_in_game & shl32(1u, (int)(wave_index))) == 0u)
	{
		credits_this_frame |= shl32(1u, (int)(wave_index));
		d7 = mem_read8(step_counter + wave_table_offset);
		accumulator_a_current = mem_read8(accumulator_a);
		carry = (uint8_t)(d7 + accumulator_a_current) < d7;
		d7 += accumulator_a_current;
		if (carry)
			d7 = 0xFFu;
		mem_write8(accumulator_a, d7);
	}
	else
	{
		wave_amount = (uint8_t)((uint32_t)lives_per_credit * mem_read8(step_counter + wave_table_offset));
		accumulator_b_current = mem_read8(accumulator_b);
		carry = (uint8_t)(wave_amount + accumulator_b_current) < (uint8_t)wave_amount;
		wave_amount += accumulator_b_current;
		if (carry)
			wave_amount = 0xFFu;
		mem_write8(accumulator_b, wave_amount);
	}
	mem_write8(step_counter, 0u);
	slots_credited |= shl32(1u, (int)(wave_index));
}

/* Increments a score digit at the given pointer, or adds a value from another pointer, depending on
   which flag bit is set for the counter index. */
void advance_score_counter(uint8_t counter_index, uint32_t score_pointer, uint32_t value_pointer)
{
	uint32_t carry = 0;
	uint8_t counter_total = 0, d7 = 0;
	uint8_t counter_increment = 0;

	if ((players_in_game & shl32(1u, (int)(counter_index))) == 0u)
	{
		credits_this_frame |= shl32(1u, (int)(counter_index));
		d7 = mem_read8(score_pointer);
		carry = (uint8_t)(d7 + 1u) < d7;
		d7++;
		if (carry)
			d7 = 0xFFu;
		mem_write8(score_pointer, d7);
	}
	else
	{
		counter_total = lives_per_credit;
		counter_increment = mem_read8(value_pointer);
		carry = (uint8_t)(counter_total + counter_increment) < counter_total;
		counter_total += counter_increment;
		if (carry)
			counter_total = 0xFFu;
		mem_write8(value_pointer, counter_total);
	}
	slots_credited |= shl32(1u, (int)(counter_index));
}

/* Resets the score display counters to zero and advances the low byte of the main counter. */
void reset_score_display(void)
{
	mode_step = (mode_step & 0xFF00u) | ((uint8_t)mode_step + 1u & 0xFFu);
	game_scene = 0u;
	scene_step = 0u;
	scene_substep = 0u;
}

/* Dispatches the wave display step, loading the stage data or advancing to the next wave sub-step. */
void dispatch_wave_display_step(void)
{
	switch ((uint32_t)(int8_t)game_scene)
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
	switch ((uint32_t)(int8_t)scene_step)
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

	if (jobs_pending != 0u)
		return;
	clear_all_display_ram();
	jobs_pending++;
	value = 7u;
	advance_wave_buffer(value);
	scene_step++;
	sound_byte = 0u;
	play_sound_if_enabled(sound_byte, 0u);
}

/* Resets the layer priorities, scroll state and step counters when the wave playback counter is zero, or
   advances the step counter if enemies are still active. */
void reset_layer_priority_on_wave_done(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	if (jobs_pending != 0u)
		return;
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x25u);
	io_write8(PRIORITY_5C070B, 0x26u);
	board_output &= 0xFu;
	io_write8(IO_1C0301, board_output);
	init_scroll_state(&ignored, &ignored_2);
	set_scroll_direction();
	if ((p1_credits | p2_credits | p3_credits | p4_credits | free_play) == 0u)
	{
		mode_step = (mode_step & 0xFF00u) | ((uint8_t)mode_step + 1u & 0xFFu);
		game_scene = 0u;
		scene_step = 0u;
		return;
	}
	game_scene++;
	scene_step = 0u;
}

/* Increments the display step, loads the stage palette from its record, builds the palette lookup table,
   clears sprite RAM, and loads the wave table into the wave buffer. */
void load_stage_display_data(void)
{
	uint32_t entry_list = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, record = 0, wave_table = 0;

	game_scene++;
	scene_step = 0u;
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
	switch ((uint32_t)(int8_t)scene_step)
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

	if ((p1_credits | free_play) != 0u)
	{
		source_table = sprite_list_002b66_ADDRESS;
		dest_address = 0x180000u;
		write_sprite_table_entries(dest_address, source_table);
	}
	if ((p2_credits | free_play) != 0u)
	{
		source_table = sprite_list_002b84_ADDRESS;
		dest_address = SPRITE_RAM + 0x100u;
		write_sprite_table_entries(dest_address, source_table);
	}
	if ((p3_credits | free_play) != 0u)
	{
		source_table = sprite_list_002ba2_ADDRESS;
		dest_address = SPRITE_RAM + 0x200u;
		write_sprite_table_entries(dest_address, source_table);
	}
	if ((p4_credits | free_play) != 0u)
	{
		source_table = sprite_list_002bc0_ADDRESS;
		dest_address = SPRITE_RAM + 0x300u;
		write_sprite_table_entries(dest_address, source_table);
	}
	if (region_variant == 0u)
	{
		wave_table = queued_words_002c94_ADDRESS;
		load_wave_from_table(wave_table);
	}
	mode_timer = 0xEu;
	scene_timer = 0u;
	scene_step++;
}

/* Decrements a countdown timer when the display is active, otherwise processes the display list, fills
   sprite RAM with zeros, and advances the display page counter each time the timer expires. */
void update_score_display_timer(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t mode_timer_snapshot = 0;

	if (credits_this_frame != 0u)
	{
		scene_step--;
		return;
	}
	process_display_list(0u);
	draw_third_score_digit_row(&ignored, &ignored_2, &ignored_3, &ignored_4);
	if ((vblank_count & 0x3Fu) == 0u)
	{
		mode_timer_snapshot = mode_timer;
		mode_timer = mode_timer_snapshot - 1u;
		if (mode_timer_snapshot == 1u)
		{
			fill_sprite_ram_zeros();
			mode_step = (mode_step & 0xFF00u) | ((uint8_t)mode_step + 1u & 0xFFu);
			game_scene = 0u;
			scene_step = 0u;
		}
	}
}

/* Clears the score display fields, writes a masked value to the sound command register, and resets the
   main counter. */
void clear_score_and_sound(void)
{
	uint8_t masked_output = 0;

	masked_output = board_output & 0x8Fu;
	board_output = masked_output;
	io_write8(IO_1C0301, masked_output);
	game_scene = 0u;
	scene_step = 0u;
	scene_substep = 0u;
	scene_subsubstep = 0u;
	mode_step = (mode_step & 0xFF00u) | 0x1u;
}

/* Increments the score display sub-counter when the score is active, or clears the score and sound when
   the score is being reset. */
void advance_score_display_counter(void)
{
	if (credits_this_frame != 0u)
	{
		clear_score_and_sound();
		return;
	}
	mode_step = (mode_step & 0xFF00u) | ((uint8_t)mode_step + 1u & 0xFFu);
	game_scene = 0u;
	scene_step = 0u;
}

/* Checks the score-entry state: clears the score display and sound when the reset flag is set, otherwise
   resets the score state variables or dispatches the current state. */
void reset_score_state_if_needed(void)
{
	if (credits_this_frame != 0u)
	{
		clear_score_and_sound();
		return;
	}
	if (demo_recording == 0u)
	{
		switch ((uint32_t)(int8_t)game_scene)
		{
		case 0:
			dispatch_score_state();
			break;
		}
		return;
	}
	mode_step = (mode_step & 0xFF00u) | 0x5u;
	game_scene = 0u;
	scene_step = 0u;
	scene_substep = 0u;
	scene_subsubstep = 0u;
	scene_minor_step = 0u;
	scene_last_step = 0u;
}

/* Dispatches the current score state from the state variable, then clears the score entry counters. */
void dispatch_score_state(void)
{
	switch ((uint32_t)(int8_t)scene_step)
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
	if (boss_encounter_state == 0u)
	{
		mode_step = (mode_step & 0xFF00u) | ((uint8_t)mode_step + 1u & 0xFFu);
		game_scene = 0u;
		scene_step = 0u;
		scene_substep = 0u;
		scene_subsubstep = 0u;
		scene_minor_step = 0u;
		scene_last_step = 0u;
	}
}

/* Dispatches the wave screen state, clearing score and sound when the score flag is set. */
void dispatch_wave_screen_state(void)
{
	if (credits_this_frame != 0u)
	{
		clear_score_and_sound();
		return;
	}
	switch ((uint32_t)(int8_t)game_scene)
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

	game_scene++;
	jobs_pending++;
	value = 7u;
	advance_wave_buffer(value);
	clear_all_display_ram();
}

/* When the display sequence is idle, resets the scroll state and priority register, loads the stage
   palette, clears sprite RAM, and zeroes the display counters. */
void init_display_if_idle(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, record = 0;

	if (jobs_pending == 0u)
	{
		board_output &= 0xFu;
		io_write8(IO_1C0301, board_output);
		init_scroll_state(&ignored, &ignored_2);
		record = palette_record_00dde0_ADDRESS;
		copy_palette_from_record(record, &ignored_3, &ignored_4, &ignored_5);
		clear_sprite_ram_pattern();
		game_scene++;
		scene_timer = 0u;
		scene_step = 0u;
	}
}

/* Steps the wave animation sequence by processing the display list and advancing through the sprite,
   star position, star scale and palette initialisation phases. */
void step_wave_animation(void)
{
	process_display_list(0u);
	if (region_variant != 0u)
	{
		mode_timer = 1u;
		game_scene++;
		return;
	}
	switch ((uint32_t)(int8_t)scene_step)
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
	uint8_t current_timer = 0;

	process_display_list(0u);
	current_timer = mode_timer;
	mode_timer = current_timer - 1u;
	if (current_timer != 1u)
		return;
	game_scene++;
	jobs_pending++;
	value = 7u;
	advance_wave_buffer(value);
	clear_all_display_ram();
}

/* Increments the score display sub-counter and resets the scroll state and counters when the scroll
   reset flag is not set. */
void reset_score_scroll_state(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	if (jobs_pending != 0u)
		return;
	mode_step = (mode_step & 0xFF00u) | ((uint8_t)mode_step + 1u & 0xFFu);
	game_scene = 0u;
	scene_step = 0u;
	scene_substep = 0u;
	init_scroll_state(&ignored, &ignored_2);
}

/* Loads a sprite table into the sprite RAM buffer from a fixed list and increments the wave frame
   counter. */
void load_wave_sprite_table(void)
{
	uint32_t source_table = 0;

	source_table = sprite_list_002f2e_ADDRESS;
	load_sprite_table_to_buffer(source_table);
	scene_step++;
}

/* Moves two star sprites apart horizontally by two pixels each frame, and advances a frame counter when
   one reaches its position. */
void update_star_sprite_position(void)
{
	OBJECT(SPRITE_RAM)->sprite_x -= 2u;
	OBJECT(SPRITE_RAM + 0x80u)->sprite_x += 2u;
	if (OBJECT(SPRITE_RAM)->sprite_x == 0x80u)
	{
		scene_step++;
		scene_timer = 0u;
	}
}

/* Animates two star sprites by scaling them from lookup tables based on a frame counter, advancing the
   counter each frame. */
void animate_star_scale(void)
{
	uint16_t d7 = 0, frame_index = 0, scale_index_x = 0, scale_step_x = 0, scale_step_y = 0, star_x_offset = 0, star_y_offset = 0;

	frame_index = (uint16_t)((uint32_t)scene_timer << 1);
	scale_step_x = scale_steps_003012[frame_index / 2u];
	star_x_offset = (uint16_t)(((int16_t)scale_step_x * 0x40u) >> 5);
	scale_step_y = scale_steps_003042[frame_index / 2u];
	star_y_offset = (uint16_t)(((int16_t)scale_step_y * 0x35u) >> 5);
	OBJECT(SPRITE_RAM)->sprite_x = 0x100u - star_x_offset;
	OBJECT(SPRITE_RAM)->sprite_y = 0xC5u - star_y_offset;
	OBJECT(SPRITE_RAM + 0x80u)->sprite_x = 0x100u + star_x_offset;
	OBJECT(SPRITE_RAM + 0x80u)->sprite_y = 0xC5u - star_y_offset;
	scale_index_x = (uint16_t)((uint32_t)scale_step_x << 1);
	OBJECT(SPRITE_RAM)->sprite_zoom_x = TABLE16(scale_table, (uint32_t)(int16_t)scale_index_x);
	OBJECT(SPRITE_RAM + 0x80u)->sprite_zoom_x = TABLE16(scale_table, (uint32_t)(int16_t)scale_index_x);
	d7 = (uint16_t)((uint32_t)scale_step_y << 1);
	OBJECT(SPRITE_RAM)->sprite_zoom_y = TABLE16(scale_table, (uint32_t)(int16_t)d7);
	OBJECT(SPRITE_RAM + 0x80u)->sprite_zoom_y = TABLE16(scale_table, (uint32_t)(int16_t)d7);
	scene_timer++;
	if (scene_timer >= 0x18u)
		scene_step++;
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
	mode_timer = 0xFFu;
	game_scene++;
	scene_timer = 0u;
	scene_step = 0u;
}

/* Dispatches the wave main state to its handler, or clears the score and sound when the clear flag is
   set. */
void dispatch_wave_main_state(uint32_t sound_number, uint32_t text_number, uint32_t stage_counter, uint32_t scroll_value, uint32_t direction)
{
	if (credits_this_frame != 0u)
	{
		clear_score_and_sound();
		return;
	}
	switch ((uint32_t)(int8_t)game_scene)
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
	uint16_t demo_index = 0;
	uint32_t demo_data_ptr = 0, ignored = 0, ignored_3 = 0;

	clear_all_display_ram();
	fill_work_ram_pattern();
	fill_first_data_block(&ignored, &ignored_3);
	fill_second_data_block(&ignored, &ignored_3);
	fill_third_data_block(&ignored, &ignored_3);
	fill_fourth_data_block(&ignored, &ignored_3);
	input_log_p1 = 0x107004u;
	input_log_p2 = 0x107404u;
	input_log_p3 = 0x107804u;
	input_log_p4 = 0x107C04u;
	demo_index = (uint16_t)((uint32_t)demo_number << 2);
	demo_data_ptr = demos[demo_index / 4u];
	stage_number = mem_read8(demo_data_ptr);
	gameplay_started = 1u;
	players_playing = mem_read8(demo_data_ptr + 1u);
	players_entering = mem_read8(demo_data_ptr + 1u);
	p1_lives = mem_read8(demo_data_ptr + 2u);
	p2_lives = mem_read8(demo_data_ptr + 3u);
	p3_lives = mem_read8(demo_data_ptr + 4u);
	p4_lives = mem_read8(demo_data_ptr + 5u);
	p1_character = mem_read8(demo_data_ptr + 6u);
	p2_character = mem_read8(demo_data_ptr + 7u);
	p3_character = mem_read8(demo_data_ptr + 8u);
	p4_character = mem_read8(demo_data_ptr + 9u);
	players_spawning = 0u;
	demo_index = (uint16_t)((uint32_t)demo_index << 2);
	p1_demo_stream = demo_inputs[demo_index / 4u];
	p2_demo_stream = rom_00326A[demo_index / 4u];
	p3_demo_stream = rom_00326E[demo_index / 4u];
	p4_demo_stream = rom_003272[demo_index / 4u];
	p1_demo_hold = 1u;
	p2_demo_hold = 1u;
	p3_demo_hold = 1u;
	p4_demo_hold = 1u;
	vblank_count = 0u;
	random_state = 0u;
	game_scene++;
	scene_step = 0u;
}

/* Dispatches the stage initialization state and then processes player joins. */
void dispatch_stage_init_state(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	switch ((uint32_t)(int8_t)scene_step)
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

	if (jobs_pending == 0u)
	{
		clear_all_display_ram();
		fill_work_ram_pattern();
		scene_step++;
		jobs_pending++;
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

	if (jobs_pending == 0u)
	{
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x25u);
		io_write8(PRIORITY_5C070B, 0x26u);
		board_output &= 0xFu;
		io_write8(IO_1C0301, board_output);
		init_scroll_state(&ignored, &ignored_2);
		game_scene++;
		scene_timer = 0u;
		scene_step = 0u;
		step_timer = 0u;
		scene_substep = 0u;
		substep_timer = 0u;
		scene_subsubstep = 0u;
		subsubstep_timer = 0u;
		scene_minor_step = 0u;
		minor_step_timer = 0u;
		scene_last_step = 0u;
	}
}

/* Resets the player slot flags to their initial values and processes player joins for the current
   screen. */
void reset_player_join_state(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	p1_character = 0u;
	p2_character = 1u;
	p3_character = 2u;
	p4_character = 3u;
	game_scene++;
	process_player_joins(&ignored, &ignored_2, &ignored_3, &ignored_4);
}

/* Steps the bonus stage phase, triggering a score beep, dispatching the stage display state, or
   resetting the round state, then checks for player joins. */
void dispatch_bonus_phase(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	switch ((uint32_t)(int8_t)scene_step)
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

	scene_step++;
	scene_substep = 0u;
	sound_byte = 0x8Eu;
	queue_or_play_sound(sound_byte, 0u);
}

/* Stops the main loop and dispatches the stage display state through its steps. */
void dispatch_stage_display_state(void)
{
	stop_main_loop();
	switch ((uint32_t)(int8_t)scene_substep)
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

	jobs_pending++;
	value = 7u;
	advance_wave_buffer(value);
	clear_all_display_ram();
	scene_substep++;
}

/* Resets the scroll layers to their base, clears one state variable, and increments the scroll event
   counter when the reset flag is clear. */
void reset_scroll_and_increment_timer(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	if (jobs_pending == 0u)
	{
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x25u);
		io_write8(PRIORITY_5C070B, 0x26u);
		board_output &= 0xFu;
		io_write8(IO_1C0301, board_output);
		init_scroll_state(&ignored, &ignored_2);
		palette_load_step = 0u;
		scene_substep++;
	}
}

/* Advances the palette bank, queues a scroll wave value, clears sprite RAM, and increments the stage
   counter. */
void advance_palette_and_scroll(void)
{
	uint32_t more_palette_banks = 0;
	uint16_t clamped_stage_index = 0;

	more_palette_banks = load_next_palette_bank();
	if (more_palette_banks)
		return;
	clamped_stage_index = stage_number;
	if (clamped_stage_index >= 5u)
		clamped_stage_index = 4u;
	queue_scroll_wave_data(clamped_stage_index);
	clear_sprite_ram_pattern();
	load_current_sprite_table();
	scene_substep++;
}

/* Looks up the sprite table index for the current block and loads its entries into the sprite RAM
   buffer. */
void load_current_sprite_table(void)
{
	uint16_t d7 = 0, stage_index = 0;
	uint32_t source_table = 0;
	uint8_t table_entry = 0;

	stage_index = stage_number;
	table_entry = area_bytes_004cf4[stage_index];
	d7 = table_entry;
	if ((int8_t)table_entry < 0)
		return;
	source_table = sprite_list_table_004cfc[d7 & 0x3FFFu];
	load_sprite_table_to_buffer(source_table);
}

/* If the palette decode flag is clear, sets the pending flag and decodes the palette entries for the
   current block into video RAM. */
void decode_current_palette_block(void)
{
	uint32_t entry_list = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	if (screen_building != 0u)
		return;
	scene_substep++;
	substep_timer = 1u;
	scene_subsubstep = 0x10u;
	entry_list = palette_table_00d8e2[stage_number];
	decode_palette_entries(entry_list, &ignored, &ignored_2, &ignored_3, &ignored_4);
}

/* Decrements the score beep countdown each frame, plays the beep when it reaches zero, and checks for
   player input to cancel it early. */
void tick_score_beep_timer(void)
{
	uint32_t carry = 0;
	uint8_t idle_input_flags = 0, sound_byte = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, input_flags = 0, player3_flags = 0;
	uint16_t beep_countdown = 0;
	uint32_t substep_timer_halfword = 0, substep_timer_halfword_2 = 0;

	if ((((uint32_t)substep_timer << 8u) | scene_subsubstep) <= 0x100u)
		update_sprite_ram_words(&ignored, &ignored_2, &ignored_3, &carry);
	if ((((uint32_t)substep_timer << 8u) | scene_subsubstep) <= 0xD0u && game_on != 0u)
	{
		update_player23_input_flags(&input_flags, &player3_flags);
		idle_input_flags = (uint8_t)(probe_tile_kind_0_15 & 0xFFu);
		if ((probe_y_0_15 & 0xFFu) == 0u && (uint8_t)input_flags == 0u && (uint8_t)player3_flags == 0u && idle_input_flags == 0u)
		{
			beep_countdown = (((uint32_t)substep_timer << 8u) | scene_subsubstep);
			substep_timer_halfword = beep_countdown - 1u;
			substep_timer = (uint8_t)(substep_timer_halfword >> 8u);
			scene_subsubstep = (uint8_t)substep_timer_halfword;
			if (beep_countdown == 1u)
			{
				sound_byte = 0xFDu;
				queue_or_play_sound(sound_byte, 0u);
				scene_step++;
				scene_substep = 0u;
				substep_timer = 0u;
				scene_subsubstep = 0u;
			}
			return;
		}
		sound_byte = 0xFDu;
		queue_or_play_sound(sound_byte, 0u);
		scene_step++;
		scene_substep = 0u;
		substep_timer = 0u;
		scene_subsubstep = 0u;
		return;
	}
	beep_countdown = (((uint32_t)substep_timer << 8u) | scene_subsubstep);
	substep_timer_halfword_2 = beep_countdown - 1u;
	substep_timer = (uint8_t)(substep_timer_halfword_2 >> 8u);
	scene_subsubstep = (uint8_t)substep_timer_halfword_2;
	if (beep_countdown == 1u)
	{
		sound_byte = 0xFDu;
		queue_or_play_sound(sound_byte, 0u);
		scene_step++;
		scene_substep = 0u;
		substep_timer = 0u;
		scene_subsubstep = 0u;
	}
}

/* Resets the per-round variables and clears a block of eight work-RAM bytes to zero. */
void reset_round_state(void)
{
	game_scene++;
	scene_step = 0u;
	scene_substep = 0u;
	round_flags = 0u;
	stage_music = 0u;
	enemy_group_counts(0) = 0u;
	group1_enemy_count = 0u;
	group2_enemy_count = 0u;
	group3_enemy_count = 0u;
	group4_enemy_count = 0u;
	group5_enemy_count = 0u;
	group6_enemy_count = 0u;
	group7_enemy_count = 0u;
}

/* Propagates the pending flag, runs the wave initialization sub-step, then processes player joins. */
void process_wave_init_sequence(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	propagate_pending_flag();
	switch ((uint32_t)(int8_t)scene_step)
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

	if (jobs_pending == 0u)
	{
		jobs_pending++;
		value = 7u;
		advance_wave_buffer(value);
		clear_all_display_ram();
		boss_defeated = 0u;
		boss_active = 0u;
		timed_spawns_halted = 0u;
		boss_death_cleanup = 0u;
		p1_game_controls = 0u;
		p1_game_controls_last = 0u;
		p2_game_controls = 0u;
		p2_game_controls_last = 0u;
		p3_game_controls = 0u;
		p3_game_controls_last = 0u;
		p4_game_controls = 0u;
		p4_game_controls_last = 0u;
		scene_step++;
		sound_byte = 0u;
		queue_or_play_sound(sound_byte, 0u);
	}
}

/* On the first frame, loads the stage's palette from its record and resets the palette bank counter. */
void init_stage_palette(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, record = 0;

	if (jobs_pending == 0u)
	{
		scene_step++;
		record = palette_record_00d1bc_ADDRESS;
		copy_palette_from_record(record, &ignored, &ignored_2, &ignored_3);
		palette_load_step = 0u;
	}
}

/* Advances the palette bank step counter, or increments the stage counter and sets the scroll direction
   when the alternate palette table is exhausted. */
void advance_palette_bank_step(void)
{
	uint32_t palette_steps_left = 0;

	palette_steps_left = load_next_palette_bank_alt();
	if (palette_steps_left == 0u)
	{
		scene_step++;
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
	uint32_t data_pointer = 0, ignored = 0, spawned_object_index = 0;

	OBJECT(object)->animations = 0x38F64u;
	OBJECT(object)->animation = 0x2Du;
	OBJECT(object)->draw_order = 2u;
	OBJECT(object + 0x80u)->draw_order = 2u;
	data_pointer = part_records_0256be_ADDRESS;
	load_object_data_from_table(object, &spawned_object_index, &ignored, &data_pointer);
	OBJECT(object)->x_speed = 0x80;
	OBJECT(object)->y_speed = -0xC0;
	OBJECT(object)->action_time_byte = 0x20u;
	OBJECT(object)->state++;
	return spawned_object_index;
}

/* Loads four map blocks at fixed offsets from the object's scroll position to build a multi-layer
   background, then advances the stage counter and resets the timer. */
void load_layer_background(uint32_t object, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_table_index, uint32_t *p_tile_offset, uint32_t *p_source_data_pointer)
{
	uint8_t tile_offset = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, source_pointer = 0, tile_index = 0, tile_offset_3 = 0;
	uint8_t action_time_byte = 0;

	action_time_byte = OBJECT(object)->action_time_byte;
	OBJECT(object)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte != 1u)
		return;
	source_pointer = data_025746_ADDRESS;
	tile_offset = 0xA0u;
	tile_index = (uint16_t)(0xFFD0u + OBJECT(object)->x);
	load_map_block_no_base(tile_offset, source_pointer, &ignored, &ignored_2, &ignored_3, &ignored_4, &tile_index, &ignored_5);
	source_pointer = data_02574e_ADDRESS;
	tile_offset = 0x80u;
	tile_index = (uint16_t)(0xFFF0u + OBJECT(object)->x);
	load_map_block_no_base(tile_offset, source_pointer, &ignored, &ignored_2, &ignored_3, &ignored_4, &tile_index, &ignored_5);
	source_pointer = data_025762_ADDRESS;
	tile_offset = 0x60u;
	tile_index = (uint16_t)(0x50u + OBJECT(object)->x);
	load_map_block_no_base(tile_offset, source_pointer, &ignored, &ignored_2, &ignored_3, &ignored_4, &tile_index, &ignored_5);
	source_pointer = data_025768_ADDRESS;
	tile_offset_3 = 0x20u;
	*p_tile_offset = (uint16_t)(0xFFD0u + OBJECT(object)->x);
	load_map_block_with_source(source_pointer, &ignored_6, p_column_count, p_row_count, p_copy_flags, p_table_index, p_tile_offset, &tile_offset_3, p_source_data_pointer);
	OBJECT(object + 0x80u)->flags &= 0x7Fu;
	OBJECT(object)->state++;
	OBJECT(object)->action_time_byte = 0x20u;
}

/* When the countdown reaches one, loads five map blocks from their tables at offsets from the scroll
   position, clears a flag, steps the object, and resets the countdown. */
void load_stage_map_blocks(uint32_t object, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_table_index, uint32_t *p_tile_offset, uint32_t *p_source_data_pointer)
{
	uint8_t tile_offset = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, source_pointer = 0, tile_index = 0, tile_offset_3 = 0;
	uint8_t action_time_byte = 0;

	action_time_byte = OBJECT(object)->action_time_byte;
	OBJECT(object)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte != 1u)
		return;
	source_pointer = data_025804_ADDRESS;
	tile_offset = 0xA0u;
	tile_index = (uint16_t)(0xFFD0u + OBJECT(object)->x);
	load_map_block_no_base(tile_offset, source_pointer, &ignored, &ignored_2, &ignored_3, &ignored_4, &tile_index, &ignored_5);
	source_pointer = data_02580c_ADDRESS;
	tile_offset = 0x80u;
	tile_index = (uint16_t)(0xFFF0u + OBJECT(object)->x);
	load_map_block_no_base(tile_offset, source_pointer, &ignored, &ignored_2, &ignored_3, &ignored_4, &tile_index, &ignored_5);
	source_pointer = data_025814_ADDRESS;
	tile_offset = 0x80u;
	tile_index = (uint16_t)(0x10u + OBJECT(object)->x);
	load_map_block_no_base(tile_offset, source_pointer, &ignored, &ignored_2, &ignored_3, &ignored_4, &tile_index, &ignored_5);
	source_pointer = data_025822_ADDRESS;
	tile_offset = 0x80u;
	tile_index = (uint16_t)(0x50u + OBJECT(object)->x);
	load_map_block_no_base(tile_offset, source_pointer, &ignored, &ignored_2, &ignored_3, &ignored_4, &tile_index, &ignored_5);
	source_pointer = data_025826_ADDRESS;
	tile_offset_3 = 0x20u;
	*p_tile_offset = (uint16_t)(0xFFD0u + OBJECT(object)->x);
	load_map_block_with_source(source_pointer, &ignored_6, p_column_count, p_row_count, p_copy_flags, p_table_index, p_tile_offset, &tile_offset_3, p_source_data_pointer);
	OBJECT(object + 0x80u)->flags &= 0x7Fu;
	OBJECT(object)->state++;
	OBJECT(object)->action_time_byte = 0x20u;
}

/* Decrements the object's timer byte at offset 0x74 and clears its enemy slot table when the timer
   reaches zero. */
void clear_enemy_slot_on_expiry(uint32_t object)
{
	uint8_t action_time_byte = 0;

	action_time_byte = OBJECT(object)->action_time_byte;
	OBJECT(object)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte == 1u)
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
	uint32_t data_pointer = 0, ignored = 0, loaded_data_size = 0;

	data_pointer = part_records_0258d2_ADDRESS;
	load_object_data_from_table(object, &loaded_data_size, &ignored, &data_pointer);
	spawn_scenery_wave_complete(object);
	return loaded_data_size;
}

/* Loads object data from the type-minus-97 parts table, sets a flag from the global value, and marks the
   scenery wave complete. */
uint32_t spawn_type_minus_97_parts(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, object_id = 0;

	data_pointer = type_minus_97_parts_ADDRESS;
	load_object_data_from_table(object, &object_id, &ignored, &data_pointer);
	OBJECT(object)->combat_detail |= carried_part_flags;
	spawn_scenery_wave_complete(object);
	return object_id;
}

/* Sets the entity's state byte to twelve, increments its wave counter, plays sound three, and resets the
   wave timer if it has expired. */
void spawn_scenery_wave_complete(uint32_t entity)
{
	uint8_t sound_byte = 0;

	OBJECT(entity)->animations = 0x309CCu;
	OBJECT(entity)->draw_order = 0x40u;
	OBJECT(entity + 0x80u)->draw_order = 0x40u;
	screen_flash_timer = 0x20u;
	OBJECT(entity)->state++;
	sound_byte = 3u;
	queue_or_play_sound(sound_byte, 0u);
	if ((int8_t)shake_timer >= 0)
	{
		shake_timer = 0x30u;
		shake_phase = 1u;
	}
}

/* Clears the enemy's position, speed, and related fields when its hidden flag is set, effectively
   removing it from play. */
void clear_enemy_position_if_hidden(uint32_t enemy)
{
	if ((OBJECT(enemy)->animation_flags & 4u) != 0u)
	{
		OBJECT(enemy)->sprite_control = 0u;
		OBJECT(enemy)->flags = 0u;
		OBJECT(enemy)->contact_mask = 0u;
		OBJECT(enemy)->rest_y = 0u;
		OBJECT(enemy)->draw_order = 0u;
		OBJECT(enemy)->frame_extra = 0u;
		OBJECT(enemy)->status = 0u;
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
	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFF00FFu) | 0x100u;
	return spawn_static_type_minus_26(object);
}

/* Spawns a type-minus-26 object variant by loading its parts from a table, setting its animation and
   scroll values, and incrementing the object count. */
uint32_t spawn_type_minus_26_part2(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, part_data_offset = 0;

	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFF00FFu) | 0x200u;
	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFFF00u) | 0x4Du;
	OBJECT(object)->animation = 1u;
	OBJECT(object)->animations = 0x3AB8Au;
	data_pointer = type_minus_26_parts_2_ADDRESS;
	load_object_data_from_table(object, &part_data_offset, &ignored, &data_pointer);
	OBJECT(object)->state++;
	OBJECT(object + 0x80u)->action_time = 0x384u;
	return part_data_offset;
}

/* Sets the scenery object's state field to three and spawns it as a type-minus-26 object. */
uint32_t spawn_scenery_state_three(uint32_t object)
{
	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFF00FFu) | 0x300u;
	return spawn_static_type_minus_26(object);
}

/* Spawns a type-minus-26 object by loading its parts from a table, setting its animation and scroll
   values, and incrementing the object count. */
uint32_t spawn_static_type_minus_26(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, spawned_object_index = 0;

	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFFF00u) | 0x4Du;
	OBJECT(object)->animation = 1u;
	OBJECT(object)->animations = 0x3AB8Au;
	data_pointer = type_minus_26_parts_ADDRESS;
	load_object_data_from_table(object, &spawned_object_index, &ignored, &data_pointer);
	OBJECT(object)->state++;
	OBJECT(object + 0x80u)->action_time = 0x384u;
	return spawned_object_index;
}

/* Spawns a type-minus-26 enemy by loading its data from the parts table, sets its animation, and
   advances the object's state. */
uint32_t spawn_animated_type_minus_26(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, spawned_object_index = 0;

	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFFF00u) | 0x4Cu;
	OBJECT(object)->animation = 2u;
	OBJECT(object)->animations = 0x3AB8Au;
	data_pointer = type_minus_26_parts_ADDRESS;
	load_object_data_from_table(object, &spawned_object_index, &ignored, &data_pointer);
	OBJECT(object)->state++;
	OBJECT(object + 0x80u)->action_time = 0x384u;
	return spawned_object_index;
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
	OBJECT(destination_object)->colour_override = (uint8_t)OBJECT(source_object)->link;
}

/* Plays sound twenty with the given data, then clears the object's spawn byte at offset 0x6C through
   stream_handler_025a5a. */
void stream_handler_025a4c(uint32_t object, uint32_t *p_data, uint32_t *p_sound_number)
{
	uint32_t sound_number = *p_sound_number;
	uint8_t sound_byte = 0;
	uint32_t sound_data = 0;

	sound_byte = 0x14u;
	*p_data = sound_number;
	queue_or_play_sound(sound_byte, sound_number);
	sound_data = *p_data;
	stream_handler_025a5a(object);
	*p_sound_number = sound_data;
}

/* Clears the byte at offset 0x6C of the destination object to zero. */
void stream_handler_025a5a(uint32_t destination_object)
{
	OBJECT(destination_object)->colour_override = 0u;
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
	uint32_t ignored = 0, object_id = 0;

	load_object_data_from_table(object, &object_id, &ignored, &parts_table);
	OBJECT(object)->animations = 0x3AB8Au;
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object)->x_speed = -0x80;
	OBJECT(object)->y_speed = 0x300;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_acceleration = -0x40;
	OBJECT(object)->state++;
	return object_id;
}

/* Spawns a type-minus-94 enemy by loading its data from the parts table, sets its velocity and scroll
   offset, and advances the object's state. */
uint32_t spawn_type_minus_94(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, part_index = 0;

	data_pointer = type_minus_94_parts_ADDRESS;
	load_object_data_from_table(object, &part_index, &ignored, &data_pointer);
	OBJECT(object)->animations = 0x3AB8Au;
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object)->x_speed = -0x100;
	OBJECT(object)->y_speed = 0x380;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_acceleration = -0x40;
	OBJECT(object)->state++;
	return part_index;
}

/* Clamps the object's y position, checks for ground or sprite collision, and when the edge condition is
   met resets the object's speed and flags and plays a sound. */
void check_train_car_ground(uint32_t tile_number, uint32_t object, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint8_t sound_byte = 0;
	uint32_t y_position = 0;
	uint16_t tile_kind_0 = 0, contact_tile_kind_0 = 0;

	if ((uint16_t)OBJECT(object)->y_speed == 0u)
		OBJECT(object)->animation_flags &= ~4u;
	clamp_object_y_position(object);
	*p_x_position = 0u;
	fetch_x_offset_0_7 = 0u;
	fetch_x_offset_16_31 = 0u;
	y_position = 0xFFF7u;
	check_sprite_collision(tile_number, object, 0u, p_tile_line, p_y_distance, p_x_position, &y_position, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_tile_line;
	if (carry)
	{
		if ((OBJECT(object)->contact_mask & 0x20u) == 0u)
		{
			tile_kind_0 = probe_tile_kind_0_15 & 0x800u;
			probe_tile_kind_0_15 = tile_kind_0;
			if (tile_kind_0 == 0u)
			{
				OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				OBJECT(object)->x_acceleration = 0;
				OBJECT(object)->x_speed = 0;
				OBJECT(object)->y_acceleration = 0;
				OBJECT(object)->y_speed = 0;
				OBJECT(object)->animation_flags &= ~4u;
				OBJECT(object)->flags &= 0x7Fu;
				OBJECT(object + 0x80u)->flags &= 0x7Fu;
				OBJECT(object)->state++;
				sound_byte = 0x15u;
				queue_or_play_sound(sound_byte, 0u);
			}
		}
		else
		{
			contact_tile_kind_0 = probe_tile_kind_0_15 & 0x800u;
			probe_tile_kind_0_15 = contact_tile_kind_0;
			if (contact_tile_kind_0 != 0u)
			{
				OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				OBJECT(object)->x_acceleration = 0;
				OBJECT(object)->x_speed = 0;
				OBJECT(object)->y_acceleration = 0;
				OBJECT(object)->y_speed = 0;
				OBJECT(object)->animation_flags &= ~4u;
				OBJECT(object)->flags &= 0x7Fu;
				OBJECT(object + 0x80u)->flags &= 0x7Fu;
				OBJECT(object)->state++;
				sound_byte = 0x15u;
				queue_or_play_sound(sound_byte, 0u);
			}
		}
	}
}

/* Increments the byte at offset 0x31 of the object when bit 2 of the byte at offset 0x16 is set. */
void advance_b28_timer(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
		OBJECT(object)->state++;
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

	OBJECT(object)->animation = 1u;
	OBJECT(object)->scale = 0x20u;
	OBJECT(object)->state++;
	OBJECT(object)->animations = 0x38F64u;
	data_pointer = part_records_025cfe_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_pointer);
	update_scenery_collision_state(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Sets up a scenery object of type 2, loads its part data from the table, and updates its collision
   state. */
void setup_scenery_type_2(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_pointer = 0, ignored = 0;

	OBJECT(object)->animation = 2u;
	OBJECT(object)->scale = 0x1Cu;
	OBJECT(object)->state++;
	OBJECT(object)->animations = 0x38F64u;
	data_pointer = part_records_025cfe_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_pointer);
	update_scenery_collision_state(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Sets up a scenery object of type 3, loads its part data from the table, and updates its collision
   state. */
void setup_scenery_type_3(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_pointer = 0, ignored = 0;

	OBJECT(object)->animation = 3u;
	OBJECT(object)->scale = 0x18u;
	OBJECT(object)->state++;
	OBJECT(object)->animations = 0x38F64u;
	data_pointer = part_records_025cfe_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_pointer);
	update_scenery_collision_state(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Sets up a scenery object of type 4, loads its part data from the table, and updates its collision
   state. */
void setup_scenery_type_4(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_pointer = 0, ignored = 0;

	OBJECT(object)->animation = 4u;
	OBJECT(object)->scale = 0x14u;
	OBJECT(object)->state++;
	OBJECT(object)->animations = 0x38F64u;
	data_pointer = part_records_025cfe_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_pointer);
	update_scenery_collision_state(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Sets up a scenery object of type 5, loads its part data from the table, and updates its collision
   state. */
void setup_scenery_type_5(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_pointer = 0, ignored = 0;

	OBJECT(object)->animation = 5u;
	OBJECT(object)->scale = 0x10u;
	OBJECT(object)->state++;
	OBJECT(object)->animations = 0x38F64u;
	data_pointer = part_records_025cfe_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_pointer);
	update_scenery_collision_state(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Sets up a scenery object of type 6, loads its part data from the table, and updates its collision
   state. */
void setup_scenery_type_6(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_pointer = 0, ignored = 0;

	OBJECT(object)->animation = 6u;
	OBJECT(object)->scale = 0x24u;
	OBJECT(object)->state++;
	OBJECT(object)->animations = 0x38F64u;
	data_pointer = part_records_025cfe_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_pointer);
	update_scenery_collision_state(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Loads object data from a scenery table, sets the object's state and animation counter, and updates its
   map collision. */
void setup_generic_object(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_pointer = 0, ignored = 0;

	OBJECT(object)->animation = 7u;
	OBJECT(object)->scale = 0x28u;
	OBJECT(object)->state++;
	OBJECT(object)->animations = 0x38F64u;
	data_pointer = part_records_025cfe_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_pointer);
	update_scenery_collision_state(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Resets the y position and a register, checks map collision and updates the animation flags, then sets
   the object's facing byte based on its direction flag. */
void update_scenery_collision_state(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint8_t draw_order = 0;
	uint32_t sprite_flags = 0;

	*p_y_position = 0u;
	fetch_x_offset_0_7 = 0u;
	fetch_x_offset_16_31 = 0u;
	sprite_flags = 0xFFDCu;
	update_map_collision_animations(tile_number, object, p_collision_tile, p_y_distance, p_y_position, &sprite_flags, p_target_slot);
	draw_order = 0x10u;
	if ((OBJECT(object)->contact_mask & 0x20u) == 0u)
		draw_order = 0x40u;
	OBJECT(object)->draw_order = draw_order;
}

/* Clears the enemy slot table when the object's scroll offset has moved it past the left edge of the
   screen. */
void clear_slot_table_if_offscreen(uint32_t object)
{
	if ((int16_t)(OBJECT(object)->x + 0x10u) < 0)
		clear_enemy_slot_table(object);
}

/* Increments the object's timer at offset 0x71 only when its state byte at offset 0x31 equals 3. */
void advance_object_timer(uint32_t object)
{
	if (OBJECT(object)->state == 3u)
		OBJECT(object)->script_position++;
}

/* Counts down the object's timer at offset 0x74; when it reaches zero it resets the timer to twelve and
   advances the counter at offset 0x71. */
void count_down_object_repeat_timer(uint32_t object)
{
	uint8_t action_time_byte = 0;

	if (OBJECT(object)->action_time_byte == 0u)
	{
		OBJECT(object)->action_time_byte = 0xCu;
		return;
	}
	action_time_byte = OBJECT(object)->action_time_byte;
	OBJECT(object)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte == 1u)
		OBJECT(object)->script_position++;
}

/* Unused: Decreases the object's word value at offset 0x50 by eighty, increments the byte at offset
   0x71, and sets a global flag. */
void unreached_025e00(uint32_t object)
{
	mem_write16(object + 0x50u, mem_read16(object + 0x50u) - 0x50u);
	mem_write8(object + 0x71u, mem_read8(object + 0x71u) + 1u);
	object_script_continue |= 1u;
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
	screen_fill_done = 0u;
}

/* Sets two work RAM pointers to the pose table at 0x8000. */
void set_pose_table_pointers(void)
{
	layer_b_speed_x = 0x8000;
	layer_b_speed_y = pose_008000_ADDRESS;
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
	subsubstep_timer = 4u;
	scene_minor_step = 0u;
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
	subsubstep_timer = 0x1Eu;
	scene_minor_step = 0u;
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
	screen_building = 1u;
}

/* Unused: Writes a wave value into the buffer at the current pointer and flags the buffer as dirty. */
void unreached_05adce(uint16_t wave_value)
{
	wave_value += 0x1800u;
	advance_wave_buffer(wave_value);
	screen_building = 1u;
}

/* Writes an OR-combined wave value into the buffer at the current pointer and flags the buffer as dirty. */
void queue_or_wave_data(uint16_t wave_value)
{
	wave_value |= 0x1500u;
	advance_wave_buffer(wave_value);
	screen_building = 1u;
}

/* Unused: Writes a fixed wave value into the buffer, flags the buffer as dirty, and sets a second dirty
   flag. */
void unreached_05ae1e(void)
{
	uint16_t value = 0;

	value = 0x1513u;
	advance_wave_buffer(value);
	screen_building = 1u;
	screen_fill_done = 1u;
}

/* Adds a sound command to the wave buffer and flags that a wave sound is pending. */
void play_wave_sound(uint16_t sound_number)
{
	sound_number |= 0x1600u;
	advance_wave_buffer(sound_number);
	screen_building = 1u;
}

/* Clears the scroll layer tile RAM by writing zero values across rows of tile data and resetting the
   tracking variables. */
void clear_scroll_layer_tiles(uint16_t count)
{
	uint8_t second_tile_data_byte = 0, tile_data_byte = 0;
	uint32_t layer_a_write_address = 0, layer_b_write_address = 0;
	uint16_t rows_remaining = 0;

	io_write8(TILES_603900, 0u);
	layer_a_scroll_flags &= ~4u;
	layer_b_scroll_flags &= ~4u;
	tile_data_byte = 0u;
	second_tile_data_byte = 0u;
	a_band_one_scroll = 0u;
	b_band_one_scroll = 0u;
	a_band_one_delayed = 0u;
	b_band_one_delayed = 0u;
	a_band_one_delayed_more = 0u;
	b_band_one_delayed_more = 0u;
	a_parallax_divisor_one = 0u;
	a_parallax_divisor_two = 0u;
	a_parallax_divisor_one = 0u;
	a_parallax_divisor_two = 0u;
	count = (uint16_t)((count & ~0xFFu) | 0x1Fu);
	layer_a_write_address = TILES_603400;
	layer_b_write_address = TILES_603401;
	do
	{
		io_write8(layer_a_write_address, tile_data_byte);
		io_write8(layer_a_write_address + 2u, tile_data_byte);
		io_write8(layer_b_write_address, second_tile_data_byte);
		io_write8(layer_b_write_address + 2u, second_tile_data_byte);
		layer_b_write_address += 0x20u;
		rows_remaining = count - 1u;
		count = rows_remaining;
		layer_a_write_address += 0x20u;
	} while (rows_remaining != 0xFFFFu);
	stage_script_place = layer_a_write_address;
}

/* Fills 31 blocks of tile RAM with a repeating colour pattern of two alternating pixel values. */
uint32_t init_tile_ram_pattern(void)
{
	uint16_t count = 0;
	uint32_t even_byte_pattern = 0, odd_byte_pattern = 0, tile_ram_ptr = 0;
	uint16_t blocks_remaining = 0;

	tile_ram_ptr = TILE_RAM;
	even_byte_pattern = 0u;
	odd_byte_pattern = 0x90909090u;
	count = 0x1Fu;
	do
	{
		io_write8(tile_ram_ptr, even_byte_pattern >> 24);
		io_write8(tile_ram_ptr + 2u, even_byte_pattern >> 16);
		io_write8(tile_ram_ptr + 4u, even_byte_pattern >> 8);
		io_write8(tile_ram_ptr + 6u, even_byte_pattern);
		io_write8(tile_ram_ptr + 1u, odd_byte_pattern >> 24);
		io_write8(tile_ram_ptr + 3u, odd_byte_pattern >> 16);
		io_write8(tile_ram_ptr + 5u, odd_byte_pattern >> 8);
		io_write8(tile_ram_ptr + 7u, odd_byte_pattern);
		io_write8(tile_ram_ptr + 8u, even_byte_pattern >> 24);
		io_write8(tile_ram_ptr + 0xAu, even_byte_pattern >> 16);
		io_write8(tile_ram_ptr + 0xCu, even_byte_pattern >> 8);
		io_write8(tile_ram_ptr + 0xEu, even_byte_pattern);
		io_write8(tile_ram_ptr + 9u, odd_byte_pattern >> 24);
		io_write8(tile_ram_ptr + 0xBu, odd_byte_pattern >> 16);
		io_write8(tile_ram_ptr + 0xDu, odd_byte_pattern >> 8);
		io_write8(tile_ram_ptr + 0xFu, odd_byte_pattern);
		io_write8(tile_ram_ptr + 0x10u, even_byte_pattern >> 24);
		io_write8(tile_ram_ptr + 0x12u, even_byte_pattern >> 16);
		io_write8(tile_ram_ptr + 0x14u, even_byte_pattern >> 8);
		io_write8(tile_ram_ptr + 0x16u, even_byte_pattern);
		io_write8(tile_ram_ptr + 0x11u, odd_byte_pattern >> 24);
		io_write8(tile_ram_ptr + 0x13u, odd_byte_pattern >> 16);
		io_write8(tile_ram_ptr + 0x15u, odd_byte_pattern >> 8);
		io_write8(tile_ram_ptr + 0x17u, odd_byte_pattern);
		io_write8(tile_ram_ptr + 0x18u, even_byte_pattern >> 8);
		io_write8(tile_ram_ptr + 0x1Au, even_byte_pattern);
		io_write8(tile_ram_ptr + 0x19u, odd_byte_pattern >> 8);
		io_write8(tile_ram_ptr + 0x1Bu, odd_byte_pattern);
		io_write8(tile_ram_ptr + 0x64u, even_byte_pattern >> 24);
		io_write8(tile_ram_ptr + 0x66u, even_byte_pattern >> 16);
		io_write8(tile_ram_ptr + 0x68u, even_byte_pattern >> 8);
		io_write8(tile_ram_ptr + 0x6Au, even_byte_pattern);
		io_write8(tile_ram_ptr + 0x65u, odd_byte_pattern >> 24);
		io_write8(tile_ram_ptr + 0x67u, odd_byte_pattern >> 16);
		io_write8(tile_ram_ptr + 0x69u, odd_byte_pattern >> 8);
		io_write8(tile_ram_ptr + 0x6Bu, odd_byte_pattern);
		io_write8(tile_ram_ptr + 0x6Cu, even_byte_pattern >> 24);
		io_write8(tile_ram_ptr + 0x6Eu, even_byte_pattern >> 16);
		io_write8(tile_ram_ptr + 0x70u, even_byte_pattern >> 8);
		io_write8(tile_ram_ptr + 0x72u, even_byte_pattern);
		io_write8(tile_ram_ptr + 0x6Du, odd_byte_pattern >> 24);
		io_write8(tile_ram_ptr + 0x6Fu, odd_byte_pattern >> 16);
		io_write8(tile_ram_ptr + 0x71u, odd_byte_pattern >> 8);
		io_write8(tile_ram_ptr + 0x73u, odd_byte_pattern);
		io_write8(tile_ram_ptr + 0x74u, even_byte_pattern >> 24);
		io_write8(tile_ram_ptr + 0x76u, even_byte_pattern >> 16);
		io_write8(tile_ram_ptr + 0x78u, even_byte_pattern >> 8);
		io_write8(tile_ram_ptr + 0x7Au, even_byte_pattern);
		io_write8(tile_ram_ptr + 0x75u, odd_byte_pattern >> 24);
		io_write8(tile_ram_ptr + 0x77u, odd_byte_pattern >> 16);
		io_write8(tile_ram_ptr + 0x79u, odd_byte_pattern >> 8);
		io_write8(tile_ram_ptr + 0x7Bu, odd_byte_pattern);
		io_write8(tile_ram_ptr + 0x7Cu, even_byte_pattern >> 8);
		io_write8(tile_ram_ptr + 0x7Eu, even_byte_pattern);
		io_write8(tile_ram_ptr + 0x7Du, odd_byte_pattern >> 8);
		io_write8(tile_ram_ptr + 0x7Fu, odd_byte_pattern);
		tile_ram_ptr += 0x80u;
		blocks_remaining = count - 1u;
		count = blocks_remaining;
	} while (blocks_remaining != 0xFFFFu);
	probe_y_0_15 = even_byte_pattern;
	second_probe_x_0_15 = odd_byte_pattern;
	probe_tile_number_8_15 = count;
	return tile_ram_ptr;
}

/* Copies a graphics data table from ROM into work RAM in interleaved row blocks and stores the table
   pointers. */
void load_graphics_table(uint32_t *p_count, uint32_t *p_source_address)
{
	uint16_t count_2 = 0;
	uint32_t count = 0, source_address = 0, work_ram_dest = 0;
	uint16_t remaining_columns = 0, remaining_rows = 0;

	work_ram_dest = data_05d4fe;
	count_2 = 0x1Bu;
	source_address = 0x5D502u;
	do
	{
		count = 0x23u;
		do
		{
			mem_write8(work_ram_dest, DATA8(source_address));
			source_address++;
			work_ram_dest++;
			mem_write8(work_ram_dest, DATA8(source_address));
			remaining_columns = count - 1u;
			count = remaining_columns;
			source_address++;
			work_ram_dest++;
		} while (remaining_columns != 0xFFFFu);
		remaining_rows = count_2 - 1u;
		count_2 = remaining_rows;
		work_ram_dest += 0x38u;
	} while (remaining_rows != 0xFFFFu);
	jobs_pending = 0u;
	tile_ram_cursor = work_ram_dest;
	probe_x_0_7 = count;
	probe_x_8_15 = count;
	probe_y_0_15 = count_2;
	*p_count = count;
	*p_source_address = source_address;
}

/* Raises the interrupt mask, stops sound, computes a block checksum and sends wave parameters and wave
   table data to the sound CPU, then restores the interrupt mask and video mode. */
void send_wave_intro_data(uint32_t *p_command_byte, uint32_t *p_data_pointer, uint32_t *p_next_state)
{
	uint32_t carry = 0;
	uint8_t parameter_four = 0, parameter_three = 0;
	uint32_t block_checksum = 0, checksum_address = 0, data_table = 0;

	set_interrupt_mask_six();
	tile_chip_control &= ~4u;
	io_write8(TILES_603A00, tile_chip_control);
	send_sound_stop_command();
	checksum_address = sound_wave_block_ADDRESS;
	compute_block_checksum(&block_checksum, &checksum_address);
	parameter_three = (uint8_t)(script_arguments & 0xFFu);
	parameter_four = (uint8_t)(stage_script_place & 0xFFu);
	send_sound_wave_parameters((uint8_t)block_checksum, 0u, (uint8_t)checksum_address, parameter_three, parameter_four);
	wait_for_vblank_status();
	tile_ram_cursor = 0x5AF9Cu;
	data_table = sound_wave_block_ADDRESS;
	send_sound_wave_table(data_table);
	wait_for_vblank_status();
	*p_next_state = 0x5AFAEu;
	send_sound_wave_data(p_command_byte, p_data_pointer, &carry);
	set_interrupt_mask_zero();
	tile_chip_control |= 4u;
	io_write8(TILES_603A00, tile_chip_control);
	jobs_pending = 0u;
}

/* Raises the supervisor interrupt mask, clears a flag, stores the command id, and calls the wave command
   processing routine with the protection word and the command stream. */
void run_wave_command_handler(uint16_t command_id, uint32_t *p_command_stream, uint32_t *p_table_address, uint32_t *p_result)
{
	uint16_t test_mode = 0;
	uint32_t test_page_address = 0;

	set_interrupt_mask_six();
	tile_chip_control &= ~4u;
	io_write8(TILES_603A00, tile_chip_control);
	protection_argument = command_id;
	protection_command = 0u;
	test_mode = io_read16(PROTECTION_1C0800);
	test_page_address = set_scroll_priority_ADDRESS;
	read_dip_switches_for_test(test_mode, test_page_address, p_command_stream, p_table_address, p_result);
}

/* Runs the current stage setup step chosen by the phase counter, then updates all active sprite objects. */
void run_stage_setup_step(void)
{
	switch ((uint32_t)(int8_t)scene_subsubstep)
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

	boss_encounter_state = 1u;
	io_write8(TILES_603B00, 0x70u);
	io_write8(TILES_603E00, 0x98u);
	init_scroll_state(&ignored, &ignored_2);
	clear_all_sprite_ram();
	shared_object = object_frames_06fc08_ADDRESS;
	jobs_pending++;
	value = 7u;
	advance_wave_buffer(value);
	scene_subsubstep++;
}

/* Loads the stage palette and clears the palette bank when the stage-ready flag is set, then flags the
   display for update. */
void load_stage_palette_on_ready(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	if (jobs_pending == 0u)
	{
		palette_load_step = 0u;
		load_stage_palette();
		clear_palette_bank(&ignored, &ignored_2);
		scene_subsubstep++;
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
	scene_subsubstep++;
	scene_minor_step = 0u;
}

/* Fills a block of tile RAM starting at offset 0x1118 with alternating colour bytes in a nested loop. */
void fill_tile_ram_block(void)
{
	uint8_t colour_alternate = 0, tile_colour = 0;
	uint16_t count = 0, count_2 = 0;
	uint32_t tile_ram_ptr = 0;
	uint16_t inner_count = 0, outer_count = 0;

	tile_ram_ptr = TILE_RAM + 0x1118u;
	tile_colour = 0u;
	colour_alternate = 0x31u;
	count = 0x1Bu;
	do
	{
		count_2 = 0x27u;
		do
		{
			io_write8(tile_ram_ptr, tile_colour);
			tile_ram_ptr++;
			io_write8(tile_ram_ptr, colour_alternate);
			inner_count = count_2 - 1u;
			count_2 = inner_count;
			tile_ram_ptr++;
		} while (inner_count != 0xFFFFu);
		tile_ram_ptr += 0x30u;
		outer_count = count - 1u;
		count = outer_count;
	} while (outer_count != 0xFFFFu);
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
		scene_subsubstep++;
	}
}

/* Executes the next map command and plays a sound effect to signal the end of the stage sequence when no
   further commands remain. */
void execute_final_map_command(void)
{
	uint8_t sound_byte = 0;

	execute_next_map_command();
	if ((uint8_t)map_command_delay == 0u)
	{
		sound_byte = 0x6Au;
		queue_or_play_sound(sound_byte, 0u);
		substep_timer = 0x96u;
		scene_subsubstep++;
	}
}
