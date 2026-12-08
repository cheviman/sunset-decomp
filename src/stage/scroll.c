/**
 *    Name:        stage/scroll.c
 *    Description: the stage's scroll and camera
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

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

/* Clears the scroll state memory block, resets the scroll state machine, loads the stage record, and
   updates the stage display. */
void reset_scroll_and_stage_state(void)
{
	uint16_t count = 0;
	uint32_t a6 = 0, d7 = 0, ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0;

	d7 = 0u;
	a6 = unk_106000_ADDRESS;
	count = 0x1FFu;
	do
	{
		mem_write32(a6, d7);
		t1 = count - 1u;
		count = t1;
		a6 += 4u;
	} while (t1 != 0xFFFFu);
	init_scroll_state(&ignored, &ignored_2);
	load_stage_record();
	update_stage_display();
	unk_1060AD = 0u;
	unk_10619C = 0u;
	unk_106043 = 0u;
	unk_106042 = 0u;
}

/* Dispatches the stage display update by resetting, clearing, or starting the display depending on the
   current stage display mode. */
void update_stage_display(void)
{
	switch ((uint32_t)(int8_t)unk_104300)
	{
	case 1:
		reset_stage_display();
		return;
	case 0:
	case 2:
	case 3:
	case 5:
	case 6:
	case 7:
		clear_stage_display();
		return;
	case 4:
		start_stage_display();
		return;
	}
}

/* Resets the stage display by toggling the tile layer, clearing the stage display, and setting up the
   layer parameters. */
void reset_stage_display(void)
{
	io_write8(TILES_603900, io_read8(TILES_603900) & ~3u);
	io_write8(TILES_603900, io_read8(TILES_603900) | 2u);
	unk_106118 |= 4u;
	unk_106122 = unk_106012;
	unk_106164 = unk_106012;
	unk_10612A = 0x10u;
	unk_10612C = 8u;
	unk_106121 = 9u;
	unk_106163 = 2u;
	clear_stage_display();
}

/* Clears the stage display state by writing to the tile layer registers. */
void clear_stage_display(void)
{
}

/* Resets the stage display layer and initialises its timers and counters for a new stage. */
void start_stage_display(void)
{
	io_write8(TILES_603900, io_read8(TILES_603900) & 0xE7u);
	io_write8(TILES_603900, io_read8(TILES_603900) | 0x10u);
	unk_106119 |= 4u;
	unk_106126 = unk_10601A;
	unk_106168 = unk_10601A;
	unk_10612E = 0x10u;
	unk_106130 = 8u;
	unk_106121 = 0xDu;
	unk_106163 = 2u;
}

/* Reads the current stage's record from the area table and loads all layer priorities, tile settings,
   and display parameters into the stage state. */
void load_stage_record(void)
{
	uint32_t a6 = 0;

	a6 = TABLE32(area_records, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104300 << 2));
	unk_106008 = mem_read8(a6);
	a6++;
	unk_10600C = mem_read8(a6);
	a6++;
	unk_10600A = mem_read16(a6);
	a6 += 2u;
	unk_10600E = mem_read16(a6);
	a6 += 2u;
	unk_106010 = (unk_106010 & 0xFFu) | ((mem_read8(a6) & 0xFFu) << 8u);
	a6++;
	unk_106009 = mem_read8(a6);
	unk_106196 = unk_106009;
	a6++;
	unk_106044 = mem_read16(a6);
	a6 += 2u;
	unk_10608A = mem_read32(a6);
	a6 += 4u;
	unk_10608E = mem_read32(a6);
	a6 += 4u;
	unk_10603A = mem_read32(a6);
	a6 += 4u;
	unk_10603E = mem_read32(a6);
	a6 += 4u;
	unk_106092 = mem_read32(a6);
	a6 += 4u;
	unk_106096 = mem_read32(a6);
	a6 += 4u;
	unk_10604C = mem_read32(a6);
	a6 += 4u;
	unk_106050 = mem_read32(a6);
	a6 += 4u;
	unk_106082 = mem_read32(a6);
	a6 += 4u;
	unk_106086 = mem_read32(a6);
	a6 += 4u;
	unk_106012 = (unk_106012 & 0xFFFFu) | ((mem_read16(a6) & 0xFFFFu) << 16u);
	a6 += 2u;
	unk_106016 = (unk_106016 & 0xFFFFu) | ((mem_read16(a6) & 0xFFFFu) << 16u);
	unk_106186 = (unk_106186 & 0xFFFFu) | (((uint16_t)(unk_106016 >> 16u) & 0xFFFFu) << 16u);
	a6 += 2u;
	unk_10601A = (unk_10601A & 0xFFFFu) | ((mem_read16(a6) & 0xFFFFu) << 16u);
	a6 += 2u;
	unk_10601E = (unk_10601E & 0xFFFFu) | ((mem_read16(a6) & 0xFFFFu) << 16u);
	unk_10618A = (unk_10618A & 0xFFFFu) | (((uint16_t)(unk_10601E >> 16u) & 0xFFFFu) << 16u);
	a6 += 2u;
	unk_1060A2 = mem_read32(a6);
	a6 += 4u;
	unk_1060AE = mem_read32(a6);
	a6 += 4u;
	unk_1060A6 = mem_read32(a6);
	a6 += 4u;
	unk_1060B2 = mem_read32(a6);
	a6 += 4u;
	unk_106032 = mem_read16(a6);
	a6 += 2u;
	unk_106036 = (unk_106036 & 0xFFFFu) | ((mem_read16(a6) & 0xFFFFu) << 16u);
	a6 += 2u;
	io_write8(PRIORITY_5C0709, mem_read8(a6));
	a6++;
	io_write8(PRIORITY_5C0707, mem_read8(a6));
	a6++;
	io_write8(TILES_603B00, mem_read8(a6));
	a6++;
	io_write8(TILES_603E00, mem_read8(a6));
	a6++;
	unk_1060F8 = mem_read8(a6);
	a6++;
	unk_1060F9 = mem_read8(a6);
	a6++;
	unk_1060FA = mem_read8(a6);
	a6++;
	unk_1060FB = mem_read8(a6);
	a6++;
	unk_1060FC = mem_read8(a6);
	a6++;
	unk_1060FD = mem_read8(a6);
	a6++;
	unk_1060FE = mem_read8(a6);
	a6++;
	unk_1060FF = mem_read8(a6);
	a6++;
	unk_10610C = mem_read32(a6);
	a6 += 4u;
	unk_106110 = mem_read32(a6);
	a6 += 4u;
	unk_1060EE = mem_read32(a6);
	a6 += 4u;
	unk_1060F2 = mem_read32(a6);
	a6 += 4u;
	unk_1060E6 = mem_read32(a6);
	unk_1060EA = mem_read32(a6 + 4u);
}

