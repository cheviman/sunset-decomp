/**
 *    Name:        video/layers.c
 *    Description: the tile layers: their scroll, tile maps and the blocks written into the tile RAM
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Updates the scroll layer values from the active data set, either from the current set or by stepping
   through a timed sequence of sub-blocks. */
uint32_t update_scroll_layer_values(uint32_t palette_value)
{
	uint32_t a6 = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	if (unk_104161 != 0u)
	{
		palette_value = update_score_display(palette_value);
		unk_10406C = unk_104068;
		unk_10406D = unk_104069;
		unk_10406E = unk_10406A;
		unk_10406F = unk_10406B;
		unk_104068 = unk_104058;
		unk_104069 = unk_104059;
		unk_10406A = unk_10405A;
		unk_10406B = unk_10405B;
		return palette_value;
	}
	if (unk_10418C == 0u)
	{
		unk_10406C = unk_104068;
		unk_10406D = unk_104069;
		unk_10406E = unk_10406A;
		unk_10406F = unk_10406B;
		a6 = unk_10417C;
		t1 = unk_104178;
		unk_104178 = t1 - 1u;
		if (t1 == 1u)
		{
			palette_value = (palette_value & ~0xFFu) | mem_read8(a6);
			a6++;
			unk_104178 = mem_read8(a6);
			unk_1041E0 = palette_value;
			palette_value = palette_value & ~0xC0u;
			unk_104068 = palette_value;
			unk_10417C = a6 + 1u;
			palette_value = trigger_test_pattern_once(palette_value);
		}
		a6 = unk_104180;
		t2 = unk_104179;
		unk_104179 = t2 - 1u;
		if (t2 == 1u)
		{
			palette_value = (palette_value & ~0xFFu) | mem_read8(a6);
			a6++;
			unk_104179 = mem_read8(a6);
			unk_1041E0 = palette_value;
			palette_value = palette_value & ~0xC0u;
			unk_104069 = palette_value;
			unk_104180 = a6 + 1u;
			palette_value = setup_second_test_block(palette_value);
		}
		a6 = unk_104184;
		t3 = unk_10417A;
		unk_10417A = t3 - 1u;
		if (t3 == 1u)
		{
			palette_value = (palette_value & ~0xFFu) | mem_read8(a6);
			a6++;
			unk_10417A = mem_read8(a6);
			unk_1041E0 = palette_value;
			palette_value = palette_value & ~0xC0u;
			unk_10406A = palette_value;
			unk_104184 = a6 + 1u;
			palette_value = setup_third_test_block(palette_value);
		}
		a6 = unk_104188;
		t4 = unk_10417B;
		unk_10417B = t4 - 1u;
		if (t4 == 1u)
		{
			palette_value = (palette_value & ~0xFFu) | mem_read8(a6);
			a6++;
			unk_10417B = mem_read8(a6);
			unk_1041E0 = palette_value;
			palette_value = palette_value & ~0xC0u;
			unk_10406B = palette_value;
			unk_104188 = a6 + 1u;
			palette_value = setup_fourth_test_block(palette_value);
		}
		return palette_value;
	}
	unk_10406C = unk_104068;
	unk_10406D = unk_104069;
	unk_10406E = unk_10406A;
	unk_10406F = unk_10406B;
	unk_104068 = unk_104058;
	unk_104069 = unk_104059;
	unk_10406A = unk_10405A;
	unk_10406B = unk_10405B;
	return palette_value;
}

/* Tracks the palette entries and pushes a score digit into the wave buffer, then stores or increments
   the digit in a two-byte hash table and sets up the fourth test block when the digit changes. */
uint32_t update_score_display(uint32_t palette_value)
{
	uint8_t d1 = 0;
	uint32_t a6 = 0;
	uint8_t t1 = 0;

	palette_value = track_first_palette_entry(palette_value);
	palette_value = track_second_palette_entry(palette_value);
	palette_value = push_score_digit(palette_value);
	a6 = unk_107C00;
	palette_value = (palette_value & ~0xFFu) | unk_10405B;
	palette_value = palette_value & ~0xBFu;
	palette_value = palette_value | (unk_10405B & 0x3Fu);
	if ((uint8_t)palette_value == mem_read8(a6))
	{
		t1 = mem_read8(a6 + 1u) + 1u;
		d1 = t1;
		if (t1 == 0u)
		{
			a6 += 2u;
			mem_write8(a6, palette_value);
			mem_write8(a6 + 1u, 1u);
			unk_107C00 = a6;
			return palette_value;
		}
		mem_write8(a6 + 1u, d1);
		return palette_value;
	}
	a6 += 2u;
	mem_write8(a6, palette_value);
	unk_1041E0 = palette_value;
	mem_write8(a6 + 1u, 1u);
	unk_107C00 = a6;
	return setup_fourth_test_block(palette_value);
}

/* Tracks the first palette entry using a hash table, incrementing the count if the entry exists or
   adding it as new and triggering the first test pattern. */
uint32_t track_first_palette_entry(uint32_t palette_value)
{
	uint8_t d1 = 0;
	uint32_t a6 = 0;
	uint8_t t1 = 0;

	a6 = unk_107000;
	palette_value = (palette_value & ~0xFFu) | unk_104058;
	palette_value = palette_value & ~0xBFu;
	palette_value = palette_value | (unk_104058 & 0x3Fu);
	if ((uint8_t)palette_value == mem_read8(a6))
	{
		t1 = mem_read8(a6 + 1u) + 1u;
		d1 = t1;
		if (t1 == 0u)
		{
			a6 += 2u;
			mem_write8(a6, palette_value);
			mem_write8(a6 + 1u, 1u);
			unk_107000 = a6;
			return palette_value;
		}
		mem_write8(a6 + 1u, d1);
		return palette_value;
	}
	a6 += 2u;
	mem_write8(a6, palette_value);
	unk_1041E0 = palette_value;
	mem_write8(a6 + 1u, 1u);
	unk_107000 = a6;
	return trigger_test_pattern_once(palette_value);
}

/* Tracks the second palette entry using a hash table, incrementing the count if the entry exists or
   adding it as new and setting up the second test block. */
uint32_t track_second_palette_entry(uint32_t palette_value)
{
	uint8_t d1 = 0;
	uint32_t a6 = 0;
	uint8_t t1 = 0;

	a6 = unk_107400;
	palette_value = (palette_value & ~0xFFu) | unk_104059;
	palette_value = palette_value & ~0xBFu;
	palette_value = palette_value | (unk_104059 & 0x3Fu);
	if ((uint8_t)palette_value == mem_read8(a6))
	{
		t1 = mem_read8(a6 + 1u) + 1u;
		d1 = t1;
		if (t1 == 0u)
		{
			a6 += 2u;
			mem_write8(a6, palette_value);
			mem_write8(a6 + 1u, 1u);
			unk_107400 = a6;
			return palette_value;
		}
		mem_write8(a6 + 1u, d1);
		return palette_value;
	}
	a6 += 2u;
	mem_write8(a6, palette_value);
	unk_1041E0 = palette_value;
	mem_write8(a6 + 1u, 1u);
	unk_107400 = a6;
	return setup_second_test_block(palette_value);
}

/* Pushes a score digit into the wave buffer, updating the buffer pointer and triggering the next test
   block when the digit changes. */
uint32_t push_score_digit(uint32_t digit_value)
{
	uint8_t d1 = 0;
	uint32_t a6 = 0;
	uint8_t t1 = 0;

	a6 = unk_107800;
	digit_value = (digit_value & ~0xFFu) | unk_10405A;
	digit_value = digit_value & ~0xBFu;
	digit_value = digit_value | (unk_10405A & 0x3Fu);
	if ((uint8_t)digit_value == mem_read8(a6))
	{
		t1 = mem_read8(a6 + 1u) + 1u;
		d1 = t1;
		if (t1 == 0u)
		{
			a6 += 2u;
			mem_write8(a6, digit_value);
			mem_write8(a6 + 1u, 1u);
			unk_107800 = a6;
			return digit_value;
		}
		mem_write8(a6 + 1u, d1);
		return digit_value;
	}
	a6 += 2u;
	mem_write8(a6, digit_value);
	unk_1041E0 = digit_value;
	mem_write8(a6 + 1u, 1u);
	unk_107800 = a6;
	return setup_third_test_block(digit_value);
}

/* Triggers the test pattern fill once when the test flag is set, passing the count to the first data
   block filler. */
uint32_t trigger_test_pattern_once(uint32_t pattern_count)
{
	uint32_t ignored = 0;

	if ((unk_1041E0 & 0x40u) != 0u && (unk_104170 & 1u) == 0u)
	{
		unk_104170 |= 1u;
		unk_104172 |= 1u;
		fill_first_data_block(&pattern_count, &ignored);
		unk_104200 = 1u;
	}
	return pattern_count;
}

/* If the test flag is set and the second block is not yet done, marks it done, fills the second data
   block, and flags it active. */
uint32_t setup_second_test_block(uint32_t count)
{
	uint32_t ignored = 0;

	if ((unk_1041E0 & 0x40u) != 0u && (unk_104170 & 2u) == 0u)
	{
		unk_104170 |= 2u;
		unk_104172 |= 2u;
		fill_second_data_block(&count, &ignored);
		unk_104240 = 1u;
	}
	return count;
}

/* If the test flag is set and the third block is not yet done, marks it done, fills the third data
   block, and flags it active. */
uint32_t setup_third_test_block(uint32_t count)
{
	uint32_t ignored = 0;

	if ((unk_1041E0 & 0x40u) != 0u && (unk_104170 & 4u) == 0u)
	{
		unk_104170 |= 4u;
		unk_104172 |= 4u;
		fill_third_data_block(&count, &ignored);
		unk_104280 = 1u;
	}
	return count;
}

/* If the test flag is set and the fourth block is not yet done, marks it done, fills the fourth data
   block, and flags it active. */
uint32_t setup_fourth_test_block(uint32_t count)
{
	uint32_t ignored = 0;

	if ((unk_1041E0 & 0x40u) != 0u && (unk_104170 & 8u) == 0u)
	{
		unk_104170 |= 8u;
		unk_104172 |= 8u;
		fill_fourth_data_block(&count, &ignored);
		unk_1042C0 = 1u;
	}
	return count;
}

/* Reads a 16-bit scroll value from the computed video address and unpacks it into three five-bit fields. */
void unreached_00b680(void)
{
	uint32_t extend = 0;
	uint16_t d0 = 0;
	uint32_t address = 0;

	compute_scroll_address(&address, &extend);
	d0 = mem_read16(address);
	unk_105D10 = m68k_shift(M68K_ROL, d0, 6u, extend, 16) & 0x1Fu;
	unk_105D0E = (d0 >> 5) & 0x1Fu;
	unk_105D0C = d0 & 0x1Fu;
}

/* Repacks three five-bit fields into a 16-bit scroll value and writes it to the computed video address. */
void unreached_00b6b0(void)
{
	uint32_t extend = 0;
	uint32_t address = 0;

	compute_scroll_address(&address, &extend);
	mem_write16(address, m68k_shift(M68K_ROR, unk_105D10, 6u, extend, 16) + ((uint32_t)unk_105D0E << 5) + unk_105D0C);
}

/* Writes the scroll offset to the scroll layer, using the maximum value when a flag bit is set. */
void unreached_00b6d0(void)
{
	uint32_t extend = 0;
	uint16_t d6 = 0;
	uint32_t address = 0;

	compute_scroll_address(&address, &extend);
	d6 = 0u;
	if ((unk_104176 & 8u) != 0u)
		d6 = 0x7FFFu;
	mem_write16(address, d6);
}

/* Computes a video memory address from the current scroll offsets and writes the carry-out flag to the
   extend output. */
void compute_scroll_address(uint32_t *p_address, uint32_t *p_extend)
{
	uint32_t extend = *p_extend;
	uint32_t carry = 0;
	uint16_t d7 = 0;

	d7 = unk_105D0A;
	carry = d7 >> 15;
	extend = carry;
	*p_address = TABLE32(data_00b710, (uint32_t)(int16_t)((uint32_t)unk_105D06 << 2)) + (int16_t)((uint32_t)unk_105D08 << 5) + (int16_t)((uint32_t)d7 << 1);
	*p_extend = extend;
}

/* Writes score digits and hex data for a stage result screen into the display buffer, selecting text and
   data tables based on a stage index. */
void unreached_00b720(void)
{
	uint32_t extend = 0;
	uint8_t digit = 0;
	uint16_t score_value = 0;
	uint32_t a4 = 0, buffer_pointer = 0, data_pointer = 0, ignored = 0;

	data_pointer = text_00b842_ADDRESS;
	read_hex_word_from_data(&ignored, &data_pointer, &extend);
	if (unk_105D02 != 0u || (unk_104176 & 7u) != 0u)
	{
		data_pointer = TABLE32(text_table_00b876, (uint32_t)(int16_t)((uint32_t)unk_105D06 << 2));
		read_hex_word_from_data(&ignored, &data_pointer, &extend);
	}
	if (unk_105D02 != 1u || (unk_104176 & 7u) != 0u)
	{
		score_value = unk_105D08;
		buffer_pointer = data_00b8b2;
		extend = write_score_digits(score_value, buffer_pointer);
	}
	if (unk_105D02 != 2u || (unk_104176 & 7u) != 0u)
	{
		digit = (uint8_t)unk_105D0A;
		buffer_pointer = data_00b8b6;
		extend = write_bcd_digit_to_buffer(digit, buffer_pointer, extend);
	}
	if (unk_105D02 != 3u || (unk_104176 & 7u) != 0u)
	{
		score_value = unk_105D0C;
		buffer_pointer = data_00b8ba;
		extend = write_score_digits(score_value, buffer_pointer);
	}
	if (unk_105D02 != 4u || (unk_104176 & 7u) != 0u)
	{
		score_value = unk_105D0E;
		buffer_pointer = data_00b8be;
		extend = write_score_digits(score_value, buffer_pointer);
	}
	if (unk_105D02 != 5u || (unk_104176 & 7u) != 0u)
	{
		score_value = unk_105D10;
		buffer_pointer = data_00b8c2;
		extend = write_score_digits(score_value, buffer_pointer);
	}
	if (unk_105D06 == 1u)
	{
		a4 = data_00b8c6;
		r52 = a4;
		r82 = (uint8_t)((uint32_t)unk_105D08 << 5);
		data_pointer = 0xB8CAu;
		read_hex_nibbles_from_data(&a4, &data_pointer, &extend);
	}
}

/* Sets up tile RAM as the destination and copies a block of metatile data from a source table into it
   using the shared copy routine. */
uint32_t copy_text_tile_block(uint32_t source_data, uint32_t source_table, uint32_t source_pointer)
{
	uint8_t copy_flags = 0;
	uint16_t row_count = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	a4 = TILE_RAM + 0x118u;
	copy_flags = 0u;
	r74 = 0u;
	r70 = 9u;
	source_data = (((source_data & ~0xFFu) | (r64 & 0xFFu)) & ~0xFF00u) | (r65 & 0xFF00u);
	row_count = 9u;
	r52 = a4;
	r67 = 7u;
	copy_metatile_block(source_data, row_count, copy_flags, a4, source_table, &ignored, &ignored_2, &ignored_3, &source_pointer);
	return source_pointer;
}

/* Copies a nine-row section of upper small-map metatile data into tile RAM at the upper map area. */
void load_upper_small_map_section(uint32_t map_base_address, uint32_t *p_source_data_pointer, uint32_t *p_source_pointer)
{
	uint8_t copy_flags = 0;
	uint16_t row_count = 0;
	uint32_t a1 = 0, a4 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	a4 = TILE_RAM + 0x1118u;
	a1 = 0x10688Cu;
	copy_flags = unk_106008 & 2u;
	*p_source_data_pointer = unk_10603A;
	r70 = 9u;
	map_base_address = (((map_base_address & ~0xFFu) | (r64 & 0xFFu)) & ~0xFF00u) | (r65 & 0xFF00u);
	row_count = 9u;
	r49 = a1;
	r52 = a4;
	r67 = 7u;
	copy_metatile_block(map_base_address, row_count, copy_flags, a4, *p_source_data_pointer, &ignored, &ignored_2, &ignored_3, p_source_pointer);
}

/* Copies a nine-row section of lower small-map metatile data into tile RAM at the lower map area. */
void load_lower_small_map_section(uint32_t map_base_address, uint32_t *p_source_data_pointer, uint32_t *p_source_pointer)
{
	uint8_t copy_flags = 0;
	uint16_t row_count = 0;
	uint32_t a1 = 0, a4 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	a4 = TILE_RAM + 0x2118u;
	a1 = 0x10688Cu;
	copy_flags = unk_106008 & 0x20u;
	*p_source_data_pointer = unk_10603E;
	r70 = 9u;
	map_base_address = (((map_base_address & ~0xFFu) | (r64 & 0xFFu)) & ~0xFF00u) | (r65 & 0xFF00u);
	row_count = 9u;
	r49 = a1;
	r52 = a4;
	r67 = 7u;
	copy_metatile_block(map_base_address, row_count, copy_flags, a4, *p_source_data_pointer, &ignored, &ignored_2, &ignored_3, p_source_pointer);
}

/* Copies a fifteen-row section of upper large-map metatile data into tile RAM at the upper map area. */
void load_upper_large_map_section(uint32_t map_base_address, uint32_t *p_source_data_pointer, uint32_t *p_source_pointer)
{
	uint8_t copy_flags = 0;
	uint16_t row_count = 0;
	uint32_t a1 = 0, a4 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	a4 = TILE_RAM + 0x1000u;
	a1 = 0x106800u;
	copy_flags = unk_106008 & 2u;
	*p_source_data_pointer = unk_10603A;
	r70 = 0xFu;
	map_base_address = (((map_base_address & ~0xFFu) | (r64 & 0xFFu)) & ~0xFF00u) | (r65 & 0xFF00u);
	row_count = 0xFu;
	r49 = a1;
	r52 = a4;
	r67 = 7u;
	copy_metatile_block(map_base_address, row_count, copy_flags, a4, *p_source_data_pointer, &ignored, &ignored_2, &ignored_3, p_source_pointer);
}

/* Copies a fifteen-row section of lower large-map metatile data into tile RAM at the lower map area. */
void load_lower_large_map_section(uint32_t map_base_address, uint32_t *p_source_data_pointer, uint32_t *p_source_pointer)
{
	uint8_t copy_flags = 0;
	uint16_t row_count = 0;
	uint32_t a1 = 0, a4 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	a4 = TILE_RAM + 0x2000u;
	a1 = 0x106800u;
	copy_flags = unk_106008 & 0x20u;
	*p_source_data_pointer = unk_10603E;
	r70 = 0xFu;
	map_base_address = (((map_base_address & ~0xFFu) | (r64 & 0xFFu)) & ~0xFF00u) | (r65 & 0xFF00u);
	row_count = 0xFu;
	r49 = a1;
	r52 = a4;
	r67 = 7u;
	copy_metatile_block(map_base_address, row_count, copy_flags, a4, *p_source_data_pointer, &ignored, &ignored_2, &ignored_3, p_source_pointer);
}

/* Reads a map block record to set the tile RAM destination, source data, row count, and column count,
   then copies the metatile block. */
uint32_t load_map_block_from_record(uint32_t record_pointer)
{
	uint8_t copy_flags = 0, d2 = 0;
	uint16_t d1 = 0, row_count = 0;
	uint32_t a4 = 0, d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, source_data = 0;

	a4 = mem_read32(record_pointer);
	record_pointer += 4u;
	d0 = mem_read32(record_pointer);
	r64 = d0;
	r65 = d0;
	record_pointer += 4u;
	source_data = mem_read32(record_pointer);
	copy_flags = 0u;
	r74 = 0u;
	record_pointer += 4u;
	d2 = mem_read8(record_pointer);
	record_pointer++;
	d1 = mem_read8(record_pointer);
	d1 = (uint8_t)(d1 - 1u);
	r70 = (uint8_t)(d2 - 1u);
	d0 = (((d0 & ~0xFFu) | (r64 & 0xFFu)) & ~0xFF00u) | (r65 & 0xFF00u);
	row_count = (uint16_t)r70;
	r52 = a4;
	r67 = d1;
	record_pointer++;
	copy_metatile_block(d0, row_count, copy_flags, a4, source_data, &ignored, &ignored_2, &ignored_3, &record_pointer);
	return d0;
}

/* Loads a map block with copy flags set to two, preserving the table index, and copies the metatile
   block from the source table. */
void load_map_block_copy(uint32_t tile_offset, uint32_t *p_base_address, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_table_index, uint32_t *p_tile_index, uint32_t *p_source_data_pointer, uint32_t *p_source_pointer)
{
	*p_copy_flags = 2u;
	r74 = 2u;
	*p_table_index = *p_table_index & 1u;
	load_map_block_from_table((uint8_t)*p_copy_flags, p_base_address, p_column_count, p_row_count, p_table_index, p_tile_index, &tile_offset, p_source_data_pointer, p_source_pointer);
}

/* Loads a map block with copy flags set to a negative value, zeroing the table index, and writes back
   the tile offset from the loaded record. */
void load_map_block_with_source(uint32_t source_pointer, uint32_t *p_base_address, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_table_index, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_source_data_pointer)
{
	uint32_t tile_offset = *p_tile_offset;

	*p_copy_flags = 0xFFFFFF81u;
	r74 = 0xFFFFFF81u;
	*p_table_index = 0u;
	load_map_block_from_table((uint8_t)*p_copy_flags, p_base_address, p_column_count, p_row_count, p_table_index, p_tile_index, &tile_offset, p_source_data_pointer, &source_pointer);
	*p_tile_offset = (*p_tile_offset & 0xFFFF0000u) | (tile_offset & 0xFFFFu);
}

/* Loads a map block with copy flags set to one and a zero table index, using a null base address and
   reading the tile offset from the provided value. */
void load_map_block_no_base(uint32_t tile_offset, uint32_t source_pointer, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_table_index, uint32_t *p_tile_index, uint32_t *p_source_data_pointer)
{
	uint32_t ignored = 0;

	*p_copy_flags = 1u;
	r74 = 1u;
	*p_table_index = 0u;
	load_map_block_from_table((uint8_t)*p_copy_flags, &ignored, p_column_count, p_row_count, p_table_index, p_tile_index, &tile_offset, p_source_data_pointer, &source_pointer);
}

/* Looks up a map block in a table by index, calculates the tile map offset, reads the record fields, and
   copies the metatile block. */
void load_map_block_from_table(uint8_t copy_flags, uint32_t *p_base_address, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_table_index, uint32_t *p_tile_offset, uint32_t *p_tile_index, uint32_t *p_source_data_pointer, uint32_t *p_source_pointer)
{
	uint32_t table_index = *p_table_index;
	uint16_t tile_offset = (uint16_t)*p_tile_offset;
	uint8_t tile_index = (uint8_t)*p_tile_index;
	uint32_t source_pointer = *p_source_pointer;
	uint32_t a1 = 0, a4 = 0, a5 = 0, d0 = 0, d1 = 0, d2 = 0, d6 = 0, d7 = 0, ignored = 0, table = 0;

	table_index = table_index * 0x14u;
	a5 = data_00c3aa_ADDRESS + table_index;
	a1 = DATA32(a5);
	a5 += 4u;
	r50 = DATA32(a5);
	a5 += 4u;
	a4 = DATA32(a5);
	table = r50;
	a5 += 4u;
	calculate_tile_offset(tile_offset, tile_index, table, &ignored, &a1, &a4);
	d0 = DATA32(a5);
	r65 = d0;
	*p_source_data_pointer = mem_read32(DATA32(a5 + 4u));
	d2 = mem_read8(source_pointer);
	source_pointer++;
	d1 = mem_read8(source_pointer);
	d1 = (uint8_t)(d1 - 1u);
	r70 = (uint8_t)(d2 - 1u);
	d0 = (d0 & ~0xFF00u) | (r65 & 0xFF00u);
	*p_row_count = r70;
	r49 = a1;
	r52 = a4;
	r67 = d1;
	source_pointer++;
	copy_metatile_block(d0, (uint16_t)*p_row_count, copy_flags, a4, *p_source_data_pointer, &table_index, &d6, &d7, &source_pointer);
	*p_base_address = d0;
	*p_column_count = d1;
	*p_table_index = table_index;
	*p_tile_offset = d6;
	*p_tile_index = (*p_tile_index & 0xFFFF0000u) | (d7 & 0xFFFFu);
	*p_source_pointer = source_pointer;
}

/* Reads a metatile block header from the command stream and copies its rows into tile RAM through
   copy_metatile_block. */
void load_metatile_block(uint32_t *p_result, uint32_t *p_source_data, uint32_t *p_command_stream)
{
	uint32_t command_stream = *p_command_stream;
	uint8_t d2 = 0;
	uint16_t d1 = 0, d3 = 0, row_count = 0;
	uint32_t a1 = 0, a4 = 0, d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	a4 = mem_read32(command_stream);
	command_stream += 4u;
	d0 = mem_read32(command_stream);
	r64 = d0;
	r65 = d0;
	command_stream += 4u;
	a1 = mem_read32(command_stream);
	command_stream += 4u;
	*p_source_data = mem_read32(command_stream);
	command_stream += 4u;
	d3 = mem_read16(command_stream);
	r74 = d3;
	command_stream += 2u;
	d2 = mem_read8(command_stream);
	command_stream++;
	d1 = mem_read8(command_stream);
	d1 = (uint8_t)(d1 - 1u);
	r70 = (uint8_t)(d2 - 1u);
	d0 = (((d0 & ~0xFFu) | (r64 & 0xFFu)) & ~0xFF00u) | (r65 & 0xFF00u);
	row_count = (uint16_t)r70;
	r49 = a1;
	r52 = a4;
	r67 = d1;
	command_stream++;
	*p_command_stream = command_stream;
	copy_metatile_block(d0, row_count, (uint8_t)d3, a4, *p_source_data, &ignored, &ignored_2, &ignored_3, p_command_stream);
	*p_result = d0;
}

/* Copies rows of metatile data from a source table into tile RAM and a work buffer, advancing the source
   pointer and returning the new offsets. */
