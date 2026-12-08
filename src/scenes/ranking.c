/**
 *    Name:        scenes/ranking.c
 *    Description: the ranking: the players' names and scores
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs the main game loop each frame, updating the layer priority, display list, scroll layers, and wave
   channels, dispatching the stage handler, and processing player joins. */
void run_main_game_loop(uint32_t stage_state, uint32_t display_list, uint32_t camera_state)
{
	uint8_t d7 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t t1 = 0;

	if (unk_105805 == 0u)
	{
		t1 = unk_105801;
		d7 = t1;
		if (t1 != 0u)
		{
			unk_105801--;
			if ((d7 & 3u) != 0u)
			{
				io_write8(PRIORITY_5C0713, 4u);
				io_write8(PRIORITY_5C0715, 0x25u);
			}
			else
			{
				io_write8(PRIORITY_5C0713, 0xCu);
				io_write8(PRIORITY_5C0715, 0x36u);
			}
			display_list = process_display_list(display_list);
			update_scroll_layer_values(0u);
			propagate_pending_flag();
			skip_main_loop_step();
			switch ((uint32_t)(int8_t)unk_104007)
			{
			case 0:
				run_gameplay_stage(stage_state, display_list, camera_state);
				break;
			case 1:
				update_scoreboard_percentages(stage_state, display_list, camera_state);
				break;
			case 2:
				render_scoreboard_screen(stage_state, display_list, camera_state);
				break;
			case 3:
				show_bounty_results_screen(stage_state, display_list, camera_state);
				break;
			case 4:
				play_bounty_reward_sounds(stage_state, display_list, camera_state);
				break;
			case 5:
				end_bounty_tally_delay(stage_state, display_list, camera_state);
				break;
			case 6:
				stop_waveform_sequence();
				break;
			}
			tick_wave_channels();
			update_boss_entrance_timer();
			process_player_joins(&ignored, &ignored_2, &ignored_3, &ignored_4);
			return;
		}
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x25u);
		display_list = process_display_list(display_list);
		update_scroll_layer_values(0u);
		propagate_pending_flag();
		skip_main_loop_step();
		switch ((uint32_t)(int8_t)unk_104007)
		{
		case 0:
			run_gameplay_stage(stage_state, display_list, camera_state);
			break;
		case 1:
			update_scoreboard_percentages(stage_state, display_list, camera_state);
			break;
		case 2:
			render_scoreboard_screen(stage_state, display_list, camera_state);
			break;
		case 3:
			show_bounty_results_screen(stage_state, display_list, camera_state);
			break;
		case 4:
			play_bounty_reward_sounds(stage_state, display_list, camera_state);
			break;
		case 5:
			end_bounty_tally_delay(stage_state, display_list, camera_state);
			break;
		case 6:
			stop_waveform_sequence();
			break;
		}
		tick_wave_channels();
		update_boss_entrance_timer();
		process_player_joins(&ignored, &ignored_2, &ignored_3, &ignored_4);
		return;
	}
	display_list = process_display_list(display_list);
	update_scroll_layer_values(0u);
	propagate_pending_flag();
	skip_main_loop_step();
	switch ((uint32_t)(int8_t)unk_104007)
	{
	case 0:
		run_gameplay_stage(stage_state, display_list, camera_state);
		break;
	case 1:
		update_scoreboard_percentages(stage_state, display_list, camera_state);
		break;
	case 2:
		render_scoreboard_screen(stage_state, display_list, camera_state);
		break;
	case 3:
		show_bounty_results_screen(stage_state, display_list, camera_state);
		break;
	case 4:
		play_bounty_reward_sounds(stage_state, display_list, camera_state);
		break;
	case 5:
		end_bounty_tally_delay(stage_state, display_list, camera_state);
		break;
	case 6:
		stop_waveform_sequence();
		break;
	}
	tick_wave_channels();
	update_boss_entrance_timer();
	process_player_joins(&ignored, &ignored_2, &ignored_3, &ignored_4);
}

/* Runs the standard gameplay stage, drawing the score digits, ticking a countdown timer, rendering the
   scroll and camera, then processing the stage objects. */
void run_gameplay_stage(uint32_t stage_state, uint32_t display_list, uint32_t camera_state)
{
	uint16_t value = 0;
	uint32_t a5 = 0, d0 = 0, d1 = 0, d5 = 0;
	uint8_t t1 = 0;

	draw_third_score_digit_row(&display_list, &camera_state, &d5, &a5);
	if (unk_104006 != 0u)
	{
		t1 = unk_104006;
		unk_104006 = t1 - 1u;
		if (t1 == 1u)
		{
			value = 0xFC3u;
			advance_wave_buffer(value);
		}
	}
	render_scroll_and_camera(&d0, &d1, &stage_state, &display_list, &camera_state, &d5, &a5);
	run_score_screen_frame(d0, d1, stage_state, display_list, camera_state, d5, a5);
}

/* Renders the score display, then computes each player's percentage of the total score and distributes
   rounding remainders so the four percentages add to exactly one hundred. */
void update_scoreboard_percentages(uint32_t scroll_command_byte, uint32_t camera_x, uint32_t camera_y)
{
	uint8_t d0_3 = 0, d6 = 0;
	uint16_t d0_2 = 0, d5_2 = 0, d7 = 0;
	uint32_t a5 = 0, a6 = 0, d0 = 0, d1 = 0, d2 = 0, d3 = 0, d4 = 0, d5 = 0;
	uint16_t t1 = 0;

	draw_third_score_digit_row(&camera_x, &camera_y, &d5, &a5);
	unk_104007++;
	unk_104309 = 0u;
	unk_104006 = 0u;
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x25u);
	io_write8(PRIORITY_5C070B, 0x26u);
	render_scroll_and_camera(&d0, &d1, &scroll_command_byte, &camera_x, &camera_y, &d5, &a5);
	run_score_screen_frame(d0, d1, scroll_command_byte, camera_x, camera_y, d5, a5);
	clear_extra_sprite_slots();
	d1 = unk_10585A;
	d2 = unk_10585C;
	d3 = unk_10585E;
	d4 = unk_105860;
	t1 = d1 + d2 + d3 + d4;
	d0_2 = t1;
	if (t1 == 0u)
	{
		unk_105862 = 0u;
		unk_105864 = 0u;
		unk_105866 = 0u;
		unk_105868 = 0u;
		d0_3 = 0u;
	}
	else
	{
		d1 = d1 << 8;
		d1 = d0_2 == 0u ? d1 : m68k_divu(d1, d0_2);
		if (d0_2 == 0u)
			halt_forever();
		d1 = (uint16_t)d1 * 0x64u;
		unk_105862 = d1;
		d2 = d2 << 8;
		d2 = d0_2 == 0u ? d2 : m68k_divu(d2, d0_2);
		if (d0_2 == 0u)
			halt_forever();
		d2 = (uint16_t)d2 * 0x64u;
		unk_105864 = d2;
		d3 = d3 << 8;
		d3 = d0_2 == 0u ? d3 : m68k_divu(d3, d0_2);
		if (d0_2 == 0u)
			halt_forever();
		d3 = (uint16_t)d3 * 0x64u;
		unk_105866 = d3;
		d4 = d4 << 8;
		d4 = d0_2 == 0u ? d4 : m68k_divu(d4, d0_2);
		if (d0_2 == 0u)
			halt_forever();
		d4 = (uint16_t)d4 * 0x64u;
		unk_105868 = d4;
		d0_3 = (uint8_t)(uint16_t)(0u - (((uint16_t)d1 >> 8) + ((uint16_t)d2 >> 8) + ((uint16_t)d3 >> 8) + ((uint16_t)d4 >> 8)) + 0x64u);
	}
	d5_2 = 0u;
	a6 = unk_105862_ADDRESS;
	a5 = unk_10586A_ADDRESS;
	unk_10586A = 0u;
	d7 = 0u;
	do
	{
		if ((unk_104170 & shl32(1u, (int)(d5_2 & 7u))) != 0u)
		{
			d6 = mem_read8(a5);
			if (d6 <= mem_read8(a6))
			{
				if (d6 < mem_read8(a6))
				{
					d7 = (uint16_t)d5_2;
					a5 = a6;
				}
				else if (d6 > 1u)
				{
					if (mem_read16(a5) <= mem_read16(a6))
					{
						mem_write8(a5, mem_read8(a5) - 1u);
						mem_write8(a6, mem_read8(a6) + 1u);
						mem_write8(a6 + 1u, 0u);
						d7 = (uint16_t)d5_2;
						a5 = a6;
					}
					else
					{
						mem_write8(a5, mem_read8(a5) + 1u);
						mem_write8(a5 + 1u, 0u);
						mem_write8(a6, mem_read8(a6) - 1u);
					}
				}
				else if (mem_read16(a5) <= mem_read16(a6))
				{
					d7 = (uint16_t)d5_2;
					a5 = a6;
				}
			}
		}
		d5_2++;
		a6 += 2u;
	} while (d5_2 < 4u);
	mem_write8(a5, mem_read8(a5) + d0_3);
	unk_105810 = TABLE8(data_005302, (uint32_t)(int16_t)d7);
}