/* Sets a pending event flag and initialises camera speeds or clears the stage flag depending on the
   current event mode. */
void trigger_camera_event(void)
{
	unk_106043 = 1u;
	switch ((uint32_t)(int8_t)unk_106042)
	{
	case 0:
		init_camera_speeds();
		return;
	case 1:
		clear_stage_flag();
		return;
	}
}

/* Resets the camera state and scroll speed accumulators for both axes, applying direction flags to set
   the initial scroll direction and speed, then writes a speed command into the wave buffer. */
void init_camera_speeds(void)
{
	uint16_t value = 0;
	uint32_t d1 = 0, d2 = 0;

	unk_106000 = 0u;
	unk_106002 = 0u;
	unk_106004 = 0u;
	unk_106006 = 0u;
	unk_104302 = 0u;
	unk_1060AC = 1u;
	unk_10609A = unk_106012;
	unk_10609E = unk_10601A;
	unk_1060AB = unk_106008;
	unk_106008 = (unk_106008 | 0x11u) & 0x7Fu;
	d1 = 0x40000u;
	unk_1060AA = 0x58u;
	d2 = 0xFEA00000u;
	if ((unk_106009 & 1u) != 0u)
	{
		d1 = 0u - d1;
		d2 = 0u - d2;
	}
	unk_106012 += d2;
	unk_106012 &= ~0x1FFFFFu;
	unk_1040F8 = d1;
	d1 = 0x40000u;
	d2 = 0xFEA00000u;
	if ((unk_106009 & 4u) != 0u)
	{
		d1 = 0u - d1;
		d2 = 0u - d2;
	}
	unk_10601A += d2;
	unk_10601A &= ~0x1FFFFFu;
	unk_104100 = d1;
	if (unk_104300 == 4u)
		unk_10601A = 0u;
	value = 0x1300u;
	advance_wave_buffer(value);
	unk_106042++;
}

/* Clears the stage active flag when the stage is not running. */
void clear_stage_flag(void)
{
	if (unk_1060AC == 0u)
		unk_106043 = 0u;
}

/* Renders all scroll layers and sprites, updates camera positions, dispatches screen commands from
   queued state changes, and plays stage-end or boss-approach sounds. */
void render_scroll_and_camera(uint32_t *p_scroll_command_byte, uint32_t *p_flipped_scroll_accumulator, uint32_t *p_camera_x, uint32_t *p_camera_y, uint32_t *p_vertical_speed, uint32_t *p_horizontal_speed, uint32_t *p_source_table)
{
	uint8_t sound_byte = 0;
	uint32_t axis_value = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t t1 = 0;

	draw_sprites_scroll_x(p_camera_x, p_camera_y, p_horizontal_speed, p_source_table);
	draw_sprites_scroll_y(p_camera_x, p_camera_y, p_horizontal_speed, p_source_table);
	scroll_camera_layer_rows(p_camera_x, p_camera_y, p_horizontal_speed, p_source_table);
	update_camera_scroll(p_camera_x, p_camera_y, p_vertical_speed, p_horizontal_speed);
	update_vertical_camera_scroll(p_camera_x, p_camera_y, p_vertical_speed, p_horizontal_speed);
	render_normal_scroll_layer(&ignored, &ignored_2, p_camera_x, p_camera_y, p_vertical_speed, p_horizontal_speed, &ignored_3, p_source_table, &ignored_4);
	render_flipped_scroll_layer(p_scroll_command_byte, p_flipped_scroll_accumulator, p_camera_x, p_camera_y, p_vertical_speed, p_horizontal_speed, &ignored_3, p_source_table, &ignored_4);
	unk_1040F8 = unk_1060A2;
	unk_1040FC = unk_1060AE;
	unk_104100 = unk_1060A6;
	unk_104104 = unk_1060B2;
	unk_106009 = unk_106196;
	unk_104302 = unk_106197;
	unk_1060AD = unk_10619C;
	axis_value = unk_106118_ADDRESS;
	*p_scroll_command_byte = (*p_scroll_command_byte & ~0xFFu) | unk_106198;
	r67 = (r67 & ~0xFFu) | unk_10619A;
	dispatch_screen_command((uint8_t)*p_scroll_command_byte, axis_value, p_horizontal_speed, p_source_table);
	unk_106198 = 0u;
	axis_value = unk_106119_ADDRESS;
	*p_scroll_command_byte = (*p_scroll_command_byte & ~0xFFu) | unk_106199;
	r67 = (r67 & ~0xFFu) | unk_10619B;
	dispatch_screen_command((uint8_t)*p_scroll_command_byte, axis_value, p_horizontal_speed, p_source_table);
	unk_106199 = 0u;
	if (unk_106104 == 0u || (int8_t)unk_106104 < 0)
	{
		return;
	}
	if (unk_10611F != 0u)
	{
		t1 = unk_10611F;
		unk_10611F = t1 - 1u;
		if (t1 != 1u)
		{
			return;
		}
	}
	if (unk_106120 == 0u)
	{
		unk_10611F = 0x10u;
		sound_byte = 0xDu;
		queue_or_play_sound(sound_byte, ignored_4);
		return;
	}
	unk_10611F = 0x18u;
	*p_scroll_command_byte = (*p_scroll_command_byte & ~0xFFu) | unk_106156;
	*p_scroll_command_byte = (*p_scroll_command_byte & ~0xFFu) | (uint8_t)(*p_scroll_command_byte + 1u);
	unk_106156 = *p_scroll_command_byte;
	if ((uint8_t)*p_scroll_command_byte < 2u)
	{
		if (unk_1060AD != 0u)
		{
			sound_byte = 0x5Eu;
			queue_or_play_sound(sound_byte, ignored_4);
			return;
		}
		sound_byte = 0xEu;
		queue_or_play_sound(sound_byte, ignored_4);
		return;
	}
	if ((uint8_t)*p_scroll_command_byte == 2u)
	{
		return;
	}
	unk_106156 = 0u;
	if (unk_1060AD != 0u)
	{
		sound_byte = 0x5Eu;
		queue_or_play_sound(sound_byte, ignored_4);
		return;
	}
	sound_byte = 0xEu;
	queue_or_play_sound(sound_byte, ignored_4);
}

