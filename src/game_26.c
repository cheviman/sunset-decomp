/**
 *    Name:        game_26.c
 *    Description: the game's functions, part 26 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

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

/* Initialises the boss attack layer on the object, either through initialise_boss_attack_layer or by
   writing state bytes and calling setup_boss_attack_layer depending on the variant flag. */
void initialise_boss_attack_variant(uint8_t variant_flag, uint32_t object, uint32_t source_data, uint32_t *p_tile_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_flags_out, uint32_t *p_slot_count)
{
	uint32_t tile_index = *p_tile_index;
	uint32_t sprite_flags_out = *p_sprite_flags_out;

	if (variant_flag == 0u)
		initialise_boss_attack_layer(object, source_data, &tile_index, p_sprite_flags, &sprite_flags_out, p_slot_count);
	else
	{
		io_write8(object + 0x25u, 6u);
		io_write8(object + 0x26u, 0xC0u);
		io_write8(object + 0xCCu, 0xC0u);
		io_write8(object + 0x12u, 7u);
		io_write8(object + 0xBu, 0x10u);
		sprite_flags_out = r79 & 0xFFu;
		setup_boss_attack_layer((uint16_t)sprite_flags_out, object, source_data, &tile_index, p_sprite_flags, p_slot_count);
	}
	*p_tile_index = (*p_tile_index & 0xFFFF0000u) | (tile_index & 0xFFFFu);
	*p_sprite_flags_out = (*p_sprite_flags_out & 0xFFFFFF00u) | (sprite_flags_out & 0xFFu);
}

/* Writes the object's state bytes, merges the current scroll flags, and calls setup_boss_attack_layer to
   initialise the boss attack sprite layer. */
void initialise_boss_attack_layer(uint32_t object, uint32_t source_data, uint32_t *p_tile_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_flags_out, uint32_t *p_slot_count)
{
	uint32_t tile_index = *p_tile_index;
	uint16_t sprite_flags_out = (uint16_t)*p_sprite_flags_out;

	io_write8(object + 0x25u, 2u);
	io_write8(object + 0x26u, 0x40u);
	io_write8(object + 0xCCu, 0x40u);
	io_write8(object + 0x12u, 3u);
	sprite_flags_out = (uint16_t)((sprite_flags_out & ~0xFFu) | (r79 & 0xFFu));
	setup_boss_attack_layer(sprite_flags_out, object, source_data, &tile_index, p_sprite_flags, p_slot_count);
	*p_tile_index = (*p_tile_index & 0xFFFF0000u) | (tile_index & 0xFFFFu);
	*p_sprite_flags_out = (*p_sprite_flags_out & 0xFFFFFF00u) | (sprite_flags_out & 0xFFu);
}

/* Writes the K053245 register values from the source data into the object, sets the priority flags, and
   spawns a boss attack variant. */
void setup_boss_attack_layer(uint16_t word_value, uint32_t object, uint32_t source_data, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_slot_count)
{
	uint32_t sprite_index = *p_sprite_index;

	io_write16(object + 0x22u, word_value);
	io_write32(object + 0x1Cu, mem_read32(source_data));
	source_data += 4u;
	io_write32(object + 0x28u, mem_read32(source_data));
	source_data += 4u;
	io_write32(object + 0xA0u, mem_read32(source_data));
	io_write32(object + 0xE6u, r50);
	source_data += 4u;
	io_write32(object + 0x4Cu, mem_read32(source_data));
	io_write32(object + 0xA4u, mem_read32(source_data + 4u));
	mem_write8(r50 + 0x10u, 0x81u);
	io_write16(object + 0x10u, 0x40u);
	io_write16(object + 0x14u, 0x40u);
	io_write8(object + 0x38u, 1u);
	io_write8(object + 2u, io_read8(object + 2u) | 0x11u);
	io_write8(object + 0x3Bu, 5u);
	io_write16(object + 0xAEu, 0xFFDFu);
	io_write16(object + 0xB0u, 8u);
	set_sprite_priority_flags(object);
	spawn_boss_attack_variant(object, &sprite_index, p_sprite_flags, p_slot_count);
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
}

/* Writes a fixed priority byte into the object and sets its priority flags through
   set_object_priority_flags. */
void set_sprite_priority_flags(uint32_t object)
{
	io_write8(object + 0x39u, 0xB4u);
	set_object_priority_flags(object);
}

/* Sets the high bit of six flag bytes spread through the object and clears the byte at offset 0x60. */
void set_object_priority_flags(uint32_t object)
{
	io_write8(object + 3u, io_read8(object + 3u) | 0x80u);
	io_write8(object + 0x83u, io_read8(object + 0x83u) | 0x80u);
	io_write8(object + 0x103u, io_read8(object + 0x103u) | 0x80u);
	io_write8(object + 0x183u, io_read8(object + 0x183u) | 0x80u);
	io_write8(object + 0x203u, io_read8(object + 0x203u) | 0x80u);
	io_write8(object + 0x283u, io_read8(object + 0x283u) | 0x80u);
	io_write8(object + 0x60u, 0u);
}

/* Clears 191 consecutive word pairs starting at offset 0 of the object, then saves the original byte at
   offset 0x16. */
uint32_t clear_object_word_fields(uint32_t object)
{
	uint8_t d1 = 0;
	uint32_t a6 = 0, count = 0;
	uint16_t t1 = 0;

	a6 = object;
	d1 = io_read8(object + 0x16u);
	count = 0xBFu;
	do
	{
		io_write16(a6 + 2u, 0u);
		io_write16(a6, 0u);
		t1 = count - 1u;
		count = t1;
		a6 += 4u;
	} while (t1 != 0xFFFFu);
	io_write8(object + 0x16u, d1);
	r67 = d1;
	r79 = count;
	return count;
}

/* Applies the mount speeds, processes the sprite batch, and draws the resulting sprites. */
void update_mounts_and_draw(uint32_t mount_data, uint32_t scroll_state, uint32_t sprite_flags, uint32_t scroll_limit, uint32_t camera_state, uint32_t mount_record)
{
	uint32_t d0 = 0;

	mount_record = apply_all_mount_speeds(mount_record);
	update_horse_rider_boss_slots(&d0, &mount_data, &scroll_state, &sprite_flags, &scroll_limit, &camera_state, &mount_record);
	update_boss_projectiles(d0, mount_data, scroll_state, sprite_flags, scroll_limit, camera_state, mount_record);
	skip_mount_update();
}

/* Applies the mount speeds, processes the sprite batch, checks riding and spawns bosses, calculates
   camera scroll bounds, and draws the sprites. */
void update_riding_and_draw(uint32_t mount_data, uint32_t scroll_state, uint32_t sprite_flags, uint32_t scroll_limit, uint32_t camera_state, uint32_t mount_record)
{
	uint32_t d0 = 0;

	mount_record = apply_all_mount_speeds(mount_record);
	process_four_sprite_groups(&d0, &mount_data, &scroll_state, &sprite_flags, &scroll_limit, &camera_state, &mount_record);
	check_riding_and_spawn_boss(&d0, &mount_data, &scroll_state, &sprite_flags, &scroll_limit, &camera_state, &mount_record);
	sprite_flags = (sprite_flags & ~0xFFFFu) | (r76 & 0xFFFFu);
	calculate_camera_scroll_bounds(&d0, &mount_data, &scroll_state, &sprite_flags, &scroll_limit, &camera_state);
	update_boss_projectiles(d0, mount_data, scroll_state, sprite_flags, scroll_limit, camera_state, mount_record);
}

/* Checks whether any of the four riding sprites are still active, advances their animation counters when
   they are, and spawns entry groups for all four when none are. */
void check_riding_and_spawn_boss(uint32_t *p_action_id, uint32_t *p_sprite_index, uint32_t *p_result_flags, uint32_t *p_sprite_attributes, uint32_t *p_distance, uint32_t *p_result_slot, uint32_t *p_found_sprite)
{
	uint32_t distance = *p_distance;
	uint32_t carry = 0;
	uint32_t boss = 0, object = 0;

	if ((unk_106118 & 0x20u) != 0u)
	{
		object = SPRITE_RAM + 0x1C80u;
		find_nearest_riding_sprite(object, p_result_flags, &distance, p_result_slot, p_found_sprite, &carry);
		if (carry == 0u)
		{
			object = SPRITE_RAM + 0x1F80u;
			find_nearest_riding_sprite(object, p_result_flags, &distance, p_result_slot, p_found_sprite, &carry);
			if (carry == 0u)
			{
				object = SPRITE_RAM + 0x2280u;
				find_nearest_riding_sprite(object, p_result_flags, &distance, p_result_slot, p_found_sprite, &carry);
				if (carry == 0u)
				{
					object = SPRITE_RAM + 0x2580u;
					find_nearest_riding_sprite(object, p_result_flags, &distance, p_result_slot, p_found_sprite, &carry);
					if (carry == 0u)
					{
						io_write8(SPRITES_181CB5, io_read8(SPRITES_181CB5) + 1u);
						io_write8(SPRITES_181FB5, io_read8(SPRITES_181FB5) + 1u);
						io_write8(SPRITES_1822B5, io_read8(SPRITES_1822B5) + 1u);
						io_write8(SPRITES_1825B5, io_read8(SPRITES_1825B5) + 1u);
					}
				}
			}
		}
	}
	if ((unk_106118 & 0x10u) != 0u)
	{
		object = SPRITE_RAM + 0x1C80u;
		carry = check_object_state_active(object);
		if (carry == 0u)
		{
			object = SPRITE_RAM + 0x1F80u;
			carry = check_object_state_active(object);
			if (carry == 0u)
			{
				object = SPRITE_RAM + 0x2280u;
				carry = check_object_state_active(object);
				if (carry == 0u)
				{
					object = SPRITE_RAM + 0x2580u;
					carry = check_object_state_active(object);
					if (carry == 0u)
					{
						boss = SPRITE_RAM + 0x1C80u;
						boss_spawn_entry_group(boss, p_action_id, p_sprite_index, p_result_flags, p_sprite_attributes, p_result_slot, p_found_sprite);
						boss = SPRITE_RAM + 0x1F80u;
						boss_spawn_entry_group(boss, p_action_id, p_sprite_index, p_result_flags, p_sprite_attributes, p_result_slot, p_found_sprite);
						boss = SPRITE_RAM + 0x2280u;
						boss_spawn_entry_group(boss, p_action_id, p_sprite_index, p_result_flags, p_sprite_attributes, p_result_slot, p_found_sprite);
						boss = SPRITE_RAM + 0x2580u;
						boss_spawn_entry_group(boss, p_action_id, p_sprite_index, p_result_flags, p_sprite_attributes, p_result_slot, p_found_sprite);
						unk_1060AE = 0x10000u;
						unk_1060B2 = 0x10000u;
					}
				}
			}
		}
	}
	*p_distance = (*p_distance & 0xFFFF0000u) | (distance & 0xFFFFu);
}

/* Spawns the boss's entry group of sprites when the boss is active, resetting its animation timer and
   scroll position first. */
void boss_spawn_entry_group(uint32_t boss, uint32_t *p_action_id, uint32_t *p_sprite_index, uint32_t *p_followup_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data_2)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, sprite_index = 0;

	if (io_read8(boss + 2u) == 0u)
		return;
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
	io_write8(boss + 0xBu, 0u);
	io_write16(boss + 0x78u, 0x200u);
	sprite_index = 0xAu;
	boss_spawn_first_group(boss, &sprite_index, p_sprite_index, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	*p_action_id = 9u;
	boss_spawn_followup_group(boss, p_action_id, p_sprite_index, p_followup_flags, p_sprite_attributes, &ignored_2, p_active_flag, &ignored_4, p_source_data_2, &ignored_6, &carry);
}

/* Checks the object's state and, when ready, searches for the closest sprite to a fixed point using
   find_closest_sprite_to_point, storing the found sprite slot and distance if within range. */
void find_nearest_riding_sprite(uint32_t object, uint32_t *p_result_flags, uint32_t *p_result_distance, uint32_t *p_result_slot, uint32_t *p_found_sprite, uint32_t *p_carry)
{
	uint32_t result_flags = *p_result_flags;
	uint32_t result_distance = *p_result_distance;
	uint16_t result_slot = (uint16_t)*p_result_slot;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint16_t d0 = 0, target_x = 0;
	uint8_t t1 = 0, t2 = 0;

	if (io_read8(object + 2u) == 0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	else
	{
		t1 = io_read8(object + 0x31u);
		carry = t1 < 5u;
		if (t1 != 5u)
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		else
		{
			t2 = io_read8(object + 0x35u);
			carry = t2 < 0x44u;
			if (t2 != 0x44u)
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			else
			{
				carry = 0u;
				if (unk_1040F8 != 0u)
					carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				else
				{
					target_x = 0xFFF0u;
					result_slot = 8u;
					find_closest_sprite_to_point(target_x, result_slot, object, &result_flags, &result_distance, p_found_sprite, &carry);
					if (carry == 0u)
						carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
					else
					{
						result_flags = result_flags & ~0xF0u;
						carry = (uint8_t)result_flags < 0xAu;
						if ((uint8_t)result_flags != 0xAu)
							carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
						else
						{
							d0 = (uint16_t)(io_read16(*p_found_sprite + 0xCu) - 0x12Cu);
							carry = d0 < 3u;
							if (d0 >= 3u)
								carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
							else
							{
								io_write32(object + 0xDCu, *p_found_sprite);
								carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
							}
						}
					}
				}
			}
		}
	}
	*p_result_flags = result_flags;
	*p_result_distance = (*p_result_distance & 0xFFFF0000u) | (result_distance & 0xFFFFu);
	*p_result_slot = (*p_result_slot & 0xFFFF0000u) | result_slot;
	*p_carry = carry;
}

/* Returns whether the object is in an active state, checking a global counter, the object's flag at
   offset 2, and a timer or frame counter at offsets 0x31 and 0x35. */
uint32_t check_object_state_active(uint32_t object)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint8_t t2 = 0, t3 = 0;
	uint16_t t1 = 0;

	t1 = unk_106032;
	carry = t1 < 0xC20u;
	if (t1 >= 0xC20u)
	{
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		return carry;
	}
	if (io_read8(object + 2u) == 0u)
	{
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
		return carry;
	}
	t2 = io_read8(object + 0x31u);
	carry = t2 < 5u;
	if (t2 == 5u)
	{
		t3 = io_read8(object + 0x35u);
		carry = t3 < 0x54u;
		if (t3 == 0x54u)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
			return carry;
		}
	}
	carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	return carry;
}

/* Applies the mount's speed deltas to four consecutive mount objects in sprite RAM, chaining the
   results. */
uint32_t apply_all_mount_speeds(uint32_t mount_record)
{
	uint32_t object = 0;

	object = SPRITE_RAM + 0x1C80u;
	mount_record = apply_mount_speed_delta(object, mount_record);
	object = SPRITE_RAM + 0x1F80u;
	mount_record = apply_mount_speed_delta(object, mount_record);
	object = SPRITE_RAM + 0x2280u;
	mount_record = apply_mount_speed_delta(object, mount_record);
	object = SPRITE_RAM + 0x2580u;
	return apply_mount_speed_delta(object, mount_record);
}

/* Applies the mount's speed deltas to the object's horizontal and vertical speed when the mount is
   riding it. */
uint32_t apply_mount_speed_delta(uint32_t object, uint32_t mount_record)
{
	uint32_t zero = 0, negative = 0;
	uint32_t d0 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	if (io_read8(object + 2u) == 0u || ((unk_104300 != 3u || (io_read8(object + 0x23u) & 0x10u) == 0u) && (io_read8(object + 0x36u) & 0x10u) == 0u))
		return mount_record;
	io_write16(object + 0x36u, io_read16(object + 0x36u) & 0xEFFFu);
	mount_record = io_read32(object + 0xDCu);
	t1 = (uint32_t)(int16_t)mem_read16(mount_record + 0x40u) << 8;
	negative = t1 >> 31;
	d0 = t1;
	zero = check_object_direction_bit(object, negative);
	if (zero == 0u)
	{
		t2 = io_read32(object + 0x54u) + ((uint32_t)(int16_t)mem_read16(mount_record + 0x42u) << 8);
		io_write16(object + 0x56u, t2);
		io_write16(object + 0x54u, t2 >> 16);
		return mount_record;
	}
	if (unk_105852 != 0u)
	{
		d0 = unk_104110;
		d0 = (d0 << 16) | (d0 >> 16);
	}
	t3 = io_read32(object + 0x50u) + d0;
	io_write16(object + 0x52u, t3);
	io_write16(object + 0x50u, t3 >> 16);
	t2 = io_read32(object + 0x54u) + ((uint32_t)(int16_t)mem_read16(mount_record + 0x42u) << 8);
	io_write16(object + 0x56u, t2);
	io_write16(object + 0x54u, t2 >> 16);
	return mount_record;
}

/* Tests bit 7 or bit 6 of the object's byte at offset 0x36 depending on the direction flag and returns
   whether it is clear. */
uint32_t check_object_direction_bit(uint32_t object, uint32_t negative)
{
	uint32_t zero = 0;

	if (negative)
	{
		zero = (io_read8(object + 0x36u) & 0x80u) == 0u;
		return zero;
	}
	zero = (io_read8(object + 0x36u) & 0x40u) == 0u;
	return zero;
}

/* Processes four consecutive sprite groups in sprite RAM by calling the group processor for each one. */
void process_four_sprite_groups(uint32_t *p_last_group_index, uint32_t *p_count, uint32_t *p_scroll_state, uint32_t *p_sprite_flags, uint32_t *p_scroll_limit, uint32_t *p_camera_state, uint32_t *p_mount_record)
{
	uint32_t boss = 0, spawn_flag = 0;

	boss = SPRITE_RAM + 0x1C80u;
	spawn_flag = 0u;
	update_mounted_boss(boss, &spawn_flag, p_count, p_scroll_state, p_sprite_flags, p_scroll_limit, p_camera_state, p_mount_record);
	boss = SPRITE_RAM + 0x1F80u;
	spawn_flag = 1u;
	update_mounted_boss(boss, &spawn_flag, p_count, p_scroll_state, p_sprite_flags, p_scroll_limit, p_camera_state, p_mount_record);
	boss = SPRITE_RAM + 0x2280u;
	spawn_flag = 2u;
	update_mounted_boss(boss, &spawn_flag, p_count, p_scroll_state, p_sprite_flags, p_scroll_limit, p_camera_state, p_mount_record);
	boss = SPRITE_RAM + 0x2580u;
	spawn_flag = 3u;
	*p_last_group_index = spawn_flag;
	update_mounted_boss(boss, p_last_group_index, p_count, p_scroll_state, p_sprite_flags, p_scroll_limit, p_camera_state, p_mount_record);
}

/* Updates the mounted boss each frame by applying its velocity and then initialising the boss attack
   layer and spawning its groups. */