/* Draws the score digits and renders the scroll layers and sprites for the scoreboard display without
   updating the percentage totals. */
void render_scoreboard_screen(uint32_t scroll_command_byte, uint32_t camera_x, uint32_t camera_y)
{
	uint32_t a5 = 0, d0 = 0, d1 = 0, d5 = 0;

	draw_third_score_digit_row(&camera_x, &camera_y, &d5, &a5);
	render_scroll_and_camera(&d0, &d1, &scroll_command_byte, &camera_x, &camera_y, &d5, &a5);
	run_score_screen_frame_alt(d0, d1, scroll_command_byte, camera_x, camera_y, d5, a5);
}

/* Draws the bounty results screen, fading in the scroll and showing the wanted outlaw's name, reward,
   and per-player score tallies with 1UP/2UP/3UP/4UP ratios. */
void show_bounty_results_screen(uint32_t camera_x, uint32_t camera_y, uint32_t vertical_speed)
{
	uint32_t extend = 0;
	uint8_t digit_count = 0;
	uint16_t d7 = 0;
	uint32_t a4 = 0, a5 = 0, d0 = 0, d1 = 0, d5 = 0, data_pointer = 0, ignored = 0, ignored_2 = 0, record = 0;
	uint8_t t1 = 0;

	draw_third_score_digit_row(&camera_y, &vertical_speed, &d5, &a5);
	if (unk_104309 != 0u)
	{
		t1 = unk_104006;
		unk_104006 = t1 - 1u;
		if (t1 > 1u)
		{
			render_scroll_and_camera(&d0, &d1, &camera_x, &camera_y, &vertical_speed, &d5, &a5);
			run_score_screen_frame_alt(d0, d1, camera_x, camera_y, vertical_speed, d5, a5);
			return;
		}
		if (unk_1040A0 < 0x70u)
		{
			unk_1040A0 += 0x10u;
			io_write8(IO_1C0301, unk_1040A0);
			unk_104006 = 8u;
			render_scroll_and_camera(&d0, &d1, &camera_x, &camera_y, &vertical_speed, &d5, &a5);
			run_score_screen_frame_alt(d0, d1, camera_x, camera_y, vertical_speed, d5, a5);
			return;
		}
		unk_104007++;
		d7 = unk_105810 & 0xFu;
		record = tally_player_texts[data_0054e4[d7]];
		draw_mixed_score_record(record, &ignored, &ignored_2);
		d7 = unk_105810 & 0xFu;
		d7 = (uint16_t)((uint32_t)data_0054e4[d7] << 2);
		record = tally_name_texts[((d7 & ~0xFFu) | mem_read8(data_00552c[d7 / 4u])) & 0x3FFFu];
		draw_mixed_score_record(record, &ignored, &ignored_2);
		record = tally_reward_texts[unk_104300];
		draw_mixed_score_record(record, &ignored, &a5);
		unk_104006 = 0u;
		if (unk_105862 != 0u || (unk_104170 & 1u) != 0u)
		{
			unk_104006++;
			data_pointer = tally_ratio_1up_text_ADDRESS;
			read_hex_word_from_data(&a4, &data_pointer, &extend);
			digit_count = (uint8_t)(unk_105862 >> 8u);
			a4 = (a4 & ~0xFFFFu) | (r52 & 0xFFFFu);
			write_score_digit_row(digit_count, a4, &d5, &a5);
		}
		if (unk_105864 != 0u || (unk_104170 & 2u) != 0u)
		{
			unk_104006++;
			data_pointer = tally_ratio_2up_text_ADDRESS;
			read_hex_word_from_data(&a4, &data_pointer, &extend);
			digit_count = (uint8_t)(unk_105864 >> 8u);
			a4 = (a4 & ~0xFFFFu) | (r52 & 0xFFFFu);
			write_score_digit_row(digit_count, a4, &d5, &a5);
		}
		if (unk_105866 != 0u || (unk_104170 & 4u) != 0u)
		{
			unk_104006++;
			data_pointer = tally_ratio_3up_text_ADDRESS;
			read_hex_word_from_data(&a4, &data_pointer, &extend);
			digit_count = (uint8_t)(unk_105866 >> 8u);
			a4 = (a4 & ~0xFFFFu) | (r52 & 0xFFFFu);
			write_score_digit_row(digit_count, a4, &d5, &a5);
		}
		if (unk_105868 != 0u || (unk_104170 & 8u) != 0u)
		{
			unk_104006++;
			data_pointer = tally_ratio_4up_text_ADDRESS;
			read_hex_word_from_data(&a4, &data_pointer, &extend);
			digit_count = (uint8_t)(unk_105868 >> 8u);
			a4 = (a4 & ~0xFFFFu) | (r52 & 0xFFFFu);
			write_score_digit_row(digit_count, a4, &d5, &a5);
		}
		if (unk_104006 != 0u)
		{
			data_pointer = tally_ratio_text_ADDRESS;
			read_hex_word_from_data(&ignored, &data_pointer, &extend);
		}
		unk_104006 = 0u;
		unk_105814 = 0x64u;
		unk_105812 = 0x20u;
	}
	render_scroll_and_camera(&d0, &d1, &camera_x, &camera_y, &vertical_speed, &d5, &a5);
	run_score_screen_frame_alt(d0, d1, camera_x, camera_y, vertical_speed, d5, a5);
}