/* Updates the camera scroll position by computing the scroll speed, clamping it to the stage boundary,
   and reading a camera keyframe table when the camera reaches the end of the current segment. */
void update_camera_scroll(uint32_t *p_camera_x, uint32_t *p_scroll_speed, uint32_t *p_vertical_speed, uint32_t *p_horizontal_speed)
{
	uint32_t camera_x = *p_camera_x;
	uint32_t scroll_speed = *p_scroll_speed;
	uint32_t zero = 0;
	uint8_t d1_2 = 0;
	uint32_t a1 = 0, d1 = 0, d3 = 0, d4 = 0, d7 = 0, ignored = 0, y_speed = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	set_stage_camera_pan();
	unk_10618E = 0u;
	unk_106192 = 0u;
	if ((unk_106008 & 8u) == 0u)
	{
		compute_scroll_speed(&d1, &y_speed, &d7);
		r84 = y_speed;
		if (d1 == 0u)
		{
			t1 = (y_speed & 0xFFFFu) | (r84 & ~0xFFFFu);
			d1 = t1;
			if ((int32_t)t1 < 0)
				d1 = 0u - d1;
		}
		else if ((int32_t)d1 < 0)
			d1 = 0u - d1;
		camera_x = AT32(unk_106032, -2) + d1;
		AT32(unk_106032, -2) = camera_x;
		*p_horizontal_speed = d1;
		d4 = unk_106044;
		d4 = (d4 << 16) | (d4 >> 16);
		t2 = camera_x;
		d3 = t2 - d4;
		if ((int32_t)d4 <= (int32_t)t2)
		{
			AT32(unk_106032, -2) = d4;
			unk_10619C = 1u;
			unk_106197 &= 0x7Fu;
			d1 -= d3;
			r70 = camera_x & 0xFF00u;
			get_horizontal_camera_speed(d1, (uint8_t)d7, &scroll_speed, p_vertical_speed);
		}
		else
		{
			a1 = unk_10608A;
			d3 = mem_read16(a1);
			a1 += 2u;
			if (d3 == 0xFFFFu)
			{
				r49 = a1;
				r70 = camera_x & 0xFF00u;
				get_horizontal_camera_speed(d1, (uint8_t)d7, &scroll_speed, p_vertical_speed);
			}
			else
			{
				d3 = (d3 << 16) | (d3 >> 16);
				t3 = camera_x;
				t4 = t3 - d3;
				zero = t4 == 0u;
				camera_x = t4;
				if (t3 < d3)
				{
					r49 = a1;
					r70 = camera_x & 0xFF00u;
					get_horizontal_camera_speed(d1, (uint8_t)d7, &scroll_speed, p_vertical_speed);
				}
				else
				{
					if (zero == 0u && (mem_read32(a1) != unk_1040F8 || mem_read32(a1 + 4u) != unk_1040FC))
					{
						AT32(unk_106032, -2) = d3;
						d1 -= camera_x;
					}
					get_horizontal_camera_speed(d1, (uint8_t)d7, &ignored, p_vertical_speed);
					unk_1060A2 = mem_read32(a1);
					a1 += 4u;
					scroll_speed = mem_read32(a1);
					unk_1060AE = scroll_speed;
					a1 += 4u;
					scroll_speed = (scroll_speed & ~0xFFu) | mem_read8(a1);
					unk_106196 &= ~3u;
					unk_106196 |= scroll_speed;
					a1++;
					scroll_speed = (scroll_speed & ~0xFFu) | mem_read8(a1);
					unk_106197 = scroll_speed;
					a1++;
					d1_2 = mem_read8(a1);
					a1++;
					unk_106198 = mem_read8(a1);
					unk_10619A = d1_2;
					a1++;
					unk_10608A = a1;
					r49 = a1;
					r70 = camera_x & 0xFF00u;
					r74 = scroll_speed;
				}
			}
		}
	}
	*p_camera_x = camera_x;
	*p_scroll_speed = scroll_speed;
}

/* Computes the horizontal camera scroll speed by scaling or snapping the current rate, then stores and
   returns both speed components. */
void get_horizontal_camera_speed(uint32_t speed_factor, uint8_t snap_flag, uint32_t *p_x_speed, uint32_t *p_y_speed)
{
	uint32_t d3 = 0, d4 = 0;
	uint32_t t1 = 0, t2 = 0;

	if (snap_flag == 0u)
	{
		d3 = unk_1040F8;
		d4 = unk_1040FC;
		scale_speed_pair(speed_factor, &d3, &d4);
	}
	else
	{
		t1 = unk_1040F8;
		d3 = t1;
		if (t1 != 0u)
		{
			if ((int32_t)unk_1040F8 >= 0)
				d3 = speed_factor;
			else
				d3 = 0u - speed_factor;
		}
		t2 = unk_1040FC;
		d4 = t2;
		if (t2 != 0u)
		{
			if ((int32_t)unk_1040FC >= 0)
				d4 = speed_factor;
			else
				d4 = 0u - speed_factor;
		}
	}
	d3 = d3 >> 8;
	d4 = d4 >> 8;
	unk_10618E = d3;
	unk_106192 = d4;
	r74 = d3;
	r76 = d4;
	*p_x_speed = d3;
	*p_y_speed = d4;
}

