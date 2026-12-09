/**
 *    Name:        scenes/ranking.c
 *    Description: the ranking: the players' names and scores
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    09-12-2026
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
	uint8_t flash_timer_copy = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t flash_timer_snapshot = 0;

	if (screen_flash_hold == 0u)
	{
		flash_timer_snapshot = screen_flash_timer;
		flash_timer_copy = flash_timer_snapshot;
		if (flash_timer_snapshot != 0u)
		{
			screen_flash_timer--;
			if ((flash_timer_copy & 3u) != 0u)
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
			switch ((uint32_t)(int8_t)scene_step)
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
		switch ((uint32_t)(int8_t)scene_step)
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
	switch ((uint32_t)(int8_t)scene_step)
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
	uint32_t score_digit_row_base = 0, score_digit_state = 0, scroll_state_a = 0, scroll_state_b = 0;
	uint8_t timer_snapshot = 0;

	draw_third_score_digit_row(&display_list, &camera_state, &score_digit_state, &score_digit_row_base);
	if (scene_timer != 0u)
	{
		timer_snapshot = scene_timer;
		scene_timer = timer_snapshot - 1u;
		if (timer_snapshot == 1u)
		{
			value = 0xFC3u;
			advance_wave_buffer(value);
		}
	}
	render_scroll_and_camera(&scroll_state_a, &scroll_state_b, &stage_state, &display_list, &camera_state, &score_digit_state, &score_digit_row_base);
	run_score_screen_frame(scroll_state_a, scroll_state_b, stage_state, display_list, camera_state, score_digit_state, score_digit_row_base);
}

/* Renders the score display, then computes each player's percentage of the total score and distributes
   rounding remainders so the four percentages add to exactly one hundred. */
void update_scoreboard_percentages(uint32_t scroll_command_byte, uint32_t camera_x, uint32_t camera_y)
{
	uint8_t current_floor_amount = 0, rounding_remainder = 0;
	uint16_t best_slot_index = 0, player_slot_index = 0, total_bounty = 0;
	uint32_t a5 = 0, d1 = 0, floor_entry_pointer = 0, player1_bounty_scaled = 0, player2_bounty_scaled = 0, player3_bounty_scaled = 0, player4_bounty_scaled = 0, scroll_state_a = 0, scroll_state_b = 0, share_entry_pointer = 0;
	uint16_t total_bounty_raw = 0;

	draw_third_score_digit_row(&camera_x, &camera_y, &scroll_state_b, &a5);
	scene_step++;
	rider_timer_expired = 0u;
	scene_timer = 0u;
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x25u);
	io_write8(PRIORITY_5C070B, 0x26u);
	render_scroll_and_camera(&scroll_state_a, &d1, &scroll_command_byte, &camera_x, &camera_y, &scroll_state_b, &a5);
	run_score_screen_frame(scroll_state_a, d1, scroll_command_byte, camera_x, camera_y, scroll_state_b, a5);
	clear_extra_sprite_slots();
	player1_bounty_scaled = boss_damage_p1;
	player2_bounty_scaled = boss_damage_p2;
	player3_bounty_scaled = boss_damage_p3;
	player4_bounty_scaled = boss_damage_p4;
	total_bounty_raw = player1_bounty_scaled + player2_bounty_scaled + player3_bounty_scaled + player4_bounty_scaled;
	total_bounty = total_bounty_raw;
	if (total_bounty_raw == 0u)
	{
		bounty_share_p1 = 0u;
		bounty_share_p2 = 0u;
		bounty_share_p3 = 0u;
		bounty_share_p4 = 0u;
		rounding_remainder = 0u;
	}
	else
	{
		player1_bounty_scaled = player1_bounty_scaled << 8;
		player1_bounty_scaled = total_bounty == 0u ? player1_bounty_scaled : m68k_divu(player1_bounty_scaled, total_bounty);
		if (total_bounty == 0u)
			halt_forever();
		player1_bounty_scaled = (uint16_t)player1_bounty_scaled * 0x64u;
		bounty_share_p1 = player1_bounty_scaled;
		player2_bounty_scaled = player2_bounty_scaled << 8;
		player2_bounty_scaled = total_bounty == 0u ? player2_bounty_scaled : m68k_divu(player2_bounty_scaled, total_bounty);
		if (total_bounty == 0u)
			halt_forever();
		player2_bounty_scaled = (uint16_t)player2_bounty_scaled * 0x64u;
		bounty_share_p2 = player2_bounty_scaled;
		player3_bounty_scaled = player3_bounty_scaled << 8;
		player3_bounty_scaled = total_bounty == 0u ? player3_bounty_scaled : m68k_divu(player3_bounty_scaled, total_bounty);
		if (total_bounty == 0u)
			halt_forever();
		player3_bounty_scaled = (uint16_t)player3_bounty_scaled * 0x64u;
		bounty_share_p3 = player3_bounty_scaled;
		player4_bounty_scaled = player4_bounty_scaled << 8;
		player4_bounty_scaled = total_bounty == 0u ? player4_bounty_scaled : m68k_divu(player4_bounty_scaled, total_bounty);
		if (total_bounty == 0u)
			halt_forever();
		player4_bounty_scaled = (uint16_t)player4_bounty_scaled * 0x64u;
		bounty_share_p4 = player4_bounty_scaled;
		rounding_remainder = (uint8_t)(uint16_t)(0u - (((uint16_t)player1_bounty_scaled >> 8) + ((uint16_t)player2_bounty_scaled >> 8) + ((uint16_t)player3_bounty_scaled >> 8) + ((uint16_t)player4_bounty_scaled >> 8)) + 0x64u);
	}
	player_slot_index = 0u;
	share_entry_pointer = bounty_share_p1_ADDRESS;
	floor_entry_pointer = bounty_share_floor_ADDRESS;
	bounty_share_floor = 0u;
	best_slot_index = 0u;
	do
	{
		if ((players_playing & shl32(1u, (int)(player_slot_index & 7u))) != 0u)
		{
			current_floor_amount = mem_read8(floor_entry_pointer);
			if (current_floor_amount <= mem_read8(share_entry_pointer))
			{
				if (current_floor_amount < mem_read8(share_entry_pointer))
				{
					best_slot_index = (uint16_t)player_slot_index;
					floor_entry_pointer = share_entry_pointer;
				}
				else if (current_floor_amount > 1u)
				{
					if (mem_read16(floor_entry_pointer) <= mem_read16(share_entry_pointer))
					{
						mem_write8(floor_entry_pointer, mem_read8(floor_entry_pointer) - 1u);
						mem_write8(share_entry_pointer, mem_read8(share_entry_pointer) + 1u);
						mem_write8(share_entry_pointer + 1u, 0u);
						best_slot_index = (uint16_t)player_slot_index;
						floor_entry_pointer = share_entry_pointer;
					}
					else
					{
						mem_write8(floor_entry_pointer, mem_read8(floor_entry_pointer) + 1u);
						mem_write8(floor_entry_pointer + 1u, 0u);
						mem_write8(share_entry_pointer, mem_read8(share_entry_pointer) - 1u);
					}
				}
				else if (mem_read16(floor_entry_pointer) <= mem_read16(share_entry_pointer))
				{
					best_slot_index = (uint16_t)player_slot_index;
					floor_entry_pointer = share_entry_pointer;
				}
			}
		}
		player_slot_index++;
		share_entry_pointer += 2u;
	} while (player_slot_index < 4u);
	mem_write8(floor_entry_pointer, mem_read8(floor_entry_pointer) + rounding_remainder);
	bounty_winner_bit = TABLE8(data_005302, (uint32_t)(int16_t)best_slot_index);
}

