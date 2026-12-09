/**
 *    Name:        scenes/screens.c
 *    Description: the screens between the game's phases
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    09-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Dispatches the current event by its type, calling the matching handler for each of the eight event
   cases. */
void dispatch_event_handler(uint32_t event_data, uint32_t event_data2, uint32_t event_data3, uint32_t event_data4, uint32_t event_data5)
{
	switch ((uint32_t)(int8_t)stage_number)
	{
	case 0:
		dispatch_event_handler_a();
		break;
	case 1:
	case 4:
		handle_event_type_one(event_data, event_data3, event_data4, event_data5);
		break;
	case 2:
		handle_event_type_two(event_data, event_data2, event_data3, event_data4, event_data5);
		break;
	case 3:
		handle_event_type_three(event_data, event_data2, event_data3, event_data4, event_data5);
		break;
	case 5:
		dispatch_event_handler_b();
		break;
	case 6:
		dispatch_wave_subphase(event_data, event_data2, event_data3, event_data4, event_data5);
		break;
	case 7:
		dispatch_event_handler_c();
		break;
	}
}

/* Dispatches the current event by its type, starting a bonus stage, resetting the scroll, or advancing
   the first timer counter. */
void dispatch_event_handler_a(void)
{
	switch ((uint32_t)(int8_t)scene_substep)
	{
	case 0:
		start_bonus_stage_round();
		return;
	case 1:
		reset_scroll_preserve_flags();
		return;
	case 2:
		advance_timer_count_a();
		return;
	}
}

/* Starts a bonus stage round by sending a sound command, incrementing the round counter, writing a wave
   buffer value, and clearing the display RAM. */
void start_bonus_stage_round(void)
{
	uint8_t sound_byte = 0;
	uint16_t value = 0;

	sound_byte = 0u;
	queue_or_play_sound(sound_byte, 0u);
	jobs_pending++;
	value = 7u;
	advance_wave_buffer(value);
	scene_substep++;
	clear_all_display_ram();
}

/* Re-applies the current scroll flags and resets the scroll layers, then increments the scroll event
   counter, when the reset flag is clear. */
void reset_scroll_preserve_flags(void)
{
	uint8_t scroll_flags = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	if (jobs_pending == 0u)
	{
		scroll_flags = board_output & 0xFu;
		board_output = scroll_flags;
		io_write8(IO_1C0301, scroll_flags);
		init_scroll_state(&ignored, &ignored_2);
		scene_substep++;
	}
}

/* Increments a work-RAM counter by one. */
void advance_timer_count_a(void)
{
	scene_step++;
}

/* Handles event type one by either running a sub-handler with wave-channel ticks or advancing a timer
   counter. */
void handle_event_type_one(uint32_t event_data, uint32_t event_data3, uint32_t event_data4, uint32_t event_data5)
{
	switch ((uint32_t)(int8_t)scene_substep)
	{
	case 0:
		run_event_handler_with_waves(event_data, event_data3, event_data4, event_data5);
		return;
	case 1:
		advance_timer_count_b();
		return;
	}
}

/* Calls a sub-handler and then advances each active wave channel. */
void run_event_handler_with_waves(uint32_t event_data, uint32_t event_data3, uint32_t event_data4, uint32_t event_data5)
{
	dispatch_wave_display_state(event_data, event_data3, event_data4, event_data5);
	tick_wave_channels();
}

/* Increments a work-RAM counter by one. */
void advance_timer_count_b(void)
{
	scene_step++;
}

/* Handles event type two by stepping a sound effect, ticking the volume fade, or running a
   draw-and-dispatch sub-handler. */
void handle_event_type_two(uint32_t event_data, uint32_t event_data2, uint32_t event_data3, uint32_t event_data4, uint32_t event_data5)
{
	switch ((uint32_t)(int8_t)scene_substep)
	{
	case 0:
		play_sound_effect_step();
		return;
	case 1:
		tick_volume_fade_counter();
		return;
	case 2:
		draw_score_and_dispatch_wave(event_data, event_data2, event_data3, event_data4, event_data5);
		return;
	}
}

/* Loads waveform data, plays sound command zero, and advances the sound effect sub-counter while
   resetting the delay counter. */
void play_sound_effect_step(void)
{
	uint8_t sound_byte = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	draw_third_score_digit_row(&ignored, &ignored_2, &ignored_3, &ignored_4);
	sound_byte = 0u;
	queue_or_play_sound(sound_byte, 0u);
	scene_substep++;
	step_timer = 0u;
}