void copy_metatile_block(uint32_t source_limit, uint16_t row_count, uint8_t copy_flags, uint32_t tile_ram_base, uint32_t source_data, uint32_t *p_count, uint32_t *p_tile_ram_offset, uint32_t *p_source_offset, uint32_t *p_source_pointer)
{
	uint8_t d7 = 0;
	uint16_t count = 0, count_2 = 0, source_offset = 0;
	uint32_t a1 = 0, a2 = 0, d6 = 0, tile_ram_offset = 0, value = 0;
	uint32_t stack = 0, saved_r49 = 0, stack_C = 0;
	uint16_t t11 = 0, t12 = 0, t13 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0;

	do
	{
		count = (uint16_t)row_count;
		saved_r49 = r49;
		stack = (tile_ram_base & ~0xFFFFu) | (r52 & 0xFFFFu);
		do
		{
			read_metatile_data(copy_flags, &value, p_source_pointer);
			stack_C = source_data;
			source_data += (int16_t)(value << 5);
			count_2 = 3u;
			do
			{
				if ((copy_flags & 0x80u) == 0u)
				{
					t1 = (tile_ram_base & ~0xFFFFu) | (r52 & 0xFFFFu);
					tile_ram_base = ((tile_ram_base & ~0xFFFFu) | (r52 & 0xFFFFu)) + 1u;
					mem_write8(t1, mem_read8(source_data));
					source_data++;
					t2 = tile_ram_base;
					tile_ram_base++;
					mem_write8(t2, mem_read8(source_data));
					source_data++;
					t3 = tile_ram_base;
					tile_ram_base++;
					mem_write8(t3, mem_read8(source_data));
					source_data++;
					t4 = tile_ram_base;
					tile_ram_base++;
					mem_write8(t4, mem_read8(source_data));
					source_data++;
					t5 = tile_ram_base;
					tile_ram_base++;
					mem_write8(t5, mem_read8(source_data));
					source_data++;
					t6 = tile_ram_base;
					tile_ram_base++;
					mem_write8(t6, mem_read8(source_data));
					source_data++;
					t7 = tile_ram_base;
					tile_ram_base++;
					mem_write8(t7, mem_read8(source_data));
					source_data++;
					t8 = tile_ram_base;
					mem_write8(t8, mem_read8(source_data));
					tile_ram_base += 0x79u;
					r52 = tile_ram_base;
					source_data++;
				}
				if ((copy_flags & 1u) != 0u)
				{
					a2 = r50 + 1u;
					a1 = r49 + 1u;
					mem_write8(r49, mem_read8(r50));
					t9 = a1;
					a1++;
					mem_write8(t9, mem_read8(a2));
					a2++;
					t10 = a1;
					a1++;
					mem_write8(t10, mem_read8(a2));
					a2++;
					r50 = a2 + 1u;
					mem_write8(a1, mem_read8(a2));
					r49 = a1 + 0x3Du;
				}
				t11 = count_2 - 1u;
				count_2 = t11;
			} while (t11 != 0xFFFFu);
			source_data = stack_C;
			d6 = ((tile_ram_base & ~0xFFFFu) | (r52 & 0xFFFFu)) - 0x200u;
			d7 = (uint8_t)(uint16_t)d6;
			d6 &= ~0x7Fu;
			d6 = (d6 & ~0xFFFFu) | (uint16_t)(d6 + ((d7 + 8u) & 0x7Fu));
			tile_ram_base = d6;
			r52 = tile_ram_base;
			tile_ram_offset = r49 - 0x100u;
			source_offset = (uint16_t)tile_ram_offset;
			tile_ram_offset &= ~0x3Fu;
			source_offset = (source_offset + 4u) & 0x3Fu;
			tile_ram_offset = (tile_ram_offset & ~0xFFFFu) | (uint16_t)(tile_ram_offset + source_offset);
			r49 = tile_ram_offset;
			t12 = count - 1u;
			count = t12;
		} while (t12 != 0xFFFFu);
		a1 = saved_r49;
		tile_ram_base = stack + 0x200u;
		r52 = tile_ram_base;
		if (source_limit <= tile_ram_base)
		{
			tile_ram_base -= 0x1000u;
			r52 = tile_ram_base;
		}
		a1 += 0x100u;
		r49 = a1;
		if (a1 >= unk_107000_ADDRESS)
			r49 = a1 - 0x800u;
		t13 = r67 - 1u;
		r67 = t13;
	} while (t13 != 0xFFFFu);
	r79 = count;
	r82 = tile_ram_offset;
	r84 = tile_ram_offset;
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_tile_ram_offset = tile_ram_offset;
	*p_source_offset = (*p_source_offset & 0xFFFF0000u) | source_offset;
}

/* Reads a byte or word from the source table based on the read type, updating the source pointer and
   returning the value. */
void read_metatile_data(uint8_t read_type, uint32_t *p_value, uint32_t *p_source)
{
	uint32_t d6 = 0;

	d6 = (uint8_t)read_type;
	d6 = d6 & 3u;
	if (d6 == 0u)
	{
		*p_value = mem_read8(*p_source);
		(*p_source)++;
		return;
	}
	if (d6 == 1u)
	{
		*p_value = mem_read16(*p_source);
		r50 = metatile_attributes_05e1da_ADDRESS + (uint16_t)(((*p_value >> 8) & 0xFEu) << 3);
		*p_value = *p_value & 0x1FFu;
		*p_source += 2u;
		return;
	}
	*p_value = mem_read16(*p_source);
	*p_source += 2u;
}

/* Computes the tile map offset and address from the base offset and index, storing the result in the
   destination and buffer pointers. */
void calculate_tile_offset(uint16_t base_offset, uint16_t index, uint32_t table, uint32_t *p_value, uint32_t *p_destination, uint32_t *p_buffer)
{
	uint16_t value = 0;

	value = (uint16_t)(mem_read16(table) - 0xF8u);
	index = (uint16_t)((((((uint8_t)~index - value) & 0xFFu) << 3) & 0xFF00u) + 0x80u + ((((base_offset + (mem_read16(*p_destination) - 0x160u)) & 0x1FFu) >> 3) & ~3u));
	*p_destination = 0x106800u + index;
	*p_buffer += (uint16_t)((uint32_t)index << 1);
	*p_value = (*p_value & 0xFFFF0000u) | value;
}

/* Reads a display command header from the stream and dispatches to the matching sub-handler for rows,
   scripts, or display lists. */
uint32_t dispatch_display_command(uint32_t command_stream)
{
	uint8_t count = 0;
	uint16_t d2 = 0;
	uint32_t a1 = 0, a4 = 0;

	a4 = mem_read32(command_stream);
	r52 = a4;
	count = 0xFFu;
	r74 = 0xFFFFFFFFu;
	command_stream += 4u;
	d2 = mem_read8(command_stream);
	command_stream++;
	r64 = (uint16_t)(0u - (((uint32_t)d2 << 1) - 0x80u));
	r65 = r64;
	r67 = (uint8_t)(mem_read8(command_stream) - 1u);
	r70 = (uint8_t)(d2 - 1u);
	command_stream++;
	a1 = TABLE32(code_table_00c532, (uint32_t)(int16_t)((uint32_t)(int8_t)mem_read8(command_stream) << 2));
	command_stream++;
	switch (a1)
	{
	case fill_display_rows_ADDRESS:
		r49 = a1;
		return fill_display_rows(count, a4, command_stream);
	case skip_display_command_ADDRESS:
		r49 = a1;
		skip_display_command();
		return command_stream;
	case execute_script_commands_ADDRESS:
		r49 = a1;
		return execute_script_commands(count, a4, command_stream);
	case decode_display_list_ADDRESS:
		r49 = a1;
		return decode_display_list(count, a4, command_stream);
	case decode_display_list_loop_ADDRESS:
		return decode_display_list_loop(count, a4, command_stream);
	case execute_display_list_ADDRESS:
		r49 = a1;
		return execute_display_list(count, a4, command_stream);
	}
	unreachable();
}

/* Fills display rows from a command stream, writing colour bytes to video RAM row by row and dispatching
   sub-commands for jumps, calls, and returns. */
uint32_t fill_display_rows(uint16_t count, uint32_t destination, uint32_t command_stream)
{
	uint8_t d4 = 0, d5 = 0, d6 = 0;
	uint32_t a1 = 0;
	uint8_t t3 = 0;
	uint16_t t4 = 0, t5 = 0, t6 = 0, t7 = 0;
	uint32_t t1 = 0, t2 = 0;

	for (;;)
	{
		d6 = mem_read8(command_stream);
		command_stream++;
		d4 = mem_read8(command_stream);
		command_stream++;
		d5 = mem_read8(command_stream);
		command_stream++;
		if ((int16_t)((count & ~0xFF00u) | (r74 & 0xFF00u)) < 0)
		{
			count = (uint16_t)r70;
			r74 = count;
		}
		for (;;)
		{
			t1 = (destination & ~0xFFFFu) | (r52 & 0xFFFFu);
			destination = ((destination & ~0xFFFFu) | (r52 & 0xFFFFu)) + 1u;
			mem_write8(t1, d4);
			t2 = destination;
			destination++;
			r52 = destination;
			mem_write8(t2, d5);
			t3 = d6;
			d6 = (uint8_t)(t3 - 1u);
			if (t3 == 1u)
				break;
			t4 = ((count & ~0xFF00u) | (r74 & 0xFF00u)) - 1u;
			count = t4;
			r74 = count;
			if (t4 != 0xFFFFu)
				continue;
			destination += (int16_t)((r64 & 0xFFu) | (r65 & 0xFF00u));
			r52 = destination;
			t5 = r67 - 1u;
			r67 = t5;
			if (t5 == 0xFFFFu)
			{
				r76 = d4;
				r79 = d5;
				r82 = d6;
				skip_display_command();
				return command_stream;
			}
			count = (uint16_t)r70;
			r74 = count;
		}
		t6 = (count & ~0xFF00u) | (r74 & 0xFF00u);
		count = (uint16_t)(t6 - 1u);
		r74 = count;
		if (t6 == 0u)
		{
			destination += (int16_t)((r64 & 0xFFu) | (r65 & 0xFF00u));
			r52 = destination;
			t7 = r67 - 1u;
			r67 = t7;
			if (t7 == 0xFFFFu)
			{
				r76 = d4;
				r79 = d5;
				r82 = d6;
				return command_stream;
			}
		}
		a1 = TABLE32(code_table_00c532, (uint32_t)(int16_t)((uint32_t)(int8_t)mem_read8(command_stream) << 2));
		r49 = a1;
		command_stream++;
		switch (a1)
		{
		case fill_display_rows_ADDRESS:
			continue;
		case skip_display_command_ADDRESS:
			break;
		case execute_script_commands_ADDRESS:
			r76 = (r76 & ~0xFFu) | d4;
			r79 = d5;
			return execute_script_commands(count, destination, command_stream);
		case decode_display_list_ADDRESS:
			r76 = (r76 & ~0xFFu) | d4;
			r79 = d5;
			return decode_display_list(count, destination, command_stream);
		case decode_display_list_loop_ADDRESS:
			r79 = d5;
			r82 = d6;
			return decode_display_list_loop((uint8_t)count, destination, command_stream);
		case execute_display_list_ADDRESS:
			r76 = (r76 & ~0xFFu) | d4;
			return execute_display_list(count, destination, command_stream);
		}
		break;
	}
	r76 = d4;
	r79 = d5;
	r82 = d6;
	skip_display_command();
	return command_stream;
}

/* This routine does nothing and returns immediately without changing any data. */
void skip_display_command(void)
{
}

/* Executes a sequence of script commands that write bytes to a destination buffer, handling row and
   column counters and dispatching to sub-handlers. */
uint32_t execute_script_commands(uint16_t count, uint32_t destination, uint32_t script)
{
	uint8_t d6 = 0;
	uint32_t a1 = 0;
	uint8_t t3 = 0;
	uint16_t t4 = 0, t5 = 0, t6 = 0, t7 = 0;
	uint32_t t1 = 0, t2 = 0;

	for (;;)
	{
		d6 = mem_read8(script);
		script++;
		if ((int16_t)((count & ~0xFF00u) | (r74 & 0xFF00u)) < 0)
		{
			count = (uint16_t)r70;
			r74 = count;
		}
		for (;;)
		{
			t1 = (destination & ~0xFFFFu) | (r52 & 0xFFFFu);
			destination = ((destination & ~0xFFFFu) | (r52 & 0xFFFFu)) + 1u;
			mem_write8(t1, r76);
			t2 = destination;
			destination++;
			r52 = destination;
			mem_write8(t2, mem_read8(script));
			t3 = d6;
			d6 = (uint8_t)(t3 - 1u);
			script++;
			if (t3 == 1u)
				break;
			t4 = ((count & ~0xFF00u) | (r74 & 0xFF00u)) - 1u;
			count = t4;
			r74 = count;
			if (t4 != 0xFFFFu)
				continue;
			destination += (int16_t)((r64 & 0xFFu) | (r65 & 0xFF00u));
			r52 = destination;
			t5 = r67 - 1u;
			r67 = t5;
			if (t5 == 0xFFFFu)
			{
				r82 = d6;
				return script;
			}
			count = (uint16_t)r70;
			r74 = count;
		}
		t6 = (count & ~0xFF00u) | (r74 & 0xFF00u);
		count = (uint16_t)(t6 - 1u);
		r74 = count;
		if (t6 == 0u)
		{
			destination += (int16_t)((r64 & 0xFFu) | (r65 & 0xFF00u));
			r52 = destination;
			t7 = r67 - 1u;
			r67 = t7;
			if (t7 == 0xFFFFu)
			{
				r82 = d6;
				return script;
			}
		}
		a1 = TABLE32(code_table_00c532, (uint32_t)(int16_t)((uint32_t)(int8_t)mem_read8(script) << 2));
		r49 = a1;
		script++;
		switch (a1)
		{
		case fill_display_rows_ADDRESS:
			return fill_display_rows(count, destination, script);
		case skip_display_command_ADDRESS:
			r82 = d6;
			skip_display_command();
			return script;
		case execute_script_commands_ADDRESS:
			continue;
		case decode_display_list_ADDRESS:
			return decode_display_list(count, destination, script);
		case decode_display_list_loop_ADDRESS:
			r82 = d6;
			return decode_display_list_loop((uint8_t)count, destination, script);
		case execute_display_list_ADDRESS:
			return execute_display_list(count, destination, script);
		}
	}
	unreachable();
}

/* Decodes a display list from the source buffer, writing bytes to video RAM and dispatching opcodes
   through the code table. */
uint32_t decode_display_list(uint16_t count, uint32_t destination, uint32_t source)
{
	uint8_t d6 = 0;
	uint32_t a1 = 0;
	uint8_t t3 = 0;
	uint16_t t4 = 0, t5 = 0, t6 = 0, t7 = 0;
	uint32_t t1 = 0, t2 = 0;

	for (;;)
	{
		d6 = mem_read8(source);
		source++;
		if ((int16_t)((count & ~0xFF00u) | (r74 & 0xFF00u)) < 0)
		{
			count = (uint16_t)r70;
			r74 = count;
		}
		for (;;)
		{
			t1 = (destination & ~0xFFFFu) | (r52 & 0xFFFFu);
			destination = ((destination & ~0xFFFFu) | (r52 & 0xFFFFu)) + 1u;
			mem_write8(t1, mem_read8(source));
			t2 = destination;
			destination++;
			r52 = destination;
			source++;
			mem_write8(t2, mem_read8(source));
			t3 = d6;
			d6 = (uint8_t)(t3 - 1u);
			source++;
			if (t3 == 1u)
				break;
			t4 = ((count & ~0xFF00u) | (r74 & 0xFF00u)) - 1u;
			count = t4;
			r74 = count;
			if (t4 != 0xFFFFu)
				continue;
			destination += (int16_t)((r64 & 0xFFu) | (r65 & 0xFF00u));
			r52 = destination;
			t5 = r67 - 1u;
			r67 = t5;
			if (t5 == 0xFFFFu)
			{
				r82 = d6;
				return source;
			}
			count = (uint16_t)r70;
			r74 = count;
		}
		t6 = (count & ~0xFF00u) | (r74 & 0xFF00u);
		count = (uint16_t)(t6 - 1u);
		r74 = count;
		if (t6 == 0u)
		{
			destination += (int16_t)((r64 & 0xFFu) | (r65 & 0xFF00u));
			r52 = destination;
			t7 = r67 - 1u;
			r67 = t7;
			if (t7 == 0xFFFFu)
			{
				r82 = d6;
				return source;
			}
		}
		a1 = TABLE32(code_table_00c532, (uint32_t)(int16_t)((uint32_t)(int8_t)mem_read8(source) << 2));
		r49 = a1;
		source++;
		switch (a1)
		{
		case fill_display_rows_ADDRESS:
			return fill_display_rows(count, destination, source);
		case skip_display_command_ADDRESS:
			r82 = d6;
			skip_display_command();
			return source;
		case execute_script_commands_ADDRESS:
			return execute_script_commands(count, destination, source);
		case decode_display_list_ADDRESS:
			continue;
		case decode_display_list_loop_ADDRESS:
			r82 = d6;
			return decode_display_list_loop((uint8_t)count, destination, source);
		case execute_display_list_ADDRESS:
			return execute_display_list(count, destination, source);
		}
	}
	unreachable();
}

/* Reads an opcode byte then dispatches it through the code table, looping on the loop opcode and falling
   through to the final case otherwise. */
uint32_t decode_display_list_loop(uint8_t count, uint32_t destination, uint32_t source)
{
	uint32_t a1 = 0;

	for (;;)
	{
		r76 = (r76 & ~0xFFu) | mem_read8(source);
		source++;
		a1 = TABLE32(code_table_00c532, (uint32_t)(int16_t)((uint32_t)(int8_t)mem_read8(source) << 2));
		source++;
		switch (a1)
		{
		case fill_display_rows_ADDRESS:
			r49 = a1;
			return fill_display_rows(count, destination, source);
		case skip_display_command_ADDRESS:
			r49 = a1;
			skip_display_command();
			return source;
		case execute_script_commands_ADDRESS:
			r49 = a1;
			return execute_script_commands(count, destination, source);
		case decode_display_list_ADDRESS:
			r49 = a1;
			return decode_display_list(count, destination, source);
		case decode_display_list_loop_ADDRESS:
			continue;
		case execute_display_list_ADDRESS:
			break;
		}
		break;
	}
	r49 = a1;
	return execute_display_list(count, destination, source);
}

/* Executes a display command list, writing bytes to video memory and branching to sub-commands until the
   list ends. */
uint32_t execute_display_list(uint16_t count, uint32_t destination, uint32_t command_stream)
{
	uint8_t d5 = 0, d6 = 0;
	uint32_t a1 = 0;
	uint8_t t3 = 0;
	uint16_t t4 = 0, t5 = 0, t6 = 0, t7 = 0;
	uint32_t t1 = 0, t2 = 0;

	for (;;)
	{
		d5 = mem_read8(command_stream);
		command_stream++;
		d6 = mem_read8(command_stream);
		command_stream++;
		if ((int16_t)((count & ~0xFF00u) | (r74 & 0xFF00u)) < 0)
		{
			count = (uint16_t)r70;
			r74 = count;
		}
		for (;;)
		{
			t1 = (destination & ~0xFFFFu) | (r52 & 0xFFFFu);
			destination = ((destination & ~0xFFFFu) | (r52 & 0xFFFFu)) + 1u;
			mem_write8(t1, r76);
			t2 = destination;
			destination++;
			r52 = destination;
			mem_write8(t2, d5);
			d5++;
			t3 = d6;
			d6 = (uint8_t)(t3 - 1u);
			if (t3 == 1u)
				break;
			t4 = ((count & ~0xFF00u) | (r74 & 0xFF00u)) - 1u;
			count = t4;
			r74 = count;
			if (t4 != 0xFFFFu)
				continue;
			destination += (int16_t)((r64 & 0xFFu) | (r65 & 0xFF00u));
			r52 = destination;
			t5 = r67 - 1u;
			r67 = t5;
			if (t5 == 0xFFFFu)
			{
				r79 = d5;
				r82 = d6;
				return command_stream;
			}
			count = (uint16_t)r70;
			r74 = count;
		}
		t6 = (count & ~0xFF00u) | (r74 & 0xFF00u);
		count = (uint16_t)(t6 - 1u);
		r74 = count;
		if (t6 == 0u)
		{
			destination += (int16_t)((r64 & 0xFFu) | (r65 & 0xFF00u));
			r52 = destination;
			t7 = r67 - 1u;
			r67 = t7;
			if (t7 == 0xFFFFu)
			{
				r79 = d5;
				r82 = d6;
				return command_stream;
			}
		}
		a1 = TABLE32(code_table_00c532, (uint32_t)(int16_t)((uint32_t)(int8_t)mem_read8(command_stream) << 2));
		r49 = a1;
		command_stream++;
		switch (a1)
		{
		case fill_display_rows_ADDRESS:
			return fill_display_rows(count, destination, command_stream);
		case skip_display_command_ADDRESS:
			r79 = d5;
			r82 = d6;
			skip_display_command();
			return command_stream;
		case execute_script_commands_ADDRESS:
			r79 = d5;
			return execute_script_commands(count, destination, command_stream);
		case decode_display_list_ADDRESS:
			r79 = d5;
			return decode_display_list(count, destination, command_stream);
		case decode_display_list_loop_ADDRESS:
			r79 = d5;
			r82 = d6;
			return decode_display_list_loop((uint8_t)count, destination, command_stream);
		case execute_display_list_ADDRESS:
			continue;
		}
	}
	unreachable();
}

/* Sets or clears bit 0 of the scroll layer control byte and writes the result to the tile layer
   register. */
void set_scroll_layer_enable(uint8_t enable_flag)
{
	unk_1040A7 &= ~1u;
	unk_1040A7 |= enable_flag & 1u;
	io_write8(TILES_603D00, unk_1040A7);
}

/* Toggles the timer A active flag between zero and one. */
void toggle_timer_a_flag(uint32_t unused)
{
	unk_106414 ^= 1u;
}

/* Toggles display flag A by inverting all eight bits. */
void toggle_display_flag_a(uint32_t unused)
{
	unk_106411 ^= 0xFFu;
}

/* Toggles display flag B by inverting all eight bits. */
void toggle_display_flag_b(uint32_t unused)
{
	unk_106421 ^= 0xFFu;
}

/* Toggles display flag C by inverting all eight bits. */
void toggle_display_flag_c(uint32_t unused)
{
	unk_106420 ^= 0xFFu;
}

/* Increments a frame or animation counter by three per call. */
void advance_frame_counter_fast(void)
{
	unk_104007 += 3u;
}

/* Increments a frame or animation counter by one per call. */
void advance_frame_counter_slow(void)
{
	unk_104007++;
}

/* Reads scroll layer parameters from a table into global state and re-applies the scroll layer enable
   flag. */
void load_scroll_parameters(uint32_t parameter_table, uint32_t unused_value)
{
	uint8_t enable_flag = 0;

	AT32(unk_106410, -3) = mem_read32(parameter_table + 0x10u);
	AT32(unk_106414, -3) = mem_read32(parameter_table + 0x14u);
	AT32(unk_106416, -2) = mem_read32(parameter_table + 0x18u);
	AT32(unk_10641A, -2) = mem_read32(parameter_table + 0x1Cu);
	AT32(unk_106420, -3) = mem_read32(parameter_table + 0x20u);
	unk_106424 = mem_read32(parameter_table + 0x24u);
	unk_106428 = mem_read32(parameter_table + 0x28u);
	unk_10642C = mem_read32(parameter_table + 0x2Cu);
	enable_flag = unk_10641E;
	set_scroll_layer_enable(enable_flag);
}

/* Ticks the scroll state machine, applies camera and scroll offsets with optional auto-scroll and
   boundary clamping, then renders the normal scroll layer. */
void render_normal_scroll_layer(uint32_t *p_scroll_offset, uint32_t *p_camera_position, uint32_t *p_tile_index, uint32_t *p_x_position, uint32_t *p_row_count, uint32_t *p_scroll_word, uint32_t *p_sprite_flags, uint32_t *p_tile_value, uint32_t *p_scroll_state)
{
	uint32_t sprite_flags = *p_sprite_flags;
	uint16_t d0 = 0;
	uint32_t d0_2 = 0, d1 = 0;
	uint32_t t1 = 0, t2 = 0;

	unk_106022 = unk_106012;
	unk_106026 = unk_106186;
	if (unk_1060AD != 0u)
		tick_scroll_state_machine(p_scroll_offset, p_camera_position, p_scroll_state);
	else
	{
		sprite_flags = (uint32_t)(int16_t)unk_106192 << 8;
		r84 = sprite_flags;
		unk_106012 += (uint32_t)(int16_t)unk_10618E << 8;
		unk_106186 += sprite_flags;
		if ((unk_106118 & 4u) != 0u)
		{
			d1 = unk_1040F8;
			d0 = unk_10612A;
			d1 = d0 == 0u ? d1 : m68k_divu(d1, d0);
			if (d0 == 0u)
				halt_forever();
			unk_106122 += d1;
			d1 = unk_1040F8;
			d0 = unk_10612C;
			d1 = d0 == 0u ? d1 : m68k_divu(d1, d0);
			if (d0 == 0u)
				halt_forever();
			unk_106164 += d1;
		}
		if ((unk_106118 & 1u) != 0u)
		{
			t1 = (int16_t)unk_106114;
			d0_2 = t1;
			if ((int32_t)t1 < 0)
			{
				d0_2 = d0_2 << 8;
				unk_1040F8 += d0_2;
				unk_1060A2 += d0_2;
				t2 = unk_1040F8;
				d0_2 = t2;
				if ((int32_t)t2 < 0 || (uint16_t)(d0_2 >> 8) <= unk_10611A)
				{
					d0_2 = (uint32_t)(int16_t)unk_10611A << 8;
					unk_1040F8 = d0_2;
					unk_1060A2 = d0_2;
					unk_106114 = 0u;
					unk_106118 &= ~1u;
				}
			}
			else
			{
				d0_2 = d0_2 << 8;
				unk_1040F8 += d0_2;
				unk_1060A2 += d0_2;
				if (unk_10611A <= (uint16_t)(unk_1040F8 >> 8))
				{
					d0_2 = (uint32_t)(int16_t)unk_10611A << 8;
					unk_1040F8 = d0_2;
					unk_1060A2 = d0_2;
					unk_106114 = 0u;
					unk_106118 &= ~1u;
				}
			}
		}
		unk_106016 = unk_106186;
		render_normal_layer(p_tile_index, p_x_position, p_row_count, p_scroll_word, &sprite_flags, p_tile_value, p_scroll_state);
		tick_scroll_camera_position(p_scroll_offset, p_camera_position, p_scroll_state);
	}
	*p_sprite_flags = sprite_flags;
}

