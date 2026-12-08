/**
 *    Name:        video/scores.c
 *    Description: the scores and numbers: BCD digits, score entries and the players' scoreboards
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Writes score digits from a text table into the destination buffer, converting digit characters and
   handling special control codes. */
uint32_t render_score_digits(uint16_t text_number)
{
	uint8_t d6 = 0, d7 = 0;
	uint32_t a4 = 0, a6 = 0;

	text_number = (uint16_t)((uint32_t)text_number << 2);
	if ((text_number & 0x200u) != 0u)
	{
		a6 = TABLE32(game_texts, text_number & 0x1FFu);
		d7 = unk_104130;
		for (;;)
		{
			a4 = mem_read32(a6);
			a6 += 4u;
			for (;;)
			{
				d6 = mem_read8(a6);
				a6++;
				if (d6 == 0x3Fu)
				{
					r52 = a4;
					r82 = d6;
					return a6;
				}
				if (d6 == 0x2Fu)
					break;
				mem_write8(a4, d7);
				a4++;
				mem_write8(a4, 0x10u);
				a4++;
			}
		}
	}
	a6 = TABLE32(game_texts, text_number);
	d7 = unk_104130;
	for (;;)
	{
		a4 = mem_read32(a6);
		a6 += 4u;
		for (;;)
		{
			d6 = mem_read8(a6);
			a6++;
			if (d6 == 0x3Fu)
			{
				r52 = a4;
				r82 = d6;
				return a6;
			}
			if (d6 == 0x2Fu)
				break;
			if (d6 == 0x5Bu)
			{
				mem_write8(a4, d7 | 1u);
				a4++;
				mem_write8(a4, 0xEDu);
				a4++;
				continue;
			}
			mem_write8(a4, d7);
			a4++;
			mem_write8(a4, d6 - 0x30u);
			a4++;
		}
	}
	unreachable();
}

/* Sets the palette value used when rendering score digits. */
void set_score_digit_palette(uint8_t palette_value)
{
	unk_104130 = palette_value;
}

/* Sets a secondary value stored alongside the score digit palette. */
void set_score_extra_value(uint8_t value)
{
	unk_104131 = value;
}

/* For each active score slot set by the flags in score_flags, selects the slot index and calls the
   score-adding routine to update the display. */
void update_bonus_score_display(uint8_t score_flags, uint32_t *p_slot_count, uint32_t *p_next_slot, uint32_t *p_font_table, uint32_t *p_tile_output, uint32_t *p_record_table)
{
	uint8_t slot_count = (uint8_t)*p_slot_count;
	uint16_t d4 = 0;
	uint32_t ignored = 0;

	if (unk_10418C != 0u)
	{
		slot_count = (uint8_t)score_flags;
		d4 = 0u;
		if ((slot_count & 0x10u) != 0u)
		{
			r76 = d4;
			add_score_to_display(slot_count, &ignored, p_font_table, p_tile_output, p_record_table);
		}
		d4 = 1u;
		if ((slot_count & 0x20u) != 0u)
		{
			r76 = d4;
			add_score_to_display(slot_count, &ignored, p_font_table, p_tile_output, p_record_table);
		}
		d4 = 2u;
		if ((slot_count & 0x40u) != 0u)
		{
			r76 = d4;
			add_score_to_display(slot_count, &ignored, p_font_table, p_tile_output, p_record_table);
		}
		*p_next_slot = 3u;
		r76 = 3u;
		if ((slot_count & 0x80u) != 0u)
			add_score_to_display(slot_count, p_next_slot, p_font_table, p_tile_output, p_record_table);
	}
	*p_slot_count = (*p_slot_count & 0xFFFFFF00u) | slot_count;
}

/* Adds the BCD score digits from the data table into the display buffer using BCD addition, then redraws
   the score entry if the running total changed. */
void add_score_to_display(uint8_t score_flags, uint32_t *p_slot_index, uint32_t *p_font_table, uint32_t *p_tile_output, uint32_t *p_record_table)
{
	uint32_t tile_output = *p_tile_output;
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0;
	uint32_t a4 = 0, a5 = 0, d7_2 = 0;
	uint8_t t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0;
	uint16_t t1 = 0;

	t1 = score_flags & 0xFu;
	d7 = t1;
	if (t1 == 0u)
		return;
	extend = 0u;
	a5 = data_009b8e[d7 & 0x3FFFu] - 1u;
	t2 = mem_read8(a5);
	a4 = TABLE32(data_0087b6, (uint32_t)(int16_t)(r76 << 2)) + 3u;
	t3 = mem_read8(a4);
	t4 = m68k_abcd(t3, t2, extend);
	carry = m68k_abcd_cy(t3, t2, extend);
	extend = carry;
	mem_write8(a4, t4);
	a5--;
	t5 = mem_read8(a5);
	a4--;
	t6 = mem_read8(a4);
	t7 = m68k_abcd(t6, t5, extend);
	carry = m68k_abcd_cy(t6, t5, extend);
	extend = carry;
	mem_write8(a4, t7);
	a5--;
	t8 = mem_read8(a5);
	a4--;
	t9 = mem_read8(a4);
	t10 = m68k_abcd(t9, t8, extend);
	carry = m68k_abcd_cy(t9, t8, extend);
	extend = carry;
	mem_write8(a4, t10);
	a4--;
	mem_write8(a4, m68k_abcd(mem_read8(a4), mem_read8(a5 - 1u), extend));
	if (mem_read8(a4) >= 0x10u)
		mem_write32(a4, 0x9999990u);
	d7_2 = mem_read32(a4);
	*p_record_table = unk_104120_ADDRESS;
	if (d7_2 <= unk_104120)
	{
		*p_slot_index = r76 & 0xFFu;
		*p_tile_output = a5;
		draw_score_entry(p_slot_index, p_font_table, p_tile_output, p_record_table);
		return;
	}
	unk_104120 = d7_2;
	*p_slot_index = r76 & 0xFFu;
	*p_tile_output = a5;
	draw_score_entry(p_slot_index, p_font_table, p_tile_output, p_record_table);
}

