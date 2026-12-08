/**
 *    Name:        game_03.c
 *    Description: the game's functions, part 03 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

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

/* Looks up a test-mode text entry from the rom_test_texts table, decompressing or reading a hex word
   depending on the index range. */
uint32_t load_test_text_entry(uint16_t text_index)
{
	uint32_t extend = 0;
	uint32_t data_pointer = 0, entry_table = 0, ignored = 0;

	text_index = (uint16_t)((uint32_t)text_index << 2);
	if ((text_index & 0x200u) != 0u)
	{
		entry_table = TABLE32(rom_test_texts, text_index & 0x1FFu);
		return decompress_text_entry(entry_table);
	}
	data_pointer = TABLE32(rom_test_texts, (uint32_t)(int16_t)text_index);
	read_hex_word_from_data(&ignored, &data_pointer, &extend);
	return data_pointer;
}

/* Reads a 32-bit hex word from the data stream at the current pointer, stores it through the output
   pointer, advances past a trailing byte, and calls read_hex_nibbles to continue parsing. */
void read_hex_word_from_data(uint32_t *p_hex_value, uint32_t *p_data_pointer, uint32_t *p_extend)
{
	uint32_t data_pointer = *p_data_pointer;
	uint32_t extend = *p_extend;

	*p_hex_value = mem_read32(data_pointer);
	r52 = *p_hex_value;
	data_pointer += 4u;
	r82 = mem_read8(data_pointer);
	data_pointer++;
	*p_data_pointer = data_pointer;
	read_hex_nibbles_from_data(p_hex_value, p_data_pointer, &extend);
	*p_extend = extend;
}

/* Reads hex-encoded nibble pairs from the data stream into a 32-bit value, writing each decoded byte
   pair to the output address, until it hits a 0x3F terminator or a 0x2F recursive call. */
void read_hex_nibbles_from_data(uint32_t *p_hex_value, uint32_t *p_data_pointer, uint32_t *p_extend)
{
	uint32_t hex_value = *p_hex_value;
	uint32_t extend = *p_extend;
	uint32_t carry = 0;
	uint8_t d7 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	for (;;)
	{
		d7 = mem_read8(*p_data_pointer);
		(*p_data_pointer)++;
		if (d7 == 0x3Fu)
			break;
		if (d7 == 0x2Fu)
		{
			read_hex_word_from_data(&hex_value, p_data_pointer, &extend);
			break;
		}
		if (d7 == 0x5Bu)
		{
			t1 = (hex_value & ~0xFFFFu) | (r52 & 0xFFFFu);
			hex_value = ((hex_value & ~0xFFFFu) | (r52 & 0xFFFFu)) + 1u;
			mem_write8(t1, r82 | 1u);
			t2 = hex_value;
			hex_value++;
			r52 = hex_value;
			mem_write8(t2, 0xEDu);
			continue;
		}
		carry = d7 < 0x30u;
		extend = carry;
		t3 = (hex_value & ~0xFFFFu) | (r52 & 0xFFFFu);
		hex_value = ((hex_value & ~0xFFFFu) | (r52 & 0xFFFFu)) + 1u;
		mem_write8(t3, r82);
		t4 = hex_value;
		hex_value++;
		r52 = hex_value;
		mem_write8(t4, d7 - 0x30u);
	}
	*p_hex_value = hex_value;
	*p_extend = extend;
}

/* Decompresses a text entry from the table, writing character bytes interleaved with a spacing value
   until the end marker is reached. */
uint32_t decompress_text_entry(uint32_t entry_table)
{
	uint8_t d6 = 0, d7 = 0;
	uint32_t a4 = 0;

	for (;;)
	{
		a4 = mem_read32(entry_table);
		entry_table += 4u;
		d6 = mem_read8(entry_table);
		entry_table++;
		for (;;)
		{
			d7 = mem_read8(entry_table);
			entry_table++;
			if (d7 == 0x3Fu)
			{
				r52 = a4;
				r82 = d6;
				return entry_table;
			}
			if (d7 == 0x2Fu)
				break;
			mem_write8(a4, d6);
			a4++;
			mem_write8(a4, 0x10u);
			a4++;
		}
	}
	unreachable();
}

/* Walks a display command list, dispatching each bit-flagged entry to copy tiles, load map sections, or
   handle metatile blocks and display commands until the list is done. */
void execute_display_command_list(uint8_t command_flags, uint32_t *p_tile_ram_base, uint32_t *p_source_pointer, uint32_t *p_command_stream)
{
	uint32_t tile_ram_base = *p_tile_ram_base;
	uint32_t command_stream = *p_command_stream;
	uint32_t a3 = 0, ignored = 0, source_pointer = 0;

	unk_104138 = command_flags;
	if (command_flags != 0u)
	{
		a3 = unk_104132;
		if ((command_flags & 1u) != 0u)
		{
			command_stream = mem_read32(a3);
			a3 += 4u;
			command_stream = copy_text_tile_block(tile_ram_base, *p_source_pointer, command_stream);
		}
		if ((unk_104138 & 2u) != 0u)
		{
			command_stream = mem_read32(a3);
			a3 += 4u;
			load_upper_small_map_section(tile_ram_base, p_source_pointer, &command_stream);
		}
		if ((unk_104138 & 4u) != 0u)
		{
			command_stream = mem_read32(a3);
			a3 += 4u;
			load_lower_small_map_section(tile_ram_base, p_source_pointer, &command_stream);
		}
		if ((unk_104138 & 8u) != 0u)
		{
			command_stream = mem_read32(a3);
			a3 += 4u;
			load_upper_large_map_section(tile_ram_base, p_source_pointer, &command_stream);
		}
		if ((unk_104138 & 0x10u) != 0u)
		{
			command_stream = mem_read32(a3);
			a3 += 4u;
			load_lower_large_map_section(tile_ram_base, p_source_pointer, &command_stream);
		}
		if ((unk_104138 & 0x20u) != 0u)
		{
			command_stream = mem_read32(a3);
			a3 += 4u;
			load_metatile_block(&tile_ram_base, p_source_pointer, &command_stream);
		}
		if ((unk_104138 & 0x40u) != 0u)
		{
			command_stream = mem_read32(a3);
			a3 += 4u;
			command_stream = dispatch_display_command(command_stream);
		}
	}
	else
	{
		a3 = 0x8DFEu + (uint16_t)((uint32_t)unk_104301 << 3);
		source_pointer = DATA32(a3);
		a3 += 4u;
		load_upper_large_map_section(tile_ram_base, &ignored, &source_pointer);
		command_stream = DATA32(a3);
		load_lower_large_map_section(tile_ram_base, p_source_pointer, &command_stream);
	}
	unk_104136--;
	r51 = a3;
	*p_tile_ram_base = tile_ram_base;
	*p_command_stream = command_stream;
}

/* Updates or loads wave tile data depending on the mode flag, then decrements the wave display counter. */
void update_wave_display(uint8_t mode, uint32_t *p_tile_data, uint32_t *p_source_data)
{
	unk_104138 = mode;
	if ((mode & 1u) == 0u)
		update_wave_tile_display(p_tile_data, p_source_data);
	else
		load_wave_tile_data(p_tile_data, p_source_data);
	unk_104136--;
}

/* Expands a text block from the stage text table, decompressing each entry by interleaving a fill byte
   with source bytes and advancing the output and table pointers. */
void expand_text_block(uint16_t text_index, uint32_t *p_output_end, uint32_t *p_table_end)
{
	uint8_t d6 = 0, d7 = 0;
	uint16_t count = 0, count_2 = 0;
	uint32_t a4 = 0, output_end = 0, table_end = 0;
	uint16_t t1 = 0, t2 = 0;

	table_end = stage_texts[text_index & 0x3FFFu];
	count = mem_read16(table_end);
	table_end += 2u;
	output_end = table_end + (int16_t)(count * 6u);
	count = (uint16_t)((count & ~0xFFu) | (uint8_t)(count - 1u));
	do
	{
		a4 = mem_read32(table_end);
		table_end += 4u;
		count_2 = mem_read8(table_end);
		count_2 = (uint8_t)(count_2 - 1u);
		table_end++;
		d7 = mem_read8(table_end);
		table_end++;
		do
		{
			d6 = mem_read8(output_end);
			mem_write8(a4, d7);
			a4++;
			mem_write8(a4, d6);
			t1 = count_2 - 1u;
			count_2 = t1;
			output_end++;
			a4++;
		} while (t1 != 0xFFFFu);
		t2 = count - 1u;
		count = t2;
	} while (t2 != 0xFFFFu);
	r52 = a4;
	r74 = count;
	r76 = count_2;
	r82 = d6;
	*p_output_end = output_end;
	*p_table_end = table_end;
}