/* Scales both a speed pair by a fixed-point factor derived from the first argument's upper byte. */
void scale_speed_pair(uint32_t factor, uint32_t *p_scaled_x_speed, uint32_t *p_scaled_y_speed)
{
	factor = factor >> 8;
	*p_scaled_x_speed = (uint32_t)(int16_t)(*p_scaled_x_speed >> 8) * (int16_t)factor;
	*p_scaled_y_speed = (uint32_t)(int16_t)(*p_scaled_y_speed >> 8) * (int16_t)factor;
}

/* Sets the camera pan position and scroll offsets for a special stage effect, then clears the pending
   flag. */
void set_stage_camera_pan(void)
{
	if ((unk_106118 & 0x40u) != 0u && unk_105856 != 0u)
	{
		unk_1040F8 = pose_008000_ADDRESS;
		unk_1060A2 = pose_008000_ADDRESS;
		unk_1040FC = 0xFFFF8000u;
		unk_1060AE = 0xFFFF8000u;
		unk_104100 = init_video_and_palette_ADDRESS;
		unk_1060A6 = init_video_and_palette_ADDRESS;
		unk_104104 = 0xFFFFF000u;
		unk_1060B2 = 0xFFFFF000u;
		unk_106118 &= 0xBFu;
		unk_106008 |= 0x11u;
	}
}

/* Advances the vertical camera scroll by the current speed, clamping to the next scroll-table entry and
   calling get_vertical_camera_speed to set the new vertical rates. */
void update_vertical_camera_scroll(uint32_t *p_scroll_position, uint32_t *p_vertical_speed, uint32_t *p_vertical_subpixel_speed, uint32_t *p_scroll_distance)
{
	uint32_t scroll_position = *p_scroll_position;
	uint32_t vertical_speed = *p_vertical_speed;
	uint32_t zero = 0;
	uint8_t d1_2 = 0;
	uint32_t a1 = 0, d1 = 0, d3 = 0, d4 = 0, d7 = 0, ignored = 0, y_speed = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	unk_106190 = 0u;
	unk_106194 = 0u;
	if ((unk_106008 & 0x80u) == 0u)
	{
		compute_scroll_speed_multi(&d1, &y_speed, &d7);
		r84 = y_speed;
		if (d1 == 0u)
		{
			t1 = (y_speed & 0xFFFFu) | (r84 & ~0xFFFFu);
			d1 = t1;
			if ((int32_t)t1 < 0)
				d1 = 0u - d1;
		}
		else if ((int32_t)d1 < 0)
			d1 = 0u - d1;
		scroll_position = unk_106036 + d1;
		*p_scroll_distance = d1;
		unk_106036 = scroll_position;
		d4 = unk_106044;
		d4 = (d4 << 16) | (d4 >> 16);
		t2 = scroll_position;
		d3 = t2 - d4;
		if ((int32_t)d4 <= (int32_t)t2)
		{
			unk_106036 = d4;
			d1 -= d3;
			r70 = scroll_position & 0xFF00u;
			get_vertical_camera_speed(d1, (uint8_t)d7, &vertical_speed, p_vertical_subpixel_speed);
		}
		else
		{
			a1 = unk_10608E;
			d3 = mem_read16(a1);
			a1 += 2u;
			if (d3 == 0xFFFFu)
			{
				r49 = a1;
				r70 = scroll_position & 0xFF00u;
				get_vertical_camera_speed(d1, (uint8_t)d7, &vertical_speed, p_vertical_subpixel_speed);
			}
			else
			{
				d3 = (d3 << 16) | (d3 >> 16);
				t3 = scroll_position;
				t4 = t3 - d3;
				zero = t4 == 0u;
				scroll_position = t4;
				if (t3 < d3)
				{
					r49 = a1;
					r70 = scroll_position & 0xFF00u;
					get_vertical_camera_speed(d1, (uint8_t)d7, &vertical_speed, p_vertical_subpixel_speed);
				}
				else
				{
					if (zero == 0u && (mem_read32(a1) != unk_104100 || mem_read32(a1 + 4u) != unk_104104))
					{
						unk_106036 = d3;
						d1 -= scroll_position;
					}
					get_vertical_camera_speed(d1, (uint8_t)d7, &ignored, p_vertical_subpixel_speed);
					unk_1060A6 = mem_read32(a1);
					a1 += 4u;
					vertical_speed = mem_read32(a1);
					unk_1060B2 = vertical_speed;
					a1 += 4u;
					vertical_speed = (vertical_speed & ~0xFFu) | mem_read8(a1);
					unk_106196 &= ~0xCu;
					unk_106196 |= vertical_speed;
					a1++;
					vertical_speed = (vertical_speed & ~0xFFu) | mem_read8(a1);
					unk_106197 |= vertical_speed;
					a1++;
					d1_2 = mem_read8(a1);
					a1++;
					unk_106199 = mem_read8(a1);
					unk_10619B = d1_2;
					a1++;
					unk_10608E = a1;
					r49 = a1;
					r70 = scroll_position & 0xFF00u;
					r74 = vertical_speed;
				}
			}
		}
	}
	*p_scroll_position = scroll_position;
	*p_vertical_speed = vertical_speed;
}

/* Computes the vertical camera scroll speed by scaling or snapping the current rate, then stores and
   returns both speed components. */