/* Dispatches to the correct score-entry drawing routine based on the slot index to render a single
   player's score on screen. */
void draw_score_entry(uint32_t *p_slot_index, uint32_t *p_font_table, uint32_t *p_tile_output, uint32_t *p_record_table)
{
	r84 = 0u;
	switch ((uint8_t)*p_slot_index)
	{
	case 0:
		draw_first_score_entry(p_slot_index, p_font_table, p_tile_output, p_record_table);
		return;
	case 1:
		draw_second_score_entry(p_slot_index, p_font_table, p_tile_output, p_record_table);
		return;
	case 2:
		draw_third_player_score(p_slot_index, p_font_table, p_tile_output, p_record_table);
		return;
	case 3:
		draw_fourth_player_score(p_slot_index, p_font_table, p_tile_output, p_record_table);
		return;
	}
}

/* Draws the first high-score entry at tile RAM offset 0x19E using the first score record table. */
void draw_first_score_entry(uint32_t *p_glyph_count, uint32_t *p_font_table, uint32_t *p_output_slot, uint32_t *p_record)
{
	uint32_t vram_position = 0;

	*p_record = unk_104206_ADDRESS;
	vram_position = TILE_RAM + 0x19Eu;
	r52 = TILE_RAM + 0x19Eu;
	draw_score_digits_with_glyphs(vram_position, *p_record, p_glyph_count, p_font_table, p_output_slot);
}

/* Draws the second high-score entry at tile RAM offset 0x1B0 using the second score record table. */
void draw_second_score_entry(uint32_t *p_glyph_count, uint32_t *p_font_table, uint32_t *p_output_slot, uint32_t *p_record)
{
	uint32_t vram_position = 0;

	*p_record = unk_104246_ADDRESS;
	vram_position = TILE_RAM + 0x1B0u;
	r52 = TILE_RAM + 0x1B0u;
	draw_score_digits_with_glyphs(vram_position, *p_record, p_glyph_count, p_font_table, p_output_slot);
}

/* Draws the third player's score entry using the third player's record at the third player's tile
   position. */
void draw_third_player_score(uint32_t *p_glyph_count, uint32_t *p_font_table, uint32_t *p_output_slot, uint32_t *p_score_record)
{
	uint32_t vram_position = 0;

	*p_score_record = unk_104286_ADDRESS;
	vram_position = TILE_RAM + 0x1C2u;
	r52 = TILE_RAM + 0x1C2u;
	draw_score_digits_with_glyphs(vram_position, *p_score_record, p_glyph_count, p_font_table, p_output_slot);
}

/* Draws the fourth player's score entry using the fourth player's record at the fourth player's tile
   position. */
void draw_fourth_player_score(uint32_t *p_glyph_count, uint32_t *p_font_table, uint32_t *p_output_slot, uint32_t *p_score_record)
{
	uint32_t vram_position = 0;

	*p_score_record = unk_1042C6_ADDRESS;
	vram_position = TILE_RAM + 0x1D4u;
	r52 = TILE_RAM + 0x1D4u;
	draw_score_digits_with_glyphs(vram_position, *p_score_record, p_glyph_count, p_font_table, p_output_slot);
}

/* Unused: Draws a score entry for the first player's record at the first player's tile position. */
void unreached_008796(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, record = 0, vram_position = 0;

	record = unk_104120_ADDRESS;
	vram_position = TILE_RAM + 0x1B8u;
	r52 = TILE_RAM + 0x1B8u;
	draw_score_digits_with_glyphs(vram_position, record, &ignored, &ignored_2, &ignored_3);
}

/* Writes each digit of the record into the buffer, substituting a blank digit pair for any zero nibble,
   then appends a terminator. */
