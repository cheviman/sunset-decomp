/**
 *    Name:        game_01.c
 *    Description: the game's functions, part 01 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Unused: an empty function body with no effect. */
void unreached_003f8c(void)
{
}

/* Checks all four players' wave button inputs, sets the active player flags, initializes wave buffer
   positions, and fills data blocks for players who pressed a button. */
void process_wave_player_input(void)
{
	uint32_t zero = 0;
	uint8_t d0 = 0;
	uint16_t value = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t t1 = 0;

	unk_1041E0 = 0u;
	zero = check_player1_input();
	if (zero == 0u && (unk_104380 != 0u || unk_104044 != 0u))
		check_wave_button_a();
	update_player2_input_flags(&ignored, &zero);
	if (zero == 0u && (unk_104380 != 0u || unk_104046 != 0u))
		check_wave_button_b();
	update_player3_input_flags(&ignored_2, &zero);
	if (zero == 0u && (unk_104380 != 0u || unk_104048 != 0u))
		check_wave_button_c();
	zero = check_player4_input();
	if (zero == 0u && (unk_104380 != 0u || unk_10404A != 0u))
		check_wave_button_d();
	t1 = unk_1041E0;
	d0 = t1;
	if (t1 == 0u)
		return;
	unk_10404D = d0;
	unk_104170 = d0;
	unk_104172 = d0;
	unk_104173 = 0u;
	unk_10418C = 1u;
	unk_104171 = 1u;
	unk_1041A0 = 0u;
	value = 0x501u;
	advance_wave_buffer(value);
	value = 0x502u;
	advance_wave_buffer(value);
	value = 0x504u;
	advance_wave_buffer(value);
	value = 0x508u;
	advance_wave_buffer(value);
	unk_104202 = unk_10439A;
	unk_10420A = 0u;
	unk_104242 = unk_10439A;
	unk_10424A = 0u;
	unk_104282 = unk_10439A;
	unk_10428A = 0u;
	unk_1042C2 = unk_10439A;
	unk_1042CA = 0u;
	if ((unk_1041E0 & 1u) == 0u)
		fill_first_data_block(&ignored_3, &ignored_4);
	if ((unk_1041E0 & 2u) == 0u)
		fill_second_data_block(&ignored_3, &ignored_4);
	if ((unk_1041E0 & 4u) == 0u)
		fill_third_data_block(&ignored_3, &ignored_4);
	if ((unk_1041E0 & 8u) == 0u)
		fill_fourth_data_block(&ignored_3, &ignored_4);
}

/* Checks the wave button A state and sets the corresponding flag in the wave input status. */
void check_wave_button_a(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	update_first_block_scroll_speed(&ignored, &ignored_2);
	unk_1041E0 |= 1u;
}

/* Checks the wave button B state and sets the corresponding flag in the wave input status. */
void check_wave_button_b(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	update_second_block_scroll_speed(&ignored, &ignored_2);
	unk_1041E0 |= 2u;
}

/* Checks the wave button C state and sets the corresponding flag in the wave input status. */
void check_wave_button_c(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	update_third_block_scroll_speed(&ignored, &ignored_2);
	unk_1041E0 |= 4u;
}

/* Checks the wave button D state and sets the corresponding flag in the wave input status. */
void check_wave_button_d(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	update_fourth_block_scroll_speed(&ignored, &ignored_2);
	unk_1041E0 |= 8u;
}

/* Checks each player's input for a join, inserts their high score if needed, records which players
   joined, and updates the display state. */
void process_player_joins(uint32_t *p_player_flags, uint32_t *p_display_state, uint32_t *p_high_score_table, uint32_t *p_score_slot_count)
{
	uint32_t player_flags = *p_player_flags;
	uint32_t zero = 0;
	uint16_t value = 0;
	uint32_t ignored = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	unk_1041E0 = 0u;
	if (unk_10418C != 0u && unk_1041A0 == 0u)
	{
		zero = check_player1_input();
		if (zero == 0u && (unk_104170 & 1u) == 0u)
		{
			player_flags = (player_flags & ~0xFFu) | unk_104044;
			if ((uint8_t)(player_flags | unk_104380) != 0u)
			{
				unk_1041E0 |= 1u;
				t1 = unk_104175;
				unk_104175 = t1 & ~1u;
				if ((t1 & 1u) == 0u)
				{
					insert_player_one_high_score(p_high_score_table, p_score_slot_count);
					value = 0x501u;
					advance_wave_buffer(value);
					unk_104202 = unk_10439A;
					unk_10420A = 0u;
				}
				update_first_block_scroll_speed(&player_flags, p_display_state);
				enter_monitor_mode();
			}
		}
		update_player2_input_flags(&ignored, &zero);
		if (zero == 0u && (unk_104170 & 2u) == 0u)
		{
			player_flags = (player_flags & ~0xFFu) | unk_104046;
			if ((uint8_t)(player_flags | unk_104380) != 0u)
			{
				unk_1041E0 |= 2u;
				t2 = unk_104175;
				unk_104175 = t2 & ~2u;
				if ((t2 & 2u) == 0u)
				{
					insert_player_two_high_score(p_high_score_table, p_score_slot_count);
					value = 0x502u;
					advance_wave_buffer(value);
					unk_104242 = unk_10439A;
					unk_10424A = 0u;
				}
				update_second_block_scroll_speed(&player_flags, p_display_state);
				reset_wave_state();
			}
		}
		update_player3_input_flags(p_high_score_table, &zero);
		if (zero == 0u && (unk_104170 & 4u) == 0u)
		{
			player_flags = (player_flags & ~0xFFu) | unk_104048;
			if ((uint8_t)(player_flags | unk_104380) != 0u)
			{
				unk_1041E0 |= 4u;
				t3 = unk_104175;
				unk_104175 = t3 & ~4u;
				if ((t3 & 4u) == 0u)
				{
					insert_player_three_high_score(p_high_score_table, p_score_slot_count);
					value = 0x504u;
					advance_wave_buffer(value);
					unk_104282 = unk_10439A;
					unk_10428A = 0u;
				}
				update_third_block_scroll_speed(&player_flags, p_display_state);
			}
		}
		zero = check_player4_input();
		if (zero == 0u && (unk_104170 & 8u) == 0u)
		{
			player_flags = (player_flags & ~0xFFu) | unk_10404A;
			if ((uint8_t)(player_flags | unk_104380) != 0u)
			{
				unk_1041E0 |= 8u;
				t4 = unk_104175;
				unk_104175 = t4 & ~8u;
				if ((t4 & 8u) == 0u)
				{
					insert_game_high_score(p_high_score_table, p_score_slot_count);
					value = 0x508u;
					advance_wave_buffer(value);
					unk_1042C2 = unk_10439A;
					unk_1042CA = 0u;
				}
				update_fourth_block_scroll_speed(&player_flags, p_display_state);
			}
		}
		t5 = unk_1041E0;
		player_flags = (player_flags & ~0xFFu) | t5;
		if (t5 != 0u)
		{
			unk_10404D |= player_flags;
			unk_104170 |= player_flags;
			unk_104172 |= player_flags;
		}
	}
	*p_player_flags = player_flags;
}