void get_vertical_camera_speed(uint32_t speed_factor, uint8_t snap_flag, uint32_t *p_x_speed, uint32_t *p_y_speed)
{
	uint32_t d3 = 0, d4 = 0;
	uint32_t t1 = 0, t2 = 0;

	if ((uint8_t)snap_flag == 0u)
	{
		d3 = unk_104100;
		d4 = unk_104104;
		scale_speed_pair(speed_factor, &d3, &d4);
	}
	else
	{
		t1 = unk_104100;
		d3 = t1;
		if (t1 != 0u)
		{
			if ((int32_t)unk_104100 >= 0)
				d3 = speed_factor;
			else
				d3 = 0u - speed_factor;
		}
		t2 = unk_1040FC;
		d4 = t2;
		if (t2 != 0u)
		{
			if ((int32_t)unk_1040FC >= 0)
				d4 = speed_factor;
			else
				d4 = 0u - speed_factor;
		}
	}
	d3 = d3 >> 8;
	d4 = d4 >> 8;
	unk_106190 = d3;
	unk_106194 = d4;
	r74 = d3;
	r76 = d4;
	*p_x_speed = d3;
	*p_y_speed = d4;
}

/* Fetches the scroll tile line for the object, then loads the appropriate sprite stream based on its
   state flags and resets its counters. */
void load_stage_scroll_sprite(uint32_t object, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_line, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0;
	uint8_t d1 = 0;
	uint16_t d0 = 0;
	uint32_t d7 = 0, sprite_data_source = 0;

	fetch_scroll_line_with_speed(object, p_scroll_flags, p_map_base, p_tile_index, p_tile_line, &d7, p_tile_data_table, p_tile_pattern_table);
	zero = check_object_bit_clear(object);
	if (zero == 0u)
	{
		sprite_data_source = sprite_stream_067774_ADDRESS;
		load_boss_sprite_data(object, sprite_data_source, p_scroll_flags, p_map_base);
		carry = reset_object_counters(object);
	}
	else
	{
		d0 = io_read16(object + 0x36u);
		r65 = d0;
		d1 = (uint8_t)d0;
		carry = 0u;
		if ((d0 & 0x30u) != 0u)
		{
			sprite_data_source = sprite_stream_067752_ADDRESS;
			load_boss_sprite_data(object, sprite_data_source, p_scroll_flags, p_map_base);
			carry = reset_object_counters(object);
		}
		else if ((d1 & 0x40u) == 0u)
			r67 = d1;
		else if ((d1 & 7u) == 4u)
		{
			d7 = horse_rider_adjust_speed(d7, object);
			sprite_data_source = sprite_stream_0674a8_ADDRESS;
			load_boss_sprite_data(object, sprite_data_source, p_scroll_flags, p_map_base);
			carry = reset_object_counters(object);
		}
		else
		{
			d7 = horse_rider_adjust_speed(d7, object);
			sprite_data_source = sprite_stream_067486_ADDRESS;
			load_boss_sprite_data(object, sprite_data_source, p_scroll_flags, p_map_base);
			carry = reset_object_counters(object);
		}
	}
	*p_tile_position = d7;
	*p_carry = carry;
}

/* Clears the object's counters at offsets 0x78, 0x7C and 0x60, then increments the byte at offset 0x31
   and returns whether it overflowed. */
uint32_t reset_object_counters(uint32_t object)
{
	uint32_t carry = 0;
	uint8_t t1 = 0;

	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Cu, 0u);
	io_write8(object + 0x60u, 0u);
	t1 = io_read8(object + 0x31u);
	carry = (uint8_t)(t1 + 1u) < t1;
	io_write8(object + 0x31u, t1 + 1u);
	return carry;
}

/* Clears the boss's object records if its state byte indicates the end of the sequence, otherwise leaves
   the records unchanged. */
void clear_boss_records_on_end(uint32_t boss_object, uint32_t *p_updated_pointer, uint32_t *p_updated_count, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint8_t t1 = 0;

	t1 = io_read8(boss_object + 0x1Bu);
	carry = t1 < 0xFFu;
	if (t1 == 0xFFu)
		clear_object_records(boss_object, p_updated_pointer, p_updated_count, &carry);
	*p_carry = carry;
}

/* Finds the next object in the chain and updates the scroll object's position from it, then decrements a
   timer and handles wrap-around when it reaches one. */
void update_scroll_object_position(uint32_t object, uint32_t *p_count, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0;
	uint16_t d0 = 0;
	uint32_t a1 = 0;
	uint8_t t1 = 0;

	a1 = io_read32(object + 0x44u);
	find_next_object_in_memory(p_count, &a1, &zero);
	if (zero == 0u)
	{
		io_write16(object + 0x50u, mem_read16(a1 + 0xCu) + io_read16(object + 0x40u));
		d0 = (uint16_t)(mem_read16(a1 + 8u) + io_read16(object + 0x42u));
		r65 = d0;
		io_write16(object + 0x54u, d0);
	}
	t1 = io_read8(object + 0x30u);
	carry = t1 == 0u;
	io_write8(object + 0x30u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 2u, 0x81u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) - 3u);
		carry = 0u;
		io_write8(object + 0x60u, 0x80u);
	}
	*p_carry = carry;
}

/* Counts the object's timer down, fetches the scroll tile line, then loads the matching sprite stream
   and moves the object by its speed. */