void draw_record_digits_with_blanks(uint32_t buffer, uint32_t record)
{
	uint8_t digit = 0;

	buffer += 2u;
	if ((mem_read8(record) & 0xFu) != 0u)
	{
		draw_boss_score_record(buffer, record);
		return;
	}
	buffer = write_blank_digit_pair(buffer);
	if (mem_read8(record + 1u) >> 4 != 0u)
	{
		draw_boss_score_digits(buffer, record);
		return;
	}
	buffer = write_blank_digit_pair(buffer);
	if ((mem_read8(record + 1u) & 0xFu) != 0u)
	{
		write_score_digit(buffer, record);
		return;
	}
	buffer = write_blank_digit_pair(buffer);
	if (mem_read8(record + 2u) >> 4 != 0u)
	{
		draw_score_digit_pair(buffer, record);
		return;
	}
	buffer = write_blank_digit_pair(buffer);
	if ((mem_read8(record + 2u) & 0xFu) != 0u)
	{
		digit = mem_read8(record + 2u) & 0xFu;
		buffer = write_score_digit_pair(digit, buffer);
	}
	else
		buffer = write_blank_digit_pair(buffer);
	mem_write8(buffer, 1u);
	mem_write8(buffer + 1u, 0x7Fu);
}

/* Unused: Writes the high nibble of the record as a digit pair into the buffer, then draws the full boss
   score record. */
void unreached_00880c(uint32_t buffer, uint32_t record)
{
	uint8_t digit = 0;

	digit = mem_read8(record) >> 4;
	buffer = write_score_digit_pair(digit, buffer);
	draw_boss_score_record(buffer, record);
}

/* Writes the low nibble of the record as a score digit pair, then draws the full two-digit boss score
   from the record. */
void draw_boss_score_record(uint32_t buffer, uint32_t record)
{
	uint8_t digit = 0;

	digit = mem_read8(record) & 0xFu;
	buffer = write_score_digit_pair(digit, buffer);
	draw_boss_score_digits(buffer, record);
}

/* Writes the high nibble of the source byte as a score digit pair into the buffer, then draws the full
   two-digit score from the source. */
void draw_boss_score_digits(uint32_t buffer, uint32_t source)
{
	uint8_t digit = 0;

	digit = mem_read8(source + 1u) >> 4;
	buffer = write_score_digit_pair(digit, buffer);
	write_score_digit(buffer, source);
}

/* Writes a single score digit from the source into the buffer, then draws a two-digit score pair from
   the same source. */
void write_score_digit(uint32_t buffer, uint32_t source)
{
	uint8_t digit = 0;

	digit = mem_read8(source + 1u) & 0xFu;
	buffer = write_score_digit_pair(digit, buffer);
	draw_score_digit_pair(buffer, source);
}

/* Reads two nibbles from the source byte and writes them as a two-digit score pair into the buffer, then
   appends a terminator. */
void draw_score_digit_pair(uint32_t buffer, uint32_t source)
{
	uint8_t digit = 0;

	digit = mem_read8(source + 2u) >> 4;
	buffer = write_score_digit_pair(digit, buffer);
	digit = mem_read8(source + 2u) & 0xFu;
	buffer = write_score_digit_pair(digit, buffer);
	mem_write8(buffer, 1u);
	mem_write8(buffer + 1u, 0x7Fu);
}

/* Writes a single blank digit pair (value sixteen) into the buffer and returns the advanced buffer
   pointer. */
uint32_t write_blank_digit_pair(uint32_t buffer)
{
	uint8_t digit = 0;

	digit = 0x10u;
	return write_score_digit_pair(digit, buffer);
}

/* Writes a two-byte score digit pair into the buffer and advances the buffer pointer. */
uint32_t write_score_digit_pair(uint8_t digit, uint32_t buffer)
{
	mem_write8(buffer, 0u);
	buffer++;
	mem_write8(buffer, digit);
	buffer++;
	return buffer;
}

/* Draws a score entry by placing priority glyphs and individual glyph digits from the record at
   successive VRAM positions until all nibbles are consumed. */
void draw_score_digits_with_glyphs(uint32_t vram_position, uint32_t record, uint32_t *p_glyph_count, uint32_t *p_font_table, uint32_t *p_output_slot)
{
	uint8_t index = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	if ((mem_read8(record) & 0xFu) != 0u)
	{
		vram_position = draw_single_glyph(vram_position);
		draw_score_entry_line(vram_position, record, p_font_table, p_output_slot);
		return;
	}
	if (mem_read8(record + 1u) >> 4 != 0u)
	{
		vram_position = draw_single_glyph(vram_position);
		draw_glyph_and_score_digits(vram_position, record, p_font_table, p_output_slot);
		return;
	}
	draw_priority_glyph(p_glyph_count, &vram_position);
	if ((mem_read8(record + 1u) & 0xFu) != 0u)
	{
		vram_position = draw_single_glyph(vram_position);
		draw_glyph_and_score(vram_position, record, p_font_table, p_output_slot);
		return;
	}
	draw_priority_glyph(p_glyph_count, &vram_position);
	if (mem_read8(record + 2u) >> 4 != 0u)
	{
		vram_position = draw_single_glyph(vram_position);
		draw_score_with_glyph(vram_position, record, p_font_table, p_output_slot);
		return;
	}
	draw_priority_glyph(p_glyph_count, &vram_position);
	if ((mem_read8(record + 2u) & 0xFu) != 0u)
	{
		vram_position = draw_single_glyph(vram_position);
		draw_glyph_digits(vram_position, record, p_font_table, p_output_slot);
		return;
	}
	draw_priority_glyph(p_glyph_count, &vram_position);
	if (mem_read8(record + 3u) >> 4 != 0u)
	{
		vram_position = draw_single_glyph(vram_position);
		index = mem_read8(record + 3u) >> 4;
		draw_glyph_with_slot(index, &ignored, &vram_position, &ignored_2);
	}
	else
	{
		draw_priority_glyph(p_glyph_count, &vram_position);
		vram_position = draw_single_glyph(vram_position);
	}
	index = mem_read8(record + 3u) & 0xFu;
	draw_glyph_with_slot(index, p_font_table, &vram_position, p_output_slot);
}

