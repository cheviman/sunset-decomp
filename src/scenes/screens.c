/**
 *    Name:        scenes/screens.c
 *    Description: the screens between the game's phases
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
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
	switch ((uint32_t)(int8_t)unk_104300)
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
	switch ((uint32_t)(int8_t)unk_104009)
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
	unk_104136++;
	value = 7u;
	advance_wave_buffer(value);
	unk_104009++;
	clear_all_display_ram();
}

/* Re-applies the current scroll flags and resets the scroll layers, then increments the scroll event
   counter, when the reset flag is clear. */
void reset_scroll_preserve_flags(void)
{
	uint8_t d7 = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	if (unk_104136 == 0u)
	{
		d7 = unk_1040A0 & 0xFu;
		unk_1040A0 = d7;
		io_write8(IO_1C0301, d7);
		init_scroll_state(&ignored, &ignored_2);
		unk_104009++;
	}
}

/* Increments a work-RAM counter by one. */
void advance_timer_count_a(void)
{
	unk_104007++;
}

/* Handles event type one by either running a sub-handler with wave-channel ticks or advancing a timer
   counter. */
void handle_event_type_one(uint32_t event_data, uint32_t event_data3, uint32_t event_data4, uint32_t event_data5)
{
	switch ((uint32_t)(int8_t)unk_104009)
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
	unk_104007++;
}

/* Handles event type two by stepping a sound effect, ticking the volume fade, or running a
   draw-and-dispatch sub-handler. */
void handle_event_type_two(uint32_t event_data, uint32_t event_data2, uint32_t event_data3, uint32_t event_data4, uint32_t event_data5)
{
	switch ((uint32_t)(int8_t)unk_104009)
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
	unk_104009++;
	unk_104008 = 0u;
}

/* Decrements the volume fade delay counter and, when it expires, either advances the sequence or
   subtracts sixteen from the volume level and writes it to the volume register. */
void tick_volume_fade_counter(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t t1 = 0;

	draw_third_score_digit_row(&ignored, &ignored_2, &ignored_3, &ignored_4);
	t1 = unk_104008;
	unk_104008 = t1 - 1u;
	if (t1 > 1u)
		return;
	if (unk_1040A0 <= 0xFu)
	{
		unk_104009++;
		return;
	}
	unk_1040A0 -= 0x10u;
	io_write8(IO_1C0301, unk_1040A0);
	unk_104008 = 8u;
}

/* Draws the third score digit row, dispatches a wave command, runs a further sub-handler, and increments
   a frame counter when the flag is clear. */
void draw_score_and_dispatch_wave(uint32_t event_data, uint32_t event_data2, uint32_t event_data3, uint32_t event_data4, uint32_t event_data5)
{
	uint32_t a5 = 0, d5 = 0, ignored = 0;

	draw_third_score_digit_row(&event_data4, &event_data5, &d5, &a5);
	dispatch_wave_command(&event_data, &event_data4, &event_data5, &d5, &a5, &ignored);
	run_score_screen_frame(event_data, event_data2, event_data3, event_data4, event_data5, d5, a5);
	if (unk_106157 == 0u)
		unk_104007++;
}

/* Handles event type three by stepping a sound effect, finalizing it, running a draw-and-dispatch
   sub-handler, or advancing a timer counter. */
void handle_event_type_three(uint32_t event_data, uint32_t event_data2, uint32_t event_data3, uint32_t event_data4, uint32_t event_data5)
{
	switch ((uint32_t)(int8_t)unk_104009)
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
	unk_1040A0 &= 0xFu;
	io_write8(IO_1C0301, unk_1040A0);
	unk_1040AD &= 0xEFu;
	io_write8(IO_1C0201, unk_1040AD);
	io_write8(PRIORITY_5C070D, 0x20u);
	unk_104009++;
}

/* Draws the score digits, updates the boss wave state, runs the shared wave step, and when the stage is
   not active sets the priority layer, enables a flag, and resets the wave counter. */
void run_boss_wave_sequence_step(uint32_t wave_entity, uint32_t extra_one, uint32_t extra_two, uint32_t spawn_delay, uint32_t speed_x)
{
	uint32_t a5 = 0, d5 = 0;

	draw_third_score_digit_row(&spawn_delay, &speed_x, &d5, &a5);
	update_boss_wave_state(&wave_entity, &spawn_delay, &speed_x, &d5, &a5);
	run_score_screen_frame(wave_entity, extra_one, extra_two, spawn_delay, speed_x, d5, a5);
	if (unk_106157 == 0u)
	{
		unk_1040AD |= 0x10u;
		io_write8(IO_1C0201, unk_1040AD);
		io_write8(PRIORITY_5C070D, 0x32u);
		unk_104009++;
		unk_104008 = 0u;
	}
}

/* Increments a work-RAM counter by one. */
void advance_timer_count_c(void)
{
	unk_104007++;
}

/* Dispatches the current event by its type, starting a bonus stage, resetting the scroll, or advancing
   the second timer counter. */