/* Writes a score digit row to VRAM, encoding the digit count in BCD and appending a command terminator. */
void write_score_digit_row(uint8_t digit_count, uint32_t output_buffer, uint32_t *p_vram_pointer, uint32_t *p_bcd_result)
{
	uint8_t digit_value = 0;

	mem_write8(output_buffer, 0x81u);
	output_buffer++;
	mem_write8(output_buffer, 0xF5u);
	digit_value = 4u;
	output_buffer++;
	write_digit_row_bcd_only(digit_value, digit_count, p_vram_pointer, &output_buffer, p_bcd_result);
	output_buffer = LINKED(output_buffer, r52 & 0xFFFFu);
	mem_write8(output_buffer, 0x81u);
	mem_write8(output_buffer + 1u, 0xF7u);
}

/* Plays sound effects during the bounty reward tally, advancing the sound sequence and triggering the
   reward chime at the end. */
void play_bounty_reward_sounds(uint32_t camera_x, uint32_t camera_y, uint32_t vertical_speed)
{
	uint8_t sound_byte = 0;
	uint16_t d7 = 0;
	uint32_t a5 = 0, d0 = 0, d1 = 0, d5 = 0, ignored = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	draw_third_score_digit_row(&camera_y, &vertical_speed, &d5, &a5);
	t1 = unk_105812;
	unk_105812 = t1 - 1u;
	if (t1 > 1u)
	{
		render_scroll_and_camera(&d0, &d1, &camera_x, &camera_y, &vertical_speed, &d5, &a5);
		run_score_screen_frame_alt(d0, d1, camera_x, camera_y, vertical_speed, d5, a5);
		return;
	}
	r84 = 0u;
	d7 = (uint8_t)((uint32_t)unk_105810 << 4);
	d7 = d7 | data_005720[unk_104300] | 0x400u;
	advance_wave_buffer(d7);
	if ((unk_105814 & 1u) == 0u)
	{
		sound_byte = 0x25u;
		queue_or_play_sound(sound_byte, 0u);
	}
	unk_105812 = 2u;
	t2 = unk_105814;
	unk_105814 = t2 - 1u;
	if (t2 == 1u)
	{
		unk_104006 = 0x20u;
		unk_104007++;
		sound_byte = 0xFEu;
		queue_or_play_sound(sound_byte, ignored);
	}
	render_scroll_and_camera(&d0, &d1, &camera_x, &camera_y, &vertical_speed, &d5, &a5);
	run_score_screen_frame_alt(d0, d1, camera_x, camera_y, vertical_speed, d5, a5);
}

/* Runs the final delay of the bounty tally, then advances the wave buffer and increments the state
   counter to move on. */
void end_bounty_tally_delay(uint32_t camera_x, uint32_t camera_y, uint32_t vertical_speed)
{
	uint16_t value = 0;
	uint32_t a5 = 0, d0 = 0, d1 = 0, d5 = 0;
	uint8_t t1 = 0;

	draw_third_score_digit_row(&camera_y, &vertical_speed, &d5, &a5);
	t1 = unk_104006;
	unk_104006 = t1 - 1u;
	if (t1 <= 1u)
	{
		unk_104007++;
		unk_104136++;
		value = 1u;
		advance_wave_buffer(value);
	}
	render_scroll_and_camera(&d0, &d1, &camera_x, &camera_y, &vertical_speed, &d5, &a5);
	run_score_screen_frame_alt(d0, d1, camera_x, camera_y, vertical_speed, d5, a5);
}

/* Inserts the first player's score into the high-score table at the correct position. */
void insert_player_one_high_score(uint32_t *p_high_score_table, uint32_t *p_slot_count)
{
	uint32_t ignored = 0, ignored_2 = 0, score = 0;

	score = unk_104206;
	insert_high_score(score, &ignored, &ignored_2, p_high_score_table, p_slot_count);
}

/* Inserts the second player's score into the high-score table at the correct position. */
void insert_player_two_high_score(uint32_t *p_high_score_table, uint32_t *p_slot_count)
{
	uint32_t ignored = 0, ignored_2 = 0, score = 0;

	score = unk_104246;
	insert_high_score(score, &ignored, &ignored_2, p_high_score_table, p_slot_count);
}

/* Inserts the third player's score into the high-score table at the correct position. */
void insert_player_three_high_score(uint32_t *p_high_score_table, uint32_t *p_slot_count)
{
	uint32_t ignored = 0, ignored_2 = 0, score = 0;

	score = unk_104286;
	insert_high_score(score, &ignored, &ignored_2, p_high_score_table, p_slot_count);
}

/* Inserts the current score into the high-score table, passing through the table's last-score and
   slot-count pointers. */
void insert_game_high_score(uint32_t *p_last_score_count, uint32_t *p_score_slot_count)
{
	uint32_t ignored = 0, ignored_2 = 0, score = 0;

	score = unk_1042C6;
	insert_high_score(score, &ignored, &ignored_2, p_last_score_count, p_score_slot_count);
}

/* Dispatches on the wave state to insert scores and advance, initialize the wave screen, or advance the
   score-entry timer. */
void handle_wave_state(void)
{
	switch ((uint32_t)(int8_t)unk_10400B)
	{
	case 0:
		insert_scores_and_advance();
		return;
	case 1:
		init_wave_screen();
		return;
	case 2:
		advance_score_entry_timer();
		return;
	}
}

/* Inserts stored scores into the high-score table, increments rank counters, and advances the wave
   buffer or resets it. */
void insert_scores_and_advance(void)
{
	uint8_t sound_byte = 0;
	uint16_t value = 0;
	uint32_t d1 = 0, ignored = 0, ignored_3 = 0, ignored_4 = 0, score = 0, slot_index = 0;

	sound_byte = 0u;
	queue_or_play_sound(sound_byte, 0u);
	clear_all_display_ram();
	d1 = 0u;
	score = unk_104206;
	insert_high_score(score, &d1, &slot_index, &ignored_3, &ignored_4);
	unk_105880 = slot_index;
	score = unk_104246;
	insert_high_score(score, &d1, &slot_index, &ignored_3, &ignored_4);
	unk_105881 = slot_index;
	if ((uint8_t)slot_index <= unk_105880)
		unk_105880++;
	score = unk_104286;
	insert_high_score(score, &d1, &slot_index, &ignored_3, &ignored_4);
	unk_105882 = slot_index;
	if ((uint8_t)slot_index <= unk_105880)
		unk_105880++;
	if ((uint8_t)slot_index <= unk_105881)
		unk_105881++;
	score = unk_1042C6;
	insert_high_score(score, &d1, &slot_index, &ignored_3, &ignored_4);
	unk_105883 = slot_index;
	if ((uint8_t)slot_index <= unk_105880)
		unk_105880++;
	if ((uint8_t)slot_index <= unk_105881)
		unk_105881++;
	if ((uint8_t)slot_index <= unk_105882)
		unk_105882++;
	if (d1 == 0u)
	{
		value = 0x501u;
		advance_wave_buffer(value);
		value = 0x502u;
		advance_wave_buffer(value);
		value = 0x504u;
		advance_wave_buffer(value);
		value = 0x508u;
		advance_wave_buffer(value);
		unk_104007++;
		unk_104006 = 0u;
		unk_104008 = 0u;
		unk_104009 = 0u;
		unk_10400A = 0u;
		unk_10400B = 0u;
		return;
	}
	unk_104136++;
	value = 7u;
	advance_wave_buffer(value);
	unk_10400B++;
	sound_byte = 0x96u;
	queue_or_play_sound(sound_byte, ignored);
}