/* Unused: Draws a single glyph from the record's high nibble followed by the score entry line at the
   given VRAM position. */
void unreached_0088b0(uint32_t vram_position, uint32_t record)
{
	uint8_t index = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	vram_position = draw_single_glyph(vram_position);
	index = mem_read8(record) >> 4;
	draw_glyph_with_slot(index, &ignored, &vram_position, &ignored_2);
	draw_score_entry_line(vram_position, record, &ignored, &ignored_2);
}

/* Draws a single glyph from the record's low nibble followed by the score digits at the given VRAM
   position. */
void draw_score_entry_line(uint32_t vram_position, uint32_t record, uint32_t *p_font_table, uint32_t *p_output_slot)
{
	uint8_t index = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	index = mem_read8(record) & 0xFu;
	draw_glyph_with_slot(index, &ignored, &vram_position, &ignored_2);
	draw_glyph_and_score_digits(vram_position, record, p_font_table, p_output_slot);
}

/* Draws a glyph from the record's high nibble followed by the score digits at the given VRAM position. */
void draw_glyph_and_score_digits(uint32_t vram_position, uint32_t record, uint32_t *p_font_table, uint32_t *p_output_slot)
{
	uint8_t index = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	index = mem_read8(record + 1u) >> 4;
	draw_glyph_with_slot(index, &ignored, &vram_position, &ignored_2);
	draw_glyph_and_score(vram_position, record, p_font_table, p_output_slot);
}

/* Draws a glyph from the record's low nibble at the VRAM position, then draws the score glyphs using the
   font table and output slot. */
void draw_glyph_and_score(uint32_t vram_position, uint32_t record, uint32_t *p_font_table, uint32_t *p_output_slot)
{
	uint8_t index = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	index = mem_read8(record + 1u) & 0xFu;
	draw_glyph_with_slot(index, &ignored, &vram_position, &ignored_2);
	draw_score_with_glyph(vram_position, record, p_font_table, p_output_slot);
}

/* Draws a glyph from the record's high nibble, then draws three glyph digits from the record using the
   passed font table and output slot. */
void draw_score_with_glyph(uint32_t vram_position, uint32_t record, uint32_t *p_font_table, uint32_t *p_output_slot)
{
	uint8_t index = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	index = mem_read8(record + 2u) >> 4;
	draw_glyph_with_slot(index, &ignored, &vram_position, &ignored_2);
	draw_glyph_digits(vram_position, record, p_font_table, p_output_slot);
}

/* Draws three glyph digits from a packed data record at the tile RAM base, passing the slot and font
   table through to the last glyph. */
void draw_glyph_digits(uint32_t vram_base, uint32_t digit_data, uint32_t *p_output_slot, uint32_t *p_font_table)
{
	uint8_t index = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	index = mem_read8(digit_data + 2u) & 0xFu;
	draw_glyph_with_slot(index, &ignored, &vram_base, &ignored_2);
	index = mem_read8(digit_data + 3u) >> 4;
	draw_glyph_with_slot(index, &ignored, &vram_base, &ignored_2);
	index = mem_read8(digit_data + 3u) & 0xFu;
	draw_glyph_with_slot(index, p_output_slot, &vram_base, p_font_table);
}

/* Draws a single text glyph at the given VRAM base using the first entry of the font table. */
uint32_t draw_single_glyph(uint32_t vram_base)
{
	uint8_t d4 = 0, d5 = 0, d6 = 0;
	uint16_t d5_2 = 0;
	uint32_t data_table = 0;

	d6 = 0x2Eu;
	d4 = 0u;
	d5 = 0u;
	d5_2 = 0u;
	data_table = font_table_0090e4[d5_2 / 4u];
	r76 = (uint8_t)((uint32_t)d4 << 5);
	d6 = (uint8_t)d6;
	return draw_sprite_or_glyph((uint8_t)d5_2, d6, vram_base, data_table);
}

/* Draws a single glyph at the VRAM base using the font table, and returns the slot index through the
   slot pointer. */