/* Fills the first data block, then sets the first scroll speed from the stored value multiplied by the
   global speed factor, clamped to 255. */
void update_first_block_scroll_speed(uint32_t *p_count, uint32_t *p_result)
{
	uint32_t d7 = 0;

	fill_first_data_block(p_count, p_result);
	d7 = unk_104044;
	if (unk_104380 != 0u)
		d7 = 1u;
	r84 = 0u;
	d7 = d7 * unk_104390;
	if (d7 >= 0x100u)
		d7 = 0xFFu;
	unk_104200 = d7;
	unk_104044 = 0u;
}

/* Fills the second data block, then sets the second scroll speed from the stored value multiplied by the
   global speed factor, clamped to 255. */
void update_second_block_scroll_speed(uint32_t *p_count, uint32_t *p_result)
{
	uint32_t d7 = 0;

	fill_second_data_block(p_count, p_result);
	d7 = unk_104046;
	if (unk_104380 != 0u)
		d7 = 1u;
	r84 = 0u;
	d7 = d7 * unk_104390;
	if (d7 >= 0x100u)
		d7 = 0xFFu;
	unk_104240 = d7;
	unk_104046 = 0u;
}

/* Fills the third data block, then sets the third scroll speed from the stored value multiplied by the
   global speed factor, clamped to 255. */
void update_third_block_scroll_speed(uint32_t *p_count, uint32_t *p_result)
{
	uint32_t d7 = 0;

	fill_third_data_block(p_count, p_result);
	d7 = unk_104048;
	if (unk_104380 != 0u)
		d7 = 1u;
	r84 = 0u;
	d7 = d7 * unk_104390;
	if (d7 >= 0x100u)
		d7 = 0xFFu;
	unk_104280 = d7;
	unk_104048 = 0u;
}

/* Fills the fourth data block, then sets the fourth scroll speed from the stored value multiplied by the
   global speed factor, clamped to 255. */
void update_fourth_block_scroll_speed(uint32_t *p_count, uint32_t *p_result)
{
	uint32_t d7 = 0;

	fill_fourth_data_block(p_count, p_result);
	d7 = unk_10404A;
	if (unk_104380 != 0u)
		d7 = 1u;
	r84 = 0u;
	d7 = d7 * unk_104390;
	if (d7 >= 0x100u)
		d7 = 0xFFu;
	unk_1042C0 = d7;
	unk_10404A = 0u;
}

/* Copies the pending flag from one byte to another and clears the source when it is set. */
void propagate_pending_flag(void)
{
	uint8_t d0 = 0;
	uint8_t t1 = 0;

	t1 = unk_104172;
	d0 = t1;
	if (t1 != 0u)
	{
		unk_104173 |= d0;
		unk_104172 = 0u;
		return;
	}
}

/* Counts down four independent timers for a boss entrance sequence, playing a sound and setting a flag
   when each expires, and resetting the processor or jumping to boot when the first two finish. */
void update_boss_entrance_timer(void)
{
	uint8_t sound_byte = 0;
	uint32_t ignored = 0;
	uint8_t t2 = 0, t3 = 0, t4 = 0, t5 = 0;
	uint16_t t1 = 0;

	if (unk_10418C == 0u)
	{
		t1 = unk_105858;
		unk_105858 = t1 - 1u;
		if (t1 <= 1u)
		{
			unk_104005 = 6u;
			unk_104007 = 0u;
			return;
		}
	}
	if (unk_104170 == 0u)
	{
		if ((unk_104176 & 1u) != 0u)
			return;
		unk_104005 = 6u;
		unk_104007 = 0u;
		return;
	}
	if (unk_104174 == 0u)
		return;
	if ((unk_104174 & 1u) != 0u)
	{
		if (unk_104200 > 1u || unk_104007 == 0u)
		{
			if (unk_10430C != 0xFFu)
				unk_10430C++;
			t2 = unk_104200;
			unk_104200 = t2 - 1u;
			if (t2 == 0u)
				unk_104200 = 0u;
			if (unk_104200 == 0u)
			{
				unk_104170 &= ~1u;
				unk_10404D &= ~1u;
				if (unk_10418C != 0u)
				{
					if (unk_1041A0 == 0u)
					{
						unk_104175 |= 1u;
						unk_10420B = 0x13u;
						sound_byte = 0x39u;
						queue_or_play_sound(sound_byte, 0u);
					}
					reset_processor();
				}
			}
			else
				unk_104172 |= 1u;
		}
		else
			unk_104172 |= 1u;
	}
	if ((unk_104174 & 2u) != 0u)
	{
		if (unk_104240 > 1u || unk_104007 == 0u)
		{
			if (unk_10430D != 0xFFu)
				unk_10430D++;
			t3 = unk_104240;
			unk_104240 = t3 - 1u;
			if (t3 == 0u)
				unk_104240 = 0u;
			if (unk_104240 == 0u)
			{
				unk_104170 &= ~2u;
				unk_10404D &= ~2u;
				if (unk_10418C != 0u)
				{
					if (unk_1041A0 == 0u)
					{
						unk_104175 |= 2u;
						unk_10424B = 0x13u;
						sound_byte = 0x39u;
						queue_or_play_sound(sound_byte, ignored);
					}
					jump_to_boot();
				}
			}
			else
				unk_104172 |= 2u;
		}
		else
			unk_104172 |= 2u;
	}
	if ((unk_104174 & 4u) != 0u)
	{
		if (unk_104280 > 1u || unk_104007 == 0u)
		{
			if (unk_10430E != 0xFFu)
				unk_10430E++;
			t4 = unk_104280;
			unk_104280 = t4 - 1u;
			if (t4 == 0u)
				unk_104280 = 0u;
			if (unk_104280 == 0u)
			{
				unk_104170 &= ~4u;
				unk_10404D &= ~4u;
				if (unk_10418C != 0u && unk_1041A0 == 0u)
				{
					unk_104175 |= 4u;
					unk_10428B = 0x13u;
					sound_byte = 0x39u;
					queue_or_play_sound(sound_byte, ignored);
				}
			}
			else
				unk_104172 |= 4u;
		}
		else
			unk_104172 |= 4u;
	}
	if ((unk_104174 & 8u) == 0u)
	{
		unk_10419F = unk_104174;
		unk_104174 = 0u;
		if (unk_104170 != 0u)
			return;
		if ((unk_104176 & 1u) == 0u)
		{
			unk_104005 = 6u;
			unk_104007 = 0u;
		}
		return;
	}
	if (unk_1042C0 > 1u || unk_104007 == 0u)
	{
		if (unk_10430F != 0xFFu)
			unk_10430F++;
		t5 = unk_1042C0;
		unk_1042C0 = t5 - 1u;
		if (t5 == 0u)
			unk_1042C0 = 0u;
		if (unk_1042C0 == 0u)
		{
			unk_104170 &= ~8u;
			unk_10404D &= ~8u;
			if (unk_10418C == 0u || unk_1041A0 != 0u)
			{
				unk_10419F = unk_104174;
				unk_104174 = 0u;
				if (unk_104170 == 0u)
				{
					if ((unk_104176 & 1u) == 0u)
					{
						unk_104005 = 6u;
						unk_104007 = 0u;
					}
				}
				return;
			}
			unk_104175 |= 8u;
			unk_1042CB = 0x13u;
			sound_byte = 0x39u;
			queue_or_play_sound(sound_byte, ignored);
			unk_10419F = unk_104174;
			unk_104174 = 0u;
			if (unk_104170 == 0u)
			{
				if ((unk_104176 & 1u) == 0u)
				{
					unk_104005 = 6u;
					unk_104007 = 0u;
				}
			}
			return;
		}
		unk_104172 |= 8u;
		unk_10419F = unk_104174;
		unk_104174 = 0u;
		if (unk_104170 == 0u)
		{
			if ((unk_104176 & 1u) == 0u)
			{
				unk_104005 = 6u;
				unk_104007 = 0u;
			}
		}
		return;
	}
	unk_104172 |= 8u;
	unk_10419F = unk_104174;
	unk_104174 = 0u;
	if (unk_104170 == 0u)
	{
		if ((unk_104176 & 1u) == 0u)
		{
			unk_104005 = 6u;
			unk_104007 = 0u;
		}
	}
}