/* Decrements the volume fade delay counter and, when it expires, either advances the sequence or
   subtracts sixteen from the volume level and writes it to the volume register. */
void tick_volume_fade_counter(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t remaining = 0;

	draw_third_score_digit_row(&ignored, &ignored_2, &ignored_3, &ignored_4);
	remaining = step_timer;
	step_timer = remaining - 1u;
	if (remaining > 1u)
		return;
	if (board_output <= 0xFu)
	{
		scene_substep++;
		return;
	}
	board_output -= 0x10u;
	io_write8(IO_1C0301, board_output);
	step_timer = 8u;
}

/* Draws the third score digit row, dispatches a wave command, runs a further sub-handler, and increments
   a frame counter when the flag is clear. */
void draw_score_and_dispatch_wave(uint32_t event_data, uint32_t event_data2, uint32_t event_data3, uint32_t event_data4, uint32_t event_data5)
{
	uint32_t ignored = 0, score_digit_count = 0, wave_spawn_timer = 0;

	draw_third_score_digit_row(&event_data4, &event_data5, &wave_spawn_timer, &score_digit_count);
	dispatch_wave_command(&event_data, &event_data4, &event_data5, &wave_spawn_timer, &score_digit_count, &ignored);
	run_score_screen_frame(event_data, event_data2, event_data3, event_data4, event_data5, wave_spawn_timer, score_digit_count);
	if (boss_encounter_state == 0u)
		scene_step++;
}

/* Handles event type three by stepping a sound effect, finalizing it, running a draw-and-dispatch
   sub-handler, or advancing a timer counter. */
void handle_event_type_three(uint32_t event_data, uint32_t event_data2, uint32_t event_data3, uint32_t event_data4, uint32_t event_data5)
{
	switch ((uint32_t)(int8_t)scene_substep)
	{
	case 0:
		play_sound_effect_step();
		return;
	case 1:
		finalize_sound_effect();
		return;
	case 2:
		run_boss_wave_sequence_step(event_data, event_data2, event_data3, event_data4, event_data5);
		return;
	case 3:
		advance_timer_count_c();
		return;
	}
}

/* Writes the final volume level to the volume register, clears a bit in the sound control register, sets
   the sprite layer priority, and advances the sequence counter. */
void finalize_sound_effect(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	draw_third_score_digit_row(&ignored, &ignored_2, &ignored_3, &ignored_4);
	board_output &= 0xFu;
	io_write8(IO_1C0301, board_output);
	eeprom_port_latch &= 0xEFu;
	io_write8(IO_1C0201, eeprom_port_latch);
	io_write8(PRIORITY_5C070D, 0x20u);
	scene_substep++;
}

/* Draws the score digits, updates the boss wave state, runs the shared wave step, and when the stage is
   not active sets the priority layer, enables a flag, and resets the wave counter. */
void run_boss_wave_sequence_step(uint32_t wave_entity, uint32_t extra_one, uint32_t extra_two, uint32_t spawn_delay, uint32_t speed_x)
{
	uint32_t score_digit_offset = 0, wave_speed_offset = 0;

	draw_third_score_digit_row(&spawn_delay, &speed_x, &wave_speed_offset, &score_digit_offset);
	update_boss_wave_state(&wave_entity, &spawn_delay, &speed_x, &wave_speed_offset, &score_digit_offset);
	run_score_screen_frame(wave_entity, extra_one, extra_two, spawn_delay, speed_x, wave_speed_offset, score_digit_offset);
	if (boss_encounter_state == 0u)
	{
		eeprom_port_latch |= 0x10u;
		io_write8(IO_1C0201, eeprom_port_latch);
		io_write8(PRIORITY_5C070D, 0x32u);
		scene_substep++;
		step_timer = 0u;
	}
}

/* Increments a work-RAM counter by one. */
void advance_timer_count_c(void)
{
	scene_step++;
}

/* Dispatches the current event by its type, starting a bonus stage, resetting the scroll, or advancing
   the second timer counter. */
void dispatch_event_handler_b(void)
{
	switch ((uint32_t)(int8_t)scene_substep)
	{
	case 0:
		start_bonus_stage_round();
		return;
	case 1:
		reset_scroll_preserve_flags();
		return;
	case 2:
		advance_timer_count_d();
		return;
	}
}

/* Increments a work-RAM counter by one. */
void advance_timer_count_d(void)
{
	scene_step++;
}