void draw_glyph_with_slot(uint8_t index, uint32_t *p_slot, uint32_t *p_vram_base, uint32_t *p_font_table)
{
	uint8_t d4 = 0, d5 = 0;
	uint32_t d5_2 = 0;

	d4 = 0u;
	d5 = 0u;
	d5_2 = 0u;
	d5_2 = (uint16_t)(d5_2 << 2);
	*p_font_table = font_table_0090e4[d5_2 / 4u];
	r76 = (uint8_t)((uint32_t)d4 << 5);
	index = (uint8_t)index;
	r79 = d5_2;
	*p_vram_base = draw_sprite_or_glyph((uint8_t)d5_2, index, *p_vram_base, *p_font_table);
	*p_slot = d5_2;
}

/* Draws a single glyph with priority 0x10 at the VRAM base, using the first font table entry and the
   given count. */
void draw_priority_glyph(uint32_t *p_count, uint32_t *p_vram_base)
{
	uint8_t d5 = 0, d6 = 0;
	uint16_t d5_2 = 0;
	uint32_t data_table = 0;

	d5 = 0u;
	d6 = 0x10u;
	*p_count = 0u;
	d5_2 = 0u;
	data_table = font_table_0090e4[d5_2 / 4u];
	r76 = (uint8_t)(*p_count << 5);
	d6 = (uint8_t)d6;
	*p_vram_base = draw_sprite_or_glyph((uint8_t)d5_2, d6, *p_vram_base, data_table);
}

/* Clears cached score or display state for players selected by the flag bits. */
void reset_score_caches(uint8_t flags)
{
	if ((flags & 1u) != 0u)
		unk_104206 = 0u;
	if ((flags & 2u) != 0u)
		unk_104246 = 0u;
	if ((flags & 4u) != 0u)
		unk_104286 = 0u;
	if ((flags & 8u) != 0u)
		unk_1042C6 = 0u;
	if ((flags & 0x10u) != 0u)
		unk_104120 = 0u;
}

/* Writes four word-map rows into tile RAM for the scoreboard, then draws the active players' score
   entries using the font table. */
void draw_scoreboard_entries(uint8_t player_flags, uint32_t *p_output_slot, uint32_t *p_score_record)
{
	uint8_t d4 = 0;
	uint32_t buffer = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, source_ptr = 0;

	if ((player_flags & 1u) == 0u)
	{
		d4 = unk_104170;
		r76 = (r76 & ~0xFFu) | d4;
	}
	else
	{
		d4 = 0xFu;
		r76 = (r76 & ~0xFFu) | 0xFu;
	}
	source_ptr = word_map_008a28_ADDRESS;
	buffer = TILE_RAM + 0x11Cu;
	r52 = TILE_RAM + 0x11Cu;
	write_score_display_pairs(buffer, &source_ptr, &ignored);
	source_ptr = word_map_008a64_ADDRESS;
	buffer = TILE_RAM + 0x12Eu;
	r52 = TILE_RAM + 0x12Eu;
	write_score_display_pairs(buffer, &source_ptr, &ignored);
	source_ptr = word_map_008aa0_ADDRESS;
	buffer = TILE_RAM + 0x140u;
	r52 = TILE_RAM + 0x140u;
	write_score_display_pairs(buffer, &source_ptr, &ignored);
	*p_output_slot = word_map_008adc_ADDRESS;
	buffer = TILE_RAM + 0x152u;
	r52 = TILE_RAM + 0x152u;
	write_score_display_pairs(buffer, p_output_slot, p_score_record);
	if ((d4 & 1u) != 0u)
		draw_first_score_entry(&ignored_2, &ignored_3, p_output_slot, p_score_record);
	if ((r76 & 2u) != 0u)
		draw_second_score_entry(&ignored_2, &ignored_3, p_output_slot, p_score_record);
	if ((r76 & 4u) != 0u)
		draw_third_player_score(&ignored_2, &ignored_3, p_output_slot, p_score_record);
	if ((r76 & 8u) != 0u)
		draw_fourth_player_score(&ignored_2, &ignored_3, p_output_slot, p_score_record);
}

/* Reads source byte pairs and writes them into the display buffer, advancing to the next row when a
   marker byte is found. */
void write_score_display_pairs(uint32_t buffer, uint32_t *p_source_ptr, uint32_t *p_dest_ptr)
{
	uint32_t source_ptr = *p_source_ptr;
	uint8_t d6 = 0, d7 = 0;
	uint32_t dest_ptr = 0;
	uint32_t t1 = 0, t2 = 0;

	dest_ptr = (buffer & ~0xFFFFu) | (r52 & 0xFFFFu);
	for (;;)
	{
		d6 = mem_read8(source_ptr);
		source_ptr++;
		d7 = mem_read8(source_ptr);
		source_ptr++;
		if (d7 != 0xFEu)
		{
			if (d7 == 0xFFu)
				break;
			t1 = (buffer & ~0xFFFFu) | (r52 & 0xFFFFu);
			buffer = ((buffer & ~0xFFFFu) | (r52 & 0xFFFFu)) + 1u;
			mem_write8(t1, d6);
			t2 = buffer;
			buffer++;
			r52 = buffer;
			mem_write8(t2, d7);
			continue;
		}
		dest_ptr += 0x80u;
		buffer = dest_ptr;
		r52 = buffer;
	}
	r82 = d6;
	*p_source_ptr = source_ptr;
	*p_dest_ptr = dest_ptr;
}