void update_stage_scroll_sprite(uint32_t object, uint32_t *p_speed_flags, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_line, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_carry)
{
	uint32_t speed_flags = *p_speed_flags;
	uint32_t carry = *p_carry;
	uint32_t zero = 0;
	uint8_t d1 = 0;
	uint32_t d7 = 0, sprite_data_source = 0;
	uint8_t t1 = 0, t5 = 0;
	uint16_t t4 = 0;
	uint32_t t2 = 0, t3 = 0;

	t1 = io_read8(object + 0x30u);
	io_write8(object + 0x30u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x30u, 1u);
		if (io_read8(object + 0xFu) < 0x20u)
		{
			io_write8(object + 0xFu, io_read8(object + 0xFu) + 1u);
			t2 = io_read32(object + 0x50u) + ((uint32_t)(int16_t)io_read16(object + 0x3Cu) << 8);
			io_write16(object + 0x52u, t2);
			io_write16(object + 0x50u, t2 >> 16);
			speed_flags = (uint32_t)(int16_t)io_read16(object + 0x3Eu) << 8;
			t3 = io_read32(object + 0x54u) + speed_flags;
			io_write16(object + 0x56u, t3);
			io_write16(object + 0x54u, t3 >> 16);
			speed_flags |= io_read8(object + 0xFu);
			speed_flags = speed_flags & ~0xFF00u;
			speed_flags = (speed_flags & ~0xFFFFu) | ((uint16_t)speed_flags >> 3);
			io_write16(object + 0x64u, speed_flags);
			io_write16(object + 0x66u, speed_flags);
		}
	}
	fetch_scroll_line_with_speed(object, p_scroll_flags, p_map_base, p_tile_index, p_tile_line, &d7, p_tile_data_table, p_tile_pattern_table);
	zero = check_object_bit_clear(object);
	if (zero == 0u)
	{
		sprite_data_source = sprite_stream_067774_ADDRESS;
		load_boss_sprite_data(object, sprite_data_source, p_scroll_flags, p_map_base);
		io_write8(object + 0xFu, 0x20u);
		carry = reset_object_counters(object);
		speed_flags = (speed_flags & ~0xFFFFu) | io_read16(object + 0x48u);
		io_write16(object + 0x50u, io_read16(object + 0x50u) + speed_flags);
		speed_flags = (speed_flags & ~0xFFFFu) | io_read16(object + 0x4Au);
		speed_flags = (speed_flags & ~0xFFFFu) | (uint16_t)(speed_flags + 4u);
		t4 = io_read16(object + 0x54u);
		carry = (uint16_t)(t4 + speed_flags) < t4;
		io_write16(object + 0x54u, t4 + speed_flags);
		r65 = speed_flags;
	}
	else
	{
		speed_flags = (speed_flags & ~0xFFFFu) | io_read16(object + 0x36u);
		r65 = speed_flags;
		d1 = (uint8_t)speed_flags;
		t5 = speed_flags & 0x30u;
		carry = 0u;
		speed_flags = (speed_flags & ~0xFFu) | t5;
		if (t5 != 0u)
		{
			sprite_data_source = sprite_stream_06781a_ADDRESS;
			load_boss_sprite_data(object, sprite_data_source, p_scroll_flags, p_map_base);
			io_write8(object + 0xFu, 0x20u);
			carry = reset_object_counters(object);
			speed_flags = (speed_flags & ~0xFFFFu) | io_read16(object + 0x48u);
			io_write16(object + 0x50u, io_read16(object + 0x50u) + speed_flags);
			speed_flags = (speed_flags & ~0xFFFFu) | io_read16(object + 0x4Au);
			speed_flags = (speed_flags & ~0xFFFFu) | (uint16_t)(speed_flags + 4u);
			t4 = io_read16(object + 0x54u);
			carry = (uint16_t)(t4 + speed_flags) < t4;
			io_write16(object + 0x54u, t4 + speed_flags);
			r65 = speed_flags;
		}
		else if ((d1 & 0x40u) == 0u)
			r67 = d1;
		else if ((d1 & 7u) == 4u)
		{
			d7 = horse_rider_adjust_speed(d7, object);
			sprite_data_source = sprite_stream_0674a8_ADDRESS;
			load_boss_sprite_data(object, sprite_data_source, p_scroll_flags, p_map_base);
			io_write8(object + 0xFu, 0x20u);
			carry = reset_object_counters(object);
			speed_flags = (speed_flags & ~0xFFFFu) | io_read16(object + 0x48u);
			io_write16(object + 0x50u, io_read16(object + 0x50u) + speed_flags);
			speed_flags = (speed_flags & ~0xFFFFu) | io_read16(object + 0x4Au);
			speed_flags = (speed_flags & ~0xFFFFu) | (uint16_t)(speed_flags + 4u);
			t4 = io_read16(object + 0x54u);
			carry = (uint16_t)(t4 + speed_flags) < t4;
			io_write16(object + 0x54u, t4 + speed_flags);
			r65 = speed_flags;
		}
		else
		{
			d7 = horse_rider_adjust_speed(d7, object);
			sprite_data_source = sprite_stream_0677e0_ADDRESS;
			load_boss_sprite_data(object, sprite_data_source, p_scroll_flags, p_map_base);
			io_write8(object + 0xFu, 0x20u);
			carry = reset_object_counters(object);
			speed_flags = (speed_flags & ~0xFFFFu) | io_read16(object + 0x48u);
			io_write16(object + 0x50u, io_read16(object + 0x50u) + speed_flags);
			speed_flags = (speed_flags & ~0xFFFFu) | io_read16(object + 0x4Au);
			speed_flags = (speed_flags & ~0xFFFFu) | (uint16_t)(speed_flags + 4u);
			t4 = io_read16(object + 0x54u);
			carry = (uint16_t)(t4 + speed_flags) < t4;
			io_write16(object + 0x54u, t4 + speed_flags);
			r65 = speed_flags;
		}
	}
	*p_speed_flags = speed_flags;
	*p_tile_position = d7;
	*p_carry = carry;
}

/* Fetches the scroll layer's tile line for the object and updates its animation state when the fetch
   succeeds. */
void fetch_scroll_layer_line(uint32_t scroll_object, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_scroll_offset, uint32_t *p_tile_data, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table)
{
	uint32_t carry = 0;
	uint16_t d0 = 0;
	uint32_t d7 = 0, scroll_flags = 0;

	*p_scroll_offset = 0u;
	r84 = 0u;
	d7 = 0xFFF4u;
	io_write16(scroll_object + 0x36u, 0u);
	scroll_flags = 0u;
	fetch_scroll_line_full_scroll_layer(scroll_object, &scroll_flags, p_scroll_flags, p_map_base, p_tile_index, p_scroll_offset, &d7, p_tile_data_table, p_tile_pattern_table, &carry);
	if (carry)
		set_object_anim_value((uint8_t)*p_scroll_flags, (uint16_t)d7, scroll_object);
	io_write16(scroll_object + 0x36u, io_read16(scroll_object + 0x36u) | (*p_scroll_flags & ~0xFF00u) | (r74 & 0xFF00u));
	if (unk_104300 == 2u)
	{
		d0 = io_read16(scroll_object + 0x62u);
		r65 = d0;
		if (io_read16(scroll_object + 0x54u) <= d0)
			io_write8(scroll_object + 0x37u, io_read8(scroll_object + 0x37u) | 0x40u);
	}
	*p_tile_data = (*p_tile_data & 0xFFFF0000u) | (d7 & 0xFFFFu);
}