/* Draws three rows of score digits at the tile-RAM offsets for the lower score display, updating the
   colour byte in the result. */
void draw_third_score_digit_row(uint32_t *p_colour, uint32_t *p_player, uint32_t *p_tile_index, uint32_t *p_text_table)
{
	uint32_t colour = *p_colour;
	uint32_t sprite_destination = 0;

	draw_top_score_digit_row(&colour, p_player);
	draw_middle_score_digit_row(&colour, p_player);
	draw_score_value(&colour, p_player);
	sprite_destination = TILE_RAM + 0x1D2u;
	*p_text_table = unk_1042C0_ADDRESS;
	*p_tile_index = 3u;
	draw_wave_screen_player_status(sprite_destination, &colour, p_player, p_tile_index, p_text_table);
	*p_colour = (*p_colour & 0xFFFFFF00u) | (colour & 0xFFu);
}

/* Draws one row of score digits at the upper tile-RAM offset for the score display, updating the colour
   byte in the result. */
void draw_top_score_digit_row(uint32_t *p_colour, uint32_t *p_player)
{
	uint32_t colour = *p_colour;
	uint32_t player_index = 0, player_record = 0, sprite_destination = 0;

	sprite_destination = TILE_RAM + 0x19Cu;
	player_record = unk_104200_ADDRESS;
	player_index = 0u;
	draw_wave_screen_player_status(sprite_destination, &colour, p_player, &player_index, &player_record);
	*p_colour = (*p_colour & 0xFFFFFF00u) | (colour & 0xFFu);
}

/* Draws one row of score digits at the middle tile-RAM offset for the score display, updating the colour
   byte in the result. */
void draw_middle_score_digit_row(uint32_t *p_colour, uint32_t *p_player)
{
	uint32_t colour = *p_colour;
	uint32_t player_index = 0, player_record = 0, sprite_destination = 0;

	sprite_destination = TILE_RAM + 0x1AEu;
	player_record = unk_104240_ADDRESS;
	player_index = 1u;
	draw_wave_screen_player_status(sprite_destination, &colour, p_player, &player_index, &player_record);
	*p_colour = (*p_colour & 0xFFFFFF00u) | (colour & 0xFFu);
}

/* Draws a two-digit score or value at a fixed tile location using a specific data table. */
void draw_score_value(uint32_t *p_value, uint32_t *p_tile_offset)
{
	uint32_t value = *p_value;
	uint32_t player_index = 0, player_record = 0, sprite_destination = 0;

	sprite_destination = TILE_RAM + 0x1C0u;
	player_record = unk_104280_ADDRESS;
	player_index = 2u;
	draw_wave_screen_player_status(sprite_destination, &value, p_tile_offset, &player_index, &player_record);
	*p_value = (*p_value & 0xFFFFFF00u) | (value & 0xFFu);
}

/* Draws one player's status on the wave screen by checking the player's input, drawing the wave digit
   string or score digits, and writing sprite rows for the player's state. */