/* Converts a 16-bit BCD value to a 4-digit hex number by repeated addition of the value to itself, then
   writes the BCD result and hex result through the output pointers. */
void convert_bcd_to_hex(uint16_t value, uint32_t *p_bcd_result, uint32_t *p_hex_result)
{
	uint32_t carry = 0, extend = 0;
	uint8_t d7 = 0;
	uint16_t count = 0, d6 = 0;
	uint32_t a3 = 0, a5 = 0, a6 = 0, bcd_result = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0;
	uint16_t t4 = 0, t5 = 0;

	a3 = memory_sp - 8u;
	mem_write16(a3 - 8u, 0u);
	mem_write16(a3 - 0xAu, 0u);
	d6 = 0u;
	r84 = 0u;
	do
	{
		carry = value & 1u;
		value = (uint16_t)value >> 1;
		if (carry)
		{
			a6 = a3 - 7u;
			a5 = 0x8BC1u + (int16_t)(((uint32_t)d6 << 1) + d6);
			count = 2u;
			extend = 0u;
			do
			{
				a5--;
				t1 = DATA8(a5);
				a6--;
				t2 = mem_read8(a6);
				t3 = m68k_abcd(t2, t1, extend);
				carry = m68k_abcd_cy(t2, t1, extend);
				extend = carry;
				mem_write8(a6, t3);
				t4 = count - 1u;
				count = t4;
			} while (t4 != 0xFFFFu);
		}
		d6++;
	} while (d6 <= 0xFu);
	a6 = a3 - 6u;
	bcd_result = a3 - 0xAu;
	count = 2u;
	do
	{
		d7 = mem_read8(bcd_result);
		mem_write8(a6, d7 >> 4);
		a6++;
		mem_write8(a6, d7 & 0xFu);
		t5 = count - 1u;
		count = t5;
		bcd_result++;
		a6++;
	} while (t5 != 0xFFFFu);
	d6 = mem_read16(a3 - 6u);
	memory_sp = a3 + 4u;
	*p_hex_result = mem_read32(memory_sp);
	mem_write32(memory_sp, mem_read32(a3 - 4u));
	memory_sp = memory_sp - 2u;
	mem_write16(memory_sp, d6);
	*p_bcd_result = bcd_result;
}

/* Converts a BCD score to hex, fills a six-digit buffer with the score digits using a fill character,
   and writes them to video RAM. */
void draw_six_digit_score(uint16_t score_value, uint32_t buffer, uint32_t *p_bcd_result, uint32_t *p_hex_result)
{
	uint8_t d6 = 0;
	uint16_t count = 0;

	memory_sp = memory_sp - 4u;
	convert_bcd_to_hex(score_value, p_bcd_result, p_hex_result);
	mem_write8(buffer + 1u, 0x10u);
	mem_write8(buffer + 3u, 0x10u);
	mem_write8(buffer + 5u, 0x10u);
	mem_write8(buffer + 7u, 0x10u);
	mem_write8(buffer + 9u, 0x10u);
	mem_write8(buffer + 0xBu, 0x10u);
	d6 = unk_104131;
	mem_write8(buffer, d6);
	mem_write8(buffer + 2u, d6);
	mem_write8(buffer + 4u, d6);
	mem_write8(buffer + 6u, d6);
	mem_write8(buffer + 8u, d6);
	mem_write8(buffer + 0xAu, d6);
	count = 5u;
	r52 = buffer;
	r79 = 5u;
	r82 = d6;
	memory_sp = memory_sp + 4u;
	write_digits_to_vram(count, d6, buffer);
}

/* Writes a sequence of BCD-encoded digit pairs from a stack buffer into video RAM at the given base
   address, substituting digit_value for zero entries. */
uint32_t write_digits_to_vram(uint16_t count, uint8_t digit_value, uint32_t vram_base)
{
	uint8_t d7 = 0;
	uint32_t a3 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0, t3 = 0;

	a3 = memory_sp - 4u;
	for (;;)
	{
		t1 = mem_read8(a3);
		d7 = t1;
		if (t1 != 0u)
		{
			do
			{
				mem_write8((vram_base & ~0xFFFFu) | (r52 & 0xFFFFu), digit_value);
				mem_write8(((vram_base & ~0xFFFFu) | (r52 & 0xFFFFu)) + 1u, mem_read8(a3));
				vram_base = ((vram_base & ~0xFFFFu) | (r52 & 0xFFFFu)) + 2u;
				r52 = vram_base;
				t2 = ((count & ~0xFFu) | (r79 & 0xFFu)) - 1u;
				count = t2;
				r79 = count;
				a3++;
			} while (t2 != 0xFFFFu);
			break;
		}
		a3++;
		t3 = ((count & ~0xFFu) | (r79 & 0xFFu)) - 1u;
		count = t3;
		r79 = count;
		if (t3 == 0xFFFFu)
		{
			mem_write8((vram_base & ~0xFFFFu) | (r52 & 0xFFFFu), digit_value);
			mem_write8(((vram_base & ~0xFFFFu) | (r52 & 0xFFFFu)) + 1u, d7);
			vram_base = ((vram_base & ~0xFFFFu) | (r52 & 0xFFFFu)) + 2u;
			r52 = vram_base;
			break;
		}
	}
	r51 = a3;
	memory_sp = a3 + 4u;
	return vram_base;
}