/* Loads a text entry for the stage display, choosing between the stage number, a score, or a default
   text depending on the current state flags. */
void load_stage_text_entry(uint32_t *p_vram_base, uint32_t *p_text_entry)
{
	uint8_t bcd_count = 0, digit_value = 0;
	uint16_t text_index = 0;
	uint32_t ignored = 0, vram_base = 0;

	text_index = 4u;
	if (unk_104380 != 0u)
		*p_text_entry = load_test_text_entry(text_index);
	else if (unk_104044 == 0u)
	{
		text_index = 3u;
		*p_text_entry = load_test_text_entry(text_index);
	}
	else
	{
		text_index = 0u;
		load_test_text_entry(text_index);
		bcd_count = unk_104044;
		r76 = 6u;
		digit_value = 6u;
		vram_base = rom_test_texts_0 + 0xEu;
		draw_digit_row_with_priority(digit_value, bcd_count, vram_base, &ignored, p_vram_base, p_text_entry);
	}
}

/* Draws one or more rows of score digits at the text area, using draw_six_digit_score for a two-digit
   score or init_text_line for each remaining row. */
void draw_score_line(uint32_t *p_bcd_result, uint32_t *p_hex_result)
{
	uint8_t d5 = 0;
	uint16_t d7 = 0;
	uint32_t a4 = 0, destination = 0;
	uint8_t saved_unk = 0;
	uint8_t t1 = 0;

	destination = TILE_RAM + 0x208u;
	r52 = TILE_RAM + 0x208u;
	pad_text_line(destination);
	d5 = mem_read8(0u);
	r79 = d5;
	if (d5 <= 1u)
		return;
	d5--;
	if (d5 > 4u)
	{
		a4 = TILE_RAM + 0x208u;
		a4 = init_text_line(a4);
		saved_unk = unk_104131;
		unk_104131 = 0u;
		d7 = mem_read8(0u);
		d7 = (uint8_t)(d7 - 1u);
		a4 = (a4 & ~0xFFFFu) | (r52 & 0xFFFFu);
		draw_six_digit_score(d7, a4, p_bcd_result, p_hex_result);
		unk_104131 = saved_unk;
		return;
	}
	a4 = TILE_RAM + 0x208u;
	r52 = TILE_RAM + 0x208u;
	do
	{
		a4 = (a4 & ~0xFFFFu) | (r52 & 0xFFFFu);
		a4 = init_text_line(a4);
		t1 = d5;
		d5 = (uint8_t)(t1 - 1u);
	} while (t1 != 1u);
	r79 = d5;
}

/* Writes a zero byte and a spacing byte at the destination to start a new text line. */
uint32_t init_text_line(uint32_t destination)
{
	uint32_t t1 = 0;

	io_write8(destination, 0u);
	destination++;
	t1 = destination;
	destination++;
	r52 = destination;
	io_write8(t1, 0x78u);
	return destination;
}

/* Pads three character-spacing pairs with a zero value and a fixed spacing byte after the current write
   position. */
void pad_text_line(uint32_t destination)
{
	uint8_t d6 = 0, d7 = 0;
	uint16_t count = 0;
	uint16_t t3 = 0;
	uint32_t t1 = 0, t2 = 0;

	count = 3u;
	d7 = 0x10u;
	d6 = 0u;
	do
	{
		t1 = (destination & ~0xFFFFu) | (r52 & 0xFFFFu);
		destination = ((destination & ~0xFFFFu) | (r52 & 0xFFFFu)) + 1u;
		mem_write8(t1, d6);
		t2 = destination;
		destination++;
		r52 = destination;
		mem_write8(t2, d7);
		t3 = count - 1u;
		count = t3;
	} while (t3 != 0xFFFFu);
	r82 = d6;
}

/* Draws stage score digits for the current stage, storing the stage index and selecting the font table
   and text data stream for the stage display. */
void draw_stage_score_header(uint8_t stage_index, uint32_t *p_font_table, uint32_t *p_data_stream)
{
	uint8_t flags = 0, glyph_index = 0;
	uint16_t digit_value = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0;

	if ((int8_t)stage_index < 0)
	{
		digit_value = 0x8Au;
		draw_stage_score_digits(digit_value, &ignored, &ignored_2);
		digit_value = 0x82u;
		draw_stage_score_digits(digit_value, p_font_table, p_data_stream);
		return;
	}
	unk_104138 = stage_index;
	if (unk_10430B != 0u)
	{
		digit_value = 0xAu;
		draw_stage_score_digits(digit_value, &ignored, &ignored_2);
	}
	digit_value = 2u;
	draw_stage_score_digits(digit_value, &ignored, p_data_stream);
	a4 = stage_texts_2 + 0xCu;
	r52 = a4;
	glyph_index = (uint8_t)(unk_104300 + 1u + unk_104138);
	*p_font_table = font_0090ec_ADDRESS;
	r76 = (uint8_t)((uint32_t)rom_009E26 << 5);
	flags = (uint8_t)r76;
	write_text_glyph(flags, glyph_index, a4, *p_font_table);
}

/* Clears the text buffer used for drawing text on screen. */
void clear_text_buffer(void)
{
}

/* Draws record digits for the test mode display and loads the corresponding test text entry. */
uint32_t draw_test_mode_record_entry(void)
{
	uint16_t text_index = 0;
	uint32_t buffer = 0, record = 0;

	if (unk_104395 == 0u)
	{
		buffer = rom_008FD4 + 0xFu;
		record = unk_10439A_ADDRESS;
		draw_record_digits_with_blanks(buffer, record);
		text_index = 6u;
		return load_test_text_entry(text_index);
	}
	buffer = rom_008FD4 + 0xFu;
	record = unk_10439A_ADDRESS;
	draw_record_digits_with_blanks(buffer, record);
	buffer = rom_test_texts_7 + 0xFu;
	record = unk_104396_ADDRESS;
	draw_record_digits_with_blanks(buffer, record);
	text_index = 7u;
	return load_test_text_entry(text_index);
}

/* Selects the font size from the upper bits of the value and draws or clears the stage score digits from
   the stage text data stream. */