/* Draws the score digits and renders the scroll layers and sprites for the scoreboard display without
   updating the percentage totals. */
void render_scoreboard_screen(uint32_t scroll_command_byte, uint32_t camera_x, uint32_t camera_y)
{
	uint32_t camera_x_snapshot = 0, camera_y_snapshot = 0, frame_flags = 0, tile_row_cursor = 0;

	draw_third_score_digit_row(&camera_x, &camera_y, &camera_y_snapshot, &tile_row_cursor);
	render_scroll_and_camera(&frame_flags, &camera_x_snapshot, &scroll_command_byte, &camera_x, &camera_y, &camera_y_snapshot, &tile_row_cursor);
	run_score_screen_frame_alt(frame_flags, camera_x_snapshot, scroll_command_byte, camera_x, camera_y, camera_y_snapshot, tile_row_cursor);
}

/* Draws the bounty results screen, fading in the scroll and showing the wanted outlaw's name, reward,
   and per-player score tallies with 1UP/2UP/3UP/4UP ratios. */
void show_bounty_results_screen(uint32_t camera_x, uint32_t camera_y, uint32_t vertical_speed)
{
	uint32_t extend = 0;
	uint8_t digit_count = 0;
	uint16_t d7 = 0, player_slot = 0;
	uint32_t a4 = 0, camera_x_snapshot = 0, camera_y_snapshot = 0, data_pointer = 0, frame_flags = 0, ignored = 0, ignored_2 = 0, record = 0, tile_ram_address = 0, tile_row_cursor = 0;
	uint8_t countdown_ticks = 0;

	draw_third_score_digit_row(&camera_y, &vertical_speed, &camera_y_snapshot, &tile_row_cursor);
	if (rider_timer_expired != 0u)
	{
		countdown_ticks = scene_timer;
		scene_timer = countdown_ticks - 1u;
		if (countdown_ticks > 1u)
		{
			render_scroll_and_camera(&frame_flags, &camera_x_snapshot, &camera_x, &camera_y, &vertical_speed, &camera_y_snapshot, &tile_row_cursor);
			run_score_screen_frame_alt(frame_flags, camera_x_snapshot, camera_x, camera_y, vertical_speed, camera_y_snapshot, tile_row_cursor);
			return;
		}
		if (board_output < 0x70u)
		{
			board_output += 0x10u;
			io_write8(IO_1C0301, board_output);
			scene_timer = 8u;
			render_scroll_and_camera(&frame_flags, &camera_x_snapshot, &camera_x, &camera_y, &vertical_speed, &camera_y_snapshot, &tile_row_cursor);
			run_score_screen_frame_alt(frame_flags, camera_x_snapshot, camera_x, camera_y, vertical_speed, camera_y_snapshot, tile_row_cursor);
			return;
		}
		scene_step++;
		player_slot = bounty_winner_bit & 0xFu;
		record = tally_player_texts[data_0054e4[player_slot]];
		draw_mixed_score_record(record, &ignored, &ignored_2);
		d7 = bounty_winner_bit & 0xFu;
		d7 = (uint16_t)((uint32_t)data_0054e4[d7] << 2);
		record = tally_name_texts[((d7 & ~0xFFu) | mem_read8(data_00552c[d7 / 4u])) & 0x3FFFu];
		draw_mixed_score_record(record, &ignored, &ignored_2);
		record = tally_reward_texts[stage_number];
		draw_mixed_score_record(record, &ignored, &tile_row_cursor);
		scene_timer = 0u;
		if (bounty_share_p1 != 0u || (players_playing & 1u) != 0u)
		{
			scene_timer++;
			data_pointer = tally_ratio_1up_text_ADDRESS;
			read_hex_word_from_data(&tile_ram_address, &data_pointer, &extend);
			digit_count = (uint8_t)(bounty_share_p1 >> 8u);
			tile_ram_address = (tile_ram_address & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
			write_score_digit_row(digit_count, tile_ram_address, &camera_y_snapshot, &tile_row_cursor);
		}
		if (bounty_share_p2 != 0u || (players_playing & 2u) != 0u)
		{
			scene_timer++;
			data_pointer = tally_ratio_2up_text_ADDRESS;
			read_hex_word_from_data(&a4, &data_pointer, &extend);
			digit_count = (uint8_t)(bounty_share_p2 >> 8u);
			a4 = (a4 & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
			write_score_digit_row(digit_count, a4, &camera_y_snapshot, &tile_row_cursor);
		}
		if (bounty_share_p3 != 0u || (players_playing & 4u) != 0u)
		{
			scene_timer++;
			data_pointer = tally_ratio_3up_text_ADDRESS;
			read_hex_word_from_data(&a4, &data_pointer, &extend);
			digit_count = (uint8_t)(bounty_share_p3 >> 8u);
			a4 = (a4 & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
			write_score_digit_row(digit_count, a4, &camera_y_snapshot, &tile_row_cursor);
		}
		if (bounty_share_p4 != 0u || (players_playing & 8u) != 0u)
		{
			scene_timer++;
			data_pointer = tally_ratio_4up_text_ADDRESS;
			read_hex_word_from_data(&a4, &data_pointer, &extend);
			digit_count = (uint8_t)(bounty_share_p4 >> 8u);
			a4 = (a4 & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
			write_score_digit_row(digit_count, a4, &camera_y_snapshot, &tile_row_cursor);
		}
		if (scene_timer != 0u)
		{
			data_pointer = tally_ratio_text_ADDRESS;
			read_hex_word_from_data(&ignored, &data_pointer, &extend);
		}
		scene_timer = 0u;
		bounty_ticks_left = 0x64u;
		bounty_tick_delay = 0x20u;
	}
	render_scroll_and_camera(&frame_flags, &camera_x_snapshot, &camera_x, &camera_y, &vertical_speed, &camera_y_snapshot, &tile_row_cursor);
	run_score_screen_frame_alt(frame_flags, camera_x_snapshot, camera_x, camera_y, vertical_speed, camera_y_snapshot, tile_row_cursor);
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
	output_buffer = LINKED(output_buffer, tile_ram_cursor & 0xFFFFu);
	mem_write8(output_buffer, 0x81u);
	mem_write8(output_buffer + 1u, 0xF7u);
}

/* Plays sound effects during the bounty reward tally, advancing the sound sequence and triggering the
   reward chime at the end. */
void play_bounty_reward_sounds(uint32_t camera_x, uint32_t camera_y, uint32_t vertical_speed)
{
	uint8_t sound_byte = 0;
	uint16_t wave_command = 0;
	uint32_t camera_x_snapshot = 0, camera_y_snapshot = 0, frame_flags = 0, ignored = 0, tile_row_cursor = 0;
	uint8_t tick_delay_counter = 0;
	uint16_t ticks_remaining = 0;

	draw_third_score_digit_row(&camera_y, &vertical_speed, &camera_y_snapshot, &tile_row_cursor);
	tick_delay_counter = bounty_tick_delay;
	bounty_tick_delay = tick_delay_counter - 1u;
	if (tick_delay_counter > 1u)
	{
		render_scroll_and_camera(&frame_flags, &camera_x_snapshot, &camera_x, &camera_y, &vertical_speed, &camera_y_snapshot, &tile_row_cursor);
		run_score_screen_frame_alt(frame_flags, camera_x_snapshot, camera_x, camera_y, vertical_speed, camera_y_snapshot, tile_row_cursor);
		return;
	}
	fetch_x_offset_16_31 = 0u;
	wave_command = (uint8_t)((uint32_t)bounty_winner_bit << 4);
	wave_command = wave_command | data_005720[stage_number] | 0x400u;
	advance_wave_buffer(wave_command);
	if ((bounty_ticks_left & 1u) == 0u)
	{
		sound_byte = 0x25u;
		queue_or_play_sound(sound_byte, 0u);
	}
	bounty_tick_delay = 2u;
	ticks_remaining = bounty_ticks_left;
	bounty_ticks_left = ticks_remaining - 1u;
	if (ticks_remaining == 1u)
	{
		scene_timer = 0x20u;
		scene_step++;
		sound_byte = 0xFEu;
		queue_or_play_sound(sound_byte, ignored);
	}
	render_scroll_and_camera(&frame_flags, &camera_x_snapshot, &camera_x, &camera_y, &vertical_speed, &camera_y_snapshot, &tile_row_cursor);
	run_score_screen_frame_alt(frame_flags, camera_x_snapshot, camera_x, camera_y, vertical_speed, camera_y_snapshot, tile_row_cursor);
}

/* Runs the final delay of the bounty tally, then advances the wave buffer and increments the state
   counter to move on. */
void end_bounty_tally_delay(uint32_t camera_x, uint32_t camera_y, uint32_t vertical_speed)
{
	uint16_t value = 0;
	uint32_t camera_x_snapshot = 0, camera_y_snapshot = 0, frame_flags = 0, tile_row_cursor = 0;
	uint8_t countdown_ticks = 0;

	draw_third_score_digit_row(&camera_y, &vertical_speed, &camera_y_snapshot, &tile_row_cursor);
	countdown_ticks = scene_timer;
	scene_timer = countdown_ticks - 1u;
	if (countdown_ticks <= 1u)
	{
		scene_step++;
		jobs_pending++;
		value = 1u;
		advance_wave_buffer(value);
	}
	render_scroll_and_camera(&frame_flags, &camera_x_snapshot, &camera_x, &camera_y, &vertical_speed, &camera_y_snapshot, &tile_row_cursor);
	run_score_screen_frame_alt(frame_flags, camera_x_snapshot, camera_x, camera_y, vertical_speed, camera_y_snapshot, tile_row_cursor);
}

/* Inserts the first player's score into the high-score table at the correct position. */
void insert_player_one_high_score(uint32_t *p_high_score_table, uint32_t *p_slot_count)
{
	uint32_t ignored = 0, ignored_2 = 0, score = 0;

	score = p1_score;
	insert_high_score(score, &ignored, &ignored_2, p_high_score_table, p_slot_count);
}

/* Inserts the second player's score into the high-score table at the correct position. */
void insert_player_two_high_score(uint32_t *p_high_score_table, uint32_t *p_slot_count)
{
	uint32_t ignored = 0, ignored_2 = 0, score = 0;

	score = p2_score;
	insert_high_score(score, &ignored, &ignored_2, p_high_score_table, p_slot_count);
}

/* Inserts the third player's score into the high-score table at the correct position. */
void insert_player_three_high_score(uint32_t *p_high_score_table, uint32_t *p_slot_count)
{
	uint32_t ignored = 0, ignored_2 = 0, score = 0;

	score = p3_score;
	insert_high_score(score, &ignored, &ignored_2, p_high_score_table, p_slot_count);
}

/* Inserts the current score into the high-score table, passing through the table's last-score and
   slot-count pointers. */
void insert_game_high_score(uint32_t *p_last_score_count, uint32_t *p_score_slot_count)
{
	uint32_t ignored = 0, ignored_2 = 0, score = 0;

	score = p4_score;
	insert_high_score(score, &ignored, &ignored_2, p_last_score_count, p_score_slot_count);
}

/* Dispatches on the wave state to insert scores and advance, initialize the wave screen, or advance the
   score-entry timer. */
void handle_wave_state(void)
{
	switch ((uint32_t)(int8_t)scene_subsubstep)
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
	uint32_t ignored = 0, ignored_3 = 0, ignored_4 = 0, score = 0, score_entry_count = 0, slot_index = 0;

	sound_byte = 0u;
	queue_or_play_sound(sound_byte, 0u);
	clear_all_display_ram();
	score_entry_count = 0u;
	score = p1_score;
	insert_high_score(score, &score_entry_count, &slot_index, &ignored_3, &ignored_4);
	hiscore_rank_p1 = slot_index;
	score = p2_score;
	insert_high_score(score, &score_entry_count, &slot_index, &ignored_3, &ignored_4);
	hiscore_rank_p2 = slot_index;
	if ((uint8_t)slot_index <= hiscore_rank_p1)
		hiscore_rank_p1++;
	score = p3_score;
	insert_high_score(score, &score_entry_count, &slot_index, &ignored_3, &ignored_4);
	hiscore_rank_p3 = slot_index;
	if ((uint8_t)slot_index <= hiscore_rank_p1)
		hiscore_rank_p1++;
	if ((uint8_t)slot_index <= hiscore_rank_p2)
		hiscore_rank_p2++;
	score = p4_score;
	insert_high_score(score, &score_entry_count, &slot_index, &ignored_3, &ignored_4);
	hiscore_rank_p4 = slot_index;
	if ((uint8_t)slot_index <= hiscore_rank_p1)
		hiscore_rank_p1++;
	if ((uint8_t)slot_index <= hiscore_rank_p2)
		hiscore_rank_p2++;
	if ((uint8_t)slot_index <= hiscore_rank_p3)
		hiscore_rank_p3++;
	if (score_entry_count == 0u)
	{
		value = 0x501u;
		advance_wave_buffer(value);
		value = 0x502u;
		advance_wave_buffer(value);
		value = 0x504u;
		advance_wave_buffer(value);
		value = 0x508u;
		advance_wave_buffer(value);
		scene_step++;
		scene_timer = 0u;
		step_timer = 0u;
		scene_substep = 0u;
		substep_timer = 0u;
		scene_subsubstep = 0u;
		return;
	}
	jobs_pending++;
	value = 7u;
	advance_wave_buffer(value);
	scene_subsubstep++;
	sound_byte = 0x96u;
	queue_or_play_sound(sound_byte, ignored);
}

/* Inserts a score into the ten-entry high-score table at the correct position, shifting lower scores
   down. */
void insert_high_score(uint32_t score, uint32_t *p_inserted, uint32_t *p_slot_index, uint32_t *p_slot_count, uint32_t *p_last_score)
{
	uint32_t last_score = *p_last_score;
	uint16_t slot_index = 0;
	uint32_t displaced_score = 0, shift_scratch = 0, slot_count = 0, table_cursor = 0;

	table_cursor = 0x104400u;
	slot_count = 0u;
	for (;;)
	{
		if (mem_read32(table_cursor + 4u) < score)
		{
			*p_inserted = 1u;
			slot_index = (uint16_t)slot_count;
			second_probe_x_0_15 = slot_index;
			shift_scratch = 0x4141413Fu;
			do
			{
				last_score = mem_read32(table_cursor);
				displaced_score = mem_read32(table_cursor + 4u);
				mem_write32(table_cursor, shift_scratch);
				mem_write32(table_cursor + 4u, score);
				shift_scratch = last_score;
				score = displaced_score;
				table_cursor += 8u;
				slot_count = (uint16_t)(slot_count + 1u);
			} while (slot_count < 0xAu);
			probe_tile_number_8_15 = slot_count;
			probe_tile_kind_0_15 = last_score;
			break;
		}
		table_cursor += 8u;
		slot_count = (uint16_t)(slot_count + 1u);
		if (slot_count >= 0xAu)
		{
			slot_index = (uint16_t)slot_count;
			second_probe_x_0_15 = slot_index;
			probe_tile_number_8_15 = slot_count;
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
	uint8_t output_mask = 0;
	uint16_t wave_delay = 0;
	uint32_t entry_list = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, record = 0;

	if (jobs_pending != 0u)
		return;
	io_write8(PRIORITY_5C0705, 0x24u);
	io_write8(PRIORITY_5C0709, 0x34u);
	io_write8(PRIORITY_5C0707, 0x2Cu);
	io_write8(PRIORITY_5C070B, 0x26u);
	output_mask = board_output & 0xFu;
	board_output = output_mask;
	io_write8(IO_1C0301, output_mask);
	init_scroll_state(&ignored, &ignored_2);
	scene_subsubstep++;
	record = palette_record_00da40_ADDRESS;
	copy_palette_from_record(record, &ignored_3, &ignored_4, &ignored_5);
	entry_list = colour_cycles_010da4_ADDRESS;
	build_palette_lookup_table(entry_list);
	entry_list = colour_cycles_011098_ADDRESS;
	build_palette_lookup_table(entry_list);
	wave_delay = 0u;
	wave_delay += 0x1B00u;
	advance_wave_buffer(wave_delay);
	screen_building = 1u;
}

/* Increments the score-entry timer when the game is not in test mode. */
void advance_score_entry_timer(void)
{
	if (screen_building == 0u)
	{
		scene_substep++;
		substep_timer = 0u;
		scene_subsubstep = 0u;
	}
}

/* Processes the display list and then draws the ranking screen, updates the score countdown, or draws
   the wave score summary depending on the current display mode. */
void refresh_score_screen(void)
{
	process_display_list(0u);
	switch ((uint32_t)(int8_t)scene_subsubstep)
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
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, record = 0, tile_cursor = 0;

	record = enter_initials_text_ADDRESS;
	draw_mixed_score_record(record, &ignored, &ignored_2);
	if (hiscore_rank_p1 < 0xAu)
	{
		initials_entry_active |= 1u;
		record = initials_1up_text_ADDRESS;
		draw_mixed_score_record(record, &ignored, &ignored_2);
		tile_cursor = data_00a768;
		tile_ram_cursor = tile_cursor;
		record = ranking_texts[hiscore_rank_p1];
		draw_mixed_digit_record(record, &tile_cursor, &ignored_2);
		record = p1_score_ADDRESS;
		a4 = data_00a7dc;
		tile_ram_cursor = a4;
		draw_score_digits_with_glyphs(a4, record, &ignored_3, &ignored_4, &ignored_2);
	}
	if (hiscore_rank_p2 < 0xAu)
	{
		initials_entry_active |= 2u;
		record = initials_2up_text_ADDRESS;
		draw_mixed_score_record(record, &ignored, &ignored_2);
		a4 = data_00a76c;
		tile_ram_cursor = a4;
		record = ranking_texts[hiscore_rank_p2];
		draw_mixed_digit_record(record, &a4, &ignored_2);
		record = p2_score_ADDRESS;
		a4 = data_00a7e0;
		tile_ram_cursor = a4;
		draw_score_digits_with_glyphs(a4, record, &ignored_3, &ignored_4, &ignored_2);
	}
	if (hiscore_rank_p3 < 0xAu)
	{
		initials_entry_active |= 4u;
		record = initials_3up_text_ADDRESS;
		draw_mixed_score_record(record, &ignored, &ignored_2);
		a4 = data_00a770;
		tile_ram_cursor = a4;
		record = ranking_texts[hiscore_rank_p3];
		draw_mixed_digit_record(record, &a4, &ignored_2);
		record = p3_score_ADDRESS;
		a4 = data_00a7e4;
		tile_ram_cursor = a4;
		draw_score_digits_with_glyphs(a4, record, &ignored_3, &ignored_4, &ignored_2);
	}
	if (hiscore_rank_p4 < 0xAu)
	{
		initials_entry_active |= 8u;
		record = initials_4up_text_ADDRESS;
		draw_mixed_score_record(record, &ignored, &ignored_2);
		a4 = data_00a774;
		tile_ram_cursor = a4;
		record = ranking_texts[hiscore_rank_p4];
		draw_mixed_digit_record(record, &a4, &ignored_2);
		record = p4_score_ADDRESS;
		a4 = data_00a7e8;
		tile_ram_cursor = a4;
		draw_score_digits_with_glyphs(a4, record, &ignored_3, &ignored_4, &ignored_2);
	}
	scene_subsubstep++;
	subsubstep_timer = 0u;
	scene_minor_step = 0x14u;
	minor_step_timer = 0u;
}

/* Counts down the four players' scores when their counters are active, then ticks the shared countdown
   timer and draws the remaining time as a score. */
void update_score_countdown(void)
{
	uint8_t down_buttons = 0, priority = 0, score_value = 0, sound_byte = 0, sound_table_index = 0, up_buttons = 0;
	uint32_t a0 = 0, a4 = 0, ignored = 0, ignored_2 = 0, initials_pointer = 0, label_cursor = 0, record = 0;
	uint8_t minor_step_countdown = 0;
	uint16_t combined_timer = 0;
	uint32_t subsubstep_timer_halfword = 0;

	if (hiscore_rank_p1 < 0xAu)
	{
		initials_pointer = initials_entry_p1_ADDRESS;
		sound_table_index = p1_character;
		up_buttons = p1_game_controls;
		down_buttons = p1_game_controls_last;
		change_object_counter(sound_table_index, up_buttons, down_buttons, initials_pointer);
		if (initials_entry_p1 < 0)
			initials_entry_active &= ~1u;
		label_cursor = data_00aa6c;
		tile_ram_cursor = label_cursor;
		draw_score_label(initials_pointer, label_cursor);
	}
	if (hiscore_rank_p2 < 0xAu)
	{
		a0 = initials_entry_p2_ADDRESS;
		sound_table_index = p2_character;
		up_buttons = p2_game_controls;
		down_buttons = p2_game_controls_last;
		change_object_counter(sound_table_index, up_buttons, down_buttons, a0);
		if (initials_entry_p2 < 0)
			initials_entry_active &= ~2u;
		a4 = data_00aa70;
		tile_ram_cursor = a4;
		draw_score_label(a0, a4);
	}
	if (hiscore_rank_p3 < 0xAu)
	{
		a0 = initials_entry_p3_ADDRESS;
		sound_table_index = p3_character;
		up_buttons = p3_game_controls;
		down_buttons = p3_game_controls_last;
		change_object_counter(sound_table_index, up_buttons, down_buttons, a0);
		if (initials_entry_p3 < 0)
			initials_entry_active &= ~4u;
		a4 = data_00aa74;
		tile_ram_cursor = a4;
		draw_score_label(a0, a4);
	}
	if (hiscore_rank_p4 < 0xAu)
	{
		a0 = initials_entry_p4_ADDRESS;
		sound_table_index = p4_character;
		up_buttons = p4_game_controls;
		down_buttons = p4_game_controls_last;
		change_object_counter(sound_table_index, up_buttons, down_buttons, a0);
		if (initials_entry_p4 < 0)
			initials_entry_active &= ~8u;
		a4 = data_00aa78;
		tile_ram_cursor = a4;
		draw_score_label(a0, a4);
	}
	if (initials_entry_active == 0u)
	{
		scene_subsubstep++;
		subsubstep_timer = 0u;
		scene_minor_step = 0x40u;
		sound_byte = 0xFDu;
		queue_or_play_sound(sound_byte, 0u);
		return;
	}
	minor_step_countdown = minor_step_timer;
	minor_step_timer = minor_step_countdown - 1u;
	if (minor_step_countdown <= 1u)
	{
		minor_step_timer = 0x3Bu;
		combined_timer = (((uint32_t)subsubstep_timer << 8u) | scene_minor_step);
		subsubstep_timer_halfword = combined_timer - 1u;
		subsubstep_timer = (uint8_t)(subsubstep_timer_halfword >> 8u);
		scene_minor_step = (uint8_t)subsubstep_timer_halfword;
		if (combined_timer == 0u)
		{
			scene_subsubstep++;
			subsubstep_timer = 0u;
			scene_minor_step = 0x40u;
			sound_byte = 0xFDu;
			queue_or_play_sound(sound_byte, 0u);
			return;
		}
	}
	record = text_00aa5a_ADDRESS;
	draw_mixed_score_record(record, &ignored, &ignored_2);
	a4 = data_00aa68;
	tile_ram_cursor = a4;
	score_value = (uint8_t)(((uint32_t)subsubstep_timer << 8u) | scene_minor_step);
	priority = 4u;
	draw_score_with_font(priority, score_value, a4);
}

/* Adjusts the object's timer counter up or down based on the up and down button states, clamps it to a
   range, and plays a sound when the timer changes. */
void change_object_counter(uint8_t sound_table_index, uint8_t up_buttons, uint8_t down_buttons, uint32_t object)
{
	uint8_t active_direction_mask = 0, raw_direction_mask = 0, sound_byte = 0;
	uint16_t d7 = 0, timer_slot_offset = 0;
	uint8_t counter_byte = 0, repeat_delay = 0, down_repeat_delay = 0;
	uint32_t counter_address = 0, decrement_counter_address = 0;

	if ((int8_t)mem_read8(object) < 0)
		return;
	raw_direction_mask = (up_buttons ^ down_buttons) & up_buttons;
	active_direction_mask = (uint8_t)raw_direction_mask;
	if ((raw_direction_mask & 0x30u) != 0u)
	{
		mem_write8(object, mem_read8(object) + 1u);
		if (mem_read8(object) >= 3u)
			mem_write8(object, 0xFFu);
		sound_byte = (uint8_t)data_00aa52[sound_table_index & 3u];
		queue_or_play_sound(sound_byte, 0u);
		return;
	}
	if ((active_direction_mask & 4u) != 0u)
	{
		mem_write8(object + 4u, 0xCu);
		timer_slot_offset = mem_read8(object);
		counter_address = object + 1u + timer_slot_offset;
		mem_write8(counter_address, mem_read8(counter_address) + 1u);
		if (mem_read8(object + 1u + timer_slot_offset) > 0x1Fu)
			mem_write8(object + 1u + timer_slot_offset, 0u);
		sound_byte = 0x25u;
		queue_or_play_sound(sound_byte, 0u);
		return;
	}
	if ((active_direction_mask & 8u) != 0u)
	{
		mem_write8(object + 4u, 0xCu);
		d7 = mem_read8(object);
		decrement_counter_address = object + 1u + d7;
		counter_byte = mem_read8(decrement_counter_address);
		mem_write8(decrement_counter_address, counter_byte - 1u);
		if (counter_byte == 0u)
			mem_write8(object + 1u + d7, 0x1Fu);
		sound_byte = 0x25u;
		queue_or_play_sound(sound_byte, 0u);
		return;
	}
	if ((up_buttons & 4u) != 0u)
	{
		repeat_delay = mem_read8(object + 4u);
		mem_write8(object + 4u, repeat_delay - 1u);
		if (repeat_delay > 1u)
			return;
		mem_write8(object + 4u, 0xCu);
		timer_slot_offset = mem_read8(object);
		counter_address = object + 1u + timer_slot_offset;
		mem_write8(counter_address, mem_read8(counter_address) + 1u);
		if (mem_read8(object + 1u + timer_slot_offset) > 0x1Fu)
			mem_write8(object + 1u + timer_slot_offset, 0u);
		sound_byte = 0x25u;
		queue_or_play_sound(sound_byte, 0u);
		return;
	}
	if ((up_buttons & 8u) == 0u)
		return;
	down_repeat_delay = mem_read8(object + 4u);
	mem_write8(object + 4u, down_repeat_delay - 1u);
	if (down_repeat_delay > 1u)
		return;
	mem_write8(object + 4u, 0xCu);
	d7 = mem_read8(object);
	decrement_counter_address = object + 1u + d7;
	counter_byte = mem_read8(decrement_counter_address);
	mem_write8(decrement_counter_address, counter_byte - 1u);
	if (counter_byte == 0u)
		mem_write8(object + 1u + d7, 0x1Fu);
	sound_byte = 0x25u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Copies a two-byte label from a lookup table, optionally highlights the first character, then draws the
   label string at a VRAM position. */
void draw_score_label(uint32_t label_data, uint32_t vram_position)
{
	uint8_t font_index = 0, is_sprite = 0;
	uint16_t count = 0;
	uint32_t data_stream = 0, ignored = 0, label_buffer_cursor = 0, label_source_cursor = 0;
	uint16_t loop_counter = 0;

	label_source_cursor = label_data + 1u;
	label_buffer_cursor = score_label_text_ADDRESS;
	count = 2u;
	do
	{
		mem_write8(label_buffer_cursor, data_00aa7c[mem_read8(label_source_cursor)]);
		loop_counter = count - 1u;
		count = loop_counter;
		label_source_cursor++;
		label_buffer_cursor++;
	} while (loop_counter != 0xFFFFu);
	mem_write8(label_buffer_cursor, 0x3Fu);
	if ((int8_t)mem_read8(label_data) >= 0 && (vblank_count & 2u) != 0u)
		score_label_text(mem_read8(label_data)) = 0x40u;
	data_stream = score_label_text_ADDRESS;
	is_sprite = 3u;
	font_index = 1u;
	draw_mixed_digit_string(is_sprite, font_index, data_stream, &vram_position, &ignored);
}

/* Draws the wave score display for each active player slot, writes their score entries into the result
   buffer, and resets the wave scoring state for the next round. */
void draw_wave_score_summary(void)
{
	uint8_t d0 = 0, priority = 0, rank_index = 0, score_value = 0;
	uint16_t value = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, label_data = 0, record = 0, score_data = 0, vram_position = 0;
	uint16_t combined_step_counter = 0;
	uint32_t subsubstep_timer_halfword = 0;

	record = text_00aa5a_ADDRESS;
	draw_mixed_score_record(record, &ignored, &ignored_2);
	vram_position = data_00aa68;
	tile_ram_cursor = vram_position;
	score_value = 0u;
	priority = 4u;
	draw_score_with_font(priority, score_value, vram_position);
	if (hiscore_rank_p1 < 0xAu)
	{
		label_data = initials_entry_p1_ADDRESS;
		initials_entry_p1 = -1;
		a4 = data_00aa6c;
		tile_ram_cursor = a4;
		draw_score_label(label_data, a4);
	}
	if (hiscore_rank_p2 < 0xAu)
	{
		label_data = initials_entry_p2_ADDRESS;
		initials_entry_p2 = -1;
		a4 = data_00aa70;
		tile_ram_cursor = a4;
		draw_score_label(label_data, a4);
	}
	if (hiscore_rank_p3 < 0xAu)
	{
		label_data = initials_entry_p3_ADDRESS;
		initials_entry_p3 = -1;
		a4 = data_00aa74;
		tile_ram_cursor = a4;
		draw_score_label(label_data, a4);
	}
	if (hiscore_rank_p4 < 0xAu)
	{
		label_data = initials_entry_p4_ADDRESS;
		initials_entry_p4 = -1;
		a4 = data_00aa78;
		tile_ram_cursor = a4;
		draw_score_label(label_data, a4);
	}
	combined_step_counter = (((uint32_t)subsubstep_timer << 8u) | scene_minor_step);
	subsubstep_timer_halfword = combined_step_counter - 1u;
	subsubstep_timer = (uint8_t)(subsubstep_timer_halfword >> 8u);
	scene_minor_step = (uint8_t)subsubstep_timer_halfword;
	if (combined_step_counter > 1u)
		return;
	rank_index = hiscore_rank_p1;
	if (rank_index < 0xAu)
	{
		score_data = initials_entry_p1_ADDRESS;
		write_score_entry_line(rank_index, score_data);
	}
	d0 = hiscore_rank_p2;
	if (d0 < 0xAu)
	{
		score_data = initials_entry_p2_ADDRESS;
		write_score_entry_line(d0, score_data);
	}
	d0 = hiscore_rank_p3;
	if (d0 < 0xAu)
	{
		score_data = initials_entry_p3_ADDRESS;
		write_score_entry_line(d0, score_data);
	}
	d0 = hiscore_rank_p4;
	if (d0 < 0xAu)
	{
		score_data = initials_entry_p4_ADDRESS;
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
	scene_step++;
	scene_timer = 0u;
	step_timer = 0u;
	scene_substep = 0u;
	substep_timer = 0u;
	scene_subsubstep = 0u;
	subsubstep_timer = 0u;
	scene_minor_step = 0u;
	minor_step_timer = 0u;
	scene_last_step = 0u;
}

/* Writes two BCD digits from the score data into one line of the high-score entry buffer, terminated by
   a marker. */
void write_score_entry_line(uint8_t entry_index, uint32_t score_data)
{
	uint16_t count = 0;
	uint32_t entry_buffer_cursor = 0, score_source_cursor = 0;
	uint16_t loop_counter = 0;

	entry_buffer_cursor = 0x104400u + (uint16_t)(8u * entry_index);
	score_source_cursor = score_data + 1u;
	count = 2u;
	do
	{
		mem_write8(entry_buffer_cursor, data_00aa7c[mem_read8(score_source_cursor)]);
		loop_counter = count - 1u;
		count = loop_counter;
		score_source_cursor++;
		entry_buffer_cursor++;
	} while (loop_counter != 0xFFFFu);
	mem_write8(entry_buffer_cursor, 0x3Fu);
}

/* Copies the default high-score table into the work-RAM score display buffer at startup. */
void load_default_high_scores(void)
{
	uint16_t count = 0;
	uint32_t default_score_source = 0, work_ram_write_cursor = 0;
	uint16_t remaining_score_count = 0;

	work_ram_write_cursor = 0x104400u;
	count = 9u;
	do
	{
		default_score_source = TABLE32(default_scores, (uint32_t)(int16_t)((uint32_t)count << 2));
		mem_write8(work_ram_write_cursor, mem_read8(default_score_source));
		default_score_source++;
		work_ram_write_cursor++;
		mem_write8(work_ram_write_cursor, mem_read8(default_score_source));
		default_score_source++;
		work_ram_write_cursor++;
		mem_write8(work_ram_write_cursor, mem_read8(default_score_source));
		default_score_source++;
		work_ram_write_cursor++;
		mem_write8(work_ram_write_cursor, mem_read8(default_score_source));
		default_score_source++;
		work_ram_write_cursor++;
		mem_write8(work_ram_write_cursor, mem_read8(default_score_source));
		default_score_source++;
		work_ram_write_cursor++;
		mem_write8(work_ram_write_cursor, mem_read8(default_score_source));
		default_score_source++;
		work_ram_write_cursor++;
		mem_write8(work_ram_write_cursor, mem_read8(default_score_source));
		work_ram_write_cursor++;
		mem_write8(work_ram_write_cursor, mem_read8(default_score_source + 1u));
		remaining_score_count = count - 1u;
		count = remaining_score_count;
		work_ram_write_cursor++;
	} while (remaining_score_count != 0xFFFFu);
	top_score = rom_00AC80;
}

/* Dispatches on the wave state to advance and clear the display, initialize video for the wave, or tick
   the score-entry timer. */
void handle_wave_init_state(void)
{
	switch ((uint32_t)(int8_t)scene_subsubstep)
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

	jobs_pending++;
	value = 7u;
	advance_wave_buffer(value);
	clear_all_display_ram();
	scene_subsubstep++;
}

/* Resets the layer priorities and scroll, loads the wave's palette and colour lookup tables, and queues
   the wave's start value into the wave buffer. */
void init_video_for_wave(void)
{
	uint8_t saved_output_flags = 0;
	uint16_t wave_delay = 0;
	uint32_t entry_list = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, record = 0;

	if (jobs_pending != 0u)
		return;
	io_write8(PRIORITY_5C0705, 0x24u);
	io_write8(PRIORITY_5C0709, 0x34u);
	io_write8(PRIORITY_5C0707, 0x2Cu);
	io_write8(PRIORITY_5C070B, 0x26u);
	saved_output_flags = board_output & 0xFu;
	board_output = saved_output_flags;
	io_write8(IO_1C0301, saved_output_flags);
	init_scroll_state(&ignored, &ignored_2);
	scene_subsubstep++;
	record = palette_record_00da40_ADDRESS;
	copy_palette_from_record(record, &ignored_3, &ignored_4, &ignored_5);
	entry_list = colour_cycles_010da4_ADDRESS;
	build_palette_lookup_table(entry_list);
	entry_list = colour_cycles_011098_ADDRESS;
	build_palette_lookup_table(entry_list);
	wave_delay = 0u;
	wave_delay += 0x1B00u;
	advance_wave_buffer(wave_delay);
	screen_building = 1u;
}

/* Increments the score-entry timer when the game is not in test mode. */
void tick_score_entry_timer(void)
{
	if (screen_building == 0u)
	{
		scene_substep++;
		substep_timer = 0u;
		scene_subsubstep = 0u;
	}
}

/* Processes the display list and then draws the next high-score entry, resetting the score counters when
   the entry count exceeds twenty. */
void process_and_draw_high_scores(void)
{
	process_display_list(0u);
	switch ((uint32_t)(int8_t)scene_subsubstep)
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
	if (substep_timer > 0x14u)
	{
		game_scene++;
		scene_timer = 0u;
		scene_step = 0u;
		step_timer = 0u;
		scene_substep = 0u;
		substep_timer = 0u;
		scene_subsubstep = 0u;
	}
}

/* Draws a single high-score entry line with its mixed digit string and sprite score digits, then
   advances to the next entry slot. */
void draw_high_score_entry(void)
{
	uint8_t entry_slot_index = 0, font_index = 0, is_sprite = 0, priority = 0;
	uint32_t data_stream = 0, digit_data = 0, ignored = 0, record = 0, tile_ram_cursor_copy = 0;
	uint16_t entry_slot_count = 0;

	if ((layer_b_scroll_y & 0x1FFFFFu) != 0u)
		return;
	record = high_score_texts[substep_timer];
	draw_mixed_score_record(record, &tile_ram_cursor_copy, &ignored);
	entry_slot_count = substep_timer - 3u;
	entry_slot_index = (uint8_t)entry_slot_count;
	if ((int16_t)entry_slot_count >= 0 && (uint8_t)entry_slot_index <= 9u)
	{
		tile_ram_cursor_copy = ((tile_ram_cursor_copy & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) - 0x38u;
		tile_ram_cursor = tile_ram_cursor_copy;
		data_stream = 0x104400u + (int16_t)((substep_timer - 3u) << 3);
		is_sprite = 6u;
		font_index = 1u;
		draw_mixed_digit_string(is_sprite, font_index, data_stream, &tile_ram_cursor_copy, &ignored);
		tile_ram_cursor_copy = ((tile_ram_cursor_copy & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 4u;
		tile_ram_cursor = tile_ram_cursor_copy;
		digit_data = 0x104408u + (int16_t)((substep_timer - 3u) << 3);
		priority = 3u;
		draw_high_score_digits(priority, tile_ram_cursor_copy, digit_data);
	}
	substep_timer++;
}

/* Unpacks BCD digit bytes from the digit data, then draws each digit as a sprite quad row into tile RAM
   at the given priority, inserting a blank between rows. */
void draw_high_score_digits(uint8_t priority, uint32_t tile_ram, uint32_t digit_data)
{
	uint8_t sprite_index = 0;
	uint16_t count = 0, count_2 = 0;
	uint32_t digit_stack_pointer = 0, tile_data = 0;
	uint8_t glyph_code = 0;
	uint16_t digit_count = 0, sprite_column_count = 0, sprite_column_remaining = 0;

	digit_stack_pointer = memory_sp - 4u;
	count = 3u;
	do
	{
		digit_data--;
		digit_stack_pointer--;
		mem_write8(digit_stack_pointer, mem_read8(digit_data) & 0xFu);
		digit_stack_pointer--;
		mem_write8(digit_stack_pointer, mem_read8(digit_data) >> 4);
		digit_count = count - 1u;
		count = digit_count;
	} while (digit_count != 0xFFFFu);
	priority = (uint8_t)((uint32_t)priority << 5);
	sprite_index = 0x2Eu;
	tile_data = font_0091b0_ADDRESS;
	tile_ram = draw_sprite_quad_row(priority, sprite_index, tile_ram, tile_data);
	count_2 = 7u;
	for (;;)
	{
		glyph_code = mem_read8(digit_stack_pointer);
		sprite_index = glyph_code;
		if (glyph_code != 0u)
		{
			do
			{
				sprite_index = mem_read8(digit_stack_pointer);
				tile_data = font_0091b0_ADDRESS;
				digit_stack_pointer++;
				tile_ram = draw_sprite_quad_row(priority, sprite_index, tile_ram, tile_data);
				if (count_2 == 6u || count_2 == 3u)
				{
					sprite_index = 0xFCu;
					tile_data = font_0091b0_ADDRESS;
					tile_ram = draw_sprite_quad_row(priority, sprite_index, tile_ram, tile_data);
				}
				sprite_column_count = count_2 - 1u;
				count_2 = sprite_column_count;
			} while (sprite_column_count != 0xFFFFu);
			break;
		}
		digit_stack_pointer++;
		sprite_column_remaining = count_2 - 1u;
		count_2 = sprite_column_remaining;
		if (sprite_column_remaining == 0xFFFFu)
		{
			tile_data = font_0091b0_ADDRESS;
			draw_sprite_quad_row(priority, sprite_index, tile_ram, tile_data);
			break;
		}
	}
	memory_sp = digit_stack_pointer + 4u;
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
	uint32_t tile_data_scratch = 0;

	skip_score_screen_step();
	update_score_differences();
	score = calc_rank_score_nibble(score);
	run_wave_entity_step_loop(&score, &scroll_flags, &map_base, &frame_value, &tile_index, &tile_offset, &tile_data_scratch, &tile_data_table);
	tick_game_objects_and_clear_flag(score, map_base, &scroll_flags, &frame_value, &tile_index, &tile_offset, &tile_data_scratch, &tile_data_table);
	update_riding_and_draw(scroll_flags, frame_value, tile_index, tile_offset, tile_data_scratch, tile_data_table);
	write_protection_word();
	resolve_all_sprite_overlaps();
}

/* Runs one frame of the score screen, updating score differences and rank digits, ticking objects,
   drawing sprites, writing the protection word and resolving overlaps. */
void run_score_screen_frame_alt(uint32_t score, uint32_t scroll_flags, uint32_t map_base, uint32_t frame_value, uint32_t tile_index, uint32_t tile_offset, uint32_t tile_data_table)
{
	uint32_t tile_data_scratch = 0;

	skip_score_screen_step();
	update_score_differences();
	score = calc_rank_score_nibble(score);
	run_wave_entity_step_loop(&score, &scroll_flags, &map_base, &frame_value, &tile_index, &tile_offset, &tile_data_scratch, &tile_data_table);
	tick_game_objects_and_clear_flag(score, map_base, &scroll_flags, &frame_value, &tile_index, &tile_offset, &tile_data_scratch, &tile_data_table);
	update_mounts_and_draw(scroll_flags, frame_value, tile_index, tile_offset, tile_data_scratch, tile_data_table);
	write_protection_word();
	resolve_all_sprite_overlaps();
}

/* Counts the set bits of a flags byte, looks up a rank table entry for a digit position, adds a score
   offset, clamps to the nibble range, and stores the result. */
uint32_t calc_rank_score_nibble(uint32_t score)
{
	uint32_t carry = 0;
	uint8_t player_count_local = 0, players_playing_mask = 0;
	uint16_t d7 = 0, lives_lost_accum = 0;
	uint32_t rank_step_pointer = 0;
	uint8_t p2_lives_lost_val = 0, p3_lives_lost_val = 0, rank_step_score = 0, p4_lives_lost_val = 0;

	players_playing_mask = players_playing;
	player_count_local = 0u;
	if ((players_playing_mask & 1u) != 0u)
		player_count_local++;
	if ((players_playing_mask & 2u) != 0u)
		player_count_local++;
	if ((players_playing_mask & 4u) != 0u)
		player_count_local++;
	if ((players_playing_mask & 8u) != 0u)
		player_count_local++;
	player_count = player_count_local;
	lives_lost_accum = difficulty_in_use;
	score = (score & ~0xFFu) | rank_bases[lives_lost_accum];
	d7 = p1_lives_lost;
	p2_lives_lost_val = p2_lives_lost;
	carry = (uint8_t)(d7 + p2_lives_lost_val) < d7;
	d7 = (uint8_t)(d7 + p2_lives_lost_val);
	if (carry)
		d7 = 8u;
	else
	{
		p3_lives_lost_val = p3_lives_lost;
		carry = (uint8_t)(d7 + p3_lives_lost_val) < d7;
		d7 = (uint8_t)(d7 + p3_lives_lost_val);
		if (carry)
		{
			d7 = 8u;
			rank_step_pointer = rank_steps[d7 & 0x3FFFu];
			d7 = stage_number;
			d7 = (uint8_t)(d7 + second_loop);
			rank_step_score = mem_read8(rank_step_pointer + d7);
			carry = (uint8_t)(score + rank_step_score) < (uint8_t)score;
			score = (score & ~0xFFu) | (uint8_t)(score + rank_step_score);
			if (carry)
				score = (score & ~0xFFu) | 0xF0u;
			if (game_on == 0u)
				score = 0u;
			score = (score & ~0xFFu) | ((uint8_t)score >> 4);
			difficulty_rank = score;
			return score;
		}
		p4_lives_lost_val = p4_lives_lost;
		carry = (uint8_t)(d7 + p4_lives_lost_val) < d7;
		d7 = (uint8_t)(d7 + p4_lives_lost_val);
		if (carry || d7 > 8u)
		{
			d7 = 8u;
			rank_step_pointer = rank_steps[d7 & 0x3FFFu];
			d7 = stage_number;
			d7 = (uint8_t)(d7 + second_loop);
			rank_step_score = mem_read8(rank_step_pointer + d7);
			carry = (uint8_t)(score + rank_step_score) < (uint8_t)score;
			score = (score & ~0xFFu) | (uint8_t)(score + rank_step_score);
			if (carry)
				score = (score & ~0xFFu) | 0xF0u;
			if (game_on == 0u)
				score = 0u;
			score = (score & ~0xFFu) | ((uint8_t)score >> 4);
			difficulty_rank = score;
			return score;
		}
	}
	rank_step_pointer = rank_steps[d7 & 0x3FFFu];
	d7 = stage_number;
	d7 = (uint8_t)(d7 + second_loop);
	rank_step_score = mem_read8(rank_step_pointer + d7);
	carry = (uint8_t)(score + rank_step_score) < (uint8_t)score;
	score = (score & ~0xFFu) | (uint8_t)(score + rank_step_score);
	if (carry)
		score = (score & ~0xFFu) | 0xF0u;
	if (game_on == 0u)
		score = 0u;
	score = (score & ~0xFFu) | ((uint8_t)score >> 4);
	difficulty_rank = score;
	return score;
}

/* Flushes sprite RAM and draws Steve's name text as digit sprites when the flush completes, then sets
   the timer. */
void draw_steve_name_digits(void)
{
	uint32_t update_complete = 0;
	uint32_t data_stream = 0, data_table = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	update_sprite_ram_words(&ignored, &ignored_2, &ignored_3, &update_complete);
	if (update_complete)
	{
		data_stream = steve_name_text_ADDRESS;
		data_table = font_0091b0_ADDRESS;
		draw_sprite_digits(data_table, &ignored_4, &data_stream);
		substep_timer = 0xB4u;
		scene_subsubstep++;
	}
}

/* Flushes sprite RAM and draws Billy's name text as digit sprites when the flush completes, then sets
   the timer. */
void draw_billy_name_digits(void)
{
	uint32_t update_complete = 0;
	uint32_t data_stream = 0, data_table = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	update_sprite_ram_words(&ignored, &ignored_2, &ignored_3, &update_complete);
	if (update_complete)
	{
		data_stream = billy_name_text_ADDRESS;
		data_table = font_0091b0_ADDRESS;
		draw_sprite_digits(data_table, &ignored_4, &data_stream);
		substep_timer = 0xB4u;
		scene_subsubstep++;
	}
}

/* Flushes sprite RAM and draws Bob's name text as digit sprites when the flush completes, then sets the
   timer. */
void draw_bob_name_digits(void)
{
	uint32_t update_complete = 0;
	uint32_t data_stream = 0, data_table = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	update_sprite_ram_words(&ignored, &ignored_2, &ignored_3, &update_complete);
	if (update_complete)
	{
		data_stream = bob_name_text_ADDRESS;
		data_table = font_0091b0_ADDRESS;
		draw_sprite_digits(data_table, &ignored_4, &data_stream);
		substep_timer = 0xB4u;
		scene_subsubstep++;
	}
}

/* Decrements the transition timer and, when it expires, draws the Bob name text, decompresses a palette,
   and advances the wave step. */
void show_bob_name_transition(void)
{
	uint32_t data_stream = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, source = 0;
	uint8_t timer_count = 0;

	timer_count = substep_timer;
	substep_timer = timer_count - 1u;
	if (timer_count == 1u)
	{
		data_stream = bob_name_text_ADDRESS;
		clear_sprites_to_terminator(&ignored, &data_stream);
		source = fade_06ebbc_ADDRESS;
		decompress_palette_records(source, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
		scene_subsubstep++;
		substep_timer = 0x1Eu;
	}
}

/* Flushes the sprite RAM buffer and, when it was pending, sets a delay counter to thirty and advances
   the scene step. */
void flush_sprites_and_set_short_delay(void)
{
	uint32_t update_complete = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	update_sprite_ram_words(&ignored, &ignored_2, &ignored_3, &update_complete);
	if (update_complete)
	{
		substep_timer = 0x1Eu;
		scene_subsubstep++;
	}
}

/* Executes the next map command and decompresses palette records when no wave flag is set, without
   running a wave command list. */
void advance_wave_sequence_three(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, source = 0;

	execute_next_map_command();
	if ((uint8_t)map_command_delay == 0u)
	{
		source = fade_06eeca_ADDRESS;
		decompress_palette_records(source, &ignored, &ignored_2, &ignored_3, &ignored_4);
		scene_subsubstep++;
	}
}

/* Flushes sprite RAM and draws Cormano's name text as digit sprites when the flush completes, then sets
   the timer. */
void draw_cormano_name_digits(void)
{
	uint32_t update_complete = 0;
	uint32_t data_stream = 0, data_table = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	update_sprite_ram_words(&ignored, &ignored_2, &ignored_3, &update_complete);
	if (update_complete)
	{
		data_stream = cormano_name_text_ADDRESS;
		data_table = font_0091b0_ADDRESS;
		draw_sprite_digits(data_table, &ignored_4, &data_stream);
		substep_timer = 0xB4u;
		scene_subsubstep++;
	}
}