/* Computes the camera position from the scroll offset and ticks the scroll state machine. */
void tick_scroll_camera_position(uint32_t *p_scroll_offset, uint32_t *p_camera_position, uint32_t *p_scroll_state)
{
	AT32(unk_1040C8, -3) = unk_106012 - 0x15A0000u;
	unk_106132 = unk_106122 - 0x15A0000u;
	unk_10616C = unk_106164 - 0x15A0000u;
	tick_scroll_state_machine(p_scroll_offset, p_camera_position, p_scroll_state);
}

/* Ticks the scroll state machine, accumulates the scroll offset into the camera position, and stores the
   resulting sub-pixel offset. */
void tick_scroll_state_machine(uint32_t *p_scroll_offset, uint32_t *p_camera_position, uint32_t *p_scroll_state)
{
	uint32_t camera_position = 0, scroll_offset = 0;

	unk_106016 = unk_106186;
	*p_scroll_state = run_scroll_state_machine(*p_scroll_state);
	camera_position = unk_106016;
	unk_10614A += (uint16_t)unk_106150;
	scroll_offset = AT32(unk_10614A, -2);
	camera_position += scroll_offset;
	unk_106016 = camera_position;
	camera_position = 0u - (camera_position + 0x80000u);
	unk_1040CC = camera_position;
	r64 = scroll_offset;
	r65 = scroll_offset;
	*p_scroll_offset = scroll_offset;
	*p_camera_position = camera_position;
}

/* Ticks the scroll state machine, counting down a delay and dispatching the current state to clear
   shots, fire bursts, or advance the scroll delay. */
uint32_t run_scroll_state_machine(uint32_t state)
{
	uint32_t a6 = 0;
	uint8_t t1 = 0;

	if (unk_10619D != 0u && (int8_t)unk_10619D >= 0)
	{
		t1 = unk_10619D;
		unk_10619D = t1 - 1u;
		if (t1 == 1u)
		{
			reset_stage_counters();
			return state;
		}
	}
	a6 = code_table_04e5ce[unk_106184];
	switch (a6)
	{
	case clear_shot_state_ADDRESS:
		clear_shot_state();
		return a6;
	case start_shot_burst_ADDRESS:
		start_shot_burst();
		return a6;
	case tick_shot_burst_ADDRESS:
		tick_shot_burst();
		return a6;
	case tick_scroll_delay_ADDRESS:
		tick_scroll_delay();
		return a6;
	}
	unreachable();
}

/* Clears the shot state fields at offsets 0x614A through 0x6154, resetting them to zero. */
void clear_shot_state(void)
{
	AT32(unk_10614A, -2) = 0u;
	unk_106150 = 0u;
	unk_10614E = 0u;
	unk_106154 = 0u;
}

/* Starts a shot burst by setting the countdown to two, incrementing the stage counter, and setting the
   shot's low word to one. */
void start_shot_burst(void)
{
	unk_106162 = 2u;
	unk_106184++;
	unk_106150 = (unk_106150 & 0xFFFF0000u) | 0x1u;
	unk_106154 = 1u;
}

/* Decrements the shot burst countdown; when it reaches one, resets it to four, sets the shot's low word
   to all-ones, and increments the stage counter. */
void tick_shot_burst(void)
{
	uint8_t t1 = 0;

	t1 = unk_106162;
	unk_106162 = t1 - 1u;
	if (t1 != 1u)
		return;
	unk_106162 = 4u;
	unk_106150 = (unk_106150 & 0xFFFF0000u) | 0xFFFFu;
	unk_106154 = 0xFFFFu;
	unk_106184++;
}

/* Decrements a delay counter each call and, when it reaches zero, resets it to four, decrements a second
   counter, and sets the scroll speed and a one-frame scroll flag. */
void tick_scroll_delay(void)
{
	uint8_t t1 = 0;

	t1 = unk_106162;
	unk_106162 = t1 - 1u;
	if (t1 == 1u)
	{
		unk_106162 = 4u;
		unk_106184--;
		unk_106150 = (unk_106150 & 0xFFFF0000u) | 0x1u;
		unk_106154 = 1u;
	}
}

/* Computes the scroll x and y speed, zeroing them when scrolling is paused, passing raw values through
   during a cutscene, or scaling them otherwise. */
void compute_scroll_speed(uint32_t *p_x_speed, uint32_t *p_y_speed, uint32_t *p_frame_flag)
{
	uint32_t frame_flag = 0, x_speed = 0, y_speed = 0;

	frame_flag = 0u;
	if (unk_1060AD != 0u)
	{
		*p_x_speed = 0u;
		*p_y_speed = 0u;
	}
	else if ((unk_104302 & 0x80u) != 0u || (unk_106008 & 1u) != 0u)
	{
		frame_flag = (uint8_t)(frame_flag + 1u);
		*p_x_speed = unk_1040F8;
		*p_y_speed = unk_1040FC;
	}
	else
	{
		x_speed = unk_1040F8;
		y_speed = unk_1040FC;
		scale_scroll_speed(x_speed, y_speed, p_x_speed, p_y_speed);
	}
	*p_frame_flag = frame_flag;
}

/* Renders the flipped scroll layer, updates the scroll accumulators, and handles the auto-scroll speed
   and boundary checks. */
void render_flipped_scroll_layer(uint32_t *p_scroll_accumulator, uint32_t *p_scroll_x_position, uint32_t *p_tile_index, uint32_t *p_x_position, uint32_t *p_row_count, uint32_t *p_scroll_word, uint32_t *p_scroll_y_position, uint32_t *p_sprite_flags, uint32_t *p_tile_value)
{
	uint16_t d0 = 0;
	uint32_t d0_2 = 0, ignored = 0;
	uint32_t t1 = 0;

	unk_10602A = unk_10601A;
	unk_10602E = unk_10618A;
	if (unk_104300 == 4u)
	{
		read_scroll_subpixel_offset(p_scroll_x_position, p_scroll_y_position, &ignored);
		r84 = *p_scroll_y_position;
	}
	else
	{
		if (unk_106104 == 0u && unk_1060AD != 0u)
		{
			*p_scroll_accumulator = d0_2;
			update_scroll_accumulator(p_scroll_accumulator, p_scroll_x_position);
			return;
		}
		*p_scroll_x_position = (uint32_t)(int16_t)unk_106190 << 8;
		*p_scroll_y_position = (uint32_t)(int16_t)unk_106194 << 8;
		r84 = *p_scroll_y_position;
	}
	unk_10601A += *p_scroll_x_position;
	unk_10618A += (*p_scroll_y_position & 0xFFFFu) | (r84 & ~0xFFFFu);
	if ((unk_106119 & 4u) != 0u)
	{
		*p_scroll_x_position = unk_104100;
		d0 = unk_10612E;
		*p_scroll_x_position = d0 == 0u ? *p_scroll_x_position : m68k_divu(*p_scroll_x_position, d0);
		if (d0 == 0u)
			halt_forever();
		unk_106126 += *p_scroll_x_position;
		*p_scroll_x_position = unk_104100;
		d0 = unk_106130;
		*p_scroll_x_position = d0 == 0u ? *p_scroll_x_position : m68k_divu(*p_scroll_x_position, d0);
		if (d0 == 0u)
			halt_forever();
		unk_106168 += *p_scroll_x_position;
	}
	if ((unk_106119 & 1u) == 0u)
	{
		unk_10601E = unk_10618A;
		render_flipped_layer(p_tile_index, p_x_position, p_row_count, p_scroll_word, p_scroll_y_position, p_sprite_flags, p_tile_value);
		*p_scroll_accumulator = d0_2;
		update_scroll_accumulator_pair(p_scroll_accumulator, p_scroll_x_position);
		return;
	}
	t1 = (int16_t)unk_106116;
	d0_2 = t1;
	if ((int32_t)t1 < 0)
	{
		d0_2 = d0_2 << 8;
		unk_104100 += d0_2;
		unk_1060A6 += d0_2;
		if ((int16_t)unk_10611C < (int16_t)(unk_104100 >> 8))
		{
			unk_10601E = unk_10618A;
			render_flipped_layer(p_tile_index, p_x_position, p_row_count, p_scroll_word, p_scroll_y_position, p_sprite_flags, p_tile_value);
			*p_scroll_accumulator = d0_2;
			update_scroll_accumulator_pair(p_scroll_accumulator, p_scroll_x_position);
			return;
		}
		d0_2 = (uint32_t)(int16_t)unk_10611C << 8;
		unk_104100 = d0_2;
		unk_1060A6 = d0_2;
		unk_106119 &= ~1u;
		unk_10601E = unk_10618A;
		render_flipped_layer(p_tile_index, p_x_position, p_row_count, p_scroll_word, p_scroll_y_position, p_sprite_flags, p_tile_value);
		*p_scroll_accumulator = d0_2;
		update_scroll_accumulator_pair(p_scroll_accumulator, p_scroll_x_position);
		return;
	}
	d0_2 = d0_2 << 8;
	unk_104100 += d0_2;
	unk_1060A6 += d0_2;
	if ((uint16_t)(unk_104100 >> 8) < unk_10611C)
	{
		unk_10601E = unk_10618A;
		render_flipped_layer(p_tile_index, p_x_position, p_row_count, p_scroll_word, p_scroll_y_position, p_sprite_flags, p_tile_value);
		*p_scroll_accumulator = d0_2;
		update_scroll_accumulator_pair(p_scroll_accumulator, p_scroll_x_position);
		return;
	}
	d0_2 = (uint32_t)(int16_t)unk_10611C << 8;
	unk_104100 = d0_2;
	unk_1060A6 = d0_2;
	unk_106119 &= ~1u;
	unk_10601E = unk_10618A;
	render_flipped_layer(p_tile_index, p_x_position, p_row_count, p_scroll_word, p_scroll_y_position, p_sprite_flags, p_tile_value);
	*p_scroll_accumulator = d0_2;
	update_scroll_accumulator_pair(p_scroll_accumulator, p_scroll_x_position);
}

/* Converts three work-RAM scroll positions to screen-relative values and then updates both scroll
   accumulators for the next frame. */
void update_scroll_accumulator_pair(uint32_t *p_x_accumulator, uint32_t *p_y_accumulator)
{
	unk_1040D0 = unk_10601A - 0x15A0000u;
	unk_10613E = unk_106126 - 0x15A0000u;
	unk_106178 = unk_106168 - 0x15A0000u;
	update_scroll_accumulator(p_x_accumulator, p_y_accumulator);
}

/* Adds the scroll speed to the accumulator, splits the result into a fractional part and a pixel
   position, and stores both with a sub-pixel offset for smooth scrolling. */
void update_scroll_accumulator(uint32_t *p_scroll_accumulator, uint32_t *p_scroll_position)
{
	uint32_t scroll_accumulator = 0, scroll_position = 0;

	unk_10601E = unk_10618A;
	scroll_position = unk_10601E;
	unk_10614E += unk_106154;
	scroll_accumulator = (((uint32_t)unk_10614E << 16u) | (unk_106150 >> 16u));
	scroll_position += scroll_accumulator;
	unk_10601E = scroll_position;
	scroll_position = 0u - (scroll_position + 0x80000u);
	unk_1040D4 = scroll_position;
	r64 = scroll_accumulator;
	r65 = scroll_accumulator;
	r67 = scroll_position & 0xFF00u;
	*p_scroll_accumulator = scroll_accumulator;
	*p_scroll_position = scroll_position;
}

/* Computes the scroll x and y speed for the active or secondary scroll layer, choosing between scaled
   speed, raw pass-through, or sub-pixel reading based on the scroll mode. */
void compute_scroll_speed_multi(uint32_t *p_x_speed, uint32_t *p_y_speed, uint32_t *p_subpixel_flag)
{
	uint32_t x_speed = 0, y_speed = 0;

	*p_subpixel_flag = 0u;
	if (unk_106104 != 0u)
	{
		if ((unk_106119 & 2u) != 0u)
		{
			unk_104100 = unk_1040F8;
			unk_1060A6 = unk_1060A2;
			unk_104104 = unk_1040FC;
			unk_1060B2 = unk_1060AE;
		}
		if ((unk_104302 & 0x80u) != 0u || (unk_106008 & 0x10u) != 0u)
			read_scroll_subpixel_offset(p_x_speed, p_y_speed, p_subpixel_flag);
		else if (unk_104300 == 5u)
		{
			x_speed = unk_1040F8;
			y_speed = unk_1040FC;
			scale_scroll_speed(x_speed, y_speed, p_x_speed, p_y_speed);
		}
		else
		{
			x_speed = unk_104100;
			y_speed = unk_104104;
			scale_scroll_speed(x_speed, y_speed, p_x_speed, p_y_speed);
		}
	}
	else if (unk_1060AD != 0u)
	{
		*p_x_speed = 0u;
		*p_y_speed = 0u;
	}
	else if ((unk_104302 & 0x80u) != 0u || (unk_106008 & 0x10u) != 0u)
		read_scroll_subpixel_offset(p_x_speed, p_y_speed, p_subpixel_flag);
	else if (unk_104300 == 5u)
	{
		x_speed = unk_1040F8;
		y_speed = unk_1040FC;
		scale_scroll_speed(x_speed, y_speed, p_x_speed, p_y_speed);
	}
	else
	{
		x_speed = unk_104100;
		y_speed = unk_104104;
		scale_scroll_speed(x_speed, y_speed, p_x_speed, p_y_speed);
	}
}

/* Reads the current scroll x and y positions and increments the sub-pixel offset byte. */
void read_scroll_subpixel_offset(uint32_t *p_scroll_x, uint32_t *p_scroll_y, uint32_t *p_subpixel_offset)
{
	uint8_t subpixel_offset = (uint8_t)*p_subpixel_offset;

	subpixel_offset++;
	*p_scroll_x = unk_104100;
	*p_scroll_y = unk_104104;
	*p_subpixel_offset = (*p_subpixel_offset & 0xFFFFFF00u) | subpixel_offset;
}

/* Multiplies the horizontal and vertical speeds by a scale factor stored in work RAM to convert them
   into scroll-rate values. */
void scale_scroll_speed(uint32_t x_speed, uint32_t y_speed, uint32_t *p_scaled_x_speed, uint32_t *p_scaled_y_speed)
{
	*p_scaled_x_speed = (uint32_t)(int16_t)unk_106000 * (int16_t)(x_speed >> 8);
	*p_scaled_y_speed = (uint32_t)(int16_t)unk_106002 * (int16_t)(y_speed >> 8);
}

/* Renders the camera scroll phases: initial layer pass, optional extra flipped pass, then horizontal and
   vertical catch-up loops that update the scroll state. */
void render_scroll_phases(uint32_t *p_scroll_accumulator, uint32_t *p_result_flags, uint32_t *p_scroll_base, uint32_t *p_x_speed, uint32_t *p_y_speed, uint32_t *p_speed_flags, uint32_t *p_extra_flags, uint32_t *p_handler_type, uint32_t *p_scroll_state)
{
	uint8_t snap_flag = 0;
	uint32_t d1 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, speed_factor = 0;
	uint8_t t1 = 0, t2 = 0;

	unk_10604A = 0u;
	unk_10604B = 0u;
	unk_106054 = 0u;
	unk_106055 = 0u;
	run_layer_c_handler();
	run_sprite_scroll_handler(p_scroll_base, p_speed_flags, p_extra_flags, p_handler_type, p_scroll_state);
	do
	{
		speed_factor = 0x40000u;
		snap_flag = 1u;
		get_horizontal_camera_speed(speed_factor, snap_flag, &ignored, &ignored_2);
		speed_factor = 0x40000u;
		snap_flag = 1u;
		get_vertical_camera_speed(speed_factor, snap_flag, p_x_speed, p_y_speed);
		render_normal_scroll_layer(&ignored_3, &ignored_4, p_scroll_base, p_x_speed, p_y_speed, p_speed_flags, p_extra_flags, p_handler_type, p_scroll_state);
		render_flipped_scroll_layer(p_scroll_accumulator, &d1, p_scroll_base, p_x_speed, p_y_speed, p_speed_flags, p_extra_flags, p_handler_type, p_scroll_state);
		t1 = unk_1060AA;
		unk_1060AA = t1 - 1u;
	} while (t1 != 1u);
	if (unk_104300 == 4u)
	{
		unk_1060AA = 0x28u;
		do
		{
			speed_factor = 0x40000u;
			snap_flag = 1u;
			get_vertical_camera_speed(speed_factor, snap_flag, p_x_speed, p_y_speed);
			render_flipped_scroll_layer(p_scroll_accumulator, &d1, p_scroll_base, p_x_speed, p_y_speed, p_speed_flags, p_extra_flags, p_handler_type, p_scroll_state);
			t2 = unk_1060AA;
			unk_1060AA = t2 - 1u;
		} while (t2 != 1u);
	}
	for (;;)
	{
		d1 = (d1 & ~0xFFFFu) | (uint16_t)(unk_106012 >> 16u);
		if ((uint16_t)(unk_10609A >> 16u) <= (uint16_t)d1)
			break;
		speed_factor = 0x40000u;
		snap_flag = 1u;
		get_horizontal_camera_speed(speed_factor, snap_flag, p_x_speed, p_y_speed);
		render_normal_scroll_layer(p_scroll_accumulator, &d1, p_scroll_base, p_x_speed, p_y_speed, p_speed_flags, p_extra_flags, p_handler_type, p_scroll_state);
	}
	unk_106012 = unk_10609A;
	unk_106022 = unk_106012;
	unk_106026 = unk_106186;
	unk_1040F8 = unk_1060A2;
	unk_1040FC = unk_1060AE;
	unk_106122 = unk_106012;
	unk_106164 = unk_106012;
	for (;;)
	{
		d1 = (d1 & ~0xFFFFu) | (uint16_t)(unk_10601A >> 16u);
		r67 = d1;
		if ((uint16_t)(unk_10609E >> 16u) <= (uint16_t)d1)
			break;
		speed_factor = 0x40000u;
		snap_flag = 1u;
		get_vertical_camera_speed(speed_factor, snap_flag, p_x_speed, p_y_speed);
		render_flipped_scroll_layer(p_scroll_accumulator, &d1, p_scroll_base, p_x_speed, p_y_speed, p_speed_flags, p_extra_flags, p_handler_type, p_scroll_state);
	}
	unk_10601A = unk_10609E;
	unk_10602A = unk_10601A;
	unk_10602E = unk_10618A;
	unk_104100 = unk_1060A6;
	unk_104104 = unk_1060B2;
	unk_106126 = unk_10601A;
	unk_106168 = unk_10601A;
	unk_106008 = unk_1060AB;
	d1 = (d1 & ~0xFFu) | unk_10600C;
	if ((int8_t)d1 > 1)
	{
		render_background_layer(p_x_speed, p_y_speed, p_speed_flags, p_extra_flags);
		render_layer_with_flags(p_scroll_accumulator, p_scroll_base, p_x_speed, p_y_speed, p_speed_flags, p_extra_flags, p_handler_type, p_scroll_state);
		do
		{
			dispatch_layer_render_normal(p_scroll_accumulator, p_scroll_base, p_x_speed, p_y_speed, p_speed_flags, p_extra_flags, p_handler_type, p_scroll_state);
			dispatch_layer_render_flipped(p_scroll_accumulator, p_scroll_base, p_x_speed, p_y_speed, p_speed_flags, p_extra_flags, p_handler_type, p_scroll_state);
			d1 = (d1 & ~0xFFu) | unk_106055;
		} while ((uint8_t)d1 != 2u);
	}
	unk_1060AC = 0u;
	r67 = (r67 & ~0xFFu) | (d1 & 0xFFu);
	*p_result_flags = d1;
}

/* Computes and writes the first scroll layer's tile index and speed to video hardware, storing the
   accumulated position and sub-pixel offset. */