void update_mounted_boss(uint32_t boss, uint32_t *p_spawn_flag, uint32_t *p_count, uint32_t *p_sprite_flags, uint32_t *p_sprite_flags_out, uint32_t *p_scroll_flags, uint32_t *p_velocity, uint32_t *p_source_data)
{
	uint32_t spawn_flag = *p_spawn_flag;
	uint32_t carry = 0;
	uint16_t count_3 = 0, d1_2 = 0, d6_2 = 0, d7 = 0;
	uint32_t a1 = 0, a2 = 0, a6 = 0, action_table = 0, count = 0, d0 = 0, d5 = 0, d6 = 0, ignored = 0, ignored_10 = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0, ignored_9 = 0, source_data = 0, sprite_index = 0, y_result = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0, t3 = 0, t4 = 0, t5 = 0;

	if (io_read8(boss + 2u) != 0u)
	{
		if ((io_read8(boss + 0x83u) & 1u) != 0u)
		{
			io_write8(boss + 0x83u, io_read8(boss + 0x83u) & ~8u);
			io_write8(boss + 0x103u, io_read8(boss + 0x103u) & ~8u);
			io_write8(boss + 0x183u, io_read8(boss + 0x183u) & ~8u);
			io_write8(boss + 0x203u, io_read8(boss + 0x203u) & ~8u);
			io_write8(boss + 0x283u, io_read8(boss + 0x283u) & ~8u);
			io_write8(boss + 6u, io_read8(boss + 0x86u));
		}
		horse_rider_update_dismount_timer(boss);
		if (unk_105852 != 0u && (io_read16(boss + 0x78u) == 0u || (unk_104302 & 0x80u) == 0u))
		{
			spawn_flag = io_read16(boss + 0x22u);
			if ((spawn_flag & 0x4000u) != 0u && (unk_104302 & 0x80u) != 0u)
			{
				*p_velocity = apply_object_x_velocity(*p_velocity, boss);
				spawn_flag = IN_PAGE(spawn_flag, io_read8(boss + 0x31u));
				action_table = code_table_04fd84_ADDRESS;
				*p_spawn_flag = spawn_flag;
				run_object_action_dispatch(action_table, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, &ignored_3, p_velocity, &boss, &ignored_4, p_source_data, &ignored_5, &carry);
				return;
			}
			if ((spawn_flag & 0x2000u) != 0u)
			{
				*p_velocity = apply_object_x_velocity(*p_velocity, boss);
				spawn_flag = IN_PAGE(spawn_flag, io_read8(boss + 0x31u));
				action_table = code_table_04fd84_ADDRESS;
				*p_spawn_flag = spawn_flag;
				run_object_action_dispatch(action_table, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, &ignored_3, p_velocity, &boss, &ignored_4, p_source_data, &ignored_5, &carry);
				return;
			}
			if ((spawn_flag & 0x402u) != 0u)
			{
				spawn_flag = IN_PAGE(spawn_flag, io_read8(boss + 0x31u));
				action_table = code_table_04fd84_ADDRESS;
				*p_spawn_flag = spawn_flag;
				run_object_action_dispatch(action_table, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, &ignored_3, p_velocity, &boss, &ignored_4, p_source_data, &ignored_5, &carry);
				return;
			}
			if ((io_read8(boss + 0x23u) & 0x80u) == 0u)
			{
				*p_velocity = apply_object_x_velocity(*p_velocity, boss);
				*p_velocity = apply_object_y_velocity(*p_velocity, boss);
				spawn_flag = IN_PAGE(spawn_flag, io_read8(boss + 0x31u));
				action_table = code_table_04fd84_ADDRESS;
				*p_spawn_flag = spawn_flag;
				run_object_action_dispatch(action_table, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, &ignored_3, p_velocity, &boss, &ignored_4, p_source_data, &ignored_5, &carry);
				return;
			}
		}
		if ((io_read8(boss + 0x23u) & 8u) != 0u)
		{
			*p_velocity = apply_object_y_velocity(*p_velocity, boss);
			spawn_flag = IN_PAGE(spawn_flag, io_read8(boss + 0x31u));
			action_table = code_table_04fd84_ADDRESS;
			*p_spawn_flag = spawn_flag;
			run_object_action_dispatch(action_table, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, &ignored_3, p_velocity, &boss, &ignored_4, p_source_data, &ignored_5, &carry);
			return;
		}
		if ((io_read8(boss + 2u) & 2u) != 0u)
		{
			*p_velocity = apply_object_x_velocity(*p_velocity, boss);
			*p_velocity = apply_object_y_velocity(*p_velocity, boss);
			spawn_flag = IN_PAGE(spawn_flag, io_read8(boss + 0x31u));
			action_table = code_table_04fd84_ADDRESS;
			*p_spawn_flag = spawn_flag;
			run_object_action_dispatch(action_table, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, &ignored_3, p_velocity, &boss, &ignored_4, p_source_data, &ignored_5, &carry);
			return;
		}
		if ((int16_t)unk_104110 < 0)
		{
			if ((io_read8(boss + 0x36u) & 0x80u) != 0u)
			{
				*p_velocity = apply_object_y_velocity(*p_velocity, boss);
				spawn_flag = IN_PAGE(spawn_flag, io_read8(boss + 0x31u));
				action_table = code_table_04fd84_ADDRESS;
				*p_spawn_flag = spawn_flag;
				run_object_action_dispatch(action_table, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, &ignored_3, p_velocity, &boss, &ignored_4, p_source_data, &ignored_5, &carry);
				return;
			}
			*p_velocity = apply_object_x_velocity(*p_velocity, boss);
			*p_velocity = apply_object_y_velocity(*p_velocity, boss);
			spawn_flag = IN_PAGE(spawn_flag, io_read8(boss + 0x31u));
			action_table = code_table_04fd84_ADDRESS;
			*p_spawn_flag = spawn_flag;
			run_object_action_dispatch(action_table, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, &ignored_3, p_velocity, &boss, &ignored_4, p_source_data, &ignored_5, &carry);
			return;
		}
		if ((io_read8(boss + 0x36u) & 0x40u) != 0u)
		{
			*p_velocity = apply_object_y_velocity(*p_velocity, boss);
			spawn_flag = IN_PAGE(spawn_flag, io_read8(boss + 0x31u));
			action_table = code_table_04fd84_ADDRESS;
			*p_spawn_flag = spawn_flag;
			run_object_action_dispatch(action_table, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, &ignored_3, p_velocity, &boss, &ignored_4, p_source_data, &ignored_5, &carry);
			return;
		}
		if ((unk_104302 & 0x80u) != 0u)
		{
			*p_velocity = apply_object_x_velocity(*p_velocity, boss);
			*p_velocity = apply_object_y_velocity(*p_velocity, boss);
			spawn_flag = IN_PAGE(spawn_flag, io_read8(boss + 0x31u));
			action_table = code_table_04fd84_ADDRESS;
			*p_spawn_flag = spawn_flag;
			run_object_action_dispatch(action_table, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, &ignored_3, p_velocity, &boss, &ignored_4, p_source_data, &ignored_5, &carry);
			return;
		}
		if ((io_read8(boss + 0x36u) & 0x80u) == 0u)
			*p_velocity = apply_object_x_velocity(*p_velocity, boss);
		*p_velocity = apply_object_y_velocity(*p_velocity, boss);
		spawn_flag = IN_PAGE(spawn_flag, io_read8(boss + 0x31u));
		action_table = code_table_04fd84_ADDRESS;
		*p_spawn_flag = spawn_flag;
		run_object_action_dispatch(action_table, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, &ignored_3, p_velocity, &boss, &ignored_4, p_source_data, &ignored_5, &carry);
		return;
	}
	if ((unk_104173 & shl32(1u, (int)(spawn_flag))) == 0u || unk_1061A2 != 0u)
		return;
	if ((unk_106118 & 0x10u) != 0u)
	{
		a2 = SPRITE_RAM + 0x1C80u;
		r50 = SPRITE_RAM + 0x1C80u;
		*p_count = 3u;
		r67 = 3u;
		do
		{
			if (boss != a2 && io_read8(a2 + 2u) != 0u)
			{
				return;
			}
			a2 += 0x300u;
			r50 = a2;
			t1 = *p_count - 1u;
			*p_count = t1;
			r67 = *p_count;
		} while (t1 != 0xFFFFu);
	}
	if ((unk_104300 == 1u || unk_104300 == 6u) && unk_1060AD == 0u && (unk_104302 & 0x80u) != 0u && (int8_t)unk_10611E < 0)
	{
		return;
	}
	d5 = clear_object_word_fields(boss);
	unk_104173 &= ~shl32(1u, (int)(spawn_flag));
	io_write8(boss + 0xFFu, spawn_flag);
	spawn_flag = (uint16_t)(spawn_flag << 2);
	a1 = player_records[spawn_flag / 4u];
	a2 = mem_read32(a1);
	r50 = a2;
	a1 += 4u;
	d7 = mem_read16(a1);
	a1 += 2u;
	d6 = mem_read16(a1);
	a1 += 2u;
	d0 = mem_read8(a1);
	a1++;
	d5 = IN_PAGE(d5, mem_read8(a1));
	io_write8(boss + 0x20u, d0);
	io_write8(boss + 0x2Du, d5);
	d5 = IN_PAGE(d5, unk_104300);
	d5 = (uint16_t)(int8_t)d5;
	d5 = (uint16_t)(d5 << 1);
	*p_scroll_flags = TABLE16(area_words_06796e, (uint32_t)(int16_t)d5);
	t2 = mem_read8(a2 + 0x10u);
	spawn_flag = t2;
	a1++;
	if ((int8_t)t2 >= 0)
		mem_write8(a2 + 0x14u, 4u);
	io_write8(boss + 0x1Bu, mem_read8(a2 + 0x14u));
	io_write8(boss + 0x27u, mem_read8(a2 + 0x11u));
	if (unk_106157 != 0u)
	{
		io_write8(boss + 0x31u, 5u);
		*p_scroll_flags = *p_scroll_flags & ~8u;
		r79 = *p_scroll_flags;
		initialise_boss_attack_layer(boss, a1, &ignored, p_sprite_flags_out, p_scroll_flags, &ignored_2);
		set_mount_vertical_speed(boss);
		io_write8(boss + 6u, 0x20u);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x8100u);
		d0 = unk_104300;
		if (d0 == 2u)
		{
			io_write8(boss + 0xBu, 0u);
			if (io_read16(boss + 0x50u) >= 0x100u)
				io_write8(boss + 0xBu, 0x10u);
			boss_spawn_with_facing(boss, &d0, p_count, p_sprite_flags, p_sprite_flags_out, &ignored_3, p_velocity, &ignored_4, p_source_data, &ignored_5);
			d0 = IN_PAGE(d0, 0x1Bu);
			if (unk_10400B < 6u)
			{
				io_write8(boss + 0x35u, d0);
				*p_spawn_flag = d0;
				return;
			}
			d0 = IN_PAGE(d0, 0x23u);
			io_write8(boss + 0x35u, d0);
			*p_spawn_flag = d0;
			return;
		}
		if (d0 == 3u)
		{
			d0 = io_read8(boss + 0x20u);
			d0 = d0 & 3u;
			d0 = (uint16_t)(d0 << 2);
			io_write16(boss + 0x50u, data_067a06[d0 / 2u]);
			io_write16(boss + 0x54u, rom_067A08[d0 / 2u]);
			if (unk_106158 == 0u || mem_read8(unk_106158 + 0x31u) < 4u)
			{
				io_write8(boss + 0x35u, 0x5Cu);
				*p_spawn_flag = d0;
				boss_launch_group(boss, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, p_velocity, p_source_data, &ignored_5);
				return;
			}
			io_write8(boss + 0x35u, 0x1Bu);
			spawn_flag = 0x45u;
			r65 = spawn_flag;
			spawn_boss_group_plain(boss, &spawn_flag, &ignored_9, &ignored, p_sprite_flags_out, &ignored_3, &ignored_2, &ignored_4, &ignored_8, &ignored_5);
			spawn_flag = LINKED(spawn_flag, 0x172u);
			r65 = spawn_flag;
			*p_spawn_flag = spawn_flag;
			boss_group_spawn_facing_left(boss, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, &ignored_3, p_velocity, &ignored_4, p_source_data, &ignored_5);
			return;
		}
		if (d0 != 6u)
		{
			io_write8(boss + 0xBu, 0u);
			if (io_read16(boss + 0x50u) >= 0x100u)
				io_write8(boss + 0xBu, 0x10u);
			boss_spawn_with_facing(boss, &d0, p_count, p_sprite_flags, p_sprite_flags_out, &ignored_3, p_velocity, &ignored_4, p_source_data, &ignored_5);
			d0 = IN_PAGE(d0, 0x1Bu);
			if (unk_10400B < 6u)
			{
				io_write8(boss + 0x35u, d0);
				*p_spawn_flag = d0;
				return;
			}
			d0 = IN_PAGE(d0, 0x23u);
			io_write8(boss + 0x35u, d0);
			*p_spawn_flag = d0;
			return;
		}
		a6 = data_057d6a_ADDRESS;
		io_write16(boss + 0x50u, data_057d6a[io_read8(boss + 0x20u) & 3u]);
		io_write16(boss + 0x54u, io_read16(boss + 0x54u) - 0x14u);
		io_write16(boss + 0xAEu, 0xFFF3u);
		count = 0x21u;
		r65 = 0x21u;
		spawn_boss_group_plain(boss, &count, p_count, &ignored, p_sprite_flags_out, &d6, &ignored_2, &ignored_4, &ignored_8, &a6);
		boss_group_spawn_facing_right(boss, &d0, p_sprite_flags, p_sprite_flags_out, &d6, p_velocity, &ignored_4, p_source_data, &a6, &carry);
		io_write8(boss + 0x35u, 0x41u);
		*p_spawn_flag = d0;
		return;
	}
	t3 = *p_scroll_flags & 8u;
	*p_scroll_flags = t3;
	if (t3 != 0u)
	{
		io_write8(boss + 6u, 8u);
		io_write16(boss + 0x50u, 0x38u);
		d7 = (uint16_t)(0u - (d7 - 0x3Cu));
		io_write16(boss + 0x50u, io_read16(boss + 0x50u) + d7);
		io_write16(boss + 0xF0u, d7);
		io_write16(boss + 0x78u, 0x400u);
		io_write16(boss + 0xEEu, d6);
		d6 = (uint16_t)(d6 + 0x58u);
		io_write16(boss + 0x54u, d6);
		*p_scroll_flags = *p_scroll_flags | 0x8000u;
		if ((unk_1060AD & 1u) != 0u)
		{
			io_write8(boss + 0x35u, 0x19u);
			io_write8(boss + 0x31u, 5u);
			io_write8(boss + 0x6Cu, 0u);
			stack_C = *p_scroll_flags;
			stack_8 = a1;
			stack = a2;
			set_object_scroll_base(boss, p_sprite_flags_out, &ignored_6, &ignored_7);
			r76 = *p_sprite_flags_out;
			source_data = stack_8;
			r50 = stack;
			*p_scroll_flags = stack_C & ~8u;
			*p_scroll_flags = *p_scroll_flags | 0x8000u;
			r79 = *p_scroll_flags;
			initialise_boss_attack_layer(boss, source_data, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, &ignored_2);
			count = 0x153u;
			r65 = 0x153u;
			spawn_boss_group_plain(boss, &count, p_count, &ignored, p_sprite_flags_out, &d6, &ignored_2, &ignored_4, &ignored_8, &ignored_5);
			*p_spawn_flag = d0;
			boss_group_spawn_facing_right(boss, p_spawn_flag, p_sprite_flags, p_sprite_flags_out, &d6, p_velocity, &ignored_4, p_source_data, &ignored_5, &carry);
			return;
		}
		if ((unk_104302 & 0x80u) == 0u)
		{
			io_write8(boss + 0x6Cu, 0u);
			if (unk_1040F8 != 0u)
			{
				r79 = *p_scroll_flags;
				initialise_boss_attack_layer(boss, a1, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, p_velocity);
				*p_spawn_flag = spawn_flag;
				return;
			}
			io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
			io_write16(boss + 0x50u, 0xB8u);
			io_write16(boss + 0x50u, io_read16(boss + 0x50u) + io_read16(boss + 0xF0u));
			r79 = *p_scroll_flags;
			initialise_boss_attack_layer(boss, a1, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, p_velocity);
			*p_spawn_flag = spawn_flag;
			return;
		}
		if ((int8_t)unk_10611E >= 0)
		{
			io_write8(boss + 0x6Cu, 0u);
			io_write8(boss + 0x31u, 5u);
			io_write8(boss + 0x35u, 0xDu);
			set_object_default_direction(boss);
			*p_scroll_flags = *p_scroll_flags | 0x8000u;
			r79 = *p_scroll_flags;
			initialise_boss_attack_layer(boss, a1, &ignored, p_sprite_flags_out, p_scroll_flags, &ignored_2);
			initialize_object_position(boss);
			sprite_index = 0x513Eu;
			boss_spawn_group_mirrored(boss, &sprite_index, p_count, p_sprite_flags_out, &ignored_5);
			d0 = 0x1120101u;
			r65 = 0x1120101u;
			boss_group_spawn_with_direction(boss, &d0, p_count, p_sprite_flags, p_sprite_flags_out, &ignored_3, p_velocity, &ignored_4, p_source_data, &ignored_5, &carry);
			io_write16(boss + 0x78u, 0u);
			io_write16(boss + 0x50u, io_read16(boss + 0xE0u));
			*p_spawn_flag = d0;
			return;
		}
		io_write8(boss + 0x6Cu, 0u);
		io_write8(boss + 0x31u, 5u);
		io_write8(boss + 0x35u, 0x2Du);
		set_object_default_direction(boss);
		*p_scroll_flags = *p_scroll_flags | 0x8000u;
		*p_scroll_flags = *p_scroll_flags & ~8u;
		r79 = *p_scroll_flags;
		initialise_boss_attack_layer(boss, a1, &ignored, p_sprite_flags_out, p_scroll_flags, &ignored_2);
		boss_spawn_with_facing(boss, &d0, p_count, p_sprite_flags, p_sprite_flags_out, &ignored_3, p_velocity, &ignored_4, p_source_data, &ignored_5);
		io_write16(boss + 0xB0u, 8u);
		io_write16(boss + 0x78u, 0u);
		io_write16(boss + 0x54u, 0x38u);
		stack = r49;
		d0 = IN_PAGE(d0, io_read8(boss + 0x20u));
		d0 = LINKED(d0, d0 & 3u);
		d0 = LINKED(d0, (uint16_t)(d0 << 1));
		d0 = LINKED(d0, io_read16(stack + (uint16_t)d0));
		io_write16(boss + 0x50u, d0);
		*p_spawn_flag = d0;
		return;
	}
	if (unk_104300 == 3u)
	{
		io_write8(boss + 6u, 8u);
		*p_scroll_flags = *p_scroll_flags | 0x8000u;
		io_write8(boss + 0x35u, 0x19u);
		io_write8(boss + 0x31u, 5u);
		io_write8(boss + 0x6Cu, 0u);
		stack_C = *p_scroll_flags;
		stack_8 = a1;
		stack = a2;
		set_object_scroll_base(boss, p_sprite_flags_out, &ignored_6, &ignored_7);
		r76 = *p_sprite_flags_out;
		source_data = stack_8;
		r50 = stack;
		*p_scroll_flags = stack_C & ~8u;
		*p_scroll_flags = *p_scroll_flags | 0x8000u;
		r79 = *p_scroll_flags;
		initialise_boss_attack_layer(boss, source_data, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, &ignored_2);
		count = 0x153u;
		r65 = 0x153u;
		spawn_boss_group_plain(boss, &count, p_count, &ignored, p_sprite_flags_out, &d6, &ignored_2, &ignored_4, &ignored_8, &ignored_5);
		*p_spawn_flag = d0;
		boss_group_spawn_facing_right(boss, p_spawn_flag, p_sprite_flags, p_sprite_flags_out, &d6, p_velocity, &ignored_4, p_source_data, &ignored_5, &carry);
		return;
	}
	d6_2 = 0xE0u;
	io_write8(boss + 0x6Cu, 1u);
	io_write8(boss + 6u, 0x10u);
	if (unk_1060AD != 0u || unk_105852 == 0u)
	{
		d7 += 0x38u;
		spawn_flag = 0u;
		if ((unk_106009 & 1u) != 0u)
		{
			d7 = (uint16_t)(0u - (d7 - 0x138u));
			spawn_flag = (uint8_t)(spawn_flag + 1u);
		}
		d7 += 0x60u;
	}
	else
	{
		a6 = unk_105852;
		*p_source_data = data_04f8ee_ADDRESS;
		d7 = (uint16_t)((int8_t)TABLE8(data_04f8ee, (uint32_t)(int16_t)IN_PAGE(d7, io_read8(boss + 0x20u))) + mem_read16(a6 + 0x50u));
		t4 = mem_read16(a6 + 0x54u) + 0x20u;
		d6_2 = t4;
		if ((int16_t)t4 < 0 || d6_2 < 0x20u)
			d6_2 = 0xE0u;
	}
	io_write16(boss + 0x50u, d7);
	io_write16(boss + 0x54u, d6_2);
	io_write8(boss + 0x31u, 2u);
	io_write8(boss + 0x13u, 1u);
	io_write8(boss + 0x32u, 0x28u);
	io_write8(boss + 0x24u, 1u);
	io_write16(boss + 0xD6u, 0x78u);
	r79 = *p_scroll_flags;
	initialise_boss_attack_variant((uint8_t)spawn_flag, boss, a1, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, p_velocity);
	if ((unk_1060AD & 1u) != 0u)
	{
		if (unk_104318 == 0u)
		{
			r79 = *p_scroll_flags;
			*p_spawn_flag = spawn_flag;
			return;
		}
		io_write8(boss + 0x13u, 0u);
		reset_boss_after_spawn(boss, &ignored_10, p_count, &ignored, p_sprite_flags_out, &ignored_2, &ignored_8, &ignored_5);
		compute_direction_table_values(boss, &ignored_10, &y_result);
		io_write16(boss + 0x50u, y_result);
		set_horse_walk_speed(boss);
		spawn_mounted_boss_group_facing(boss, &d0, p_count, p_sprite_flags, p_sprite_flags_out, p_velocity, p_source_data, &ignored_5);
		io_write16(boss + 0x78u, 0u);
		io_write16(boss + 0xAEu, 0xFFDFu);
		io_write16(boss + 0xB0u, 8u);
		io_write8(boss + 0x35u, 0x18u);
		r79 = *p_scroll_flags;
		*p_spawn_flag = d0;
		return;
	}
	if ((unk_106118 & 0x10u) != 0u)
	{
		a1 = unk_10615C;
		io_write16(boss + 0x50u, ((io_read8(boss + 0x20u) & 3u) << 3) + mem_read16(a1 + 0x50u) - 0x20u);
		io_write16(boss + 0x54u, mem_read16(a1 + 0x54u) - 0x28u);
		io_write8(boss + 0xFAu, 2u);
		io_write8(boss + 0x31u, 5u);
		io_write8(boss + 0x35u, 0x54u);
		io_write8(boss + 0x13u, 0u);
		io_write8(boss + 0xC0u, io_read8(boss + 0xC0u) & 0x80u);
		io_write8(boss + 0x12u, 0u);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0x9379u);
		boss_spawn_with_facing(boss, &d0, p_count, p_sprite_flags, p_sprite_flags_out, &ignored_3, p_velocity, &ignored_4, p_source_data, &ignored_5);
		r79 = *p_scroll_flags;
		*p_spawn_flag = d0;
		return;
	}
	if ((unk_106118 & 0x20u) == 0u)
	{
		r79 = *p_scroll_flags;
		*p_spawn_flag = spawn_flag;
		return;
	}
	if (unk_1040F8 == 0u)
	{
		a1 = SPRITE_RAM + 0x1C80u;
		count_3 = 3u;
		for (;;)
		{
			if (a1 == boss || io_read8(a1 + 2u) == 0u || io_read8(a1 + 0x31u) != 5u || io_read8(a1 + 0x35u) < 0x44u)
			{
				t5 = count_3 - 1u;
				count_3 = t5;
				a1 += 0x300u;
				if (t5 == 0xFFFFu)
					break;
				continue;
			}
			io_write8(boss + 0xFAu, 1u);
			io_write8(boss + 0x31u, 5u);
			if (io_read8(a1 + 0x35u) < 0x46u)
			{
				io_write8(boss + 0x35u, io_read8(a1 + 0x35u));
				io_write16(boss + 0x50u, ((io_read8(boss + 0x20u) & 3u) << 4) + 0x668u - unk_106032 + 0x1A0u);
				io_write16(boss + 0x54u, 0x58u);
				io_write8(boss + 2u, io_read8(boss + 2u) | 2u);
				boss_spawn_with_facing(boss, &d0, p_count, p_sprite_flags, p_sprite_flags_out, &ignored_3, p_velocity, &ignored_4, p_source_data, &ignored_5);
				r79 = *p_scroll_flags;
				*p_spawn_flag = d0;
				return;
			}
			if (io_read8(a1 + 0x35u) >= 0x48u)
			{
				io_write16(boss + 0x50u, ((uint32_t)(int8_t)(io_read8(boss + 0x20u) - io_read8(a1 + 0x20u)) << 4) + io_read16(a1 + 0x50u));
				io_write16(boss + 0x54u, io_read16(a1 + 0x54u));
				a2 = io_read32(a1 + 0xDCu);
				io_write8(boss + 0xC2u, io_read16(boss + 0x50u) - mem_read16(a2 + 0xCu));
				io_write8(boss + 0xC3u, io_read16(boss + 0x54u) - mem_read16(a2 + 8u));
			}
			else
			{
				a2 = io_read32(a1 + 0xDCu);
				io_write16(boss + 0x54u, mem_read16(a2 + 8u) + 0x21u);
				io_write8(boss + 0xC3u, 0x21u);
				d1_2 = (uint16_t)(((io_read8(boss + 0x20u) & 3u) << 4) - 0x10u);
				io_write16(boss + 0x50u, mem_read16(a2 + 0xCu) + d1_2);
				io_write8(boss + 0xC2u, (uint8_t)d1_2);
			}
			io_write32(boss + 0xDCu, a2);
			io_write8(boss + 2u, io_read8(boss + 2u) | 2u);
			io_write8(boss + 0x35u, 0x49u);
			boss_spawn_with_facing(boss, &d0, p_count, p_sprite_flags, p_sprite_flags_out, &ignored_3, p_velocity, &ignored_4, p_source_data, &ignored_5);
			r50 = a2;
			r79 = *p_scroll_flags;
			*p_spawn_flag = d0;
			return;
		}
		io_write16(boss + 0x50u, ((io_read8(boss + 0x20u) & 3u) << 4) + 0x5C0u - unk_106032 + 0x1A0u);
		io_write16(boss + 0x54u, 0x58u);
		io_write8(boss + 0xFAu, 1u);
		boss_spawn_with_facing(boss, &d0, p_count, p_sprite_flags, p_sprite_flags_out, &ignored_3, p_velocity, &ignored_4, p_source_data, &ignored_5);
		r79 = *p_scroll_flags;
		*p_spawn_flag = d0;
		return;
	}
	io_write16(boss + 0x50u, ((io_read8(boss + 0x20u) & 3u) << 4) + 0x5C0u - unk_106032 + 0x1A0u);
	io_write16(boss + 0x54u, 0x58u);
	io_write8(boss + 0xFAu, 1u);
	boss_spawn_with_facing(boss, &d0, p_count, p_sprite_flags, p_sprite_flags_out, &ignored_3, p_velocity, &ignored_4, p_source_data, &ignored_5);
	r79 = *p_scroll_flags;
	*p_spawn_flag = d0;
}