/* Unused: Converts a BCD score and fills a two-digit buffer with the score digits, then writes them to
   video RAM. */
void unreached_008c5e(uint16_t score_value, uint32_t buffer)
{
	uint8_t d6 = 0;
	uint16_t count = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	score_value &= 0xFFu;
	memory_sp = memory_sp - 4u;
	convert_bcd_to_hex(score_value, &ignored, &ignored_2);
	mem_write8(buffer + 1u, 0x10u);
	mem_write8(buffer + 3u, 0x10u);
	d6 = unk_104131;
	mem_write8(buffer, d6);
	mem_write8(buffer + 2u, d6);
	count = 1u;
	r52 = buffer;
	r79 = 1u;
	memory_sp = memory_sp + 8u;
	write_digits_to_vram(count, d6, buffer);
}

/* Converts a BCD count to hex, writes priority 0x10 and the digit value to alternating bytes in VRAM,
   and calls write_digits_to_vram to fill the row. */
void draw_digit_row_with_priority(uint8_t digit_value, uint16_t bcd_count, uint32_t vram_base, uint32_t *p_output_count, uint32_t *p_bcd_result, uint32_t *p_hex_result)
{
	uint8_t d6 = 0;

	bcd_count = (uint16_t)bcd_count;
	memory_sp = memory_sp - 4u;
	convert_bcd_to_hex(bcd_count, p_bcd_result, p_hex_result);
	io_write8(vram_base + 1u, 0x10u);
	io_write8(vram_base + 3u, 0x10u);
	io_write8(vram_base + 5u, 0x10u);
	d6 = (uint8_t)((uint32_t)digit_value << 5);
	io_write8(vram_base, d6);
	io_write8(vram_base + 2u, d6);
	io_write8(vram_base + 4u, d6);
	*p_output_count = 2u;
	r52 = vram_base;
	r79 = 2u;
	r82 = d6;
	memory_sp = memory_sp + 7u;
	write_digits_to_vram((uint16_t)*p_output_count, d6, vram_base);
}

/* Converts a BCD count to hex and writes digit rows to VRAM via write_digits_to_vram, updating the vram
   pointer in place. */
void write_digit_row_bcd_only(uint8_t digit_value, uint16_t bcd_count, uint32_t *p_output_count, uint32_t *p_vram_base, uint32_t *p_bcd_result)
{
	uint32_t vram_base = *p_vram_base;
	uint8_t digit_value_2 = 0;
	uint32_t ignored = 0;

	bcd_count = (uint16_t)bcd_count;
	memory_sp = memory_sp - 4u;
	convert_bcd_to_hex(bcd_count, p_bcd_result, &ignored);
	digit_value_2 = (uint8_t)((uint32_t)digit_value << 5);
	*p_output_count = 2u;
	r52 = vram_base;
	r79 = 2u;
	memory_sp = memory_sp + 7u;
	vram_base = write_digits_to_vram((uint16_t)*p_output_count, digit_value_2, vram_base);
	*p_vram_base = vram_base;
}

/* Converts a BCD count to hex, writes the digit value and priority 0x10 to the first two VRAM bytes,
   then calls write_digits_to_vram for one digit. */
uint32_t write_single_digit_with_priority(uint8_t digit_value, uint16_t bcd_count, uint32_t vram_base)
{
	uint8_t d6 = 0;
	uint16_t count = 0;
	uint32_t a5 = 0, ignored = 0;

	bcd_count = (uint16_t)bcd_count;
	memory_sp = memory_sp - 4u;
	convert_bcd_to_hex(bcd_count, &a5, &ignored);
	mem_write8(vram_base + 1u, 0x10u);
	mem_write8(vram_base + 3u, 0x10u);
	d6 = (uint8_t)((uint32_t)digit_value << 5);
	mem_write8(vram_base, d6);
	mem_write8(vram_base + 2u, d6);
	count = 1u;
	r52 = vram_base;
	r79 = 1u;
	memory_sp = memory_sp + 8u;
	write_digits_to_vram(count, d6, vram_base);
	return a5;
}

/* Reads digit glyphs from the data stream and draws them as sprites at the tile RAM position until it
   reaches the terminator. */