void draw_wave_screen_player_status(uint32_t sprite_destination, uint32_t *p_input_flags, uint32_t *p_tile_flags, uint32_t *p_player_index, uint32_t *p_player_record)
{
	uint32_t input_flags = *p_input_flags;
	uint32_t tile_flags = *p_tile_flags;
	uint32_t player_index = *p_player_index;
	uint32_t player_record = *p_player_record;
	bool L_004798 = false, L_00480C = false, L_004818 = false, L_0048DA = false;
	uint32_t zero = 0;
	uint8_t bcd_count = 0, d7 = 0, value = 0;
	uint32_t a4 = 0, a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, source_data = 0;
	uint32_t stack = 0;
	uint8_t t1 = 0, t2 = 0;

	do
	{
		do
		{
			do
			{
				do
				{
					if (L_004798 || L_004818 || L_004818 || L_0048DA || unk_10418C == 0u)
					{
						if (L_004798 || !L_004818)
						{
							if (L_004798 || !L_004818)
							{
								if (L_004798 || !L_0048DA)
									L_004798 = false;
							}
						}
						do
						{
							if (L_00480C || L_004818 || L_004818 || L_0048DA || unk_104380 != 0u)
							{
								if (L_00480C || L_004818 || L_004818 || !L_0048DA)
								{
									if (L_00480C || !L_004818)
									{
										if (L_00480C || !L_004818)
										{
											L_00480C = false;
											if (unk_1041A2 != 0u)
												draw_wave_digit_string((uint8_t)player_index);
										}
									}
									L_004818 = false;
									source_data = word_map_004a2a_ADDRESS;
									tile_flags = IN_PAGE(tile_flags, (uint8_t)unk_104176);
									r76 = (r76 & ~0xFFu) | (tile_flags & 3u);
									write_sprite_data_pairs(sprite_destination, source_data);
								}
								L_0048DA = false;
								clear_sprite_block(sprite_destination);
								a4 = sprite_destination - 0x7Au;
								if (unk_104386 != 0u)
								{
									if (unk_104380 != 0u)
									{
										io_write8(a4, 0xA0u);
										a4++;
										io_write8(a4, 0x16u);
										a4++;
										io_write8(a4, 0xA0u);
										a4++;
										io_write8(a4, 0x22u);
										a4++;
										io_write8(a4, 0xA0u);
										a4++;
										io_write8(a4, 0x15u);
										a4++;
										io_write8(a4, 0xA0u);
										io_write8(a4 + 1u, 0x15u);
									}
									else
									{
										io_write8(a4, 0xA0u);
										a4++;
										io_write8(a4, 0x80u);
										a4++;
										io_write8(a4, 0xA0u);
										a4++;
										io_write8(a4, 0x81u);
										a4++;
										io_write8(a4, 0xA0u);
										a4++;
										io_write8(a4, 0x82u);
										bcd_count = mem_read8(ram_addresses_004834[player_index & 0x3FFFu]);
										r76 = (r76 & ~0xFFu) | 5u;
										tile_flags = (tile_flags & ~0xFFu) | (r76 & 0xFFu);
										a4++;
										write_digit_row_bcd_only((uint8_t)tile_flags, bcd_count, &player_index, &a4, &player_record);
									}
								}
							}
							else
							{
								a6 = unk_104044_ADDRESS;
								if (unk_104386 != 0u)
								{
									tile_flags = player_index;
									tile_flags = (uint16_t)(tile_flags << 2);
									r76 = tile_flags;
									a6 = ram_addresses_004834[tile_flags / 4u];
								}
								L_00480C = mem_read8(a6) != 0u;
								if (!L_00480C)
								{
									if (mem_read8(player_record + 0xBu) == 0u)
									{
										if (unk_1041A2 != 0u)
											draw_wave_digit_string((uint8_t)player_index);
										source_data = word_map_004a02_ADDRESS;
										tile_flags = IN_PAGE(tile_flags, (uint8_t)unk_104176);
										r76 = (r76 & ~0xFFu) | (tile_flags & 7u);
										write_sprite_data_pairs(sprite_destination, source_data);
										clear_sprite_block(sprite_destination);
									}
									else
									{
										if (unk_1041A2 != 0u)
											tile_flags = draw_character_tile((uint8_t)player_index);
										mem_write8(player_record + 0xBu, mem_read8(player_record + 0xBu) - 1u);
										source_data = word_map_004a7a_ADDRESS;
										write_sprite_data_pairs(sprite_destination, source_data);
										clear_sprite_block(sprite_destination);
									}
								}
							}
						} while (L_00480C);
					}
					else
					{
						if (mem_read8(player_record) == 0u)
						{
							L_004798 = (unk_104175 & shl32(1u, (int)(player_index))) == 0u;
							if (!L_004798)
							{
								switch ((uint16_t)(player_index << 2))
								{
								case 0:
									zero = check_player1_input();
									break;
								case 4:
									update_player2_input_flags(&ignored_3, &zero);
									break;
								case 8:
									update_player3_input_flags(&input_flags, &zero);
									break;
								case 12:
									zero = check_player4_input();
									break;
								}
								if (zero == 0u && unk_1041A2 != 0u && mem_read8(player_record + 0xBu) != 0u)
									mem_write8(player_record + 0xBu, mem_read8(player_record + 0xBu) - 1u);
								if ((unk_104176 & 0x3Fu) == 0u)
								{
									t1 = mem_read8(player_record + 0xBu);
									mem_write8(player_record + 0xBu, t1 - 1u);
									if (t1 == 0u)
									{
										unk_104175 &= ~shl32(1u, (int)(player_index));
										a6 = unk_104044_ADDRESS;
										if (unk_104386 != 0u)
											a6 = ram_addresses_004834[player_index & 0x3FFFu];
										if (mem_read8(a6) == 0u)
											unk_10404F &= ~shl32(1u, (int)(player_index));
										mem_write8(player_record + 0xBu, 0x60u);
										if (unk_1041A2 != 0u)
											tile_flags = draw_character_tile((uint8_t)player_index);
										mem_write8(player_record + 0xBu, mem_read8(player_record + 0xBu) - 1u);
										source_data = word_map_004a7a_ADDRESS;
										write_sprite_data_pairs(sprite_destination, source_data);
										clear_sprite_block(sprite_destination);
										*p_input_flags = (*p_input_flags & 0xFFFFFF00u) | (input_flags & 0xFFu);
										*p_tile_flags = tile_flags;
										*p_player_index = player_index;
										*p_player_record = player_record;
										return;
									}
								}
								if (unk_1041A2 != 0u)
								{
									tile_flags = render_wave_screen_digits((uint8_t)player_index, player_record);
									L_004818 = unk_104380 != 0u;
									if (!L_004818)
									{
										a6 = unk_104044_ADDRESS;
										if (unk_104386 != 0u)
										{
											tile_flags = player_index;
											tile_flags = (uint16_t)(tile_flags << 2);
											r76 = tile_flags;
											a6 = ram_addresses_004834[tile_flags / 4u];
										}
										if (mem_read8(a6) == 0u)
										{
											source_data = word_map_004a02_ADDRESS;
											tile_flags = IN_PAGE(tile_flags, (uint8_t)unk_104176);
											r76 = (r76 & ~0xFFu) | (tile_flags & 7u);
											write_sprite_data_pairs(sprite_destination, source_data);
											clear_sprite_block(sprite_destination);
											*p_input_flags = (*p_input_flags & 0xFFFFFF00u) | (input_flags & 0xFFu);
											*p_tile_flags = tile_flags;
											*p_player_index = player_index;
											*p_player_record = player_record;
											return;
										}
										L_004818 = true;
									}
								}
								if (!L_004818)
								{
									if (!L_004818)
									{
										source_data = word_map_004aca_ADDRESS;
										write_sprite_data_pairs(sprite_destination, source_data);
										draw_score_digits_at(sprite_destination, player_record);
										L_0048DA = true;
									}
								}
							}
						}
						if (!L_004798)
						{
							if (!L_004818)
							{
								if (!L_004818)
								{
									if (!L_0048DA)
									{
										source_data = word_map_004a52_ADDRESS;
										write_sprite_data_pairs(sprite_destination, source_data);
										tile_flags = LINKED(tile_flags, player_index);
										r76 = tile_flags;
										stack = player_record;
										draw_score_entry(&tile_flags, &player_index, &ignored, &ignored_2);
										player_record = stack;
										clear_sprite_block(sprite_destination);
										d7 = mem_read8(player_record);
										value = 0x5Eu;
										a4 = sprite_destination - 0x78u;
										if (d7 > 1u)
										{
											d7--;
											if (d7 > 4u)
											{
												a4 = write_sprite_header(value, a4);
												r76 &= ~0xFFu;
												tile_flags &= ~0xFFu;
												draw_digit_row_with_priority((uint8_t)tile_flags, d7, a4, &player_index, &player_record, &ignored_2);
												*p_input_flags = (*p_input_flags & 0xFFFFFF00u) | (input_flags & 0xFFu);
												*p_tile_flags = tile_flags;
												*p_player_index = player_index;
												*p_player_record = player_record;
												return;
											}
											do
											{
												a4 = write_sprite_header(value, a4);
												t2 = d7;
												d7 = (uint8_t)(t2 - 1u);
											} while (t2 != 1u);
										}
									}
								}
							}
						}
					}
				} while (L_004798);
			} while (L_004818);
		} while (L_004818);
	} while (L_0048DA);
	*p_input_flags = (*p_input_flags & 0xFFFFFF00u) | (input_flags & 0xFFu);
	*p_tile_flags = tile_flags;
	*p_player_index = player_index;
	*p_player_record = player_record;
}