/* Inserts a score into the ten-entry high-score table at the correct position, shifting lower scores
   down. */
void insert_high_score(uint32_t score, uint32_t *p_inserted, uint32_t *p_slot_index, uint32_t *p_slot_count, uint32_t *p_last_score)
{
	uint32_t last_score = *p_last_score;
	uint16_t slot_index = 0;
	uint32_t a6 = 0, d5 = 0, d6 = 0, slot_count = 0;

	a6 = 0x104400u;
	slot_count = 0u;
	for (;;)
	{
		if (mem_read32(a6 + 4u) < score)
		{
			*p_inserted = 1u;
			slot_index = (uint16_t)slot_count;
			r70 = slot_index;
			d6 = 0x4141413Fu;
			do
			{
				last_score = mem_read32(a6);
				d5 = mem_read32(a6 + 4u);
				mem_write32(a6, d6);
				mem_write32(a6 + 4u, score);
				d6 = last_score;
				score = d5;
				a6 += 8u;
				slot_count = (uint16_t)(slot_count + 1u);
			} while (slot_count < 0xAu);
			r74 = slot_count;
			r76 = last_score;
			break;
		}
		a6 += 8u;
		slot_count = (uint16_t)(slot_count + 1u);
		if (slot_count >= 0xAu)
		{
			slot_index = (uint16_t)slot_count;
			r70 = slot_index;
			r74 = slot_count;
			break;
		}
	}
	*p_slot_index = (*p_slot_index & 0xFFFF0000u) | slot_index;
	*p_slot_count = slot_count;
	*p_last_score = last_score;
}

/* Sets layer priorities, loads the palette, builds colour lookup tables, and starts the wave screen when
   not already active. */
void init_wave_screen(void)
{
	uint8_t d7 = 0;
	uint16_t d7_2 = 0;
	uint32_t entry_list = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, record = 0;

	if (unk_104136 != 0u)
		return;
	io_write8(PRIORITY_5C0705, 0x24u);
	io_write8(PRIORITY_5C0709, 0x34u);
	io_write8(PRIORITY_5C0707, 0x2Cu);
	io_write8(PRIORITY_5C070B, 0x26u);
	d7 = unk_1040A0 & 0xFu;
	unk_1040A0 = d7;
	io_write8(IO_1C0301, d7);
	init_scroll_state(&ignored, &ignored_2);
	unk_10400B++;
	record = palette_record_00da40_ADDRESS;
	copy_palette_from_record(record, &ignored_3, &ignored_4, &ignored_5);
	entry_list = colour_cycles_010da4_ADDRESS;
	build_palette_lookup_table(entry_list);
	entry_list = colour_cycles_011098_ADDRESS;
	build_palette_lookup_table(entry_list);
	d7_2 = 0u;
	d7_2 += 0x1B00u;
	advance_wave_buffer(d7_2);
	unk_1060AC = 1u;
}

/* Increments the score-entry timer when the game is not in test mode. */
void advance_score_entry_timer(void)
{
	if (unk_1060AC == 0u)
	{
		unk_104009++;
		unk_10400A = 0u;
		unk_10400B = 0u;
	}
}

/* Processes the display list and then draws the ranking screen, updates the score countdown, or draws
   the wave score summary depending on the current display mode. */
void refresh_score_screen(void)
{
	process_display_list(0u);
	switch ((uint32_t)(int8_t)unk_10400B)
	{
	case 0:
		draw_ranking_high_scores();
		return;
	case 1:
		update_score_countdown();
		return;
	case 2:
		draw_wave_score_summary();
		return;
	}
}

/* Draws the ranking screen by placing initials and scores for each valid player entry, setting
   visibility flags, and resetting the display timer. */
void draw_ranking_high_scores(void)
{
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, record = 0;

	record = enter_initials_text_ADDRESS;
	draw_mixed_score_record(record, &ignored, &ignored_2);
	if (unk_105880 < 0xAu)
	{
		unk_1058A8 |= 1u;
		record = initials_1up_text_ADDRESS;
		draw_mixed_score_record(record, &ignored, &ignored_2);
		a4 = data_00a768;
		r52 = a4;
		record = ranking_texts[unk_105880];
		draw_mixed_digit_record(record, &a4, &ignored_2);
		record = unk_104206_ADDRESS;
		a4 = data_00a7dc;
		r52 = a4;
		draw_score_digits_with_glyphs(a4, record, &ignored_3, &ignored_4, &ignored_2);
	}
	if (unk_105881 < 0xAu)
	{
		unk_1058A8 |= 2u;
		record = initials_2up_text_ADDRESS;
		draw_mixed_score_record(record, &ignored, &ignored_2);
		a4 = data_00a76c;
		r52 = a4;
		record = ranking_texts[unk_105881];
		draw_mixed_digit_record(record, &a4, &ignored_2);
		record = unk_104246_ADDRESS;
		a4 = data_00a7e0;
		r52 = a4;
		draw_score_digits_with_glyphs(a4, record, &ignored_3, &ignored_4, &ignored_2);
	}
	if (unk_105882 < 0xAu)
	{
		unk_1058A8 |= 4u;
		record = initials_3up_text_ADDRESS;
		draw_mixed_score_record(record, &ignored, &ignored_2);
		a4 = data_00a770;
		r52 = a4;
		record = ranking_texts[unk_105882];
		draw_mixed_digit_record(record, &a4, &ignored_2);
		record = unk_104286_ADDRESS;
		a4 = data_00a7e4;
		r52 = a4;
		draw_score_digits_with_glyphs(a4, record, &ignored_3, &ignored_4, &ignored_2);
	}
	if (unk_105883 < 0xAu)
	{
		unk_1058A8 |= 8u;
		record = initials_4up_text_ADDRESS;
		draw_mixed_score_record(record, &ignored, &ignored_2);
		a4 = data_00a774;
		r52 = a4;
		record = ranking_texts[unk_105883];
		draw_mixed_digit_record(record, &a4, &ignored_2);
		record = unk_1042C6_ADDRESS;
		a4 = data_00a7e8;
		r52 = a4;
		draw_score_digits_with_glyphs(a4, record, &ignored_3, &ignored_4, &ignored_2);
	}
	unk_10400B++;
	unk_10400C = 0u;
	unk_10400D = 0x14u;
	unk_10400E = 0u;
}