/* Reads the scroll object's speed values and fetches the scroll tile line with those offsets, updating
   the animation on success. */
void fetch_scroll_line_with_speed(uint32_t scroll_object, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_line, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table)
{
	uint32_t carry = 0;
	uint8_t scroll_flags = 0;
	uint32_t tile_line = 0, tile_position = 0;

	tile_line = 4u;
	r84 = 4u;
	if (io_read16(scroll_object + 0x78u) == 0u)
	{
		tile_line = 0u;
		r84 = 0u;
	}
	else if ((int16_t)io_read16(scroll_object + 0x78u) < 0)
		tile_line = (uint16_t)(0u - tile_line);
	tile_position = 8u;
	if (io_read16(scroll_object + 0x7Cu) == 0u)
		tile_position = 0u;
	else if ((int16_t)io_read16(scroll_object + 0x7Cu) < 0)
		tile_position = (uint16_t)(0u - tile_position);
	io_write16(scroll_object + 0x36u, 0u);
	scroll_flags = 0u;
	fetch_scroll_line_full(scroll_flags, scroll_object, p_scroll_flags, p_map_base, p_tile_index, &tile_line, &tile_position, p_tile_data_table, p_tile_pattern_table, &carry);
	if (carry)
		set_object_anim_value((uint8_t)*p_scroll_flags, (uint16_t)tile_position, scroll_object);
	io_write16(scroll_object + 0x36u, io_read16(scroll_object + 0x36u) | (*p_scroll_flags & ~0xFF00u) | (r74 & 0xFF00u));
	*p_tile_line = tile_line;
	*p_tile_position = tile_position;
}

/* Sets the object's animation state and value, and when the state is 3 also sets additional flags in the
   object. */
void set_object_anim_value(uint8_t state_and_flags, uint16_t animation_value, uint32_t object)
{
	uint8_t d4 = 0;

	d4 = state_and_flags & 0xFu;
	if (d4 == 3u)
	{
		io_write8(object + 0x37u, io_read8(object + 0x37u) | 0x30u);
		r76 = d4;
		return;
	}
	io_write8(object + 0x37u, io_read8(object + 0x37u) | 0x40u);
	io_write16(object + 0x76u, animation_value);
	r76 = d4;
}

/* Updates each active camera's position, and when the camera reaches a stage boundary it steps the row
   counter and advances the text layer row. */
void scroll_camera_layer_rows(uint32_t *p_colour_a, uint32_t *p_colour_b, uint32_t *p_row_offset, uint32_t *p_source_table)
{
	uint32_t carry = 0;
	uint16_t count = 0;
	uint32_t a1 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	a1 = unk_1061D8_ADDRESS;
	count = 0x2Du;
	do
	{
		if (mem_read8(a1) != 0u)
		{
			update_camera_position(a1);
			carry = check_camera_x_bounds(a1);
			if (carry == 0u)
				mem_write8(a1, 0u);
			else
			{
				carry = check_camera_y_bounds(a1);
				if (carry == 0u)
					mem_write8(a1, 0u);
				else if ((unk_106104 & 0x80u) == 0u)
				{
					t1 = mem_read8(a1 + 1u);
					mem_write8(a1 + 1u, t1 - 1u);
					if (t1 == 1u)
						advance_text_layer_row(a1, p_colour_a, p_colour_b, p_row_offset, p_source_table);
				}
			}
		}
		a1 += 0xCu;
		t2 = count - 1u;
		count = t2;
	} while (t2 != 0xFFFFu);
	r49 = a1;
}

/* Compares the camera's X position against the stage bounds to decide whether the camera can scroll
   further. */
uint32_t check_camera_x_bounds(uint32_t camera_record)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint16_t d2 = 0;

	d2 = (uint16_t)(mem_read16(camera_record + 2u) - 0x60u);
	if (mem_read8(camera_record) != 1u)
	{
		carry = 0u;
		if ((int16_t)(uint16_t)(unk_104100 >> 16u) < 0)
		{
			carry = 0u;
			if ((int16_t)d2 < 0)
			{
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				r70 = d2 & 0xFF00u;
				return carry;
			}
			carry = d2 < 0x160u;
			r70 = d2 & 0xFF00u;
			return carry;
		}
		if ((uint16_t)(unk_104100 >> 16u) == 0u)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			r70 = d2 & 0xFF00u;
			return carry;
		}
		carry = 0u;
		if ((int16_t)d2 < 0)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
			r70 = d2 & 0xFF00u;
			return carry;
		}
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		r70 = d2 & 0xFF00u;
		return carry;
	}
	carry = 0u;
	if ((int16_t)(uint16_t)(unk_1040F8 >> 16u) >= 0)
	{
		if ((uint16_t)(unk_1040F8 >> 16u) == 0u)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			r70 = d2 & 0xFF00u;
			return carry;
		}
		carry = 0u;
		if ((int16_t)d2 < 0)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
			r70 = d2 & 0xFF00u;
			return carry;
		}
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		r70 = d2 & 0xFF00u;
		return carry;
	}
	carry = 0u;
	if ((int16_t)d2 < 0)
	{
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		r70 = d2 & 0xFF00u;
		return carry;
	}
	carry = d2 < 0x160u;
	r70 = d2 & 0xFF00u;
	return carry;
}

/* Compares the camera's Y position against the stage bounds to decide whether the camera can scroll
   further. */