/* Dispatches to one of three wave subphase handlers based on the current subphase counter: sound effect,
   volume fade, or the boss group step. */
void dispatch_wave_subphase(uint32_t extra_one, uint32_t extra_two, uint32_t extra_three, uint32_t extra_four, uint32_t extra_five)
{
	switch ((uint32_t)(int8_t)scene_substep)
	{
	case 0:
		play_sound_effect_step();
		return;
	case 1:
		tick_volume_fade_counter();
		return;
	case 2:
		step_boss_group_wave(extra_one, extra_two, extra_three, extra_four, extra_five);
		return;
	}
}

/* Draws the score digits, processes the boss group sprite state, runs the shared wave step, and
   increments the wave counter when the stage is not active. */
void step_boss_group_wave(uint32_t extra_one, uint32_t extra_two, uint32_t extra_three, uint32_t extra_four, uint32_t extra_five)
{
	uint32_t score_digit_x_offset = 0, score_digit_y_offset = 0;

	draw_third_score_digit_row(&extra_four, &extra_five, &score_digit_x_offset, &score_digit_y_offset);
	process_boss_group_state();
	run_score_screen_frame(extra_one, extra_two, extra_three, extra_four, extra_five, score_digit_x_offset, score_digit_y_offset);
	if (boss_encounter_state == 0u)
		scene_step++;
}

/* Dispatches the current event by its type, starting a bonus stage, resetting the scroll, or
   incrementing the global frame counter. */
void dispatch_event_handler_c(void)
{
	switch ((uint32_t)(int8_t)scene_substep)
	{
	case 0:
		start_bonus_stage_round();
		return;
	case 1:
		reset_scroll_preserve_flags();
		return;
	case 2:
		advance_event_frame();
		return;
	}
}

/* Increments the global frame counter by one. */
void advance_event_frame(void)
{
	scene_step++;
}

/* Calls the screen-phase routine selected by the current phase counter, covering volume, bonus drawing,
   wave timers, and stage sub-counter reset. */
void dispatch_screen_phase(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	draw_third_score_digit_row(&ignored, &ignored_2, &ignored_3, &ignored_4);
	switch ((uint32_t)(int8_t)scene_minor_step)
	{
	case 0:
		update_volume_timer();
		return;
	case 1:
		draw_bonus_total_labels();
		return;
	case 2:
		draw_bonus_hit_results();
		return;
	case 3:
		draw_bonus_reward_scores();
		return;
	case 4:
		update_wave_timers();
		return;
	case 5:
		reset_stage_subcounters();
		return;
	}
}

/* Decrements a timer and when it expires either advances a stage counter or increments the volume level
   and writes it to the sound port. */
void update_volume_timer(void)
{
	uint8_t remaining = 0;

	remaining = subsubstep_timer;
	subsubstep_timer = remaining - 1u;
	if (remaining > 1u)
		return;
	if (board_output >= 0x70u)
	{
		scene_minor_step++;
		subsubstep_timer = 8u;
		return;
	}
	board_output += 0x10u;
	io_write8(IO_1C0301, board_output);
	subsubstep_timer = 4u;
}

/* On a timer expiry, draws the total score and one-up text labels for all four players, then increments
   the bonus sub-step and resets the timer. */
void draw_bonus_total_labels(void)
{
	uint32_t ignored = 0, ignored_2 = 0, record = 0;
	uint8_t timer_countdown = 0;

	timer_countdown = subsubstep_timer;
	subsubstep_timer = timer_countdown - 1u;
	if (timer_countdown == 1u)
	{
		record = bonus_total_text_ADDRESS;
		draw_mixed_score_record(record, &ignored, &ignored_2);
		record = bonus_1up_text_ADDRESS;
		draw_mixed_score_record(record, &ignored, &ignored_2);
		record = bonus_2up_text_ADDRESS;
		draw_mixed_score_record(record, &ignored, &ignored_2);
		record = bonus_3up_text_ADDRESS;
		draw_mixed_score_record(record, &ignored, &ignored_2);
		record = bonus_4up_text_ADDRESS;
		draw_mixed_score_record(record, &ignored, &ignored_2);
		scene_minor_step++;
		subsubstep_timer = 0xA0u;
	}
}

/* On a timer countdown, clears or draws per-player hit and perfect bonus results with score digits and
   text rows based on which players achieved hits. */