/* Adds a signed velocity delta to the object's x-position at offset 0x50, choosing the table entry by
   the facing direction at offset 2. */
uint32_t apply_object_x_velocity(uint32_t delta, uint32_t object)
{
	if ((io_read8(object + 2u) & 0x10u) == 0u)
		return delta;
	if ((io_read8(object + 2u) & 0x20u) == 0u)
	{
		delta = (delta & ~0xFFFFu) | unk_104110;
		delta = (delta & ~0xFFFFu) | (uint16_t)(0u - delta);
		io_write16(object + 0x50u, io_read16(object + 0x50u) + delta);
		return delta;
	}
	delta = (delta & ~0xFFFFu) | unk_104114;
	delta = (delta & ~0xFFFFu) | (uint16_t)(0u - delta);
	io_write16(object + 0x50u, io_read16(object + 0x50u) + delta);
	return delta;
}

/* Adds a velocity delta to the object's y-position at offset 0x54, choosing the table entry by the
   facing direction at offset 2. */
uint32_t apply_object_y_velocity(uint32_t delta, uint32_t object)
{
	if ((io_read8(object + 2u) & 0x10u) == 0u)
		return delta;
	if ((io_read8(object + 2u) & 0x20u) != 0u)
	{
		delta = (delta & ~0xFFFFu) | unk_104116;
		io_write16(object + 0x54u, io_read16(object + 0x54u) + delta);
		return delta;
	}
	delta = (delta & ~0xFFFFu) | unk_104112;
	io_write16(object + 0x54u, io_read16(object + 0x54u) + delta);
	return delta;
}

/* Updates four horse rider boss sprite slots by calling the per-slot update routine for each one. */
void update_horse_rider_boss_slots(uint32_t *p_slot_count, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_animation_link, uint32_t *p_animation_flags, uint32_t *p_speed, uint32_t *p_object_slot)
{
	uint32_t slot_index = 0, sprite_slot = 0;

	sprite_slot = SPRITE_RAM + 0x1C80u;
	slot_index = 0u;
	update_horse_rider_slot(sprite_slot, &slot_index, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_speed, p_object_slot);
	sprite_slot = SPRITE_RAM + 0x1F80u;
	slot_index = 1u;
	update_horse_rider_slot(sprite_slot, &slot_index, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_speed, p_object_slot);
	sprite_slot = SPRITE_RAM + 0x2280u;
	slot_index = 2u;
	update_horse_rider_slot(sprite_slot, &slot_index, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_speed, p_object_slot);
	sprite_slot = SPRITE_RAM + 0x2580u;
	slot_index = 3u;
	*p_slot_count = slot_index;
	update_horse_rider_slot(sprite_slot, p_slot_count, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_speed, p_object_slot);
}

/* Updates one horse rider boss sprite slot, either advancing an active rider or initialising a new one
   from the player record and spawning its boss group. */
void update_horse_rider_slot(uint32_t sprite_slot, uint32_t *p_slot_index, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_animation_link, uint32_t *p_animation_flags, uint32_t *p_speed, uint32_t *p_object_slot)
{
	uint32_t slot_index = *p_slot_index;
	uint32_t animation_flags = *p_animation_flags;
	uint32_t carry = 0;
	uint8_t d0 = 0;
	uint32_t a1 = 0, a2 = 0, action_table = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	if ((io_read8(sprite_slot + 3u) & 1u) == 0u)
	{
		if (io_read8(sprite_slot + 2u) != 0u)
		{
			horse_rider_update_dismount_timer(sprite_slot);
			*p_speed = apply_object_x_velocity(*p_speed, sprite_slot);
			*p_speed = apply_object_y_velocity(*p_speed, sprite_slot);
			slot_index = io_read8(sprite_slot + 0x31u);
			action_table = code_table_04ff40_ADDRESS;
			*p_slot_index = slot_index;
			*p_animation_flags = animation_flags;
			run_object_action_dispatch(action_table, p_slot_index, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, &ignored_3, p_speed, &sprite_slot, &ignored_4, p_object_slot, &ignored_5, &carry);
			return;
		}
		animation_flags = clear_object_word_fields(sprite_slot);
		if ((unk_104173 & shl32(1u, (int)(slot_index))) != 0u && unk_1061A2 == 0u)
		{
			io_write8(sprite_slot + 0xFFu, slot_index);
			a2 = data_04ff14[slot_index & 0x3FFFu];
			if (mem_read8(a2 + 0x10u) == 0u)
			{
				mem_write8(a2 + 0x10u, 0x81u);
				mem_write8(a2 + 0x14u, 4u);
			}
			unk_104173 &= ~shl32(1u, (int)(slot_index));
			a1 = player_records[slot_index & 0x3FFFu];
			a2 = mem_read32(a1);
			r50 = a2;
			a1 += 8u;
			d0 = mem_read8(a1);
			a1++;
			animation_flags = IN_PAGE(animation_flags, mem_read8(a1));
			io_write8(sprite_slot + 0x20u, d0);
			io_write8(sprite_slot + 0x2Du, animation_flags);
			animation_flags = IN_PAGE(animation_flags, unk_104300);
			animation_flags = (uint16_t)(int8_t)animation_flags;
			animation_flags = (uint16_t)(animation_flags << 1);
			animation_flags = TABLE16(area_words_06796e, (uint32_t)(int16_t)animation_flags);
			r79 = animation_flags;
			a1++;
			if ((int8_t)mem_read8(a2 + 0x10u) >= 0)
				mem_write8(a2 + 0x14u, 4u);
			io_write8(sprite_slot + 0x1Bu, mem_read8(a2 + 0x14u));
			io_write8(sprite_slot + 0x27u, mem_read8(a2 + 0x11u));
			io_write8(sprite_slot + 0x31u, 3u);
			initialise_boss_attack_layer(sprite_slot, a1, &ignored, p_animation_link, &animation_flags, &ignored_2);
			set_mount_vertical_speed(sprite_slot);
			boss_spawn_with_facing(sprite_slot, &slot_index, p_sprite_index, p_sprite_attributes, p_animation_link, &ignored_3, p_speed, &ignored_4, p_object_slot, &ignored_5);
			io_write8(sprite_slot + 6u, 0x20u);
			io_write16(sprite_slot + 0x22u, io_read16(sprite_slot + 0x22u) | 0x8100u);
			slot_index = set_object_vertical_state(slot_index, sprite_slot);
			horse_rider_reset_animations(sprite_slot);
		}
	}
	*p_slot_index = slot_index;
	*p_animation_flags = animation_flags;
}

/* Sets the object's vertical speed from a direction-indexed table and applies the mount's walk speed. */
void set_mount_vertical_speed(uint32_t object)
{
	uint32_t d6 = 0;

	d6 = mem_read16(data_05866c[unk_104300] + (uint16_t)((io_read8(object + 0x20u) & 3u) << 1));
	d6 = adjust_vertical_speed(d6);
	io_write16(object + 0x50u, d6);
	set_horse_walk_speed(object);
}

/* Dispatches the horse rider boss to the handler for its current state read from offset 0x35, or to a
   special handler when the alternate mode flag is set. */
void run_horse_rider_state_handler(uint32_t *p_state, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_animation_link, uint32_t *p_animation_flags, uint32_t *p_carry_value, uint32_t *p_speed, uint32_t *p_object, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t state = *p_state;
	uint32_t object = *p_object;
	uint32_t carry = *p_carry;

	if (unk_10611E != 0u)
		boss_spawn_attack_group(&state, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_carry_value, p_speed, &object, p_source_data, p_object_slot, p_source_data_2, &carry);
	else
	{
		state = IN_PAGE(state, io_read8(object + 0x35u));
		state = LINKED(state, (uint16_t)(state << 2));
		switch ((uint16_t)state)
		{
		case 4:
			reset_horse_rider_speeds(object, &state, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_carry_value, p_speed, p_source_data, p_object_slot, p_source_data_2, &carry);
			break;
		case 8:
			dismount_horse_rider(object, &state, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_carry_value, p_speed, p_source_data, p_object_slot, p_source_data_2, &carry);
			break;
		case 12:
			boss_update_or_spawn_group(object, &state, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_carry_value, p_speed, p_source_data, p_object_slot, p_source_data_2, &carry);
			break;
		case 16:
			r65 = state;
			boss_entrance_sequence(&state, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_carry_value, p_speed, &object, p_source_data, p_object_slot, p_source_data_2, &carry);
			break;
		case 20:
			r65 = state;
			boss_group_countdown(&state, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_carry_value, p_speed, &object, p_source_data, p_object_slot, p_source_data_2, &carry);
			break;
		case 0:
			boss_entrance_screen_check(&state, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_carry_value, p_speed, &object, p_source_data, p_object_slot, p_source_data_2, &carry);
			break;
		}
	}
	*p_state = state;
	*p_object = object;
	*p_carry = carry;
}

/* Clears the horse rider's motion fields at offsets 0x78 through 0x7F and continues with the next state
   handler. */
void reset_horse_rider_speeds(uint32_t object, uint32_t *p_state, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_animation_link, uint32_t *p_animation_flags, uint32_t *p_carry_value, uint32_t *p_speed, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
	boss_spawn_group_and_update(object, p_state, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_carry_value, p_speed, p_source_data, p_object_slot, p_source_data_2, &carry);
	*p_carry = carry;
}

/* Counts down the dismount timer; when it reaches one the rider dismounts, resets animations, spawns the
   dismounted sprite groups, and advances to the next state. */
void dismount_horse_rider(uint32_t object, uint32_t *p_state, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_animation_link, uint32_t *p_animation_flags, uint32_t *p_carry_value, uint32_t *p_speed, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t state = *p_state;
	uint32_t carry = *p_carry;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x34u);
	io_write8(object + 0x34u, t1 - 1u);
	if (t1 != 1u)
	{
		boss_spawn_wave_group(state, *p_sprite_index, object, p_sprite_attributes, p_animation_link, p_animation_flags, p_carry_value, p_source_data, p_object_slot, p_source_data_2);
		*p_state = d0;
		update_object_screen_x_clamped(object, p_state, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_carry_value, p_speed, p_object_slot, &carry);
		*p_carry = carry;
		return;
	}
	horse_rider_reset_animations(object);
	state = (state & ~0xFFFFu) | 0x5B5Du;
	boss_spawn_group_mirrored(object, &state, p_sprite_index, p_animation_link, &ignored);
	state = (state & ~0xFFFFu) | 0x5C48u;
	if (unk_104300 == 6u)
		state = (state & ~0xFFFFu) | 0x7473u;
	boss_spawn_followup_mirrored(object, &state, p_sprite_index, p_sprite_attributes, p_animation_link, p_speed, &ignored_2, p_source_data_2);
	io_write8(object + 0x35u, io_read8(object + 0x35u) + 1u);
	boss_spawn_wave_group(state, *p_sprite_index, object, p_sprite_attributes, p_animation_link, p_animation_flags, p_carry_value, p_source_data, p_object_slot, p_source_data_2);
	*p_state = d0;
	update_object_screen_x_clamped(object, p_state, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_carry_value, p_speed, p_object_slot, &carry);
	*p_carry = carry;
}

/* Updates the boss when its group is already active, otherwise spawns the boss group first and then
   updates it. */
void boss_update_or_spawn_group(uint32_t boss, uint32_t *p_screen_x, uint32_t *p_sprite_flags, uint32_t *p_tile_value, uint32_t *p_sprite_attributes, uint32_t *p_threshold, uint32_t *p_screen_y, uint32_t *p_speed_offset, uint32_t *p_camera_table, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	if (io_read8(boss + 0xAu) != 0u)
	{
		boss_spawn_wave_group(*p_screen_x, *p_sprite_flags, boss, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_camera_table, p_sprite_data, p_source_data);
		update_object_screen_x_clamped(boss, p_screen_x, p_sprite_flags, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_speed_offset, p_sprite_data, &carry);
	}
	else
		boss_spawn_group_and_update(boss, p_screen_x, p_sprite_flags, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_speed_offset, p_camera_table, p_sprite_data, p_source_data, &carry);
	*p_carry = carry;
}

/* Spawns the boss's sprite groups with direction and mirror, sets the group timer, then updates the
   boss's screen position. */
void boss_spawn_group_and_update(uint32_t boss, uint32_t *p_screen_x, uint32_t *p_sprite_flags, uint32_t *p_tile_value, uint32_t *p_sprite_attributes, uint32_t *p_threshold, uint32_t *p_screen_y, uint32_t *p_speed_offset, uint32_t *p_camera_table, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t count = 0, d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	io_write8(boss + 0x34u, 0x18u);
	count = 0x12C00CAu;
	r65 = 0x12C00CAu;
	spawn_boss_group_with_flip(boss, &count, &ignored, p_sprite_attributes, p_source_data);
	d0 = 0x1120101u;
	if (unk_104300 == 6u)
		d0 = 0x190018Fu;
	r65 = d0;
	boss_group_spawn_with_direction(boss, &d0, p_sprite_flags, p_tile_value, p_sprite_attributes, p_screen_y, p_speed_offset, &ignored_2, &ignored_3, p_source_data, &carry);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
	boss_spawn_wave_group(d0, *p_sprite_flags, boss, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_camera_table, p_sprite_data, p_source_data);
	*p_screen_x = d0;
	update_object_screen_x_clamped(boss, p_screen_x, p_sprite_flags, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_speed_offset, p_sprite_data, &carry);
	*p_carry = carry;
}

/* Checks the boss group timer and sprite slots; when the group is ready, spawns the boss entrance, sets
   the camera, and updates the boss. */