uint32_t check_camera_y_bounds(uint32_t camera_record)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint16_t d2 = 0;

	d2 = mem_read16(camera_record + 4u);
	if (mem_read8(camera_record) != 1u)
	{
		if ((int16_t)(uint16_t)(unk_104104 >> 16u) >= 0)
		{
			if ((int16_t)d2 >= 0)
			{
				carry = d2 < 0x10u;
				if (d2 >= 0x10u)
				{
					carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
					r70 = d2 & 0xFF00u;
					return carry;
				}
			}
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
			r70 = d2 & 0xFF00u;
			return carry;
		}
		carry = 0u;
		if ((int16_t)d2 < 0)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			r70 = d2 & 0xFF00u;
			return carry;
		}
		carry = d2 < 0xE0u;
		r70 = d2 & 0xFF00u;
		return carry;
	}
	if ((int16_t)(uint16_t)(unk_1040FC >> 16u) >= 0)
	{
		if ((int16_t)d2 < 0)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
			r70 = d2 & 0xFF00u;
			return carry;
		}
		carry = d2 < 0x10u;
		if (d2 < 0x10u)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
			r70 = d2 & 0xFF00u;
			return carry;
		}
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		r70 = d2 & 0xFF00u;
		return carry;
	}
	carry = 0u;
	if ((int16_t)d2 < 0)
	{
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		r70 = d2 & 0xFF00u;
		return carry;
	}
	carry = d2 < 0xE0u;
	r70 = d2 & 0xFF00u;
	return carry;
}

/* Reads the next text-layer row from the source pointer, then copies its metatile block into tile RAM
   and saves the new offsets and colours. */
void advance_text_layer_row(uint32_t layer_state, uint32_t *p_colour_a, uint32_t *p_colour_b, uint32_t *p_row_offset, uint32_t *p_source_table)
{
	uint32_t colour_a = *p_colour_a;
	uint32_t colour_b = *p_colour_b;
	uint32_t row_offset = *p_row_offset;
	uint32_t source_table = *p_source_table;
	uint8_t index = 0;
	uint16_t base_offset = 0;
	uint32_t a4 = 0, a6 = 0, d0 = 0, destination = 0, ignored = 0, ignored_2 = 0, table = 0;
	uint32_t stack_C = 0;

	a6 = mem_read32(layer_state + 8u);
	for (;;)
	{
		colour_a = (colour_a & ~0xFFu) | mem_read8(a6);
		a6++;
		colour_b = (colour_b & ~0xFFu) | mem_read8(a6);
		a6++;
		if ((colour_a & 0x80u) != 0u)
			break;
		if ((colour_a & 0x40u) != 0u)
		{
			a6 = mem_read32(a6);
			continue;
		}
		mem_write8(layer_state + 1u, colour_b);
		if (mem_read8(layer_state) != 1u)
		{
			d0 = TILE_RAM + 0x3000u;
			source_table = unk_10603E;
		}
		else
		{
			d0 = TILE_RAM + 0x2000u;
			source_table = unk_10603A;
		}
		colour_a = (colour_a & ~0xFFFFu) | mem_read16(layer_state + 2u);
		if ((uint16_t)colour_a >= 0x200u)
		{
			mem_write32(layer_state + 8u, a6 + 2u);
			r70 = colour_a & 0xFF00u;
			break;
		}
		colour_b = (colour_b & ~0xFFFFu) | mem_read16(layer_state + 4u);
		colour_b = (colour_b & ~0xFFFFu) | (uint16_t)(colour_b - 0x20u);
		r74 = colour_b;
		if ((uint16_t)colour_b >= 0xE0u)
		{
			mem_write32(layer_state + 8u, a6 + 2u);
			r70 = colour_a & 0xFF00u;
			break;
		}
		if (mem_read16(layer_state + 6u) == 0u)
		{
			stack_C = layer_state;
			base_offset = mem_read16(layer_state + 2u);
			index = (uint8_t)mem_read16(layer_state + 4u);
			row_offset = mem_read8(layer_state);
			row_offset = (uint8_t)(row_offset - 1u) * 0x14u;
			a4 = data_00c3aa_ADDRESS + row_offset;
			destination = DATA32(a4);
			a4 += 4u;
			r50 = DATA32(a4);
			a4 = DATA32(a4 + 4u);
			table = r50;
			calculate_tile_offset(base_offset, index, table, &d0, &destination, &a4);
			layer_state = stack_C;
			mem_write16(layer_state + 6u, a4 - 0x600000u);
		}
		a4 = mem_read16(layer_state + 6u) + 0x600000u;
		stack_C = layer_state;
		colour_b = 2u;
		r74 = 2u;
		r70 = 0u;
		colour_a = 0u;
		r49 = layer_state;
		r52 = a4;
		r67 = 0u;
		copy_metatile_block(d0, (uint16_t)colour_a, (uint8_t)colour_b, a4, source_table, &row_offset, &ignored, &ignored_2, &a6);
		mem_write32(stack_C + 8u, a6);
		break;
	}
	*p_colour_a = colour_a;
	*p_colour_b = colour_b;
	*p_row_offset = row_offset;
	*p_source_table = source_table;
}

/* Moves the camera's X and Y position by the per-frame scroll speed stored in the camera record. */
void update_camera_position(uint32_t camera_record)
{
	if (mem_read8(camera_record) != 1u)
	{
		mem_write16(camera_record + 4u, mem_read16(camera_record + 4u) + unk_104116);
		mem_write16(camera_record + 2u, mem_read16(camera_record + 2u) + (0u - unk_104114));
		return;
	}
	mem_write16(camera_record + 4u, mem_read16(camera_record + 4u) + unk_104112);
	mem_write16(camera_record + 2u, mem_read16(camera_record + 2u) + (0u - unk_104110));
}

/* Unused: Dispatches to the current bonus stage sub-state handler: scene init, map cursor update, or
   delay frame countdown. */
void unreached_05ce9e(void)
{
	switch ((uint32_t)(int8_t)unk_10400B)
	{
	case 0:
		init_bonus_stage_scene();
		return;
	case 1:
		update_map_cursors();
		return;
	case 2:
		tick_delay_frame_counter();
		return;
	}
}