void draw_bonus_hit_results(void)
{
	uint8_t priority = 0, score_value = 0;
	uint32_t a4 = 0, command_data = 0, ignored = 0, ignored_2 = 0, record = 0, result_text_line = 0;
	uint8_t substep_countdown = 0;

	substep_countdown = subsubstep_timer;
	subsubstep_timer = substep_countdown - 1u;
	if (substep_countdown == 1u)
	{
		scene_minor_step++;
		return;
	}
	if ((subsubstep_timer & 0xFu) < 4u)
	{
		if ((players_playing & 1u) != 0u)
		{
			command_data = bonus_hits_1up_text_ADDRESS;
			clear_score_display(command_data);
		}
		if ((players_playing & 2u) != 0u)
		{
			command_data = bonus_hits_2up_text_ADDRESS;
			clear_score_display(command_data);
		}
		if ((players_playing & 4u) != 0u)
		{
			command_data = bonus_hits_3up_text_ADDRESS;
			clear_score_display(command_data);
		}
		if ((players_playing & 8u) != 0u)
		{
			command_data = bonus_hits_4up_text_ADDRESS;
			clear_score_display(command_data);
		}
		return;
	}
	if ((players_playing & 1u) != 0u)
	{
		if (bonus_hits_p1 != 0x32u)
		{
			record = bonus_hits_1up_text_ADDRESS;
			draw_mixed_score_record(record, &ignored, &ignored_2);
			priority = rom_006DE0;
			score_value = bonus_hits_p1;
			result_text_line = bonus_hits_1up_text + 0x10u;
			tile_ram_cursor = result_text_line;
			clear_text_tile_and_draw_row(priority, score_value, result_text_line);
		}
		else
		{
			record = bonus_perfect_1up_text_ADDRESS;
			draw_mixed_score_record(record, &ignored, &ignored_2);
		}
	}
	if ((players_playing & 2u) != 0u)
	{
		if (bonus_hits_p2 != 0x32u)
		{
			record = bonus_hits_2up_text_ADDRESS;
			draw_mixed_score_record(record, &ignored, &ignored_2);
			priority = rom_006DEE;
			score_value = bonus_hits_p2;
			a4 = bonus_hits_2up_text + 0x10u;
			tile_ram_cursor = a4;
			clear_text_tile_and_draw_row(priority, score_value, a4);
		}
		else
		{
			record = bonus_perfect_2up_text_ADDRESS;
			draw_mixed_score_record(record, &ignored, &ignored_2);
		}
	}
	if ((players_playing & 4u) != 0u)
	{
		if (bonus_hits_p3 != 0x32u)
		{
			record = bonus_hits_3up_text_ADDRESS;
			draw_mixed_score_record(record, &ignored, &ignored_2);
			priority = rom_006DFC;
			score_value = bonus_hits_p3;
			a4 = bonus_hits_3up_text + 0x10u;
			tile_ram_cursor = a4;
			clear_text_tile_and_draw_row(priority, score_value, a4);
		}
		else
		{
			record = bonus_perfect_3up_text_ADDRESS;
			draw_mixed_score_record(record, &ignored, &ignored_2);
		}
	}
	if ((players_playing & 8u) == 0u)
		return;
	if (bonus_hits_p4 != 0x32u)
	{
		record = bonus_hits_4up_text_ADDRESS;
		draw_mixed_score_record(record, &ignored, &ignored_2);
		priority = rom_006E0A;
		score_value = bonus_hits_p4;
		a4 = bonus_hits_4up_text + 0x10u;
		tile_ram_cursor = a4;
		clear_text_tile_and_draw_row(priority, score_value, a4);
	}
	else
	{
		record = bonus_perfect_4up_text_ADDRESS;
		draw_mixed_score_record(record, &ignored, &ignored_2);
	}
}