void draw_sprite_digits(uint32_t data_table, uint32_t *p_vram_position, uint32_t *p_data_stream)
{
	uint32_t data_stream = *p_data_stream;
	uint8_t d6 = 0, is_sprite = 0;
	uint32_t vram_position = 0;

	for (;;)
	{
		vram_position = mem_read32(data_stream);
		r52 = vram_position;
		data_stream += 4u;
		r76 = (uint8_t)((uint32_t)mem_read8(data_stream) << 5);
		data_stream++;
		for (;;)
		{
			d6 = mem_read8(data_stream);
			data_stream++;
			if (d6 == 0x3Fu)
			{
				r82 = d6;
				*p_vram_position = vram_position;
				*p_data_stream = data_stream;
				return;
			}
			if (d6 == 0x2Fu)
				break;
			d6 -= 0x30u;
			is_sprite = (uint8_t)(r79 & 0xFFu);
			vram_position = draw_sprite_or_glyph(is_sprite, d6, vram_position, data_table);
		}
	}
}

/* Dispatches to draw_sprite_quad_row or write_text_glyph depending on whether the is_sprite flag is set. */
uint32_t draw_sprite_or_glyph(uint8_t is_sprite, uint8_t index, uint32_t vram_base, uint32_t data_table)
{
	uint8_t flags = 0, priority = 0;

	if (is_sprite != 0u)
	{
		priority = (uint8_t)(r76 & 0xFFu);
		return draw_sprite_quad_row(priority, index, vram_base, data_table);
	}
	flags = (uint8_t)(r76 & 0xFFu);
	return write_text_glyph(flags, index, vram_base, data_table);
}

/* Writes a glyph's character and attribute bytes from the glyph table to the text output, offsetting by
   the glyph index. */
uint32_t write_text_glyph(uint8_t flags, uint16_t glyph_index, uint32_t destination, uint32_t glyph_table)
{
	uint32_t t1 = 0, t2 = 0;

	glyph_index = (uint16_t)glyph_index;
	if (glyph_index == 0xFEu)
	{
		r82 = glyph_index;
		return destination;
	}
	glyph_index = (uint16_t)((uint32_t)glyph_index << 2);
	mem_write8(((destination & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x80u, mem_read8(glyph_table + 2u + glyph_index) | flags);
	mem_write8(((destination & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x81u, mem_read8(glyph_table + 3u + glyph_index));
	t1 = (destination & ~0xFFFFu) | (r52 & 0xFFFFu);
	destination = ((destination & ~0xFFFFu) | (r52 & 0xFFFFu)) + 1u;
	mem_write8(t1, mem_read8(glyph_table + glyph_index) | flags);
	t2 = destination;
	destination++;
	r52 = destination;
	mem_write8(t2, mem_read8(glyph_table + 1u + glyph_index));
	r82 = glyph_index;
	return destination;
}

/* Writes sprite data for one or two quads from the tile table into tile RAM at the linked position,
   applying the priority, and advances the tile pointer. */
uint32_t draw_sprite_quad_row(uint8_t priority, uint16_t sprite_index, uint32_t tile_ram, uint32_t tile_data)
{
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	sprite_index = (uint16_t)sprite_index;
	if (sprite_index == 0xFEu)
	{
		r82 = sprite_index;
		return tile_ram;
	}
	if (sprite_index == 0xFCu)
	{
		mem_write8(LINKED(tile_ram, r52 & 0xFFFFu) + 0x80u, mem_read8(tile_data + 0x17Au) | priority);
		mem_write8(LINKED(tile_ram, r52 & 0xFFFFu) + 0x81u, mem_read8(tile_data + 0x17Bu));
		t1 = LINKED(tile_ram, r52 & 0xFFFFu);
		tile_ram = LINKED(tile_ram, r52 & 0xFFFFu) + 1u;
		mem_write8(t1, mem_read8(tile_data + 0x178u) | priority);
		t2 = tile_ram;
		tile_ram++;
		r52 = tile_ram;
		mem_write8(t2, mem_read8(tile_data + 0x179u));
		r82 = 0x178u;
		return tile_ram;
	}
	sprite_index = (uint16_t)((uint32_t)sprite_index << 3);
	mem_write8(LINKED(tile_ram, r52 & 0xFFFFu) + 0x80u, mem_read8(tile_data + 2u + sprite_index) | priority);
	mem_write8(LINKED(tile_ram, r52 & 0xFFFFu) + 0x81u, mem_read8(tile_data + 3u + sprite_index));
	t3 = LINKED(tile_ram, r52 & 0xFFFFu);
	tile_ram = LINKED(tile_ram, r52 & 0xFFFFu) + 1u;
	mem_write8(t3, mem_read8(tile_data + sprite_index) | priority);
	mem_write8(tile_ram, mem_read8(tile_data + 1u + sprite_index));
	tile_ram++;
	mem_write8(tile_ram + 0x80u, mem_read8(tile_data + 6u + sprite_index) | priority);
	mem_write8(tile_ram + 0x81u, mem_read8(tile_data + 7u + sprite_index));
	mem_write8(tile_ram, mem_read8(tile_data + 4u + sprite_index) | priority);
	tile_ram++;
	t4 = tile_ram;
	tile_ram++;
	r52 = tile_ram;
	mem_write8(t4, mem_read8(tile_data + 5u + sprite_index));
	r82 = sprite_index;
	return tile_ram;
}