/* Writes pairs of bytes from a source table to a destination buffer, stopping at a terminator and
   skipping a block on a specific marker byte. */
void write_sprite_data_pairs(uint32_t destination, uint32_t source_data)
{
	uint8_t d6 = 0, d7 = 0;
	uint32_t a4 = 0;
	uint32_t stack = 0;

	a4 = destination;
	stack = a4;
	for (;;)
	{
		d7 = mem_read8(source_data);
		source_data++;
		d6 = mem_read8(source_data);
		source_data++;
		if (d6 == 0xFFu)
			break;
		if (d6 == 0xFEu)
		{
			a4 = stack + 0x80u;
			stack = a4;
			continue;
		}
		io_write8(a4, d7);
		a4++;
		io_write8(a4, d6);
		a4++;
	}
}

/* Fills four sprite slots starting from a base address with zeros and a fixed value, then writes two
   more bytes at the end. */
void clear_sprite_block(uint32_t destination)
{
	uint16_t count = 0;
	uint32_t a4 = 0;
	uint16_t t1 = 0;

	a4 = destination - 0x7Au;
	count = 4u;
	do
	{
		io_write8(a4, 0u);
		a4++;
		io_write8(a4, 0x10u);
		t1 = count - 1u;
		count = t1;
		a4++;
	} while (t1 != 0xFFFFu);
	io_write8(a4, 0x21u);
	io_write8(a4 + 1u, 0x7Au);
}

/* Writes two bytes (a zero followed by a value) to a destination buffer and returns the advanced
   pointer. */
uint32_t write_sprite_header(uint8_t value, uint32_t destination)
{
	io_write8(destination, 0u);
	destination++;
	io_write8(destination, value);
	destination++;
	return destination;
}

/* Reads a score value from a source record and draws it as font digits at the given text destination. */
void draw_score_digits_at(uint32_t text_destination, uint32_t score_source)
{
	uint8_t priority = 0, score_value = 0;
	uint32_t a4 = 0;

	a4 = text_destination + 0xEu;
	r52 = a4;
	score_value = mem_read8(score_source + 0xBu);
	priority = 4u;
	draw_score_with_font(priority, score_value, a4);
}

/* Reads the bank number from the wave screen data record and draws the digit string for the wave screen. */
uint32_t render_wave_screen_digits(uint8_t tile_index, uint32_t wave_screen_data)
{
	uint8_t bank_number = 0, tile_index_2 = 0;
	uint32_t d4 = 0;

	tile_index_2 = (uint8_t)tile_index;
	bank_number = mem_read8(wave_screen_data + 0xBu);
	d4 = draw_wave_screen_digits(tile_index_2, bank_number);
	return d4;
}

/* Draws a character tile from the given index by calling the tile drawing routine and returning the
   result. */
uint32_t draw_character_tile(uint8_t char_index)
{
	uint8_t char_index_2 = 0;
	uint32_t d4 = 0;

	char_index_2 = (uint8_t)char_index;
	d4 = draw_char_tile_from_index(char_index_2);
	return d4;
}

/* Looks up a data table entry by index and draws a mixed string of character glyphs and sprite digits
   using the string drawing routine. */
void draw_wave_digit_string(uint8_t string_index)
{
	uint8_t font_index = 0, is_sprite = 0;
	uint32_t a4 = 0, data_stream = 0, ignored = 0;

	a4 = data_0049e8[string_index & 0x3FFFu];
	r52 = a4;
	is_sprite = 5u;
	font_index = 0u;
	data_stream = data_0049f8_ADDRESS;
	draw_mixed_digit_string(is_sprite, font_index, data_stream, &a4, &ignored);
}

/* Unused: Looks up a digit table entry by index and clears matching sprite digit glyphs from it. */
void unreached_0049ba(uint8_t digit_index)
{
	uint32_t a4 = 0, data_stream = 0;

	a4 = data_0049e8[(uint8_t)digit_index];
	r52 = a4;
	r79 = 0u;
	data_stream = data_0049f8_ADDRESS;
	clear_sprite_digits(a4, data_stream);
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

/* Initializes the bonus stage by building the palette lookup table, setting layer priorities, resetting
   scroll and stage state, setting up wave spawns, and playing the bonus stage sound. */
void init_bonus_stage(void)
{
	uint32_t entry_list = 0, ignored = 0, ignored_2 = 0;

	if (unk_104136 == 0u)
	{
		unk_104007++;
		entry_list = colour_cycles_010da4_ADDRESS;
		build_palette_lookup_table(entry_list);
		build_current_palette_table();
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x25u);
		io_write8(PRIORITY_5C070B, 0x26u);
		unk_1040A0 &= 0xFu;
		io_write8(IO_1C0301, unk_1040A0);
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
	if (unk_106043 == 0u)
		unk_104007++;
}

/* Loads waveform data, writes a start value into the wave buffer, sets the waveform state flag, and
   initialises the sound sequence counters. */
void start_waveform_sequence(void)
{
	uint16_t value = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	draw_third_score_digit_row(&ignored, &ignored_2, &ignored_3, &ignored_4);
	load_waveform_data();
	if (unk_10418C != 0u)
	{
		value = 0xF43u;
		advance_wave_buffer(value);
		unk_104006 = 0x60u;
	}
	else
	{
		value = 0xF49u;
		advance_wave_buffer(value);
		unk_104006 = 0u;
		unk_105858 = 0x3840u;
	}
	unk_104005++;
	unk_104007 = 0u;
	unk_104009 = 0u;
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
	uint8_t d7 = 0;

	d7 = unk_104300;
	if (unk_10418C != 0u)
	{
		d7 = (uint8_t)TABLE16(data_00502e, (uint32_t)(int16_t)((uint32_t)(int8_t)d7 << 1));
		unk_104305 = d7;
		queue_or_play_sound(d7, 0u);
		return;
	}
}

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

/* Stops the bonus stage by clearing the display RAM, disabling wave channels, filling test patterns, and
   resetting the stage and scroll state variables. */
void stop_bonus_stage(void)
{
	clear_all_display_ram();
	unk_10418C = 0u;
	fill_all_test_patterns();
	unk_104171 = 0u;
	unk_104170 = 0u;
	unk_104001 = 1u;
	unk_104002 = (unk_104002 & 0xFF00u) | 0x7u;
	unk_104005 = 0u;
	unk_104007 = 0u;
	unk_104009 = 0u;
}

/* Dispatches the bonus stage phase: runs the phase step, increments the frame counter, handles the wave
   state transition, or checks for a wave timeout. */
void run_bonus_stage_phase_dispatch(void)
{
	switch ((uint32_t)(int8_t)unk_104007)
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
	switch ((uint32_t)(int8_t)unk_104009)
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

	if (unk_104136 == 0u)
	{
		unk_104009++;
		clear_all_display_ram();
		unk_104136++;
		value = 7u;
		advance_wave_buffer(value);
	}
}

/* When the first block is not yet done, advances the frame counter, sets layer priorities and scroll
   mode, resets the scroll state, and copies the palette from the first record. */
void setup_first_display_block(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, record = 0;

	if (unk_104136 == 0u)
	{
		unk_104009++;
		unk_10400B = 0u;
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x25u);
		io_write8(PRIORITY_5C070B, 0x26u);
		unk_1040A0 &= 0xFu;
		io_write8(IO_1C0301, unk_1040A0);
		init_scroll_state(&ignored, &ignored_2);
		record = palette_record_00e056_ADDRESS;
		copy_palette_from_record(record, &ignored_3, &ignored_4, &ignored_5);
	}
}