void dispatch_event_handler_b(void)
{
	switch ((uint32_t)(int8_t)unk_104009)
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
	unk_104007++;
}

/* Dispatches to one of three wave subphase handlers based on the current subphase counter: sound effect,
   volume fade, or the boss group step. */
void dispatch_wave_subphase(uint32_t extra_one, uint32_t extra_two, uint32_t extra_three, uint32_t extra_four, uint32_t extra_five)
{
	switch ((uint32_t)(int8_t)unk_104009)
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
	uint32_t a5 = 0, d5 = 0;

	draw_third_score_digit_row(&extra_four, &extra_five, &d5, &a5);
	process_boss_group_state();
	run_score_screen_frame(extra_one, extra_two, extra_three, extra_four, extra_five, d5, a5);
	if (unk_106157 == 0u)
		unk_104007++;
}

/* Dispatches the current event by its type, starting a bonus stage, resetting the scroll, or
   incrementing the global frame counter. */
void dispatch_event_handler_c(void)
{
	switch ((uint32_t)(int8_t)unk_104009)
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
	unk_104007++;
}

/* Calls the screen-phase routine selected by the current phase counter, covering volume, bonus drawing,
   wave timers, and stage sub-counter reset. */
void dispatch_screen_phase(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	draw_third_score_digit_row(&ignored, &ignored_2, &ignored_3, &ignored_4);
	switch ((uint32_t)(int8_t)unk_10400D)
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
	uint8_t t1 = 0;

	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 > 1u)
		return;
	if (unk_1040A0 >= 0x70u)
	{
		unk_10400D++;
		unk_10400C = 8u;
		return;
	}
	unk_1040A0 += 0x10u;
	io_write8(IO_1C0301, unk_1040A0);
	unk_10400C = 4u;
}

/* On a timer expiry, draws the total score and one-up text labels for all four players, then increments
   the bonus sub-step and resets the timer. */
void draw_bonus_total_labels(void)
{
	uint32_t ignored = 0, ignored_2 = 0, record = 0;
	uint8_t t1 = 0;

	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 == 1u)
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
		unk_10400D++;
		unk_10400C = 0xA0u;
	}
}

/* On a timer countdown, clears or draws per-player hit and perfect bonus results with score digits and
   text rows based on which players achieved hits. */