/* Draws the bonus reward text and each player's bonus score digits based on which players are active. */
void draw_bonus_reward_scores(void)
{
	uint8_t priority = 0;
	uint16_t bonus_hits_scaled = 0, d7 = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, record = 0, score_digits_offset = 0;

	record = bonus_reward_text_ADDRESS;
	draw_mixed_score_record(record, &ignored, &ignored_2);
	if ((players_playing & 1u) != 0u)
	{
		record = text_006fae_ADDRESS;
		draw_mixed_score_record(record, &score_digits_offset, &ignored_2);
		bonus_hits_scaled = bonus_hits_p1;
		if (bonus_hits_scaled == 0x32u)
		{
			bonus_hits_scaled = (uint8_t)((uint32_t)bonus_hits_scaled << 1);
			bonus_hits_p1 = (uint8_t)bonus_hits_scaled;
		}
		bonus_hits_scaled = (uint16_t)(bonus_hits_scaled * 0x12Cu);
		priority = 3u;
		draw_bonus_score_row(priority, bonus_hits_scaled, score_digits_offset);
		bonus_payout_p1 = bonus_hits_p1 * 3u;
	}
	if ((players_playing & 2u) != 0u)
	{
		record = text_006fb6_ADDRESS;
		draw_mixed_score_record(record, &a4, &ignored_2);
		d7 = bonus_hits_p2;
		if (d7 == 0x32u)
		{
			d7 = (uint8_t)((uint32_t)d7 << 1);
			bonus_hits_p2 = (uint8_t)d7;
		}
		d7 = (uint16_t)(d7 * 0x12Cu);
		priority = 3u;
		draw_bonus_score_row(priority, d7, a4);
		bonus_payout_p2 = bonus_hits_p2 * 3u;
	}
	if ((players_playing & 4u) != 0u)
	{
		record = text_006fbe_ADDRESS;
		draw_mixed_score_record(record, &a4, &ignored_2);
		d7 = bonus_hits_p3;
		if (d7 == 0x32u)
		{
			d7 = (uint8_t)((uint32_t)d7 << 1);
			bonus_hits_p3 = (uint8_t)d7;
		}
		d7 = (uint16_t)(d7 * 0x12Cu);
		priority = 3u;
		draw_bonus_score_row(priority, d7, a4);
		bonus_payout_p3 = bonus_hits_p3 * 3u;
	}
	if ((players_playing & 8u) == 0u)
	{
		scene_minor_step++;
		subsubstep_timer = 0x20u;
		minor_step_timer = 0u;
		return;
	}
	record = text_006fc6_ADDRESS;
	draw_mixed_score_record(record, &a4, &ignored_2);
	d7 = bonus_hits_p4;
	if (d7 == 0x32u)
	{
		d7 = (uint8_t)((uint32_t)d7 << 1);
		bonus_hits_p4 = (uint8_t)d7;
	}
	d7 = (uint16_t)(d7 * 0x12Cu);
	priority = 3u;
	draw_bonus_score_row(priority, d7, a4);
	bonus_payout_p4 = bonus_hits_p4 * 3u;
	scene_minor_step++;
	subsubstep_timer = 0x20u;
	minor_step_timer = 0u;
}

/* Decrements the wave timer and, when it expires, plays queued wave sound commands for each active
   channel before resetting the timer. */
void update_wave_timers(void)
{
	uint8_t sound_byte = 0;
	uint16_t value = 0;
	uint8_t subsubstep_countdown = 0;

	subsubstep_countdown = subsubstep_timer;
	subsubstep_timer = subsubstep_countdown - 1u;
	if (subsubstep_countdown > 1u)
		return;
	if ((players_playing & 1u) != 0u && bonus_payout_p1 != 0u)
	{
		value = 0x412u;
		advance_wave_buffer(value);
		bonus_payout_p1--;
	}
	if ((players_playing & 2u) != 0u && bonus_payout_p2 != 0u)
	{
		value = 0x422u;
		advance_wave_buffer(value);
		bonus_payout_p2--;
	}
	if ((players_playing & 4u) != 0u && bonus_payout_p3 != 0u)
	{
		value = 0x442u;
		advance_wave_buffer(value);
		bonus_payout_p3--;
	}
	if ((players_playing & 8u) != 0u && bonus_payout_p4 != 0u)
	{
		value = 0x482u;
		advance_wave_buffer(value);
		bonus_payout_p4--;
	}
	if ((minor_step_timer & 1u) == 0u)
	{
		sound_byte = 0x25u;
		queue_or_play_sound(sound_byte, 0u);
	}
	subsubstep_timer = 2u;
	minor_step_timer--;
	if ((uint16_t)(bonus_payout_p1 + bonus_payout_p2 + bonus_payout_p3 + bonus_payout_p4) == 0u)
	{
		scene_minor_step++;
		subsubstep_timer = 0x10u;
	}
}

/* Decrements a timer and when it reaches one, resets the stage sub-counters to zero. */
void reset_stage_subcounters(void)
{
	uint8_t saved_subsubstep_timer = 0;

	saved_subsubstep_timer = subsubstep_timer;
	subsubstep_timer = saved_subsubstep_timer - 1u;
	if (saved_subsubstep_timer == 1u)
	{
		scene_substep++;
		scene_subsubstep = 0u;
		scene_minor_step = 0u;
	}
}