/* Dispatches the current wave state step and then updates the scroll accumulators and active sprite
   objects. */
void run_wave_state_step(void)
{
	uint8_t d1 = 0, sound_byte = 0;

	if (unk_106185 != 0u)
	{
		d1 = 0x10u;
		if ((unk_104058 & 0x10u) != 0u || (unk_104059 & d1) != 0u || (unk_10405A & d1) != 0u || (unk_10405B & d1) != 0u)
		{
			sound_byte = 0u;
			play_sound_if_enabled(sound_byte, 0u);
			unk_104009++;
			return;
		}
	}
	switch ((uint32_t)(int8_t)unk_10400B)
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

	unk_104009++;
	unk_104136++;
	value = 7u;
	advance_wave_buffer(value);
	clear_all_display_ram();
}

/* When the first block is not yet done, advances the frame counter, resets a counter, sets layer
   priorities and scroll mode, resets the scroll state, and copies the palette from the second record. */
void setup_second_display_block(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, record = 0;

	if (unk_104136 == 0u)
	{
		unk_104009++;
		unk_105801 = 0u;
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x25u);
		io_write8(PRIORITY_5C070B, 0x26u);
		unk_1040A0 &= 0xFu;
		io_write8(IO_1C0301, unk_1040A0);
		init_scroll_state(&ignored, &ignored_2);
		record = palette_record_00d1aa_ADDRESS;
		copy_palette_from_record(record, &ignored_3, &ignored_4, &ignored_5);
	}
}

/* Increments the global frame counter and clears the eight following state bytes to zero. */
void reset_frame_and_clear_state(void)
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

/* Increments the global frame counter by one. */
void increment_frame_counter_four(void)
{
	unk_104007++;
}

/* Resets the wave counters and queues a sound when the wave has not started, otherwise restarts the wave
   buffer and queues the next sound command. */
void handle_wave_state_transition(void)
{
	uint8_t sound_byte = 0;
	uint16_t value = 0;
	uint32_t ignored = 0;

	if (unk_104164 == 0u)
	{
		sound_byte = 0u;
		queue_or_play_sound(sound_byte, 0u);
		unk_104300 = 0u;
		unk_104304 = 0u;
		unk_10432C = 0u;
		unk_104172 = unk_104170;
		unk_104307 = 0u;
		unk_104005 = 2u;
		unk_104007 = 0u;
		unk_104009 = 0u;
		unk_10400B = 0u;
		unk_10400D = 0u;
		return;
	}
	if (unk_10430B == 0u)
	{
		unk_10430B = 8u;
		sound_byte = 0u;
		queue_or_play_sound(sound_byte, 0u);
		unk_104300 = 0u;
		unk_104304 = 0u;
		unk_10432C = 0u;
		unk_104172 = unk_104170;
		unk_104307 = 0u;
		unk_104005 = 2u;
		unk_104007 = 0u;
		unk_104009 = 0u;
		unk_10400B = 0u;
		unk_10400D = 0u;
		return;
	}
	sound_byte = 0u;
	queue_or_play_sound(sound_byte, 0u);
	unk_104174 = 0u;
	unk_104200 = 0u;
	unk_104240 = 0u;
	unk_104280 = 0u;
	unk_1042C0 = 0u;
	unk_10404D = 0u;
	value = 0xF41u;
	advance_wave_buffer(value);
	unk_104006 = 0xF0u;
	unk_104007++;
	sound_byte = 0x86u;
	queue_or_play_sound(sound_byte, ignored);
}

/* Checks if player buttons are pressed or a timer has expired; when the timer reaches one or a button is
   pressed, it resets the wave state variables and queues a sound command. */