void draw_bonus_hit_results(void)
{
	uint8_t priority = 0, score_value = 0;
	uint32_t a4 = 0, command_data = 0, ignored = 0, ignored_2 = 0, record = 0;
	uint8_t t1 = 0;

	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 == 1u)
	{
		unk_10400D++;
		return;
	}
	if ((unk_10400C & 0xFu) < 4u)
	{
		if ((unk_104170 & 1u) != 0u)
		{
			command_data = bonus_hits_1up_text_ADDRESS;
			clear_score_display(command_data);
		}
		if ((unk_104170 & 2u) != 0u)
		{
			command_data = bonus_hits_2up_text_ADDRESS;
			clear_score_display(command_data);
		}
		if ((unk_104170 & 4u) != 0u)
		{
			command_data = bonus_hits_3up_text_ADDRESS;
			clear_score_display(command_data);
		}
		if ((unk_104170 & 8u) != 0u)
		{
			command_data = bonus_hits_4up_text_ADDRESS;
			clear_score_display(command_data);
		}
		return;
	}
	if ((unk_104170 & 1u) != 0u)
	{
		if (unk_105820 != 0x32u)
		{
			record = bonus_hits_1up_text_ADDRESS;
			draw_mixed_score_record(record, &ignored, &ignored_2);
			priority = rom_006DE0;
			score_value = unk_105820;
			a4 = bonus_hits_1up_text + 0x10u;
			r52 = a4;
			clear_text_tile_and_draw_row(priority, score_value, a4);
		}
		else
		{
			record = bonus_perfect_1up_text_ADDRESS;
			draw_mixed_score_record(record, &ignored, &ignored_2);
		}
	}
	if ((unk_104170 & 2u) != 0u)
	{
		if (unk_105821 != 0x32u)
		{
			record = bonus_hits_2up_text_ADDRESS;
			draw_mixed_score_record(record, &ignored, &ignored_2);
			priority = rom_006DEE;
			score_value = unk_105821;
			a4 = bonus_hits_2up_text + 0x10u;
			r52 = a4;
			clear_text_tile_and_draw_row(priority, score_value, a4);
		}
		else
		{
			record = bonus_perfect_2up_text_ADDRESS;
			draw_mixed_score_record(record, &ignored, &ignored_2);
		}
	}
	if ((unk_104170 & 4u) != 0u)
	{
		if (unk_105822 != 0x32u)
		{
			record = bonus_hits_3up_text_ADDRESS;
			draw_mixed_score_record(record, &ignored, &ignored_2);
			priority = rom_006DFC;
			score_value = unk_105822;
			a4 = bonus_hits_3up_text + 0x10u;
			r52 = a4;
			clear_text_tile_and_draw_row(priority, score_value, a4);
		}
		else
		{
			record = bonus_perfect_3up_text_ADDRESS;
			draw_mixed_score_record(record, &ignored, &ignored_2);
		}
	}
	if ((unk_104170 & 8u) == 0u)
		return;
	if (unk_105823 != 0x32u)
	{
		record = bonus_hits_4up_text_ADDRESS;
		draw_mixed_score_record(record, &ignored, &ignored_2);
		priority = rom_006E0A;
		score_value = unk_105823;
		a4 = bonus_hits_4up_text + 0x10u;
		r52 = a4;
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
	uint16_t d7 = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, record = 0;

	record = bonus_reward_text_ADDRESS;
	draw_mixed_score_record(record, &ignored, &ignored_2);
	if ((unk_104170 & 1u) != 0u)
	{
		record = text_006fae_ADDRESS;
		draw_mixed_score_record(record, &a4, &ignored_2);
		d7 = unk_105820;
		if (d7 == 0x32u)
		{
			d7 = (uint8_t)((uint32_t)d7 << 1);
			unk_105820 = (uint8_t)d7;
		}
		d7 = (uint16_t)(d7 * 0x12Cu);
		priority = 3u;
		draw_bonus_score_row(priority, d7, a4);
		unk_105824 = unk_105820 * 3u;
	}
	if ((unk_104170 & 2u) != 0u)
	{
		record = text_006fb6_ADDRESS;
		draw_mixed_score_record(record, &a4, &ignored_2);
		d7 = unk_105821;
		if (d7 == 0x32u)
		{
			d7 = (uint8_t)((uint32_t)d7 << 1);
			unk_105821 = (uint8_t)d7;
		}
		d7 = (uint16_t)(d7 * 0x12Cu);
		priority = 3u;
		draw_bonus_score_row(priority, d7, a4);
		unk_105826 = unk_105821 * 3u;
	}
	if ((unk_104170 & 4u) != 0u)
	{
		record = text_006fbe_ADDRESS;
		draw_mixed_score_record(record, &a4, &ignored_2);
		d7 = unk_105822;
		if (d7 == 0x32u)
		{
			d7 = (uint8_t)((uint32_t)d7 << 1);
			unk_105822 = (uint8_t)d7;
		}
		d7 = (uint16_t)(d7 * 0x12Cu);
		priority = 3u;
		draw_bonus_score_row(priority, d7, a4);
		unk_105828 = unk_105822 * 3u;
	}
	if ((unk_104170 & 8u) == 0u)
	{
		unk_10400D++;
		unk_10400C = 0x20u;
		unk_10400E = 0u;
		return;
	}
	record = text_006fc6_ADDRESS;
	draw_mixed_score_record(record, &a4, &ignored_2);
	d7 = unk_105823;
	if (d7 == 0x32u)
	{
		d7 = (uint8_t)((uint32_t)d7 << 1);
		unk_105823 = (uint8_t)d7;
	}
	d7 = (uint16_t)(d7 * 0x12Cu);
	priority = 3u;
	draw_bonus_score_row(priority, d7, a4);
	unk_10582A = unk_105823 * 3u;
	unk_10400D++;
	unk_10400C = 0x20u;
	unk_10400E = 0u;
}

/* Decrements the wave timer and, when it expires, plays queued wave sound commands for each active
   channel before resetting the timer. */
void update_wave_timers(void)
{
	uint8_t sound_byte = 0;
	uint16_t value = 0;
	uint8_t t1 = 0;

	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 > 1u)
		return;
	if ((unk_104170 & 1u) != 0u && unk_105824 != 0u)
	{
		value = 0x412u;
		advance_wave_buffer(value);
		unk_105824--;
	}
	if ((unk_104170 & 2u) != 0u && unk_105826 != 0u)
	{
		value = 0x422u;
		advance_wave_buffer(value);
		unk_105826--;
	}
	if ((unk_104170 & 4u) != 0u && unk_105828 != 0u)
	{
		value = 0x442u;
		advance_wave_buffer(value);
		unk_105828--;
	}
	if ((unk_104170 & 8u) != 0u && unk_10582A != 0u)
	{
		value = 0x482u;
		advance_wave_buffer(value);
		unk_10582A--;
	}
	if ((unk_10400E & 1u) == 0u)
	{
		sound_byte = 0x25u;
		queue_or_play_sound(sound_byte, 0u);
	}
	unk_10400C = 2u;
	unk_10400E--;
	if ((uint16_t)(unk_105824 + unk_105826 + unk_105828 + unk_10582A) == 0u)
	{
		unk_10400D++;
		unk_10400C = 0x10u;
	}
}

/* Decrements a timer and when it reaches one, resets the stage sub-counters to zero. */
void reset_stage_subcounters(void)
{
	uint8_t t1 = 0;

	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 == 1u)
	{
		unk_104009++;
		unk_10400B = 0u;
		unk_10400D = 0u;
	}
}