void draw_stage_score_digits(uint16_t digit_value, uint32_t *p_font_table, uint32_t *p_data_stream)
{
	uint16_t d5 = 0;
	uint32_t ignored = 0;

	d5 = (digit_value >> 4) & 4u;
	*p_font_table = font_table_0090e4[d5 / 4u];
	if ((digit_value & 0x80u) != 0u)
	{
		*p_data_stream = stage_texts[digit_value & 0x3Fu];
		r79 = d5;
		clear_sprites_to_terminator(&ignored, p_data_stream);
		return;
	}
	*p_data_stream = stage_texts[digit_value & 0x3Fu];
	r79 = d5;
	draw_sprite_digits(*p_font_table, &ignored, p_data_stream);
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

/* Walks a data stream clearing sprite pairs with clear_sprite_pair until it reaches the 0x3F terminator
   byte, outputting the final VRAM position and stream pointer. */
void clear_sprites_to_terminator(uint32_t *p_output_vram_pos, uint32_t *p_data_stream)
{
	uint32_t data_stream = *p_data_stream;
	uint8_t clear_count = 0, d6 = 0;
	uint32_t output_vram_pos = 0;

	for (;;)
	{
		output_vram_pos = mem_read32(data_stream);
		r52 = output_vram_pos;
		data_stream += 5u;
		for (;;)
		{
			d6 = mem_read8(data_stream);
			data_stream++;
			if (d6 == 0x3Fu)
			{
				r82 = d6;
				*p_output_vram_pos = output_vram_pos;
				*p_data_stream = data_stream;
				return;
			}
			if (d6 == 0x2Fu)
				break;
			clear_count = (uint8_t)(r79 & 0xFFu);
			output_vram_pos = (output_vram_pos & ~0xFFFFu) | (r52 & 0xFFFFu);
			output_vram_pos = clear_sprite_pair(clear_count, output_vram_pos);
		}
	}
}

/* Clears one or two sprites at the tile RAM position to color zero with priority 0x10 and advances the
   pointer. */
uint32_t clear_sprite_pair(uint8_t clear_count, uint32_t tile_ram)
{
	uint32_t t1 = 0, t2 = 0;

	if (clear_count != 0u)
	{
		mem_write8(tile_ram + 0x80u, 0u);
		mem_write8(tile_ram + 0x81u, 0x10u);
		mem_write8(tile_ram, 0u);
		tile_ram++;
		mem_write8(tile_ram, 0x10u);
		tile_ram++;
		mem_write8(tile_ram + 0x80u, 0u);
		mem_write8(tile_ram + 0x81u, 0x10u);
		mem_write8(tile_ram, 0u);
		tile_ram++;
		t1 = tile_ram;
		tile_ram++;
		r52 = tile_ram;
		mem_write8(t1, 0x10u);
		return tile_ram;
	}
	mem_write8(tile_ram + 0x80u, 0u);
	mem_write8(tile_ram + 0x81u, 0x10u);
	mem_write8(tile_ram, 0u);
	tile_ram++;
	t2 = tile_ram;
	tile_ram++;
	r52 = tile_ram;
	mem_write8(t2, 0x10u);
	return tile_ram;
}

/* Loads the VRAM position from the record, advances past it, and draws a mixed string of character
   glyphs and sprite digits. */
void draw_mixed_score_record(uint32_t record, uint32_t *p_vram_position, uint32_t *p_font_table)
{
	*p_vram_position = mem_read32(record);
	r52 = *p_vram_position;
	record += 4u;
	draw_mixed_digit_record(record, p_vram_position, p_font_table);
}

/* Reads two control bytes from the record and draws a mixed string of character glyphs and sprite digits
   from the remaining data. */
void draw_mixed_digit_record(uint32_t record, uint32_t *p_vram_position, uint32_t *p_font_table)
{
	uint8_t font_index = 0, is_sprite = 0;

	is_sprite = mem_read8(record);
	record++;
	font_index = mem_read8(record);
	record++;
	draw_mixed_digit_string(is_sprite, font_index, record, p_vram_position, p_font_table);
}

/* Reads a VRAM position and glyph count from the command data, then clears the matching sprite digit
   pairs at that position. */
void clear_score_display(uint32_t command_data)
{
	uint32_t a4 = 0;

	a4 = mem_read32(command_data);
	r52 = a4;
	command_data += 5u;
	r79 = mem_read8(command_data);
	command_data++;
	clear_sprite_digits(a4, command_data);
}

/* Draws a mixed string of character glyphs and sprite digits from the data stream, switching from glyph
   mode to sprite-digit mode when it hits the separator byte. */
void draw_mixed_digit_string(uint8_t is_sprite, uint16_t font_index, uint32_t data_stream, uint32_t *p_vram_position, uint32_t *p_font_table)
{
	uint8_t d6 = 0;

	font_index = (uint16_t)((font_index & 1u) << 2);
	*p_font_table = font_table_0090e4[font_index / 4u];
	r76 = (uint8_t)((uint32_t)is_sprite << 5);
	for (;;)
	{
		d6 = mem_read8(data_stream);
		data_stream++;
		if (d6 == 0x3Fu)
		{
			return;
		}
		if (d6 == 0x2Fu)
			break;
		d6 -= 0x30u;
		*p_vram_position = draw_sprite_or_glyph((uint8_t)font_index, d6, *p_vram_position, *p_font_table);
	}
	r79 = font_index;
	draw_sprite_digits(*p_font_table, p_vram_position, &data_stream);
}

/* Reads digit glyphs from the data stream and clears matching sprite pairs at the tile RAM position
   until it reaches the terminator. */
uint32_t clear_sprite_digits(uint32_t vram_position, uint32_t data_stream)
{
	uint8_t clear_count = 0, d6 = 0;
	uint32_t a4 = 0;

	for (;;)
	{
		d6 = mem_read8(data_stream);
		data_stream++;
		if (d6 == 0x3Fu)
			return vram_position;
		if (d6 == 0x2Fu)
			break;
		clear_count = (uint8_t)(r79 & 0xFFu);
		vram_position = (vram_position & ~0xFFFFu) | (r52 & 0xFFFFu);
		vram_position = clear_sprite_pair(clear_count, vram_position);
	}
	clear_sprites_to_terminator(&a4, &data_stream);
	return a4;
}

/* Draws a stage's text block from its stage-text table, clearing blank cells and writing glyphs for the
   ones with sprite data, until it reaches the end marker. */
void draw_stage_text_block(uint8_t stage_index, uint32_t *p_sprite_table, uint32_t *p_end_pointer)
{
	uint8_t d6_2 = 0, priority = 0;
	uint16_t d6 = 0;
	uint32_t a4 = 0, end_pointer = 0;

	*p_sprite_table = draw_score_with_font_ADDRESS;
	if ((stage_index & 0x80u) != 0u)
	{
		end_pointer = stage_texts_33[stage_index & 0x7Fu];
		for (;;)
		{
			a4 = mem_read32(end_pointer);
			r52 = a4;
			end_pointer += 5u;
			for (;;)
			{
				d6_2 = mem_read8(end_pointer);
				end_pointer++;
				if (d6_2 == 0x3Fu)
				{
					r82 = d6_2;
					*p_end_pointer = end_pointer;
					return;
				}
				if (d6_2 == 0x2Fu)
					break;
				a4 = (a4 & ~0xFFFFu) | (r52 & 0xFFFFu);
				a4 = clear_sprite_quad_large(a4);
			}
		}
	}
	end_pointer = stage_texts_33[stage_index & 0x7Fu];
	for (;;)
	{
		a4 = mem_read32(end_pointer);
		r52 = a4;
		end_pointer += 4u;
		r76 = (uint8_t)((uint32_t)mem_read8(end_pointer) << 5);
		end_pointer++;
		for (;;)
		{
			d6 = mem_read8(end_pointer);
			end_pointer++;
			if (d6 == 0x3Fu)
			{
				r82 = d6;
				*p_end_pointer = end_pointer;
				return;
			}
			if (d6 == 0x2Fu)
				break;
			d6 = (uint8_t)(d6 - 0x30u);
			priority = (uint8_t)(r76 & 0xFFu);
			a4 = (a4 & ~0xFFFFu) | (r52 & 0xFFFFu);
			a4 = draw_sprite_quad_large(priority, d6, a4, *p_sprite_table);
		}
	}
}

/* Writes two quads of sprite data from the tile table into tile RAM at four layer offsets, applies
   priority, and advances the tile pointer. */
uint32_t draw_sprite_quad_large(uint8_t priority, uint16_t sprite_index, uint32_t tile_ram, uint32_t tile_data)
{
	uint8_t d7 = 0;
	uint32_t t1 = 0;

	if (sprite_index == 0xFEu)
	{
		tile_ram += 4u;
		r52 = tile_ram;
		return tile_ram;
	}
	d7 = (uint8_t)priority;
	if (sprite_index != 0x10u)
	{
		d7 += 0x1Eu;
		if (sprite_index <= 9u)
			d7++;
	}
	sprite_index = (uint16_t)((uint32_t)sprite_index << 3);
	mem_write8(tile_ram + 0x180u, d7);
	mem_write8(tile_ram + 0x181u, mem_read8(tile_data + 3u + sprite_index));
	mem_write8(tile_ram + 0x100u, d7);
	mem_write8(tile_ram + 0x101u, mem_read8(tile_data + 2u + sprite_index));
	mem_write8(tile_ram + 0x80u, d7);
	mem_write8(tile_ram + 0x81u, mem_read8(tile_data + 1u + sprite_index));
	mem_write8(tile_ram, d7);
	tile_ram++;
	mem_write8(tile_ram, mem_read8(tile_data + sprite_index));
	tile_ram++;
	mem_write8(tile_ram + 0x180u, d7);
	mem_write8(tile_ram + 0x181u, mem_read8(tile_data + 7u + sprite_index));
	mem_write8(tile_ram + 0x100u, d7);
	mem_write8(tile_ram + 0x101u, mem_read8(tile_data + 6u + sprite_index));
	mem_write8(tile_ram + 0x80u, d7);
	mem_write8(tile_ram + 0x81u, mem_read8(tile_data + 5u + sprite_index));
	mem_write8(tile_ram, d7);
	tile_ram++;
	t1 = tile_ram;
	tile_ram++;
	r52 = tile_ram;
	mem_write8(t1, mem_read8(tile_data + 4u + sprite_index));
	return tile_ram;
}

/* Clears two quads of sprite data at four layer offsets in tile RAM to color zero with priority 0x10 and
   advances the tile pointer. */
uint32_t clear_sprite_quad_large(uint32_t tile_ram)
{
	uint32_t t1 = 0;

	mem_write8(tile_ram + 0x180u, 0u);
	mem_write8(tile_ram + 0x181u, 0x10u);
	mem_write8(tile_ram + 0x100u, 0u);
	mem_write8(tile_ram + 0x101u, 0x10u);
	mem_write8(tile_ram + 0x80u, 0u);
	mem_write8(tile_ram + 0x81u, 0x10u);
	mem_write8(tile_ram, 0u);
	tile_ram++;
	mem_write8(tile_ram, 0x10u);
	tile_ram++;
	mem_write8(tile_ram + 0x180u, 0u);
	mem_write8(tile_ram + 0x181u, 0x10u);
	mem_write8(tile_ram + 0x100u, 0u);
	mem_write8(tile_ram + 0x101u, 0x10u);
	mem_write8(tile_ram + 0x80u, 0u);
	mem_write8(tile_ram + 0x81u, 0x10u);
	mem_write8(tile_ram, 0u);
	tile_ram++;
	t1 = tile_ram;
	tile_ram++;
	r52 = tile_ram;
	mem_write8(t1, 0x10u);
	return tile_ram;
}

/* Unused: Draws sprite quads for each glyph in a text block at the given priority, reading a new tile
   address and priority when it hits a section separator. */
void unreached_009512(uint8_t priority, uint32_t tile_ram, uint32_t text_data)
{
	uint16_t d6 = 0;
	uint32_t tile_data = 0;

	tile_data = draw_score_with_font_ADDRESS;
	priority = (uint8_t)((uint32_t)priority << 5);
	for (;;)
	{
		d6 = mem_read8(text_data);
		text_data++;
		if (d6 == 0x3Fu)
			break;
		if (d6 == 0x2Fu)
		{
			tile_ram = mem_read32(text_data);
			r52 = tile_ram;
			text_data += 4u;
			priority = (uint8_t)((uint32_t)mem_read8(text_data) << 5);
			text_data++;
			continue;
		}
		d6 = (uint8_t)(d6 - 0x30u);
		tile_ram = (tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu);
		tile_ram = draw_sprite_quad_large(priority, d6, tile_ram, tile_data);
	}
}

/* Unused: Clears sprite quads for each glyph in a text block, reading a new tile address at section
   separators, until the end marker. */
void unreached_00951e(uint32_t tile_ram, uint32_t text_data)
{
	uint8_t d6 = 0;

	for (;;)
	{
		d6 = mem_read8(text_data);
		text_data++;
		if (d6 == 0x3Fu)
			break;
		if (d6 == 0x2Fu)
		{
			tile_ram = mem_read32(text_data);
			r52 = tile_ram;
			text_data += 5u;
			continue;
		}
		tile_ram = (tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu);
		tile_ram = clear_sprite_quad_large(tile_ram);
	}
}

/* Converts a score value from BCD to hex and writes a font string at the text destination with the given
   priority. */
void draw_score_with_font(uint8_t priority, uint16_t score_value, uint32_t text_destination)
{
	uint32_t ignored = 0, ignored_2 = 0;

	score_value &= 0xFFu;
	memory_sp = memory_sp - 4u;
	convert_bcd_to_hex(score_value, &ignored, &ignored_2);
	memory_sp = memory_sp + 4u;
	write_font_string(priority, text_destination);
}

/* Unused: Converts a score value from BCD to hex, clears two sprite pairs at the text destination, then
   writes a font string at the given priority. */
void unreached_00952e(uint8_t priority, uint16_t score_value, uint32_t text_destination)
{
	uint32_t ignored = 0, ignored_2 = 0;

	score_value &= 0xFFu;
	memory_sp = memory_sp - 4u;
	convert_bcd_to_hex(score_value, &ignored, &ignored_2);
	mem_write8((text_destination & ~0xFFFFu) | (r52 & 0xFFFFu), 0u);
	mem_write8(((text_destination & ~0xFFFFu) | (r52 & 0xFFFFu)) + 1u, 0x10u);
	mem_write8(((text_destination & ~0xFFFFu) | (r52 & 0xFFFFu)) + 2u, 0u);
	mem_write8(((text_destination & ~0xFFFFu) | (r52 & 0xFFFFu)) + 3u, 0x10u);
	mem_write8(((text_destination & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x80u, 0u);
	mem_write8(((text_destination & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x81u, 0x10u);
	mem_write8(((text_destination & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x82u, 0u);
	mem_write8(((text_destination & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x83u, 0x10u);
	memory_sp = memory_sp + 4u;
	write_font_string(priority, text_destination);
}

/* Writes a string of font glyphs from the string pointer table to the text destination at the given
   priority, decrementing a character count for each glyph. */
void write_font_string(uint8_t priority, uint32_t text_destination)
{
	uint8_t flags = 0, glyph_index = 0;
	uint16_t count = 0;
	uint32_t a3 = 0, glyph_table = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0, t3 = 0;

	r76 = (uint8_t)((uint32_t)priority << 5);
	count = 1u;
	a3 = memory_sp;
	for (;;)
	{
		t1 = mem_read8(a3);
		glyph_index = t1;
		if (t1 != 0u)
		{
			do
			{
				glyph_index = mem_read8(a3);
				glyph_table = font_0090ec_ADDRESS;
				flags = (uint8_t)(r76 & 0xFFu);
				a3++;
				text_destination = write_text_glyph(flags, glyph_index, text_destination, glyph_table);
				t2 = count - 1u;
				count = t2;
			} while (t2 != 0xFFFFu);
			break;
		}
		a3++;
		t3 = count - 1u;
		count = t3;
		if (t3 == 0xFFFFu)
		{
			glyph_table = font_0090ec_ADDRESS;
			flags = (uint8_t)r76;
			write_text_glyph(flags, glyph_index, text_destination, glyph_table);
			break;
		}
	}
	memory_sp = a3 + 4u;
}

/* Unused: Converts a score value from BCD to hex and draws one row of font text sprites at the text
   destination with the given priority. */
void unreached_009592(uint8_t priority, uint16_t score_value, uint32_t text_destination)
{
	uint32_t ignored = 0, ignored_2 = 0;

	score_value &= 0xFFu;
	memory_sp = memory_sp - 4u;
	convert_bcd_to_hex(score_value, &ignored, &ignored_2);
	memory_sp = memory_sp + 4u;
	draw_font_text_row(priority, text_destination);
}

/* Clears two blocks of text tile rows to a blank pattern then draws one row of font sprites at the given
   priority. */
void clear_text_tile_and_draw_row(uint8_t priority, uint16_t score_value, uint32_t tile_ram_base)
{
	uint32_t ignored = 0, ignored_2 = 0;

	score_value = (uint16_t)score_value;
	memory_sp = memory_sp - 4u;
	convert_bcd_to_hex(score_value, &ignored, &ignored_2);
	mem_write8((tile_ram_base & ~0xFFFFu) | (r52 & 0xFFFFu), 0u);
	mem_write8(((tile_ram_base & ~0xFFFFu) | (r52 & 0xFFFFu)) + 1u, 0x10u);
	mem_write8(((tile_ram_base & ~0xFFFFu) | (r52 & 0xFFFFu)) + 2u, 0u);
	mem_write8(((tile_ram_base & ~0xFFFFu) | (r52 & 0xFFFFu)) + 3u, 0x10u);
	mem_write8(((tile_ram_base & ~0xFFFFu) | (r52 & 0xFFFFu)) + 4u, 0u);
	mem_write8(((tile_ram_base & ~0xFFFFu) | (r52 & 0xFFFFu)) + 5u, 0x10u);
	mem_write8(((tile_ram_base & ~0xFFFFu) | (r52 & 0xFFFFu)) + 6u, 0u);
	mem_write8(((tile_ram_base & ~0xFFFFu) | (r52 & 0xFFFFu)) + 7u, 0x10u);
	mem_write8(((tile_ram_base & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x80u, 0u);
	mem_write8(((tile_ram_base & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x81u, 0x10u);
	mem_write8(((tile_ram_base & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x82u, 0u);
	mem_write8(((tile_ram_base & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x83u, 0x10u);
	mem_write8(((tile_ram_base & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x84u, 0u);
	mem_write8(((tile_ram_base & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x85u, 0x10u);
	mem_write8(((tile_ram_base & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x86u, 0u);
	mem_write8(((tile_ram_base & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x87u, 0x10u);
	memory_sp = memory_sp + 4u;
	draw_font_text_row(priority, tile_ram_base);
}

/* Draws one row of font sprites from a stack table of glyph indices, using draw_sprite_quad_row for each
   glyph. */
void draw_font_text_row(uint8_t priority, uint32_t tile_ram)
{
	uint8_t sprite_index = 0;
	uint16_t count = 0;
	uint32_t a3 = 0, tile_data = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0, t3 = 0;

	priority = (uint8_t)((uint32_t)priority << 5);
	count = 1u;
	a3 = memory_sp;
	for (;;)
	{
		t1 = mem_read8(a3);
		sprite_index = t1;
		if (t1 != 0u)
		{
			do
			{
				sprite_index = mem_read8(a3);
				tile_data = font_0091b0_ADDRESS;
				a3++;
				tile_ram = draw_sprite_quad_row(priority, sprite_index, tile_ram, tile_data);
				t2 = count - 1u;
				count = t2;
			} while (t2 != 0xFFFFu);
			break;
		}
		a3++;
		t3 = count - 1u;
		count = t3;
		if (t3 == 0xFFFFu)
		{
			tile_data = font_0091b0_ADDRESS;
			draw_sprite_quad_row(priority, sprite_index, tile_ram, tile_data);
			break;
		}
	}
	memory_sp = a3 + 4u;
}

/* Clears a block of tile RAM for the score area, then draws five font sprite rows from a stack table,
   inserting a separator glyph at the third row. */
void draw_bonus_score_row(uint8_t priority, uint16_t bcd_value, uint32_t tile_ram)
{
	uint8_t sprite_index = 0;
	uint16_t count = 0;
	uint32_t a3 = 0, ignored = 0, ignored_2 = 0, tile_data = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0, t3 = 0;

	memory_sp = memory_sp - 4u;
	convert_bcd_to_hex(bcd_value, &ignored, &ignored_2);
	mem_write8((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu), 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 1u, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 2u, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 3u, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 4u, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 5u, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 6u, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 7u, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 8u, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 9u, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0xAu, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0xBu, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0xCu, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0xDu, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0xEu, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0xFu, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x10u, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x11u, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x12u, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x13u, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x14u, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x15u, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x80u, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x81u, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x82u, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x83u, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x84u, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x85u, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x86u, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x87u, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x88u, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x89u, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x8Au, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x8Bu, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x8Cu, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x8Du, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x8Eu, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x8Fu, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x90u, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x91u, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x92u, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x93u, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x94u, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0x95u, 0x10u);
	priority = (uint8_t)((uint32_t)priority << 5);
	count = 5u;
	a3 = memory_sp;
	for (;;)
	{
		t1 = mem_read8(a3);
		sprite_index = t1;
		if (t1 != 0u)
		{
			do
			{
				sprite_index = mem_read8(a3);
				tile_data = font_0091b0_ADDRESS;
				a3++;
				tile_ram = draw_sprite_quad_row(priority, sprite_index, tile_ram, tile_data);
				if (count == 3u)
				{
					sprite_index = 0xFCu;
					tile_data = font_0091b0_ADDRESS;
					tile_ram = draw_sprite_quad_row(priority, sprite_index, tile_ram, tile_data);
				}
				t2 = count - 1u;
				count = t2;
			} while (t2 != 0xFFFFu);
			break;
		}
		t3 = count - 1u;
		count = t3;
		a3++;
		if (t3 == 0xFFFFu)
		{
			tile_data = font_0091b0_ADDRESS;
			draw_sprite_quad_row(priority, sprite_index, tile_ram, tile_data);
			break;
		}
	}
	memory_sp = a3 + 4u;
}

/* Resets the sprite write position counter to zero. */
uint32_t reset_sprite_write_position(void)
{
	uint32_t d5 = 0;

	d5 = 0u;
	r79 = 0u;
	return d5;
}

/* Sets the sprite write position counter to its maximum value. */
uint32_t set_sprite_write_position_max(void)
{
	uint32_t d5 = 0;

	d5 = 0xFFFFFFFFu;
	r79 = 0xFFFFFFFFu;
	return d5;
}

/* Unused: Iterates over blocks in a table, drawing text pixels with fill_text_pixels for each row until
   a sentinel value ends the block. */
void unreached_00972c(uint8_t clear_flag, uint32_t block_table)
{
	uint8_t d4 = 0, pixel_colour = 0, pixel_row = 0;
	uint16_t d6 = 0;
	uint32_t pixel_data = 0;

	for (;;)
	{
		pixel_data = mem_read32(block_table);
		block_table += 4u;
		d4 = (uint8_t)((uint32_t)mem_read16(block_table) << 5);
		block_table += 2u;
		for (;;)
		{
			d6 = mem_read16(block_table);
			block_table += 2u;
			if (d6 == 0xFFFFu)
				return;
			if (d6 == 0u)
				break;
			pixel_colour = mem_read8(block_table - 2u) | d4;
			pixel_row = mem_read8(block_table - 1u);
			pixel_data = fill_text_pixels(clear_flag, pixel_colour, pixel_row, pixel_data);
		}
	}
}

/* Fills 4 pixels at two tile rows, clearing them to a fixed pattern or writing a colour and row value,
   then advances the pointer. */
uint32_t fill_text_pixels(uint8_t clear_flag, uint8_t pixel_colour, uint8_t pixel_row, uint32_t pixel_data)
{
	if ((uint8_t)clear_flag != 0u)
	{
		mem_write8(pixel_data, 0u);
		mem_write8(pixel_data + 1u, 0x10u);
		mem_write8(pixel_data + 2u, 0u);
		mem_write8(pixel_data + 3u, 0x10u);
		mem_write8(pixel_data + 0x80u, 0u);
		mem_write8(pixel_data + 0x81u, 0x10u);
		mem_write8(pixel_data + 0x82u, 0u);
		mem_write8(pixel_data + 0x83u, 0x10u);
		pixel_data += 4u;
		return pixel_data;
	}
	mem_write8(pixel_data, pixel_colour);
	mem_write8(pixel_data + 1u, pixel_row);
	pixel_row++;
	mem_write8(pixel_data + 2u, pixel_colour);
	mem_write8(pixel_data + 3u, pixel_row);
	pixel_row += 0xFu;
	mem_write8(pixel_data + 0x80u, pixel_colour);
	mem_write8(pixel_data + 0x81u, pixel_row);
	mem_write8(pixel_data + 0x82u, pixel_colour);
	mem_write8(pixel_data + 0x83u, pixel_row + 1u);
	pixel_data += 4u;
	return pixel_data;
}

/* Builds foreground and background colours for a character index and fills the matching tile RAM blocks
   selected by the low bits of the index. */
uint32_t fill_text_tile_rows(uint8_t char_index)
{
	uint32_t a6 = 0, d1 = 0, d2 = 0;

	load_char_palette(char_index, &d1, &d2, &a6);
	if ((char_index & 1u) != 0u)
	{
		a6 = TILE_RAM + 0x1000u;
		a6 = fill_text_rows_from_palette(d1, d2, a6);
	}
	if ((char_index & 2u) != 0u)
	{
		a6 = TILE_RAM + 0x2000u;
		a6 = fill_text_rows_from_palette_b(d1, d2, a6);
	}
	if ((char_index & 4u) != 0u)
	{
		a6 = TILE_RAM + 0x3000u;
		a6 = fill_text_rows_from_palette_b(d1, d2, a6);
	}
	unk_104136--;
	return a6;
}

/* Builds foreground and background colour words for a character from two palette tables and stores them
   for the text renderer. */
void load_char_palette(uint8_t char_index, uint32_t *p_foreground_word, uint32_t *p_background_word, uint32_t *p_palette_source)
{
	uint16_t d6 = 0;
	uint32_t background_word = 0, foreground_word = 0;

	*p_palette_source = data_009858_ADDRESS;
	d6 = (char_index & 0xF0u) >> 3;
	foreground_word = (uint16_t)((uint32_t)data_009858[d6] << 8) | data_009858[d6];
	foreground_word = (foreground_word << 16) | (foreground_word >> 16) | data_009858[d6];
	foreground_word = (foreground_word & ~0xFFFFu) | (uint16_t)(foreground_word << 8);
	r67 = foreground_word | data_009858[d6];
	background_word = (uint16_t)((uint32_t)rom_009859[d6] << 8) | rom_009859[d6];
	background_word = (background_word << 16) | (background_word >> 16) | rom_009859[d6];
	background_word = (background_word & ~0xFFFFu) | (uint16_t)(background_word << 8);
	r70 = background_word | rom_009859[d6];
	r82 = d6;
	*p_foreground_word = foreground_word;
	*p_background_word = background_word;
}

/* Fills eight rows of tile RAM at a tile address using the foreground and background colour words from
   the palette registers. */
uint32_t fill_text_rows_from_palette(uint32_t foreground_palette, uint32_t background_palette, uint32_t tile_address)
{
	foreground_palette = (foreground_palette & ~0xFFFFu) | (r67 & 0xFFFFu);
	background_palette = (background_palette & ~0xFFFFu) | (r70 & 0xFFFFu);
	r64 = 0x7Fu;
	r65 = 0x7Fu;
	return fill_text_rows(foreground_palette, background_palette, tile_address);
}

/* Fills eight rows of tile RAM at a tile address using the foreground and background colour words from
   the palette registers, second variant. */
uint32_t fill_text_rows_from_palette_b(uint32_t foreground_palette, uint32_t background_palette, uint32_t tile_address)
{
	foreground_palette = (foreground_palette & ~0xFFFFu) | (r67 & 0xFFFFu);
	background_palette = (background_palette & ~0xFFFFu) | (r70 & 0xFFFFu);
	r64 = 0x7Fu;
	r65 = 0x7Fu;
	return fill_text_rows(foreground_palette, background_palette, tile_address);
}

/* Writes foreground and background colour pairs into eight rows of tile RAM at a fixed stride, filling a
   block of text pixels. */
uint32_t fill_text_rows(uint32_t foreground_word, uint32_t background_word, uint32_t tile_address)
{
	uint16_t t1 = 0;

	do
	{
		io_write8(tile_address - 8u, foreground_word >> 24);
		io_write8(tile_address - 6u, foreground_word >> 16);
		io_write8(tile_address - 4u, foreground_word >> 8);
		io_write8(tile_address - 2u, foreground_word);
		io_write8(tile_address - 7u, background_word >> 24);
		io_write8(tile_address - 5u, background_word >> 16);
		io_write8(tile_address - 3u, background_word >> 8);
		io_write8(tile_address - 1u, background_word);
		io_write8(tile_address - 0x10u, foreground_word >> 24);
		io_write8(tile_address - 0xEu, foreground_word >> 16);
		io_write8(tile_address - 0xCu, foreground_word >> 8);
		io_write8(tile_address - 0xAu, foreground_word);
		io_write8(tile_address - 0xFu, background_word >> 24);
		io_write8(tile_address - 0xDu, background_word >> 16);
		io_write8(tile_address - 0xBu, background_word >> 8);
		io_write8(tile_address - 9u, background_word);
		io_write8(tile_address - 0x18u, foreground_word >> 24);
		io_write8(tile_address - 0x16u, foreground_word >> 16);
		io_write8(tile_address - 0x14u, foreground_word >> 8);
		io_write8(tile_address - 0x12u, foreground_word);
		io_write8(tile_address - 0x17u, background_word >> 24);
		io_write8(tile_address - 0x15u, background_word >> 16);
		io_write8(tile_address - 0x13u, background_word >> 8);
		io_write8(tile_address - 0x11u, background_word);
		io_write8(tile_address - 0x20u, foreground_word >> 24);
		io_write8(tile_address - 0x1Eu, foreground_word >> 16);
		io_write8(tile_address - 0x1Cu, foreground_word >> 8);
		io_write8(tile_address - 0x1Au, foreground_word);
		io_write8(tile_address - 0x1Fu, background_word >> 24);
		io_write8(tile_address - 0x1Du, background_word >> 16);
		io_write8(tile_address - 0x1Bu, background_word >> 8);
		io_write8(tile_address - 0x19u, background_word);
		tile_address -= 0x20u;
		t1 = ((r64 & 0xFFu) | (r65 & 0xFF00u)) - 1u;
		r64 = t1;
		r65 = r64;
	} while (t1 != 0xFFFFu);
	return tile_address;
}

/* Fills two text blocks in work RAM with a fixed colour and row pattern, clearing the display area. */
void clear_text_area(void)
{
	uint8_t d6 = 0, d7 = 0;
	uint16_t count = 0, count_2 = 0;
	uint32_t a6 = 0;
	uint16_t t1 = 0, t2 = 0;

	d6 = 0xC1u;
	d7 = 0xFDu;
	count = 2u;
	do
	{
		a6 = TABLE32(data_009892, (uint32_t)(int16_t)((uint32_t)count << 2));
		count_2 = 0x11u;
		do
		{
			mem_write8(a6, d6);
			mem_write8(a6 + 1u, d7);
			t1 = count_2 - 1u;
			count_2 = t1;
			a6 += 0x80u;
		} while (t1 != 0xFFFFu);
		t2 = count - 1u;
		count = t2;
	} while (t2 != 0xFFFFu);
}

/* Draws a mixed digit string from a wave screen data table and builds its character tiles into tile RAM. */
uint32_t draw_wave_screen_digits(uint16_t tile_index, uint8_t bank_number)
{
	uint8_t char_index = 0, font_index = 0, is_sprite = 0;
	uint32_t a4 = 0, d6 = 0, data_stream = 0, ignored = 0;
	uint16_t stack = 0, stack_4 = 0;

	tile_index = (uint16_t)tile_index;
	stack_4 = tile_index;
	stack = bank_number;
	a4 = data_009940[tile_index & 0x3FFFu];
	r52 = a4;
	is_sprite = 4u;
	font_index = 0u;
	data_stream = data_009950_ADDRESS;
	draw_mixed_digit_string(is_sprite, font_index, data_stream, &a4, &ignored);
	d6 = stack_4;
	r84 = d6;
	char_index = (uint8_t)stack;
	a4 = (a4 & ~0xFFFFu) | (r52 & 0xFFFFu);
	return build_char_tiles(d6, char_index, a4);
}

/* Builds character tile data from a pattern table, writing colour and pattern bytes into tile RAM for
   rendering. */
uint32_t build_char_tiles(uint32_t tile_base, uint8_t char_index, uint32_t tile_ram)
{
	uint8_t d7 = 0;
	uint16_t count_2 = 0, d6 = 0;
	uint32_t a5 = 0, count = 0;
	uint16_t t1 = 0, t2 = 0;

	a5 = data_00a058_ADDRESS + (uint16_t)((char_index & 0x1Fu) * 0x24u);
	count = 8u;
	tile_ram += 0x1F0u;
	do
	{
		count_2 = 3u;
		d7 = 0x40u;
		do
		{
			d6 = DATA8(a5) >> 4;
			mem_write8(tile_ram, d7);
			tile_ram++;
			mem_write8(tile_ram, data_00995a[d6]);
			d6 = DATA8(a5) & 0xFu;
			tile_ram++;
			mem_write8(tile_ram, d7);
			tile_ram++;
			mem_write8(tile_ram, data_00995a[d6]);
			t1 = count_2 - 1u;
			count_2 = t1;
			tile_ram++;
			a5++;
		} while (t1 != 0xFFFFu);
		t2 = count - 1u;
		count = t2;
		tile_ram += 0x70u;
	} while (t2 != 0xFFFFu);
	r76 = count;
	return count;
}

/* Clears the sprite digits at the indexed data position and then builds character tile data for
   rendering from the tile RAM base. */
uint32_t draw_char_tile_from_index(uint16_t char_index)
{
	uint8_t char_index_2 = 0;
	uint32_t a4 = 0, d6 = 0, data_stream = 0;
	uint16_t stack = 0;

	char_index = (uint16_t)char_index;
	stack = char_index;
	a4 = data_009940[char_index & 0x3FFFu];
	r52 = a4;
	r79 = 0u;
	data_stream = data_009950_ADDRESS;
	a4 = clear_sprite_digits(a4, data_stream);
	d6 = stack;
	r84 = d6;
	char_index_2 = 0x14u;
	a4 = (a4 & ~0xFFFFu) | (r52 & 0xFFFFu);
	return build_char_tiles(d6, char_index_2, a4);
}

/* Writes a BCD digit and the full score value into the wave score display buffer. */
void write_wave_score_digits(uint16_t score_value, uint32_t buffer_pointer, uint32_t extend)
{
	uint8_t digit = 0;

	digit = (uint8_t)m68k_shift(M68K_ROL, score_value, 4u, extend, 16);
	write_bcd_digit(digit, &buffer_pointer, &extend);
	write_score_high_byte(score_value, buffer_pointer);
}

/* Writes the high byte of the score as a BCD digit, then writes the full score value as two BCD digit
   pairs into the display buffer. */
void write_score_high_byte(uint16_t score_value, uint32_t buffer_pointer)
{
	uint32_t extend = 0;
	uint8_t digit = 0;

	digit = (uint8_t)(score_value >> 8);
	write_bcd_digit(digit, &buffer_pointer, &extend);
	extend = write_score_digits(score_value, buffer_pointer);
}

/* Writes two BCD digits of a score value into the display buffer, zero-padding the tens place. */
uint32_t write_score_digits(uint16_t score_value, uint32_t buffer_pointer)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0;

	d7 = (uint16_t)score_value;
	carry = (d7 >> 3) & 1u;
	extend = carry;
	d7 = d7 >> 4;
	write_bcd_digit(d7, &buffer_pointer, &extend);
	return write_bcd_digit_to_buffer((uint8_t)score_value, buffer_pointer, extend);
}

/* Writes a single BCD digit zero-padded into the score buffer at the given pointer and returns the
   extended pointer. */
uint32_t write_bcd_digit_to_buffer(uint8_t digit, uint32_t buffer_pointer, uint32_t extend)
{
	uint8_t digit_2 = 0;

	digit_2 = (uint8_t)digit;
	write_bcd_digit(digit_2, &buffer_pointer, &extend);
	return extend;
}

/* Writes a single BCD digit (zero-padded) as two bytes into the score buffer and advances the pointer. */
void write_bcd_digit(uint16_t digit, uint32_t *p_buffer_pointer, uint32_t *p_extend)
{
	uint32_t buffer_pointer = *p_buffer_pointer;
	uint32_t extend = *p_extend;
	uint32_t carry = 0;

	digit &= 0xFu;
	if (digit > 9u)
	{
		carry = (uint16_t)(digit + 7u) < digit;
		extend = carry;
		digit += 7u;
	}
	mem_write8(buffer_pointer, 0u);
	buffer_pointer++;
	mem_write8(buffer_pointer, (uint8_t)digit);
	buffer_pointer++;
	*p_buffer_pointer = buffer_pointer;
	*p_extend = extend;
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

/* Adds a fixed offset to the sound buffer base address in work RAM. */
void advance_sound_buffer_base(void)
{
	unk_1040D4 += 0x10000u;
}

/* Sends a sound command byte, routing it directly to the sound buffer when the game state requires it or
   when the byte is outside the normal range, otherwise playing it through the enabled check. */
uint32_t queue_or_play_sound(uint8_t sound_byte, uint32_t unused_data)
{
	if (unk_104001 == 3u || unk_10418C != 0u)
		return enqueue_sound_byte(sound_byte);
	if ((uint8_t)sound_byte < 0x80u || (uint8_t)sound_byte > 0xFFu)
		return play_sound_if_enabled(sound_byte, unused_data);
	return unused_data;
}

/* Enqueues a sound command byte into the sound buffer when sound is enabled, otherwise returns without
   playing. */
uint32_t play_sound_if_enabled(uint8_t sound_byte, uint32_t unused_data)
{
	if (unk_104391 == 0u)
		return unused_data;
	return enqueue_sound_byte(sound_byte);
}

/* Writes a byte into the circular sound command buffer at the write pointer and advances the pointer,
   wrapping at the buffer end. */
uint32_t enqueue_sound_byte(uint8_t value)
{
	uint32_t a6 = 0;

	a6 = unk_104018;
	mem_write8(a6, value);
	a6++;
	if (a6 > 0x10453Fu)
		a6 = 0x1044C0u;
	unk_104018 = a6;
	return a6;
}

/* Reads the next byte from the circular sound command buffer and sends it along with a command byte to
   the sound CPU. */
void dequeue_sound_byte(uint8_t command)
{
	uint8_t d7 = 0;
	uint32_t a6 = 0;

	a6 = unk_10401C;
	if (a6 == unk_104018)
		return;
	d7 = mem_read8(a6);
	a6++;
	if (a6 > 0x10453Fu)
		a6 = 0x1044C0u;
	unk_10401C = a6;
	io_write8(SOUND_5C0601, d7);
	io_write8(SOUND_5C0605, command);
}

/* Unused: Dispatches to the matching test or handler routine based on the current screen test mode
   selection. */
void unused_dispatch_105d02(void)
{
	switch ((uint32_t)(int16_t)((uint32_t)unk_105D02 << 2))
	{
	case 0:
		dispatch_wave_screen_test();
		return;
	case 4:
		dispatch_result_screen_test();
		return;
	case 8:
		dispatch_scroll_page_test();
		return;
	case 12:
		dispatch_stage_map_test();
		return;
	case 16:
		dispatch_result_scroll_test();
		return;
	case 20:
		dispatch_wave_screen_handler();
		return;
	}
}

/* Reads the player's setting from the wave screen test key table and dispatches to the matching wave
   screen test handler. */
void dispatch_wave_screen_test(void)
{
	uint32_t a6 = 0;

	a6 = colour_editor_keys_00b23c_ADDRESS;
	a6 = get_player_setting(a6);
	switch (a6)
	{
	case render_wave_screen_ADDRESS:
		render_wave_screen();
		return;
	case advance_wave_scroll_index_ADDRESS:
		advance_wave_scroll_index();
		return;
	case reverse_wave_scroll_index_ADDRESS:
		reverse_wave_scroll_index();
		return;
	case increment_wave_result_timer_ADDRESS:
		increment_wave_result_timer();
		return;
	case reset_wave_result_timer_ADDRESS:
		reset_wave_result_timer();
		return;
	case scroll_forward_and_draw_result_ADDRESS:
		scroll_forward_and_draw_result();
		return;
	case scroll_backward_and_draw_result_ADDRESS:
		scroll_backward_and_draw_result();
		return;
	}
}

/* Advances the wave display by unpacking the current scroll value and writing the stage result screen
   data. */
void render_wave_screen(void)
{
	unreached_00b680();
	unreached_00b720();
}

/* Increments the wave scroll index with wraparound at four, updates the minimum scroll, and refreshes
   the wave display. */
void advance_wave_scroll_index(void)
{
	uint16_t d7 = 0;

	d7 = (uint16_t)(unk_105D06 + 1u);
	if (d7 > 3u)
		d7 = 0u;
	unk_105D06 = d7;
	update_minimum_scroll(d7);
	unreached_00b680();
	unreached_00b720();
}

/* Looks up a value from a scroll table by the given index and updates the minimum scroll offset if the
   new value is lower. */
void update_minimum_scroll(uint16_t scroll_index)
{
	uint16_t d7 = 0;

	d7 = TABLE16(data_00b334, (uint32_t)(int16_t)((uint32_t)scroll_index << 1));
	if (d7 < unk_105D08)
		unk_105D08 = d7;
}

/* Decrements the wave scroll index with wraparound at zero, updates the minimum scroll, and refreshes
   the wave display. */
void reverse_wave_scroll_index(void)
{
	uint16_t d7 = 0;
	uint16_t t1 = 0;

	t1 = unk_105D06;
	d7 = (uint16_t)(t1 - 1u);
	if (t1 == 0u)
		d7 = 3u;
	unk_105D06 = d7;
	update_minimum_scroll(d7);
	unreached_00b680();
	unreached_00b720();
}

/* Increments the wave result timer and refreshes the stage result display. */
void increment_wave_result_timer(void)
{
	unk_105D02++;
	unreached_00b720();
}

/* Resets the wave result timer to five and refreshes the stage result display. */
void reset_wave_result_timer(void)
{
	unk_105D02 = 5u;
	unreached_00b720();
}

/* Advances the scroll layer forward and then draws the stage result screen. */
void scroll_forward_and_draw_result(void)
{
	unreached_00b6d0();
	unreached_00b720();
}

/* Moves the scroll layer backward and then draws the stage result screen. */
void scroll_backward_and_draw_result(void)
{
	unreached_00b6b0();
	unreached_00b720();
}

/* Reads the player's setting from the result screen test key table and dispatches to the matching result
   screen test handler. */
void dispatch_result_screen_test(void)
{
	uint32_t a6 = 0;

	a6 = colour_editor_keys_00b2ec_ADDRESS;
	a6 = get_player_setting(a6);
	switch (a6)
	{
	case render_wave_screen_ADDRESS:
		render_wave_screen();
		return;
	case scroll_page_forward_ADDRESS:
		scroll_page_forward();
		return;
	case scroll_page_backward_ADDRESS:
		scroll_page_backward();
		return;
	case increase_result_counter_ADDRESS:
		increase_result_counter();
		return;
	case decrease_result_counter_ADDRESS:
		decrease_result_counter();
		return;
	case draw_score_with_max_scroll_ADDRESS:
		draw_score_with_max_scroll();
		return;
	case draw_score_with_raw_scroll_ADDRESS:
		draw_score_with_raw_scroll();
		return;
	}
}

/* Increments the scroll page index, clamping it to zero when it would go below the table's count, then
   unpacks the scroll value and draws the result screen. */
void scroll_page_forward(void)
{
	uint16_t d7 = 0;

	d7 = (uint16_t)(unk_105D08 + 1u);
	if (TABLE16(data_00b334, (uint32_t)(int16_t)((uint32_t)unk_105D06 << 1)) < d7)
		d7 = 0u;
	unk_105D08 = d7;
	unreached_00b680();
	unreached_00b720();
}

/* Decrements the scroll page index, wrapping to the table's count when it reaches zero, then unpacks the
   scroll value and draws the result screen. */
void scroll_page_backward(void)
{
	uint16_t d7 = 0;
	uint16_t t1 = 0;

	t1 = unk_105D08;
	d7 = (uint16_t)(t1 - 1u);
	if (t1 == 0u)
		d7 = TABLE16(data_00b334, (uint32_t)(int16_t)((uint32_t)unk_105D06 << 1));
	unk_105D08 = d7;
	unreached_00b680();
	unreached_00b720();
}

/* Increments a counter used by the result screen and redraws the result screen. */
void increase_result_counter(void)
{
	unk_105D02++;
	unreached_00b720();
}

/* Decrements a counter used by the result screen and redraws the result screen. */
void decrease_result_counter(void)
{
	unk_105D02--;
	unreached_00b720();
}

/* Writes the scroll offset using the maximum value when a flag bit is set, then draws score digits and
   hex data for a stage result screen. */
void draw_score_with_max_scroll(void)
{
	unreached_00b6d0();
	unreached_00b720();
}

/* Repacks three five-bit fields into a 16-bit scroll value and writes it to the computed video address,
   then draws score digits and hex data. */
void draw_score_with_raw_scroll(void)
{
	unreached_00b6b0();
	unreached_00b720();
}

/* Reads the player's setting from the scroll page test key table and dispatches to the matching scroll
   page test handler. */
void dispatch_scroll_page_test(void)
{
	uint32_t a6 = 0;

	a6 = colour_editor_keys_00b396_ADDRESS;
	a6 = get_player_setting(a6);
	switch (a6)
	{
	case render_wave_screen_ADDRESS:
		render_wave_screen();
		return;
	case increase_scroll_index_ADDRESS:
		increase_scroll_index();
		return;
	case decrease_scroll_index_ADDRESS:
		decrease_scroll_index();
		return;
	case increment_scroll_page_ADDRESS:
		increment_scroll_page();
		return;
	case decrement_scroll_page_ADDRESS:
		decrement_scroll_page();
		return;
	case draw_scroll_and_result_screen_ADDRESS:
		draw_scroll_and_result_screen();
		return;
	case draw_stage_map_and_result_screen_ADDRESS:
		draw_stage_map_and_result_screen();
		return;
	}
}

/* Increments a scroll index (wrapping from 15 to 0), reads a 16-bit scroll value from the computed video
   address and unpacks it, then draws score digits and hex data. */
void increase_scroll_index(void)
{
	uint16_t d7 = 0;

	d7 = (uint16_t)(unk_105D0A + 1u);
	if (d7 > 0xFu)
		d7 = 0u;
	unk_105D0A = d7;
	unreached_00b680();
	unreached_00b720();
}

/* Decrements a scroll index (wrapping from 0 to 15), reads a 16-bit scroll value from the computed video
   address and unpacks it, then draws score digits and hex data. */
void decrease_scroll_index(void)
{
	uint16_t d7 = 0;
	uint16_t t1 = 0;

	t1 = unk_105D0A;
	d7 = (uint16_t)(t1 - 1u);
	if (t1 == 0u)
		d7 = 0xFu;
	unk_105D0A = d7;
	unreached_00b680();
	unreached_00b720();
}

/* Increments a scroll page counter and draws score digits and hex data for the stage result screen. */
void increment_scroll_page(void)
{
	unk_105D02++;
	unreached_00b720();
}

/* Decrements a scroll page counter and draws score digits and hex data for the stage result screen. */
void decrement_scroll_page(void)
{
	unk_105D02--;
	unreached_00b720();
}

/* Draws the scrolling background layer and then the stage result screen's score digits and data. */
void draw_scroll_and_result_screen(void)
{
	unreached_00b6d0();
	unreached_00b720();
}

/* Draws the stage map scroll and then the stage result screen's score digits and data. */
void draw_stage_map_and_result_screen(void)
{
	unreached_00b6b0();
	unreached_00b720();
}

/* Reads the player's setting from the stage map test key table and dispatches to the matching stage map
   test handler. */
void dispatch_stage_map_test(void)
{
	uint32_t a6 = 0;

	a6 = colour_editor_keys_00b41a_ADDRESS;
	a6 = get_player_setting(a6);
	switch (a6)
	{
	case render_wave_screen_ADDRESS:
		render_wave_screen();
		return;
	case advance_stage_map_index_ADDRESS:
		advance_stage_map_index();
		return;
	case retreat_stage_map_index_ADDRESS:
		retreat_stage_map_index();
		return;
	case advance_result_score_page_ADDRESS:
		advance_result_score_page();
		return;
	case retreat_result_score_page_ADDRESS:
		retreat_result_score_page();
		return;
	case render_result_scroll_and_score_ADDRESS:
		render_result_scroll_and_score();
		return;
	case render_result_scroll_pack_and_score_ADDRESS:
		render_result_scroll_pack_and_score();
		return;
	}
}

/* Steps the stage map index forward, wrapping to zero past the last map, and redraws the stage map and
   result screen. */
void advance_stage_map_index(void)
{
	uint16_t d7 = 0;

	d7 = (uint16_t)(unk_105D0C + 1u);
	if (d7 > 0x1Fu)
		d7 = 0u;
	unk_105D0C = d7;
	unreached_00b6b0();
	unreached_00b720();
}

/* Steps the stage map index backward, wrapping to the last map from zero, and redraws the stage map and
   result screen. */
void retreat_stage_map_index(void)
{
	uint16_t d7 = 0;
	uint16_t t1 = 0;

	t1 = unk_105D0C;
	d7 = (uint16_t)(t1 - 1u);
	if (t1 == 0u)
		d7 = 0x1Fu;
	unk_105D0C = d7;
	unreached_00b6b0();
	unreached_00b720();
}

/* Increments the result screen's score page counter and redraws the result screen's score digits. */
void advance_result_score_page(void)
{
	unk_105D02++;
	unreached_00b720();
}

/* Decrements the result screen's score page counter and redraws the result screen's score digits. */
void retreat_result_score_page(void)
{
	unk_105D02--;
	unreached_00b720();
}

/* Writes the scroll offset and then the score digits for the stage result screen. */
void render_result_scroll_and_score(void)
{
	unreached_00b6d0();
	unreached_00b720();
}

/* Writes the scroll offset and then the score digits for the stage result screen. */
void render_result_scroll_pack_and_score(void)
{
	unreached_00b6b0();
	unreached_00b720();
}

/* Reads the player's setting from the result scroll test key table and dispatches to the matching result
   scroll test handler. */
void dispatch_result_scroll_test(void)
{
	uint32_t a6 = 0;

	a6 = colour_editor_keys_00b49e_ADDRESS;
	a6 = get_player_setting(a6);
	switch (a6)
	{
	case render_wave_screen_ADDRESS:
		render_wave_screen();
		return;
	case advance_result_scroll_index_ADDRESS:
		advance_result_scroll_index();
		return;
	case retreat_result_scroll_index_ADDRESS:
		retreat_result_scroll_index();
		return;
	case advance_result_scroll_forward_ADDRESS:
		advance_result_scroll_forward();
		return;
	case advance_result_scroll_backward_ADDRESS:
		advance_result_scroll_backward();
		return;
	case update_scroll_and_result_screen_ADDRESS:
		update_scroll_and_result_screen();
		return;
	case repack_scroll_and_draw_result_ADDRESS:
		repack_scroll_and_draw_result();
		return;
	}
}

/* Increments the scroll-layer index, wrapping it back to zero past thirty-one, then redraws the result
   screen. */
void advance_result_scroll_index(void)
{
	uint16_t d7 = 0;

	d7 = (uint16_t)(unk_105D0E + 1u);
	if (d7 > 0x1Fu)
		d7 = 0u;
	unk_105D0E = d7;
	unreached_00b6b0();
	unreached_00b720();
}