void check_wave_timeout(void)
{
	uint8_t sound_byte = 0;
	uint32_t input_flags = 0, player3_flags = 0;
	uint8_t t1 = 0;

	if (unk_104136 != 0u)
		return;
	update_player23_input_flags(&input_flags, &player3_flags);
	if ((uint8_t)((r67 & 0xFFu) | input_flags | player3_flags | (r76 & 0xFFu)) == 0u)
	{
		t1 = unk_104006;
		unk_104006 = t1 - 1u;
		if (t1 != 1u)
			return;
	}
	unk_104005 = 7u;
	unk_104007 = 6u;
	unk_104009 = 0u;
	sound_byte = 0u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Clears the sprite RAM, sprite buffer area, and main video RAM by filling them with zeros. */
uint32_t clear_all_display_ram(void)
{
	fill_sprite_ram_zeros();
	clear_sprite_buffer_area();
	return clear_main_video_ram();
}

/* Waits for the display to finish scanning, then clears a large block of main video RAM with zeros. */
uint32_t clear_main_video_ram(void)
{
	uint16_t count = 0;
	uint32_t d7 = 0, table = 0;

	do
	{
	} while ((io_read8(IO_1C0103) & 4u) != 0u);
	table = 0x184000u;
	count = 0x3Fu;
	d7 = fill_word_table_with_zeros(count, table);
	return d7;
}

/* Fills the K053245 sprite RAM with an incrementing byte pattern across all 128 sprite slots. */
void clear_sprite_ram_pattern(void)
{
	uint8_t d1 = 0;
	uint16_t count = 0;
	uint32_t a6 = 0;
	uint16_t t1 = 0;

	a6 = SPRITE_RAM;
	count = 0x7Fu;
	d1 = 0u;
	do
	{
		io_write8(a6 + 1u, d1);
		d1++;
		t1 = count - 1u;
		count = t1;
		a6 += 0x80u;
	} while (t1 != 0xFFFFu);
}

/* Unused: Fills the K053245 sprite RAM with a decrementing byte pattern across all 128 sprite slots. */
void unreached_006326(void)
{
	uint16_t count = 0;
	uint32_t a6 = 0;
	uint16_t t1 = 0;

	a6 = SPRITE_RAM;
	count = 0x7Fu;
	do
	{
		io_write8(a6 + 1u, (uint8_t)count);
		t1 = count - 1u;
		count = t1;
		a6 += 0x80u;
	} while (t1 != 0xFFFFu);
}

/* Clears a small block of the sprite buffer with zeros and resets the sprite write index. */
void clear_sprite_buffer_area(void)
{
	uint16_t count = 0;
	uint32_t table = 0;

	table = unk_106000_ADDRESS;
	count = 0xCu;
	fill_word_table_with_zeros(count, table);
	unk_1058FC = 0u;
}

/* Fills a 16-bit word table downward with zero pairs, clearing count entries of the buffer starting at
   the given address. */
uint32_t fill_word_table_with_zeros(uint16_t count, uint32_t table)
{
	uint32_t d7 = 0, eighth_output = 0, fifth_output = 0, first_output = 0, fourth_output = 0, second_output = 0, sixth_output = 0, third_output = 0;
	uint16_t t65 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0, t20 = 0, t21 = 0, t22 = 0, t23 = 0, t24 = 0, t25 = 0, t26 = 0, t27 = 0, t28 = 0, t29 = 0, t30 = 0, t31 = 0, t32 = 0, t33 = 0, t34 = 0, t35 = 0, t36 = 0, t37 = 0, t38 = 0, t39 = 0, t40 = 0, t41 = 0, t42 = 0, t43 = 0, t44 = 0, t45 = 0, t46 = 0, t47 = 0, t48 = 0, t49 = 0, t50 = 0, t51 = 0, t52 = 0, t53 = 0, t54 = 0, t55 = 0, t56 = 0, t57 = 0, t58 = 0, t59 = 0, t60 = 0, t61 = 0, t62 = 0, t63 = 0, t64 = 0;

	zero_output_parameters(&first_output, &second_output, &third_output, &fourth_output, &fifth_output, &sixth_output, &d7, &eighth_output);
	do
	{
		t1 = table - 4u;
		mem_write16(t1 + 2u, eighth_output);
		mem_write16(t1, eighth_output >> 16);
		t2 = t1 - 4u;
		mem_write16(t2 + 2u, d7);
		mem_write16(t2, d7 >> 16);
		t3 = t2 - 4u;
		mem_write16(t3 + 2u, sixth_output);
		mem_write16(t3, sixth_output >> 16);
		t4 = t3 - 4u;
		mem_write16(t4 + 2u, fifth_output);
		mem_write16(t4, fifth_output >> 16);
		t5 = t4 - 4u;
		mem_write16(t5 + 2u, fourth_output);
		mem_write16(t5, fourth_output >> 16);
		t6 = t5 - 4u;
		mem_write16(t6 + 2u, third_output);
		mem_write16(t6, third_output >> 16);
		t7 = t6 - 4u;
		mem_write16(t7 + 2u, second_output);
		mem_write16(t7, second_output >> 16);
		t8 = t7 - 4u;
		mem_write16(t8 + 2u, first_output);
		mem_write16(t8, first_output >> 16);
		t9 = t8 - 4u;
		mem_write16(t9 + 2u, eighth_output);
		mem_write16(t9, eighth_output >> 16);
		t10 = t9 - 4u;
		mem_write16(t10 + 2u, d7);
		mem_write16(t10, d7 >> 16);
		t11 = t10 - 4u;
		mem_write16(t11 + 2u, sixth_output);
		mem_write16(t11, sixth_output >> 16);
		t12 = t11 - 4u;
		mem_write16(t12 + 2u, fifth_output);
		mem_write16(t12, fifth_output >> 16);
		t13 = t12 - 4u;
		mem_write16(t13 + 2u, fourth_output);
		mem_write16(t13, fourth_output >> 16);
		t14 = t13 - 4u;
		mem_write16(t14 + 2u, third_output);
		mem_write16(t14, third_output >> 16);
		t15 = t14 - 4u;
		mem_write16(t15 + 2u, second_output);
		mem_write16(t15, second_output >> 16);
		t16 = t15 - 4u;
		mem_write16(t16 + 2u, first_output);
		mem_write16(t16, first_output >> 16);
		t17 = t16 - 4u;
		mem_write16(t17 + 2u, eighth_output);
		mem_write16(t17, eighth_output >> 16);
		t18 = t17 - 4u;
		mem_write16(t18 + 2u, d7);
		mem_write16(t18, d7 >> 16);
		t19 = t18 - 4u;
		mem_write16(t19 + 2u, sixth_output);
		mem_write16(t19, sixth_output >> 16);
		t20 = t19 - 4u;
		mem_write16(t20 + 2u, fifth_output);
		mem_write16(t20, fifth_output >> 16);
		t21 = t20 - 4u;
		mem_write16(t21 + 2u, fourth_output);
		mem_write16(t21, fourth_output >> 16);
		t22 = t21 - 4u;
		mem_write16(t22 + 2u, third_output);
		mem_write16(t22, third_output >> 16);
		t23 = t22 - 4u;
		mem_write16(t23 + 2u, second_output);
		mem_write16(t23, second_output >> 16);
		t24 = t23 - 4u;
		mem_write16(t24 + 2u, first_output);
		mem_write16(t24, first_output >> 16);
		t25 = t24 - 4u;
		mem_write16(t25 + 2u, eighth_output);
		mem_write16(t25, eighth_output >> 16);
		t26 = t25 - 4u;
		mem_write16(t26 + 2u, d7);
		mem_write16(t26, d7 >> 16);
		t27 = t26 - 4u;
		mem_write16(t27 + 2u, sixth_output);
		mem_write16(t27, sixth_output >> 16);
		t28 = t27 - 4u;
		mem_write16(t28 + 2u, fifth_output);
		mem_write16(t28, fifth_output >> 16);
		t29 = t28 - 4u;
		mem_write16(t29 + 2u, fourth_output);
		mem_write16(t29, fourth_output >> 16);
		t30 = t29 - 4u;
		mem_write16(t30 + 2u, third_output);
		mem_write16(t30, third_output >> 16);
		t31 = t30 - 4u;
		mem_write16(t31 + 2u, second_output);
		mem_write16(t31, second_output >> 16);
		t32 = t31 - 4u;
		mem_write16(t32 + 2u, first_output);
		mem_write16(t32, first_output >> 16);
		t33 = t32 - 4u;
		mem_write16(t33 + 2u, eighth_output);
		mem_write16(t33, eighth_output >> 16);
		t34 = t33 - 4u;
		mem_write16(t34 + 2u, d7);
		mem_write16(t34, d7 >> 16);
		t35 = t34 - 4u;
		mem_write16(t35 + 2u, sixth_output);
		mem_write16(t35, sixth_output >> 16);
		t36 = t35 - 4u;
		mem_write16(t36 + 2u, fifth_output);
		mem_write16(t36, fifth_output >> 16);
		t37 = t36 - 4u;
		mem_write16(t37 + 2u, fourth_output);
		mem_write16(t37, fourth_output >> 16);
		t38 = t37 - 4u;
		mem_write16(t38 + 2u, third_output);
		mem_write16(t38, third_output >> 16);
		t39 = t38 - 4u;
		mem_write16(t39 + 2u, second_output);
		mem_write16(t39, second_output >> 16);
		t40 = t39 - 4u;
		mem_write16(t40 + 2u, first_output);
		mem_write16(t40, first_output >> 16);
		t41 = t40 - 4u;
		mem_write16(t41 + 2u, eighth_output);
		mem_write16(t41, eighth_output >> 16);
		t42 = t41 - 4u;
		mem_write16(t42 + 2u, d7);
		mem_write16(t42, d7 >> 16);
		t43 = t42 - 4u;
		mem_write16(t43 + 2u, sixth_output);
		mem_write16(t43, sixth_output >> 16);
		t44 = t43 - 4u;
		mem_write16(t44 + 2u, fifth_output);
		mem_write16(t44, fifth_output >> 16);
		t45 = t44 - 4u;
		mem_write16(t45 + 2u, fourth_output);
		mem_write16(t45, fourth_output >> 16);
		t46 = t45 - 4u;
		mem_write16(t46 + 2u, third_output);
		mem_write16(t46, third_output >> 16);
		t47 = t46 - 4u;
		mem_write16(t47 + 2u, second_output);
		mem_write16(t47, second_output >> 16);
		t48 = t47 - 4u;
		mem_write16(t48 + 2u, first_output);
		mem_write16(t48, first_output >> 16);
		t49 = t48 - 4u;
		mem_write16(t49 + 2u, eighth_output);
		mem_write16(t49, eighth_output >> 16);
		t50 = t49 - 4u;
		mem_write16(t50 + 2u, d7);
		mem_write16(t50, d7 >> 16);
		t51 = t50 - 4u;
		mem_write16(t51 + 2u, sixth_output);
		mem_write16(t51, sixth_output >> 16);
		t52 = t51 - 4u;
		mem_write16(t52 + 2u, fifth_output);
		mem_write16(t52, fifth_output >> 16);
		t53 = t52 - 4u;
		mem_write16(t53 + 2u, fourth_output);
		mem_write16(t53, fourth_output >> 16);
		t54 = t53 - 4u;
		mem_write16(t54 + 2u, third_output);
		mem_write16(t54, third_output >> 16);
		t55 = t54 - 4u;
		mem_write16(t55 + 2u, second_output);
		mem_write16(t55, second_output >> 16);
		t56 = t55 - 4u;
		mem_write16(t56 + 2u, first_output);
		mem_write16(t56, first_output >> 16);
		t57 = t56 - 4u;
		mem_write16(t57 + 2u, eighth_output);
		mem_write16(t57, eighth_output >> 16);
		t58 = t57 - 4u;
		mem_write16(t58 + 2u, d7);
		mem_write16(t58, d7 >> 16);
		t59 = t58 - 4u;
		mem_write16(t59 + 2u, sixth_output);
		mem_write16(t59, sixth_output >> 16);
		t60 = t59 - 4u;
		mem_write16(t60 + 2u, fifth_output);
		mem_write16(t60, fifth_output >> 16);
		t61 = t60 - 4u;
		mem_write16(t61 + 2u, fourth_output);
		mem_write16(t61, fourth_output >> 16);
		t62 = t61 - 4u;
		mem_write16(t62 + 2u, third_output);
		mem_write16(t62, third_output >> 16);
		t63 = t62 - 4u;
		mem_write16(t63 + 2u, second_output);
		mem_write16(t63, second_output >> 16);
		t64 = t63 - 4u;
		mem_write16(t64 + 2u, first_output);
		mem_write16(t64, first_output >> 16);
		table = t64;
		t65 = count - 1u;
		count = t65;
	} while (t65 != 0xFFFFu);
	return d7;
}

/* Sets eight output parameters to zero through their pointers. */
void zero_output_parameters(uint32_t *p_first_output, uint32_t *p_second_output, uint32_t *p_third_output, uint32_t *p_fourth_output, uint32_t *p_fifth_output, uint32_t *p_sixth_output, uint32_t *p_seventh_output, uint32_t *p_eighth_output)
{
	*p_first_output = 0u;
	*p_second_output = 0u;
	*p_third_output = 0u;
	*p_fourth_output = 0u;
	*p_fifth_output = 0u;
	*p_sixth_output = 0u;
	*p_seventh_output = 0u;
	*p_eighth_output = 0u;
}

/* Fills the sprite RAM with zeros by writing 320 words of zero starting from the end of the block. */
void fill_sprite_ram_zeros(void)
{
	uint16_t count = 0;
	uint32_t a6 = 0, eighth_output = 0, fifth_output = 0, first_output = 0, fourth_output = 0, second_output = 0, seventh_output = 0, sixth_output = 0, third_output = 0;
	uint16_t t17 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0;

	a6 = 0x104A00u;
	count = 0xAu;
	zero_output_parameters(&first_output, &second_output, &third_output, &fourth_output, &fifth_output, &sixth_output, &seventh_output, &eighth_output);
	do
	{
		t1 = a6 - 4u;
		mem_write16(t1 + 2u, eighth_output);
		mem_write16(t1, eighth_output >> 16);
		t2 = t1 - 4u;
		mem_write16(t2 + 2u, seventh_output);
		mem_write16(t2, seventh_output >> 16);
		t3 = t2 - 4u;
		mem_write16(t3 + 2u, sixth_output);
		mem_write16(t3, sixth_output >> 16);
		t4 = t3 - 4u;
		mem_write16(t4 + 2u, fifth_output);
		mem_write16(t4, fifth_output >> 16);
		t5 = t4 - 4u;
		mem_write16(t5 + 2u, fourth_output);
		mem_write16(t5, fourth_output >> 16);
		t6 = t5 - 4u;
		mem_write16(t6 + 2u, third_output);
		mem_write16(t6, third_output >> 16);
		t7 = t6 - 4u;
		mem_write16(t7 + 2u, second_output);
		mem_write16(t7, second_output >> 16);
		t8 = t7 - 4u;
		mem_write16(t8 + 2u, first_output);
		mem_write16(t8, first_output >> 16);
		t9 = t8 - 4u;
		mem_write16(t9 + 2u, eighth_output);
		mem_write16(t9, eighth_output >> 16);
		t10 = t9 - 4u;
		mem_write16(t10 + 2u, seventh_output);
		mem_write16(t10, seventh_output >> 16);
		t11 = t10 - 4u;
		mem_write16(t11 + 2u, sixth_output);
		mem_write16(t11, sixth_output >> 16);
		t12 = t11 - 4u;
		mem_write16(t12 + 2u, fifth_output);
		mem_write16(t12, fifth_output >> 16);
		t13 = t12 - 4u;
		mem_write16(t13 + 2u, fourth_output);
		mem_write16(t13, fourth_output >> 16);
		t14 = t13 - 4u;
		mem_write16(t14 + 2u, third_output);
		mem_write16(t14, third_output >> 16);
		t15 = t14 - 4u;
		mem_write16(t15 + 2u, second_output);
		mem_write16(t15, second_output >> 16);
		t16 = t15 - 4u;
		mem_write16(t16 + 2u, first_output);
		mem_write16(t16, first_output >> 16);
		a6 = t16;
		t17 = count - 1u;
		count = t17;
	} while (t17 != 0xFFFFu);
}