void boss_entrance_sequence(uint32_t *p_screen_x, uint32_t *p_sprite_flags, uint32_t *p_tile_value, uint32_t *p_sprite_attributes, uint32_t *p_threshold, uint32_t *p_screen_y, uint32_t *p_speed_offset, uint32_t *p_boss, uint32_t *p_camera_table, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_carry)
{
	uint32_t sprite_flags = *p_sprite_flags;
	uint32_t boss = *p_boss;
	uint32_t carry = *p_carry;
	uint32_t a1 = 0, count = 0, d1 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, register_address = 0, sprite_index = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	if (io_read8(boss + 0x34u) != 0u)
	{
		t1 = io_read8(boss + 0x34u);
		io_write8(boss + 0x34u, t1 - 1u);
		if (t1 != 1u)
		{
			update_boss_scroll_layer(p_screen_x, &sprite_flags, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_speed_offset, &boss, &ignored_3, &ignored_4, p_source_data, &carry);
			boss_spawn_wave_group(*p_screen_x, sprite_flags, boss, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_camera_table, p_sprite_data, p_source_data);
			*p_sprite_flags = d1;
			update_object_screen_x_clamped(boss, p_screen_x, p_sprite_flags, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_speed_offset, p_sprite_data, &carry);
			*p_boss = boss;
			*p_carry = carry;
			return;
		}
	}
	a1 = SPRITE_RAM + 0x1C80u;
	count = 3u;
	r65 = 3u;
	do
	{
		if (a1 != boss && io_read8(a1 + 2u) != 0u && io_read8(a1 + 0x31u) == 0u && (io_read8(a1 + 0x35u) < 4u || (io_read8(a1 + 0x35u) == 4u && io_read8(a1 + 0x34u) != 0u)))
		{
			update_boss_scroll_layer(&count, &sprite_flags, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_speed_offset, &boss, &ignored_3, &ignored_4, p_source_data, &carry);
			boss_spawn_wave_group(count, sprite_flags, boss, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_camera_table, p_sprite_data, p_source_data);
			*p_sprite_flags = d1;
			update_object_screen_x_clamped(boss, p_screen_x, p_sprite_flags, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_speed_offset, p_sprite_data, &carry);
			*p_boss = boss;
			*p_carry = carry;
			return;
		}
		t2 = count - 1u;
		count = t2;
		r65 = count;
		a1 += 0x300u;
	} while (t2 != 0xFFFFu);
	set_sprite_priority_flags(boss);
	sprite_index = 0x4B3Du;
	boss_spawn_group_mirrored(boss, &sprite_index, &sprite_flags, p_sprite_attributes, p_source_data);
	*p_screen_x = 0x1120101u;
	r65 = 0x1120101u;
	boss_group_spawn_with_direction(boss, p_screen_x, &ignored, p_tile_value, p_sprite_attributes, p_screen_y, &ignored_2, &ignored_3, &ignored_4, p_source_data, &carry);
	spawn_boss_projectile_type_a(boss, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, &ignored_2, p_source_data);
	register_address = unk_106118_ADDRESS;
	d1 = 0u;
	set_camera_axis_table((uint8_t)d1, register_address);
	if (unk_104300 == 6u)
	{
		register_address = unk_106119_ADDRESS;
		d1 = 1u;
		set_camera_axis_table((uint8_t)d1, register_address);
	}
	io_write8(boss + 0x34u, 0x30u);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
	io_write16(boss + 0xAEu, 0xFFDFu);
	io_write16(boss + 0xB0u, 0x18u);
	io_write8(boss + 0x2Cu, io_read8(boss + 0x2Du));
	update_boss_scroll_layer(p_screen_x, &d1, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_speed_offset, &boss, &ignored_3, &ignored_4, p_source_data, &carry);
	boss_spawn_wave_group(*p_screen_x, d1, boss, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_camera_table, p_sprite_data, p_source_data);
	*p_sprite_flags = d1;
	update_object_screen_x_clamped(boss, p_screen_x, p_sprite_flags, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_speed_offset, p_sprite_data, &carry);
	*p_boss = boss;
	*p_carry = carry;
}

/* Decrements the boss group timer; while it is positive the boss is updated, and when it reaches one the
   boss group is re-initialised. */
void boss_group_countdown(uint32_t *p_screen_x, uint32_t *p_sprite_flags, uint32_t *p_tile_value, uint32_t *p_sprite_attributes, uint32_t *p_threshold, uint32_t *p_screen_y, uint32_t *p_speed_offset, uint32_t *p_boss, uint32_t *p_camera_table, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_carry)
{
	uint32_t boss = *p_boss;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(boss + 0x34u);
	io_write8(boss + 0x34u, t1 - 1u);
	if (t1 != 1u)
	{
		update_boss_scroll_layer(p_screen_x, p_sprite_flags, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_speed_offset, &boss, &ignored, &ignored_2, p_source_data, &carry);
		boss_spawn_wave_group(*p_screen_x, *p_sprite_flags, boss, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_camera_table, p_sprite_data, p_source_data);
		update_object_screen_x_clamped(boss, p_screen_x, p_sprite_flags, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_speed_offset, p_sprite_data, &carry);
	}
	else
	{
		io_write8(boss + 0x35u, 0u);
		boss_set_entry_window(p_screen_x, p_sprite_flags, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_speed_offset, &boss, p_camera_table, p_sprite_data, p_source_data, &carry);
	}
	*p_boss = boss;
	*p_carry = carry;
}

/* Checks the boss's screen boundary and a free sprite slot; when both pass, spawns the boss entrance
   group, sets the camera, and updates the boss. */
void boss_entrance_screen_check(uint32_t *p_screen_x, uint32_t *p_sprite_flags, uint32_t *p_tile_value, uint32_t *p_sprite_attributes, uint32_t *p_threshold, uint32_t *p_screen_y, uint32_t *p_speed_offset, uint32_t *p_boss, uint32_t *p_camera_table, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_carry)
{
	uint32_t boss = *p_boss;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, sprite_index = 0;

	*p_screen_y = 0u;
	r82 = 0u;
	r84 = 0u;
	*p_speed_offset = (*p_speed_offset & ~0xFFFFu) | io_read16(boss + 0xAEu);
	check_screen_boundary(boss, p_tile_value, p_threshold, p_screen_y, p_speed_offset, &carry);
	r74 = *p_tile_value;
	io_write16(boss + 0x36u, (*p_tile_value & ~0xFF00u) | (r74 & 0xFF00u));
	check_sprite_slot_free(boss, p_screen_x, &carry);
	if (carry == 0u)
	{
		sprite_index = 0x513Eu;
		boss_spawn_group_mirrored(boss, &sprite_index, p_sprite_flags, p_sprite_attributes, p_source_data);
		*p_screen_x = 0x1120101u;
		r65 = 0x1120101u;
		boss_group_spawn_with_direction(boss, p_screen_x, p_sprite_flags, p_tile_value, p_sprite_attributes, p_screen_y, &ignored, &ignored_2, &ignored_3, p_source_data, &carry);
		spawn_boss_projectile_type_a(boss, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, &ignored, p_source_data);
		io_write16(boss + 0xAEu, 0xFFDFu);
		io_write16(boss + 0xB0u, 0x18u);
		io_write8(boss + 0x2Cu, io_read8(boss + 0x2Du));
		unk_1040F8 = 0x40000u;
		boss_set_entry_window(p_screen_x, p_sprite_flags, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_speed_offset, &boss, p_camera_table, p_sprite_data, p_source_data, &carry);
	}
	*p_boss = boss;
	*p_carry = carry;
}

/* Sets the boss's sprite window and animation step, runs its pre-entry update, then clamps its screen X. */
void boss_set_entry_window(uint32_t *p_scroll_x, uint32_t *p_screen_x, uint32_t *p_sprite_data, uint32_t *p_speed_offset, uint32_t *p_new_screen_x, uint32_t *p_sprite_y_low, uint32_t *p_sprite_y_high, uint32_t *p_boss, uint32_t *p_spawn_flags, uint32_t *p_linked_object, uint32_t *p_source_data, uint32_t *p_carry)
{
	uint32_t boss = *p_boss;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0;

	io_write16(boss + 0x64u, 8u);
	io_write16(boss + 0x66u, 6u);
	io_write16(boss + 0x68u, 0u);
	io_write16(boss + 0x6Au, 0x2Cu);
	io_write16(boss + 0xE0u, io_read16(boss + 0x54u));
	io_write8(boss + 0x31u, io_read8(boss + 0x31u) + 1u);
	update_boss_scroll_layer(p_scroll_x, p_screen_x, p_sprite_data, p_speed_offset, p_new_screen_x, p_sprite_y_low, p_sprite_y_high, &boss, &ignored, &ignored_2, p_source_data, &carry);
	boss_spawn_wave_group(*p_scroll_x, *p_screen_x, boss, p_sprite_data, p_speed_offset, p_new_screen_x, p_sprite_y_low, p_spawn_flags, p_linked_object, p_source_data);
	update_object_screen_x_clamped(boss, p_scroll_x, p_screen_x, p_sprite_data, p_speed_offset, p_new_screen_x, p_sprite_y_low, p_sprite_y_high, p_linked_object, &carry);
	*p_boss = boss;
	*p_carry = carry;
}

/* Scans sprite RAM slots from offset 0x1C80 for a free one matching the object, returning the slot count
   and a carry flag. */
void check_sprite_slot_free(uint32_t object, uint32_t *p_count, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t a1 = 0, count = 0;
	uint16_t t1 = 0;

	a1 = SPRITE_RAM + 0x1C80u;
	count = 3u;
	for (;;)
	{
		if (a1 != object && io_read8(object + 0x31u) == 0u)
		{
			carry = 0u;
			if (io_read8(object + 0x35u) != 0u)
			{
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				r65 = count;
				break;
			}
		}
		a1 += 0x300u;
		t1 = count - 1u;
		count = t1;
		if (t1 == 0xFFFFu)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
			r65 = count;
			break;
		}
	}
	*p_count = count;
	*p_carry = carry;
}

/* Updates the boss each frame, dispatching its state handler, then checks whether it has walked far
   enough off screen to trigger its exit sequence. */
void boss_update_state(uint32_t *p_sub_state, uint32_t *p_screen_x, uint32_t *p_sprite_data, uint32_t *p_speed_offset, uint32_t *p_new_screen_x, uint32_t *p_sprite_y_low, uint32_t *p_timer_value, uint32_t *p_boss, uint32_t *p_spawn_flags, uint32_t *p_linked_object, uint32_t *p_source_data, uint32_t *p_carry)
{
	uint32_t boss = *p_boss;
	uint32_t carry = *p_carry;
	uint32_t d7 = 0, ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0;

	if (unk_10611E != 0u)
		boss_spawn_attack_group(p_sub_state, p_screen_x, p_sprite_data, p_speed_offset, p_new_screen_x, p_sprite_y_low, &d7, &boss, p_spawn_flags, p_linked_object, p_source_data, &carry);
	else
	{
		update_boss_scroll_layer(&ignored, p_screen_x, p_sprite_data, p_speed_offset, p_new_screen_x, p_sprite_y_low, &d7, &boss, &ignored_2, p_linked_object, p_source_data, &carry);
		boss_dispatch_state_handler(boss, p_sub_state, p_screen_x, p_sprite_data, p_speed_offset, p_new_screen_x, &d7, p_linked_object, p_source_data);
		boss_spawn_wave_group(*p_sub_state, *p_screen_x, boss, p_sprite_data, p_speed_offset, p_new_screen_x, p_sprite_y_low, p_spawn_flags, p_linked_object, p_source_data);
		update_object_screen_x_clamped(boss, p_sub_state, p_screen_x, p_sprite_data, p_speed_offset, p_new_screen_x, p_sprite_y_low, &d7, p_linked_object, &carry);
		carry = 0u;
		if ((int16_t)io_read16(boss + 0x50u) >= 0)
		{
			if ((io_read8(boss + 0x36u) & 0x20u) != 0u)
			{
				io_write16(boss + 0x36u, io_read16(boss + 0x36u) & 0xDFFFu);
				io_write8(boss + 0x22u, io_read8(boss + 0x22u) & 0x7Fu);
				io_write16(boss + 0x78u, 0u);
				io_write8(boss + 0x31u, 3u);
				carry = 0u;
				io_write8(boss + 0x6Cu, 1u);
			}
			else
			{
				d7 = (d7 & ~0xFFFFu) | io_read16(boss + 0xF0u);
				d7 = (d7 & ~0xFFFFu) | (uint16_t)(d7 + 0xB8u);
				t1 = io_read16(boss + 0x50u);
				carry = (uint16_t)d7 < t1;
				if ((uint16_t)d7 <= t1)
				{
					io_write16(boss + 0x36u, io_read16(boss + 0x36u) & 0xDFFFu);
					io_write8(boss + 0x22u, io_read8(boss + 0x22u) & 0x7Fu);
					io_write16(boss + 0x78u, 0u);
					io_write8(boss + 0x31u, 3u);
					carry = 0u;
					io_write8(boss + 0x6Cu, 1u);
				}
			}
		}
	}
	*p_timer_value = d7;
	*p_boss = boss;
	*p_carry = carry;
}

/* Increments the boss's animation step, spawns its group with facing, runs the pre-entry update, and
   clears its facing and velocity when a flag is set. */
void boss_spawn_group_entry(uint32_t *p_spawn_flags, uint32_t *p_screen_x, uint32_t *p_sprite_data, uint32_t *p_speed_offset, uint32_t *p_new_screen_x, uint32_t *p_sprite_y_low, uint32_t *p_sprite_y_high, uint32_t *p_boss, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t boss = *p_boss;
	uint32_t carry = *p_carry;

	io_write8(boss + 0x31u, io_read8(boss + 0x31u) + 1u);
	io_write16(boss + 0xB0u, 8u);
	boss_spawn_with_facing(boss, p_spawn_flags, p_screen_x, p_sprite_data, p_speed_offset, p_sprite_y_low, p_sprite_y_high, p_source_data, p_object_slot, p_source_data_2);
	update_boss_scroll_layer(p_spawn_flags, p_screen_x, p_sprite_data, p_speed_offset, p_new_screen_x, p_sprite_y_low, p_sprite_y_high, &boss, p_source_data, p_object_slot, p_source_data_2, &carry);
	if ((io_read8(boss + 0x37u) & 0x40u) != 0u)
	{
		io_write8(boss + 0x13u, 0u);
		carry = 0u;
		io_write8(boss + 0x24u, 0u);
	}
	*p_boss = boss;
	*p_carry = carry;
}