/* Counts down the four players' scores when their counters are active, then ticks the shared countdown
   timer and draws the remaining time as a score. */
void update_score_countdown(void)
{
	uint8_t down_buttons = 0, priority = 0, score_value = 0, sound_byte = 0, sound_table_index = 0, up_buttons = 0;
	uint32_t a0 = 0, a4 = 0, ignored = 0, ignored_2 = 0, record = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;
	uint32_t unk_10400C_halfword = 0;

	if (unk_105880 < 0xAu)
	{
		a0 = unk_105888_ADDRESS;
		sound_table_index = unk_1041A4;
		up_buttons = unk_104068;
		down_buttons = unk_10406C;
		change_object_counter(sound_table_index, up_buttons, down_buttons, a0);
		if ((int8_t)unk_105888 < 0)
			unk_1058A8 &= ~1u;
		a4 = data_00aa6c;
		r52 = a4;
		draw_score_label(a0, a4);
	}
	if (unk_105881 < 0xAu)
	{
		a0 = unk_105890_ADDRESS;
		sound_table_index = unk_1041A5;
		up_buttons = unk_104069;
		down_buttons = unk_10406D;
		change_object_counter(sound_table_index, up_buttons, down_buttons, a0);
		if ((int8_t)unk_105890 < 0)
			unk_1058A8 &= ~2u;
		a4 = data_00aa70;
		r52 = a4;
		draw_score_label(a0, a4);
	}
	if (unk_105882 < 0xAu)
	{
		a0 = unk_105898_ADDRESS;
		sound_table_index = unk_1041A6;
		up_buttons = unk_10406A;
		down_buttons = unk_10406E;
		change_object_counter(sound_table_index, up_buttons, down_buttons, a0);
		if ((int8_t)unk_105898 < 0)
			unk_1058A8 &= ~4u;
		a4 = data_00aa74;
		r52 = a4;
		draw_score_label(a0, a4);
	}
	if (unk_105883 < 0xAu)
	{
		a0 = unk_1058A0_ADDRESS;
		sound_table_index = unk_1041A7;
		up_buttons = unk_10406B;
		down_buttons = unk_10406F;
		change_object_counter(sound_table_index, up_buttons, down_buttons, a0);
		if ((int8_t)unk_1058A0 < 0)
			unk_1058A8 &= ~8u;
		a4 = data_00aa78;
		r52 = a4;
		draw_score_label(a0, a4);
	}
	if (unk_1058A8 == 0u)
	{
		unk_10400B++;
		unk_10400C = 0u;
		unk_10400D = 0x40u;
		sound_byte = 0xFDu;
		queue_or_play_sound(sound_byte, 0u);
		return;
	}
	t1 = unk_10400E;
	unk_10400E = t1 - 1u;
	if (t1 <= 1u)
	{
		unk_10400E = 0x3Bu;
		t2 = (((uint32_t)unk_10400C << 8u) | unk_10400D);
		unk_10400C_halfword = t2 - 1u;
		unk_10400C = (uint8_t)(unk_10400C_halfword >> 8u);
		unk_10400D = (uint8_t)unk_10400C_halfword;
		if (t2 == 0u)
		{
			unk_10400B++;
			unk_10400C = 0u;
			unk_10400D = 0x40u;
			sound_byte = 0xFDu;
			queue_or_play_sound(sound_byte, 0u);
			return;
		}
	}
	record = text_00aa5a_ADDRESS;
	draw_mixed_score_record(record, &ignored, &ignored_2);
	a4 = data_00aa68;
	r52 = a4;
	score_value = (uint8_t)(((uint32_t)unk_10400C << 8u) | unk_10400D);
	priority = 4u;
	draw_score_with_font(priority, score_value, a4);
}

/* Adjusts the object's timer counter up or down based on the up and down button states, clamps it to a
   range, and plays a sound when the timer changes. */