void update_scroll_layer_one(uint32_t scroll_accumulator, uint32_t *p_scroll_base, uint32_t *p_speed_flags, uint32_t *p_extra_flags)
{
	uint8_t flags = 0;
	uint16_t scroll_base = 0, tile_offset = 0;
	uint32_t d5 = 0, d6 = 0, priority_register = 0, tile_index = 0, tile_ram = 0;

	*p_scroll_base = AT16(unk_10600C, -1);
	scroll_base = (uint16_t)(unk_106012 >> 16u);
	tile_offset = (uint16_t)(unk_106186 >> 16u);
	d5 = unk_106008;
	flags = unk_106009;
	tile_ram = unk_1060BA_ADDRESS;
	priority_register = unk_1060F6_ADDRESS;
	compute_scroll_offset(*p_scroll_base, scroll_base, tile_offset, flags, tile_ram, priority_register, &tile_index, &d5, &d6, &scroll_accumulator);
	r82 = d6;
	unk_10606E = scroll_accumulator;
	unk_10607E = r82;
	unk_1060B6 = tile_index;
	*p_speed_flags = (*p_speed_flags & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_extra_flags = (*p_extra_flags & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Computes and writes the second scroll layer's tile index and speed to video hardware, storing the
   accumulated position and sub-pixel offset. */
void update_scroll_layer_two(uint32_t scroll_accumulator, uint32_t *p_scroll_base, uint32_t *p_speed_flags, uint32_t *p_extra_flags)
{
	uint8_t flags = 0;
	uint16_t scroll_base = 0, tile_offset = 0;
	uint32_t d5 = 0, d6 = 0, priority_register = 0, tile_index = 0, tile_ram = 0;

	d5 = unk_106008 >> 4;
	flags = unk_106009 >> 2;
	*p_scroll_base = unk_106010;
	scroll_base = (uint16_t)(unk_10601A >> 16u);
	tile_offset = (uint16_t)(unk_10618A >> 16u);
	tile_ram = 0x1060BBu;
	priority_register = unk_1060F7_ADDRESS;
	compute_scroll_offset(*p_scroll_base, scroll_base, tile_offset, flags, tile_ram, priority_register, &tile_index, &d5, &d6, &scroll_accumulator);
	r82 = d6;
	unk_106072 = scroll_accumulator;
	unk_10607F = r82;
	unk_1060B7 = tile_index;
	*p_speed_flags = (*p_speed_flags & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_extra_flags = (*p_extra_flags & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Computes the scroll tile index and sub-pixel offset from position and speed, writes the tile and
   priority to video hardware, and accumulates the scroll position. */
void compute_scroll_offset(uint32_t x_position, uint16_t scroll_base, uint16_t tile_offset, uint8_t flags, uint32_t tile_ram, uint32_t priority_register, uint32_t *p_tile_index, uint32_t *p_speed, uint32_t *p_extra_offset, uint32_t *p_scroll_accumulator)
{
	uint16_t tile_index = (uint16_t)*p_tile_index;
	uint8_t speed = (uint8_t)*p_speed;
	uint16_t d0 = 0, d5 = 0, extra_offset = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0;

	flags = (uint8_t)((flags & 3u) | ((speed & 0xFu) << 2));
	extra_offset = (uint16_t)tile_offset;
	d5 = x_position >> 8;
	tile_index = (uint16_t)((tile_index & ~0xFFu) | 0x1Fu);
	if (unk_104300 == 7u)
		tile_index = (uint16_t)((tile_index & ~0xFFu) | 0x1Eu);
	tile_offset += 0x11u;
	t1 = tile_offset;
	d0 = (uint16_t)(t1 - x_position);
	if ((int16_t)t1 <= (int16_t)x_position)
	{
		t2 = extra_offset;
		d0 = (uint16_t)(t2 - 0xF8u);
		if (t2 < 0xF8u)
			tile_index -= (uint16_t)(0u - d0) >> 2;
		mem_write8(tile_ram, 1u);
		extra_offset = (uint16_t)(0u - ((((uint16_t)(extra_offset + 0x10u) >> 3) & 3u) - 3u));
		x_position = (uint16_t)(x_position - tile_offset);
		x_position = x_position >> 2;
		x_position = x_position & ~7u;
	}
	else
	{
		x_position = 0u;
		extra_offset &= ~0xFFu;
		d0 = d0 >> 3;
		d0 = (uint16_t)((d0 & ~0xFFu) | (uint8_t)(d0 + 1u));
		mem_write8(priority_register, (uint8_t)d0);
		tile_index -= d0;
		mem_write8(tile_ram, 3u);
	}
	if ((flags & 1u) != 0u)
	{
		t3 = scroll_base;
		scroll_base = (uint16_t)(t3 - 0x180u);
		if (t3 < 0x180u)
			mem_write8(tile_ram, mem_read8(tile_ram) & ~1u);
	}
	if ((flags & 0x10u) != 0u)
		scroll_base &= 0x1FFu;
	scroll_base = scroll_base >> 5;
	x_position = (uint16_t)(x_position + ((scroll_base & 7u) + (((uint32_t)(scroll_base >> 3) * d5) << 6)));
	if ((flags & 8u) != 0u)
		x_position = (uint16_t)(x_position << 1);
	*p_scroll_accumulator += x_position;
	r76 = tile_offset;
	r79 = d5;
	*p_tile_index = (*p_tile_index & 0xFFFF0000u) | tile_index;
	*p_speed = (*p_speed & 0xFFFF0000u) | d5;
	*p_extra_offset = (*p_extra_offset & 0xFFFF0000u) | extra_offset;
}

/* Computes the tile index, y offset and scroll address for the layer A background from its position and
   flags, then stores them. */
void compute_layer_a_background_scroll(uint32_t scroll_address, uint32_t *p_tile_index, uint32_t *p_x_position, uint32_t *p_scroll_flags)
{
	uint32_t scroll_flags = *p_scroll_flags;
	uint8_t scroll_flags_2 = 0, tile_flags = 0;
	uint16_t tile_x = 0, y_position = 0;
	uint32_t tile_data = 0, y_offset = 0;

	*p_x_position = AT16(unk_10600C, -1);
	y_position = (uint16_t)(unk_106012 >> 16u);
	tile_x = (uint16_t)(unk_106186 >> 16u);
	tile_flags = unk_106008;
	scroll_flags_2 = unk_106009;
	tile_data = unk_1060BC_ADDRESS;
	scroll_flags = (scroll_flags & ~0xFFu) | (r82 & 0xFFu);
	compute_tile_scroll_offset(*p_x_position, y_position, tile_x, tile_flags, scroll_flags_2, tile_data, p_tile_index, &y_offset, &scroll_flags, &scroll_address);
	r82 = scroll_flags;
	unk_106076 = scroll_address;
	unk_106080 = r82;
	unk_1060B8 = y_offset;
	*p_scroll_flags = (*p_scroll_flags & 0xFFFF0000u) | (scroll_flags & 0xFFFFu);
}

/* Computes the tile index, y offset and scroll address for the layer B background from its position and
   flags, then stores them. */
void compute_layer_b_background_scroll(uint32_t scroll_address, uint32_t *p_tile_index, uint32_t *p_x_position, uint32_t *p_scroll_flags)
{
	uint32_t scroll_flags = *p_scroll_flags;
	uint8_t scroll_flags_2 = 0, tile_flags = 0;
	uint16_t tile_x = 0, y_position = 0;
	uint32_t tile_data = 0, y_offset = 0;

	tile_flags = unk_106008 >> 4;
	scroll_flags_2 = unk_106009 >> 2;
	*p_x_position = unk_106010;
	y_position = (uint16_t)(unk_10601A >> 16u);
	tile_x = (uint16_t)(unk_10618A >> 16u);
	tile_data = 0x1060BDu;
	scroll_flags = (scroll_flags & ~0xFFu) | (r82 & 0xFFu);
	compute_tile_scroll_offset(*p_x_position, y_position, tile_x, tile_flags, scroll_flags_2, tile_data, p_tile_index, &y_offset, &scroll_flags, &scroll_address);
	r82 = scroll_flags;
	unk_10607A = scroll_address;
	unk_106081 = r82;
	unk_1060B9 = y_offset;
	*p_scroll_flags = (*p_scroll_flags & 0xFFFF0000u) | (scroll_flags & 0xFFFFu);
}

/* Computes the scroll address, tile index and y offset for a tile from its position and the scroll
   flags. */
void compute_tile_scroll_offset(uint32_t x_position, uint16_t y_position, uint16_t tile_x, uint8_t tile_flags, uint8_t scroll_flags, uint32_t tile_data, uint32_t *p_tile_index, uint32_t *p_y_offset, uint32_t *p_scroll_flags_out, uint32_t *p_scroll_address)
{
	uint16_t y_offset = (uint16_t)*p_y_offset;
	uint16_t scroll_flags_out = (uint16_t)*p_scroll_flags_out;
	uint16_t d0 = 0, d3 = 0, d5 = 0;
	uint32_t tile_index = 0;
	uint16_t t1 = 0, t2 = 0;

	scroll_flags = (uint8_t)((scroll_flags & 3u) | ((tile_flags & 0xFu) << 2));
	d5 = (uint16_t)x_position;
	tile_x += 0x11u;
	if ((scroll_flags & 2u) == 0u)
	{
		scroll_flags_out = (uint16_t)tile_x;
		if ((int16_t)tile_x <= (int16_t)x_position)
		{
			mem_write8(tile_data, 1u);
			scroll_flags_out = (uint16_t)(0u - ((((uint16_t)(scroll_flags_out - 1u) >> 3) & 3u) - 3u));
			x_position = (uint16_t)(x_position - tile_x);
			x_position = x_position >> 2;
			x_position = x_position & ~7u;
		}
		else
			mem_write8(tile_data, 0u);
	}
	else
	{
		t1 = tile_x;
		tile_x = (uint16_t)(t1 - 0xF0u);
		if (t1 < 0xF0u)
			mem_write8(tile_data, 0u);
		else
		{
			scroll_flags_out = (uint16_t)tile_x;
			if ((int16_t)tile_x <= (int16_t)x_position)
			{
				mem_write8(tile_data, 1u);
				scroll_flags_out = (uint16_t)(0u - ((((uint16_t)(scroll_flags_out - 1u) >> 3) & 3u) - 3u));
				x_position = (uint16_t)(x_position - tile_x);
				x_position = x_position >> 2;
				x_position = x_position & ~7u;
			}
			else
				mem_write8(tile_data, 0u);
		}
	}
	d5 = d5 >> 8;
	y_offset = (uint16_t)((y_offset & ~0xFFu) | 8u);
	d0 = 0x160u;
	if ((scroll_flags & 1u) != 0u)
		d0 = 0x180u;
	t2 = y_position;
	d3 = (uint16_t)(t2 - d0);
	if (t2 < d0)
		d3 += 0x20u;
	if ((scroll_flags & 0x10u) != 0u)
		d3 &= 0x1FFu;
	d3 = d3 >> 5;
	tile_index = d3 >> 3;
	scroll_flags_out |= tile_index << 7;
	tile_index = tile_index * d5;
	tile_index = (uint16_t)(tile_index << 6);
	d3 &= 7u;
	y_offset -= d3;
	x_position = (uint16_t)(x_position + (d3 + tile_index));
	if ((scroll_flags & 8u) != 0u)
		x_position = (uint16_t)(x_position << 1);
	*p_scroll_address += x_position;
	*p_tile_index = tile_index;
	*p_y_offset = (*p_y_offset & 0xFFFF0000u) | y_offset;
	*p_scroll_flags_out = (*p_scroll_flags_out & 0xFFFF0000u) | scroll_flags_out;
}

/* Accumulates the sprite scroll address and tile index for the layer A sprite scroll, stores the
   results, and returns the y offset. */
uint32_t accumulate_layer_a_sprite_scroll(uint32_t y_offset)
{
	uint8_t scroll_flags = 0, tile_x = 0;
	uint16_t y_position = 0;
	uint32_t a2 = 0, tile_index = 0;

	a2 = TILE_RAM + 0x1000u;
	y_position = (uint16_t)(unk_106012 >> 16u);
	tile_x = (uint8_t)(uint16_t)(unk_106186 >> 16u);
	scroll_flags = unk_106009;
	r49 = unk_1060BA_ADDRESS;
	accumulate_sprite_scroll(y_position, tile_x, scroll_flags, &y_offset, &a2, &tile_index);
	r50 = a2;
	r51 = tile_index;
	if ((unk_106008 & 2u) != 0u)
		unk_106066 = (tile_index & ~0xFFFFu) | (r51 & 0xFFFFu);
	unk_106056 = r50;
	return y_offset;
}

/* Accumulates the sprite scroll address and tile index for the layer B sprite scroll, stores the
   results, and returns the y offset. */
uint32_t accumulate_layer_b_sprite_scroll(uint32_t y_offset)
{
	uint8_t scroll_flags = 0, tile_x = 0;
	uint16_t y_position = 0;
	uint32_t a2 = 0, tile_index = 0;

	scroll_flags = unk_106009 >> 2;
	a2 = TILE_RAM + 0x2000u;
	y_position = (uint16_t)(unk_10601A >> 16u);
	tile_x = (uint8_t)(uint16_t)(unk_10618A >> 16u);
	r49 = 0x1060BBu;
	accumulate_sprite_scroll(y_position, tile_x, scroll_flags, &y_offset, &a2, &tile_index);
	r50 = a2;
	r51 = tile_index;
	unk_10605A = r50;
	return y_offset;
}

/* Accumulates the sprite scroll address and tile index from position and flags for one scroll layer. */
void accumulate_sprite_scroll(uint16_t y_position, uint16_t tile_x, uint8_t scroll_flags, uint32_t *p_y_offset, uint32_t *p_scroll_address, uint32_t *p_tile_index)
{
	uint16_t y_offset = 0;

	*p_tile_index = 0x106800u;
	y_position += 0x60u;
	tile_x = (uint16_t)((uint32_t)((uint8_t)~tile_x >> 3) << 6);
	y_offset = (uint16_t)tile_x;
	if ((scroll_flags & 1u) != 0u)
		y_position -= 0x180u;
	y_position = (y_position & 0x1E0u) >> 3;
	tile_x += y_position;
	y_offset = (uint16_t)((uint32_t)(y_offset + y_position) << 1);
	*p_scroll_address += y_offset;
	*p_tile_index += tile_x;
	r70 = tile_x;
	r74 = y_offset;
	*p_y_offset = (*p_y_offset & 0xFFFF0000u) | y_offset;
}

/* Accumulates the sprite scroll address and tile index for the layer A wide sprite scroll with
   horizontal wrap, stores the results, and returns the y offset. */
uint32_t accumulate_layer_a_wide_sprite_scroll(uint32_t y_offset)
{
	uint8_t scroll_flags = 0, tile_x = 0;
	uint16_t y_position = 0;
	uint32_t a2 = 0, tile_index = 0;

	a2 = TILE_RAM + 0x1000u;
	y_position = (uint16_t)(unk_106012 >> 16u);
	tile_x = (uint8_t)(uint16_t)(unk_106186 >> 16u);
	scroll_flags = unk_106009;
	accumulate_sprite_scroll_wide(y_position, tile_x, scroll_flags, &y_offset, &a2, &tile_index);
	if ((unk_106008 & 2u) != 0u)
		unk_10606A = tile_index;
	unk_10605E = a2;
	return y_offset;
}

/* Accumulates the sprite scroll address and tile index for the layer B wide sprite scroll with
   horizontal wrap, stores the results, and returns the y offset. */
uint32_t accumulate_layer_b_wide_sprite_scroll(uint32_t y_offset)
{
	uint8_t scroll_flags = 0, tile_x = 0;
	uint16_t y_position = 0;
	uint32_t a2 = 0, tile_index = 0;

	scroll_flags = unk_106009 >> 2;
	a2 = TILE_RAM + 0x2000u;
	y_position = (uint16_t)(unk_10601A >> 16u);
	tile_x = (uint8_t)(uint16_t)(unk_10618A >> 16u);
	accumulate_sprite_scroll_wide(y_position, tile_x, scroll_flags, &y_offset, &a2, &tile_index);
	if ((unk_106008 & 0x20u) != 0u)
		unk_10606A = tile_index;
	unk_106062 = a2;
	return y_offset;
}

/* Accumulates the sprite scroll address and tile index from position and flags for a scroll layer with
   horizontal wrap. */
void accumulate_sprite_scroll_wide(uint16_t y_position, uint16_t tile_x, uint8_t scroll_flags, uint32_t *p_y_offset, uint32_t *p_scroll_address, uint32_t *p_tile_index)
{
	uint16_t d1 = 0, d4 = 0, y_offset = 0;
	uint16_t t1 = 0;

	*p_tile_index = 0x106800u;
	y_position += 0x60u;
	if ((scroll_flags & 2u) != 0u)
		tile_x -= 0xF0u;
	tile_x = (uint16_t)((uint32_t)((uint8_t)~tile_x >> 3) << 6);
	y_offset = (uint16_t)tile_x;
	d4 = 0x160u;
	if ((scroll_flags & 1u) != 0u)
		d4 = 0x180u;
	t1 = y_position;
	d1 = (uint16_t)(t1 - d4);
	if (t1 < d4)
		d1 += 0x20u;
	d1 = (d1 & 0x1E0u) >> 3;
	tile_x += d1;
	y_offset = (uint16_t)((uint32_t)(y_offset + d1) << 1);
	*p_scroll_address += y_offset;
	*p_tile_index += tile_x;
	r67 = 0u;
	r70 = tile_x;
	r74 = y_offset;
	r76 = d4;
	*p_y_offset = (*p_y_offset & 0xFFFF0000u) | y_offset;
}

/* Gathers the scroll layer parameters from the stage state and renders the tile rows into tile RAM. */
void draw_scroll_layer_rows(uint32_t *p_count, uint32_t *p_scroll_word, uint32_t *p_tile_value, uint32_t *p_tile_base, uint32_t *p_data_address)
{
	uint8_t flags = 0, tile_index = 0;
	uint32_t a3 = 0, source_start = 0, tile_base = 0, tile_ram_address = 0, tile_ram_end = 0;

	tile_base = unk_10603A;
	tile_ram_address = unk_106056;
	source_start = unk_10606E;
	a3 = unk_106082;
	r51 = a3;
	tile_ram_end = TILE_RAM + 0x2000u;
	r52 = TILE_RAM + 0x2000u;
	*p_tile_base = unk_1060BA_ADDRESS;
	tile_index = unk_10607E;
	flags = unk_106008;
	r70 = (r70 & ~0xFFu) | unk_1060B6;
	r82 = unk_1060F6;
	a3 = (a3 & ~0xFFFFu) | (r51 & 0xFFFFu);
	render_scroll_layer_rows(tile_index, flags, tile_base, tile_ram_address, source_start, a3, tile_ram_end, p_count, p_scroll_word, p_tile_value, p_tile_base, p_data_address);
}

/* Sets up the layer C descriptor and calls render_scroll_layer_rows to draw the layer C tile rows. */
void render_scroll_layer_c(uint32_t *p_count, uint32_t *p_scroll_word, uint32_t *p_tile_value, uint32_t *p_data_address, uint32_t *p_wrapped_address)
{
	uint8_t flags = 0, tile_index = 0;
	uint32_t a3 = 0, source_start = 0, tile_base = 0, tile_ram_address = 0, tile_ram_end = 0;

	tile_base = unk_10603E;
	tile_ram_address = unk_10605A;
	source_start = unk_106072;
	a3 = unk_106086;
	r51 = a3;
	tile_ram_end = TILE_RAM + 0x3000u;
	r52 = TILE_RAM + 0x3000u;
	*p_data_address = 0x1060BBu;
	flags = unk_106008 >> 4;
	r70 = (r70 & ~0xFFu) | unk_1060B7;
	tile_index = unk_10607F;
	r82 = unk_1060F7;
	a3 = (a3 & ~0xFFFFu) | (r51 & 0xFFFFu);
	render_scroll_layer_rows(tile_index, flags, tile_base, tile_ram_address, source_start, a3, tile_ram_end, p_count, p_scroll_word, p_tile_value, p_data_address, p_wrapped_address);
}

/* Renders a block of tile rows into tile RAM by copying from a source table or filling with blanks,
   wrapping at row boundaries. */
void render_scroll_layer_rows(uint8_t tile_index, uint8_t flags, uint32_t tile_base, uint32_t tile_ram_address, uint32_t source_start, uint32_t source_end, uint32_t tile_ram_end, uint32_t *p_count, uint32_t *p_scroll_word, uint32_t *p_tile_value, uint32_t *p_data_address, uint32_t *p_wrapped_address)
{
	uint8_t t2 = 0;
	uint16_t t1 = 0, t3 = 0;

	if ((flags & 8u) == 0u)
	{
		if ((mem_read8(*p_data_address) & 1u) == 0u)
		{
			*p_tile_value = (*p_tile_value & ~0xFFu) | 0x1Eu;
			r82 = *p_tile_value;
			fill_scroll_rows_with_blank(tile_ram_end, p_count, &tile_ram_address, p_wrapped_address);
			return;
		}
		if ((uint8_t)r82 != 0u)
			fill_scroll_rows_with_blank(tile_ram_end, p_count, &tile_ram_address, p_wrapped_address);
		*p_scroll_word = compute_scroll_byte(tile_index, *p_scroll_word);
		r76 = *p_scroll_word;
		while (source_start <= source_end)
		{
			read_tile_scroll_data(tile_index, flags, tile_base, source_start, p_tile_value, p_data_address);
			do
			{
				*p_count = 3u;
				do
				{
					mem_write8(tile_ram_address, mem_read8(*p_data_address));
					(*p_data_address)++;
					tile_ram_address++;
					mem_write8(tile_ram_address, mem_read8(*p_data_address));
					t1 = *p_count - 1u;
					*p_count = t1;
					r74 = *p_count;
					(*p_data_address)++;
					tile_ram_address++;
				} while (t1 != 0xFFFFu);
				tile_ram_end = (tile_ram_end & ~0xFFFFu) | (r52 & 0xFFFFu);
				wrap_scroll_address(tile_ram_end, &tile_ram_address, p_wrapped_address);
				t2 = r70;
				r70 = (uint8_t)(t2 - 1u);
				if (t2 == 1u)
				{
					return;
				}
				t3 = r76 - 1u;
				r76 = t3;
			} while (t3 != 0xFFFFu);
			source_start += 8u;
			if ((flags & 2u) != 0u)
				source_start += 8u;
			tile_index = 0u;
			*p_scroll_word = 3u;
			r76 = 3u;
		}
		r82 = (uint8_t)r70;
		if ((uint8_t)r70 != 0u)
			fill_scroll_rows_with_blank(tile_ram_end, p_count, &tile_ram_address, p_wrapped_address);
	}
}

/* Wraps a scroll address past the boundary by subtracting the wrap distance. */
void wrap_scroll_address(uint32_t wrap_boundary, uint32_t *p_scroll_address, uint32_t *p_wrapped_address)
{
	*p_scroll_address += 0x78u;
	if (*p_scroll_address < wrap_boundary)
	{
		return;
	}
	*p_wrapped_address = *p_scroll_address - wrap_boundary;
	*p_scroll_address = wrap_boundary - 0x1000u + *p_wrapped_address;
}

/* Fills rows of tile RAM with blank tile entries (zero and a fixed filler byte), wrapping the address at
   each row boundary, for a set number of rows. */
void fill_scroll_rows_with_blank(uint32_t tile_address, uint32_t *p_count, uint32_t *p_tile_ram_address, uint32_t *p_wrapped_address)
{
	uint32_t tile_ram_address = *p_tile_ram_address;
	uint32_t count = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0;

	do
	{
		count = 3u;
		do
		{
			mem_write8(tile_ram_address, 0u);
			tile_ram_address++;
			mem_write8(tile_ram_address, 0x10u);
			t1 = count - 1u;
			count = t1;
			tile_ram_address++;
		} while (t1 != 0xFFFFu);
		tile_address = (tile_address & ~0xFFFFu) | (r52 & 0xFFFFu);
		wrap_scroll_address(tile_address, &tile_ram_address, p_wrapped_address);
		t2 = r82;
		r82 = (uint8_t)(t2 - 1u);
	} while (t2 != 1u);
	r74 = count;
	*p_count = count;
	*p_tile_ram_address = tile_ram_address;
}

/* Computes a scroll byte by replacing the low word and then negating the low byte. */
uint32_t compute_scroll_byte(uint8_t low_byte, uint32_t scroll_word)
{
	scroll_word = (scroll_word & ~0xFFFFu) | low_byte;
	scroll_word = (scroll_word & ~0xFFu) | (uint8_t)(scroll_word - 3u);
	scroll_word = (scroll_word & ~0xFFu) | (uint8_t)(0u - scroll_word);
	return scroll_word;
}

/* Reads tile scroll data from memory as a byte or word depending on the flags and returns the scaled
   value and address. */
void read_tile_scroll_data(uint8_t tile_index, uint8_t read_flags, uint32_t base_address, uint32_t tile_data, uint32_t *p_tile_value, uint32_t *p_data_address)
{
	uint32_t tile_value = *p_tile_value;
	uint32_t d7 = 0;

	if ((read_flags & 2u) == 0u)
	{
		r84 = 0u;
		tile_value = mem_read8(tile_data);
	}
	else
	{
		tile_value = (tile_value & ~0xFFFFu) | mem_read16(tile_data);
		tile_value = tile_value & ~0xFE00u;
	}
	tile_value = (tile_value & ~0xFFFFu) | (uint16_t)(tile_value << 5);
	d7 = tile_index;
	d7 = (uint16_t)(d7 << 3);
	d7 = (uint16_t)(d7 + tile_value);
	*p_data_address = base_address + d7;
	r82 = tile_value;
	*p_tile_value = tile_value;
}

/* Sets up the layer A descriptor and calls render_scroll_tile_rows to draw the layer A tile rows. */
void render_scroll_layer_a(uint32_t *p_row_count, uint32_t *p_scroll_word, uint32_t *p_tile_value, uint32_t *p_data_address)
{
	uint8_t flags = 0, tile_index = 0;
	uint32_t a3 = 0, source_index = 0, tile_base = 0, tile_ram_address = 0;

	tile_base = unk_10603A;
	tile_ram_address = unk_10605E;
	source_index = unk_106076;
	a3 = unk_106082;
	r51 = a3;
	*p_data_address = unk_1060BC_ADDRESS;
	tile_index = unk_106080;
	r79 = unk_106008;
	r70 = (r70 & ~0xFFu) | unk_1060B8;
	r74 = 0u;
	*p_row_count = unk_10600C;
	flags = (uint8_t)r79;
	a3 = (a3 & ~0xFFFFu) | (r51 & 0xFFFFu);
	render_scroll_tile_rows(tile_index, flags, tile_base, tile_ram_address, source_index, a3, p_row_count, p_scroll_word, p_tile_value, p_data_address);
}

/* Sets up the layer B descriptor and calls render_scroll_tile_rows to draw the layer B tile rows. */
void render_scroll_layer_b(uint32_t *p_row_count, uint32_t *p_scroll_word, uint32_t *p_tile_value, uint32_t *p_data_address)
{
	uint8_t flags = 0, tile_index = 0;
	uint32_t a3 = 0, source_index = 0, tile_base = 0, tile_ram_address = 0;

	tile_base = unk_10603E;
	tile_ram_address = unk_106062;
	source_index = unk_10607A;
	a3 = unk_106086;
	r51 = a3;
	*p_data_address = 0x1060BDu;
	r79 = unk_106008 >> 4;
	r70 = (r70 & ~0xFFu) | unk_1060B9;
	r74 = 0u;
	*p_row_count = (uint8_t)(unk_106010 >> 8u);
	tile_index = unk_106081;
	flags = (uint8_t)r79;
	a3 = (a3 & ~0xFFFFu) | (r51 & 0xFFFFu);
	render_scroll_tile_rows(tile_index, flags, tile_base, tile_ram_address, source_index, a3, p_row_count, p_scroll_word, p_tile_value, p_data_address);
}

/* Renders a block of tile rows into tile RAM by copying tile data from a source table row by row or
   filling them with blank entries, wrapping at each row boundary. */
void render_scroll_tile_rows(uint8_t tile_index, uint8_t flags, uint32_t tile_base, uint32_t tile_ram_address, uint32_t source_index, uint32_t source_end, uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_tile_value, uint32_t *p_source_address)
{
	uint32_t count = *p_count;
	uint32_t source_address = *p_source_address;
	uint16_t d4 = 0;
	uint32_t a4 = 0, count_2 = 0;
	uint8_t t6 = 0;
	uint16_t t1 = 0, t2 = 0, t5 = 0, t7 = 0;
	uint32_t t3 = 0, t4 = 0;

	a4 = (tile_ram_address & ~0x7Fu) + 0x80u;
	r52 = a4;
	if ((mem_read8(source_address) & 1u) == 0u)
	{
		count_2 = 0xFu;
		if ((int32_t)count_2 < 0)
			r76 = count_2;
		else
		{
			do
			{
				count = 3u;
				do
				{
					tile_ram_address = write_tile_data_entry(tile_ram_address);
					t1 = count - 1u;
					count = t1;
				} while (t1 != 0xFFFFu);
				a4 = (a4 & ~0xFFFFu) | (r52 & 0xFFFFu);
				tile_ram_address = wrap_address_past_limit(tile_ram_address, a4);
				t2 = count_2 - 1u;
				count_2 = t2;
			} while (t2 != 0xFFFFu);
			r74 = count;
			r76 = count_2;
		}
	}
	else
	{
		count = (uint16_t)((count | (r74 & 0xFF00u)) << 6);
		d4 = (uint16_t)(count << 1);
		count = (uint16_t)(count - 8u);
		if ((flags & 4u) != 0u && (tile_index & 0x80u) != 0u)
			count = (uint16_t)(count - d4);
		tile_index &= 0x7Fu;
		if ((flags & 2u) != 0u)
			count = (uint16_t)(count << 1);
		count = (int16_t)count;
		r74 = count;
		unk_1060BE = count;
		count_2 = 0xFu;
		while (source_index <= source_end)
		{
			read_tile_scroll_data(tile_index, flags, tile_base, source_index, p_tile_value, &source_address);
			count = 3u;
			do
			{
				t3 = tile_ram_address;
				tile_ram_address++;
				mem_write8(t3, mem_read8(source_address));
				source_address++;
				t4 = tile_ram_address;
				tile_ram_address++;
				mem_write8(t4, mem_read8(source_address));
				t5 = count - 1u;
				count = t5;
				r74 = count;
				source_address++;
			} while (t5 != 0xFFFFu);
			a4 = (a4 & ~0xFFFFu) | (r52 & 0xFFFFu);
			tile_ram_address = wrap_address_past_limit(tile_ram_address, a4);
			source_index++;
			if ((flags & 2u) != 0u)
				source_index++;
			t6 = r70;
			r70 = (uint8_t)(t6 - 1u);
			if (t6 == 1u)
			{
				count = unk_1060BE;
				r74 = count;
				source_index += count;
				r70 = 8u;
			}
			t7 = count_2 - 1u;
			count_2 = t7;
			if (t7 != 0xFFFFu)
				continue;
			r76 = count_2;
			*p_count = count;
			*p_count_2 = count_2;
			*p_source_address = source_address;
			return;
		}
		if ((int32_t)count_2 < 0)
			r76 = count_2;
		else
		{
			do
			{
				count = 3u;
				do
				{
					tile_ram_address = write_tile_data_entry(tile_ram_address);
					t1 = count - 1u;
					count = t1;
				} while (t1 != 0xFFFFu);
				a4 = (a4 & ~0xFFFFu) | (r52 & 0xFFFFu);
				tile_ram_address = wrap_address_past_limit(tile_ram_address, a4);
				t2 = count_2 - 1u;
				count_2 = t2;
			} while (t2 != 0xFFFFu);
			r74 = count;
			r76 = count_2;
		}
	}
	*p_count = count;
	*p_count_2 = count_2;
	*p_source_address = source_address;
}

/* Wraps a tile address back by 128 when it reaches or passes the limit. */
uint32_t wrap_address_past_limit(uint32_t address, uint32_t limit)
{
	if (limit <= address)
		address -= 0x80u;
	return address;
}

/* Writes two bytes at a tile address, using special values when the tile RAM is in a particular mode. */
uint32_t write_tile_data_entry(uint32_t tile_address)
{
	if (unk_104300 != 5u || tile_address < TILE_RAM + 0x2000u)
	{
		mem_write8(tile_address, 0u);
		tile_address++;
		mem_write8(tile_address, 0x10u);
		tile_address++;
		return tile_address;
	}
	mem_write8(tile_address, 5u);
	tile_address++;
	mem_write8(tile_address, 0x61u);
	tile_address++;
	return tile_address;
}

/* Builds the scroll layer's tile map, copying three metatile attribute bytes per map entry and clearing
   the tile RAM block when the layer is disabled or its count reaches zero. */
void build_scroll_tile_map(uint32_t *p_count, uint32_t *p_scroll_word, uint32_t *p_byte_offset, uint32_t *p_layer_flags, uint32_t *p_tile_ram_pointer, uint32_t *p_wrap_offset)
{
	uint32_t layer_flags = *p_layer_flags;
	uint8_t d1 = 0, d2 = 0;
	uint32_t a1 = 0, a2 = 0, a3 = 0, a4 = 0, base_address = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0, t3 = 0;

	a2 = unk_10606E;
	a3 = unk_106082;
	d1 = unk_10607E;
	d2 = unk_1060B6;
	*p_tile_ram_pointer = unk_1060BA_ADDRESS;
	layer_flags = (layer_flags & ~0xFFu) | unk_1060F6;
	a1 = unk_106066;
	a4 = unk_107000_ADDRESS;
	r52 = unk_107000_ADDRESS;
	if ((unk_1060BA & 1u) == 0u)
	{
		layer_flags = (layer_flags & ~0xFFu) | 0x1Eu;
		r51 = a3;
		r70 = d2;
		r82 = layer_flags;
		clear_tile_ram_block(a4, p_count, &a1, p_wrap_offset);
	}
	else
	{
		if ((uint8_t)layer_flags != 0u)
		{
			r82 = layer_flags;
			clear_tile_ram_block(a4, p_count, &a1, p_wrap_offset);
		}
		base_address = metatile_attributes_05e1da_ADDRESS;
		*p_scroll_word = compute_scroll_byte(d1, *p_scroll_word);
		r76 = *p_scroll_word;
		for (;;)
		{
			if (a3 < a2)
			{
				layer_flags = (layer_flags & ~0xFFu) | d2;
				if (d2 != 0u)
				{
					r51 = a3;
					r70 = d2;
					r82 = layer_flags;
					clear_tile_ram_block(a4, p_count, &a1, p_wrap_offset);
					break;
				}
				r51 = a3;
				r70 = d2;
				r82 = layer_flags;
				break;
			}
			compute_sprite_offset_from_map(d1, base_address, a2, p_byte_offset, &layer_flags, p_tile_ram_pointer);
			do
			{
				*p_count = 3u;
				do
				{
					layer_flags = (layer_flags & ~0xFFu) | mem_read8(*p_tile_ram_pointer);
					mem_write8(a1, layer_flags);
					t1 = *p_count - 1u;
					*p_count = t1;
					r74 = *p_count;
					(*p_tile_ram_pointer)++;
					a1++;
				} while (t1 != 0xFFFFu);
				a4 = (a4 & ~0xFFFFu) | (r52 & 0xFFFFu);
				wrap_tile_address_range(a4, &a1, p_wrap_offset);
				t2 = d2;
				d2 = (uint8_t)(t2 - 1u);
				if (t2 == 1u)
				{
					r51 = a3;
					r70 = d2;
					r82 = layer_flags;
					*p_layer_flags = (*p_layer_flags & 0xFFFF0000u) | (layer_flags & 0xFFFFu);
					return;
				}
				t3 = r76 - 1u;
				r76 = t3;
			} while (t3 != 0xFFFFu);
			d1 = 0u;
			*p_scroll_word = 3u;
			r76 = 3u;
			a2 += 0x10u;
		}
	}
	*p_layer_flags = (*p_layer_flags & 0xFFFF0000u) | (layer_flags & 0xFFFFu);
}

/* Advances a tile address by 60 and wraps it back by a page when it reaches the limit, storing the
   offset. */
void wrap_tile_address_range(uint32_t limit, uint32_t *p_tile_address, uint32_t *p_offset)
{
	*p_tile_address += 0x3Cu;
	if (*p_tile_address < limit)
	{
		return;
	}
	*p_offset = *p_tile_address - limit;
	*p_tile_address = limit - 0x800u + *p_offset;
}

/* Fills a block of tile RAM with zeros in pages of three, advancing through the tile map and counting
   down the page counter. */
void clear_tile_ram_block(uint32_t tile_address, uint32_t *p_count, uint32_t *p_tile_ram_pointer, uint32_t *p_wrap_offset)
{
	uint32_t count = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0;

	do
	{
		count = 3u;
		do
		{
			mem_write8(*p_tile_ram_pointer, 0u);
			t1 = count - 1u;
			count = t1;
			(*p_tile_ram_pointer)++;
		} while (t1 != 0xFFFFu);
		tile_address = (tile_address & ~0xFFFFu) | (r52 & 0xFFFFu);
		wrap_tile_address_range(tile_address, p_tile_ram_pointer, p_wrap_offset);
		t2 = r82;
		r82 = (uint8_t)(t2 - 1u);
	} while (t2 != 1u);
	r74 = count;
	*p_count = count;
}

/* Fills sprite tile RAM for up to sixteen map entries, copying three attribute bytes per entry from the
   metatile table, or clearing the area when the map flag is off. */
void fill_sprite_tiles_from_map(uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_tile_attributes, uint32_t *p_colour, uint32_t *p_map_entry, uint32_t *p_metatile_table)
{
	uint32_t colour = *p_colour;
	uint8_t d1 = 0, d2 = 0;
	uint16_t d4_2 = 0;
	uint32_t a1 = 0, a2 = 0, a3 = 0, a4 = 0, base_address = 0, count = 0, count_2 = 0, d4 = 0;
	uint8_t t4 = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t5 = 0;

	a2 = unk_106076;
	a3 = unk_106082;
	d1 = unk_106080;
	d2 = unk_1060B8;
	*p_tile_attributes = (*p_tile_attributes & ~0xFFu) | unk_106008;
	r79 = *p_tile_attributes;
	count = unk_10600C;
	*p_metatile_table = unk_1060BC_ADDRESS;
	a1 = unk_10606A;
	d4 = (a1 & ~0x3Fu) + 0x40u;
	a4 = d4;
	r52 = a4;
	unk_1060E2 = d4;
	if ((unk_1060BC & 1u) == 0u)
	{
		count_2 = 0xFu;
		if ((int32_t)count_2 < 0)
		{
			r51 = a3;
			r70 = d2;
			r74 = count;
			r76 = count_2;
		}
		else
		{
			do
			{
				count = 3u;
				do
				{
					mem_write8(a1, 0u);
					t1 = count - 1u;
					count = t1;
					a1++;
				} while (t1 != 0xFFFFu);
				a4 = (a4 & ~0xFFFFu) | (r52 & 0xFFFFu);
				a1 = wrap_address_by_sixty_four(a1, a4);
				t2 = count_2 - 1u;
				count_2 = t2;
			} while (t2 != 0xFFFFu);
			r51 = a3;
			r70 = d2;
			r74 = count;
			r76 = count_2;
		}
	}
	else
	{
		count = (uint16_t)(count << 6);
		d4_2 = (uint16_t)(count << 1);
		count = (uint16_t)(count - 8u);
		if ((*p_tile_attributes & 4u) != 0u && (d1 & 0x80u) != 0u)
			count = (uint16_t)(count - d4_2);
		d1 &= 0x7Fu;
		count = (int16_t)(count << 1);
		unk_1060BE = count;
		base_address = metatile_attributes_05e1da_ADDRESS;
		count_2 = 0xFu;
		while (a2 <= a3)
		{
			compute_sprite_offset_from_map(d1, base_address, a2, p_tile_attributes, &colour, p_map_entry);
			count = 3u;
			do
			{
				colour = (colour & ~0xFFu) | mem_read8(*p_map_entry);
				r82 = colour;
				mem_write8(a1, colour);
				t3 = count - 1u;
				count = t3;
				(*p_map_entry)++;
				a1++;
			} while (t3 != 0xFFFFu);
			a4 = (a4 & ~0xFFFFu) | (r52 & 0xFFFFu);
			a1 = wrap_address_by_sixty_four(a1, a4);
			t4 = d2;
			d2 = (uint8_t)(t4 - 1u);
			a2 += 2u;
			if (t4 == 1u)
			{
				count = unk_1060BE;
				a2 += count;
				d2 = 8u;
			}
			t5 = count_2 - 1u;
			count_2 = t5;
			if (t5 != 0xFFFFu)
				continue;
			r51 = a3;
			r70 = d2;
			r74 = count;
			r76 = count_2;
			*p_count = count;
			*p_count_2 = count_2;
			*p_colour = (*p_colour & 0xFFFF0000u) | (colour & 0xFFFFu);
			return;
		}
		if ((int32_t)count_2 < 0)
		{
			r51 = a3;
			r70 = d2;
			r74 = count;
			r76 = count_2;
		}
		else
		{
			do
			{
				count = 3u;
				do
				{
					mem_write8(a1, 0u);
					t1 = count - 1u;
					count = t1;
					a1++;
				} while (t1 != 0xFFFFu);
				a4 = (a4 & ~0xFFFFu) | (r52 & 0xFFFFu);
				a1 = wrap_address_by_sixty_four(a1, a4);
				t2 = count_2 - 1u;
				count_2 = t2;
			} while (t2 != 0xFFFFu);
			r51 = a3;
			r70 = d2;
			r74 = count;
			r76 = count_2;
		}
	}
	*p_count = count;
	*p_count_2 = count_2;
	*p_colour = (*p_colour & 0xFFFF0000u) | (colour & 0xFFFFu);
}

/* Wraps an address back by 64 when it reaches or passes the limit. */
uint32_t wrap_address_by_sixty_four(uint32_t address, uint32_t limit)
{
	if (limit <= address)
		address -= 0x40u;
	return address;
}

/* Extracts a 7-bit value from a map word, scales an index by four, and combines them into a tile RAM
   offset and address. */
void compute_sprite_offset_from_map(uint8_t index, uint32_t base_address, uint32_t map_entry, uint32_t *p_byte_offset, uint32_t *p_combined_result, uint32_t *p_final_address)
{
	uint16_t combined_result = 0;
	uint32_t byte_offset = 0;

	byte_offset = index;
	byte_offset = (uint8_t)(byte_offset << 2);
	combined_result = (uint16_t)(((mem_read16(map_entry) >> 5) & 0x7F0u) + byte_offset);
	*p_final_address = base_address + combined_result;
	r79 = byte_offset;
	*p_byte_offset = byte_offset;
	*p_combined_result = (*p_combined_result & 0xFFFF0000u) | combined_result;
}

/* Renders the normal scroll layer and dispatches the layer render for the normal layer. */
void render_normal_layer(uint32_t *p_tile_index, uint32_t *p_x_position, uint32_t *p_row_count, uint32_t *p_scroll_word, uint32_t *p_sprite_flags, uint32_t *p_tile_value, uint32_t *p_data_address)
{
	uint32_t ignored = 0;

	render_scroll_layer_normal(p_tile_index, p_x_position, p_row_count, p_scroll_word, p_sprite_flags, p_tile_value, p_data_address);
	dispatch_layer_render_normal(&ignored, p_tile_index, p_x_position, p_row_count, p_scroll_word, p_sprite_flags, p_tile_value, p_data_address);
}

/* Renders the flipped scroll layer and dispatches the layer render for the flipped layer. */
void render_flipped_layer(uint32_t *p_tile_index, uint32_t *p_x_position, uint32_t *p_row_count, uint32_t *p_scroll_word, uint32_t *p_sprite_flags, uint32_t *p_tile_value, uint32_t *p_data_address)
{
	uint32_t ignored = 0;

	render_scroll_layer_flipped(p_tile_index, p_x_position, p_row_count, p_scroll_word, p_sprite_flags, p_tile_value, p_data_address);
	dispatch_layer_render_flipped(&ignored, p_tile_index, p_x_position, p_row_count, p_scroll_word, p_sprite_flags, p_tile_value, p_data_address);
}

/* Runs the layer C scroll layer handler with its handler record and speed flags. */
void run_layer_c_handler(void)
{
	uint32_t handler_object = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, speed_flags = 0;

	handler_object = handler_records_04f352_ADDRESS;
	speed_flags = unk_106008 & 0x7Fu;
	run_scroll_layer_handler(handler_object, &ignored, &ignored_2, &ignored_3, &speed_flags, &ignored_4, &ignored_5, &ignored_6);
}

/* Runs a sprite-scroll layer handler with the sprite flag set and returns the updated speed flags. */
void run_sprite_scroll_handler(uint32_t *p_scroll_base, uint32_t *p_speed_flags, uint32_t *p_extra_flags, uint32_t *p_handler_type, uint32_t *p_scroll_state)
{
	uint32_t handler_object = 0, ignored = 0, ignored_2 = 0, speed_flags = 0;

	handler_object = 0x4F38Au;
	speed_flags = (unk_106008 >> 4) | 0x80u;
	run_scroll_layer_handler(handler_object, p_scroll_base, &ignored, &ignored_2, &speed_flags, p_extra_flags, p_handler_type, p_scroll_state);
	*p_speed_flags = (*p_speed_flags & 0xFFFF0000u) | (speed_flags & 0xFFFFu);
}

/* Merges the layer flags with the current scroll word and tile base, then calls render_scroll_layer for
   the normal scroll layer. */
void render_scroll_layer_normal(uint32_t *p_scroll_word, uint32_t *p_row_count, uint32_t *p_tile_value, uint32_t *p_layer_flags, uint32_t *p_tile_base, uint32_t *p_data_address, uint32_t *p_wrap_offset)
{
	uint32_t layer_flags = *p_layer_flags;
	uint32_t tile_base = *p_tile_base;
	uint32_t layer_handler = 0;

	layer_handler = handler_records_04f352_ADDRESS;
	layer_flags = (layer_flags & ~0xFFu) | unk_106008;
	layer_flags = layer_flags & ~0xF0u;
	tile_base |= unk_106009;
	tile_base = tile_base & ~0xFCu;
	tile_base = (tile_base & ~0xFFu) | (uint8_t)(tile_base << 4);
	layer_flags = layer_flags | (uint8_t)tile_base;
	r82 = tile_base;
	*p_layer_flags = layer_flags;
	*p_tile_base = tile_base;
	render_scroll_layer(layer_handler, p_scroll_word, p_row_count, p_tile_value, p_layer_flags, p_tile_base, p_data_address, p_wrap_offset);
}

/* Unused: empty function, nothing calls it. */
void unreached_04f270(void)
{
}

/* Merges the layer flags with the current scroll word and tile base using flipped bit manipulation, then
   calls render_scroll_layer for the flipped scroll layer. */
void render_scroll_layer_flipped(uint32_t *p_scroll_word, uint32_t *p_row_count, uint32_t *p_tile_value, uint32_t *p_layer_flags, uint32_t *p_tile_base, uint32_t *p_data_address, uint32_t *p_wrap_offset)
{
	uint32_t layer_flags = *p_layer_flags;
	uint32_t tile_base = *p_tile_base;
	uint32_t layer_handler = 0;

	layer_handler = 0x4F38Au;
	layer_flags = (layer_flags & ~0xFFu) | unk_106008;
	layer_flags = (layer_flags & ~0xFFu) | ((uint8_t)layer_flags >> 4);
	layer_flags = layer_flags | 0x80u;
	tile_base = (tile_base & ~0xFFu) | unk_106009;
	tile_base = tile_base & ~0xF3u;
	tile_base = (tile_base & ~0xFFu) | (uint8_t)(tile_base << 2);
	layer_flags = layer_flags | (uint8_t)tile_base;
	r82 = tile_base;
	*p_layer_flags = layer_flags;
	*p_tile_base = tile_base;
	render_scroll_layer(layer_handler, p_scroll_word, p_row_count, p_tile_value, p_layer_flags, p_tile_base, p_data_address, p_wrap_offset);
}

/* Renders a scroll layer by comparing the current and target scroll positions, then dispatching to the
   appropriate scroll render or update routine based on the layer state. */
void render_scroll_layer(uint32_t layer_handler, uint32_t *p_scroll_word, uint32_t *p_row_count, uint32_t *p_tile_value, uint32_t *p_layer_flags, uint32_t *p_tile_base, uint32_t *p_data_address, uint32_t *p_wrap_offset)
{
	uint32_t scroll_word = *p_scroll_word;
	uint32_t layer_flags = *p_layer_flags;
	uint8_t d0_2 = 0;
	uint16_t d0 = 0, d1 = 0;
	uint32_t a3 = 0;

	d0 = mem_read16(mem_read32(layer_handler + 8u));
	d1 = mem_read16(mem_read32(layer_handler + 4u));
	scroll_word = (scroll_word & ~0xFFFFu) | d1;
	if (d1 == d0 || d1 >> 5 == d0 >> 5)
	{
		if ((layer_flags & 0x10u) != 0u)
			scroll_word = (scroll_word & ~0xFFFFu) | (uint16_t)~scroll_word;
		scroll_word = (scroll_word & ~0xFFFFu) | ((uint16_t)scroll_word >> 3);
		scroll_word = scroll_word & ~0xFFFCu;
		d0_2 = mem_read8(mem_read32(layer_handler + 0xCu));
		if ((uint8_t)scroll_word != d0_2)
		{
			r70 = scroll_word;
			clear_scroll_render_state();
		}
		else
		{
			a3 = TABLE32(code_table_04f2fe, (uint32_t)(int16_t)((uint32_t)(int8_t)d0_2 << 2));
			r51 = a3;
			switch (a3)
			{
			case dispatch_scroll_render_if_enabled_ADDRESS:
				r70 = scroll_word;
				dispatch_scroll_render_if_enabled((uint8_t)layer_flags, layer_handler, p_row_count, p_tile_value, p_tile_base, p_data_address, p_wrap_offset);
				break;
			case dispatch_scroll_render_if_disabled_ADDRESS:
				r70 = scroll_word;
				dispatch_scroll_render_if_disabled((uint8_t)layer_flags, layer_handler, p_row_count, p_tile_value, p_tile_base, p_data_address, p_wrap_offset);
				break;
			case dispatch_scroll_handler_ADDRESS:
				r70 = scroll_word;
				dispatch_scroll_handler(layer_handler, p_row_count, p_tile_value, &layer_flags, p_tile_base, p_data_address, p_wrap_offset);
				break;
			case clear_scroll_render_state_ADDRESS:
				r70 = scroll_word;
				clear_scroll_render_state();
				break;
			}
		}
	}
	else
		run_scroll_layer_handler(layer_handler, &scroll_word, p_row_count, p_tile_value, &layer_flags, p_tile_base, p_data_address, p_wrap_offset);
	*p_scroll_word = scroll_word;
	*p_layer_flags = layer_flags;
}

/* Runs one scroll layer handler, blitting sprite rows when the flag is set and dispatching to the
   layer's scroll or sprite-scroll update routine. */
void run_scroll_layer_handler(uint32_t handler_object, uint32_t *p_scroll_base, uint32_t *p_scroll_accumulator, uint32_t *p_column_offset, uint32_t *p_speed_flags, uint32_t *p_extra_flags, uint32_t *p_handler_type, uint32_t *p_scroll_state)
{
	uint32_t scroll_accumulator = *p_scroll_accumulator;
	uint8_t speed_flags = (uint8_t)*p_speed_flags;
	uint32_t a5 = 0, d5 = 0, scroll_accumulator_2 = 0;
	uint32_t stack = 0;

	mem_write8(mem_read32(handler_object + 0xCu), 0u);
	if ((speed_flags & 4u) != 0u)
		blit_sprite_row_strip(speed_flags, handler_object, &scroll_accumulator, p_column_offset);
	stack = handler_object;
	a5 = mem_read32(handler_object + 0x10u);
	*p_scroll_state = mem_read32(handler_object + 0x24u);
	scroll_accumulator_2 = mem_read32(*p_scroll_state);
	switch (a5)
	{
	case update_scroll_layer_one_ADDRESS:
		update_scroll_layer_one(scroll_accumulator_2, p_scroll_base, &d5, p_extra_flags);
		break;
	case update_scroll_layer_two_ADDRESS:
		update_scroll_layer_two(scroll_accumulator_2, p_scroll_base, &d5, p_extra_flags);
		break;
	}
	*p_handler_type = mem_read32(stack + 0x14u);
	switch (*p_handler_type)
	{
	case accumulate_layer_a_sprite_scroll_ADDRESS:
		scroll_accumulator = accumulate_layer_a_sprite_scroll(scroll_accumulator);
		break;
	case accumulate_layer_b_sprite_scroll_ADDRESS:
		scroll_accumulator = accumulate_layer_b_sprite_scroll(scroll_accumulator);
		break;
	}
	*p_scroll_accumulator = scroll_accumulator;
	*p_speed_flags = (*p_speed_flags & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

/* Renders the scroll layer through the handler record when the enable flag is clear, then increments the
   step counter. */
void dispatch_scroll_render_if_enabled(uint8_t flags, uint32_t handler_record, uint32_t *p_row_count, uint32_t *p_scroll_word, uint32_t *p_tile_value, uint32_t *p_tile_base, uint32_t *p_data_address)
{
	uint32_t a2 = 0;
	uint32_t stack = 0;
	uint32_t jump_target = 0;

	if ((flags & 0x80u) == 0u)
	{
		stack = handler_record;
		jump_target = mem_read32(handler_record + 0x18u);
		switch (jump_target)
		{
		case draw_scroll_layer_rows_ADDRESS:
			draw_scroll_layer_rows(p_row_count, p_scroll_word, p_tile_value, p_tile_base, p_data_address);
			break;
		case render_scroll_layer_c_ADDRESS:
			render_scroll_layer_c(p_row_count, p_scroll_word, p_tile_value, p_tile_base, p_data_address);
			break;
		}
		handler_record = stack;
	}
	a2 = mem_read32(handler_record + 0xCu);
	mem_write8(a2, mem_read8(a2) + 1u);
	clear_scroll_render_state();
}

/* Renders the scroll layer through the handler record when the enable flag is set, then increments the
   step counter. */
void dispatch_scroll_render_if_disabled(uint8_t flags, uint32_t handler_record, uint32_t *p_row_count, uint32_t *p_scroll_word, uint32_t *p_tile_value, uint32_t *p_tile_base, uint32_t *p_data_address)
{
	uint32_t a2 = 0;
	uint32_t stack = 0;
	uint32_t jump_target = 0;

	if ((flags & 0x80u) != 0u)
	{
		stack = handler_record;
		jump_target = mem_read32(handler_record + 0x18u);
		switch (jump_target)
		{
		case draw_scroll_layer_rows_ADDRESS:
			draw_scroll_layer_rows(p_row_count, p_scroll_word, p_tile_value, p_tile_base, p_data_address);
			break;
		case render_scroll_layer_c_ADDRESS:
			render_scroll_layer_c(p_row_count, p_scroll_word, p_tile_value, p_tile_base, p_data_address);
			break;
		}
		handler_record = stack;
	}
	a2 = mem_read32(handler_record + 0xCu);
	mem_write8(a2, mem_read8(a2) + 1u);
	clear_scroll_render_state();
}

/* Dispatches a scroll layer handler to build_scroll_tile_map or reset_unused_state, then advances the
   handler's step counter. */
void dispatch_scroll_handler(uint32_t handler_record, uint32_t *p_count, uint32_t *p_scroll_word, uint32_t *p_byte_offset, uint32_t *p_layer_flags, uint32_t *p_tile_ram_pointer, uint32_t *p_wrap_offset)
{
	uint32_t layer_flags = *p_layer_flags;
	uint32_t a2 = 0;
	uint32_t stack = 0;
	uint32_t jump_target = 0;

	if ((*p_byte_offset & 0x80u) != 0u)
	{
		mem_write8(mem_read32(handler_record + 0xCu), 2u);
		return;
	}
	stack = handler_record;
	jump_target = mem_read32(handler_record + 0x1Cu);
	switch (jump_target)
	{
	case build_scroll_tile_map_ADDRESS:
		build_scroll_tile_map(p_count, p_scroll_word, p_byte_offset, &layer_flags, p_tile_ram_pointer, p_wrap_offset);
		break;
	case reset_unused_state_ADDRESS:
		reset_unused_state();
		break;
	}
	a2 = mem_read32(stack + 0xCu);
	mem_write8(a2, mem_read8(a2) + 1u);
	clear_scroll_render_state();
	*p_layer_flags = (*p_layer_flags & 0xFFFF0000u) | (layer_flags & 0xFFFFu);
}

/* Empty function; clears or initializes unused state. */
void clear_scroll_render_state(void)
{
}

/* Copies rows of sprite pixels from a source buffer into sprite RAM, advancing the row pointer and
   column offset, and resets the source pointer when a terminator row is found. */
void blit_sprite_row_strip(uint8_t flags, uint32_t sprite_data, uint32_t *p_rows_remaining, uint32_t *p_column_offset)
{
	uint32_t negative = 0;
	uint16_t a4 = 0, count = 0, d2 = 0;
	uint32_t a3 = 0, a5 = 0, a6 = 0, count_2 = 0, d0 = 0, d3 = 0, d4 = 0, d6 = 0, d7 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0, t3 = 0;

	for (;;)
	{
		d3 = mem_read8(mem_read32(sprite_data + 0x28u));
		d2 = mem_read16(mem_read32(sprite_data + 4u)) >> 5;
		d4 = d2;
		d2 = d2 >> 3;
		d6 = (d2 & 1u) * d3;
		a5 = mem_read32(mem_read32(sprite_data + 0x2Cu)) + d2 * d3;
		a6 = mem_read32(sprite_data + 0x30u);
		a4 = (uint16_t)(0x106046u + d6);
		d6 = d6 << 6;
		d4 &= 7u;
		if ((flags & 2u) != 0u)
		{
			d6 = d6 << 1;
			d4 = d4 << 1;
		}
		a6 = a6 + d4 + d6;
		count_2 = d3;
		r84 = count_2;
		count_2 = (uint16_t)(count_2 - 1u);
		for (;;)
		{
			t1 = mem_read8(a5);
			negative = t1 >> 7;
			d7 = t1;
			a5++;
			if (t1 != 0u)
			{
				if (negative)
					break;
				d0 = 8u;
				d7 = (d7 - 1u) << 6;
				if ((flags & 2u) != 0u)
				{
					d7 = d7 << 1;
					d0 = d0 << 1;
				}
				count = 7u;
				a3 = mem_read32(mem_read32(sprite_data + 0x34u)) + d4 + d7;
				do
				{
					if ((flags & 2u) != 0u)
						mem_write16(a6, mem_read16(a3));
					else
						mem_write8(a6, mem_read8(a3));
					a3 += d0;
					a6 += d0;
					t2 = count - 1u;
					count = t2;
				} while (t2 != 0xFFFFu);
			}
			t3 = count_2 - 1u;
			count_2 = t3;
			a4++;
			if (t3 == 0xFFFFu)
			{
				r52 = a4;
				reset_unused_state();
				*p_rows_remaining = d3;
				*p_column_offset = d4;
				return;
			}
		}
		mem_write16(mem_read32(sprite_data + 4u), 0u);
	}
}

/* Empty function; resets unused state variables. */
void reset_unused_state(void)
{
}

/* Sets the background layer's scroll flags from the global state and calls the layer render state
   preparation to draw the background. */
void render_background_layer(uint32_t *p_scroll_word, uint32_t *p_tile_value, uint32_t *p_layer_flags, uint32_t *p_tile_base)
{
	uint32_t layer_flags = *p_layer_flags;
	uint32_t handler_record = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	handler_record = handler_records_04f55e_ADDRESS;
	layer_flags = (layer_flags & ~0xFFu) | unk_106008;
	layer_flags = layer_flags & ~0x80u;
	*p_layer_flags = layer_flags;
	prepare_layer_render_state(handler_record, &ignored, &ignored_2, p_scroll_word, p_tile_value, p_layer_flags, p_tile_base, &ignored_3, &ignored_4);
}

/* Sets the render flags from the current scroll state and calls prepare_layer_render_state for the layer
   at the fixed handler record. */
void render_layer_with_flags(uint32_t *p_tile_index, uint32_t *p_x_position, uint32_t *p_y_offset, uint32_t *p_scroll_word, uint32_t *p_sprite_flags, uint32_t *p_scroll_flags, uint32_t *p_tile_value, uint32_t *p_data_address)
{
	uint32_t sprite_flags = *p_sprite_flags;
	uint32_t handler_record = 0;

	handler_record = 0x4F586u;
	sprite_flags = (sprite_flags & ~0xFFu) | unk_106008;
	sprite_flags = (sprite_flags & ~0xFFu) | ((uint8_t)sprite_flags >> 4);
	sprite_flags = sprite_flags | 0x80u;
	*p_sprite_flags = sprite_flags;
	prepare_layer_render_state(handler_record, p_tile_index, p_x_position, p_y_offset, p_scroll_word, p_sprite_flags, p_scroll_flags, p_tile_value, p_data_address);
}

/* Merges the current scroll word into the sprite flags and calls dispatch_layer_render for the normal
   layer render. */
void dispatch_layer_render_normal(uint32_t *p_tile_index, uint32_t *p_x_position, uint32_t *p_row_count, uint32_t *p_scroll_word, uint32_t *p_sprite_flags, uint32_t *p_tile_value, uint32_t *p_data_address, uint32_t *p_metatile_table)
{
	uint32_t sprite_flags = *p_sprite_flags;
	uint32_t handler_record = 0;

	r49 = handler_records_04f55e_ADDRESS;
	sprite_flags = (sprite_flags & ~0xFFu) | unk_106008;
	r79 = sprite_flags & 0x7Fu;
	handler_record = handler_records_04f55e_ADDRESS;
	*p_sprite_flags = sprite_flags;
	dispatch_layer_render(handler_record, p_tile_index, p_x_position, p_row_count, p_scroll_word, p_sprite_flags, p_tile_value, p_data_address, p_metatile_table);
}

/* Unused: Empty function that nothing calls. */
void unreached_04f49c(void)
{
}

/* Merges the current scroll word into the sprite flags with flipped bit manipulation and calls
   dispatch_layer_render for the flipped layer render. */
void dispatch_layer_render_flipped(uint32_t *p_tile_index, uint32_t *p_x_position, uint32_t *p_row_count, uint32_t *p_scroll_word, uint32_t *p_sprite_flags, uint32_t *p_tile_value, uint32_t *p_data_address, uint32_t *p_metatile_table)
{
	uint32_t sprite_flags = *p_sprite_flags;
	uint32_t handler_record = 0;

	r49 = 0x4F586u;
	sprite_flags = (sprite_flags & ~0xFFu) | unk_106008;
	sprite_flags = (sprite_flags & ~0xFFu) | ((uint8_t)sprite_flags >> 4);
	r79 = (uint8_t)(sprite_flags | 0x80u);
	handler_record = 0x4F586u;
	*p_sprite_flags = sprite_flags;
	dispatch_layer_render(handler_record, p_tile_index, p_x_position, p_row_count, p_scroll_word, p_sprite_flags, p_tile_value, p_data_address, p_metatile_table);
}

/* Reads the handler record's page byte and row counters, compares them to decide when to re-render, then
   dispatches the scroll or sprite layer render through the code table. */
void dispatch_layer_render(uint32_t handler_record, uint32_t *p_tile_index, uint32_t *p_x_position, uint32_t *p_row_count, uint32_t *p_scroll_word, uint32_t *p_sprite_flags, uint32_t *p_tile_value, uint32_t *p_data_address, uint32_t *p_metatile_table)
{
	uint32_t tile_index = *p_tile_index;
	uint16_t d1 = 0;
	uint32_t a2 = 0, a3 = 0;

	a2 = mem_read32(handler_record + 0xCu);
	tile_index = IN_PAGE(tile_index, mem_read8(a2));
	if ((uint8_t)tile_index != 1u)
	{
		if (mem_read32(mem_read32(handler_record)) == 0u)
		{
			a2 = mem_read32(handler_record + 0xCu);
			mem_write8(a2, 2u);
			r50 = a2;
			r64 = tile_index;
			*p_tile_index = tile_index;
			return;
		}
		tile_index = mem_read16(mem_read32(handler_record + 8u));
		d1 = mem_read16(mem_read32(handler_record + 4u));
		r67 = d1;
		if (d1 != tile_index)
		{
			tile_index = tile_index >> 3;
			d1 = d1 >> 3;
			r67 = d1;
			if (d1 != tile_index)
			{
				*p_sprite_flags = (*p_sprite_flags & ~0xFFu) | (r79 & 0xFFu);
				*p_tile_index = tile_index;
				prepare_layer_render_state(handler_record, p_tile_index, p_x_position, p_row_count, p_scroll_word, p_sprite_flags, p_tile_value, p_data_address, p_metatile_table);
				return;
			}
		}
		a2 = mem_read32(handler_record + 0xCu);
		tile_index = IN_PAGE(tile_index, mem_read8(a2));
	}
	tile_index = (uint16_t)(int8_t)tile_index;
	tile_index = (uint16_t)(tile_index << 2);
	a3 = TABLE32(code_table_04f51c, (uint32_t)(int16_t)tile_index);
	switch (a3)
	{
	case dispatch_scroll_render_ADDRESS:
		r64 = tile_index;
		r65 = tile_index;
		dispatch_scroll_render(handler_record, p_row_count, p_scroll_word, p_tile_value, p_data_address);
		*p_tile_index = tile_index;
		return;
	case run_sprite_layer_handler_ADDRESS:
		r51 = a3;
		r64 = tile_index;
		r65 = tile_index;
		run_sprite_layer_handler(handler_record, p_row_count, p_scroll_word, p_sprite_flags, p_tile_value, p_data_address, p_metatile_table);
		*p_tile_index = tile_index;
		return;
	case clear_unused_flags_ADDRESS:
		r50 = a2;
		r51 = a3;
		r64 = tile_index;
		r65 = tile_index;
		clear_unused_flags();
		*p_tile_index = tile_index;
		return;
	}
}

/* Computes the background scroll, wide sprite scroll, and dispatches the layer render for the handler
   record. */
void prepare_layer_render_state(uint32_t handler_record, uint32_t *p_tile_index, uint32_t *p_x_position, uint32_t *p_y_offset, uint32_t *p_scroll_word, uint32_t *p_sprite_flags, uint32_t *p_scroll_flags, uint32_t *p_tile_value, uint32_t *p_data_address)
{
	uint32_t y_offset = *p_y_offset;
	uint32_t sprite_flags = *p_sprite_flags;
	uint32_t a1 = 0, a2 = 0, a3 = 0, a5 = 0, d5 = 0, scroll_address = 0, tile_index = 0;
	uint32_t stack = 0, stack_8 = 0;

	mem_write8(mem_read32(handler_record + 0xCu), 0u);
	stack_8 = sprite_flags;
	stack = handler_record;
	a5 = mem_read32(handler_record + 0x10u);
	*p_data_address = mem_read32(handler_record + 0x24u);
	scroll_address = mem_read32(*p_data_address);
	switch (a5)
	{
	case compute_layer_a_background_scroll_ADDRESS:
		compute_layer_a_background_scroll(scroll_address, &tile_index, p_x_position, p_scroll_flags);
		break;
	case compute_layer_b_background_scroll_ADDRESS:
		compute_layer_b_background_scroll(scroll_address, &tile_index, p_x_position, p_scroll_flags);
		break;
	}
	a1 = stack;
	a5 = mem_read32(a1 + 0x14u);
	stack = a1;
	switch (a5)
	{
	case accumulate_layer_a_wide_sprite_scroll_ADDRESS:
		y_offset = accumulate_layer_a_wide_sprite_scroll(y_offset);
		break;
	case accumulate_layer_b_wide_sprite_scroll_ADDRESS:
		y_offset = accumulate_layer_b_wide_sprite_scroll(y_offset);
		break;
	}
	d5 = stack_8;
	r79 = d5;
	a1 = stack;
	a2 = mem_read32(a1 + 0xCu);
	tile_index = IN_PAGE(tile_index, mem_read8(a2));
	tile_index = (uint16_t)(int8_t)tile_index;
	tile_index = (uint16_t)(tile_index << 2);
	a3 = TABLE32(code_table_04f51c, (uint32_t)(int16_t)tile_index);
	switch (a3)
	{
	case dispatch_scroll_render_ADDRESS:
		r64 = tile_index;
		r65 = tile_index;
		dispatch_scroll_render(a1, &y_offset, p_scroll_word, p_scroll_flags, &a5);
		break;
	case run_sprite_layer_handler_ADDRESS:
		r51 = a3;
		r64 = tile_index;
		r65 = tile_index;
		run_sprite_layer_handler(a1, &y_offset, p_scroll_word, &d5, p_scroll_flags, &a5, p_data_address);
		break;
	case clear_unused_flags_ADDRESS:
		r50 = a2;
		r51 = a3;
		r64 = tile_index;
		r65 = tile_index;
		clear_unused_flags();
		break;
	}
	*p_tile_index = tile_index;
	*p_y_offset = y_offset;
	*p_sprite_flags = d5;
	*p_tile_value = a5;
}

/* Dispatches a scroll layer render to render_scroll_layer_a or render_scroll_layer_b, then advances the
   step counter. */
void dispatch_scroll_render(uint32_t handler_record, uint32_t *p_row_count, uint32_t *p_scroll_word, uint32_t *p_tile_value, uint32_t *p_data_address)
{
	uint32_t a1 = 0, a2 = 0;
	uint32_t stack = 0;
	uint32_t jump_target = 0;

	stack = handler_record;
	jump_target = mem_read32(handler_record + 0x18u);
	switch (jump_target)
	{
	case render_scroll_layer_a_ADDRESS:
		render_scroll_layer_a(p_row_count, p_scroll_word, p_tile_value, p_data_address);
		break;
	case render_scroll_layer_b_ADDRESS:
		render_scroll_layer_b(p_row_count, p_scroll_word, p_tile_value, p_data_address);
		break;
	}
	a1 = stack;
	a2 = mem_read32(a1 + 0xCu);
	mem_write8(a2, mem_read8(a2) + 1u);
	r50 = a2;
	clear_unused_flags();
}

/* Runs a sprite layer handler, filling sprite tile RAM from the map or resetting unused state, then
   increments the object's step counter. */
void run_sprite_layer_handler(uint32_t handler_object, uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_tile_attributes, uint32_t *p_colour, uint32_t *p_map_entry, uint32_t *p_metatile_table)
{
	uint32_t colour = *p_colour;
	uint32_t a2 = 0;
	uint32_t stack = 0;
	uint32_t jump_target = 0;

	if ((r79 & 0x80u) != 0u)
	{
		a2 = mem_read32(handler_object + 0xCu);
		mem_write8(a2, 2u);
		r50 = a2;
		return;
	}
	stack = handler_object;
	jump_target = mem_read32(handler_object + 0x1Cu);
	switch (jump_target)
	{
	case fill_sprite_tiles_from_map_ADDRESS:
		fill_sprite_tiles_from_map(p_count, p_count_2, p_tile_attributes, &colour, p_map_entry, p_metatile_table);
		break;
	case reset_unused_state_ADDRESS:
		reset_unused_state();
		break;
	}
	a2 = mem_read32(stack + 0xCu);
	mem_write8(a2, mem_read8(a2) + 1u);
	r50 = a2;
	clear_unused_flags();
	*p_colour = (*p_colour & 0xFFFF0000u) | (colour & 0xFFFFu);
}

/* Empty function; clears unused state flags. */
void clear_unused_flags(void)
{
}

/* Sets the unused state flag to 0x80. */
void enable_unused_flag(void)
{
	unk_10619C = 0x80u;
}

/* Clears the unused state flag to zero. */
void disable_unused_flag(void)
{
	unk_10619C = 0u;
}

/* Sets the layer type to scroll and fetches the scroll tile line for the background layer. */
void fetch_scroll_line_scroll_layer(uint8_t scroll_flags, uint32_t scroll_object, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_carry)
{
	uint32_t scroll_offset = *p_scroll_offset;
	uint32_t tile_position = *p_tile_position;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0;

	r67 = 8u;
	scroll_offset = (scroll_offset & ~0xFFu) | (r82 & 0xFFu);
	fetch_scroll_tile_line_simple(scroll_flags, scroll_object, &ignored, p_map_base, p_tile_index, p_tile_offset, &scroll_offset, &tile_position, p_tile_data_table, p_tile_pattern_table, &carry);
	*p_scroll_offset = (*p_scroll_offset & 0xFFFF0000u) | (scroll_offset & 0xFFFFu);
	*p_tile_position = (*p_tile_position & 0xFFFF0000u) | (tile_position & 0xFFFFu);
	*p_carry = carry;
}

/* Sets the layer type to scroll and fetches the scroll tile line with full condition flags for the
   background layer. */
void fetch_scroll_line_full_scroll_layer(uint32_t scroll_object, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_carry)
{
	uint32_t scroll_flags = *p_scroll_flags;
	uint32_t scroll_offset = *p_scroll_offset;
	uint32_t tile_position = *p_tile_position;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t ignored = 0;

	r67 = 8u;
	fetch_scroll_tile_line(scroll_object, &scroll_flags, &ignored, p_map_base, p_tile_index, p_tile_offset, &scroll_offset, &tile_position, p_tile_data_table, p_tile_pattern_table, &zero, &negative, &overflow, &carry, &extend);
	*p_scroll_flags = (*p_scroll_flags & 0xFFFFFF00u) | (scroll_flags & 0xFFu);
	*p_scroll_offset = (*p_scroll_offset & 0xFFFF0000u) | (scroll_offset & 0xFFFFu);
	*p_tile_position = (*p_tile_position & 0xFFFF0000u) | (tile_position & 0xFFFFu);
	*p_carry = carry;
}

/* Sets the layer type to map and fetches the map tile line for the overlay layer. */
void fetch_scroll_line_map_layer(uint8_t scroll_flags, uint32_t scroll_object, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_carry)
{
	uint32_t scroll_offset = *p_scroll_offset;
	uint32_t tile_position = *p_tile_position;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0;

	r67 = 0x10u;
	fetch_scroll_tile_line_simple(scroll_flags, scroll_object, p_map_base, p_tile_index, p_tile_offset, p_tile_line, &scroll_offset, &tile_position, p_tile_data_table, &ignored, &carry);
	*p_scroll_offset = (*p_scroll_offset & 0xFFFF0000u) | (scroll_offset & 0xFFFFu);
	*p_tile_position = (*p_tile_position & 0xFFFF0000u) | (tile_position & 0xFFFFu);
	*p_carry = carry;
}

/* Sets the layer type to map and fetches the map tile line with full condition flags for the overlay
   layer. */
void fetch_scroll_line_full_map_layer(uint32_t scroll_flags, uint32_t scroll_object, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_zero, uint32_t *p_negative, uint32_t *p_overflow, uint32_t *p_carry, uint32_t *p_extend)
{
	uint32_t scroll_offset = *p_scroll_offset;
	uint32_t tile_position = *p_tile_position;
	uint32_t zero = *p_zero;
	uint32_t negative = *p_negative;
	uint32_t overflow = *p_overflow;
	uint32_t carry = *p_carry;
	uint32_t extend = *p_extend;
	uint32_t ignored = 0;

	r67 = 0x10u;
	scroll_offset = (scroll_offset & ~0xFFu) | (r82 & 0xFFu);
	fetch_scroll_tile_line(scroll_object, &scroll_flags, p_map_base, p_tile_index, p_tile_offset, p_tile_line, &scroll_offset, &tile_position, p_tile_data_table, &ignored, &zero, &negative, &overflow, &carry, &extend);
	*p_scroll_offset = (*p_scroll_offset & 0xFFFF0000u) | (scroll_offset & 0xFFFFu);
	*p_tile_position = (*p_tile_position & 0xFFFF0000u) | (tile_position & 0xFFFFu);
	*p_zero = zero;
	*p_negative = negative;
	*p_overflow = overflow;
	*p_carry = carry;
	*p_extend = extend;
}

/* Sets the tile size to 32 pixels and fetches the scroll tile attributes for the current line using the
   full fetch routine. */
void fetch_scroll_line_full(uint32_t scroll_flags, uint32_t scroll_object, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_carry)
{
	uint32_t tile_line = *p_tile_line;
	uint32_t tile_position = *p_tile_position;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t ignored = 0;

	r67 = 0x20u;
	fetch_scroll_tile_line(scroll_object, &scroll_flags, &ignored, p_map_base, p_tile_index, p_tile_offset, &tile_line, &tile_position, p_tile_data_table, p_tile_pattern_table, &zero, &negative, &overflow, &carry, &extend);
	*p_tile_line = (*p_tile_line & 0xFFFF0000u) | (tile_line & 0xFFFFu);
	*p_tile_position = (*p_tile_position & 0xFFFF0000u) | (tile_position & 0xFFFFu);
	*p_carry = carry;
}

/* Computes the scroll offset and tile position from the scroll object, then fetches the tile attributes
   for the current scroll line. */
void fetch_scroll_tile_line(uint32_t scroll_object, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_zero, uint32_t *p_negative, uint32_t *p_overflow, uint32_t *p_carry, uint32_t *p_extend)
{
	uint32_t scroll_flags = *p_scroll_flags;
	uint32_t scroll_offset = *p_scroll_offset;
	uint32_t tile_position = *p_tile_position;
	uint32_t zero = *p_zero;
	uint32_t negative = *p_negative;
	uint32_t overflow = *p_overflow;
	uint32_t carry = *p_carry;
	uint32_t extend = *p_extend;
	uint8_t tile_mask = 0;
	uint16_t t1 = 0;

	scroll_flags = (uint8_t)(scroll_flags | 0x80u);
	scroll_offset = (uint16_t)(scroll_offset + io_read16(scroll_object + 0x50u) - 0x60u);
	r82 = scroll_offset;
	t1 = io_read16(scroll_object + 0x54u);
	carry = (uint16_t)(tile_position + t1) < (uint16_t)tile_position;
	extend = carry;
	tile_position = (uint16_t)(tile_position + t1);
	tile_mask = (uint8_t)(r67 & 0xFFu);
	fetch_scroll_tile_attributes(tile_mask, &scroll_flags, p_map_base, p_tile_index, p_tile_offset, p_tile_line, &scroll_offset, &tile_position, p_tile_data_table, p_tile_pattern_table, &zero, &negative, &overflow, &carry, &extend);
	*p_scroll_flags = (*p_scroll_flags & 0xFFFFFF00u) | (scroll_flags & 0xFFu);
	*p_scroll_offset = (*p_scroll_offset & 0xFFFF0000u) | (scroll_offset & 0xFFFFu);
	*p_tile_position = (*p_tile_position & 0xFFFF0000u) | (tile_position & 0xFFFFu);
	*p_zero = zero;
	*p_negative = negative;
	*p_overflow = overflow;
	*p_carry = carry;
	*p_extend = extend;
}

/* Sets the tile size to 32 pixels and fetches the scroll tile attributes for the current line using the
   simple fetch routine. */
void fetch_scroll_line_simple(uint8_t scroll_flags, uint32_t tile_position, uint32_t scroll_object, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_scroll_offset, uint32_t *p_tile_data_table, uint32_t *p_carry)
{
	uint32_t scroll_offset = *p_scroll_offset;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0;

	r67 = 0x20u;
	fetch_scroll_tile_line_simple(scroll_flags, scroll_object, p_map_base, p_tile_index, p_tile_offset, p_tile_line, &scroll_offset, &tile_position, p_tile_data_table, &ignored, &carry);
	*p_scroll_offset = (*p_scroll_offset & 0xFFFF0000u) | (scroll_offset & 0xFFFFu);
	*p_carry = carry;
}

/* Computes the scroll offset and tile position from the scroll object and fetches the tile attributes
   for the current line. */
void fetch_scroll_tile_line_simple(uint32_t scroll_flags, uint32_t scroll_object, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_carry)
{
	uint32_t scroll_offset = *p_scroll_offset;
	uint32_t tile_position = *p_tile_position;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint8_t tile_mask = 0;

	scroll_offset = (uint16_t)(scroll_offset + io_read16(scroll_object + 0x50u) - 0x60u);
	r82 = scroll_offset;
	tile_position = (uint16_t)(tile_position + io_read16(scroll_object + 0x54u));
	tile_mask = (uint8_t)(r67 & 0xFFu);
	fetch_scroll_tile_attributes(tile_mask, &scroll_flags, p_map_base, p_tile_index, p_tile_offset, p_tile_line, &scroll_offset, &tile_position, p_tile_data_table, p_tile_pattern_table, &zero, &negative, &overflow, &carry, &extend);
	*p_scroll_offset = (*p_scroll_offset & 0xFFFF0000u) | (scroll_offset & 0xFFFFu);
	*p_tile_position = (*p_tile_position & 0xFFFF0000u) | (tile_position & 0xFFFFu);
	*p_carry = carry;
}

/* Fetches the tile attributes for the current scroll position by adjusting the scroll, looking up the
   metatile and tile pattern, and storing the result in the tile cache registers. */
void fetch_scroll_tile_attributes(uint8_t tile_mask, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_scroll_speed, uint32_t *p_scroll_offset, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_zero, uint32_t *p_negative, uint32_t *p_overflow, uint32_t *p_carry, uint32_t *p_extend)
{
	uint32_t scroll_flags = *p_scroll_flags;
	uint32_t map_base = *p_map_base;
	uint32_t tile_index = *p_tile_index;
	uint32_t tile_offset = *p_tile_offset;
	uint32_t tile_line = *p_tile_line;
	uint16_t scroll_speed = (uint16_t)*p_scroll_speed;
	uint32_t scroll_offset = *p_scroll_offset;
	uint32_t zero = *p_zero;
	uint32_t negative = *p_negative;
	uint32_t overflow = *p_overflow;
	uint32_t carry = *p_carry;
	uint32_t extend = *p_extend;
	uint8_t d6 = 0;
	uint16_t a4 = 0, d7 = 0;
	uint32_t a2 = 0;
	uint32_t stack = 0;
	uint8_t t2 = 0, t4 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0;
	uint16_t t1 = 0, t3 = 0, t5 = 0, t6 = 0;

	unk_106106 = (scroll_speed & ~0xFFu) | (r82 & 0xFFu);
	unk_106108 = scroll_offset;
	if (unk_104300 != 1u || (scroll_flags & 1u) == 0u)
	{
		set_scroll_layer_parameters(&scroll_flags, &tile_index, &tile_offset, &tile_line, p_tile_data_table, p_tile_pattern_table);
		unk_106160 = tile_line;
		map_base = LINKED(map_base, r70 & 0xFFFFu);
		scroll_speed = (uint16_t)((scroll_speed & ~0xFFu) | (r82 & 0xFFu));
		adjust_scroll_position((uint16_t)map_base, scroll_speed, &scroll_flags, &tile_index, &tile_offset, &tile_line, &scroll_offset);
		if ((scroll_flags & 0x40u) == 0u)
		{
			tile_offset = LINKED(tile_offset, (uint16_t)(0u - tile_offset));
			tile_line = (tile_line & ~0xFFFFu) | (uint16_t)(tile_line - 0x100u);
			tile_line = (tile_line & ~0xFFFFu) | (uint16_t)(tile_line + tile_offset);
			scroll_offset = (uint16_t)(scroll_offset + tile_line);
			tile_line = (tile_line & ~0xFFFFu) | unk_105818;
			unk_105818 = scroll_offset + tile_line;
			a2 = 0x106800u + (int16_t)io_read16(PROTECTION_1C0800);
			r50 = a2;
			tile_offset = IN_PAGE(tile_offset, mem_read8(a2));
		}
		else if ((scroll_flags & 0x20u) == 0u)
		{
			map_base = ((uint16_t)tile_index >> 3) & 3u;
			r70 = map_base;
			tile_index = LINKED(tile_index, (uint16_t)tile_index >> 5);
			tile_line = ((uint16_t)tile_offset >> 3) & 3u;
			tile_offset = (uint16_t)tile_offset >> 5;
			d6 = (uint8_t)tile_offset;
			tile_offset = (tile_offset >> 3) * ((uint16_t)scroll_offset >> 8);
			if ((scroll_flags & 4u) != 0u)
			{
				stack = tile_index;
				tile_offset = mem_read8(*p_tile_pattern_table + (int16_t)(((uint16_t)tile_index >> 3) + tile_offset));
				tile_offset = (uint16_t)(tile_offset - 1u);
				tile_index = stack & ~0xFFF8u;
			}
			tile_index = LINKED(tile_index, (uint16_t)(tile_index << 3));
			tile_offset = (uint16_t)(tile_offset << 6);
			tile_offset = (uint16_t)(tile_offset + (d6 & 7u));
			tile_index = LINKED(tile_index, (uint16_t)(tile_index + tile_offset));
			tile_index = LINKED(tile_index, (uint16_t)(tile_index << 1));
			tile_offset = mem_read16(*p_tile_data_table + (int16_t)tile_index);
			tile_index = LINKED(tile_index, tile_offset) << 7;
			tile_index = (tile_index << 16) | (tile_index >> 16);
			tile_index = LINKED(tile_index, tile_index & 0x7Fu);
			tile_index = LINKED(tile_index, (uint16_t)(tile_index << 4));
			scroll_speed = (uint16_t)(map_base << 2);
			r82 = scroll_speed;
			tile_index = LINKED(tile_index, (uint16_t)(tile_index + scroll_speed));
			tile_index = LINKED(tile_index, (uint16_t)(tile_index + tile_line));
			tile_offset = IN_PAGE(tile_offset, metatile_attributes_05e1da[(uint16_t)tile_index]);
		}
		a4 = 0xE9DAu;
		tile_offset = LINKED(tile_offset, tile_offset & 0xFFu);
		tile_offset = LINKED(tile_offset, (uint16_t)(tile_offset << 1));
		tile_offset = LINKED(tile_offset, attribute_words_05e9da[(uint16_t)tile_offset / 2u]);
		tile_index = LINKED(tile_index, (uint16_t)tile_offset);
		tile_line = (tile_line & ~0xFFFFu) | (uint16_t)tile_offset;
		tile_line = tile_line & ~0xFFF8u;
		tile_index = LINKED(tile_index, (uint16_t)(tile_index << 2));
		tile_index = LINKED(tile_index, tile_index & 0xF00u);
		tile_index = LINKED(tile_index, (uint16_t)(tile_index | tile_line));
		d7 = unk_106108;
		t1 = unk_106160;
		carry = (uint16_t)(d7 + t1) < d7;
		extend = carry;
		d7 = (d7 + t1) & 7u;
		t2 = tile_offset & tile_mask;
		tile_offset = IN_PAGE(tile_offset, t2);
		if (t2 == 0u)
		{
			t3 = 0u - d7;
			overflow = 0u - d7 != (uint32_t)(int16_t)(0u - d7);
			negative = t3 >> 15;
			zero = t3 == 0u;
			scroll_offset = t3;
			t4 = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xEEu;
			extend = t4 >> 4;
			negative = t4 >> 3;
			zero = (t4 >> 2) & 1u;
			overflow = (t4 >> 1) & 1u;
			carry = t4 & 1u;
			r52 = a4;
			r74 = tile_index;
			r76 = tile_offset;
			r79 = tile_line;
		}
		else
		{
			t5 = d7 ^ 7u;
			negative = t5 >> 15;
			overflow = 0u;
			carry = 0u;
			scroll_offset = t5;
			zero = (scroll_flags & 0x10u) == 0u;
			if ((scroll_flags & 0x10u) != 0u)
			{
				zero = (scroll_flags & 0x40u) == 0u;
				if ((scroll_flags & 0x40u) == 0u)
				{
					tile_offset = LINKED(tile_offset, (uint16_t)tile_index);
					tile_offset = (tile_offset & ~0xFFu) | (uint8_t)(tile_offset - 1u);
					if ((uint8_t)tile_offset < 2u)
					{
						map_base = LINKED(map_base, (uint16_t)(unk_106012 >> 16u));
						map_base = LINKED(map_base, (uint16_t)(map_base + unk_106106));
						map_base = LINKED(map_base, map_base & 7u);
						if ((uint8_t)tile_offset != 0u)
							map_base = LINKED(map_base, (uint16_t)(map_base ^ 7u));
						map_base = LINKED(map_base, (uint16_t)(map_base - 8u));
						r70 = map_base;
						t6 = scroll_offset + map_base;
						carry = (uint16_t)(scroll_offset + map_base) < scroll_offset;
						overflow = scroll_offset + (int16_t)map_base != (uint32_t)(int16_t)(scroll_offset + map_base);
						extend = carry;
						negative = t6 >> 15;
						zero = t6 == 0u;
						scroll_offset = t6;
					}
					else
					{
						a2 = r50 - 0x40u;
						r50 = a2;
						if (a2 < 0x106800u)
						{
							a2 = a2 - 0x106800u + unk_107000_ADDRESS;
							r50 = a2;
						}
						map_base = IN_PAGE(map_base, mem_read8(a2));
						a4 = 0xE9DAu;
						map_base = LINKED(map_base, map_base & 0xFFu);
						carry = (uint16_t)map_base >> 15;
						extend = carry;
						map_base = LINKED(map_base, (uint16_t)(map_base << 1));
						map_base = LINKED(map_base, attribute_words_05e9da[(uint16_t)map_base / 2u]);
						tile_offset = LINKED(tile_offset, (uint16_t)map_base);
						t7 = map_base & tile_mask;
						negative = t7 >> 7;
						zero = t7 == 0u;
						overflow = 0u;
						carry = 0u;
						r70 = IN_PAGE(map_base, t7);
						if (t7 != 0u)
						{
							map_base = LINKED(map_base, (uint16_t)tile_offset);
							r70 = map_base;
							tile_offset = LINKED(tile_offset, tile_offset & 7u);
							carry = (uint8_t)tile_offset == 0u;
							extend = carry;
							tile_offset = (tile_offset & ~0xFFu) | (uint8_t)(tile_offset - 1u);
							t8 = tile_offset - 2u;
							carry = (uint8_t)tile_offset < 2u;
							overflow = (int8_t)tile_offset - 2u != (uint32_t)(int8_t)(tile_offset - 2u);
							negative = t8 >> 7;
							zero = t8 == 0u;
							if ((uint8_t)tile_offset < 2u)
							{
								tile_index = LINKED(tile_index, tile_index & 0xFC00u);
								tile_index = LINKED(tile_index, (uint16_t)(tile_index | tile_offset));
								tile_index = (tile_index & ~0xFFu) | (uint8_t)(tile_index + 1u);
								map_base = LINKED(map_base, (uint16_t)(map_base << 2));
								map_base = LINKED(map_base, map_base & 0xF00u);
								tile_index = LINKED(tile_index, (uint16_t)(tile_index | map_base));
								scroll_offset = (uint16_t)(scroll_offset + 8u);
								map_base = LINKED(map_base, (uint16_t)(unk_106012 >> 16u));
								map_base = LINKED(map_base, (uint16_t)(map_base + unk_106106));
								map_base = LINKED(map_base, map_base & 7u);
								if ((uint8_t)tile_offset != 0u)
									map_base = LINKED(map_base, (uint16_t)(map_base ^ 7u));
								map_base = LINKED(map_base, (uint16_t)(map_base - 8u));
								r70 = map_base;
								t6 = scroll_offset + map_base;
								carry = (uint16_t)(scroll_offset + map_base) < scroll_offset;
								overflow = scroll_offset + (int16_t)map_base != (uint32_t)(int16_t)(scroll_offset + map_base);
								extend = carry;
								negative = t6 >> 15;
								zero = t6 == 0u;
								scroll_offset = t6;
							}
						}
					}
				}
			}
			t9 = (extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 0x11u;
			extend = t9 >> 4;
			negative = (t9 >> 3) & 1u;
			zero = (t9 >> 2) & 1u;
			overflow = (t9 >> 1) & 1u;
			carry = t9 & 1u;
			r52 = a4;
			r74 = tile_index;
			r76 = tile_offset;
			r79 = tile_line;
		}
	}
	else
	{
		negative = 0u;
		zero = 0u == 0u;
		overflow = 0u;
		carry = 0u;
		tile_index = 0u;
		r74 = 0u;
		t10 = (extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 0x11u;
		extend = t10 >> 4;
		negative = (t10 >> 3) & 1u;
		zero = (t10 >> 2) & 1u;
		overflow = (t10 >> 1) & 1u;
		carry = t10 & 1u;
	}
	*p_scroll_flags = (*p_scroll_flags & 0xFFFFFF00u) | (scroll_flags & 0xFFu);
	*p_map_base = map_base;
	*p_tile_index = tile_index;
	*p_tile_offset = tile_offset;
	*p_tile_line = tile_line;
	*p_scroll_speed = (*p_scroll_speed & 0xFFFF0000u) | scroll_speed;
	*p_scroll_offset = (*p_scroll_offset & 0xFFFF0000u) | (scroll_offset & 0xFFFFu);
	*p_zero = zero;
	*p_negative = negative;
	*p_overflow = overflow;
	*p_carry = carry;
	*p_extend = extend;
}

/* Sets scroll layer parameters (scroll positions, tile and palette bases, map data) from the active
   configuration selected by the flag bit. */
void set_scroll_layer_parameters(uint32_t *p_flags, uint32_t *p_map_base, uint32_t *p_scroll_x, uint32_t *p_scroll_y, uint32_t *p_tile_base, uint32_t *p_palette_base)
{
	uint32_t flags = *p_flags;
	uint32_t scroll_x = *p_scroll_x;
	uint32_t scroll_y = *p_scroll_y;
	uint8_t low_byte = 0;
	uint16_t map_base = 0;

	if ((flags & 1u) != 0u)
	{
		scroll_x = (scroll_x & ~0xFFu) | unk_106008;
		scroll_x = (scroll_x & ~0xFFu) | ((uint8_t)scroll_x >> 4);
		scroll_x = scroll_x & ~0xF9u;
		scroll_x = scroll_x | 0x80u;
		flags = combine_byte_pair(flags, (uint8_t)scroll_x);
		scroll_x = (scroll_x & ~0xFFFFu) | (uint16_t)(unk_10601A >> 16u);
		if ((int16_t)(uint16_t)(unk_1040D0 >> 16u) < 0)
			scroll_x += 0xFF00u;
		scroll_x = (scroll_x << 16) | (scroll_x >> 16);
		scroll_y = (scroll_y & ~0xFFFFu) | (uint16_t)(unk_10601E >> 16u);
		if ((int16_t)(uint16_t)(unk_1040D4 >> 16u) < 0)
			scroll_y += 0xFF00u;
		scroll_y = (scroll_y << 16) | (scroll_y >> 16);
		r70 = unk_10600E;
		map_base = unk_106010;
		*p_tile_base = unk_1060F2;
		*p_palette_base = unk_1060EA;
		unk_106100 = unk_1060FC;
		unk_106101 = unk_1060FD;
		unk_106102 = unk_1060FE;
		unk_106103 = unk_1060FF;
	}
	else
	{
		low_byte = unk_106008 & 6u;
		flags = combine_byte_pair(flags, low_byte);
		scroll_x = unk_106012;
		if ((int16_t)(((uint32_t)unk_1040C8 << 8u) | unk_1040C9) < 0)
			scroll_x += 0xFF00u;
		scroll_x = (scroll_x << 16) | (scroll_x >> 16);
		scroll_y = unk_106016;
		if ((int16_t)(uint16_t)(unk_1040CC >> 16u) < 0)
			scroll_y += 0xFF00u;
		scroll_y = (scroll_y << 16) | (scroll_y >> 16);
		r70 = unk_10600A;
		map_base = AT16(unk_10600C, -1);
		*p_tile_base = unk_1060EE;
		*p_palette_base = unk_1060E6;
		unk_106100 = unk_1060F8;
		unk_106101 = unk_1060F9;
		unk_106102 = unk_1060FA;
		unk_106103 = unk_1060FB;
	}
	*p_flags = (*p_flags & 0xFFFFFF00u) | (flags & 0xFFu);
	*p_map_base = (*p_map_base & 0xFFFF0000u) | map_base;
	*p_scroll_x = scroll_x;
	*p_scroll_y = scroll_y;
}

/* Packs a byte into the low half of a word taken from the high byte of a value shifted right by three. */
uint32_t combine_byte_pair(uint32_t value, uint8_t low_byte)
{
	value = (value & ~0xFFu) | ((uint8_t)value >> 3);
	value = value | (uint8_t)low_byte;
	return value;
}

/* Adjusts the scroll position by the speed, wrapping the map base and tile index when the offset goes
   out of range. */
void adjust_scroll_position(uint16_t screen_width, uint16_t scroll_speed, uint32_t *p_flags, uint32_t *p_map_base, uint32_t *p_scroll_x, uint32_t *p_scroll_y, uint32_t *p_new_offset)
{
	uint32_t flags = *p_flags;
	uint32_t map_base = *p_map_base;
	uint32_t scroll_x = *p_scroll_x;
	uint32_t scroll_y = *p_scroll_y;
	uint32_t new_offset = *p_new_offset;
	uint32_t carry = 0;
	uint8_t t1 = 0, t2 = 0;

	set_screen_offset((uint16_t)scroll_x, (uint16_t)scroll_y, scroll_speed, &flags, &new_offset, &carry);
	if (carry)
	{
		subtract_and_check_range(&flags, &map_base, &scroll_x, &scroll_y, &new_offset, &carry);
		if (carry == 0u)
		{
			scroll_x = (uint16_t)(scroll_x - 0x160u + scroll_speed);
			if ((int16_t)scroll_x < 0)
			{
				t1 = unk_106103;
				scroll_x = (scroll_x & ~0xFFu) | t1;
				if (t1 == 0u)
				{
					map_base = (map_base & ~0xFFu) | (uint8_t)scroll_x;
					flags = (uint8_t)(flags | 0x20u);
				}
				else
					scroll_x = 0u;
			}
			else if ((uint16_t)screen_width <= scroll_x)
			{
				t2 = unk_106102;
				scroll_x = (scroll_x & ~0xFFu) | t2;
				if (t2 == 0u)
				{
					map_base = (map_base & ~0xFFu) | (uint8_t)scroll_x;
					flags = (uint8_t)(flags | 0x20u);
				}
				else
					scroll_x = (uint16_t)(screen_width - 8u);
			}
		}
	}
	*p_flags = (*p_flags & 0xFFFFFF00u) | (flags & 0xFFu);
	*p_map_base = (*p_map_base & 0xFFFF0000u) | (map_base & 0xFFFFu);
	*p_scroll_x = (*p_scroll_x & 0xFFFF0000u) | (scroll_x & 0xFFFFu);
	*p_scroll_y = (*p_scroll_y & 0xFFFF0000u) | (scroll_y & 0xFFFFu);
	*p_new_offset = (*p_new_offset & 0xFFFF0000u) | (new_offset & 0xFFFFu);
}

/* Subtracts a value from a base and stores the result, setting a flag byte when the result goes out of
   range. */
void subtract_and_check_range(uint32_t *p_flags, uint32_t *p_low_result, uint32_t *p_low_byte, uint32_t *p_difference, uint32_t *p_old_value, uint32_t *p_carry)
{
	uint8_t flags = (uint8_t)*p_flags;
	uint16_t low_result = (uint16_t)*p_low_result;
	uint8_t low_byte = (uint8_t)*p_low_byte;
	uint16_t difference = (uint16_t)*p_difference;
	uint16_t old_value = (uint16_t)*p_old_value;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint16_t t1 = 0;

	difference = (uint16_t)(difference - 0xF8u + old_value);
	old_value = (uint16_t)low_result;
	if ((int16_t)difference < 0)
	{
		low_byte = unk_106101;
		low_result = (uint16_t)((low_result & ~0xFFu) | low_byte);
		carry = 0u;
		flags |= 0x20u;
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	}
	else
	{
		t1 = low_result - 0x21u;
		carry = t1 < difference;
		low_result = (uint16_t)(t1 - difference);
		if (t1 < difference)
		{
			low_byte = unk_106100;
			low_result = (uint16_t)((low_result & ~0xFFu) | low_byte);
			carry = 0u;
			flags |= 0x20u;
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		}
	}
	*p_flags = (*p_flags & 0xFFFFFF00u) | flags;
	*p_low_result = (*p_low_result & 0xFFFF0000u) | low_result;
	*p_low_byte = (*p_low_byte & 0xFFFFFF00u) | low_byte;
	*p_difference = (*p_difference & 0xFFFF0000u) | difference;
	*p_old_value = (*p_old_value & 0xFFFF0000u) | old_value;
	*p_carry = carry;
}

/* Stores screen offset values and sets a flag byte when the offset exceeds a threshold or a scroll
   position is too large. */
void set_screen_offset(uint16_t x_value, uint16_t y_value, uint16_t scroll_pos, uint32_t *p_flags, uint32_t *p_new_offset, uint32_t *p_carry)
{
	uint8_t flags = (uint8_t)*p_flags;
	uint16_t new_offset = (uint16_t)*p_new_offset;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;

	unk_105818 = x_value;
	unk_105A0A = y_value;
	new_offset -= 0x10u;
	if ((flags & 0x80u) != 0u)
	{
		unk_105CB0 = scroll_pos;
		unk_105806 = new_offset;
		unk_1058FC = 0x8ABCu;
		carry = 0u;
		flags |= 0x40u;
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	}
	else
	{
		unk_105CB0 = scroll_pos;
		if (new_offset >= 0xE0u)
		{
			unk_105806 = new_offset;
			unk_1058FC = 0x8ABCu;
			carry = 0u;
			flags |= 0x40u;
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		}
		else
		{
			unk_105806 = new_offset;
			if (scroll_pos >= 0x160u)
			{
				unk_1058FC = 0x8ABCu;
				carry = 0u;
				flags |= 0x40u;
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			}
			else
			{
				unk_1058FC = 0x8ABCu;
				carry = 0u;
				flags = (uint8_t)flags;
			}
		}
	}
	*p_flags = (*p_flags & 0xFFFFFF00u) | flags;
	*p_new_offset = (*p_new_offset & 0xFFFF0000u) | new_offset;
	*p_carry = carry;
}

/* Checks whether an object's position is within screen boundaries using a tile offset, updating the
   position and a tile value when out of range. */
void check_screen_boundary(uint32_t object, uint32_t *p_tile_value, uint32_t *p_threshold, uint32_t *p_screen_y, uint32_t *p_offset, uint32_t *p_carry)
{
	uint16_t threshold = (uint16_t)*p_threshold;
	uint16_t screen_y = (uint16_t)*p_screen_y;
	uint16_t offset = (uint16_t)*p_offset;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint16_t d4 = 0;
	uint32_t tile_value = 0;

	tile_value = 0u;
	if (unk_104300 != 6u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	else
	{
		d4 = (uint16_t)((uint16_t)(unk_106012 >> 16u) - 0x160u);
		screen_y = (uint16_t)((r82 & 0xFFu) + io_read16(object + 0x50u) - 0x60u + d4);
		carry = screen_y < 0x24C0u;
		if (screen_y < 0x24C0u)
		{
			if (screen_y < 0x2000u)
				tile_value = 0x100u;
			offset += io_read16(object + 0x54u);
			carry = offset < 0x58u;
			if (offset < 0x58u)
			{
				threshold = 0x2420u;
				r79 = 0x2420u;
				if (offset < 0x40u)
				{
					threshold += 0x10u;
					r79 = threshold;
					if (offset < 0x30u)
					{
						threshold += 0x20u;
						r79 = threshold;
					}
				}
				carry = screen_y < threshold;
				if (screen_y < threshold)
				{
					carry = (uint8_t)(tile_value + 4u) < (uint8_t)tile_value;
					tile_value |= (uint8_t)(tile_value + 4u);
					carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 0x11u) & 1u;
				}
			}
		}
		r76 = d4;
		r82 = screen_y;
	}
	*p_tile_value = tile_value;
	*p_threshold = (*p_threshold & 0xFFFF0000u) | threshold;
	*p_screen_y = (*p_screen_y & 0xFFFF0000u) | screen_y;
	*p_offset = (*p_offset & 0xFFFF0000u) | offset;
	*p_carry = carry;
}

/* Sets the layer priorities, clears the scroll tile RAM, initialises the scroll state, loads display
   commands from the protection maps, and fills tile RAM with a colour pattern. */
void init_scroll_layer_display(uint16_t row_count, uint32_t *p_scroll_index, uint32_t *p_tile_data, uint32_t *p_tile_pattern)
{
	uint16_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, command_stream = 0, ignored = 0;
	uint32_t stack = 0, stack_8 = 0;

	io_write8(PRIORITY_5C0709, 0x34u);
	io_write8(PRIORITY_5C0707, 0x2Cu);
	io_write8(TILES_603B00, 0x10u);
	io_write8(TILES_603E00, 0x32u);
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x25u);
	stack = row_count;
	clear_scroll_layer_tiles(row_count);
	init_scroll_state(p_scroll_index, &ignored);
	unk_105A0A = stack;
	unk_1058FC = 0x6003u;
	d7 = (uint16_t)(io_read16(PROTECTION_1C0800) * 0xCu);
	stack = protection_maps_ADDRESS + (int16_t)d7;
	clear_tile_ram_region((uint8_t)d7);
	a6 = stack;
	a4 = DATA32(a6);
	a6 += 4u;
	*p_tile_data = DATA32(a6);
	command_stream = DATA32(a6 + 4u);
	stack_8 = a4;
	stack = *p_tile_data;
	dispatch_display_command(command_stream);
	command_stream = stack_8;
	dispatch_display_command(command_stream);
	command_stream = stack;
	dispatch_display_command(command_stream);
	a6 = init_tile_ram_pattern();
	unk_1060AC = 0u;
	*p_tile_pattern = a6;
}

/* Fills the entire sprite RAM with zeros, clearing all sprites on screen. */
void clear_all_sprite_ram(void)
{
	uint16_t count = 0;
	uint32_t a6 = 0, d0 = 0;
	uint16_t t1 = 0;

	a6 = SPRITE_RAM;
	count = 0xFFFu;
	d0 = 0u;
	do
	{
		io_write32(a6, d0);
		t1 = count - 1u;
		count = t1;
		a6 += 4u;
	} while (t1 != 0xFFFFu);
	r82 = count;
}

/* Initializes a wave stage scene by loading object data from a table, setting scroll layers and
   priorities, processing display commands, and dispatching the scene setup routine. */
void setup_wave_stage_scene(uint16_t wave_count, uint32_t *p_scroll_accumulators, uint32_t *p_fill_mask, uint32_t *p_command_stream)
{
	uint8_t d0 = 0, d1 = 0, d2 = 0;
	uint32_t a4 = 0, a6 = 0, command_stream = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, stack_10 = 0;
	uint32_t jump_target = 0;

	stack = wave_count;
	if (wave_count != 0x13u)
		clear_all_sprite_ram();
	clear_scroll_layer_tiles(wave_count);
	init_scroll_state(&ignored, &ignored_2);
	r70 = 0u;
	reset_stage_counters();
	unk_106012 &= 0xFFFF0000u;
	unk_10601A &= 0xFFFF0000u;
	unk_106186 &= 0xFFFF0000u;
	unk_10618A &= 0xFFFF0000u;
	unk_1040F8 = 0u;
	unk_104100 = 0u;
	unk_1040FC = 0u;
	unk_104104 = 0u;
	unk_105A0A = stack;
	unk_1058FC = 0x6004u;
	a6 = 0x5A938u + (int16_t)(io_read16(PROTECTION_1C0800) * 0x18u);
	unk_106012 = (unk_106012 & 0xFFFFu) | ((DATA16(a6) & 0xFFFFu) << 16u);
	a6 += 2u;
	unk_10601A = (unk_10601A & 0xFFFFu) | ((DATA16(a6) & 0xFFFFu) << 16u);
	a6 += 2u;
	unk_106186 = (unk_106186 & 0xFFFFu) | ((DATA16(a6) & 0xFFFFu) << 16u);
	a6 += 2u;
	unk_10618A = (unk_10618A & 0xFFFFu) | ((DATA16(a6) & 0xFFFFu) << 16u);
	a6 += 2u;
	d0 = DATA8(a6);
	d1 = d0 & 0x80u;
	io_write8(PRIORITY_5C0709, d0 & 0x7Fu);
	a6++;
	d0 = DATA8(a6);
	d2 = d0 & 0x80u;
	r70 = (r70 & ~0xFFu) | d2;
	io_write8(PRIORITY_5C0707, d0 & 0x7Fu);
	a6++;
	io_write8(TILES_603B00, DATA8(a6));
	a6++;
	io_write8(TILES_603E00, DATA8(a6));
	a6++;
	a4 = DATA32(a6);
	r52 = a4;
	a6 += 4u;
	*p_fill_mask = DATA32(a6);
	stack_10 = d1;
	stack_C = d2 | (r70 & 0xFF00u);
	stack_8 = *p_fill_mask;
	stack = a6 + 4u;
	*p_scroll_accumulators = update_scroll_accumulators();
	io_write8(TILES_603402, unk_1040C8);
	io_write8(TILES_603400, unk_1040C9);
	io_write8(TILES_603018, (uint8_t)(unk_1040CC >> 16u));
	io_write8(TILES_603403, (uint8_t)(unk_1040D0 >> 24u));
	io_write8(TILES_603401, (uint8_t)(unk_1040D0 >> 16u));
	io_write8(TILES_603019, (uint8_t)(unk_1040D4 >> 16u));
	command_stream = a4;
	r67 = stack_10;
	process_display_command(command_stream, p_scroll_accumulators, p_fill_mask);
	r67 = stack_C;
	a6 = stack_8;
	process_display_command(a6, p_scroll_accumulators, p_fill_mask);
	jump_target = DATA32(stack);
	switch (jump_target)
	{
	case set_video_mode_reset_ADDRESS:
		set_video_mode_reset();
		break;
	case load_palette_and_clear_screen_ADDRESS:
		load_palette_and_clear_screen(p_fill_mask, &a6);
		break;
	case set_pose_table_pointers_ADDRESS:
		set_pose_table_pointers();
		break;
	case parse_picture_block_fc_ADDRESS:
		parse_picture_block_fc(p_scroll_accumulators, p_fill_mask, &a6);
		break;
	case parse_picture_block_fd_ADDRESS:
		parse_picture_block_fd(p_scroll_accumulators, p_fill_mask, &a6);
		break;
	case clear_and_parse_picture_block_ADDRESS:
		clear_and_parse_picture_block(p_scroll_accumulators, p_fill_mask, &a6);
		break;
	case load_first_object_batch_ADDRESS:
		load_first_object_batch(p_fill_mask, &a6);
		break;
	case load_second_object_batch_ADDRESS:
		load_second_object_batch(p_fill_mask, &a6);
		break;
	case load_picture_script_with_palette_clear_ADDRESS:
		load_picture_script_with_palette_clear(p_scroll_accumulators, p_fill_mask, &a6);
		break;
	case load_third_object_batch_ADDRESS:
		load_third_object_batch(p_scroll_accumulators, p_fill_mask, &a6);
		break;
	case load_fourth_object_batch_ADDRESS:
		load_fourth_object_batch(p_scroll_accumulators, p_fill_mask, &a6);
		break;
	case load_picture_script_ADDRESS:
		load_picture_script(p_scroll_accumulators, p_fill_mask, &a6);
		break;
	case init_scroll_layer_state_ADDRESS:
		init_scroll_layer_state();
		break;
	case clear_background_color_ADDRESS:
		clear_background_color();
		break;
	case init_wave_stage_scene_ADDRESS:
		init_wave_stage_scene(p_fill_mask, &a6);
		break;
	case init_sprite_ram_batch_ADDRESS:
		init_sprite_ram_batch(p_fill_mask, &a6);
		break;
	}
	unk_1060AC = 0u;
	*p_command_stream = a6;
}

/* Reads a display command header and either dispatches it or, when the high flag is set, fills tile RAM
   layers and stores the tile RAM address and source data back. */
void process_display_command(uint32_t command_stream, uint32_t *p_tile_ram_address, uint32_t *p_source_data)
{
	uint16_t count = 0, d2 = 0, row_stride = 0;
	uint32_t a4 = 0, d0 = 0;

	if (command_stream == 0xFFFFFFFFu)
		return;
	if ((r67 & 0x80u) == 0u)
	{
		dispatch_display_command(command_stream);
		return;
	}
	a4 = mem_read32(command_stream);
	command_stream += 4u;
	d0 = mem_read32(command_stream);
	r64 = d0;
	r65 = d0;
	command_stream += 4u;
	*p_source_data = mem_read32(command_stream);
	r70 = 0u;
	command_stream += 4u;
	d2 = mem_read8(command_stream);
	command_stream++;
	count = mem_read8(command_stream);
	command_stream++;
	row_stride = mem_read16(command_stream);
	command_stream = mem_read32(command_stream + 2u);
	d0 = (((d0 & ~0xFFu) | (r64 & 0xFFu)) & ~0xFF00u) | (r65 & 0xFF00u);
	d2 = (uint16_t)d2;
	r52 = a4;
	r67 = 0u;
	fill_tile_ram_layers(d0, count, d2, row_stride, a4, *p_source_data, command_stream);
	*p_tile_ram_address = d0;
}

/* Fills tile RAM planes with data from the source, reading row commands from a stream, then resets the
   video mode. */
void fill_tile_ram_layers(uint32_t tile_ram_limit, uint16_t count, uint16_t rows_per_plane, uint32_t row_stride, uint32_t tile_ram_address, uint32_t source_data, uint32_t command_stream)
{
	uint16_t count_2 = 0, d6 = 0;
	uint32_t count_3 = 0;
	uint32_t stack = 0, stack_8 = 0;
	uint16_t t9 = 0, t10 = 0, t11 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0;

	row_stride = (int16_t)row_stride;
	count = (uint8_t)(count - 1u);
	rows_per_plane = (uint8_t)(rows_per_plane - 1u);
	do
	{
		count_2 = (uint16_t)rows_per_plane;
		stack = (tile_ram_address & ~0xFFFFu) | (r52 & 0xFFFFu);
		do
		{
			d6 = mem_read8(command_stream);
			command_stream++;
			stack_8 = source_data;
			source_data += (uint16_t)((uint32_t)d6 << 5);
			count_3 = 3u;
			do
			{
				t1 = (tile_ram_address & ~0xFFFFu) | (r52 & 0xFFFFu);
				tile_ram_address = ((tile_ram_address & ~0xFFFFu) | (r52 & 0xFFFFu)) + 1u;
				mem_write8(t1, mem_read8(source_data));
				source_data++;
				t2 = tile_ram_address;
				tile_ram_address++;
				mem_write8(t2, mem_read8(source_data));
				source_data++;
				t3 = tile_ram_address;
				tile_ram_address++;
				mem_write8(t3, mem_read8(source_data));
				source_data++;
				t4 = tile_ram_address;
				tile_ram_address++;
				mem_write8(t4, mem_read8(source_data));
				source_data++;
				t5 = tile_ram_address;
				tile_ram_address++;
				mem_write8(t5, mem_read8(source_data));
				source_data++;
				t6 = tile_ram_address;
				tile_ram_address++;
				mem_write8(t6, mem_read8(source_data));
				source_data++;
				t7 = tile_ram_address;
				tile_ram_address++;
				mem_write8(t7, mem_read8(source_data));
				source_data++;
				t8 = tile_ram_address;
				mem_write8(t8, mem_read8(source_data));
				tile_ram_address += 0x79u;
				r52 = tile_ram_address;
				t9 = count_3 - 1u;
				count_3 = t9;
				source_data++;
			} while (t9 != 0xFFFFu);
			source_data = stack_8;
			tile_ram_address -= 0x1F8u;
			r52 = tile_ram_address;
			t10 = count_2 - 1u;
			count_2 = t10;
		} while (t10 != 0xFFFFu);
		tile_ram_address = stack + 0x200u;
		r52 = tile_ram_address;
		if (tile_ram_limit <= tile_ram_address)
		{
			tile_ram_address -= 0x1000u;
			r52 = tile_ram_address;
		}
		command_stream += row_stride;
		t11 = ((count & ~0xFF00u) | (r67 & 0xFF00u)) - 1u;
		count = t11;
		r67 = count;
	} while (t11 != 0xFFFFu);
	r70 = rows_per_plane;
	r74 = row_stride;
	r79 = count_2;
	r82 = count_3;
	r84 = count_3;
	set_video_mode_reset();
}

/* Resets the video hardware to its default state during initialization. */
void set_video_mode_reset(void)
{
}

/* Resets the scroll layer control register and initialises its layer state variables to defaults. */
void init_scroll_layer_state(void)
{
	io_write8(TILES_603900, io_read8(TILES_603900) & ~3u);
	io_write8(TILES_603900, io_read8(TILES_603900) | 2u);
	unk_106118 |= 4u;
	unk_106122 = unk_106012;
	unk_106164 = unk_106012;
	unk_10612E = 0u;
	unk_106130 = 0u;
	unk_106121 = 0x13u;
	unk_106163 = 1u;
	unk_1040F8 = 0x60000u;
	unk_10612A = 0x100u;
	unk_10612C = 0x300u;
}

/* Clears the background colour registers to black for the current scene. */
void clear_background_color(void)
{
}

/* Loads a batch of stage objects from a table, configures the tile layer, and initialises the wave scene
   variables. */
void init_wave_stage_scene(uint32_t *p_speed_result, uint32_t *p_data_pointer)
{
	uint32_t object_table = 0;

	object_table = object_list_069bc2_ADDRESS;
	load_stage_object_batch_setup(object_table, p_speed_result, p_data_pointer);
	io_write8(TILES_603900, io_read8(TILES_603900) & 0xE7u);
	io_write8(TILES_603900, io_read8(TILES_603900) | 0x10u);
	unk_106119 |= 4u;
	unk_106126 = unk_10601A;
	unk_106168 = unk_10601A;
	unk_10612A = 0u;
	unk_10612C = 0u;
	unk_106121 = 7u;
	unk_106163 = 7u;
	unk_10611A = 4u;
	unk_10619E = 2u;
	unk_10611C = 4u;
	unk_106114 = 0x40u;
	unk_1061A0 = 0x20u;
	unk_106116 = 0x40u;
}

/* Loads stage objects into sprite RAM at offset 0x180, sets their sprite attributes, and initialises all
   scroll layer speeds. */
void init_sprite_ram_batch(uint32_t *p_speed_result, uint32_t *p_data_pointer)
{
	uint32_t object_ram_base = 0, object_table = 0;

	object_table = object_list_069da6_ADDRESS;
	object_ram_base = SPRITE_RAM + 0x180u;
	r84 = 4u;
	r52 = SPRITE_RAM + 0x180u;
	r82 = 4u;
	load_stage_object_batch(object_table, object_ram_base, p_speed_result, p_data_pointer);
	io_write8(SPRITES_18000F, 0xA0u);
	io_write8(SPRITES_18008F, 0xA0u);
	io_write8(SPRITES_18010F, 0xA0u);
	io_write16(SPRITES_180070, 0xFF00u);
	io_write16(SPRITES_180072, 0xD0u);
	io_write8(SPRITES_18018F, 0xA0u);
	io_write8(SPRITES_18020F, 0xA0u);
	io_write8(SPRITES_18028F, 0xA0u);
	io_write16(SPRITES_1801F0, 0xFF80u);
	io_write16(SPRITES_1801F2, 0xE0u);
	io_write8(SPRITES_18030F, 0xA0u);
	io_write8(SPRITES_18038F, 0xA0u);
	io_write8(SPRITES_18040F, 0xA0u);
	io_write16(SPRITES_180370, 0x80u);
	io_write16(SPRITES_180372, 0xF0u);
	io_write8(SPRITES_18048F, 0xA0u);
	io_write8(SPRITES_18050F, 0xA0u);
	io_write8(SPRITES_18058F, 0xA0u);
	io_write16(SPRITES_1804F0, 0x100u);
	io_write16(SPRITES_1804F2, 0x100u);
	set_all_scroll_speeds();
	r64 = 0xA0u;
}

/* Clears a section of palette RAM to black and fills the remaining entries with white. */
void clear_palette_ram(void)
{
	uint16_t count = 0;
	uint32_t a4 = 0, d6 = 0, d7 = 0;
	uint16_t t1 = 0, t2 = 0;

	d6 = 0x7FFF7FFFu;
	d7 = 0u;
	a4 = PALETTE_RAM + 0xC00u;
	count = 0xFu;
	do
	{
		io_write32(a4, d7);
		a4 += 4u;
		io_write32(a4, d7);
		a4 += 4u;
		io_write32(a4, d7);
		a4 += 4u;
		io_write32(a4, d7);
		a4 += 4u;
		io_write32(a4, d7);
		a4 += 4u;
		io_write32(a4, d7);
		a4 += 4u;
		io_write32(a4, d7);
		a4 += 4u;
		io_write32(a4, d7);
		t1 = count - 1u;
		count = t1;
		a4 += 4u;
	} while (t1 != 0xFFFFu);
	count = 7u;
	do
	{
		io_write32(a4, d6);
		a4 += 4u;
		io_write32(a4, d6);
		a4 += 4u;
		io_write32(a4, d6);
		a4 += 4u;
		io_write32(a4, d6);
		a4 += 4u;
		io_write32(a4, d6);
		a4 += 4u;
		io_write32(a4, d6);
		a4 += 4u;
		io_write32(a4, d6);
		a4 += 4u;
		io_write32(a4, d6);
		t2 = count - 1u;
		count = t2;
		a4 += 4u;
	} while (t2 != 0xFFFFu);
}

/* Fills the screen's tile background, clearing a region when flags are set or filling tile RAM with
   alternating colour pairs otherwise. */
uint32_t fill_screen_tile_background(uint8_t clear_flags)
{
	uint8_t first_value = 0, second_value = 0;
	uint16_t count = 0, pair_count = 0;
	uint32_t tile_ram_address = 0;

	if (clear_flags != 0u)
		return clear_tile_ram_region(clear_flags);
	count = 0x1Bu;
	r84 = 0x1Bu;
	r79 = 0x27u;
	tile_ram_address = TILE_RAM + 0x118u;
	r64 = 0u;
	r67 = 0x90u;
	first_value = 0u;
	second_value = 0x90u;
	pair_count = 0x27u;
	r82 = 0x1Bu;
	return fill_tile_ram_pairs(first_value, second_value, pair_count, count, tile_ram_address);
}

/* Fills a region of tile RAM with alternating pairs of two byte values, choosing the start and row count
   from the flags. */
uint32_t clear_tile_ram_region(uint8_t flags)
{
	uint8_t first_value = 0, second_value = 0;
	uint16_t count = 0, pair_count = 0;
	uint32_t tile_ram_address = 0;

	if ((flags & 0x80u) != 0u)
	{
		count = 0x1Bu;
		r84 = 0x1Bu;
		r79 = 0x23u;
		tile_ram_address = TILE_RAM + 0x11Cu;
		r64 = 0u;
		r67 = 0x10u;
		first_value = 0u;
		second_value = 0x10u;
		pair_count = 0x23u;
		r82 = 0x1Bu;
		return fill_tile_ram_pairs(first_value, second_value, pair_count, count, tile_ram_address);
	}
	count = 0x17u;
	r84 = 0x17u;
	r79 = 0x23u;
	tile_ram_address = TILE_RAM + 0x21Cu;
	r64 = 0u;
	r67 = 0x10u;
	first_value = 0u;
	second_value = 0x10u;
	pair_count = 0x23u;
	r82 = 0x17u;
	return fill_tile_ram_pairs(first_value, second_value, pair_count, count, tile_ram_address);
}

/* Fills tile RAM with alternating pairs of two byte values, stepping through rows and decrementing a
   counter. */
uint32_t fill_tile_ram_pairs(uint8_t first_value, uint8_t second_value, uint16_t pair_count, uint16_t count, uint32_t tile_ram_address)
{
	uint16_t count_2 = 0;
	uint16_t t1 = 0, t2 = 0;

	do
	{
		count_2 = (uint16_t)pair_count;
		do
		{
			io_write8(tile_ram_address, first_value);
			tile_ram_address++;
			io_write8(tile_ram_address, second_value);
			t1 = count_2 - 1u;
			count_2 = t1;
			tile_ram_address++;
		} while (t1 != 0xFFFFu);
		tile_ram_address += (int16_t)((0u - (pair_count - 0x3Fu)) << 1);
		t2 = ((count & ~0xFFu) | (r82 & 0xFFu)) - 1u;
		count = t2;
		r82 = count;
	} while (t2 != 0xFFFFu);
	unk_1060AC = 0u;
	return tile_ram_address;
}

/* Sets the display-init flag, copies the palette from the record, resets priority and scroll layers,
   fills tile RAM with a pattern, and dispatches the display command. */
void init_stage_display(uint32_t fill_mask, uint32_t *p_scroll_index, uint32_t *p_first_entry, uint32_t *p_command_stream)
{
	uint32_t command_stream = 0, ignored = 0, ignored_2 = 0, record = 0;

	unk_1060AC = 1u;
	record = palette_record_00e084_ADDRESS;
	copy_palette_from_record(record, &ignored, &fill_mask, p_first_entry);
	io_write8(PRIORITY_5C0709, 0x34u);
	io_write8(PRIORITY_5C0707, 0x2Cu);
	io_write8(TILES_603B00, 0x10u);
	io_write8(TILES_603E00, 0x32u);
	clear_scroll_layer_tiles((uint16_t)fill_mask);
	init_scroll_state(p_scroll_index, &ignored_2);
	init_tile_ram_pattern();
	command_stream = tile_map_0a60da_ADDRESS;
	command_stream = dispatch_display_command(command_stream);
	unk_1060AC = 0u;
	*p_command_stream = command_stream;
}

/* Unused: Writes a fixed pattern of tile data into tile RAM starting at offset 0x120, building a grid of
   two-byte tile entries with bit-manipulated high bytes. */
void unreached_05ac64(void)
{
	uint8_t d1 = 0;
	uint16_t count = 0, count_2 = 0, d0 = 0;
	uint32_t a6 = 0;
	uint16_t t1 = 0, t2 = 0;

	a6 = TILE_RAM + 0x120u;
	d0 = 0x446u;
	count = 0x1Bu;
	do
	{
		count_2 = 0xFu;
		do
		{
			d1 = (uint8_t)(d0 >> 8);
			io_write8(a6, (d1 & 3u) | ((d1 & 4u) << 2) | ((d1 & 0x18u) >> 1));
			a6++;
			io_write8(a6, (uint8_t)d0);
			d0++;
			t1 = count_2 - 1u;
			count_2 = t1;
			a6++;
		} while (t1 != 0xFFFFu);
		a6 += 0x60u;
		t2 = count - 1u;
		count = t2;
	} while (t2 != 0xFFFFu);
	unk_1060AC = 0u;
}

/* Decompresses a tile data block from a compressed table, writing decoded bytes and tile attributes into
   work RAM and returning the address past the end marker. */
uint32_t decompress_tile_data(uint16_t compressed_index)
{
	uint8_t d6 = 0, d7 = 0;
	uint32_t a4 = 0, a6 = 0;

	compressed_index = (uint16_t)((uint32_t)compressed_index << 2);
	if ((compressed_index & 0x200u) != 0u)
	{
		a6 = TABLE32(data_019ad2, compressed_index & 0x1FFu);
		for (;;)
		{
			a4 = mem_read32(a6);
			a6 += 4u;
			d6 = mem_read8(a6);
			a6++;
			for (;;)
			{
				d7 = mem_read8(a6);
				a6++;
				if (d7 == 0x7Eu)
				{
					r52 = a4;
					r82 = d6;
					return a6;
				}
				if (d7 == 0x7Fu)
					break;
				mem_write8(a4, d6);
				a4++;
				mem_write8(a4, 0x10u);
				a4++;
			}
		}
	}
	a6 = TABLE32(data_019ad2, compressed_index);
	for (;;)
	{
		a4 = mem_read32(a6);
		a6 += 4u;
		d6 = mem_read8(a6);
		a6++;
		for (;;)
		{
			d7 = mem_read8(a6);
			a6++;
			if (d7 == 0x7Eu)
			{
				r52 = a4;
				r82 = d6;
				return a6;
			}
			if (d7 == 0x7Fu)
				break;
			mem_write8(a4, d6);
			a4++;
			mem_write8(a4, d7 - 0x30u);
			a4++;
		}
	}
	unreachable();
}

/* Unused: An empty function body with no operations. */
void unreached_05acfa(void)
{
}

/* Sets layer priorities, clears the scroll layer tiles, initialises the scroll state and tile RAM
   pattern, then dispatches the stage's display scripts and stores the resulting command stream. */
void init_display_for_stage(uint16_t count, uint32_t *p_scroll_index, uint32_t *p_command_stream)
{
	uint32_t command_stream = 0, ignored = 0;

	io_write8(PRIORITY_5C0709, 0x2Cu);
	io_write8(PRIORITY_5C0707, 0x34u);
	io_write8(TILES_603B00, 0x70u);
	io_write8(TILES_603E00, 0x32u);
	clear_scroll_layer_tiles(count);
	init_scroll_state(p_scroll_index, &ignored);
	init_tile_ram_pattern();
	command_stream = tile_map_0a56a4_ADDRESS;
	dispatch_display_command(command_stream);
	command_stream = tile_map_0a59f0_ADDRESS;
	command_stream = dispatch_display_command(command_stream);
	unk_1060AC = 0u;
	*p_command_stream = command_stream;
}

/* Sets layer priorities, reads tile values from the protection map, clears the scroll tiles, initialises
   the scroll state, then dispatches the display script and stores the command stream. */
void init_display_with_protection(uint16_t protection_index, uint32_t *p_scroll_index, uint32_t *p_command_stream)
{
	uint16_t d7 = 0;
	uint32_t a1 = 0, command_stream = 0, ignored = 0;
	uint32_t stack = 0;

	io_write8(PRIORITY_5C0709, 0x34u);
	io_write8(PRIORITY_5C0707, 0x2Cu);
	unk_105A0A = protection_index;
	unk_1058FC = 0x6000u;
	d7 = (uint16_t)(io_read16(PROTECTION_1C0800) * 6u);
	a1 = protection_map_records_ADDRESS + (int16_t)d7;
	io_write8(TILES_603B00, DATA8(a1));
	a1++;
	io_write8(TILES_603E00, DATA8(a1));
	stack = a1 + 1u;
	clear_scroll_layer_tiles(d7);
	init_scroll_state(p_scroll_index, &ignored);
	init_tile_ram_pattern();
	command_stream = DATA32(stack);
	command_stream = dispatch_display_command(command_stream);
	unk_1060AC = 0u;
	*p_command_stream = command_stream;
}

/* Accumulates the scroll positions and speeds for the scroll layers, then ticks the camera and updates
   the scroll accumulators for the next frame. */
uint32_t update_scroll_accumulators(void)
{
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	unk_106012 += unk_1040F8;
	unk_106186 += unk_1040FC;
	unk_10601A += unk_104100;
	unk_10618A += unk_104104;
	unk_106122 += (uint32_t)(int16_t)unk_10612A << 8;
	unk_106164 += (uint32_t)(int16_t)unk_10612C << 8;
	unk_106126 += (uint32_t)(int16_t)unk_10612E << 8;
	unk_106168 += (uint32_t)(int16_t)unk_106130 << 8;
	tick_scroll_camera_position(&ignored, &ignored_2, &ignored_3);
	update_scroll_accumulator_pair(&d0, &ignored_2);
	return d0;
}

/* Loads the background tile layer and then draws the next tile layer if its scroll position is visible
   on screen. */
void render_scroll_tile_layers(void)
{
	uint32_t scroll_pointer = 0, scroll_position = 0, table_pointer = 0;

	load_background_layer();
	table_pointer = unk_106036_ADDRESS;
	scroll_position = unk_10601A;
	scroll_pointer = unk_104100_ADDRESS;
	load_tile_layer_if_visible(scroll_position, table_pointer, scroll_pointer);
}

/* Loads the background tile layer record from the stage table and draws it if the layer is visible on
   screen. */
void load_background_layer(void)
{
	uint32_t scroll_pointer = 0, scroll_position = 0, table_pointer = 0;

	table_pointer = unk_106032_ADDRESS;
	scroll_position = unk_106012;
	scroll_pointer = unk_1040F8_ADDRESS;
	load_tile_layer_if_visible(scroll_position, table_pointer, scroll_pointer);
}

/* Reads a tile layer record from a table and, if the layer's scroll position is on screen, fills the
   tile RAM layers with its data. */
void load_tile_layer_if_visible(uint32_t scroll_position, uint32_t table_pointer, uint32_t scroll_pointer)
{
	uint16_t count = 0, row_stride = 0, rows_per_plane = 0;
	uint32_t a1 = 0, a4 = 0, command_stream = 0, d1 = 0, source_data = 0, tile_ram_limit = 0;

	a1 = mem_read32(table_pointer);
	d1 = mem_read32(a1);
	a1 += 4u;
	if (d1 == 0xFFFFFFFFu)
		return;
	if ((int16_t)mem_read16(scroll_pointer) < 0)
	{
		if (scroll_position <= d1)
		{
			a4 = mem_read32(a1);
			a1 += 4u;
			tile_ram_limit = mem_read32(a1);
			a1 += 4u;
			source_data = mem_read32(a1);
			a1 += 4u;
			rows_per_plane = mem_read8(a1);
			a1++;
			count = mem_read8(a1);
			a1++;
			row_stride = mem_read16(a1);
			a1 += 2u;
			command_stream = mem_read32(a1);
			mem_write32(table_pointer, a1 + 4u);
			r52 = a4;
			r67 = 0u;
			fill_tile_ram_layers(tile_ram_limit, count, rows_per_plane, row_stride, a4, source_data, command_stream);
		}
	}
	else if (d1 <= scroll_position)
	{
		a4 = mem_read32(a1);
		a1 += 4u;
		tile_ram_limit = mem_read32(a1);
		a1 += 4u;
		source_data = mem_read32(a1);
		a1 += 4u;
		rows_per_plane = mem_read8(a1);
		a1++;
		count = mem_read8(a1);
		a1++;
		row_stride = mem_read16(a1);
		a1 += 2u;
		command_stream = mem_read32(a1);
		mem_write32(table_pointer, a1 + 4u);
		r52 = a4;
		r67 = 0u;
		fill_tile_ram_layers(tile_ram_limit, count, rows_per_plane, row_stride, a4, source_data, command_stream);
		return;
	}
}

/* Steps through a list of wave commands, executing each one (set priority, fill palette, or play a
   sound) when the countdown reaches one. */
void run_wave_command_list(uint32_t command_list)
{
	uint16_t d0 = 0;
	uint8_t t1 = 0;
	uint32_t jump_target = 0;

	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 == 1u)
	{
		command_list += unk_10400D * 6u;
		d0 = mem_read16(command_list);
		command_list += 2u;
		if (d0 != 0xFFFFu)
		{
			unk_10400C = (uint8_t)d0;
			jump_target = mem_read32(command_list);
			switch (jump_target)
			{
			case set_priority_layer_four_ADDRESS:
				set_priority_layer_four();
				break;
			case fill_palette_with_black_ADDRESS:
				fill_palette_with_black();
				break;
			case set_priority_layer_four_alt_ADDRESS:
				set_priority_layer_four_alt();
				break;
			case fill_palette_with_white_ADDRESS:
				fill_palette_with_white();
				break;
			case set_priority_layer_four_max_ADDRESS:
				set_priority_layer_four_max();
				break;
			}
			unk_10400D++;
		}
	}
}