/* Sets the boss's facing flags and spawns its group using spawn_boss_group_with_facing. */
void boss_spawn_with_facing(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_count, uint32_t *p_sprite_attributes, uint32_t *p_d6, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	io_write16(boss + 0xAEu, 0xFFDFu);
	spawn_boss_group_with_facing(boss, p_spawn_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_d6, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
}

/* Spawns the boss group by selecting the facing direction when the boss is not yet facing, or spawning
   with a fixed direction otherwise, then sets the object's animation and clears its state. */
void spawn_boss_group_with_facing(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_count_3, uint32_t *p_sprite_attributes, uint32_t *p_d6, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	*p_spawn_flags = 1u;
	r65 = 1u;
	spawn_boss_group_plain(boss, p_spawn_flags, &ignored, &ignored_2, p_sprite_attributes, p_d6, &ignored_3, &ignored_4, &ignored_5, p_source_data_2);
	if (io_read8(boss + 0x2Cu) == 0u)
		select_boss_group_facing_direction(boss, p_spawn_flags, p_sprite_index, p_count_3, p_sprite_attributes, p_d6, p_active_flag, p_object_slot, p_source_data, p_source_data_2);
	else
	{
		*p_spawn_flags = 0x6E0000u;
		r65 = 0x6E0000u;
		boss_group_spawn_with_direction(boss, p_spawn_flags, p_sprite_index, p_count_3, p_sprite_attributes, p_d6, p_active_flag, p_object_slot, p_source_data, p_source_data_2, &carry);
	}
	io_write16(boss + 0x64u, 6u);
	io_write16(boss + 0x66u, 0x15u);
	io_write16(boss + 0x68u, 0u);
	io_write16(boss + 0x6Au, 0u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x80u);
	io_write8(boss + 0x12u, 0u);
}

/* Selects the sprite flags and facing direction for the boss group spawn based on the boss state byte,
   then delegates to the appropriate spawn function. */
void select_boss_group_facing_direction(uint32_t boss, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_count, uint32_t *p_count_3, uint32_t *p_count_3_2, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t carry = 0;

	if (io_read8(boss + 0x20u) == 2u)
	{
		*p_sprite_flags = 0x890097u;
		r65 = 0x890097u;
		boss_group_spawn_with_direction(boss, p_sprite_flags, p_sprite_index, p_count, p_count_3, p_count_3_2, p_active_flag, p_object_slot, p_source_data, p_source_data_2, &carry);
		return;
	}
	if (io_read8(boss + 0x20u) < 2u)
	{
		*p_sprite_flags = 3u;
		r65 = 3u;
		boss_group_spawn_facing_left(boss, p_sprite_flags, p_sprite_index, p_count, p_count_3, p_count_3_2, p_active_flag, p_object_slot, p_source_data, p_source_data_2);
		return;
	}
	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | 0x97u;
	r65 = *p_sprite_flags;
	if (unk_104300 != 4u || io_read8(boss + 0xCDu) == 0u)
	{
		boss_group_spawn_facing_left(boss, p_sprite_flags, p_sprite_index, p_count, p_count_3, p_count_3_2, p_active_flag, p_object_slot, p_source_data, p_source_data_2);
		return;
	}
	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | 0x6Cu;
	r65 = *p_sprite_flags;
	boss_group_spawn_facing_left(boss, p_sprite_flags, p_sprite_index, p_count, p_count_3, p_count_3_2, p_active_flag, p_object_slot, p_source_data, p_source_data_2);
}

/* Updates the boss each frame, checking scroll position to spawn groups, dispatching state handlers, and
   advancing animation and screen position. */
void update_boss_state(uint32_t *p_scroll_position, uint32_t *p_boss_flags, uint32_t *p_count, uint32_t *p_sprite_attributes, uint32_t *p_extra_data, uint32_t *p_sprite_flags, uint32_t *p_count_3, uint32_t *p_boss, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_sound_data, uint32_t *p_carry)
{
	uint32_t scroll_position = *p_scroll_position;
	uint32_t boss = *p_boss;
	uint32_t carry = *p_carry;
	uint8_t sound_byte = 0;
	uint16_t d2 = 0;
	uint32_t a1 = 0, action_table = 0, d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, sprite_index = 0;
	uint8_t t1 = 0, t4 = 0, t5 = 0;
	uint16_t t2 = 0, t3 = 0;

	if (unk_104300 == 5u || (unk_104302 & 0x80u) == 0u)
	{
		scroll_position = (scroll_position & ~0xFFFFu) | io_read16(boss + 0x54u);
		r65 = scroll_position;
		if ((uint16_t)scroll_position >= 0x120u)
		{
			*p_scroll_position = scroll_position;
			spawn_or_clear_boss_group(boss, p_scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_sprite_flags, p_count_3, p_source_data, p_source_data_2, p_sound_data, &carry);
			*p_boss = boss;
			*p_carry = carry;
			return;
		}
		if ((unk_104302 & 0x80u) == 0u && (io_read8(boss + 0x22u) & 0x80u) == 0u && io_read8(boss + 0x31u) != 5u && io_read8(boss + 0xFAu) == 0u)
		{
			scroll_position = io_read32(boss + 0x50u) - 0x630000u;
			r65 = scroll_position;
			if (scroll_position >= 0x1350000u)
			{
				*p_scroll_position = scroll_position;
				spawn_or_clear_boss_group(boss, p_scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_sprite_flags, p_count_3, p_source_data, p_source_data_2, p_sound_data, &carry);
				*p_boss = boss;
				*p_carry = carry;
				return;
			}
		}
	}
	if (unk_10611E != 0u)
	{
		*p_scroll_position = scroll_position;
		boss_spawn_attack_group(p_scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_count_3, &boss, p_source_data, p_source_data_2, p_sound_data, &carry);
		*p_boss = boss;
		*p_carry = carry;
		return;
	}
	if (io_read8(boss + 0x2Eu) != 0u && mem_read8(io_read32(boss + 0xC4u) + 0x31u) >= 4u)
	{
		io_write16(boss + 0xC6u, 0u);
		io_write16(boss + 0xC4u, 0u);
		io_write8(boss + 0x2Cu, 0u);
		io_write8(boss + 0x2Eu, 0u);
		io_write8(boss + 0x75u, 0u);
		io_write8(boss + 0x13u, 0u);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0xECFFu);
		if (unk_104162 == 0u && io_read8(boss + 0x6Cu) != 0u && (io_read8(boss + 0x60u) & 0x80u) != 0u)
		{
			io_write8(boss + 0x60u, 0xC0u);
			io_write8(boss + 0x35u, 0u);
			clear_object_velocities(boss);
			io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x8000u);
			if (io_read8(boss + 0x17u) != 0xFFu)
				io_write8(boss + 0x17u, 0u);
			t1 = io_read8(boss + 0xAu);
			carry = t1 < 0xFFu;
			if (t1 == 0xFFu)
			{
				*p_scroll_position = scroll_position;
				*p_boss = boss;
				*p_carry = carry;
				return;
			}
			carry = 0u;
			io_write8(boss + 0xAu, 0u);
			*p_scroll_position = scroll_position;
			*p_boss = boss;
			*p_carry = carry;
			return;
		}
		scroll_position = (scroll_position & ~0xFFFFu) | io_read16(boss + 0x22u);
		r65 = scroll_position;
		*p_boss_flags = (*p_boss_flags & ~0xFFFFu) | (uint16_t)scroll_position;
		t2 = *p_boss_flags & 0xE804u;
		*p_boss_flags = (*p_boss_flags & ~0xFFFFu) | t2;
		r67 = *p_boss_flags;
		if (t2 == 0u)
		{
			if ((scroll_position & 1u) == 0u)
			{
				t3 = scroll_position & 0x402u;
				scroll_position = (scroll_position & ~0xFFFFu) | t3;
				r65 = scroll_position;
				if (t3 != 0u)
					boss_group_spawner(boss, &scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_sprite_flags, p_count_3, p_source_data, p_source_data_2, p_sound_data, &carry);
			}
			else
			{
				spawn_boss_group_with_direction(boss, p_sprite_attributes, p_sprite_flags, p_sound_data);
				scroll_position = 0x7D007Au;
				r65 = 0x7D007Au;
				boss_group_spawn_with_direction(boss, &scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_sprite_flags, p_count_3, p_source_data, p_source_data_2, p_sound_data, &carry);
				io_write16(boss + 0x54u, io_read16(boss + 0x54u) - 8u);
				io_write16(boss + 0xAEu, io_read16(boss + 0xAEu) + 8u);
				io_write8(boss + 0x2Cu, io_read8(boss + 0x2Du));
			}
			io_write8(boss + 0x12u, 0u);
		}
	}
	if (io_read8(boss + 0xFu) == 0u && (io_read8(boss + 0x60u) & 1u) == 0u)
	{
		update_boss_scroll_layer(&scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_count_3, &boss, p_source_data, p_source_data_2, p_sound_data, &carry);
		io_write16(boss + 0x36u, io_read16(boss + 0x36u) & 0xDFFFu);
		t4 = io_read8(boss + 0x31u);
		carry = t4 < 4u;
		if (t4 == 4u)
		{
			*p_scroll_position = scroll_position;
			*p_boss = boss;
			*p_carry = carry;
			return;
		}
		boss_spawn_on_clear(boss, &scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_count_3, p_source_data_2, p_sound_data);
		check_boss_spawn_ready(boss, &scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_count_3, p_source_data_2, p_sound_data);
		if (io_read8(boss + 0x31u) == 5u)
		{
			*p_scroll_position = scroll_position;
			update_boss_group_variant_with_linked(p_scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_count_3, &boss, p_source_data, p_source_data_2, p_sound_data, &carry);
			*p_boss = boss;
			*p_carry = carry;
			return;
		}
		update_sprite_animation(boss);
		run_horse_rider_state_step(&scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_count_3, &boss, p_source_data_2, p_sound_data);
		check_player_fire_input(&scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_count_3, &boss, p_source_data_2, p_sound_data);
		run_horse_rider_spawn_step(scroll_position, *p_source_data_2, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_count_3, &boss, p_sound_data);
		boss_dispatch_state_handler(boss, &d0, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_count_3, p_source_data_2, p_sound_data);
		boss_spawn_wave_group(d0, *p_boss_flags, boss, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_source_data, p_source_data_2, p_sound_data);
		*p_scroll_position = scroll_position;
		update_object_screen_x_clamped(boss, p_scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_count_3, p_source_data_2, &carry);
		*p_boss = boss;
		*p_carry = carry;
		return;
	}
	io_write8(boss + 0x60u, io_read8(boss + 0x60u) & ~1u);
	scroll_position = (scroll_position & ~0xFFu) | io_read8(boss + 0x6Fu);
	scroll_position = scroll_position & ~0xF0u;
	t5 = scroll_position;
	scroll_position = (scroll_position & ~0xFFu) | (uint8_t)(t5 - 0xBu);
	if (t5 >= 0xBu)
	{
		decrement_boss_timer_and_tick(boss, &scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_source_data, p_source_data_2, p_sound_data);
		update_boss_scroll_layer(&scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_count_3, &boss, p_source_data, p_source_data_2, p_sound_data, &carry);
		io_write16(boss + 0x36u, io_read16(boss + 0x36u) & 0xDFFFu);
		t4 = io_read8(boss + 0x31u);
		carry = t4 < 4u;
		if (t4 != 4u)
		{
			boss_spawn_on_clear(boss, &scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_count_3, p_source_data_2, p_sound_data);
			check_boss_spawn_ready(boss, &scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_count_3, p_source_data_2, p_sound_data);
			if (io_read8(boss + 0x31u) == 5u)
				update_boss_group_variant_with_linked(&scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_count_3, &boss, p_source_data, p_source_data_2, p_sound_data, &carry);
			else
			{
				update_sprite_animation(boss);
				run_horse_rider_state_step(&scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_count_3, &boss, p_source_data_2, p_sound_data);
				check_player_fire_input(&scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_count_3, &boss, p_source_data_2, p_sound_data);
				run_horse_rider_spawn_step(scroll_position, *p_source_data_2, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_count_3, &boss, p_sound_data);
				boss_dispatch_state_handler(boss, &d0, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_count_3, p_source_data_2, p_sound_data);
				boss_spawn_wave_group(d0, *p_boss_flags, boss, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_source_data, p_source_data_2, p_sound_data);
				update_object_screen_x_clamped(boss, &scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_count_3, p_source_data_2, &carry);
			}
		}
		*p_scroll_position = scroll_position;
		*p_boss = boss;
		*p_carry = carry;
		return;
	}
	scroll_position = (scroll_position & ~0xFFu) | io_read8(boss + 0x6Fu);
	scroll_position = scroll_position & ~0xF0u;
	if ((uint8_t)scroll_position == 0xAu)
	{
		carry = 0u;
		io_write8(boss + 0x6Fu, 0u);
		*p_scroll_position = scroll_position;
		*p_boss = boss;
		*p_carry = carry;
		return;
	}
	if (io_read8(boss + 0x2Cu) == 4u)
	{
		io_write8(boss + 6u, io_read8(boss + 0xE4u));
		io_write8(boss + 0x83u, io_read8(boss + 0x83u) & ~8u);
		io_write8(boss + 0x103u, io_read8(boss + 0x103u) & ~8u);
		io_write8(boss + 0x183u, io_read8(boss + 0x183u) & ~8u);
		io_write8(boss + 0x203u, io_read8(boss + 0x203u) & ~8u);
		io_write8(boss + 0x283u, io_read8(boss + 0x283u) & ~8u);
	}
	io_write8(boss + 0x2Cu, 0u);
	mem_write16(io_read32(boss + 0xE6u) + 0x12u, io_read16(boss + 0x22u));
	if ((io_read8(boss + 0x23u) & 8u) != 0u)
	{
		action_table = code_table_05077c_ADDRESS;
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x8000u);
		io_write8(boss + 0x60u, 0u);
		io_write8(boss + 0x6Cu, 0u);
		io_write8(boss + 0x31u, io_read8(boss + 0x31u) + 1u);
		scroll_position = (scroll_position & ~0xFFu) | io_read8(boss + 0x6Fu);
		r67 = (r67 & ~0xFFu) | (uint8_t)scroll_position;
		*p_scroll_position = scroll_position;
		run_object_action_dispatch(action_table, p_scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_count_3, &boss, p_source_data, p_source_data_2, p_sound_data, &carry);
		*p_boss = boss;
		*p_carry = carry;
		return;
	}
	carry = advance_sprite_scroll(boss);
	scroll_position = (scroll_position & ~0xFFu) | io_read8(boss + 0x2Eu);
	if ((scroll_position & 0x7Fu) != 0u)
	{
		a1 = io_read32(boss + 0xC4u);
		mem_write8(a1 + 0x31u, 3u);
		scroll_position = (scroll_position & ~0xFFu) | 0x40u;
		*p_boss_flags = (*p_boss_flags & ~0xFFFFu) | io_read16(boss + 0x50u);
		d2 = (uint16_t)(io_read16(boss + 0x54u) + 0x10u);
		r70 = d2;
		mem_write16(a1 + 0x50u, *p_boss_flags);
		mem_write16(a1 + 0x54u, d2);
		mem_write8(a1 + 0x26u, scroll_position);
		mem_write16(a1 + 0x7Eu, 0xFFC0u);
		mem_write16(a1 + 0x7Au, 0u);
		mem_write16(a1 + 0x78u, 0u);
		mem_write16(a1 + 0x7Cu, 0u);
		io_write8(boss + 0x2Eu, 0u);
	}
	if (io_read8(boss + 0xFu) == 0u)
	{
		io_write8(boss + 2u, io_read8(boss + 2u) | 2u);
		action_table = code_table_05073c_ADDRESS;
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x8000u);
		io_write8(boss + 0x60u, 0u);
		io_write8(boss + 0x6Cu, 0u);
		io_write8(boss + 0x31u, io_read8(boss + 0x31u) + 1u);
		scroll_position = (scroll_position & ~0xFFu) | io_read8(boss + 0x6Fu);
		r67 = (r67 & ~0xFFu) | (uint8_t)scroll_position;
		*p_scroll_position = scroll_position;
		run_object_action_dispatch(action_table, p_scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_count_3, &boss, p_source_data, p_source_data_2, p_sound_data, &carry);
		*p_boss = boss;
		*p_carry = carry;
		return;
	}
	if (io_read8(boss + 0xFu) == 1u)
	{
		sound_byte = 7u;
		queue_or_play_sound(sound_byte, *p_sound_data);
		io_write8(boss + 0x31u, io_read8(boss + 0x31u) + 1u);
		spawn_boss_entry_group(boss, &scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, &ignored_3, &ignored_4, p_sound_data);
		*p_scroll_position = scroll_position;
		update_boss_group_linked_objects(p_scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_count_3, &boss, p_source_data, p_source_data_2, p_sound_data, &carry);
		*p_boss = boss;
		*p_carry = carry;
		return;
	}
	io_write16(boss + 0x78u, 0x600u);
	io_write16(boss + 0x7Au, 0u);
	io_write16(boss + 0x7Eu, 0u);
	io_write16(boss + 0x7Cu, 0u);
	sprite_index = 0xAu;
	boss_spawn_first_group(boss, &sprite_index, p_boss_flags, &ignored, p_sprite_attributes, p_sprite_flags, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
	scroll_position = 9u;
	boss_spawn_followup_group(boss, &scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_sprite_flags, p_count_3, &ignored_3, p_source_data_2, p_sound_data, &carry);
	carry = reset_object_combat_state(boss);
	io_write8(boss + 0x35u, 0x38u);
	io_write8(boss + 0x31u, io_read8(boss + 0x31u) + 2u);
	io_write8(boss + 0x6Cu, 0u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x8000u);
	io_write8(boss + 0x60u, 0u);
	io_write8(boss + 0xFu, 0u);
	io_write8(boss + 0xBu, 0u);
	io_write8(boss + 6u, 0x40u);
	*p_scroll_position = scroll_position;
	update_boss_group_variant_with_linked(p_scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_count_3, &boss, p_source_data, p_source_data_2, p_sound_data, &carry);
	*p_boss = boss;
	*p_carry = carry;
}

/* Spawns the boss group when its state is below 4, or clears the group state when the state is 4 or
   above and the sub-timer has expired. */
void spawn_or_clear_boss_group(uint32_t boss, uint32_t *p_count_2, uint32_t *p_sprite_index, uint32_t *p_count, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry_result, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint8_t sound_byte = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint8_t t1 = 0;

	if (io_read8(boss + 0x31u) < 4u)
	{
		sound_byte = 7u;
		*p_carry_result = queue_or_play_sound(sound_byte, *p_carry_result);
		count = 0x153u;
		r65 = 0x153u;
		spawn_boss_group_plain(boss, &count, p_sprite_index, &ignored, p_count_3, p_active_flag, &ignored_2, &ignored_3, &ignored_4, p_carry_result);
		boss_group_spawn_facing_right(boss, &ignored_5, p_count, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2, p_carry_result, &carry);
		io_write8(boss + 0x31u, 4u);
		io_write8(boss + 0x35u, 0x12u);
		io_write8(boss + 0x34u, 0x3Cu);
		io_write16(boss + 0x7Au, 0u);
		io_write16(boss + 0x78u, 0u);
		io_write16(boss + 0x7Eu, 0u);
		io_write16(boss + 0x7Cu, 0u);
		check_group_slot_state(boss, p_count_2, &carry);
	}
	else if (io_read8(boss + 0x31u) != 4u)
		clear_group_state(boss, p_count_2, p_source_data, p_carry_result, &carry);
	else
	{
		t1 = io_read8(boss + 0x35u);
		carry = t1 < 0x12u;
		if (t1 != 0x12u)
			clear_group_state(boss, p_count_2, p_source_data, p_carry_result, &carry);
	}
	*p_carry = carry;
}

/* Applies the object's speed to its screen X, clamping at boundaries and setting flags, then updates the
   mounted sprite batch. */