void change_object_counter(uint8_t sound_table_index, uint8_t up_buttons, uint8_t down_buttons, uint32_t object)
{
	uint8_t d6 = 0, d7 = 0, sound_byte = 0;
	uint16_t d7_2 = 0;
	uint8_t t3 = 0, t4 = 0, t5 = 0;
	uint32_t t1 = 0, t2 = 0;

	if ((int8_t)mem_read8(object) < 0)
		return;
	d7 = (up_buttons ^ down_buttons) & up_buttons;
	d6 = (uint8_t)d7;
	if ((d7 & 0x30u) != 0u)
	{
		mem_write8(object, mem_read8(object) + 1u);
		if (mem_read8(object) >= 3u)
			mem_write8(object, 0xFFu);
		sound_byte = (uint8_t)data_00aa52[sound_table_index & 3u];
		queue_or_play_sound(sound_byte, 0u);
		return;
	}
	if ((d6 & 4u) != 0u)
	{
		mem_write8(object + 4u, 0xCu);
		d7_2 = mem_read8(object);
		t1 = object + 1u + d7_2;
		mem_write8(t1, mem_read8(t1) + 1u);
		if (mem_read8(object + 1u + d7_2) > 0x1Fu)
			mem_write8(object + 1u + d7_2, 0u);
		sound_byte = 0x25u;
		queue_or_play_sound(sound_byte, 0u);
		return;
	}
	if ((d6 & 8u) != 0u)
	{
		mem_write8(object + 4u, 0xCu);
		d7_2 = mem_read8(object);
		t2 = object + 1u + d7_2;
		t3 = mem_read8(t2);
		mem_write8(t2, t3 - 1u);
		if (t3 == 0u)
			mem_write8(object + 1u + d7_2, 0x1Fu);
		sound_byte = 0x25u;
		queue_or_play_sound(sound_byte, 0u);
		return;
	}
	if ((up_buttons & 4u) != 0u)
	{
		t4 = mem_read8(object + 4u);
		mem_write8(object + 4u, t4 - 1u);
		if (t4 > 1u)
			return;
		mem_write8(object + 4u, 0xCu);
		d7_2 = mem_read8(object);
		t1 = object + 1u + d7_2;
		mem_write8(t1, mem_read8(t1) + 1u);
		if (mem_read8(object + 1u + d7_2) > 0x1Fu)
			mem_write8(object + 1u + d7_2, 0u);
		sound_byte = 0x25u;
		queue_or_play_sound(sound_byte, 0u);
		return;
	}
	if ((up_buttons & 8u) == 0u)
		return;
	t5 = mem_read8(object + 4u);
	mem_write8(object + 4u, t5 - 1u);
	if (t5 > 1u)
		return;
	mem_write8(object + 4u, 0xCu);
	d7_2 = mem_read8(object);
	t2 = object + 1u + d7_2;
	t3 = mem_read8(t2);
	mem_write8(t2, t3 - 1u);
	if (t3 == 0u)
		mem_write8(object + 1u + d7_2, 0x1Fu);
	sound_byte = 0x25u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Copies a two-byte label from a lookup table, optionally highlights the first character, then draws the
   label string at a VRAM position. */
void draw_score_label(uint32_t label_data, uint32_t vram_position)
{
	uint8_t font_index = 0, is_sprite = 0;
	uint16_t count = 0;
	uint32_t a3 = 0, a5 = 0, data_stream = 0, ignored = 0;
	uint16_t t1 = 0;

	a5 = label_data + 1u;
	a3 = unk_105884_ADDRESS;
	count = 2u;
	do
	{
		mem_write8(a3, data_00aa7c[mem_read8(a5)]);
		t1 = count - 1u;
		count = t1;
		a5++;
		a3++;
	} while (t1 != 0xFFFFu);
	mem_write8(a3, 0x3Fu);
	if ((int8_t)mem_read8(label_data) >= 0 && (unk_104176 & 2u) != 0u)
		unk_105884(mem_read8(label_data)) = 0x40u;
	data_stream = unk_105884_ADDRESS;
	is_sprite = 3u;
	font_index = 1u;
	draw_mixed_digit_string(is_sprite, font_index, data_stream, &vram_position, &ignored);
}

/* Draws the wave score display for each active player slot, writes their score entries into the result
   buffer, and resets the wave scoring state for the next round. */
void draw_wave_score_summary(void)
{
	uint8_t d0 = 0, priority = 0, score_value = 0;
	uint16_t value = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, label_data = 0, record = 0, score_data = 0;
	uint16_t t1 = 0;
	uint32_t unk_10400C_halfword = 0;

	record = text_00aa5a_ADDRESS;
	draw_mixed_score_record(record, &ignored, &ignored_2);
	a4 = data_00aa68;
	r52 = a4;
	score_value = 0u;
	priority = 4u;
	draw_score_with_font(priority, score_value, a4);
	if (unk_105880 < 0xAu)
	{
		label_data = unk_105888_ADDRESS;
		unk_105888 = 0xFFu;
		a4 = data_00aa6c;
		r52 = a4;
		draw_score_label(label_data, a4);
	}
	if (unk_105881 < 0xAu)
	{
		label_data = unk_105890_ADDRESS;
		unk_105890 = 0xFFu;
		a4 = data_00aa70;
		r52 = a4;
		draw_score_label(label_data, a4);
	}
	if (unk_105882 < 0xAu)
	{
		label_data = unk_105898_ADDRESS;
		unk_105898 = 0xFFu;
		a4 = data_00aa74;
		r52 = a4;
		draw_score_label(label_data, a4);
	}
	if (unk_105883 < 0xAu)
	{
		label_data = unk_1058A0_ADDRESS;
		unk_1058A0 = 0xFFu;
		a4 = data_00aa78;
		r52 = a4;
		draw_score_label(label_data, a4);
	}
	t1 = (((uint32_t)unk_10400C << 8u) | unk_10400D);
	unk_10400C_halfword = t1 - 1u;
	unk_10400C = (uint8_t)(unk_10400C_halfword >> 8u);
	unk_10400D = (uint8_t)unk_10400C_halfword;
	if (t1 > 1u)
		return;
	d0 = unk_105880;
	if (d0 < 0xAu)
	{
		score_data = unk_105888_ADDRESS;
		write_score_entry_line(d0, score_data);
	}
	d0 = unk_105881;
	if (d0 < 0xAu)
	{
		score_data = unk_105890_ADDRESS;
		write_score_entry_line(d0, score_data);
	}
	d0 = unk_105882;
	if (d0 < 0xAu)
	{
		score_data = unk_105898_ADDRESS;
		write_score_entry_line(d0, score_data);
	}
	d0 = unk_105883;
	if (d0 < 0xAu)
	{
		score_data = unk_1058A0_ADDRESS;
		write_score_entry_line(d0, score_data);
	}
	value = 0x501u;
	advance_wave_buffer(value);
	value = 0x502u;
	advance_wave_buffer(value);
	value = 0x504u;
	advance_wave_buffer(value);
	value = 0x508u;
	advance_wave_buffer(value);
	unk_104007++;
	unk_104006 = 0u;
	unk_104008 = 0u;
	unk_104009 = 0u;
	unk_10400A = 0u;
	unk_10400B = 0u;
	unk_10400C = 0u;
	unk_10400D = 0u;
	unk_10400E = 0u;
	unk_10400F = 0u;
}

/* Writes two BCD digits from the score data into one line of the high-score entry buffer, terminated by
   a marker. */
void write_score_entry_line(uint8_t entry_index, uint32_t score_data)
{
	uint16_t count = 0;
	uint32_t a3 = 0, a5 = 0;
	uint16_t t1 = 0;

	a3 = 0x104400u + (uint16_t)(8u * entry_index);
	a5 = score_data + 1u;
	count = 2u;
	do
	{
		mem_write8(a3, data_00aa7c[mem_read8(a5)]);
		t1 = count - 1u;
		count = t1;
		a5++;
		a3++;
	} while (t1 != 0xFFFFu);
	mem_write8(a3, 0x3Fu);
}

/* Copies the default high-score table into the work-RAM score display buffer at startup. */
void load_default_high_scores(void)
{
	uint16_t count = 0;
	uint32_t a5 = 0, a6 = 0;
	uint16_t t1 = 0;

	a5 = 0x104400u;
	count = 9u;
	do
	{
		a6 = TABLE32(default_scores, (uint32_t)(int16_t)((uint32_t)count << 2));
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
		a5++;
		mem_write8(a5, mem_read8(a6 + 1u));
		t1 = count - 1u;
		count = t1;
		a5++;
	} while (t1 != 0xFFFFu);
	unk_104120 = rom_00AC80;
}

/* Dispatches on the wave state to advance and clear the display, initialize video for the wave, or tick
   the score-entry timer. */
void handle_wave_init_state(void)
{
	switch ((uint32_t)(int8_t)unk_10400B)
	{
	case 0:
		advance_wave_and_clear();
		return;
	case 1:
		init_video_for_wave();
		return;
	case 2:
		tick_score_entry_timer();
		return;
	}
}

/* Increments the wave counter, advances the wave buffer, clears all display RAM, and bumps the screen
   state. */
void advance_wave_and_clear(void)
{
	uint16_t value = 0;

	unk_104136++;
	value = 7u;
	advance_wave_buffer(value);
	clear_all_display_ram();
	unk_10400B++;
}

/* Resets the layer priorities and scroll, loads the wave's palette and colour lookup tables, and queues
   the wave's start value into the wave buffer. */
void init_video_for_wave(void)
{
	uint8_t d7 = 0;
	uint16_t d7_2 = 0;
	uint32_t entry_list = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, record = 0;

	if (unk_104136 != 0u)
		return;
	io_write8(PRIORITY_5C0705, 0x24u);
	io_write8(PRIORITY_5C0709, 0x34u);
	io_write8(PRIORITY_5C0707, 0x2Cu);
	io_write8(PRIORITY_5C070B, 0x26u);
	d7 = unk_1040A0 & 0xFu;
	unk_1040A0 = d7;
	io_write8(IO_1C0301, d7);
	init_scroll_state(&ignored, &ignored_2);
	unk_10400B++;
	record = palette_record_00da40_ADDRESS;
	copy_palette_from_record(record, &ignored_3, &ignored_4, &ignored_5);
	entry_list = colour_cycles_010da4_ADDRESS;
	build_palette_lookup_table(entry_list);
	entry_list = colour_cycles_011098_ADDRESS;
	build_palette_lookup_table(entry_list);
	d7_2 = 0u;
	d7_2 += 0x1B00u;
	advance_wave_buffer(d7_2);
	unk_1060AC = 1u;
}

/* Increments the score-entry timer when the game is not in test mode. */
void tick_score_entry_timer(void)
{
	if (unk_1060AC == 0u)
	{
		unk_104009++;
		unk_10400A = 0u;
		unk_10400B = 0u;
	}
}

/* Processes the display list and then draws the next high-score entry, resetting the score counters when
   the entry count exceeds twenty. */
void process_and_draw_high_scores(void)
{
	process_display_list(0u);
	switch ((uint32_t)(int8_t)unk_10400B)
	{
	case 0:
		break;
	}
	draw_high_score_and_reset();
}

/* Draws the next high-score entry, advances the sound buffer base, and resets the score counters when
   the entry count exceeds twenty. */
void draw_high_score_and_reset(void)
{
	draw_high_score_entry();
	advance_sound_buffer_base();
	if (unk_10400A > 0x14u)
	{
		unk_104005++;
		unk_104006 = 0u;
		unk_104007 = 0u;
		unk_104008 = 0u;
		unk_104009 = 0u;
		unk_10400A = 0u;
		unk_10400B = 0u;
	}
}

/* Draws a single high-score entry line with its mixed digit string and sprite score digits, then
   advances to the next entry slot. */
void draw_high_score_entry(void)
{
	uint8_t d7 = 0, font_index = 0, is_sprite = 0, priority = 0;
	uint32_t a4 = 0, data_stream = 0, digit_data = 0, ignored = 0, record = 0;
	uint16_t t1 = 0;

	if ((unk_1040D4 & 0x1FFFFFu) != 0u)
		return;
	record = high_score_texts[unk_10400A];
	draw_mixed_score_record(record, &a4, &ignored);
	t1 = unk_10400A - 3u;
	d7 = (uint8_t)t1;
	if ((int16_t)t1 >= 0 && (uint8_t)d7 <= 9u)
	{
		a4 = ((a4 & ~0xFFFFu) | (r52 & 0xFFFFu)) - 0x38u;
		r52 = a4;
		data_stream = 0x104400u + (int16_t)((unk_10400A - 3u) << 3);
		is_sprite = 6u;
		font_index = 1u;
		draw_mixed_digit_string(is_sprite, font_index, data_stream, &a4, &ignored);
		a4 = ((a4 & ~0xFFFFu) | (r52 & 0xFFFFu)) + 4u;
		r52 = a4;
		digit_data = 0x104408u + (int16_t)((unk_10400A - 3u) << 3);
		priority = 3u;
		draw_high_score_digits(priority, a4, digit_data);
	}
	unk_10400A++;
}

/* Unpacks BCD digit bytes from the digit data, then draws each digit as a sprite quad row into tile RAM
   at the given priority, inserting a blank between rows. */
void draw_high_score_digits(uint8_t priority, uint32_t tile_ram, uint32_t digit_data)
{
	uint8_t sprite_index = 0;
	uint16_t count = 0, count_2 = 0;
	uint32_t a3 = 0, tile_data = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0, t3 = 0, t4 = 0;

	a3 = memory_sp - 4u;
	count = 3u;
	do
	{
		digit_data--;
		a3--;
		mem_write8(a3, mem_read8(digit_data) & 0xFu);
		a3--;
		mem_write8(a3, mem_read8(digit_data) >> 4);
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	priority = (uint8_t)((uint32_t)priority << 5);
	sprite_index = 0x2Eu;
	tile_data = font_0091b0_ADDRESS;
	tile_ram = draw_sprite_quad_row(priority, sprite_index, tile_ram, tile_data);
	count_2 = 7u;
	for (;;)
	{
		t2 = mem_read8(a3);
		sprite_index = t2;
		if (t2 != 0u)
		{
			do
			{
				sprite_index = mem_read8(a3);
				tile_data = font_0091b0_ADDRESS;
				a3++;
				tile_ram = draw_sprite_quad_row(priority, sprite_index, tile_ram, tile_data);
				if (count_2 == 6u || count_2 == 3u)
				{
					sprite_index = 0xFCu;
					tile_data = font_0091b0_ADDRESS;
					tile_ram = draw_sprite_quad_row(priority, sprite_index, tile_ram, tile_data);
				}
				t3 = count_2 - 1u;
				count_2 = t3;
			} while (t3 != 0xFFFFu);
			break;
		}
		a3++;
		t4 = count_2 - 1u;
		count_2 = t4;
		if (t4 == 0xFFFFu)
		{
			tile_data = font_0091b0_ADDRESS;
			draw_sprite_quad_row(priority, sprite_index, tile_ram, tile_data);
			break;
		}
	}
	memory_sp = a3 + 4u;
}

/* Resets stage object counters and sets up wave spawn table pointers and shift values for the current
   stage. */
void setup_wave_spawn_table(void)
{
	init_wave_spawn_pointers();
}

/* Runs one frame of the score screen by updating score differences, calculating rank nibbles, ticking
   game objects, drawing sprites, writing the protection word, and resolving overlaps. */
void run_score_screen_frame(uint32_t score, uint32_t scroll_flags, uint32_t map_base, uint32_t frame_value, uint32_t tile_index, uint32_t tile_offset, uint32_t tile_data_table)
{
	uint32_t d7 = 0;

	skip_score_screen_step();
	update_score_differences();
	score = calc_rank_score_nibble(score);
	run_wave_entity_step_loop(&score, &scroll_flags, &map_base, &frame_value, &tile_index, &tile_offset, &d7, &tile_data_table);
	tick_game_objects_and_clear_flag(score, map_base, &scroll_flags, &frame_value, &tile_index, &tile_offset, &d7, &tile_data_table);
	update_riding_and_draw(scroll_flags, frame_value, tile_index, tile_offset, d7, tile_data_table);
	write_protection_word();
	resolve_all_sprite_overlaps();
}

/* Runs one frame of the score screen, updating score differences and rank digits, ticking objects,
   drawing sprites, writing the protection word and resolving overlaps. */
void run_score_screen_frame_alt(uint32_t score, uint32_t scroll_flags, uint32_t map_base, uint32_t frame_value, uint32_t tile_index, uint32_t tile_offset, uint32_t tile_data_table)
{
	uint32_t d7 = 0;

	skip_score_screen_step();
	update_score_differences();
	score = calc_rank_score_nibble(score);
	run_wave_entity_step_loop(&score, &scroll_flags, &map_base, &frame_value, &tile_index, &tile_offset, &d7, &tile_data_table);
	tick_game_objects_and_clear_flag(score, map_base, &scroll_flags, &frame_value, &tile_index, &tile_offset, &d7, &tile_data_table);
	update_mounts_and_draw(scroll_flags, frame_value, tile_index, tile_offset, d7, tile_data_table);
	write_protection_word();
	resolve_all_sprite_overlaps();
}

/* Counts the set bits of a flags byte, looks up a rank table entry for a digit position, adds a score
   offset, clamps to the nibble range, and stores the result. */
uint32_t calc_rank_score_nibble(uint32_t score)
{
	uint32_t carry = 0;
	uint8_t d6 = 0, d7 = 0;
	uint16_t d7_2 = 0;
	uint32_t a6 = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	d6 = unk_104170;
	d7 = 0u;
	if ((d6 & 1u) != 0u)
		d7++;
	if ((d6 & 2u) != 0u)
		d7++;
	if ((d6 & 4u) != 0u)
		d7++;
	if ((d6 & 8u) != 0u)
		d7++;
	unk_1041A1 = d7;
	d7_2 = unk_104393;
	score = (score & ~0xFFu) | rank_bases[d7_2];
	d7_2 = unk_10430C;
	t1 = unk_10430D;
	carry = (uint8_t)(d7_2 + t1) < d7_2;
	d7_2 = (uint8_t)(d7_2 + t1);
	if (carry)
		d7_2 = 8u;
	else
	{
		t2 = unk_10430E;
		carry = (uint8_t)(d7_2 + t2) < d7_2;
		d7_2 = (uint8_t)(d7_2 + t2);
		if (carry)
		{
			d7_2 = 8u;
			a6 = rank_steps[d7_2 & 0x3FFFu];
			d7_2 = unk_104300;
			d7_2 = (uint8_t)(d7_2 + unk_10430B);
			t3 = mem_read8(a6 + d7_2);
			carry = (uint8_t)(score + t3) < (uint8_t)score;
			score = (score & ~0xFFu) | (uint8_t)(score + t3);
			if (carry)
				score = (score & ~0xFFu) | 0xF0u;
			if (unk_10418C == 0u)
				score = 0u;
			score = (score & ~0xFFu) | ((uint8_t)score >> 4);
			unk_104310 = score;
			return score;
		}
		t4 = unk_10430F;
		carry = (uint8_t)(d7_2 + t4) < d7_2;
		d7_2 = (uint8_t)(d7_2 + t4);
		if (carry || d7_2 > 8u)
		{
			d7_2 = 8u;
			a6 = rank_steps[d7_2 & 0x3FFFu];
			d7_2 = unk_104300;
			d7_2 = (uint8_t)(d7_2 + unk_10430B);
			t3 = mem_read8(a6 + d7_2);
			carry = (uint8_t)(score + t3) < (uint8_t)score;
			score = (score & ~0xFFu) | (uint8_t)(score + t3);
			if (carry)
				score = (score & ~0xFFu) | 0xF0u;
			if (unk_10418C == 0u)
				score = 0u;
			score = (score & ~0xFFu) | ((uint8_t)score >> 4);
			unk_104310 = score;
			return score;
		}
	}
	a6 = rank_steps[d7_2 & 0x3FFFu];
	d7_2 = unk_104300;
	d7_2 = (uint8_t)(d7_2 + unk_10430B);
	t3 = mem_read8(a6 + d7_2);
	carry = (uint8_t)(score + t3) < (uint8_t)score;
	score = (score & ~0xFFu) | (uint8_t)(score + t3);
	if (carry)
		score = (score & ~0xFFu) | 0xF0u;
	if (unk_10418C == 0u)
		score = 0u;
	score = (score & ~0xFFu) | ((uint8_t)score >> 4);
	unk_104310 = score;
	return score;
}

/* Flushes sprite RAM and draws Steve's name text as digit sprites when the flush completes, then sets
   the timer. */
void draw_steve_name_digits(void)
{
	uint32_t carry = 0;
	uint32_t data_stream = 0, data_table = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	update_sprite_ram_words(&ignored, &ignored_2, &ignored_3, &carry);
	if (carry)
	{
		data_stream = steve_name_text_ADDRESS;
		data_table = font_0091b0_ADDRESS;
		draw_sprite_digits(data_table, &ignored_4, &data_stream);
		unk_10400A = 0xB4u;
		unk_10400B++;
	}
}

/* Flushes sprite RAM and draws Billy's name text as digit sprites when the flush completes, then sets
   the timer. */
void draw_billy_name_digits(void)
{
	uint32_t carry = 0;
	uint32_t data_stream = 0, data_table = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	update_sprite_ram_words(&ignored, &ignored_2, &ignored_3, &carry);
	if (carry)
	{
		data_stream = billy_name_text_ADDRESS;
		data_table = font_0091b0_ADDRESS;
		draw_sprite_digits(data_table, &ignored_4, &data_stream);
		unk_10400A = 0xB4u;
		unk_10400B++;
	}
}

/* Flushes sprite RAM and draws Bob's name text as digit sprites when the flush completes, then sets the
   timer. */
void draw_bob_name_digits(void)
{
	uint32_t carry = 0;
	uint32_t data_stream = 0, data_table = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	update_sprite_ram_words(&ignored, &ignored_2, &ignored_3, &carry);
	if (carry)
	{
		data_stream = bob_name_text_ADDRESS;
		data_table = font_0091b0_ADDRESS;
		draw_sprite_digits(data_table, &ignored_4, &data_stream);
		unk_10400A = 0xB4u;
		unk_10400B++;
	}
}

/* Decrements the transition timer and, when it expires, draws the Bob name text, decompresses a palette,
   and advances the wave step. */
void show_bob_name_transition(void)
{
	uint32_t data_stream = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, source = 0;
	uint8_t t1 = 0;

	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		data_stream = bob_name_text_ADDRESS;
		clear_sprites_to_terminator(&ignored, &data_stream);
		source = fade_06ebbc_ADDRESS;
		decompress_palette_records(source, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
		unk_10400B++;
		unk_10400A = 0x1Eu;
	}
}

/* Flushes the sprite RAM buffer and, when it was pending, sets a delay counter to thirty and advances
   the scene step. */
void flush_sprites_and_set_short_delay(void)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	update_sprite_ram_words(&ignored, &ignored_2, &ignored_3, &carry);
	if (carry)
	{
		unk_10400A = 0x1Eu;
		unk_10400B++;
	}
}

/* Executes the next map command and decompresses palette records when no wave flag is set, without
   running a wave command list. */
void advance_wave_sequence_three(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, source = 0;

	execute_next_map_command();
	if ((uint8_t)unk_105900 == 0u)
	{
		source = fade_06eeca_ADDRESS;
		decompress_palette_records(source, &ignored, &ignored_2, &ignored_3, &ignored_4);
		unk_10400B++;
	}
}

/* Flushes sprite RAM and draws Cormano's name text as digit sprites when the flush completes, then sets
   the timer. */
void draw_cormano_name_digits(void)
{
	uint32_t carry = 0;
	uint32_t data_stream = 0, data_table = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	update_sprite_ram_words(&ignored, &ignored_2, &ignored_3, &carry);
	if (carry)
	{
		data_stream = cormano_name_text_ADDRESS;
		data_table = font_0091b0_ADDRESS;
		draw_sprite_digits(data_table, &ignored_4, &data_stream);
		unk_10400A = 0xB4u;
		unk_10400B++;
	}
}