void update_object_screen_x_clamped(uint32_t object, uint32_t *p_sprite_flags, uint32_t *p_screen_x, uint32_t *p_sprite_data, uint32_t *p_speed_offset, uint32_t *p_new_screen_x, uint32_t *p_sprite_y_low, uint32_t *p_sprite_y_high, uint32_t *p_linked_object, uint32_t *p_carry)
{
	uint32_t sprite_data = *p_sprite_data;
	uint32_t carry = *p_carry;
	uint16_t d0 = 0;
	uint32_t current_position = 0, d1 = 0, d6 = 0, d7 = 0, ignored = 0;
	uint32_t t1 = 0;

	io_write8(object + 0x36u, io_read8(object + 0x36u) & 0x3Fu);
	io_write32(object + 0x5Cu, io_read32(object + 0x50u));
	io_write32(object + 0xD0u, io_read32(object + 0x54u));
	add_linked_object_offset(object, &ignored, p_linked_object);
	get_object_speed_offset(object, &ignored, &d1, &current_position);
	if (((io_read8(object + 0x23u) & 0x40u) != 0u && ((int16_t)io_read16(object + 0x78u) < 0 || io_read16(object + 0x78u) == 0u)) || io_read8(object + 0x31u) < 2u || io_read8(object + 0x2Cu) == 4u)
	{
		io_write32(object + 0x50u, d1);
		io_write32(object + 0xB8u, io_read32(object + 0x50u));
		io_write32(object + 0xBCu, io_read32(object + 0x54u));
		update_mounted_sprite_batch(object, p_sprite_flags, &d1, &sprite_data, p_new_screen_x, &d6, &d7, &carry);
		*p_screen_x = d1;
		*p_sprite_data = (*p_sprite_data & 0xFFFFFF00u) | (sprite_data & 0xFFu);
		*p_sprite_y_low = (*p_sprite_y_low & 0xFFFF0000u) | (d6 & 0xFFFFu);
		*p_sprite_y_high = (*p_sprite_y_high & 0xFFFF0000u) | (d7 & 0xFFFFu);
		*p_carry = carry;
		return;
	}
	d0 = io_read16(object + 0x22u);
	if ((int32_t)d1 <= 0x1700000)
	{
		if ((unk_104302 & 0x80u) != 0u)
		{
			t1 = io_read32(object + 0x54u) + ((uint32_t)(int16_t)io_read16(object + 0x7Cu) << 8);
			io_write16(object + 0x56u, t1);
			io_write16(object + 0x54u, t1 >> 16);
			io_write8(object + 0x36u, io_read8(object + 0x36u) | 0x80u);
			io_write32(object + 0x50u, d1);
			io_write32(object + 0xB8u, io_read32(object + 0x50u));
			io_write32(object + 0xBCu, io_read32(object + 0x54u));
			update_mounted_sprite_batch(object, p_sprite_flags, &d1, &sprite_data, p_new_screen_x, &d6, &d7, &carry);
			*p_screen_x = d1;
			*p_sprite_data = (*p_sprite_data & 0xFFFFFF00u) | (sprite_data & 0xFFu);
			*p_sprite_y_low = (*p_sprite_y_low & 0xFFFF0000u) | (d6 & 0xFFFFu);
			*p_sprite_y_high = (*p_sprite_y_high & 0xFFFF0000u) | (d7 & 0xFFFFu);
			*p_carry = carry;
			return;
		}
		if ((unk_105852 == 0u || (int16_t)io_read16(object + 0x78u) < 0) && (int32_t)d1 < 0x900000)
		{
			if ((d0 & 0x402u) == 0u)
			{
				update_object_screen_x(object, p_speed_offset, p_new_screen_x, &carry);
				if (carry == 0u)
				{
					d1 = current_position;
					io_write32(object + 0x50u, d1);
					io_write32(object + 0xB8u, io_read32(object + 0x50u));
					io_write32(object + 0xBCu, io_read32(object + 0x54u));
					update_mounted_sprite_batch(object, p_sprite_flags, &d1, &sprite_data, p_new_screen_x, &d6, &d7, &carry);
					*p_screen_x = d1;
					*p_sprite_data = (*p_sprite_data & 0xFFFFFF00u) | (sprite_data & 0xFFu);
					*p_sprite_y_low = (*p_sprite_y_low & 0xFFFF0000u) | (d6 & 0xFFFFu);
					*p_sprite_y_high = (*p_sprite_y_high & 0xFFFF0000u) | (d7 & 0xFFFFu);
					*p_carry = carry;
					return;
				}
			}
			else
				update_object_screen_x(object, p_speed_offset, p_new_screen_x, &carry);
			if ((int16_t)io_read16(object + 0x78u) >= 0)
			{
				io_write8(object + 0x36u, io_read8(object + 0x36u) | 0x80u);
				io_write32(object + 0x50u, d1);
				io_write32(object + 0xB8u, io_read32(object + 0x50u));
				io_write32(object + 0xBCu, io_read32(object + 0x54u));
				update_mounted_sprite_batch(object, p_sprite_flags, &d1, &sprite_data, p_new_screen_x, &d6, &d7, &carry);
				*p_screen_x = d1;
				*p_sprite_data = (*p_sprite_data & 0xFFFFFF00u) | (sprite_data & 0xFFu);
				*p_sprite_y_low = (*p_sprite_y_low & 0xFFFF0000u) | (d6 & 0xFFFFu);
				*p_sprite_y_high = (*p_sprite_y_high & 0xFFFF0000u) | (d7 & 0xFFFFu);
				*p_carry = carry;
				return;
			}
			if (current_position < 0x900000u)
			{
				d1 = current_position;
				io_write8(object + 0x36u, io_read8(object + 0x36u) | 0x80u);
				io_write32(object + 0x50u, d1);
				io_write32(object + 0xB8u, io_read32(object + 0x50u));
				io_write32(object + 0xBCu, io_read32(object + 0x54u));
				update_mounted_sprite_batch(object, p_sprite_flags, &d1, &sprite_data, p_new_screen_x, &d6, &d7, &carry);
				*p_screen_x = d1;
				*p_sprite_data = (*p_sprite_data & 0xFFFFFF00u) | (sprite_data & 0xFFu);
				*p_sprite_y_low = (*p_sprite_y_low & 0xFFFF0000u) | (d6 & 0xFFFFu);
				*p_sprite_y_high = (*p_sprite_y_high & 0xFFFF0000u) | (d7 & 0xFFFFu);
				*p_carry = carry;
				return;
			}
			d1 = 0x900000u;
			io_write8(object + 0x36u, io_read8(object + 0x36u) | 0x80u);
			io_write32(object + 0x50u, d1);
			io_write32(object + 0xB8u, io_read32(object + 0x50u));
			io_write32(object + 0xBCu, io_read32(object + 0x54u));
			update_mounted_sprite_batch(object, p_sprite_flags, &d1, &sprite_data, p_new_screen_x, &d6, &d7, &carry);
			*p_screen_x = d1;
			*p_sprite_data = (*p_sprite_data & 0xFFFFFF00u) | (sprite_data & 0xFFu);
			*p_sprite_y_low = (*p_sprite_y_low & 0xFFFF0000u) | (d6 & 0xFFFFu);
			*p_sprite_y_high = (*p_sprite_y_high & 0xFFFF0000u) | (d7 & 0xFFFFu);
			*p_carry = carry;
			return;
		}
		if ((d0 & 0x402u) == 0u)
		{
			update_object_screen_x(object, p_speed_offset, p_new_screen_x, &carry);
			if (carry == 0u)
				d1 = current_position;
		}
		else
			update_object_screen_x(object, p_speed_offset, p_new_screen_x, &carry);
	}
	else
	{
		if ((d0 & 0x402u) != 0u)
		{
			update_object_screen_x(object, p_speed_offset, p_new_screen_x, &carry);
			if ((int16_t)io_read16(object + 0x78u) >= 0)
				d1 = 0x1700000u;
			io_write8(object + 0x36u, io_read8(object + 0x36u) | 0x40u);
			io_write32(object + 0x50u, d1);
			io_write32(object + 0xB8u, io_read32(object + 0x50u));
			io_write32(object + 0xBCu, io_read32(object + 0x54u));
			update_mounted_sprite_batch(object, p_sprite_flags, &d1, &sprite_data, p_new_screen_x, &d6, &d7, &carry);
			*p_screen_x = d1;
			*p_sprite_data = (*p_sprite_data & 0xFFFFFF00u) | (sprite_data & 0xFFu);
			*p_sprite_y_low = (*p_sprite_y_low & 0xFFFF0000u) | (d6 & 0xFFFFu);
			*p_sprite_y_high = (*p_sprite_y_high & 0xFFFF0000u) | (d7 & 0xFFFFu);
			*p_carry = carry;
			return;
		}
		update_object_screen_x(object, p_speed_offset, p_new_screen_x, &carry);
		if (carry)
		{
			if ((int16_t)io_read16(object + 0x78u) >= 0)
				d1 = 0x1700000u;
			io_write8(object + 0x36u, io_read8(object + 0x36u) | 0x40u);
		}
		else
			d1 = current_position;
	}
	io_write32(object + 0x50u, d1);
	io_write32(object + 0xB8u, io_read32(object + 0x50u));
	io_write32(object + 0xBCu, io_read32(object + 0x54u));
	update_mounted_sprite_batch(object, p_sprite_flags, &d1, &sprite_data, p_new_screen_x, &d6, &d7, &carry);
	*p_screen_x = d1;
	*p_sprite_data = (*p_sprite_data & 0xFFFFFF00u) | (sprite_data & 0xFFu);
	*p_sprite_y_low = (*p_sprite_y_low & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_sprite_y_high = (*p_sprite_y_high & 0xFFFF0000u) | (d7 & 0xFFFFu);
	*p_carry = carry;
}

/* Applies the object's speed to its screen X position, wrapping around when it goes past the screen
   edge. */
void update_object_screen_x(uint32_t object, uint32_t *p_x_offset, uint32_t *p_new_screen_x, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t new_screen_x = 0;

	*p_x_offset = (uint32_t)(int16_t)io_read16(object + 0x7Cu) << 8;
	new_screen_x = io_read32(object + 0x54u) + *p_x_offset;
	if ((unk_106118 & 8u) == 0u || (int16_t)io_read16(object + 0x7Cu) < 0 || io_read16(object + 0x7Cu) == 0u || (io_read8(object + 0x22u) & 8u) != 0u)
	{
		carry = 0u;
		io_write32(object + 0x54u, new_screen_x);
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	}
	else if ((io_read8(object + 0x23u) & 2u) != 0u)
	{
		if (new_screen_x >= 0xD90000u)
		{
			io_write16(object + 0x7Cu, 0u);
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
		}
		else
		{
			carry = 0u;
			io_write32(object + 0x54u, new_screen_x);
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		}
	}
	else if (new_screen_x >= 0xC90000u)
	{
		io_write16(object + 0x7Cu, 0u);
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	}
	else
	{
		carry = 0u;
		io_write32(object + 0x54u, new_screen_x);
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	}
	*p_new_screen_x = new_screen_x;
	*p_carry = carry;
}

/* Reads the object's speed offset and adds it to the object's current position to produce the new
   position. */
void get_object_speed_offset(uint32_t object, uint32_t *p_speed_offset, uint32_t *p_new_position, uint32_t *p_current_position)
{
	uint8_t d1 = 0, d2 = 0;
	uint32_t new_position = 0, speed_offset = 0;

	speed_offset = 0u;
	d1 = io_read8(object + 0x37u);
	d2 = 0x10u;
	if ((int16_t)io_read16(object + 0x78u) < 0)
		d2 = 0x20u;
	if ((d1 & d2) == 0u)
		speed_offset = (uint32_t)(int16_t)io_read16(object + 0x78u) << 8;
	new_position = io_read32(object + 0x50u);
	*p_current_position = new_position;
	new_position += speed_offset;
	*p_speed_offset = speed_offset;
	*p_new_position = new_position;
}

/* Adds the linked object's speed offset to the object's position when the link flag is set. */
void add_linked_object_offset(uint32_t object, uint32_t *p_speed_offset, uint32_t *p_linked_object)
{
	uint32_t t1 = 0;

	if ((io_read8(object + 0x23u) & 0x40u) == 0u)
		return;
	*p_linked_object = io_read32(object + 0xDCu);
	*p_speed_offset = (uint32_t)(int16_t)mem_read16(*p_linked_object + 0x78u) << 8;
	t1 = io_read32(object + 0x50u) + *p_speed_offset;
	io_write16(object + 0x52u, t1);
	io_write16(object + 0x50u, t1 >> 16);
}

/* Applies a sprite offset from a table to the linked object's position, optionally flipping the offset
   direction. */
uint32_t apply_mounted_sprite_offset(uint32_t screen_x, uint32_t object, uint32_t linked_object)
{
	uint16_t d0 = 0, d4 = 0;
	uint32_t a2 = 0;

	if (io_read8(linked_object + 0x74u) == 0u)
		return screen_x;
	screen_x = (screen_x & ~0xFFFFu) | io_read16(object + 0xECu);
	screen_x = (screen_x & ~0xFFFFu) | (uint16_t)(screen_x - 5u);
	if ((uint16_t)screen_x < 6u)
		a2 = offset_pairs_0505ca_ADDRESS;
	else
	{
		screen_x = (screen_x & ~0xFFFFu) | (uint16_t)(screen_x - 0xC5u);
		if ((uint16_t)screen_x < 0xBu)
			a2 = 0x505E2u;
		else
		{
			screen_x = (screen_x & ~0xFFFFu) | (uint16_t)(screen_x - 0x54u);
			if ((uint16_t)screen_x >= 8u)
			{
				screen_x = (screen_x & ~0xFFFFu) | (uint16_t)(screen_x - 0xEu);
				if ((uint16_t)screen_x < 0xBu)
					a2 = 0x505E2u;
				else
				{
					screen_x = (screen_x & ~0xFFFFu) | (uint16_t)(screen_x - 0x32u);
					if ((uint16_t)screen_x >= 2u)
						return screen_x;
					screen_x = 0u;
					a2 = 0x505E2u;
				}
			}
			else
				a2 = 0x505EEu;
		}
	}
	screen_x = (screen_x & ~0xFFFFu) | (uint16_t)(screen_x << 2);
	a2 += (int16_t)screen_x;
	d0 = DATA16(a2);
	r65 = d0;
	a2 += 2u;
	r50 = a2 + 2u;
	d4 = DATA16(a2);
	r76 = d4;
	if ((io_read8(object + 0xBu) & 0x10u) != 0u)
	{
		d0 = (uint16_t)(0u - d0);
		r65 = d0;
	}
	screen_x = (screen_x & ~0xFFFFu) | io_read16(linked_object + 0xCu);
	screen_x = (screen_x & ~0xFFFFu) | (uint16_t)(screen_x + d0);
	io_write16(linked_object + 0xCu, screen_x);
	screen_x = (screen_x & ~0xFFFFu) | io_read16(linked_object + 8u);
	screen_x = (screen_x & ~0xFFFFu) | (uint16_t)(screen_x + d4);
	io_write16(linked_object + 8u, screen_x);
	return screen_x;
}

/* Sets the boss's scroll speed and facing direction from the flags, spawns its group, plays a sound,
   then finishes through the common finaliser. */
void boss_spawn_group_with_action(uint32_t *p_sprite_word, uint32_t *p_direction_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_unused_data, uint32_t *p_sprite_attributes, uint32_t *p_sound_number, uint32_t *p_boss, uint32_t *p_unused_address, uint32_t *p_unused_pointer, uint32_t *p_sound_data, uint32_t *p_carry)
{
	uint8_t direction_flags = (uint8_t)*p_direction_flags;
	uint32_t boss = *p_boss;
	uint32_t carry = *p_carry;
	uint8_t d2 = 0, sound_byte = 0;
	uint16_t d0 = 0;
	uint32_t count = 0, d1 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	d0 = 0x500u;
	d2 = 0x10u;
	r70 = 0x10u;
	if ((direction_flags & 0x80u) != 0u)
	{
		d0 = (uint16_t)(0u - d0);
		d2 = 0u;
		r70 = 0u;
	}
	io_write16(boss + 0x78u, d0);
	io_write8(boss + 0xBu, d2);
	io_write8(boss + 0x35u, 8u);
	count = 0x41u;
	r65 = 0x41u;
	spawn_boss_group_plain(boss, &count, &d1, &ignored, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, p_sound_data);
	boss_group_spawn_facing_right(boss, p_sprite_word, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, p_sound_data, &carry);
	io_write16(boss + 0x7Au, 0u);
	io_write16(boss + 0x7Cu, 0x600u);
	io_write16(boss + 0x7Eu, 0xFF80u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x30u);
	sound_byte = 7u;
	*p_sound_data = queue_or_play_sound(sound_byte, *p_sound_data);
	*p_direction_flags = d1;
	*p_boss = boss;
	update_boss_group_linked_objects(p_sprite_word, p_direction_flags, p_sprite_index, p_sprite_flags, p_unused_data, p_sprite_attributes, p_sound_number, p_boss, p_unused_address, p_unused_pointer, p_sound_data, &carry);
	*p_carry = carry;
}

/* Sets the boss's scroll speed and facing direction, picks its action state from a flag, spawns the
   first group, plays a sound, then finishes through the common finaliser. */
void boss_spawn_first_group_with_action(uint32_t *p_sprite_word, uint32_t *p_direction_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_unused_data, uint32_t *p_sprite_attributes, uint32_t *p_sound_number, uint32_t *p_boss, uint32_t *p_unused_address, uint32_t *p_unused_pointer, uint32_t *p_sound_data, uint32_t *p_carry)
{
	uint32_t boss = *p_boss;
	uint32_t carry = *p_carry;
	uint8_t d2 = 0, sound_byte = 0;
	uint16_t d0 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, sprite_index = 0;

	d0 = 0x100u;
	d2 = 0x10u;
	r70 = 0x10u;
	if ((*p_direction_flags & 0x80u) != 0u)
	{
		d0 = (uint16_t)(0u - d0);
		d2 = 0u;
		r70 = 0u;
	}
	io_write16(boss + 0xB2u, d0);
	io_write8(boss + 0xBu, d2);
	if ((io_read8(boss + 0x36u) & 4u) == 0u)
	{
		io_write8(boss + 0x35u, 0u);
		sprite_index = 6u;
	}
	else
	{
		io_write8(boss + 0x35u, 5u);
		sprite_index = 7u;
	}
	boss_spawn_first_group(boss, &sprite_index, p_direction_flags, &ignored, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, p_sound_data);
	boss_group_spawn_facing_right(boss, p_sprite_word, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, p_sound_data, &carry);
	sound_byte = 7u;
	*p_sound_data = queue_or_play_sound(sound_byte, *p_sound_data);
	*p_boss = boss;
	boss_clear_velocities_finish(p_sprite_word, p_direction_flags, p_sprite_index, p_sprite_flags, p_unused_data, p_sprite_attributes, p_sound_number, p_boss, p_unused_address, p_unused_pointer, p_sound_data, &carry);
	*p_carry = carry;
}

/* Spawns the boss's group on horseback or on foot depending on a flag, then finishes through the common
   finaliser. */
void boss_spawn_mounted_or_foot_group(uint32_t *p_sprite_word, uint32_t *p_direction_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_unused_data, uint32_t *p_sprite_attributes, uint32_t *p_sound_number, uint32_t *p_boss, uint32_t *p_unused_address, uint32_t *p_unused_pointer, uint32_t *p_sound_data, uint32_t *p_carry)
{
	uint32_t boss = *p_boss;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	io_write8(boss + 0x35u, 0x11u);
	clear_object_velocities(boss);
	if ((io_read8(boss + 0x37u) & 0x40u) != 0u)
	{
		boss_spawn_group_with_horse(boss, p_sprite_word, p_direction_flags, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, p_sound_data);
		boss_clear_velocities_finish(p_sprite_word, p_direction_flags, p_sprite_index, p_sprite_flags, p_unused_data, p_sprite_attributes, p_sound_number, &boss, p_unused_address, p_unused_pointer, p_sound_data, &carry);
	}
	else
	{
		boss_group_spawner(boss, p_sprite_word, p_direction_flags, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, p_sound_data, &carry);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0xB3FDu);
		io_write16(boss + 0x7Eu, 0x40u);
		carry = reset_object_combat_state(boss);
		boss_clear_velocities_finish(p_sprite_word, p_direction_flags, p_sprite_index, p_sprite_flags, p_unused_data, p_sprite_attributes, p_sound_number, &boss, p_unused_address, p_unused_pointer, p_sound_data, &carry);
	}
	*p_boss = boss;
	*p_carry = carry;
}

/* Spawns the boss's follow-up group, either through the action-spawn path or by spawning a plain group
   and a follow-up group with a sound, then finishes through the common finaliser. */
void boss_spawn_secondary_group(uint32_t *p_sprite_word, uint32_t *p_direction_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_unused_data, uint32_t *p_sprite_attributes, uint32_t *p_sound_number, uint32_t *p_boss, uint32_t *p_unused_address, uint32_t *p_unused_pointer, uint32_t *p_sound_data, uint32_t *p_carry)
{
	uint32_t boss = *p_boss;
	uint32_t carry = *p_carry;
	uint8_t sound_byte = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	if ((io_read16(boss + 0x22u) & 0x402u) != 0u)
	{
		*p_direction_flags = r67 & 0xFFu;
		boss_spawn_group_with_action(p_sprite_word, p_direction_flags, p_sprite_index, p_sprite_flags, p_unused_data, p_sprite_attributes, p_sound_number, &boss, p_unused_address, p_unused_pointer, p_sound_data, &carry);
	}
	else
	{
		io_write16(boss + 0x32u, 0x168u);
		io_write8(boss + 3u, io_read8(boss + 3u) | 8u);
		io_write8(boss + 6u, 2u);
		io_write8(boss + 0x35u, 7u);
		carry = advance_sprite_scroll(boss);
		io_write16(boss + 0x54u, io_read16(boss + 0x54u) - 0x1Cu);
		io_write16(boss + 0xAEu, io_read16(boss + 0xAEu) + 0x1Cu);
		count = 0x13u;
		r65 = 0x13u;
		spawn_boss_group_plain(boss, &count, p_direction_flags, &ignored, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
		*p_sprite_word = 0x23u;
		boss_spawn_followup_group(boss, p_sprite_word, p_direction_flags, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, p_sound_data, &carry);
		sound_byte = 7u;
		*p_sound_data = queue_or_play_sound(sound_byte, *p_sound_data);
		boss_clear_velocities_finish(p_sprite_word, p_direction_flags, p_sprite_index, p_sprite_flags, p_unused_data, p_sprite_attributes, p_sound_number, &boss, p_unused_address, p_unused_pointer, p_sound_data, &carry);
	}
	*p_boss = boss;
	*p_carry = carry;
}

/* Clears the boss's scroll position and velocity fields, then finishes through the common finaliser. */
void boss_clear_velocities_finish(uint32_t *p_sprite_word, uint32_t *p_direction_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_unused_data, uint32_t *p_sprite_attributes, uint32_t *p_sound_number, uint32_t *p_boss, uint32_t *p_unused_address, uint32_t *p_unused_pointer, uint32_t *p_sound_data, uint32_t *p_carry)
{
	uint32_t boss = *p_boss;
	uint32_t carry = *p_carry;

	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x30u);
	io_write16(boss + 0x7Au, 0u);
	io_write16(boss + 0x78u, 0u);
	io_write16(boss + 0x7Eu, 0u);
	io_write16(boss + 0x7Cu, 0u);
	*p_boss = boss;
	update_boss_group_linked_objects(p_sprite_word, p_direction_flags, p_sprite_index, p_sprite_flags, p_unused_data, p_sprite_attributes, p_sound_number, p_boss, p_unused_address, p_unused_pointer, p_sound_data, &carry);
	*p_carry = carry;
}

/* Checks the boss state and sprite flags, and spawns a boss group or triggers the attack transition when
   the conditions are met. */
void boss_check_attack_transition(uint32_t *p_sprite_word, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_boss, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t sprite_word = *p_sprite_word;
	uint32_t boss = *p_boss;
	uint32_t carry = 0;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0, t2 = 0;

	if (unk_104300 == 7u)
	{
		if (io_read8(boss + 0x31u) == 3u && io_read8(boss + 0x24u) == 0u && io_read8(boss + 0x2Cu) != 4u)
		{
			sprite_word = (sprite_word & ~0xFFFFu) | io_read16(boss + 0x22u);
			t1 = sprite_word & 0x8606u;
			sprite_word = (sprite_word & ~0xFFFFu) | t1;
			r65 = sprite_word;
			if (t1 == 0u)
			{
				io_write32(boss + 0xDCu, *p_source_data_2);
				io_write8(*p_source_data_2 + 0x60u, io_read8(*p_source_data_2 + 0x60u) & 0xCFu);
				io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0xA67Au);
				io_write8(boss + 3u, io_read8(boss + 3u) & 0xCFu);
				io_write8(boss + 3u, io_read8(boss + 3u) | 0x10u);
				io_write8(boss + 6u, 0x20u);
				io_write8(*p_source_data_2 + 0x31u, 2u);
				io_write8(boss + 0x35u, 0u);
				carry = advance_sprite_scroll(boss);
				io_write8(boss + 0xE4u, io_read8(boss + 6u));
				carry = apply_scroll_speed_offset(boss);
				spawn_boss_group_with_phase_data(boss, &sprite_word, p_sprite_flags, p_sprite_attributes, p_count_3, &ignored, &ignored_2, p_source_data, p_source_data_2, p_object_slot, &carry);
				io_write8(boss + 0x2Cu, 4u);
				io_write8(boss + 0x75u, 0xCu);
				io_write8(boss + 0xF5u, 0u);
				io_write8(boss + 0xF3u, io_read8(boss + 0xCCu));
				clear_object_velocities(boss);
			}
		}
	}
	else if (unk_104162 == 0u && io_read8(boss + 0x31u) == 3u)
	{
		sprite_word = (sprite_word & ~0xFFFFu) | io_read16(boss + 0x22u);
		t2 = sprite_word & 0x402u;
		sprite_word = (sprite_word & ~0xFFFFu) | t2;
		r65 = sprite_word;
		if (t2 == 0u && (io_read8(boss + 0x60u) & 0x80u) != 0u)
		{
			mem_write16(io_read32(boss + 0xE6u) + 0x12u, io_read16(boss + 0x22u));
			io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x8000u);
			io_write8(boss + 0x60u, 0u);
			io_write8(boss + 0x6Cu, 0u);
			io_write8(boss + 0x31u, io_read8(boss + 0x31u) + 1u);
			io_write8(boss + 0xD4u, 1u);
			*p_sprite_word = d0;
			*p_boss = boss;
			boss_enter_attack_state(p_sprite_word, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, &ignored, &ignored_2, p_boss, p_source_data, p_source_data_2, p_object_slot, &carry);
			return;
		}
	}
	*p_sprite_word = sprite_word;
}

/* Clears the boss explosion, spawns its attack group, copies boss data to a sub-object at offset 0x100,
   spawns that group, plays a sound, and continues the boss sequence. */
void boss_enter_attack_state(uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_sound_number, uint32_t *p_boss, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t boss = *p_boss;
	uint32_t carry = *p_carry;
	uint8_t sound_byte = 0;
	uint32_t a1 = 0, boss_group = 0, count = 0, d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint32_t stack = 0;

	clear_explosion_object(boss);
	io_write8(boss + 2u, io_read8(boss + 2u) | 2u);
	io_write8(boss + 0x3Bu, 1u);
	io_write8(boss + 0x35u, 0xCu);
	io_write16(boss + 0x1ECu, io_read16(boss + 0xECu));
	if ((io_read16(boss + 0x22u) & 0x402u) != 0u)
	{
		io_write16(boss + 0x7Au, 0u);
		io_write16(boss + 0x78u, 0u);
		io_write16(boss + 0x7Cu, 0u);
		io_write16(boss + 0x7Eu, 0xFFC0u);
		count = 0x126u;
		r65 = 0x126u;
		spawn_boss_group_plain(boss, &count, p_animation_link, &ignored, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, p_object_slot);
		boss_group_spawn_facing_right(boss, &d0, &ignored, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, p_object_slot, &carry);
	}
	else
		boss_spawn_group_facing_right(boss, &d0, p_animation_link, &ignored, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
	a1 = boss + 0x100u;
	io_write8(a1 + 0x3Bu, 3u);
	io_write16(a1 + 0x22u, io_read16(boss + 0x22u));
	io_write8(a1 + 0x35u, 0xEu);
	io_write16(a1 + 2u, io_read16(boss + 2u));
	io_write8(a1 + 6u, io_read8(boss + 6u));
	io_write16(a1 + 0x10u, io_read16(boss + 0x10u));
	io_write16(a1 + 0x14u, io_read16(boss + 0x14u));
	io_write8(a1 + 0x38u, io_read8(boss + 0x38u));
	io_write32(a1 + 0x4Cu, io_read32(boss + 0x4Cu));
	io_write32(a1 + 0xA4u, io_read32(boss + 0xA4u));
	io_write32(a1 + 0x1Cu, io_read32(boss + 0x1Cu));
	io_write8(a1 + 0x20u, io_read8(boss + 0x20u));
	apply_position_offset_table(d0, *p_animation_link, boss, a1);
	io_write16(a1 + 0xE0u, io_read16(boss + 0xE0u) - 0x10u);
	io_write16(a1 + 0x78u, 0x180u);
	io_write16(a1 + 0x7Au, 0u);
	io_write16(a1 + 0x7Cu, 0x300u);
	io_write16(a1 + 0x7Eu, 0xFFC0u);
	stack = boss;
	boss = a1;
	*p_sprite_index = 0x3Cu;
	boss_spawn_first_group(boss, p_sprite_index, p_animation_link, &ignored, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, p_object_slot);
	boss_group_spawn_facing_right(boss, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, p_object_slot, &carry);
	boss_group = stack;
	sound_byte = 7u;
	*p_object_slot = queue_or_play_sound(sound_byte, *p_object_slot);
	*p_boss = boss_group;
	update_boss_group_linked_objects(p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_sound_number, p_boss, p_source_data, p_source_data_2, p_object_slot, &carry);
	*p_carry = carry;
}

/* Sets the boss's facing flags, velocity, and timers, then spawns its entry group of sprites with a
   projectile using boss_spawn_group_with_projectile. */
void spawn_boss_entry_group(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_y_position, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_threshold, uint32_t *p_screen_y, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t y_position = *p_y_position;
	uint32_t threshold = *p_threshold;
	uint16_t d0 = 0;
	uint32_t ignored = 0;

	io_write8(boss + 2u, io_read8(boss + 2u) | 0x30u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x8000u);
	io_write8(boss + 0x60u, 0u);
	io_write8(boss + 0x6Cu, 0u);
	io_write8(boss + 3u, io_read8(boss + 3u) | 8u);
	io_write8(boss + 0x83u, io_read8(boss + 0x83u) | 8u);
	io_write8(boss + 0x103u, io_read8(boss + 0x103u) | 8u);
	io_write8(boss + 0x183u, io_read8(boss + 0x183u) | 8u);
	io_write8(boss + 0x203u, io_read8(boss + 0x203u) | 8u);
	io_write8(boss + 0x283u, io_read8(boss + 0x283u) | 8u);
	io_write8(boss + 6u, 0x40u);
	io_write8(boss + 0x86u, 0x40u);
	io_write8(boss + 0x106u, 0x40u);
	io_write8(boss + 0x186u, 0x40u);
	io_write8(boss + 0x206u, 0x40u);
	io_write8(boss + 0x286u, 0x40u);
	d0 = 0x200u;
	y_position = (y_position & ~0xFFFFu) | 0xFFF0u;
	if ((io_read8(boss + 0xBu) & 0x10u) != 0u)
	{
		d0 = (uint16_t)(0u - d0);
		y_position = (y_position & ~0xFFFFu) | (uint16_t)(0u - y_position);
	}
	io_write16(boss + 0x78u, d0);
	io_write16(boss + 0x7Au, y_position);
	io_write8(boss + 0x35u, 0x10u);
	*p_sprite_index = 0x5Fu;
	boss_spawn_group_with_projectile(boss, p_sprite_index, &y_position, p_sprite_flags, p_sprite_attributes, &threshold, p_screen_y, &ignored, p_source_data, p_source_data_2, p_object_slot);
	*p_y_position = y_position;
	*p_threshold = (*p_threshold & 0xFFFF0000u) | (threshold & 0xFFFFu);
}

/* Reads the scale index from the object and looks up the mount scale value, returning the table address. */
uint32_t get_mount_scale_from_object(uint32_t object)
{
	uint16_t scale_index = 0;
	uint32_t a6 = 0, ignored = 0;

	scale_index = io_read16(object + 0x32u);
	init_mount_scale(scale_index, object, &ignored, &a6);
	return a6;
}

/* Sets the object's mount scale to the default value of 64 and computes the corresponding scale factor
   and table address. */
void set_default_mount_scale(uint32_t object, uint32_t *p_scale_factor, uint32_t *p_table_address)
{
	uint16_t scale_index = 0;

	scale_index = 0x40u;
	init_mount_scale(scale_index, object, p_scale_factor, p_table_address);
}

/* Looks up a scale value from the table, stores it on the object, and computes the inverse scale factor
   for rendering. */
void init_mount_scale(uint16_t scale_index, uint32_t object, uint32_t *p_scale_factor, uint32_t *p_table_address)
{
	uint16_t d1 = 0;
	uint32_t scale_factor = 0;

	*p_table_address = scale_table_ADDRESS;
	d1 = TABLE16(scale_table, (uint32_t)(int16_t)((uint32_t)scale_index << 1));
	io_write16(object + 0x94u, d1);
	io_write16(object + 0x90u, d1);
	scale_factor = 0x800u;
	scale_factor = d1 == 0u ? scale_factor : m68k_divs(scale_factor, d1);
	if (d1 == 0u)
		halt_forever();
	io_write16(object + 0xDAu, scale_factor);
	r65 = scale_factor;
	r67 = d1 & 0xFFu;
	*p_scale_factor = scale_factor;
}

/* Sets the boss to state 5, spawns its attack group with flip or offset depending on the sprite flags,
   and continues the boss sequence. */
void boss_spawn_attack_group(uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_sound_number, uint32_t *p_boss, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t boss = *p_boss;
	uint32_t carry = *p_carry;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0;

	io_write8(boss + 0x60u, 0u);
	io_write8(boss + 0x6Cu, 0u);
	io_write8(boss + 0x31u, 5u);
	io_write8(boss + 0x35u, 0xDu);
	if ((io_read16(boss + 0x22u) & 0x402u) != 0u)
	{
		d0 = 0x12D00CBu;
		if (io_read16(boss + 0x7Cu) == 0u)
			d0 += 0x10001u;
		r65 = d0;
		spawn_boss_group_with_flip(boss, &d0, &ignored, p_sprite_attributes, p_object_slot);
		d0 = 0x1120101u;
		r65 = 0x1120101u;
		boss_group_spawn_with_direction(boss, &d0, p_animation_link, p_sprite_flags, p_sprite_attributes, p_active_flag, p_sound_number, &ignored_2, p_source_data_2, p_object_slot, &carry);
	}
	else
		spawn_boss_group_with_offset(boss, &d0, p_animation_link, p_sprite_flags, p_sprite_attributes, p_sound_number, p_source_data_2, p_object_slot);
	*p_sprite_index = d0;
	*p_boss = boss;
	update_boss_group_variant_with_linked(p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_sound_number, p_boss, p_source_data, p_source_data_2, p_object_slot, &carry);
	*p_carry = carry;
}

/* Reads a position from the source object, looks up an offset table chosen by the target's index, and
   adds the offset to the target's position fields. */
void apply_position_offset_table(uint32_t x_position, uint32_t y_position, uint32_t source_object, uint32_t target_object)
{
	uint16_t d2 = 0;
	uint32_t a2 = 0;

	x_position = (x_position & ~0xFFFFu) | io_read16(source_object + 0x50u);
	y_position = (y_position & ~0xFFFFu) | io_read16(source_object + 0x54u);
	a2 = data_050c40_ADDRESS;
	d2 = (uint16_t)(io_read16(target_object + 0xECu) - 0xCAu);
	if (d2 < 0xBu)
	{
		d2 = (uint16_t)((uint32_t)d2 << 2);
		a2 += (int16_t)d2;
		x_position = (x_position & ~0xFFFFu) | (uint16_t)(x_position + DATA16(a2));
		y_position = (y_position & ~0xFFFFu) | (uint16_t)(y_position + DATA16(a2 + 2u));
		io_write16(target_object + 0x50u, x_position);
		io_write16(target_object + 0x54u, y_position);
		io_write32(target_object + 0x5Cu, x_position);
		io_write32(target_object + 0xD0u, y_position);
	}
	else
	{
		a2 = data_050c4c_ADDRESS;
		d2 -= 0x54u;
		if (d2 < 8u)
		{
			d2 = (uint16_t)((uint32_t)d2 << 2);
			a2 += (int16_t)d2;
			x_position = (x_position & ~0xFFFFu) | (uint16_t)(x_position + DATA16(a2));
			y_position = (y_position & ~0xFFFFu) | (uint16_t)(y_position + DATA16(a2 + 2u));
			io_write16(target_object + 0x50u, x_position);
			io_write16(target_object + 0x54u, y_position);
			io_write32(target_object + 0x5Cu, x_position);
			io_write32(target_object + 0xD0u, y_position);
			r70 = d2 & 0xFFu;
			return;
		}
		a2 = data_050c40_ADDRESS;
		d2 -= 0xEu;
		if (d2 < 0xBu)
		{
			d2 = (uint16_t)((uint32_t)d2 << 2);
			a2 += (int16_t)d2;
			x_position = (x_position & ~0xFFFFu) | (uint16_t)(x_position + DATA16(a2));
			y_position = (y_position & ~0xFFFFu) | (uint16_t)(y_position + DATA16(a2 + 2u));
			io_write16(target_object + 0x50u, x_position);
			io_write16(target_object + 0x54u, y_position);
			io_write32(target_object + 0x5Cu, x_position);
			io_write32(target_object + 0xD0u, y_position);
			r70 = d2 & 0xFFu;
			return;
		}
		d2 -= 0x32u;
		if (d2 < 2u)
		{
			d2 = 0u;
			d2 = (uint16_t)((uint32_t)d2 << 2);
			a2 += (int16_t)d2;
			x_position = (x_position & ~0xFFFFu) | (uint16_t)(x_position + DATA16(a2));
			y_position = (y_position & ~0xFFFFu) | (uint16_t)(y_position + DATA16(a2 + 2u));
			io_write16(target_object + 0x50u, x_position);
			io_write16(target_object + 0x54u, y_position);
			io_write32(target_object + 0x5Cu, x_position);
			io_write32(target_object + 0xD0u, y_position);
			r70 = d2 & 0xFFu;
			return;
		}
	}
	r70 = d2 & 0xFFu;
}

/* Updates the horse rider's mount when it is facing forward, dispatching its substate, refreshing the
   mounted sprite batch, and applying speed offsets with direction flags. */
void update_horse_rider_mount(uint32_t *p_sprite_flags, uint32_t *p_mount_y_position, uint32_t *p_sprite_priority, uint32_t *p_sprite_colour, uint32_t *p_base_x, uint32_t *p_base_y, uint32_t *p_final_y, uint32_t *p_horse_rider, uint32_t *p_source_data, uint32_t *p_linked_object, uint32_t *p_table_address, uint32_t *p_carry)
{
	uint32_t mount_y_position = *p_mount_y_position;
	uint32_t horse_rider = *p_horse_rider;
	uint32_t carry = *p_carry;
	uint32_t current_position = 0, d0 = 0, ignored = 0, ignored_2 = 0;
	uint32_t t1 = 0;

	carry = 0u;
	if ((int8_t)io_read8(horse_rider + 0xCDu) >= 0)
	{
		update_boss_scroll_layer(p_sprite_flags, &mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, p_final_y, &horse_rider, &ignored, p_linked_object, p_table_address, &carry);
		io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) | 0x8000u);
		dispatch_horse_rider_substate(*p_sprite_flags, horse_rider, &mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_final_y, p_linked_object, p_table_address);
		boss_dispatch_state_handler(horse_rider, &d0, &mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_final_y, p_linked_object, p_table_address);
		dispatch_rider_state_from_script((uint16_t)*p_final_y, *p_linked_object, &d0, &mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, &horse_rider, p_table_address);
		boss_spawn_wave_group(d0, mount_y_position, horse_rider, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, p_source_data, p_linked_object, p_table_address);
		io_write8(horse_rider + 0x36u, io_read8(horse_rider + 0x36u) & 0x3Fu);
		io_write32(horse_rider + 0x5Cu, io_read32(horse_rider + 0x50u));
		io_write32(horse_rider + 0xD0u, io_read32(horse_rider + 0x54u));
		add_linked_object_offset(horse_rider, &ignored_2, p_linked_object);
		get_object_speed_offset(horse_rider, &ignored_2, &mount_y_position, &current_position);
		if ((int32_t)mount_y_position <= 0x1700000)
		{
			if ((int32_t)mount_y_position < 0x900000)
			{
				if ((int16_t)io_read16(horse_rider + 0x78u) < 0)
					mount_y_position = current_position;
				io_write8(horse_rider + 0x36u, io_read8(horse_rider + 0x36u) | 0x80u);
			}
		}
		else
		{
			if ((int16_t)io_read16(horse_rider + 0x78u) >= 0)
				mount_y_position = current_position;
			io_write8(horse_rider + 0x36u, io_read8(horse_rider + 0x36u) | 0x40u);
		}
		io_write32(horse_rider + 0x50u, mount_y_position);
		t1 = io_read32(horse_rider + 0x54u) + ((uint32_t)(int16_t)io_read16(horse_rider + 0x7Cu) << 8);
		io_write16(horse_rider + 0x56u, t1);
		io_write16(horse_rider + 0x54u, t1 >> 16);
		io_write32(horse_rider + 0xB8u, io_read32(horse_rider + 0x50u));
		io_write32(horse_rider + 0xBCu, io_read32(horse_rider + 0x54u));
		update_mounted_sprite_batch(horse_rider, p_sprite_flags, &mount_y_position, p_sprite_priority, p_base_x, p_base_y, p_final_y, &carry);
	}
	*p_mount_y_position = mount_y_position;
	*p_horse_rider = horse_rider;
	*p_carry = carry;
}

/* Checks the boss entry screen trigger during the boss phase and spawns the entry group when the
   threshold is met, then processes the boss group's action and any active linked objects. */
void update_boss_group_with_screen_trigger(uint32_t *p_sprite_index, uint32_t *p_mount_y_position, uint32_t *p_sprite_priority, uint32_t *p_sprite_colour, uint32_t *p_base_x, uint32_t *p_base_y, uint32_t *p_final_y, uint32_t *p_boss_group, uint32_t *p_source_data, uint32_t *p_linked_object, uint32_t *p_table_address, uint32_t *p_carry)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t final_y = *p_final_y;
	uint32_t boss_group = *p_boss_group;
	uint32_t carry = *p_carry;

	if (unk_104300 == 4u && io_read8(boss_group + 0x35u) != 1u)
	{
		final_y = (final_y & ~0xFFFFu) | io_read16(boss_group + 0x54u);
		final_y = (final_y & ~0xFFFFu) | (uint16_t)(final_y - 0x21u);
		if ((int16_t)final_y <= 8 && io_read8(boss_group + 0x35u) != 0x10u)
		{
			sprite_index = (sprite_index & ~0xFFFFu) | io_read16(boss_group + 0xECu);
			sprite_index = (sprite_index & ~0xFFFFu) | (uint16_t)(sprite_index - 0x2Bu);
			r65 = sprite_index;
			if ((uint16_t)sprite_index >= 3u)
				spawn_boss_entry_group(boss_group, &sprite_index, p_mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, p_source_data, p_linked_object, p_table_address);
		}
	}
	process_boss_group_linked_objects(&sprite_index, p_mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, &final_y, &boss_group, p_source_data, p_linked_object, p_table_address, &carry);
	sprite_index = (sprite_index & ~0xFFu) | io_read8(boss_group + 0x3Bu);
	carry = (uint8_t)sprite_index < 5u;
	if ((uint8_t)sprite_index < 5u)
	{
		sprite_index = (uint8_t)(sprite_index + 1u) * 0x80u;
		r65 = sprite_index;
		boss_group += (int16_t)sprite_index;
		carry = 0u;
		if (io_read8(boss_group + 2u) != 0u)
			process_boss_group_linked_objects(&sprite_index, p_mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, &final_y, &boss_group, p_source_data, p_linked_object, p_table_address, &carry);
	}
	*p_sprite_index = sprite_index;
	*p_final_y = final_y;
	*p_boss_group = boss_group;
	*p_carry = carry;
}

/* Processes the boss group's action and then iterates through up to five linked objects, running each
   one's update when it is active. */
void update_boss_group_linked_objects(uint32_t *p_sprite_index, uint32_t *p_mount_y_position, uint32_t *p_sprite_priority, uint32_t *p_sprite_colour, uint32_t *p_base_x, uint32_t *p_base_y, uint32_t *p_final_y, uint32_t *p_boss_group, uint32_t *p_source_data, uint32_t *p_linked_object, uint32_t *p_table_address, uint32_t *p_carry)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t boss_group = *p_boss_group;
	uint32_t carry = *p_carry;

	update_boss_group_mount_and_render(boss_group, &sprite_index, p_mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, p_final_y, p_source_data, p_linked_object, p_table_address, &carry);
	sprite_index = (sprite_index & ~0xFFu) | io_read8(boss_group + 0x3Bu);
	carry = (uint8_t)sprite_index < 5u;
	if ((uint8_t)sprite_index < 5u)
	{
		sprite_index = (uint8_t)(sprite_index + 1u) * 0x80u;
		r65 = sprite_index;
		boss_group += (int16_t)sprite_index;
		carry = 0u;
		if (io_read8(boss_group + 2u) != 0u)
			update_boss_group_mount_and_render(boss_group, &sprite_index, p_mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, p_final_y, p_source_data, p_linked_object, p_table_address, &carry);
	}
	*p_sprite_index = sprite_index;
	*p_boss_group = boss_group;
	*p_carry = carry;
}

/* Runs the boss group's state handler and dispatches its current action, then processes the linked
   object if it is active. */
void process_boss_group_linked_objects(uint32_t *p_sprite_index, uint32_t *p_mount_y_position, uint32_t *p_sprite_priority, uint32_t *p_sprite_colour, uint32_t *p_base_x, uint32_t *p_base_y, uint32_t *p_final_y, uint32_t *p_boss_group, uint32_t *p_source_data, uint32_t *p_linked_object, uint32_t *p_table_address, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	update_boss_scroll_layer(p_sprite_index, p_mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, p_final_y, p_boss_group, p_source_data, p_linked_object, p_table_address, &carry);
	dispatch_boss_group_action(p_sprite_index, p_mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, p_final_y, p_boss_group, p_source_data, p_linked_object, p_table_address);
	carry = 0u;
	if (io_read8(*p_boss_group + 2u) != 0u)
		update_boss_group_mount_and_render(*p_boss_group, p_sprite_index, p_mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, p_final_y, p_source_data, p_linked_object, p_table_address, &carry);
	*p_carry = carry;
}

/* Updates the boss group's mount scale, position, and rendering, spawning or clearing the boss group
   when the position exceeds the threshold or refreshing the mounted sprites otherwise. */
void update_boss_group_mount_and_render(uint32_t boss_group, uint32_t *p_sprite_index, uint32_t *p_mount_y_position, uint32_t *p_sprite_priority, uint32_t *p_sprite_colour, uint32_t *p_base_x, uint32_t *p_base_y, uint32_t *p_final_y, uint32_t *p_source_data, uint32_t *p_linked_object, uint32_t *p_table_address, uint32_t *p_carry)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t carry = *p_carry;
	uint32_t d0 = 0, ignored = 0;

	boss_spawn_wave_group(sprite_index, *p_mount_y_position, boss_group, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, p_source_data, p_linked_object, p_table_address);
	if (io_read8(boss_group + 0x35u) == 9u)
		set_default_mount_scale(boss_group, &ignored, p_table_address);
	else if (io_read8(boss_group + 0x35u) == 0xAu)
		*p_table_address = get_mount_scale_from_object(boss_group);
	update_mount_position(boss_group, &d0, p_mount_y_position, p_final_y);
	add_linked_object_offset(boss_group, &d0, p_linked_object);
	d0 = (d0 & ~0xFFFFu) | io_read16(boss_group + 0x54u);
	if ((uint16_t)d0 >= 0x120u)
	{
		r65 = d0;
		spawn_or_clear_boss_group(boss_group, &d0, p_mount_y_position, p_sprite_priority, p_sprite_colour, p_base_y, p_final_y, p_source_data, p_linked_object, p_table_address, &carry);
	}
	else
		refresh_mounted_sprite_render(boss_group, &d0, p_mount_y_position, p_sprite_priority, p_base_x, p_base_y, p_final_y, &carry);
	*p_sprite_index = d0;
	*p_carry = carry;
}

/* Processes the boss group's state and then iterates through up to five linked objects, running each
   one's variant update when it is active. */
void update_boss_group_variant_with_linked(uint32_t *p_sprite_index, uint32_t *p_mount_y_position, uint32_t *p_sprite_priority, uint32_t *p_sprite_colour, uint32_t *p_base_x, uint32_t *p_base_y, uint32_t *p_final_y, uint32_t *p_boss_group, uint32_t *p_source_data, uint32_t *p_linked_object, uint32_t *p_table_address, uint32_t *p_carry)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t boss_group = *p_boss_group;
	uint32_t carry = *p_carry;

	tick_mounted_boss_render(&sprite_index, p_mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, p_final_y, &boss_group, p_source_data, p_linked_object, p_table_address, &carry);
	sprite_index = (sprite_index & ~0xFFu) | io_read8(boss_group + 0x3Bu);
	carry = (uint8_t)sprite_index < 5u;
	if ((uint8_t)sprite_index < 5u)
	{
		sprite_index = (uint8_t)(sprite_index + 1u) * 0x80u;
		r65 = sprite_index;
		boss_group += (int16_t)sprite_index;
		carry = 0u;
		if (io_read8(boss_group + 2u) != 0u)
			tick_mounted_boss_render(&sprite_index, p_mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, p_final_y, &boss_group, p_source_data, p_linked_object, p_table_address, &carry);
	}
	*p_sprite_index = sprite_index;
	*p_boss_group = boss_group;
	*p_carry = carry;
}

/* Ticks the mounted boss's render each frame, updating its mount position and refreshing its sprite, or
   decrementing its timer and ticking its action when the frame flag is set. */
void tick_mounted_boss_render(uint32_t *p_sprite_flags, uint32_t *p_y_position, uint32_t *p_sprite_word, uint32_t *p_unused_data, uint32_t *p_unused_data_2, uint32_t *p_source_data, uint32_t *p_y_offset, uint32_t *p_boss, uint32_t *p_unused_data_3, uint32_t *p_unused_data_4, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint16_t y_offset = (uint16_t)*p_y_offset;
	uint32_t boss = *p_boss;
	uint32_t carry = *p_carry;
	uint32_t d0 = 0, d7 = 0;
	uint8_t t1 = 0;

	dispatch_boss_rider_state(y_offset, *p_unused_data_4, p_sprite_flags, p_y_position, p_sprite_word, p_unused_data, p_unused_data_2, &boss, p_source_data_2);
	boss_spawn_wave_group(*p_sprite_flags, *p_y_position, boss, p_sprite_word, p_unused_data, p_unused_data_2, p_source_data, p_unused_data_3, p_unused_data_4, p_source_data_2);
	update_mount_position(boss, &d0, p_y_position, &d7);
	if ((io_read8(boss + 0x60u) & 1u) == 0u)
		refresh_mounted_sprite_render(boss, p_sprite_flags, p_y_position, p_sprite_word, p_unused_data_2, p_source_data, &d7, &carry);
	else
	{
		io_write8(boss + 0x60u, io_read8(boss + 0x60u) & ~1u);
		d0 |= io_read8(boss + 0x6Fu);
		d0 = d0 & ~0xF0u;
		t1 = d0;
		d0 = (d0 & ~0xFFu) | (uint8_t)(t1 - 0xBu);
		if (t1 < 0xBu)
			refresh_mounted_sprite_render(boss, p_sprite_flags, p_y_position, p_sprite_word, p_unused_data_2, p_source_data, &d7, &carry);
		else
		{
			decrement_boss_timer_and_tick(boss, &d0, p_y_position, p_sprite_word, p_unused_data, p_unused_data_2, p_unused_data_3, p_unused_data_4, p_source_data_2);
			refresh_mounted_sprite_render(boss, p_sprite_flags, p_y_position, p_sprite_word, p_unused_data_2, p_source_data, &d7, &carry);
		}
	}
	*p_y_offset = d7;
	*p_boss = boss;
	*p_carry = carry;
}

/* Copies the object's render position fields and updates a batch of mounted sprites, writing back the
   low bytes of colour and the low words of position. */
void refresh_mounted_sprite_render(uint32_t object, uint32_t *p_sprite_flags, uint32_t *p_sprite_priority, uint32_t *p_sprite_colour, uint32_t *p_base_x, uint32_t *p_base_y, uint32_t *p_final_y, uint32_t *p_carry)
{
	uint32_t sprite_colour = *p_sprite_colour;
	uint32_t carry = *p_carry;
	uint32_t d5 = 0, d6 = 0, d7 = 0;

	io_write32(object + 0xB8u, io_read32(object + 0x50u));
	io_write32(object + 0xBCu, io_read32(object + 0x54u));
	update_mounted_sprite_batch(object, p_sprite_flags, p_sprite_priority, &sprite_colour, &d5, &d6, &d7, &carry);
	*p_sprite_colour = (*p_sprite_colour & 0xFFFFFF00u) | (sprite_colour & 0xFFu);
	*p_base_x = (*p_base_x & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_base_y = (*p_base_y & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_final_y = (*p_final_y & 0xFFFF0000u) | (d7 & 0xFFFFu);
	*p_carry = carry;
}

/* Updates a batch of mounted sprites by applying sprite offsets, setting priority and colour bits, and
   adjusting position fields for the mount's rendering. */
void update_mounted_sprite_batch(uint32_t object, uint32_t *p_sprite_flags, uint32_t *p_sprite_priority, uint32_t *p_sprite_colour, uint32_t *p_base_x, uint32_t *p_base_y, uint32_t *p_final_y, uint32_t *p_carry)
{
	uint32_t sprite_priority = *p_sprite_priority;
	uint8_t sprite_colour = (uint8_t)*p_sprite_colour;
	uint32_t carry = *p_carry;
	uint16_t count = 0;
	uint32_t a1 = 0, d0 = 0, d5 = 0, d6 = 0, final_y = 0, ignored = 0, sprite_flags = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	update_projectile_batch_from_object(object, &ignored, &d5, &d6, &final_y);
	a1 = object;
	count = io_read8(object + 0x3Bu);
	do
	{
		if (io_read8(a1 + 0x1Au) == 0u && io_read8(a1 + 2u) != 0u)
		{
			if ((io_read8(a1 + 3u) & 8u) == 0u)
				io_write8(a1 + 6u, io_read8(object + 6u));
			io_write8(a1, io_read8(a1) & 0xCFu);
			sprite_priority = (sprite_priority & ~0xFFu) | io_read8(a1 + 0xEu);
			sprite_colour = (uint8_t)(io_read8(object + 0xBu) ^ sprite_priority);
			io_write8(a1, io_read8(a1) | sprite_colour);
			sprite_priority = apply_mounted_sprite_offset(sprite_priority, object, a1);
		}
		t1 = io_read8(a1 + 0x72u);
		sprite_priority = (sprite_priority & ~0xFFu) | t1;
		if (t1 == 0u)
			sprite_priority = (sprite_priority & ~0xFFu) | io_read8(object + 0x38u);
		sprite_priority = (sprite_priority & ~0xFFu) | (uint8_t)(sprite_priority << 5);
		sprite_flags = io_read8(a1 + 0x19u);
		sprite_flags = sprite_flags & 0x1Fu;
		sprite_flags = (uint8_t)(sprite_flags | sprite_priority);
		io_write8(a1 + 0x19u, sprite_flags);
		t2 = count - 1u;
		count = t2;
		a1 += 0x80u;
	} while (t2 != 0xFFFFu);
	carry = 0u;
	if (io_read8(object + 0x2Eu) != 0u && (int8_t)io_read8(object + 0x2Eu) >= 0)
	{
		a1 = io_read32(object + 0xC4u);
		d0 = io_read16(object + 0x50u);
		mem_write16(a1 + 0x50u, d0);
		sprite_flags = io_read16(object + 0x54u);
		sprite_flags = (uint16_t)(sprite_flags - 0x20u);
		r65 = sprite_flags;
		carry = 0u;
		mem_write16(a1 + 0x54u, sprite_flags);
	}
	r67 = sprite_priority & 0xFFu;
	r70 = count & 0xFFu;
	*p_sprite_flags = sprite_flags;
	*p_sprite_priority = sprite_priority;
	*p_sprite_colour = (*p_sprite_colour & 0xFFFFFF00u) | sprite_colour;
	*p_base_x = (*p_base_x & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_base_y = (*p_base_y & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_final_y = (*p_final_y & 0xFFFF0000u) | (final_y & 0xFFFFu);
	*p_carry = carry;
}

/* Adds the mount's speed offsets to the object's position and updates the vertical speed. */
void update_mount_position(uint32_t object, uint32_t *p_new_x, uint32_t *p_new_y, uint32_t *p_vertical_speed)
{
	uint32_t current_position = 0;
	uint32_t t1 = 0;

	io_write16(object + 0x78u, io_read16(object + 0x78u) + io_read16(object + 0x7Au));
	get_object_speed_offset(object, p_new_x, p_new_y, &current_position);
	r67 = *p_new_y & 0xFFu;
	r70 = current_position & 0xFFu;
	io_write32(object + 0x50u, (*p_new_y & ~0xFFu) | r67);
	io_write16(object + 0x7Cu, io_read16(object + 0x7Cu) + io_read16(object + 0x7Eu));
	*p_vertical_speed = (uint32_t)(int16_t)io_read16(object + 0x7Cu) << 8;
	t1 = io_read32(object + 0x54u) + *p_vertical_speed;
	io_write16(object + 0x56u, t1);
	io_write16(object + 0x54u, t1 >> 16);
}

/* Scans the active sprites to compute the bounding box for the camera scroll position and clamps it to
   the screen boundaries. */
void calculate_camera_scroll_bounds(uint32_t *p_min_x, uint32_t *p_max_x, uint32_t *p_min_y, uint32_t *p_max_y, uint32_t *p_scroll_limit, uint32_t *p_count)
{
	uint32_t min_x = *p_min_x;
	uint32_t max_x = *p_max_x;
	uint32_t min_y = *p_min_y;
	uint32_t max_y = *p_max_y;
	uint32_t scroll_limit = *p_scroll_limit;
	uint32_t count = *p_count;
	bool L_051006 = false;
	uint32_t negative = 0;
	uint32_t a0 = 0, boundary = 0, d2 = 0, d5 = 0, d6 = 0;
	uint16_t t1 = 0, t2 = 0;

	unk_106000 = 0u;
	unk_106002 = 0u;
	d6 = 0u;
	if (unk_1060AD != 0u)
		L_051006 = true;
	else
	{
		count = 3u;
		a0 = SPRITE_RAM + 0x1C80u;
		for (;;)
		{
			if (io_read8(a0 + 2u) == 0u || io_read8(a0 + 0x31u) == 4u)
			{
				t1 = count - 1u;
				count = t1;
				a0 += 0x300u;
				if (t1 == 0xFFFFu)
					break;
				continue;
			}
			min_x = io_read32(a0 + 0x50u);
			max_x = min_x;
			min_y = io_read32(a0 + 0x54u);
			r74 = min_y;
			max_y = min_y;
			d6 = clamp_speed_to_one(d6, a0);
			if (count != 0u)
			{
				count = (uint16_t)(count - 1u);
				a0 += 0x300u;
				do
				{
					if (io_read8(a0 + 2u) != 0u && io_read8(a0 + 0x31u) != 4u)
					{
						d2 = io_read32(a0 + 0x50u);
						if (min_x < d2)
							min_x = d2;
						if (d2 < max_x)
							max_x = d2;
						d6 = clamp_speed_to_one(d6, a0);
						d5 = io_read32(a0 + 0x54u);
						if (min_y < d5)
						{
							min_y = d5;
							r74 = min_y;
						}
						if (d5 < max_y)
							max_y = d5;
					}
					t2 = count - 1u;
					count = t2;
					a0 += 0x300u;
				} while (t2 != 0xFFFFu);
			}
			if ((int32_t)unk_1040F8 < 0)
			{
				d2 = 0u - (min_x - 0x1700000u);
				min_x = 0u - (max_x - 0xFC0000u);
				max_x = d2;
				r67 = max_x;
			}
			else
			{
				max_x -= 0x900000u;
				r67 = max_x;
				min_x -= 0x1040000u;
			}
			scroll_limit = max_x;
			r79 = scroll_limit;
			boundary = 0x18000u;
			r70 = 0x18000u;
			clamp_mount_position(boundary, &min_x, &max_x, &negative);
			if (negative == 0u)
				unk_106000 = (max_x & ~0xFFu) | (r67 & 0xFFu);
			L_051006 = (uint8_t)d6 != 0u;
			if (L_051006)
				break;
			min_x = min_y;
			max_x = max_y;
			if ((int32_t)unk_1040FC < 0)
			{
				min_x = 0u - (min_x - 0x980000u);
				max_x = 0u - (max_x - 0x580000u);
				r67 = max_x;
			}
			else if (unk_1040F8 != 0u)
			{
				max_x -= 0x980000u;
				r67 = max_x;
				min_x = max_x;
			}
			else if (unk_104300 == 5u)
			{
				max_x -= 0x580000u;
				r67 = max_x;
				min_x = max_x;
			}
			else
			{
				max_x -= 0x380000u;
				r67 = max_x;
				min_x = max_x;
			}
			boundary = 0x20000u;
			r70 = 0x20000u;
			clamp_mount_position(boundary, &min_x, &max_x, &negative);
			L_051006 = negative;
			if (L_051006)
				break;
			unk_106002 = (max_x & ~0xFFu) | (r67 & 0xFFu);
			L_051006 = true;
			break;
		}
	}
	if (L_051006)
	{
		if ((unk_106118 & 8u) != 0u)
		{
			scroll_limit = scroll_limit >> 8;
			r79 = scroll_limit;
			min_x = (min_x & ~0xFFFFu) | unk_106000;
			max_x = (max_x & ~0xFFFFu) | unk_106002;
			r67 = max_x;
			if ((uint16_t)max_x < (uint16_t)min_x)
			{
				max_x = (max_x & ~0xFFFFu) | (uint16_t)min_x;
				r67 = max_x;
			}
			if ((uint16_t)scroll_limit <= (uint16_t)max_x)
			{
				max_x = (max_x & ~0xFFFFu) | (uint16_t)scroll_limit;
				r67 = max_x;
			}
			unk_106000 = max_x;
			if (unk_1040FC != 0u && (unk_106118 & 0x80u) == 0u)
			{
				if (unk_104300 == 5u)
				{
					if ((int32_t)max_y > 0x580000)
						unk_106002 = max_x;
				}
				else if ((int32_t)max_y > 0x380000)
					unk_106002 = max_x;
			}
		}
	}
	*p_min_x = min_x;
	*p_max_x = max_x;
	*p_min_y = min_y;
	*p_max_y = max_y;
	*p_scroll_limit = scroll_limit;
	*p_count = count;
}

/* Unused: Sets a global variable to the value when the value exceeds the threshold. */
void unreached_05106c(uint16_t threshold, uint16_t value)
{
	if ((uint16_t)value <= (uint16_t)threshold)
		return;
	unk_106000 = value;
}

/* Clamps the speed byte to one when the object's flags indicate it is in a state that limits speed, such
   as being hit or climbing. */
uint32_t clamp_speed_to_one(uint32_t speed, uint32_t object)
{
	uint16_t d5 = 0;

	d5 = io_read16(object + 0x22u);
	if ((d5 & 0x400u) != 0u)
		speed = (speed & ~0xFFu) | 1u;
	else if ((unk_106118 & 0x80u) != 0u && (io_read8(object + 3u) & 0x20u) == 0u)
	{
		d5 &= 0x802u;
		if (d5 == 2u || (io_read8(object + 0x22u) & 0x40u) != 0u || (d5 & 0x800u) == 0u)
		{
			speed = (speed & ~0xFFu) | 1u;
			return speed;
		}
	}
	return speed;
}

/* Clamps the object's position to the boundary and resets the fractional speed remainders. */
void clamp_mount_position(uint32_t boundary, uint32_t *p_new_x, uint32_t *p_new_y, uint32_t *p_negative)
{
	uint32_t new_x = *p_new_x;
	uint32_t new_y = *p_new_y;
	uint32_t negative = *p_negative;
	uint32_t t1 = 0;

	negative = new_x >> 31;
	if ((int32_t)new_x >= 0)
	{
		t1 = (new_y & ~0xFFu) | (r67 & 0xFFu);
		negative = t1 >> 31;
		if ((int32_t)t1 >= 0)
		{
			boundary |= r70 & 0xFFu;
			new_x = clamp_signed_minimum(new_x, boundary);
			boundary = (boundary & ~0xFFu) | (r70 & 0xFFu);
			new_y = clamp_position_byte(new_y, boundary);
			if (new_x < ((new_y & ~0xFFu) | (r67 & 0xFFu)))
				new_y = new_x;
			new_y = new_y >> 8;
			r67 = new_y;
			negative = 0u;
			r70 = 0u;
		}
	}
	*p_new_x = new_x;
	*p_new_y = new_y;
	*p_negative = negative;
}

/* Returns the value if it is greater than or equal to the minimum, otherwise returns the minimum. */
uint32_t clamp_signed_minimum(uint32_t value, uint32_t minimum)
{
	if ((int32_t)value <= (int32_t)minimum)
		return value;
	value = minimum;
	return value;
}

/* Clamps the low byte of the coordinate to the minimum, updating the global byte when clamped. */
uint32_t clamp_position_byte(uint32_t coordinate, uint32_t minimum)
{
	if ((int32_t)((coordinate & ~0xFFu) | (r67 & 0xFFu)) <= (int32_t)minimum)
		return coordinate;
	coordinate = minimum;
	r67 = coordinate;
	return coordinate;
}
