/**
 *    Name:        game_05.c
 *    Description: the game's functions, part 05 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Clears the interrupt flag when the coin input has been acknowledged but was not yet requested. */
void check_coin_interrupt(void)
{
	if ((unk_10405C & 0x10u) == 0u && (unk_104058 & 0x10u) != 0u)
		unk_105E09 = 0xFFu;
}

/* Decrements a credit countdown timer and draws the current credit count as a single digit with priority
   to the score VRAM area. */
void draw_credit_display(void)
{
	uint8_t bcd_count = 0, digit_value = 0;
	uint32_t vram_base = 0;
	uint8_t t1 = 0;

	t1 = unk_104008;
	unk_104008 = t1 - 1u;
	if (t1 == 1u && unk_104006 != 0u)
	{
		unk_104006--;
		unk_104008 = 0x3Bu;
	}
	vram_base = data_00ca54;
	bcd_count = unk_104006;
	digit_value = 0u;
	write_single_digit_with_priority(digit_value, bcd_count, vram_base);
}

/* Decrements the coin-clear countdown each frame and zeroes the input history bytes when the timer
   expires or the coin interrupt is pending. */
void tick_coin_clear_timer(void)
{
	uint8_t t1 = 0;

	check_coin_interrupt();
	if (unk_105E09 != 0u)
	{
		unk_104005 = 0u;
		unk_104006 = 0u;
		unk_104007 = 0u;
		unk_104008 = 0u;
		unk_104009 = 0u;
	}
	else if (unk_104006 != 0u)
	{
		t1 = unk_104006;
		unk_104006 = t1 - 1u;
		if (t1 == 1u)
		{
			unk_104005 = 0u;
			unk_104006 = 0u;
			unk_104007 = 0u;
			unk_104008 = 0u;
			unk_104009 = 0u;
			return;
		}
	}
}

/* Accumulates sprite and tile-layer scroll offsets over sub-frames, writing tile data to the K053245
   tile RAM and storing the final accumulated scroll position. */
void accumulate_scroll_offsets(uint32_t *p_scroll_x_result, uint32_t *p_tile_write_low, uint32_t *p_tile_write_high)
{
	uint8_t scroll_y = 0;
	uint32_t a0 = 0, d0 = 0, d1 = 0, d2 = 0, d3 = 0;

	d0 = 0u;
	d2 = 0u;
	scroll_y = 0u;
	r67 = 0u;
	r74 = 0u;
	accumulate_sprite_offsets(scroll_y, &d0, &d2, p_tile_write_low, p_tile_write_high);
	r64 = d0;
	r65 = d0;
	r70 = (r70 & ~0xFF00u) | (d2 & 0xFF00u);
	unk_105E00 = (r64 & 0xFFu) | (r65 & 0xFF00u);
	unk_105E02 = (d2 & ~0xFF00u) | (r70 & 0xFF00u);
	a0 = unk_105E04_ADDRESS;
	set_interrupt_mask_six();
	unk_1040A1 &= ~4u;
	io_write8(TILES_603A00, unk_1040A1);
	d0 = 0u;
	d2 = 0u;
	r67 = 0u;
	d3 = 0u;
	r74 = 0u;
	if (unk_105E09 == 0u)
	{
		unk_1040A4 = 0x3210u;
		io_write8(TILES_603E00, 0x10u);
		io_write8(TILES_603B00, 0x32u);
		d1 = 0u;
		d3 = 0u;
		accumulate_tile_layer_sums(&d0, &d1, &d2, &d3);
		r67 = d1;
		r74 = d3;
		if (unk_105E09 == 0u)
		{
			unk_1040A4 = 0x7654u;
			io_write8(TILES_603E00, 0x54u);
			io_write8(TILES_603B00, 0x76u);
			d1 = r67 & 0xFFFFu;
			d3 = (d3 & ~0xFF00u) | (r74 & 0xFF00u);
			accumulate_tile_layer_sums(&d0, &d1, &d2, &d3);
			r67 = d1;
			r74 = d3;
			if (unk_105E09 == 0u)
			{
				unk_1040A4 = 0xBA98u;
				io_write8(TILES_603E00, 0x98u);
				io_write8(TILES_603B00, 0xBAu);
				d1 = r67 & 0xFFFFu;
				d3 = (d3 & ~0xFF00u) | (r74 & 0xFF00u);
				accumulate_tile_layer_sums(&d0, &d1, &d2, &d3);
				r67 = d1;
				r74 = d3;
				if (unk_105E09 == 0u)
				{
					unk_1040A4 = 0xFEDCu;
					io_write8(TILES_603E00, 0xDCu);
					io_write8(TILES_603B00, 0xFEu);
					d1 = r67 & 0xFFFFu;
					d3 = (d3 & ~0xFF00u) | (r74 & 0xFF00u);
					accumulate_tile_layer_sums(&d0, &d1, &d2, &d3);
					r67 = d1;
					r74 = d3;
				}
			}
		}
	}
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 + r67);
	d2 = (uint16_t)(d2 + ((d3 & ~0xFF00u) | (r74 & 0xFF00u)));
	unk_105E04 = d0;
	unk_105E06 = d2;
	unk_1040A4 = 0u;
	io_write8(TILES_603E00, 0u);
	io_write8(TILES_603B00, 0u);
	unk_105E08 = 0u;
	r64 = d0;
	r65 = d0;
	r70 = (r70 & ~0xFF00u) | (d2 & 0xFF00u);
	set_interrupt_mask_zero();
	unk_1040A1 |= 4u;
	io_write8(TILES_603A00, unk_1040A1);
	r64 = d0;
	r65 = d0;
	r70 = d2;
	*p_scroll_x_result = d0;
}

/* Reads sprite offset registers to accumulate the scrolling position, writing tile data to the K053245
   tile RAM until the count expires or an interrupt fires. */
void accumulate_sprite_offsets(uint16_t scroll_y, uint32_t *p_scroll_x, uint32_t *p_scroll_y_accum, uint32_t *p_tile_write_low, uint32_t *p_tile_write_high)
{
	uint16_t scroll_x = (uint16_t)*p_scroll_x;
	uint16_t scroll_y_accum = (uint16_t)*p_scroll_y_accum;
	uint16_t d1 = 0, d7 = 0;
	uint32_t a1 = 0, a2 = 0, a3 = 0, a4 = 0, d4 = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;
	uint32_t t5 = 0;

	d4 = 0x7FFFFu;
	*p_tile_write_low = 0x5A0010u;
	*p_tile_write_high = 0x5A0014u;
	a1 = 0x5A001Cu;
	a2 = 0x5A001Du;
	a3 = 0x5A0018u;
	a4 = 0x5A0019u;
	d7 = 0u;
	unk_1040AC |= 0x10u;
	io_write8(SPRITE_CONTROL_5A0009, unk_1040AC);
	do
	{
		io_write16(*p_tile_write_low, d4);
		d4 = (d4 << 16) | (d4 >> 16);
		io_write16(*p_tile_write_high, d4);
		d4 = (d4 << 16) | (d4 >> 16);
		t1 = io_read8(a1);
		d7 = t1;
		(void)t1;
		scroll_x += d7;
		t2 = io_read8(a2);
		d7 = t2;
		(void)t2;
		d1 = (uint16_t)(r67 + d7);
		r67 = d1;
		t3 = io_read8(a3);
		d7 = t3;
		(void)t3;
		scroll_y_accum += d7;
		t4 = io_read8(a4);
		d7 = t4;
		(void)t4;
		scroll_y = (uint16_t)(((scroll_y & ~0xFF00u) | (r74 & 0xFF00u)) + d7);
		r74 = scroll_y;
		if (unk_105E09 != 0u)
			break;
		t5 = d4;
		d4 = t5 - 1u;
	} while (t5 != 0u);
	unk_1040AC &= 0xEFu;
	io_write8(SPRITE_CONTROL_5A0009, unk_1040AC);
	scroll_x += d1;
	scroll_y_accum += scroll_y;
	r49 = a1;
	r50 = a2;
	r51 = a3;
	r52 = a4;
	r76 = d4;
	*p_scroll_x = (*p_scroll_x & 0xFFFF0000u) | scroll_x;
	*p_scroll_y_accum = (*p_scroll_y_accum & 0xFFFF0000u) | scroll_y_accum;
}

/* Accumulates the colour sums of each tile layer over 32 sub-frames while reading inputs and checking
   the coin interrupt between frames. */
void accumulate_tile_layer_sums(uint32_t *p_sum_blue, uint32_t *p_sum_green, uint32_t *p_sum_red, uint32_t *p_sum_alpha)
{
	uint8_t d4 = 0;
	uint16_t count = 0, d7 = 0;
	uint32_t a4 = 0, d4_2 = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0;

	d4 = 0u;
	r76 = 0u;
	d7 = 0u;
	do
	{
		io_write8(TILES_603C00, d4);
		count = 0x7FFu;
		a4 = TILE_RAM;
		unk_1040A0 |= 8u;
		io_write8(IO_1C0301, unk_1040A0);
		do
		{
			d7 = io_read8(a4);
			*p_sum_alpha = (uint16_t)(*p_sum_alpha + d7);
			a4 += 2u;
			d7 = io_read8(a4);
			*p_sum_red = (uint16_t)(*p_sum_red + d7);
			a4 += 2u;
			d7 = io_read8(a4);
			*p_sum_green = (uint16_t)(*p_sum_green + d7);
			a4 += 2u;
			d7 = io_read8(a4);
			*p_sum_blue = (uint16_t)(*p_sum_blue + d7);
			t1 = count - 1u;
			count = t1;
			a4 += 2u;
		} while (t1 != 0xFFFFu);
		t2 = io_read8(IO_1C0401);
		d4_2 = r76 & 0xFFFFu;
		read_and_shift_inputs((uint8_t)count, p_sum_blue, p_sum_green, p_sum_red, p_sum_alpha, &d4_2);
		r76 = (r76 & ~0xFFu) | (d4_2 & 0xFFu);
		check_coin_interrupt();
		if (unk_105E09 != 0u)
			break;
		unk_1040A0 &= ~8u;
		io_write8(IO_1C0301, unk_1040A0);
		d4 = (uint8_t)(r76 + 1u);
		r76 = (r76 & ~0xFFu) | d4;
	} while (d4 < 0x20u);
	unk_1040A0 &= ~8u;
	io_write8(IO_1C0301, unk_1040A0);
	r52 = a4;
}

/* Decodes palette entries from the entry list into the video RAM buffer, shifting colour values by the
   stored shift amount and updating the counters and pointer. */
void decode_palette_entries(uint32_t entry_list, uint32_t *p_count, uint32_t *p_last_palette_word, uint32_t *p_last_shifted_word, uint32_t *p_tile_pointer)
{
	uint16_t count = (uint16_t)*p_count;
	uint16_t last_palette_word = (uint16_t)*p_last_palette_word;
	uint32_t tile_pointer = *p_tile_pointer;
	uint32_t carry = 0, extend = 0;
	uint16_t count_2 = 0, d1 = 0, d4 = 0, d6 = 0, d7 = 0;
	uint32_t a3 = 0, a4 = 0, a6 = 0, last_shifted_word = 0;
	uint16_t t1 = 0, t8 = 0, t9 = 0;
	uint32_t t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	last_shifted_word = reset_sprite_ram_buffer(last_shifted_word);
	t1 = mem_read16(entry_list);
	count_2 = t1;
	entry_list += 2u;
	if (t1 != 0u)
	{
		carry = count_2 == 0u;
		extend = carry;
		count_2--;
		d1 = mem_read16(entry_list);
		r67 = d1;
		unk_105802 = m68k_shift(M68K_LSL, 1u, d1 & 0x3Fu, extend, 16);
		a3 = entry_list + 2u;
		a4 = 0x105300u;
		do
		{
			get_palette_tile_pointer(&a3, &tile_pointer);
			a6 = mem_read32(a3);
			mem_write32(a4, tile_pointer);
			count = 0xFu;
			a3 += 4u;
			a4 += 4u;
			do
			{
				d4 = mem_read16(a6);
				r76 = d4;
				last_palette_word = mem_read16(tile_pointer);
				r79 = last_palette_word;
				d7 = ((uint32_t)last_palette_word << 8) & 0x1F00u;
				t2 = a4;
				a4 += 2u;
				mem_write16(t2, d7);
				d6 = ((uint32_t)d4 << 8) & 0x1F00u;
				carry = d6 < d7;
				extend = carry;
				t3 = a4;
				a4 += 2u;
				mem_write16(t3, m68k_shift(M68K_ASR, (uint16_t)(d6 - d7), d1 & 0x3Fu, extend, 16));
				d7 = ((uint32_t)last_palette_word << 3) & 0x1F00u;
				t4 = a4;
				a4 += 2u;
				mem_write16(t4, d7);
				d6 = ((uint32_t)d4 << 3) & 0x1F00u;
				carry = d6 < d7;
				extend = carry;
				t5 = a4;
				a4 += 2u;
				mem_write16(t5, m68k_shift(M68K_ASR, (uint16_t)(d6 - d7), d1 & 0x3Fu, extend, 16));
				d7 = (last_palette_word >> 2) & 0x1F00u;
				t6 = a4;
				a4 += 2u;
				mem_write16(t6, d7);
				last_shifted_word = (d4 >> 2) & 0x1F00u;
				carry = last_shifted_word < d7;
				extend = carry;
				last_shifted_word = m68k_shift(M68K_ASR, (uint16_t)(last_shifted_word - d7), d1 & 0x3Fu, extend, 16);
				r82 = last_shifted_word;
				t7 = a4;
				a4 += 2u;
				mem_write16(t7, last_shifted_word);
				t8 = count - 1u;
				count = t8;
				r74 = count;
				a6 += 2u;
				tile_pointer += 2u;
			} while (t8 != 0xFFFFu);
			t9 = count_2 - 1u;
			count_2 = t9;
		} while (t9 != 0xFFFFu);
	}
	r65 = count_2;
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_last_palette_word = (*p_last_palette_word & 0xFFFF0000u) | last_palette_word;
	*p_last_shifted_word = (*p_last_shifted_word & 0xFFFF0000u) | (last_shifted_word & 0xFFFFu);
	*p_tile_pointer = tile_pointer;
}

/* Computes a pointer to a palette bank entry and its associated tile row data from a table entry. */
void get_palette_tile_pointer(uint32_t *p_entry_pointer, uint32_t *p_tile_pointer)
{
	uint32_t entry_pointer = *p_entry_pointer;

	*p_tile_pointer = TABLE32(palette_banks_00ce52, (mem_read16(entry_pointer) & 0x300u) >> 6) + (uint16_t)((mem_read16(entry_pointer) & 0xFFu) << 5);
	entry_pointer += 2u;
	*p_entry_pointer = entry_pointer;
}

/* Copies the sprite RAM buffer into video RAM, packing two high nybbles per word, and decrements the
   pending update counter. */
void update_sprite_ram_words(uint32_t *p_count, uint32_t *p_packed_nybbles, uint32_t *p_next_write_ptr, uint32_t *p_carry)
{
	uint16_t count = (uint16_t)*p_count;
	uint16_t packed_nybbles = (uint16_t)*p_packed_nybbles;
	uint32_t next_write_ptr = *p_next_write_ptr;
	uint32_t carry = *p_carry;
	uint16_t d7 = 0;
	uint32_t a4 = 0;
	uint16_t t1 = 0, t2 = 0;

	if (unk_105802 == 0u)
		carry = 1u;
	else
	{
		a4 = 0x105300u;
		do
		{
			next_write_ptr = mem_read32(a4);
			a4 += 4u;
			if (next_write_ptr == 0u)
				a4 += 0xC0u;
			else
			{
				count = 0xFu;
				do
				{
					d7 = mem_read16(a4);
					a4 += 2u;
					d7 += mem_read16(a4);
					a4 += 2u;
					mem_write16(a4 - 4u, d7);
					packed_nybbles = d7 >> 8;
					d7 = mem_read16(a4);
					a4 += 2u;
					d7 += mem_read16(a4);
					a4 += 2u;
					mem_write16(a4 - 4u, d7);
					packed_nybbles |= (d7 & 0x1F00u) >> 3;
					d7 = mem_read16(a4);
					a4 += 2u;
					d7 += mem_read16(a4);
					a4 += 2u;
					mem_write16(a4 - 4u, d7);
					packed_nybbles |= (d7 & 0x1F00u) << 2;
					r82 = packed_nybbles;
					mem_write16(next_write_ptr, packed_nybbles);
					t1 = count - 1u;
					count = t1;
					r74 = count;
					next_write_ptr += 2u;
				} while (t1 != 0xFFFFu);
			}
		} while (a4 < 0x105798u);
		t2 = unk_105802;
		carry = t2 == 0u;
		unk_105802 = t2 - 1u;
		if (t2 == 1u)
			carry = 1u;
	}
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_packed_nybbles = (*p_packed_nybbles & 0xFFFF0000u) | packed_nybbles;
	*p_next_write_ptr = next_write_ptr;
	*p_carry = carry;
}

/* Clears the sprite RAM buffer by writing zero into every five-word slot. */
uint32_t reset_sprite_ram_buffer(uint32_t count)
{
	uint32_t a4 = 0, d7 = 0;
	uint16_t t1 = 0;

	unk_105802 = 0u;
	a4 = 0x105300u;
	count = (count & ~0xFFFFu) | 5u;
	d7 = 0u;
	do
	{
		mem_write32(a4, d7);
		a4 += 0xC4u;
		t1 = count - 1u;
		count = (count & ~0xFFFFu) | t1;
	} while (t1 != 0xFFFFu);
	r82 = count;
	return count;
}

/* Builds the palette lookup table for the current bank from the palette table entry if it is not empty. */
void build_current_palette_table(void)
{
	uint32_t a6 = 0;

	a6 = palette_table_00d16a[unk_104300];
	if (mem_read16(a6) == 0u)
		return;
	build_palette_lookup_table(a6);
}

/* Walks the entry list and fills a ten-byte-per-slot lookup table with palette colour words and tile
   addresses, marking entries with the highlight bit when the bank is zero. */
void build_palette_lookup_table(uint32_t entry_list)
{
	uint16_t count = 0, d7 = 0;
	uint32_t a3 = 0, a4 = 0, a6 = 0, palette_bank = 0, video_ram_address = 0;
	uint16_t t1 = 0, t2 = 0;

	t1 = mem_read16(entry_list);
	count = t1;
	entry_list += 2u;
	if (t1 == 0u)
		return;
	count--;
	a4 = 0x104736u;
	a3 = entry_list;
	do
	{
		a6 = mem_read32(a3);
		a3 += 4u;
		do
		{
			a4 += 0xAu;
			if (a4 >= 0x1049C0u)
				return;
		} while (mem_read8(a4 + 1u) != 0u);
		load_palette_entry(&palette_bank, &video_ram_address, &a6);
		for (;;)
		{
			d7 = mem_read16(a6);
			a6 += 2u;
			if ((d7 & 0x4000u) == 0u)
				break;
			a6 = mem_read32(a6);
		}
		d7 &= 0xFFu;
		if ((uint8_t)palette_bank == 0u)
			d7 |= 0x2000u;
		mem_write16(a4, d7);
		mem_write16(video_ram_address, mem_read16(a6));
		mem_write32(a4 + 2u, a6 + 2u);
		mem_write32(a4 + 6u, video_ram_address);
		t2 = count - 1u;
		count = t2;
	} while (t2 != 0xFFFFu);
}

/* Reads a palette entry from the source record, selects the colour bank from the upper bits, and returns
   the video RAM address to write it to. */
void load_palette_entry(uint32_t *p_palette_bank, uint32_t *p_video_ram_address, uint32_t *p_source_pointer)
{
	uint32_t source_pointer = *p_source_pointer;
	uint8_t palette_bank = 0;
	uint16_t d7 = 0;

	d7 = mem_read8(source_pointer) & 0x30u;
	palette_bank = (uint8_t)d7;
	*p_video_ram_address = TABLE32(palette_banks_00ce52, d7 >> 2) + (uint16_t)((mem_read16(source_pointer) & 0xFFFu) << 1);
	source_pointer += 2u;
	*p_palette_bank = (*p_palette_bank & 0xFFFFFF00u) | palette_bank;
	*p_source_pointer = source_pointer;
}

/* Searches the palette lookup table for the tile address matching each entry in the list and clears the
   matching slot to remove it. */
uint32_t remove_palette_lookup_entry(uint32_t entry_list)
{
	uint16_t count = 0;
	uint32_t a3 = 0, a4 = 0, a5 = 0, ignored = 0, source_pointer = 0;
	uint16_t t1 = 0;

	count = (uint16_t)(mem_read16(entry_list) - 1u);
	a4 = 0x104736u;
	a3 = entry_list + 2u;
	do
	{
		source_pointer = mem_read32(a3);
		a3 += 4u;
		load_palette_entry(&ignored, &a5, &source_pointer);
		do
		{
			a4 += 0xAu;
			if (a4 >= 0x1049C0u)
				return a5;
		} while (mem_read8(a4 + 1u) == 0u || a5 != mem_read32(a4 + 6u));
		mem_write8(a4 + 1u, 0u);
		mem_write16(a4 + 8u, 0u);
		mem_write16(a4 + 6u, 0u);
		mem_write16(a4 + 4u, 0u);
		mem_write16(a4 + 2u, 0u);
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	return a5;
}

/* Walks a display list of 63 entries, following pointers and flags to copy word values into a buffer and
   track which entries are active. */
uint32_t process_display_list(uint32_t count)
{
	uint8_t d4 = 0;
	uint32_t a4 = 0, a5 = 0, a6 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	unk_10419A = 0u;
	a4 = 0x104740u;
	count = (count & ~0xFFFFu) | 0x3Fu;
	do
	{
		if (mem_read8(a4 + 1u) != 0u)
		{
			t1 = mem_read8(a4 + 1u);
			mem_write8(a4 + 1u, t1 - 1u);
			if (t1 == 1u)
			{
				a6 = mem_read32(a4 + 2u);
				a5 = mem_read32(a4 + 6u);
				for (;;)
				{
					d4 = mem_read8(a6);
					r76 = d4;
					unk_10419A |= d4 & 0xFu;
					if ((d4 & 0x80u) != 0u)
					{
						mem_write8(a4 + 1u, 0u);
						break;
					}
					if ((d4 & 0x40u) != 0u)
					{
						a6 = mem_read32(a6 + 2u);
						continue;
					}
					if ((d4 & 0x20u) != 0u)
						break;
					if ((d4 & 0x10u) != 0u)
						mem_write8(a4, mem_read8(a4) ^ 0x10u);
					mem_write8(a4 + 1u, mem_read8(a6 + 1u));
					mem_write16(a5, mem_read16(a6 + 2u));
					if ((mem_read8(a4) & 0x10u) != 0u)
						a6 -= 4u;
					else
						a6 += 4u;
					mem_write32(a4 + 2u, a6);
					break;
				}
			}
		}
		a4 += 0xAu;
		t2 = count - 1u;
		count = (count & ~0xFFFFu) | t2;
	} while (t2 != 0xFFFFu);
	r74 = count;
	return count;
}

/* Processes the display text entries, counting down timers and copying characters from linked lists into
   their slots while tracking a flag. */
void process_display_text_entries(void)
{
	uint8_t d4 = 0;
	uint16_t count = 0;
	uint32_t a4 = 0, a5 = 0, a6 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	unk_10419A = 0u;
	a4 = 0x104740u;
	count = 0x3Fu;
	do
	{
		if ((mem_read8(a4) & 0x20u) != 0u && mem_read8(a4 + 1u) != 0u)
		{
			t1 = mem_read8(a4 + 1u);
			mem_write8(a4 + 1u, t1 - 1u);
			if (t1 == 1u)
			{
				a6 = mem_read32(a4 + 2u);
				a5 = mem_read32(a4 + 6u);
				for (;;)
				{
					d4 = mem_read8(a6);
					unk_10419A |= d4 & 0xFu;
					if ((d4 & 0x80u) != 0u)
					{
						mem_write8(a4 + 1u, 0u);
						break;
					}
					if ((d4 & 0x40u) != 0u)
					{
						a6 = mem_read32(a6 + 2u);
						continue;
					}
					if ((d4 & 0x20u) != 0u)
						break;
					if ((d4 & 0x10u) != 0u)
						mem_write8(a4, mem_read8(a4) ^ 0x10u);
					mem_write8(a4 + 1u, mem_read8(a6 + 1u));
					mem_write16(a5, mem_read16(a6 + 2u));
					if ((mem_read8(a4) & 0x10u) != 0u)
						a6 -= 4u;
					else
						a6 += 4u;
					mem_write32(a4 + 2u, a6);
					break;
				}
			}
		}
		a4 += 0xAu;
		t2 = count - 1u;
		count = t2;
	} while (t2 != 0xFFFFu);
}

/* Copies one palette bank from the table selected by the current bank index and step position, advancing
   the step counter. */
uint32_t load_next_palette_bank(void)
{
	uint32_t carry = 0;
	uint8_t bank_mask = 0;
	uint16_t d7 = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	d7 = unk_104300;
	d7 = (uint8_t)((uint32_t)d7 << 2);
	a6 = palette_table_00d3c2[d7 / 4u];
	d7 = unk_105800;
	d7 = (uint8_t)((uint32_t)d7 << 1);
	unk_105800++;
	bank_mask = (uint8_t)palette_step_bits_00d000[d7 / 2u];
	d7 = (uint8_t)((uint32_t)d7 << 1);
	a6 += d7;
	copy_palette_banks_by_mask(bank_mask, a6, &ignored, &ignored_2, &ignored_3);
	carry = unk_105800 < 4u;
	return carry;
}

/* Copies one palette bank from an alternate table selected by the current bank index and step position,
   advancing the step counter. */
uint32_t load_next_palette_bank_alt(void)
{
	uint32_t carry = 0;
	uint8_t bank_mask = 0;
	uint16_t d7 = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	d7 = unk_104300;
	d7 = (uint8_t)((uint32_t)d7 << 2);
	a6 = palette_table_00d18a[d7 / 4u];
	d7 = unk_105800;
	d7 = (uint8_t)((uint32_t)d7 << 1);
	unk_105800++;
	bank_mask = (uint8_t)palette_step_bits_00d046[d7 / 2u];
	d7 = (uint8_t)((uint32_t)d7 << 1);
	a6 += d7;
	copy_palette_banks_by_mask(bank_mask, a6, &ignored, &ignored_2, &ignored_3);
	carry = unk_105800 < 4u;
	return carry;
}

/* Reads a bank mask from the start of a palette record and copies the palette entries into the palette
   RAM banks selected by that mask. */
void copy_palette_from_record(uint32_t record, uint32_t *p_entry_count, uint32_t *p_fill_mask, uint32_t *p_first_entry)
{
	uint8_t bank_mask = 0;

	r76 = mem_read16(record);
	bank_mask = (uint8_t)(r76 & 0xFFu);
	record += 2u;
	copy_palette_banks_by_mask(bank_mask, record, p_entry_count, p_fill_mask, p_first_entry);
}

/* Copies palette entries from the source list into the appropriate palette RAM banks selected by the
   bank mask, filling one bank with a repeating mask pattern. */
void copy_palette_banks_by_mask(uint8_t bank_mask, uint32_t source_list, uint32_t *p_entry_count, uint32_t *p_fill_mask, uint32_t *p_first_entry)
{
	uint32_t entry_count = *p_entry_count;
	uint32_t dest = 0, list_base = 0;

	if ((bank_mask & 1u) != 0u)
	{
		dest = 0x140000u;
		entry_count = 7u;
		copy_display_entries_with_palette(dest, &entry_count, p_first_entry, &source_list);
	}
	if ((bank_mask & 2u) != 0u)
	{
		dest = PALETTE_RAM + 0x800u;
		entry_count = 7u;
		copy_display_entries_with_palette(dest, &entry_count, p_first_entry, &source_list);
	}
	if ((bank_mask & 4u) != 0u)
	{
		dest = PALETTE_RAM + 0xA00u;
		entry_count = 7u;
		copy_display_entries_with_palette(dest, &entry_count, p_first_entry, &source_list);
	}
	if ((bank_mask & 8u) != 0u)
	{
		dest = PALETTE_RAM + 0x400u;
		entry_count = 0x1Fu;
		copy_display_entries_with_palette(dest, &entry_count, p_first_entry, &source_list);
	}
	if ((bank_mask & 0x10u) != 0u)
	{
		list_base = PALETTE_RAM + 0xC00u;
		entry_count = 0x1Fu;
		r52 = PALETTE_RAM + 0xC00u;
		r79 = 0x1Fu;
		fill_linked_list_with_mask(list_base, &entry_count, p_fill_mask);
	}
	*p_entry_count = entry_count;
}

/* Reads a palette entry from the source list, sets the low byte of the colour register to the count,
   stores the destination, and copies the display entries to the destination buffer. */
void copy_display_entries_with_palette(uint32_t dest, uint32_t *p_count, uint32_t *p_first_entry, uint32_t *p_source_list)
{
	uint32_t count = *p_count;

	*p_first_entry = mem_read32(*p_source_list);
	r52 = dest;
	r79 = count;
	*p_source_list += 4u;
	copy_display_entries(dest, &count, p_first_entry);
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
}

/* Copies display entries from the source list to the destination buffer, advancing both pointers by the
   entry size for each remaining count. */
void copy_display_entries(uint32_t dest, uint32_t *p_count, uint32_t *p_src)
{
	uint16_t count = (uint16_t)*p_count;
	uint32_t a3 = 0;
	uint16_t t17 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0;

	do
	{
		a3 = mem_read32(*p_src);
		t1 = a3;
		a3 += 4u;
		t2 = (dest & ~0xFFFFu) | (r52 & 0xFFFFu);
		dest = ((dest & ~0xFFFFu) | (r52 & 0xFFFFu)) + 4u;
		mem_write32(t2, mem_read32(t1));
		t3 = a3;
		a3 += 4u;
		t4 = dest;
		dest += 4u;
		mem_write32(t4, mem_read32(t3));
		t5 = a3;
		a3 += 4u;
		t6 = dest;
		dest += 4u;
		mem_write32(t6, mem_read32(t5));
		t7 = a3;
		a3 += 4u;
		t8 = dest;
		dest += 4u;
		mem_write32(t8, mem_read32(t7));
		t9 = a3;
		a3 += 4u;
		t10 = dest;
		dest += 4u;
		mem_write32(t10, mem_read32(t9));
		t11 = a3;
		a3 += 4u;
		t12 = dest;
		dest += 4u;
		mem_write32(t12, mem_read32(t11));
		t13 = a3;
		a3 += 4u;
		t14 = dest;
		dest += 4u;
		mem_write32(t14, mem_read32(t13));
		t15 = a3;
		r51 = a3 + 4u;
		t16 = dest;
		dest += 4u;
		r52 = dest;
		mem_write32(t16, mem_read32(t15));
		t17 = ((count & ~0xFFu) | (r79 & 0xFFu)) - 1u;
		count = t17;
		r79 = count;
		*p_src += 4u;
	} while (t17 != 0xFFFFu);
	*p_count = (*p_count & 0xFFFF0000u) | count;
}

/* Unused: Copies count rows of longwords from a source list, adding a fixed offset to each value and
   writing the results into a destination table. */
void unreached_00d0c6(uint16_t count, uint32_t dest_table, uint32_t source_list)
{
	uint32_t a3 = 0, a5 = 0;
	uint16_t t16 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0;

	a5 = mem_read32(source_list);
	do
	{
		a3 = mem_read32(a5);
		t1 = a3;
		a3 += 4u;
		t2 = dest_table;
		dest_table += 4u;
		mem_write32(t2, mem_read32(t1) + 0x42104210u);
		t3 = a3;
		a3 += 4u;
		t4 = dest_table;
		dest_table += 4u;
		mem_write32(t4, mem_read32(t3) + 0x42104210u);
		t5 = a3;
		a3 += 4u;
		t6 = dest_table;
		dest_table += 4u;
		mem_write32(t6, mem_read32(t5) + 0x42104210u);
		t7 = a3;
		a3 += 4u;
		t8 = dest_table;
		dest_table += 4u;
		mem_write32(t8, mem_read32(t7) + 0x42104210u);
		t9 = a3;
		a3 += 4u;
		t10 = dest_table;
		dest_table += 4u;
		mem_write32(t10, mem_read32(t9) + 0x42104210u);
		t11 = a3;
		a3 += 4u;
		t12 = dest_table;
		dest_table += 4u;
		mem_write32(t12, mem_read32(t11) + 0x42104210u);
		t13 = a3;
		t14 = dest_table;
		dest_table += 4u;
		mem_write32(t14, mem_read32(t13) + 0x42104210u);
		t15 = dest_table;
		dest_table += 4u;
		mem_write32(t15, mem_read32(a3 + 4u) + 0x42104210u);
		t16 = count - 1u;
		count = t16;
		a5 += 4u;
	} while (t16 != 0xFFFFu);
}

/* Fills entries of a linked structure with a repeating mask pattern, advancing the write pointer and
   decrementing the count each iteration. */
void fill_linked_list_with_mask(uint32_t list_base, uint32_t *p_count, uint32_t *p_fill_value)
{
	uint16_t count = (uint16_t)*p_count;
	uint32_t fill_value = 0;
	uint16_t t3 = 0;
	uint32_t t1 = 0, t2 = 0;

	fill_value = 0x1F001Fu;
	do
	{
		t1 = LINKED(list_base, r52 & 0xFFFFu);
		list_base = LINKED(list_base, r52 & 0xFFFFu) + 4u;
		mem_write32(t1, fill_value);
		mem_write32(list_base, fill_value);
		list_base += 4u;
		mem_write32(list_base, fill_value);
		list_base += 4u;
		mem_write32(list_base, fill_value);
		list_base += 4u;
		mem_write32(list_base, fill_value);
		list_base += 4u;
		mem_write32(list_base, fill_value);
		list_base += 4u;
		mem_write32(list_base, fill_value);
		list_base += 4u;
		t2 = list_base;
		list_base += 4u;
		r52 = list_base;
		mem_write32(t2, fill_value);
		t3 = ((count & ~0xFFu) | (r79 & 0xFFu)) - 1u;
		count = t3;
		r79 = count;
	} while (t3 != 0xFFFFu);
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_fill_value = fill_value;
}

/* Unused: Reads a palette bank index and an offset from the data to form a destination address, then
   copies display entries into it in a loop driven by a count read from the data header. */
void unreached_00d13c(uint32_t data)
{
	uint16_t count = 0;
	uint32_t a4 = 0, a5 = 0, count_2 = 0;
	uint16_t t1 = 0;

	a5 = data;
	count = (uint16_t)(mem_read16(a5) - 1u);
	a5 += 2u;
	do
	{
		a4 = palette_banks_00ce52[mem_read8(a5) & 3u];
		a5++;
		a4 += (uint16_t)((uint32_t)mem_read8(a5) << 5);
		count_2 = 0u;
		r52 = a4;
		r79 = 0u;
		a5++;
		copy_display_entries(a4, &count_2, &a5);
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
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

/* Computes the differences between pairs of 16-bit score values and stores them as deltas. */
void update_score_differences(void)
{
	unk_104110 = (((uint32_t)unk_1040C8 << 8u) | unk_1040C9) - (uint16_t)(unk_1040E0 >> 16u);
	unk_104112 = (uint16_t)(unk_1040CC >> 16u) - (uint16_t)(unk_1040E4 >> 16u);
	unk_104114 = (uint16_t)(unk_1040D0 >> 16u) - (uint16_t)(unk_1040E8 >> 16u);
	unk_104116 = (uint16_t)(unk_1040D4 >> 16u) - (uint16_t)(unk_1040EC >> 16u);
	unk_104118 = (uint16_t)(unk_1040D8 >> 16u) - (uint16_t)(unk_1040F0 >> 16u);
	unk_10411A = (uint16_t)(unk_1040DC >> 16u) - (uint16_t)(unk_1040F4 >> 16u);
}

/* Resolves sprite overlaps by checking players, linking explosion shrapnel, updating shadows, copying
   direction and flags to upper sprites, and setting lower sprite priorities. */
void resolve_all_sprite_overlaps(void)
{
	resolve_sprite_overlaps();
	if (unk_104162 == 0u)
	{
		link_explosion_shrapnel_sprites();
		update_sprite_shadows();
	}
	copy_direction_to_upper_sprites();
	sync_flags_to_upper_sprites();
	set_priority_for_lower_sprites();
}

/* Checks each active player sprite against the four fixed sprites and updates their priority and flip
   when they overlap. */
void resolve_sprite_overlaps(void)
{
	uint16_t d0 = 0, d1 = 0, d2 = 0, d3 = 0, d4 = 0, d5 = 0, d6 = 0, d7 = 0;
	uint32_t a4 = 0, a5 = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0;

	a4 = SPRITE_RAM;
	do
	{
		if ((io_read8(a4 + 0x60u) & 0x80u) != 0u)
		{
			d0 = io_read16(a4 + 0x3Cu);
			d1 = io_read16(a4 + 0x3Eu);
			d2 = io_read16(a4 + 0x64u);
			d3 = io_read16(a4 + 0x66u);
			a5 = SPRITE_RAM + 0x1C80u;
			if ((io_read8(SPRITES_181C82) & 1u) != 0u)
			{
				d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
				t1 = io_read16(a5 + 0x3Cu);
				d4 = (uint16_t)(t1 - d0);
				if (t1 < d0)
					d4 = (uint16_t)(0u - d4);
				if (d4 <= d6)
				{
					d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
					t2 = io_read16(a5 + 0x3Eu);
					d5 = (uint16_t)(t2 - d1);
					if (t2 < d1)
						d5 = (uint16_t)(0u - d5);
					if (d5 <= d7 && io_read8(a5 + 0x31u) != 4u)
						update_sprite_priority_and_flip(a4, a5);
				}
			}
			a5 = SPRITE_RAM + 0x1F80u;
			if ((io_read8(SPRITES_181F82) & 1u) != 0u)
			{
				d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
				t3 = io_read16(a5 + 0x3Cu);
				d4 = (uint16_t)(t3 - d0);
				if (t3 < d0)
					d4 = (uint16_t)(0u - d4);
				if (d4 <= d6)
				{
					d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
					t4 = io_read16(a5 + 0x3Eu);
					d5 = (uint16_t)(t4 - d1);
					if (t4 < d1)
						d5 = (uint16_t)(0u - d5);
					if (d5 <= d7 && io_read8(a5 + 0x31u) != 4u)
						update_sprite_priority_and_flip(a4, a5);
				}
			}
			a5 = SPRITE_RAM + 0x2280u;
			if ((io_read8(SPRITES_182282) & 1u) != 0u)
			{
				d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
				t5 = io_read16(a5 + 0x3Cu);
				d4 = (uint16_t)(t5 - d0);
				if (t5 < d0)
					d4 = (uint16_t)(0u - d4);
				if (d4 <= d6)
				{
					d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
					t6 = io_read16(a5 + 0x3Eu);
					d5 = (uint16_t)(t6 - d1);
					if (t6 < d1)
						d5 = (uint16_t)(0u - d5);
					if (d5 <= d7 && io_read8(a5 + 0x31u) != 4u)
						update_sprite_priority_and_flip(a4, a5);
				}
			}
			a5 = SPRITE_RAM + 0x2580u;
			if ((io_read8(SPRITES_182582) & 1u) != 0u)
			{
				d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
				t7 = io_read16(a5 + 0x3Cu);
				d4 = (uint16_t)(t7 - d0);
				if (t7 < d0)
					d4 = (uint16_t)(0u - d4);
				if (d4 <= d6)
				{
					d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
					t8 = io_read16(a5 + 0x3Eu);
					d5 = (uint16_t)(t8 - d1);
					if (t8 < d1)
						d5 = (uint16_t)(0u - d5);
					if (d5 <= d7 && io_read8(a5 + 0x31u) != 4u)
						update_sprite_priority_and_flip(a4, a5);
				}
			}
		}
		a4 += 0x80u;
	} while (a4 != SPRITE_RAM + 0x200u);
}

/* Sets the sprite's layer priority and flip flag based on a state value, and updates a second sprite's
   priority and flip when conditions are met. */
void update_sprite_priority_and_flip(uint32_t sprite, uint32_t related_sprite)
{
	uint8_t d7 = 0, priority = 0;
	uint8_t t1 = 0;

	t1 = io_read8(sprite + 0x6Eu) & 0xFu;
	d7 = t1;
	if (t1 == 0u)
	{
		priority = 0u;
		if ((io_read8(sprite + 0x60u) & 1u) == 0u)
		{
			set_active_sprite_priority(priority, sprite, related_sprite);
			return;
		}
		return;
	}
	if ((io_read8(related_sprite + 0x60u) & 1u) != 0u || io_read8(sprite + 0x6Fu) == 0xAu)
		return;
	if (d7 != 0xEu)
	{
		if (d7 == 0xFu && (io_read8(related_sprite + 0x27u) & 2u) != 0u)
		{
			priority = 0xBu;
			set_active_sprite_priority(priority, sprite, related_sprite);
			io_write8(related_sprite + 0x6Fu, ((io_read8(sprite + 0x26u) + 8u) & 0xF0u) | (io_read8(sprite + 0x6Eu) & 0xFu));
			io_write8(related_sprite + 0x60u, io_read8(related_sprite + 0x60u) | 1u);
			return;
		}
		priority = 0xAu;
		set_active_sprite_priority(priority, sprite, related_sprite);
		io_write8(related_sprite + 0x6Fu, ((io_read8(sprite + 0x26u) + 8u) & 0xF0u) | (io_read8(sprite + 0x6Eu) & 0xFu));
		io_write8(related_sprite + 0x60u, io_read8(related_sprite + 0x60u) | 1u);
		return;
	}
	if ((io_read8(related_sprite + 0x27u) & 1u) == 0u)
	{
		priority = 0xAu;
		set_active_sprite_priority(priority, sprite, related_sprite);
	}
	else
	{
		priority = 0xBu;
		set_active_sprite_priority(priority, sprite, related_sprite);
	}
	io_write8(related_sprite + 0x6Fu, ((io_read8(sprite + 0x26u) + 8u) & 0xF0u) | (io_read8(sprite + 0x6Eu) & 0xFu));
	io_write8(related_sprite + 0x60u, io_read8(related_sprite + 0x60u) | 1u);
}

/* Sets the sprite's priority tier (1, 2, 4 or 8) based on its sprite RAM address and enables it. */
void set_active_sprite_priority(uint8_t priority, uint32_t sprite, uint32_t sprite_ram)
{
	uint8_t d6 = 0;

	d6 = 1u;
	if (sprite_ram >= SPRITE_RAM + 0x1F80u)
	{
		d6 = 2u;
		if (sprite_ram >= SPRITE_RAM + 0x2280u)
		{
			d6 = 4u;
			if (sprite_ram >= SPRITE_RAM + 0x2580u)
				d6 = 8u;
		}
	}
	io_write8(sprite + 0x61u, (io_read8(sprite + 0x61u) & ~0xFu) | d6);
	io_write8(sprite + 0x60u, 1u);
	io_write8(sprite + 0x6Fu, priority);
}

/* For each visible explosion, copies its facing and colour onto nearby shrapnel sprites when they
   overlap, falling back to further sprites if the closest ones are busy or out of range. */
void link_explosion_shrapnel_sprites(void)
{
	bool L_012134 = false, L_012180 = false;
	uint16_t d0 = 0, d1 = 0, d2 = 0, d3 = 0, d4 = 0, d5 = 0, d6 = 0, d7 = 0;
	uint32_t a4 = 0, a5 = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0;

	a4 = SPRITE_RAM + 0x200u;
	do
	{
		if ((io_read8(a4 + 0x60u) & 0x80u) != 0u)
		{
			d0 = io_read16(a4 + 0x3Cu);
			d1 = io_read16(a4 + 0x3Eu);
			t1 = io_read16(a4 + 0x64u);
			d2 = t1;
			if (t1 != 0u)
			{
				d3 = io_read16(a4 + 0x66u);
				a5 = SPRITE_RAM + 0x1C80u;
				L_012134 = (io_read8(SPRITES_181CE0) & 0x80u) == 0u || (io_read8(a5 + 3u) & 0x30u & io_read8(a4 + 3u)) == 0u;
				if (!L_012134)
				{
					d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
					t2 = io_read16(a5 + 0x3Cu);
					d4 = (uint16_t)(t2 - d0);
					if (t2 < d0)
						d4 = (uint16_t)(0u - d4);
					L_012134 = d6 < d4;
					if (!L_012134)
					{
						d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
						t3 = io_read16(a5 + 0x3Eu);
						d5 = (uint16_t)(t3 - d1);
						if (t3 < d1)
							d5 = (uint16_t)(0u - d5);
						L_012134 = d7 < d5;
						if (!L_012134)
							copy_sprite_direction_to_target(a4, a5);
					}
				}
				if (L_012134)
				{
					a5 = SPRITE_RAM + 0x1F80u;
					L_012180 = (io_read8(SPRITES_181FE0) & 0x80u) == 0u || (io_read8(a5 + 3u) & 0x30u & io_read8(a4 + 3u)) == 0u;
					if (!L_012180)
					{
						d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
						t4 = io_read16(a5 + 0x3Cu);
						d4 = (uint16_t)(t4 - d0);
						if (t4 < d0)
							d4 = (uint16_t)(0u - d4);
						L_012180 = d6 < d4;
						if (!L_012180)
						{
							d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
							t5 = io_read16(a5 + 0x3Eu);
							d5 = (uint16_t)(t5 - d1);
							if (t5 < d1)
								d5 = (uint16_t)(0u - d5);
							L_012180 = d7 < d5;
							if (!L_012180)
								copy_sprite_direction_to_target(a4, a5);
						}
					}
					if (L_012180)
					{
						a5 = SPRITE_RAM + 0x2280u;
						if ((io_read8(SPRITES_1822E0) & 0x80u) == 0u || (io_read8(a5 + 3u) & 0x30u & io_read8(a4 + 3u)) == 0u)
						{
							a5 = SPRITE_RAM + 0x2580u;
							if ((io_read8(SPRITES_1825E0) & 0x80u) != 0u && (io_read8(a5 + 3u) & 0x30u & io_read8(a4 + 3u)) != 0u)
							{
								d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
								t6 = io_read16(a5 + 0x3Cu);
								d4 = (uint16_t)(t6 - d0);
								if (t6 < d0)
									d4 = (uint16_t)(0u - d4);
								if (d4 <= d6)
								{
									d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
									t7 = io_read16(a5 + 0x3Eu);
									d5 = (uint16_t)(t7 - d1);
									if (t7 < d1)
										d5 = (uint16_t)(0u - d5);
									if (d5 <= d7)
										copy_sprite_direction_to_target(a4, a5);
								}
							}
						}
						else
						{
							d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
							t8 = io_read16(a5 + 0x3Cu);
							d4 = (uint16_t)(t8 - d0);
							if (t8 < d0)
								d4 = (uint16_t)(0u - d4);
							if (d6 < d4)
							{
								a5 = SPRITE_RAM + 0x2580u;
								if ((io_read8(SPRITES_1825E0) & 0x80u) != 0u && (io_read8(a5 + 3u) & 0x30u & io_read8(a4 + 3u)) != 0u)
								{
									d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
									t6 = io_read16(a5 + 0x3Cu);
									d4 = (uint16_t)(t6 - d0);
									if (t6 < d0)
										d4 = (uint16_t)(0u - d4);
									if (d4 <= d6)
									{
										d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
										t7 = io_read16(a5 + 0x3Eu);
										d5 = (uint16_t)(t7 - d1);
										if (t7 < d1)
											d5 = (uint16_t)(0u - d5);
										if (d5 <= d7)
											copy_sprite_direction_to_target(a4, a5);
									}
								}
							}
							else
							{
								d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
								t9 = io_read16(a5 + 0x3Eu);
								d5 = (uint16_t)(t9 - d1);
								if (t9 < d1)
									d5 = (uint16_t)(0u - d5);
								if (d7 < d5)
								{
									a5 = SPRITE_RAM + 0x2580u;
									if ((io_read8(SPRITES_1825E0) & 0x80u) != 0u && (io_read8(a5 + 3u) & 0x30u & io_read8(a4 + 3u)) != 0u)
									{
										d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
										t6 = io_read16(a5 + 0x3Cu);
										d4 = (uint16_t)(t6 - d0);
										if (t6 < d0)
											d4 = (uint16_t)(0u - d4);
										if (d4 <= d6)
										{
											d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
											t7 = io_read16(a5 + 0x3Eu);
											d5 = (uint16_t)(t7 - d1);
											if (t7 < d1)
												d5 = (uint16_t)(0u - d5);
											if (d5 <= d7)
												copy_sprite_direction_to_target(a4, a5);
										}
									}
								}
								else
									copy_sprite_direction_to_target(a4, a5);
							}
						}
					}
				}
			}
		}
		a4 += 0x80u;
	} while (a4 != SPRITE_RAM + 0x1C80u);
}

/* If the target sprite is not busy, copies the source's facing bit and colour nibble into the target's
   data word. */
void copy_sprite_direction_to_target(uint32_t source, uint32_t target)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	t1 = io_read8(target + 0x60u);
	io_write8(target + 0x60u, t1 | 1u);
	if ((t1 & 1u) == 0u)
	{
		d7 = io_read16(target + 0x3Cu);
		t2 = io_read16(source + 0x3Cu);
		carry = d7 < t2;
		extend = carry;
		io_write8(target + 0x6Fu, (m68k_shift(M68K_ROXR, (uint8_t)(d7 - t2), 1u, extend, 8) & 0x80u) | (io_read8(source + 0x6Eu) & 0xFu));
	}
}

/* For each active sprite in the shadow range, copies its angle and colour onto nearby shadow sprites
   when they are in range and not busy. */
void update_sprite_shadows(void)
{
	bool L_0122A6 = false, L_0122E4 = false;
	uint16_t d0 = 0, d1 = 0, d2 = 0, d3 = 0, d4 = 0, d5 = 0, d6 = 0, d7 = 0;
	uint32_t a4 = 0, a5 = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0;

	a4 = SPRITE_RAM + 0x3880u;
	do
	{
		if ((io_read8(a4 + 0x60u) & 0x80u) != 0u)
		{
			d0 = io_read16(a4 + 0x3Cu);
			d1 = io_read16(a4 + 0x3Eu);
			d2 = io_read16(a4 + 0x64u);
			d3 = io_read16(a4 + 0x66u);
			a5 = SPRITE_RAM + 0x1C80u;
			L_0122A6 = (io_read8(SPRITES_181CE0) & 0x40u) == 0u;
			if (!L_0122A6)
			{
				d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
				t1 = io_read16(a5 + 0x3Cu);
				d4 = (uint16_t)(t1 - d0);
				if (t1 < d0)
					d4 = (uint16_t)(0u - d4);
				L_0122A6 = d6 < d4;
				if (!L_0122A6)
				{
					d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
					t2 = io_read16(a5 + 0x3Eu);
					d5 = (uint16_t)(t2 - d1);
					if (t2 < d1)
						d5 = (uint16_t)(0u - d5);
					L_0122A6 = d7 < d5;
					if (!L_0122A6)
						copy_sprite_angle_to_target(a4, a5);
				}
			}
			if (L_0122A6)
			{
				a5 = SPRITE_RAM + 0x1F80u;
				L_0122E4 = (io_read8(SPRITES_181FE0) & 0x40u) == 0u;
				if (!L_0122E4)
				{
					d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
					t3 = io_read16(a5 + 0x3Cu);
					d4 = (uint16_t)(t3 - d0);
					if (t3 < d0)
						d4 = (uint16_t)(0u - d4);
					L_0122E4 = d6 < d4;
					if (!L_0122E4)
					{
						d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
						t4 = io_read16(a5 + 0x3Eu);
						d5 = (uint16_t)(t4 - d1);
						if (t4 < d1)
							d5 = (uint16_t)(0u - d5);
						L_0122E4 = d7 < d5;
						if (!L_0122E4)
							copy_sprite_angle_to_target(a4, a5);
					}
				}
				if (L_0122E4)
				{
					a5 = SPRITE_RAM + 0x2280u;
					if ((io_read8(SPRITES_1822E0) & 0x40u) == 0u)
					{
						a5 = SPRITE_RAM + 0x2580u;
						if ((io_read8(SPRITES_1825E0) & 0x40u) != 0u)
						{
							d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
							t5 = io_read16(a5 + 0x3Cu);
							d4 = (uint16_t)(t5 - d0);
							if (t5 < d0)
								d4 = (uint16_t)(0u - d4);
							if (d4 <= d6)
							{
								d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
								t6 = io_read16(a5 + 0x3Eu);
								d5 = (uint16_t)(t6 - d1);
								if (t6 < d1)
									d5 = (uint16_t)(0u - d5);
								if (d5 <= d7)
									copy_sprite_angle_to_target(a4, a5);
							}
						}
					}
					else
					{
						d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
						t7 = io_read16(a5 + 0x3Cu);
						d4 = (uint16_t)(t7 - d0);
						if (t7 < d0)
							d4 = (uint16_t)(0u - d4);
						if (d6 < d4)
						{
							a5 = SPRITE_RAM + 0x2580u;
							if ((io_read8(SPRITES_1825E0) & 0x40u) != 0u)
							{
								d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
								t5 = io_read16(a5 + 0x3Cu);
								d4 = (uint16_t)(t5 - d0);
								if (t5 < d0)
									d4 = (uint16_t)(0u - d4);
								if (d4 <= d6)
								{
									d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
									t6 = io_read16(a5 + 0x3Eu);
									d5 = (uint16_t)(t6 - d1);
									if (t6 < d1)
										d5 = (uint16_t)(0u - d5);
									if (d5 <= d7)
										copy_sprite_angle_to_target(a4, a5);
								}
							}
						}
						else
						{
							d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
							t8 = io_read16(a5 + 0x3Eu);
							d5 = (uint16_t)(t8 - d1);
							if (t8 < d1)
								d5 = (uint16_t)(0u - d5);
							if (d7 < d5)
							{
								a5 = SPRITE_RAM + 0x2580u;
								if ((io_read8(SPRITES_1825E0) & 0x40u) != 0u)
								{
									d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
									t5 = io_read16(a5 + 0x3Cu);
									d4 = (uint16_t)(t5 - d0);
									if (t5 < d0)
										d4 = (uint16_t)(0u - d4);
									if (d4 <= d6)
									{
										d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
										t6 = io_read16(a5 + 0x3Eu);
										d5 = (uint16_t)(t6 - d1);
										if (t6 < d1)
											d5 = (uint16_t)(0u - d5);
										if (d5 <= d7)
											copy_sprite_angle_to_target(a4, a5);
									}
								}
							}
							else
								copy_sprite_angle_to_target(a4, a5);
						}
					}
				}
			}
		}
		a4 += 0x80u;
	} while (a4 != SPRITE_RAM + 0x3F80u);
}

/* If the target sprite is not busy, copies the source's rotation byte (offset by 8) and colour nibble
   into the target's data word and enables it. */
void copy_sprite_angle_to_target(uint32_t source, uint32_t target)
{
	uint8_t t1 = 0;

	t1 = io_read8(target + 0x60u);
	io_write8(target + 0x60u, t1 | 1u);
	if ((t1 & 1u) == 0u)
	{
		io_write8(target + 0x6Fu, ((io_read8(source + 0x26u) + 8u) & 0xF0u) | (io_read8(source + 0x6Eu) & 0xFu));
		io_write8(source + 0x60u, io_read8(source + 0x60u) | 1u);
	}
}

/* Copies the facing direction from each active upper sprite to the lower sprites whose bounding boxes
   overlap it. */
void copy_direction_to_upper_sprites(void)
{
	uint16_t d0 = 0, d1 = 0, d2 = 0, d3 = 0, d4 = 0, d5 = 0, d6 = 0, d7 = 0;
	uint32_t a4 = 0, a5 = 0;
	uint16_t t1 = 0, t2 = 0;

	a4 = SPRITE_RAM;
	do
	{
		if ((io_read8(a4 + 0x60u) & 0x40u) != 0u)
		{
			d0 = io_read16(a4 + 0x3Cu);
			d1 = io_read16(a4 + 0x3Eu);
			d2 = io_read16(a4 + 0x64u);
			d3 = io_read16(a4 + 0x66u);
			a5 = SPRITE_RAM + 0x900u;
			do
			{
				if ((io_read8(a5 + 0x60u) & 0x80u) != 0u && (io_read8(a5 + 3u) & 0x30u & io_read8(a4 + 3u)) != 0u)
				{
					d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
					t1 = io_read16(a5 + 0x3Cu);
					d4 = (uint16_t)(t1 - d0);
					if (t1 < d0)
						d4 = (uint16_t)(0u - d4);
					if (d4 <= d6)
					{
						d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
						t2 = io_read16(a5 + 0x3Eu);
						d5 = (uint16_t)(t2 - d1);
						if (t2 < d1)
							d5 = (uint16_t)(0u - d5);
						if (d5 <= d7)
						{
							copy_sprite_direction_from_target(a4, a5);
							break;
						}
					}
				}
				a5 += 0x80u;
			} while (a5 != SPRITE_RAM + 0xC00u);
		}
		a4 += 0x80u;
	} while (a4 != SPRITE_RAM + 0x200u);
}

/* If the target sprite is not busy, clears its priority bits and copies the source's facing bit and
   colour nibble into the target's data word. */
void copy_sprite_direction_from_target(uint32_t target, uint32_t source)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	t1 = io_read8(source + 0x60u);
	io_write8(source + 0x60u, t1 | 1u);
	if ((t1 & 1u) == 0u)
	{
		io_write8(target + 0x60u, io_read8(target + 0x60u) | 1u);
		io_write8(target + 0x61u, io_read8(target + 0x61u) & ~0xFu);
		d7 = io_read16(target + 0x3Cu);
		t2 = io_read16(source + 0x3Cu);
		carry = d7 < t2;
		extend = carry;
		io_write8(target + 0x6Fu, (m68k_shift(M68K_ROXR, (uint8_t)(d7 - t2), 1u, extend, 8) & 0x80u) | (io_read8(source + 0x6Eu) & 0xFu));
	}
}

/* Synchronises layer flags from each active lower sprite to the upper sprites whose bounding boxes
   overlap it. */
void sync_flags_to_upper_sprites(void)
{
	uint16_t d0 = 0, d1 = 0, d2 = 0, d3 = 0, d4 = 0, d5 = 0, d6 = 0, d7 = 0;
	uint32_t a4 = 0, a5 = 0;
	uint16_t t1 = 0, t2 = 0;

	a4 = SPRITE_RAM + 0xC00u;
	do
	{
		if ((io_read8(a4 + 0x60u) & 0x40u) != 0u)
		{
			d0 = io_read16(a4 + 0x3Cu);
			d1 = io_read16(a4 + 0x3Eu);
			d2 = io_read16(a4 + 0x64u);
			d3 = io_read16(a4 + 0x66u);
			a5 = SPRITE_RAM + 0x200u;
			do
			{
				if ((io_read8(a5 + 0x60u) & 0x80u) != 0u && (io_read8(a5 + 3u) & 0x30u & io_read8(a4 + 3u)) != 0u)
				{
					d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
					t1 = io_read16(a5 + 0x3Cu);
					d4 = (uint16_t)(t1 - d0);
					if (t1 < d0)
						d4 = (uint16_t)(0u - d4);
					if (d4 <= d6)
					{
						d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
						t2 = io_read16(a5 + 0x3Eu);
						d5 = (uint16_t)(t2 - d1);
						if (t2 < d1)
							d5 = (uint16_t)(0u - d5);
						if (d5 <= d7)
						{
							sync_sprite_layer_flags(a4, a5);
							break;
						}
					}
				}
				a5 += 0x80u;
			} while (a5 != SPRITE_RAM + 0xC00u);
		}
		a4 += 0x80u;
	} while (a4 != SPRITE_RAM + 0x1C80u);
}

/* Copies the active flag and lower nibble of one sprite slot's control byte to a target slot, and writes
   the signed difference of their Y positions into the target's byte at offset 0x6F. */
void sync_sprite_layer_flags(uint32_t target_slot, uint32_t source_slot)
{
	uint32_t carry = 0, extend = 0;
	uint8_t d7 = 0;
	uint16_t d7_2 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	t1 = io_read8(source_slot + 0x60u);
	io_write8(source_slot + 0x60u, t1 | 1u);
	if ((t1 & 1u) == 0u)
	{
		io_write8(target_slot + 0x60u, io_read8(target_slot + 0x60u) | 1u);
		d7 = io_read8(source_slot + 0x61u) & 0xFu;
		io_write8(target_slot + 0x61u, io_read8(target_slot + 0x61u) & ~0xFu);
		io_write8(target_slot + 0x61u, io_read8(target_slot + 0x61u) | d7);
		d7_2 = io_read16(target_slot + 0x3Cu);
		t2 = io_read16(source_slot + 0x3Cu);
		carry = d7_2 < t2;
		extend = carry;
		io_write8(target_slot + 0x6Fu, (m68k_shift(M68K_ROXR, (uint8_t)(d7_2 - t2), 1u, extend, 8) & 0x80u) | (io_read8(source_slot + 0x6Eu) & 0xFu));
	}
}

/* Sets layer priority on each lower sprite based on which upper sprite's bounding box it overlaps,
   scanning in reverse. */
void set_priority_for_lower_sprites(void)
{
	uint16_t d0 = 0, d1 = 0, d2 = 0, d3 = 0, d4 = 0, d5 = 0, d6 = 0, d7 = 0;
	uint32_t a4 = 0, a5 = 0;
	uint16_t t1 = 0, t2 = 0;

	a4 = SPRITE_RAM + 0x1C00u;
	do
	{
		if ((io_read8(a4 + 0x60u) & 0x40u) != 0u)
		{
			d0 = io_read16(a4 + 0x3Cu);
			d1 = io_read16(a4 + 0x3Eu);
			d2 = io_read16(a4 + 0x64u);
			d3 = io_read16(a4 + 0x66u);
			a5 = SPRITE_RAM + 0x2880u;
			do
			{
				if ((io_read8(a5 + 0x60u) & 0x80u) != 0u)
				{
					d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
					t1 = io_read16(a5 + 0x50u);
					d4 = (uint16_t)(t1 - d0);
					if (t1 < d0)
						d4 = (uint16_t)(0u - d4);
					if (d4 <= d6)
					{
						d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
						t2 = io_read16(a5 + 0x54u);
						d5 = (uint16_t)(t2 - d1);
						if (t2 < d1)
							d5 = (uint16_t)(0u - d5);
						if (d5 <= d7)
						{
							set_copy_sprite_priority(a4, a5);
							break;
						}
					}
				}
				a5 += 0x80u;
			} while (a5 != SPRITE_RAM + 0x3880u);
		}
		a4 -= 0x80u;
	} while (a4 != 0x17FF80u);
}

/* Assigns a layer priority (1, 2, 4, or 8) to a target sprite slot based on which sprite RAM region the
   source slot belongs to, and copies the source's tile data into the target's byte at offset 0x6F. */
void set_copy_sprite_priority(uint32_t target_slot, uint32_t source_slot)
{
	uint8_t d6 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(source_slot + 0x60u);
	io_write8(source_slot + 0x60u, t1 | 1u);
	if ((t1 & 1u) != 0u)
		return;
	d6 = 1u;
	if (source_slot >= SPRITE_RAM + 0x2C80u)
	{
		d6 = 2u;
		if (source_slot >= SPRITE_RAM + 0x3080u)
		{
			d6 = 4u;
			if (source_slot >= SPRITE_RAM + 0x3480u)
				d6 = 8u;
		}
	}
	if (io_read16(target_slot + 0xAu) == 0xFFFFu || (io_read8(target_slot + 0x60u) & 1u) == 0u)
	{
		io_write8(target_slot + 0x61u, (io_read8(target_slot + 0x61u) & ~0xFu) | d6);
		io_write8(target_slot + 0x60u, io_read8(target_slot + 0x60u) | 1u);
		io_write8(target_slot + 0x6Fu, ((io_read8(source_slot + 0x26u) + 8u) & 0xF0u) | (io_read8(source_slot + 0x6Eu) & 0xFu));
	}
}

/* Scans sprite slots from the start of the sprite RAM for the nearest active one within range of the
   given position, returning its tile number and Y distance, or clears the result when none is found. */
void find_nearest_active_sprite(uint16_t x_offset, uint16_t y_offset, uint32_t position_object, uint32_t *p_tile_number, uint32_t *p_y_distance, uint32_t *p_found_slot, uint32_t *p_zero, uint32_t *p_negative, uint32_t *p_overflow, uint32_t *p_carry, uint32_t *p_extend)
{
	uint32_t tile_number = *p_tile_number;
	uint16_t y_distance = (uint16_t)*p_y_distance;
	uint32_t zero = *p_zero;
	uint32_t negative = *p_negative;
	uint32_t overflow = *p_overflow;
	uint32_t carry = *p_carry;
	uint32_t extend = *p_extend;
	uint16_t d0 = 0, d1 = 0, d4 = 0;
	uint32_t found_slot = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	d0 = (uint16_t)(x_offset + io_read16(position_object + 0x50u));
	d1 = (uint16_t)(y_offset + io_read16(position_object + 0x54u));
	found_slot = SPRITE_RAM + 0x200u;
	for (;;)
	{
		if ((io_read8(found_slot + 0x60u) & 0x20u) != 0u)
		{
			y_distance = (uint16_t)d1;
			r79 = y_distance;
			t1 = io_read16(found_slot + 0x3Cu);
			t2 = d0;
			d4 = (uint16_t)(t2 - t1);
			r76 = d4;
			if (t2 < t1)
			{
				d4 = (uint16_t)(0u - d4);
				r76 = d4;
			}
			if (d4 <= io_read16(found_slot + 0x64u))
			{
				t3 = io_read16(found_slot + 0x3Eu);
				t4 = y_distance;
				y_distance = (uint16_t)(t4 - t3);
				r79 = y_distance;
				if (t4 < t3)
				{
					y_distance = (uint16_t)(0u - y_distance);
					r79 = y_distance;
				}
				if (y_distance <= io_read16(found_slot + 0x66u))
				{
					r74 = 0u;
					tile_number = io_read8(found_slot + 0x6Eu);
					tile_number = tile_number >> 4;
					if (io_read16(found_slot + 0x3Eu) <= d1)
					{
						y_distance = (uint16_t)(0u - (y_distance - io_read16(found_slot + 0x66u)));
						r79 = y_distance;
					}
					else
					{
						y_distance += io_read16(found_slot + 0x66u);
						r79 = y_distance;
					}
					extend = 1u;
					negative = 0u;
					zero = 0u;
					overflow = 0u;
					carry = 1u;
					r67 = d1;
					break;
				}
			}
		}
		found_slot += 0x80u;
		if (found_slot == SPRITE_RAM + 0xC00u)
		{
			extend = 0u;
			negative = 0u;
			zero = 0u;
			overflow = 0u;
			carry = 0u;
			r67 = d1;
			break;
		}
	}
	*p_tile_number = tile_number;
	*p_y_distance = (*p_y_distance & 0xFFFF0000u) | y_distance;
	*p_found_slot = found_slot;
	*p_zero = zero;
	*p_negative = negative;
	*p_overflow = overflow;
	*p_carry = carry;
	*p_extend = extend;
}

/* Searches backwards through sprite slots from the end of a block to find the closest active one within
   a threshold distance of a target point, returning its slot and distance. */
void find_closest_sprite_to_point(uint16_t target_x, uint16_t target_y, uint32_t offset_source, uint32_t *p_found_flags, uint32_t *p_distance, uint32_t *p_sprite_slot, uint32_t *p_carry)
{
	uint32_t found_flags = *p_found_flags;
	uint16_t distance = (uint16_t)*p_distance;
	uint32_t carry = *p_carry;
	uint16_t d0 = 0, d1 = 0, d4 = 0;
	uint32_t sprite_slot = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	d0 = (uint16_t)(target_x + io_read16(offset_source + 0x50u));
	d1 = (uint16_t)(target_y + io_read16(offset_source + 0x54u));
	sprite_slot = SPRITE_RAM + 0xB80u;
	for (;;)
	{
		if ((io_read8(sprite_slot + 0x60u) & 0x10u) != 0u)
		{
			distance = (uint16_t)d1;
			r79 = distance;
			t1 = io_read16(sprite_slot + 0x3Cu);
			t2 = d0;
			d4 = (uint16_t)(t2 - t1);
			r76 = d4;
			if (t2 < t1)
			{
				d4 = (uint16_t)(0u - d4);
				r76 = d4;
			}
			if (d4 <= io_read16(sprite_slot + 0x64u))
			{
				t3 = io_read16(sprite_slot + 0x3Eu);
				t4 = distance;
				distance = (uint16_t)(t4 - t3);
				r79 = distance;
				if (t4 < t3)
				{
					distance = (uint16_t)(0u - distance);
					r79 = distance;
				}
				if (distance <= io_read16(sprite_slot + 0x66u))
				{
					r74 = 0u;
					found_flags = io_read8(sprite_slot + 0x6Eu);
					found_flags = found_flags >> 4;
					if (io_read16(sprite_slot + 0x3Eu) <= d1)
					{
						distance = (uint16_t)(0u - (distance - io_read16(sprite_slot + 0x66u)));
						r79 = distance;
					}
					else
					{
						distance += io_read16(sprite_slot + 0x66u);
						r79 = distance;
					}
					carry = 1u;
					r67 = d1;
					break;
				}
			}
		}
		sprite_slot -= 0x80u;
		if (sprite_slot == SPRITE_RAM + 0x180u)
		{
			carry = 0u;
			r67 = d1;
			break;
		}
	}
	*p_found_flags = found_flags;
	*p_distance = (*p_distance & 0xFFFF0000u) | distance;
	*p_sprite_slot = sprite_slot;
	*p_carry = carry;
}

/* Scans sprite slots for one that is active, matches the window's type mask, and falls within the given
   distance range, copying its priority and flags into the window. */
void find_visible_sprite_in_window(uint32_t window, uint32_t *p_y_range, uint32_t *p_x_range, uint32_t *p_y_distance, uint32_t *p_sprite_slot)
{
	uint16_t x_range = (uint16_t)*p_x_range;
	uint16_t y_distance = (uint16_t)*p_y_distance;
	uint16_t d0 = 0, d1 = 0, d2 = 0, d4 = 0, d7 = 0, y_range = 0;
	uint32_t sprite_slot = 0;
	uint16_t t1 = 0, t2 = 0;

	d0 = io_read16(window + 0x3Cu);
	d1 = io_read16(window + 0x3Eu);
	d2 = io_read16(window + 0x64u);
	y_range = io_read16(window + 0x66u);
	sprite_slot = SPRITE_RAM + 0x900u;
	do
	{
		if ((io_read8(sprite_slot + 0x60u) & 0x80u) != 0u && (io_read8(sprite_slot + 3u) & 0x30u & io_read8(window + 3u)) != 0u)
		{
			y_distance = (uint16_t)(io_read16(sprite_slot + 0x64u) + d2);
			r82 = y_distance;
			t1 = io_read16(sprite_slot + 0x3Cu);
			d4 = (uint16_t)(t1 - d0);
			r76 = d4;
			if (t1 < d0)
			{
				d4 = (uint16_t)(0u - d4);
				r76 = d4;
			}
			if (d4 <= y_distance)
			{
				d7 = (uint16_t)(io_read16(sprite_slot + 0x66u) + y_range);
				t2 = io_read16(sprite_slot + 0x3Eu);
				x_range = (uint16_t)(t2 - d1);
				r79 = x_range;
				if (t2 < d1)
				{
					x_range = (uint16_t)(0u - x_range);
					r79 = x_range;
				}
				if (x_range <= d7)
				{
					copy_sprite_priority_and_flags(window, sprite_slot);
					break;
				}
			}
		}
		sprite_slot += 0x80u;
	} while (sprite_slot != SPRITE_RAM + 0xC00u);
	r67 = d1;
	r70 = d2;
	r74 = y_range;
	*p_y_range = (*p_y_range & 0xFFFF0000u) | y_range;
	*p_x_range = (*p_x_range & 0xFFFF0000u) | x_range;
	*p_y_distance = (*p_y_distance & 0xFFFF0000u) | y_distance;
	*p_sprite_slot = sprite_slot;
}

/* Copies the priority nibble and low-nibble flags from a source sprite slot to a destination, and sets
   the destination's enable bit. */
void copy_sprite_priority_and_flags(uint32_t destination, uint32_t source)
{
	uint32_t carry = 0, extend = 0;
	uint8_t d6 = 0, d7 = 0;
	uint16_t d7_2 = 0;
	uint16_t t1 = 0;

	io_write8(source + 0x33u, 0xFFu);
	io_write8(destination + 0x60u, io_read8(destination + 0x60u) | 1u);
	d7 = io_read8(source + 0x61u) & 0xFu;
	io_write8(destination + 0x61u, io_read8(destination + 0x61u) & ~0xFu);
	io_write8(destination + 0x61u, io_read8(destination + 0x61u) | d7);
	d7_2 = io_read16(destination + 0x3Cu);
	t1 = io_read16(source + 0x3Cu);
	carry = d7_2 < t1;
	extend = carry;
	d6 = io_read8(source + 0x6Eu) & 0xFu;
	io_write8(destination + 0x6Fu, (m68k_shift(M68K_ROXR, (uint8_t)(d7_2 - t1), 1u, extend, 8) & 0x80u) | d6);
	r82 = d6;
}

/* Resets stage object counters and sets up wave spawn table pointers and shift values from the current
   stage index. */
void init_wave_spawn_pointers(void)
{
	uint16_t d7 = 0;

	reset_stage_object_counters();
	d7 = (uint16_t)((uint32_t)(int8_t)unk_104300 << 3);
	unk_105A00 = TABLE32(spawn_lists, (uint32_t)(int16_t)d7);
	unk_105A04 = TABLE32(spawn_lists, 0x4u + (uint32_t)(int16_t)d7);
	d7 = (uint16_t)((uint32_t)(int8_t)unk_104300 << 1);
	unk_105A08 = TABLE8(spawn_list_shifts, (uint32_t)(int16_t)d7);
	unk_105A09 = TABLE8(spawn_list_shifts, 0x1u + (uint32_t)(int16_t)d7);
}

/* Allocates wave entries for the stage, placing a foreground wave and optionally a background wave into
   the entry table. */
void allocate_initial_wave_entries(uint32_t *p_object_type, uint32_t *p_shift_amount, uint32_t *p_available_space, uint32_t *p_wave_flags, uint32_t *p_wave_data, uint32_t *p_entry_table)
{
	uint32_t object_type = *p_object_type;
	uint8_t shift_amount = (uint8_t)*p_shift_amount;
	uint32_t available_space = *p_available_space;
	uint32_t wave_data = *p_wave_data;
	uint32_t entry_table = *p_entry_table;
	uint32_t carry = 0, extend = 0;
	uint32_t d4 = 0, entry_table_2 = 0;

	wave_data = (wave_data & ~0xFFFFu) | 0x75Cu;
	unk_105A0A = wave_data;
	unk_1058FC = 0x100Bu;
	wave_data = (wave_data & ~0xFFFFu) | io_read16(PROTECTION_1C0800);
	if (io_read16(PROTECTION_1C0800) == 0x64u)
	{
		entry_table_2 = 0x105A10u;
		d4 = 0xFu;
		r76 = 0xFu;
		entry_table = unk_105A00;
		available_space = AT32(unk_106032, -2);
		carry = available_space + 0x100000u < available_space;
		extend = carry;
		available_space += 0x100000u;
		r79 = available_space;
		shift_amount = unk_105A08;
		object_type = 0u;
		r70 = 0u;
		allocate_wave_entry((uint8_t)object_type, shift_amount, available_space, extend, &d4, p_wave_flags, &wave_data, &entry_table_2, &entry_table);
		unk_105A00 = entry_table;
		if ((int16_t)((d4 & ~0xFF00u) | (r76 & 0xFF00u)) >= 0)
		{
			entry_table = unk_105A04;
			available_space = unk_106036;
			carry = available_space + 0x100000u < available_space;
			extend = carry;
			available_space += 0x100000u;
			r79 = available_space;
			shift_amount = unk_105A09;
			object_type = 0x40u;
			allocate_wave_entry((uint8_t)object_type, shift_amount, available_space, extend, &d4, p_wave_flags, &wave_data, &entry_table_2, &entry_table);
			unk_105A04 = entry_table;
		}
	}
	*p_object_type = object_type;
	*p_shift_amount = (*p_shift_amount & 0xFFFFFF00u) | shift_amount;
	*p_available_space = available_space;
	*p_wave_data = wave_data;
	*p_entry_table = entry_table;
}

/* Walks the wave data table and fills free entries with wave records, advancing through the data and
   stopping when the table is full or the data runs out. */
void allocate_wave_entry(uint8_t object_type, uint8_t shift_amount, uint32_t available_space, uint32_t extend, uint32_t *p_count, uint32_t *p_remaining_value, uint32_t *p_wave_flags, uint32_t *p_entry_table, uint32_t *p_wave_data)
{
	uint16_t count = (uint16_t)*p_count;
	uint32_t entry_table = *p_entry_table;
	uint32_t wave_data = *p_wave_data;
	uint32_t carry = 0;
	uint32_t remaining_value = 0, wave_flags = 0;
	uint16_t t2 = 0, t3 = 0;
	uint32_t t1 = 0;

	for (;;)
	{
		wave_flags = mem_read16(wave_data) & 0xFFC0u;
		wave_flags = m68k_shift(M68K_LSR, wave_flags, shift_amount & 0x3Fu, extend, 16);
		wave_flags = (wave_flags << 16) | (wave_flags >> 16);
		t1 = available_space & ~0xFFFFu;
		carry = t1 < wave_flags;
		extend = carry;
		remaining_value = t1 - wave_flags;
		if (t1 < wave_flags)
			break;
		wave_flags |= mem_read8(wave_data + 3u);
		if (((wave_flags & 1u) == 0u || unk_1041A1 >= 2u) && ((wave_flags & 2u) == 0u || unk_1041A1 >= 3u) && ((wave_flags & 4u) == 0u || unk_1041A1 >= 4u) && ((wave_flags & 8u) == 0u || unk_10430B != 0u))
		{
			while (mem_read8(entry_table) != 0u)
			{
				entry_table += 0x20u;
				t2 = ((count & ~0xFF00u) | (r76 & 0xFF00u)) - 1u;
				count = t2;
				r76 = count;
				if (t2 != 0xFFFFu)
					continue;
				r82 = remaining_value;
				r84 = remaining_value;
				*p_count = (*p_count & 0xFFFF0000u) | count;
				*p_remaining_value = remaining_value;
				*p_wave_flags = wave_flags;
				*p_entry_table = entry_table;
				*p_wave_data = wave_data;
				return;
			}
			mem_write8(entry_table, 3u);
			mem_write8(entry_table + 1u, object_type);
			remaining_value = 0u - remaining_value;
			mem_write32(entry_table + 0x12u, remaining_value);
			mem_write32(entry_table + 4u, remaining_value + 0x1B00000u);
			remaining_value = mem_read16(wave_data) & 0x3Fu;
			remaining_value = (uint16_t)(remaining_value << 3);
			wave_data += 2u;
			if (remaining_value >= 0x180u)
				remaining_value = (uint16_t)(int8_t)remaining_value;
			remaining_value = (remaining_value << 16) | (remaining_value >> 16);
			mem_write32(entry_table + 8u, remaining_value);
			wave_flags = (wave_flags & ~0xFFFFu) | mem_read16(wave_data);
			remaining_value |= (uint8_t)wave_flags;
			carry = ((uint16_t)wave_flags >> 5) & 1u;
			extend = carry;
			wave_flags = (wave_flags & ~0xFFFFu) | (uint16_t)((int16_t)wave_flags >> 6);
			mem_write16(entry_table + 0x16u, wave_flags);
			remaining_value = remaining_value & ~0xC0u;
			mem_write8(entry_table + 0x10u, remaining_value);
			mem_write8(entry_table + 2u, 0u);
			mem_write8(entry_table + 3u, 0u);
			entry_table += 0x20u;
			t3 = ((count & ~0xFF00u) | (r76 & 0xFF00u)) - 1u;
			count = t3;
			r76 = count;
			wave_data += 2u;
			if (t3 != 0xFFFFu)
				continue;
			break;
		}
		wave_data += 4u;
	}
	r82 = remaining_value;
	r84 = remaining_value;
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_remaining_value = remaining_value;
	*p_wave_flags = wave_flags;
	*p_entry_table = entry_table;
	*p_wave_data = wave_data;
}

/* Processes timed spawns and wave entries, then iterates the sprite RAM slots applying group speed
   offsets, updating wave entities, and dispatching each object's state handler. */
void run_wave_entity_step_loop(uint32_t *p_spawn_flags, uint32_t *p_level_data_ptr, uint32_t *p_level_flags, uint32_t *p_count, uint32_t *p_return_value, uint32_t *p_speed_y, uint32_t *p_group_speed_offset, uint32_t *p_spawn_table_ptr)
{
	uint32_t spawn_flags = *p_spawn_flags;
	uint32_t count = *p_count;
	uint32_t return_value = *p_return_value;
	uint32_t a0 = 0, d0 = 0, d6 = 0, d7 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t jump_target = 0;

	process_timed_spawns(p_level_data_ptr, p_level_flags, &count, p_speed_y, &d6, p_spawn_table_ptr);
	allocate_initial_wave_entries(p_level_flags, &count, p_speed_y, &d6, p_group_speed_offset, p_spawn_table_ptr);
	process_wave_spawn_slots(&spawn_flags, p_level_data_ptr, p_level_flags, &count, p_speed_y, &d6, p_group_speed_offset, p_spawn_table_ptr);
	a0 = SPRITE_RAM;
	do
	{
		if (io_read8(a0 + 2u) == 0u)
			a0 += 0x80u;
		else
		{
			apply_group_speed_offset(*p_group_speed_offset, a0);
			update_wave_entity(a0, &spawn_flags, p_level_data_ptr, p_level_flags, &d6);
			d7 = (uint16_t)((uint32_t)(int8_t)io_read8(a0 + 0x31u) << 2);
			r49 = a0 + 0x80u;
			jump_target = TABLE32(data_014f98, (uint32_t)(int16_t)((uint32_t)(int8_t)io_read8(a0 + 0x20u) << 2));
			switch (jump_target)
			{
			case run_object_state_handler_ADDRESS:
				return_value = run_object_state_handler(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_state_table_ADDRESS:
				return_value = dispatch_state_table(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_state_variant_ADDRESS:
				return_value = dispatch_state_variant(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_state_alt_ADDRESS:
				return_value = dispatch_state_alt(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_wave_phase_ADDRESS:
				dispatch_wave_phase((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_wave_action_state_ADDRESS:
				dispatch_wave_action_state((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_boss_phase_ADDRESS:
				return_value = dispatch_boss_phase(return_value, (uint16_t)d7, a0);
				break;
			case enemy_step_dispatch_ADDRESS:
				enemy_step_dispatch(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dark_horse_step_dispatch_ADDRESS:
				dark_horse_step_dispatch(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_load_type_14_ADDRESS:
				return_value = dispatch_load_type_14(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_load_type_15_ADDRESS:
				return_value = dispatch_load_type_15(return_value, (uint16_t)d7, a0);
				break;
			case load_boss_and_check_bounds_ADDRESS:
				return_value = load_boss_and_check_bounds(return_value, (uint16_t)d7, a0);
				break;
			case spawn_object_and_check_bounds_ADDRESS:
				return_value = spawn_object_and_check_bounds(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_load_type_16_ADDRESS:
				return_value = dispatch_load_type_16(return_value, (uint16_t)d7, a0);
				break;
			case handle_state_a_ADDRESS:
				return_value = handle_state_a(return_value, (uint16_t)d7, a0);
				break;
			case handle_state_b_ADDRESS:
				return_value = handle_state_b(return_value, (uint16_t)d7, a0);
				break;
			case set_object_by_variant_ADDRESS:
				set_object_by_variant((uint16_t)d7, a0);
				break;
			case dark_horse_state_dispatch_ADDRESS:
				return_value = dark_horse_state_dispatch(return_value, (uint16_t)d7, a0);
				break;
			case step_object_phase_ADDRESS:
				return_value = step_object_phase(return_value, (uint16_t)d7, a0);
				break;
			case run_boss_state_handler_ADDRESS:
				return_value = run_boss_state_handler(return_value, (uint16_t)d7, a0);
				break;
			case type_45_physics_update_ADDRESS:
				return_value = type_45_physics_update(return_value, (uint16_t)d7, a0);
				break;
			case type_46_physics_update_ADDRESS:
				return_value = type_46_physics_update(return_value, (uint16_t)d7, a0);
				break;
			case configure_group_spawn_part_ADDRESS:
				configure_group_spawn_part((uint16_t)d7, a0, &return_value, p_speed_y, &d6);
				break;
			case spawn_handler_dispatch_ADDRESS:
				return_value = spawn_handler_dispatch(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_group_part_action_ADDRESS:
				return_value = dispatch_group_part_action(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_boss_state_ADDRESS:
				return_value = dispatch_boss_state(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_group_part_four_states_ADDRESS:
				dispatch_group_part_four_states(count, d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_group_part_five_states_ADDRESS:
				dispatch_group_part_five_states(count, d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case update_group_part_sprite_collision_ADDRESS:
				update_group_part_sprite_collision(count, d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_group_part_c_states_ADDRESS:
				dispatch_group_part_c_states(count, d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_group_part_d_states_ADDRESS:
				dispatch_group_part_d_states(count, d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_group_part_e_states_ADDRESS:
				dispatch_group_part_e_states(count, d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_group_part_type_f_state_ADDRESS:
				dispatch_group_part_type_f_state(count, d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_group_part_type_e_state_ADDRESS:
				dispatch_group_part_type_e_state(count, d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_group_part_directional_state_ADDRESS:
				dispatch_group_part_directional_state(count, d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_group_part_type_b_state_ADDRESS:
				dispatch_group_part_type_b_state(count, a0, &return_value, p_speed_y, &d6, &d7, p_spawn_table_ptr);
				break;
			case dispatch_enemy_type_0x0e_state_ADDRESS:
				dispatch_enemy_type_0x0e_state((uint16_t)d7, a0, &return_value, p_speed_y, &d6);
				break;
			case dispatch_enemy_type_0x0f_state_ADDRESS:
				dispatch_enemy_type_0x0f_state((uint16_t)d7, a0, &return_value, p_speed_y, &d6);
				break;
			case dispatch_group_part_state_table_ADDRESS:
				dispatch_group_part_state_table((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_group_part_walk_ADDRESS:
				dispatch_group_part_walk((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_group_part_large_step_ADDRESS:
				dispatch_group_part_large_step((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_group_part_init_ADDRESS:
				dispatch_group_part_init((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_group_part_medium_step_ADDRESS:
				dispatch_group_part_medium_step((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_group_part_init_from_table_ADDRESS:
				dispatch_group_part_init_from_table((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_object_spawn_states_ADDRESS:
				dispatch_object_spawn_states((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_load_from_part_records_ADDRESS:
				return_value = dispatch_load_from_part_records(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_load_first_variant_ADDRESS:
				return_value = dispatch_load_first_variant(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_load_next_variant_ADDRESS:
				return_value = dispatch_load_next_variant(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_load_variant_two_ADDRESS:
				return_value = dispatch_load_variant_two(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_type_33_state_ADDRESS:
				return_value = dispatch_type_33_state(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_scroll_enemy_states_ADDRESS:
				dispatch_scroll_enemy_states((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_hit_enemy_states_ADDRESS:
				dispatch_hit_enemy_states((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_stumble_enemy_states_ADDRESS:
				dispatch_stumble_enemy_states((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_rider_state_table_ADDRESS:
				dispatch_rider_state_table((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_enemy_group_action_ADDRESS:
				dispatch_enemy_group_action(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_explosion_state_ADDRESS:
				return_value = dispatch_explosion_state(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_blood_effect_state_ADDRESS:
				dispatch_blood_effect_state(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_dust_effect_state_ADDRESS:
				dispatch_dust_effect_state(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_debris_effect_state_ADDRESS:
				dispatch_debris_effect_state((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_type_minus_62_state_ADDRESS:
				return_value = dispatch_type_minus_62_state(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_type_minus_46_state_ADDRESS:
				return_value = dispatch_type_minus_46_state(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_type_minus_67_state_ADDRESS:
				return_value = dispatch_type_minus_67_state(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_type_minus_73_state_ADDRESS:
				return_value = dispatch_type_minus_73_state(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_type_80_state_ADDRESS:
				dispatch_type_80_state((uint16_t)d7, a0, p_level_data_ptr, p_level_flags, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case run_type_80_state_handler_ADDRESS:
				run_type_80_state_handler((uint16_t)d7, a0, p_level_data_ptr, p_level_flags, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case run_type_80_flagged_state_handler_ADDRESS:
				run_type_80_flagged_state_handler((uint16_t)d7, a0, p_level_data_ptr, p_level_flags, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_wave_state_handler_ADDRESS:
				dispatch_wave_state_handler((uint16_t)d7, a0, p_level_data_ptr, p_level_flags, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_type_82_handler_ADDRESS:
				dispatch_type_82_handler((uint16_t)d7, a0, p_level_data_ptr, p_level_flags, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_enemy_44_handler_ADDRESS:
				dispatch_enemy_44_handler((uint16_t)d7, a0, p_level_data_ptr, p_level_flags, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_flagged_enemy_handler_ADDRESS:
				dispatch_flagged_enemy_handler((uint16_t)d7, a0, p_level_data_ptr, p_level_flags, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case spawn_or_update_type_46_ADDRESS:
				return_value = spawn_or_update_type_46(return_value, (uint16_t)d7, a0);
				break;
			case spawn_or_update_type_47_ADDRESS:
				return_value = spawn_or_update_type_47(return_value, (uint16_t)d7, a0);
				break;
			case spawn_or_update_type_48_ADDRESS:
				return_value = spawn_or_update_type_48(return_value, (uint16_t)d7, a0);
				break;
			case spawn_or_update_type_minus_89_ADDRESS:
				return_value = spawn_or_update_type_minus_89(return_value, (uint16_t)d7, a0);
				break;
			case spawn_or_update_type_minus_90_ADDRESS:
				return_value = spawn_or_update_type_minus_90(return_value, (uint16_t)d7, a0);
				break;
			case scenery_step_handler_ADDRESS:
				scenery_step_handler((uint16_t)d7, a0, p_level_data_ptr, p_level_flags, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case stage_step_handler_ADDRESS:
				stage_step_handler((uint16_t)d7, a0, p_level_data_ptr, p_level_flags, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case part_scenery_step_handler_ADDRESS:
				return_value = part_scenery_step_handler(return_value, (uint16_t)d7, a0);
				break;
			case type_minus_97_step_handler_ADDRESS:
				return_value = type_minus_97_step_handler(return_value, (uint16_t)d7, a0);
				break;
			case scenery_state_handler_one_ADDRESS:
				return_value = scenery_state_handler_one(return_value, (uint16_t)d7, a0);
				break;
			case handle_scenery_spawn_state_ADDRESS:
				return_value = handle_scenery_spawn_state(return_value, (uint16_t)d7, a0);
				break;
			case scenery_state_handler_three_ADDRESS:
				return_value = scenery_state_handler_three(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_scenery_state_ADDRESS:
				return_value = dispatch_scenery_state(return_value, (uint16_t)d7, a0);
				break;
			case run_scenery_b28_state_handler_ADDRESS:
				run_scenery_b28_state_handler(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case run_scenery_94_state_handler_ADDRESS:
				run_scenery_94_state_handler(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case run_type_minus_94_state_handler_ADDRESS:
				run_type_minus_94_state_handler(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_scenery_type_1_state_ADDRESS:
				dispatch_scenery_type_1_state(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_scenery_type_2_state_ADDRESS:
				dispatch_scenery_type_2_state(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case run_scenery_type_3_states_ADDRESS:
				run_scenery_type_3_states(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case run_scenery_type_4_states_ADDRESS:
				run_scenery_type_4_states(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case run_scenery_type_5_states_ADDRESS:
				run_scenery_type_5_states(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case run_scenery_type_6_states_ADDRESS:
				run_scenery_type_6_states(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case run_generic_object_states_ADDRESS:
				run_generic_object_states(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_scenery_state_table_ADDRESS:
				dispatch_scenery_state_table(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case run_rider_scenery_states_ADDRESS:
				run_rider_scenery_states(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_scenery_state_handler_ADDRESS:
				dispatch_scenery_state_handler(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_scenery_left_step_ADDRESS:
				dispatch_scenery_left_step((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_scenery_up_step_ADDRESS:
				dispatch_scenery_up_step((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_entity_event_ADDRESS:
				return_value = dispatch_entity_event(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_spawn_type_four_ADDRESS:
				return_value = dispatch_spawn_type_four(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_spawn_type_one_ADDRESS:
				return_value = dispatch_spawn_type_one(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_spawn_type_two_ADDRESS:
				return_value = dispatch_spawn_type_two(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_train_car_state_ADDRESS:
				dispatch_train_car_state((uint16_t)d7, a0, p_level_flags, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_wave_entity_action_ADDRESS:
				return_value = dispatch_wave_entity_action(return_value, (uint16_t)d7, a0);
				break;
			case run_state_handler_ADDRESS:
				run_state_handler(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_effect_step_ADDRESS:
				return_value = dispatch_effect_step(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_type_72_handler_ADDRESS:
				dispatch_type_72_handler((uint16_t)d7, a0, p_level_data_ptr, p_level_flags, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_boss_wave_handler_ADDRESS:
				dispatch_boss_wave_handler((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_boss_type_handler_ADDRESS:
				return_value = dispatch_boss_type_handler(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_object_spawn_command_ADDRESS:
				return_value = dispatch_object_spawn_command(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_train_stage_handler_ADDRESS:
				dispatch_train_stage_handler((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case run_train_part_state_ADDRESS:
				run_train_part_state((uint16_t)d7, a0, &return_value, p_speed_y, &d6);
				break;
			case run_train_car_state_ADDRESS:
				run_train_car_state((uint16_t)d7, a0, &return_value, p_speed_y, &d6);
				break;
			case spawn_train_dispatch_object_ADDRESS:
				return_value = spawn_train_dispatch_object(return_value, (uint16_t)d7, a0);
				break;
			case spawn_explosion_dispatch_object_ADDRESS:
				return_value = spawn_explosion_dispatch_object(return_value, (uint16_t)d7, a0);
				break;
			case spawn_dust_dispatch_object_ADDRESS:
				return_value = spawn_dust_dispatch_object(return_value, (uint16_t)d7, a0);
				break;
			case spawn_smoke_dispatch_object_ADDRESS:
				return_value = spawn_smoke_dispatch_object(return_value, (uint16_t)d7, a0);
				break;
			case spawn_spark_dispatch_object_ADDRESS:
				return_value = spawn_spark_dispatch_object(return_value, (uint16_t)d7, a0);
				break;
			case boss_part_spawn_or_init_ADDRESS:
				return_value = boss_part_spawn_or_init(return_value, (uint16_t)d7, a0);
				break;
			case boss_part_smoke_or_init_ADDRESS:
				return_value = boss_part_smoke_or_init(return_value, (uint16_t)d7, a0);
				break;
			case boss_part_origin_or_init_ADDRESS:
				return_value = boss_part_origin_or_init(return_value, (uint16_t)d7, a0);
				break;
			case run_boss_part_up_state_ADDRESS:
				run_boss_part_up_state((uint16_t)d7, a0, &return_value, p_speed_y, &d6);
				break;
			case run_boss_part_down_state_ADDRESS:
				run_boss_part_down_state((uint16_t)d7, a0, &return_value, p_speed_y, &d6);
				break;
			case handle_boss_part_state_ADDRESS:
				return_value = handle_boss_part_state(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_hawkeye_hank_state_ADDRESS:
				return_value = dispatch_hawkeye_hank_state(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_type_minus_22_ADDRESS:
				return_value = dispatch_type_minus_22(return_value, (uint16_t)d7, a0);
				break;
			case run_brother_left_state_ADDRESS:
				return_value = run_brother_left_state(return_value, (uint16_t)d7, a0);
				break;
			case run_brother_right_state_ADDRESS:
				return_value = run_brother_right_state(return_value, (uint16_t)d7, a0);
				break;
			case handle_boss_phase_ADDRESS:
				return_value = handle_boss_phase(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_brother_state_handler_ADDRESS:
				dispatch_brother_state_handler(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_scenery_state_b_ADDRESS:
				dispatch_scenery_state_b(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_part_state_ADDRESS:
				return_value = dispatch_part_state(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_variant_a_state_ADDRESS:
				return_value = dispatch_variant_a_state(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_variant_b_state_ADDRESS:
				return_value = dispatch_variant_b_state(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_player_slide_state_ADDRESS:
				dispatch_player_slide_state((uint8_t)spawn_flags, count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_rider_jump_table_ADDRESS:
				dispatch_rider_jump_table((uint8_t)spawn_flags, count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_step_handler_ADDRESS:
				return_value = dispatch_step_handler(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_richard_rose_state_ADDRESS:
				return_value = dispatch_richard_rose_state(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_type_minus_77_state_ADDRESS:
				return_value = dispatch_type_minus_77_state(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_platform_snap_state_ADDRESS:
				dispatch_platform_snap_state(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_state_handler_ADDRESS:
				return_value = dispatch_state_handler(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_type_35_state_a_ADDRESS:
				return_value = dispatch_type_35_state_a(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_type_35_state_b_ADDRESS:
				return_value = dispatch_type_35_state_b(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_type_35_state_c_ADDRESS:
				return_value = dispatch_type_35_state_c(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_type_9_handler_ADDRESS:
				return_value = dispatch_type_9_handler(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_boss_action_ADDRESS:
				return_value = dispatch_boss_action(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_type_31_handler_ADDRESS:
				return_value = dispatch_type_31_handler(return_value, (uint16_t)d7, a0);
				break;
			case init_spawned_object_ADDRESS:
				return_value = init_spawned_object(return_value, (uint16_t)d7, a0);
				break;
			case spawn_or_update_object_ADDRESS:
				spawn_or_update_object((uint16_t)d7, a0, &return_value, &d6);
				break;
			case spawn_or_update_type_38_ADDRESS:
				spawn_or_update_type_38((uint16_t)d7, a0, &return_value, &d6);
				break;
			case setup_or_update_type_38_ADDRESS:
				setup_or_update_type_38((uint16_t)d7, a0, &return_value, &d6);
				break;
			case dispatch_type_43_action_ADDRESS:
				dispatch_type_43_action((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6);
				break;
			case dispatch_type_4_handler_ADDRESS:
				dispatch_type_4_handler((uint16_t)d7, a0, &return_value, &d6);
				break;
			case dispatch_type_17_handler_ADDRESS:
				dispatch_type_17_handler((uint16_t)d7, a0, &return_value, &d6);
				break;
			case dispatch_type_18_handler_ADDRESS:
				return_value = dispatch_type_18_handler(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_type_19_handler_ADDRESS:
				return_value = dispatch_type_19_handler(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_type_20_handler_ADDRESS:
				return_value = dispatch_type_20_handler(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_type_21_variant_a_ADDRESS:
				dispatch_type_21_variant_a((uint16_t)d7, a0, &return_value, &d6);
				break;
			case dispatch_type_21_variant_b_ADDRESS:
				dispatch_type_21_variant_b((uint16_t)d7, a0, &return_value, &d6);
				break;
			case update_type_22_object_ADDRESS:
				return_value = update_type_22_object(return_value, (uint16_t)d7, a0);
				break;
			case update_type_23_object_ADDRESS:
				return_value = update_type_23_object(return_value, (uint16_t)d7, a0);
				break;
			case update_type_24_object_ADDRESS:
				return_value = update_type_24_object(return_value, (uint16_t)d7, a0);
				break;
			case process_enemy_wave_step_ADDRESS:
				process_enemy_wave_step((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case update_type_26_object_ADDRESS:
				return_value = update_type_26_object(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_type_30_state_ADDRESS:
				dispatch_type_30_state(spawn_flags, (uint16_t)d7, p_level_data_ptr, p_level_flags, &count, &return_value, p_speed_y, &d6, &a0, p_spawn_table_ptr);
				break;
			case process_type_39_step_ADDRESS:
				process_type_39_step((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_type_40_script_step_ADDRESS:
				dispatch_type_40_script_step(count, (uint16_t)d7, a0, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case init_or_update_type_41_ADDRESS:
				return_value = init_or_update_type_41(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_type_41_command_ADDRESS:
				return_value = dispatch_type_41_command(return_value, (uint16_t)d7, a0);
				break;
			case init_or_update_type_50_ADDRESS:
				return_value = init_or_update_type_50(return_value, (uint16_t)d7, a0);
				break;
			case handle_type_51_state_ADDRESS:
				return_value = handle_type_51_state(return_value, (uint16_t)d7, a0);
				break;
			case handle_type_51_alt_state_ADDRESS:
				return_value = handle_type_51_alt_state(return_value, (uint16_t)d7, a0);
				break;
			case run_group_spawn_or_idle_ADDRESS:
				return_value = run_group_spawn_or_idle(return_value, (uint16_t)d7, a0);
				break;
			case dispatch_type_41_script_step_ADDRESS:
				dispatch_type_41_script_step((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case update_simple_part_group_ADDRESS:
				return_value = update_simple_part_group(return_value, (uint16_t)d7, a0);
				break;
			case run_group_script_step_ADDRESS:
				return_value = run_group_script_step(return_value, (uint16_t)d7, a0);
				break;
			case update_animated_part_group_ADDRESS:
				return_value = update_animated_part_group(return_value, (uint16_t)d7, a0);
				break;
			case process_group_object_step_ADDRESS:
				process_group_object_step((uint16_t)d7, a0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case dispatch_state_handler_a_ADDRESS:
				dispatch_state_handler_a((uint16_t)d7, a0, p_level_flags, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
				break;
			case update_four_segment_object_ADDRESS:
				return_value = update_four_segment_object(return_value, (uint16_t)d7, a0);
				break;
			case update_seven_segment_group_ADDRESS:
				update_seven_segment_group((uint16_t)d7, a0, &return_value, p_speed_y, &d6);
				break;
			}
			update_wave_spawner_objects(a0, &d0, &count, &return_value, p_speed_y, &d6, p_spawn_table_ptr);
			dispatch_object_step(&d0, p_level_data_ptr, p_level_flags, &count, &return_value, p_speed_y, &d6, &a0, p_spawn_table_ptr);
			apply_object_frame(&d0, p_level_data_ptr, p_level_flags, &count, &return_value, p_speed_y, &d6, &a0, &ignored, &ignored_2, p_spawn_table_ptr, &ignored_3);
			*p_group_speed_offset = update_entity_scroll_position(a0);
			if ((io_read8(a0 + 2u) & 2u) == 0u)
				check_entity_group_bounds(a0);
			update_group_members(&spawn_flags, &d6, p_group_speed_offset, &a0);
		}
	} while (a0 < SPRITE_RAM + 0x1C80u);
	*p_spawn_flags = spawn_flags;
	*p_count = count;
	*p_return_value = return_value;
}

/* Iterates over the wave spawn slots, processes commands or allocates level objects, and updates the
   wave state and data pointers. */
void process_wave_spawn_slots(uint32_t *p_count, uint32_t *p_object_index, uint32_t *p_spawn_flags, uint32_t *p_object_type, uint32_t *p_wave_flags, uint32_t *p_scroll_offset, uint32_t *p_position_offset, uint32_t *p_data_pointer)
{
	uint32_t spawn_flags = *p_spawn_flags;
	uint32_t object_type = *p_object_type;
	uint32_t wave_flags = *p_wave_flags;
	uint32_t scroll_offset = *p_scroll_offset;
	uint32_t position_offset = *p_position_offset;
	uint32_t data_pointer = *p_data_pointer;
	bool L_012A88 = false, L_012A92 = false, L_012ACC = false;
	uint8_t d4 = 0;
	uint16_t count = 0;
	uint32_t a3 = 0, d7 = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0;
	uint16_t t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	a3 = 0x105A10u;
	count = 0xFu;
	do
	{
		d4 = mem_read8(a3);
		spawn_flags = (spawn_flags & ~0xFFu) | mem_read8(a3 + 1u);
		r70 = (r70 & ~0xFFu) | (spawn_flags & 0xFFu);
		if ((d4 & 1u) != 0u)
		{
			do
			{
				if (L_012ACC || (d4 & 2u) == 0u)
				{
					if (L_012ACC || (spawn_flags & 8u) == 0u || unk_104317 == 0u)
					{
						if (!L_012ACC)
						{
							scroll_offset = (scroll_offset & ~0xFFFFu) | unk_104112;
							r82 = scroll_offset;
							if ((d4 & 0x20u) != 0u)
							{
								scroll_offset = (scroll_offset & ~0xFFFFu) | unk_104116;
								r82 = scroll_offset;
							}
							if ((d4 & 0x80u) == 0u)
								mem_write16(a3 + 8u, mem_read16(a3 + 8u) + scroll_offset);
							position_offset = LINKED(position_offset, unk_104110);
							if ((d4 & 0x20u) != 0u)
								position_offset = LINKED(position_offset, unk_104114);
							if ((d4 & 0x40u) == 0u)
							{
								position_offset = LINKED(position_offset, (uint16_t)(0u - position_offset));
								mem_write16(a3 + 4u, mem_read16(a3 + 4u) + position_offset);
							}
						}
						do
						{
							if (L_012A88 || L_012ACC || (d4 & 4u) != 0u)
							{
								if (L_012A88 || L_012ACC || (spawn_flags & 0x20u) == 0u || unk_104318 == 0u)
								{
									do
									{
										if (L_012A88 || L_012A88 || L_012ACC || (spawn_flags & 0x10u) == 0u)
										{
											if (L_012A88 || L_012A88 || !L_012ACC)
											{
												L_012A88 = false;
												t1 = mem_read8(a3 + 3u);
												mem_write8(a3 + 3u, t1 - 1u);
											}
											if (L_012ACC || t1 == 1u)
											{
												do
												{
													if (L_012A92 || !L_012ACC)
													{
														if (!L_012A92)
															data_pointer = mem_read32(a3 + 0xCu);
														L_012A92 = false;
														d4 = mem_read8(data_pointer);
														data_pointer++;
														t2 = mem_read8(data_pointer);
														r67 = (r67 & ~0xFFu) | t2;
														data_pointer++;
														if (t2 == 0u)
														{
															position_offset = IN_PAGE(position_offset, mem_read8(data_pointer));
															position_offset = LINKED(position_offset, (uint16_t)(int8_t)position_offset);
															position_offset = LINKED(position_offset, (uint16_t)(position_offset << 2));
															data_pointer++;
															switch ((uint32_t)(int16_t)position_offset)
															{
															case 0:
																set_unused_flag();
																break;
															case 4:
																clear_unused_flag();
																break;
															case 8:
																enable_wave_spawning();
																break;
															case 12:
																disable_wave_spawning();
																break;
															case 16:
																set_wave_state_flag();
																break;
															case 20:
																play_saloon_scene_audio();
																break;
															case 24:
																reset_wave_stage_counters();
																break;
															}
														}
														else
														{
															spawn_flags = (spawn_flags & ~0xFFu) | mem_read8(data_pointer);
															data_pointer++;
															spawn_flags = (spawn_flags & ~0xFFFFu) | (uint16_t)(spawn_flags << 8) | mem_read8(data_pointer);
															r70 = (uint16_t)((int16_t)spawn_flags >> 6);
															unk_105841 = mem_read8(a3 + 1u);
															unk_105844 = mem_read32(a3 + 4u);
															unk_105848 = mem_read32(a3 + 8u);
															allocate_level_objects(d4, p_object_index, &spawn_flags, &object_type, &wave_flags, &scroll_offset, &position_offset, &data_pointer);
														}
														t3 = mem_read8(a3 + 2u);
														mem_write8(a3 + 2u, t3 - 1u);
													}
													if (!L_012ACC && t3 == 1u)
														mem_write16(a3, 0u);
													else
													{
														if (!L_012ACC)
														{
															mem_write8(a3 + 3u, mem_read8(data_pointer));
															data_pointer++;
															mem_write32(a3 + 0xCu, data_pointer);
														}
														L_012ACC = false;
														L_012A92 = mem_read8(a3 + 3u) == 0u;
													}
												} while (L_012A92);
											}
										}
										else
										{
											data_pointer = mem_read32(a3 + 0xCu);
											position_offset = IN_PAGE(position_offset, mem_read8(data_pointer));
											position_offset = (position_offset & ~0xFFu) | ((uint8_t)position_offset >> 4);
											t4 = position_offset & 7u;
											position_offset = LINKED(position_offset, t4);
											L_012A88 = t4 == 0u || unk_105CA0((uint16_t)position_offset) == 0u;
										}
									} while (L_012A88);
								}
							}
							else
							{
								t5 = position_offset | scroll_offset;
								position_offset = LINKED(position_offset, t5);
								L_012A88 = t5 != 0u;
							}
						} while (L_012A88);
					}
					else
						mem_write16(a3, 0u);
				}
				else
				{
					position_offset = mem_read16(a3 + 0x16u);
					position_offset = (uint16_t)(position_offset << 2);
					data_pointer = DATA32(0x15FECu + (int16_t)position_offset);
					wave_flags = (wave_flags & ~0xFFu) | mem_read8(data_pointer);
					r79 = wave_flags;
					data_pointer++;
					object_type = (object_type & ~0xFFu) | mem_read8(data_pointer);
					data_pointer++;
					if ((mem_read16(a3 + 0x12u) == 0u || (wave_flags & 0x10u) != 0u) && ((object_type & 8u) == 0u || unk_104317 == 0u))
					{
						position_offset = IN_PAGE(position_offset, (uint8_t)object_type);
						t6 = position_offset & 7u;
						position_offset = t6;
						if (t6 == 0u || unk_105CA0(position_offset) == 0u)
						{
							if ((wave_flags & 8u) != 0u)
							{
								d4 |= 8u;
								mem_write16(a3 + 4u, mem_read16(a3 + 4u) - 0x160u);
							}
							if ((wave_flags & 0x80u) != 0u)
								d4 |= 0x80u;
							if ((wave_flags & 0x40u) != 0u)
								d4 |= 0x40u;
							if ((wave_flags & 0x20u) != 0u)
								d4 |= 0x20u;
							if ((wave_flags & 4u) != 0u)
								d4 |= 4u;
							d7 = (uint8_t)object_type;
							d7 = d7 & 7u;
							spawn_flags = spawn_flags | d7;
							r70 = (r70 & ~0xFFu) | (spawn_flags & 0xFFu);
							if ((object_type & 0x20u) != 0u)
							{
								spawn_flags |= 0x20u;
								r70 = (r70 & ~0xFFu) | (spawn_flags & 0xFFu);
							}
							if ((object_type & 0x10u) != 0u)
							{
								spawn_flags |= 0x10u;
								r70 = (r70 & ~0xFFu) | (spawn_flags & 0xFFu);
							}
							if ((object_type & 8u) != 0u)
							{
								spawn_flags |= 8u;
								r70 = (r70 & ~0xFFu) | (spawn_flags & 0xFFu);
							}
							d4 &= ~2u;
							mem_write8(a3, d4);
							mem_write8(a3 + 1u, spawn_flags);
							position_offset = mem_read16(data_pointer);
							mem_write8(a3 + 2u, position_offset);
							data_pointer += 2u;
							mem_write8(a3 + 3u, mem_read8(data_pointer));
							data_pointer++;
							mem_write32(a3 + 0xCu, data_pointer);
							L_012ACC = true;
						}
						if (!L_012ACC)
							mem_write16(a3, 0u);
					}
					else
						mem_write16(a3, 0u);
				}
			} while (L_012ACC);
		}
		t7 = count - 1u;
		count = t7;
		a3 += 0x20u;
	} while (t7 != 0xFFFFu);
	r65 = count;
	r76 = d4;
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_spawn_flags = spawn_flags;
	*p_object_type = (*p_object_type & 0xFFFF0000u) | (object_type & 0xFFFFu);
	*p_wave_flags = wave_flags;
	*p_scroll_offset = scroll_offset;
	*p_position_offset = position_offset;
	*p_data_pointer = data_pointer;
}

/* Sets the unused state flag to mark a section as unused. */
void set_unused_flag(void)
{
	enable_unused_flag();
}

/* Clears the unused state flag to mark a section as active. */
void clear_unused_flag(void)
{
	disable_unused_flag();
}

/* Sets the wave spawning flag to enable wave spawning. */
void enable_wave_spawning(void)
{
	unk_104318 = 1u;
}

/* Clears the wave spawning flag to stop wave spawning. */
void disable_wave_spawning(void)
{
	unk_104318 = 0u;
}

/* Sets a wave-related state flag to one. */
void set_wave_state_flag(void)
{
	unk_10432B = 1u;
}

/* Sets the saloon scene flag and state, then queues the sound command for the saloon scene. */
void play_saloon_scene_audio(void)
{
	trigger_saloon_scene_sound();
}

/* Resets the stage counters used for tracking wave spawning state. */
void reset_wave_stage_counters(void)
{
	reset_stage_counters();
}

/* Allocates and initializes objects for a level, reading object data from the level table, setting up
   object slots with coordinates and properties, and returning the updated state. */
void allocate_level_objects(uint8_t level_flags, uint32_t *p_object_index, uint32_t *p_object_type, uint32_t *p_count, uint32_t *p_unused_value, uint32_t *p_unused_data, uint32_t *p_level_data, uint32_t *p_level_data_ptr)
{
	uint32_t object_index = *p_object_index;
	uint32_t object_type = *p_object_type;
	uint16_t count = (uint16_t)*p_count;
	uint32_t unused_value = *p_unused_value;
	uint32_t unused_data = *p_unused_data;
	uint32_t level_data = *p_level_data;
	uint32_t level_data_ptr = *p_level_data_ptr;
	uint8_t d7 = 0;
	uint16_t d7_2 = 0;
	uint32_t a2 = 0, a4 = 0, a6 = 0, d7_3 = 0;
	uint32_t stack = 0;
	uint8_t t1 = 0, t36 = 0;
	uint16_t t35 = 0, t70 = 0;
	uint32_t t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0, t20 = 0, t21 = 0, t22 = 0, t23 = 0, t24 = 0, t25 = 0, t26 = 0, t27 = 0, t28 = 0, t29 = 0, t30 = 0, t31 = 0, t32 = 0, t33 = 0, t34 = 0, t37 = 0, t38 = 0, t39 = 0, t40 = 0, t41 = 0, t42 = 0, t43 = 0, t44 = 0, t45 = 0, t46 = 0, t47 = 0, t48 = 0, t49 = 0, t50 = 0, t51 = 0, t52 = 0, t53 = 0, t54 = 0, t55 = 0, t56 = 0, t57 = 0, t58 = 0, t59 = 0, t60 = 0, t61 = 0, t62 = 0, t63 = 0, t64 = 0, t65 = 0, t66 = 0, t67 = 0, t68 = 0, t69 = 0;

	if ((level_flags & 0x80u) != 0u)
	{
		level_data = IN_PAGE(level_data, level_flags);
		level_data = LINKED(level_data, level_data & 0xFu);
		level_data = LINKED(level_data, (uint16_t)(level_data << 3));
		a4 = rom_013FB8[(uint16_t)level_data / 4u] - 0x80u;
		stack = object_slots[(uint16_t)level_data / 4u] - 0x80u;
		if (unk_104308 != 0u)
		{
			level_data_ptr += 2u;
			*p_level_data = level_data;
			*p_level_data_ptr = level_data_ptr;
			return;
		}
		object_index = (uint16_t)(int8_t)r67;
		a6 = 0x15128u + (int16_t)object_index;
		object_index = (object_index << 16) | (object_index >> 16) | (uint16_t)r70;
		r67 = object_index;
		object_type = DATA8(a6);
		r70 = object_type;
		d7 = (uint8_t)object_type;
		for (;;)
		{
			if ((mem_read8(a4 + 2u) & 1u) != 0u)
				d7 = (uint8_t)object_type;
			else
			{
				t1 = d7;
				d7 = (uint8_t)(t1 - 1u);
				if (t1 == 1u)
					break;
			}
			a4 -= 0x80u;
			if (stack < a4)
				continue;
			level_data = (object_index << 16) | (object_index >> 16);
			if ((uint16_t)level_data != 0x1Du && (uint16_t)level_data != 0x2Cu && (uint16_t)level_data != 0xFFBFu && (uint16_t)level_data != 0xFFB5u)
			{
				level_data_ptr += 2u;
				*p_object_index = object_index;
				*p_object_type = object_type;
				*p_level_data = level_data;
				*p_level_data_ptr = level_data_ptr;
				return;
			}
			a4 = rom_013FB8[(level_flags & 0xFu) * 2u] - 0x80u;
			a6 = a4;
			do
			{
				mem_write16(a6 + 2u, 0u);
				mem_write16(a6, 0u);
				mem_write16(a6 + 6u, 0u);
				mem_write16(a6 + 4u, 0u);
				mem_write16(a6 + 0x62u, 0u);
				mem_write16(a6 + 0x60u, 0u);
				a6 -= 0x80u;
			} while (stack < a6);
			d7 = (uint8_t)object_type;
			continue;
		}
		count = (uint16_t)object_type;
		unused_data = 0u;
		unused_value = 0u;
		a2 = 0u;
		do
		{
			level_data = a2;
			t2 = a4 + 0x80u - 4u;
			mem_write16(t2 + 2u, a2);
			mem_write16(t2, a2 >> 16);
			t3 = t2 - 4u;
			mem_write16(t3 + 2u, level_data);
			mem_write16(t3, level_data >> 16);
			t4 = t3 - 4u;
			mem_write16(t4 + 2u, unused_data);
			mem_write16(t4, unused_data >> 16);
			t5 = t4 - 4u;
			mem_write16(t5 + 2u, unused_value);
			mem_write16(t5, unused_value >> 16);
			t6 = t5 - 4u;
			mem_write16(t6 + 2u, a2);
			mem_write16(t6, a2 >> 16);
			t7 = t6 - 4u;
			mem_write16(t7 + 2u, level_data);
			mem_write16(t7, level_data >> 16);
			t8 = t7 - 4u;
			mem_write16(t8 + 2u, unused_data);
			mem_write16(t8, unused_data >> 16);
			t9 = t8 - 4u;
			mem_write16(t9 + 2u, unused_value);
			mem_write16(t9, unused_value >> 16);
			t10 = t9 - 4u;
			mem_write16(t10 + 2u, a2);
			mem_write16(t10, a2 >> 16);
			t11 = t10 - 4u;
			mem_write16(t11 + 2u, level_data);
			mem_write16(t11, level_data >> 16);
			t12 = t11 - 4u;
			mem_write16(t12 + 2u, unused_data);
			mem_write16(t12, unused_data >> 16);
			t13 = t12 - 4u;
			mem_write16(t13 + 2u, unused_value);
			mem_write16(t13, unused_value >> 16);
			t14 = t13 - 4u;
			mem_write16(t14 + 2u, a2);
			mem_write16(t14, a2 >> 16);
			t15 = t14 - 4u;
			mem_write16(t15 + 2u, level_data);
			mem_write16(t15, level_data >> 16);
			t16 = t15 - 4u;
			mem_write16(t16 + 2u, unused_data);
			mem_write16(t16, unused_data >> 16);
			t17 = t16 - 4u;
			mem_write16(t17 + 2u, unused_value);
			mem_write16(t17, unused_value >> 16);
			t18 = t17 - 4u;
			mem_write16(t18 + 2u, a2);
			mem_write16(t18, a2 >> 16);
			t19 = t18 - 4u;
			mem_write16(t19 + 2u, level_data);
			mem_write16(t19, level_data >> 16);
			t20 = t19 - 4u;
			mem_write16(t20 + 2u, unused_data);
			mem_write16(t20, unused_data >> 16);
			t21 = t20 - 4u;
			mem_write16(t21 + 2u, unused_value);
			mem_write16(t21, unused_value >> 16);
			t22 = t21 - 4u;
			mem_write16(t22 + 2u, a2);
			mem_write16(t22, a2 >> 16);
			t23 = t22 - 4u;
			mem_write16(t23 + 2u, level_data);
			mem_write16(t23, level_data >> 16);
			t24 = t23 - 4u;
			mem_write16(t24 + 2u, unused_data);
			mem_write16(t24, unused_data >> 16);
			t25 = t24 - 4u;
			mem_write16(t25 + 2u, unused_value);
			mem_write16(t25, unused_value >> 16);
			t26 = t25 - 4u;
			mem_write16(t26 + 2u, a2);
			mem_write16(t26, a2 >> 16);
			t27 = t26 - 4u;
			mem_write16(t27 + 2u, level_data);
			mem_write16(t27, level_data >> 16);
			t28 = t27 - 4u;
			mem_write16(t28 + 2u, unused_data);
			mem_write16(t28, unused_data >> 16);
			t29 = t28 - 4u;
			mem_write16(t29 + 2u, unused_value);
			mem_write16(t29, unused_value >> 16);
			t30 = t29 - 4u;
			mem_write16(t30 + 2u, a2);
			mem_write16(t30, a2 >> 16);
			t31 = t30 - 4u;
			mem_write16(t31 + 2u, level_data);
			mem_write16(t31, level_data >> 16);
			t32 = t31 - 4u;
			mem_write16(t32 + 2u, unused_data);
			mem_write16(t32, unused_data >> 16);
			t33 = t32 - 4u;
			mem_write16(t33 + 2u, unused_value);
			mem_write16(t33, unused_value >> 16);
			mem_write8(a4 + 2u, 1u);
			mem_write16(a4 + 0x22u, object_index);
			object_index = (object_index << 16) | (object_index >> 16);
			mem_write8(a4 + 0x20u, object_index);
			object_index = (object_index << 16) | (object_index >> 16);
			r67 = object_index;
			mem_write8(a4 + 0x21u, object_type);
			if ((uint8_t)count == object_type)
			{
				a6 = unk_105CA0_ADDRESS;
				d7_2 = level_flags & 0x70u;
				d7_2 = d7_2 >> 4;
				mem_write8(a4 + 0x2Cu, (uint8_t)d7_2);
				if (unk_105CA0(d7_2) != 0xFFu)
				{
					t34 = a6 + d7_2;
					mem_write8(t34, mem_read8(t34) + 1u);
				}
				mem_write8(a4 + 3u, unk_105841 & 0x40u);
				d7_3 = (uint16_t)((uint32_t)mem_read8(level_data_ptr) << 8);
				level_data_ptr++;
				d7_3 = (uint16_t)((uint32_t)(int8_t)((d7_3 | mem_read8(level_data_ptr)) >> 6) << 1) & 0xFFFCu;
				mem_write32(a4 + 0x50u, ((d7_3 << 16) | (d7_3 >> 16)) + unk_105844);
				level_data = (uint16_t)((uint32_t)(int8_t)((uint32_t)mem_read8(level_data_ptr) << 1) << 1);
				level_data = ((level_data << 16) | (level_data >> 16)) + unk_105848;
				mem_write32(a4 + 0x54u, level_data);
				level_data_ptr++;
			}
			t35 = count;
			count = (uint16_t)(t35 - 1u);
			a4 += 0x80u;
		} while (t35 != 1u);
		r50 = a2;
		r74 = count;
		r79 = unused_value;
		r82 = unused_data;
		r84 = unused_data;
		*p_object_index = object_index;
		*p_object_type = object_type;
		*p_count = (*p_count & 0xFFFF0000u) | count;
		*p_unused_value = unused_value;
		*p_unused_data = unused_data;
		*p_level_data = level_data;
		*p_level_data_ptr = level_data_ptr;
		return;
	}
	level_data = IN_PAGE(level_data, level_flags);
	level_data = LINKED(level_data, level_data & 0xFu);
	level_data = LINKED(level_data, (uint16_t)(level_data << 3));
	a4 = object_slots[(uint16_t)level_data / 4u];
	stack = rom_013FB8[(uint16_t)level_data / 4u];
	if (unk_104308 != 0u)
	{
		level_data_ptr += 2u;
		*p_level_data = level_data;
		*p_level_data_ptr = level_data_ptr;
		return;
	}
	object_index = (uint16_t)(int8_t)r67;
	a6 = 0x15128u + (int16_t)object_index;
	object_index = (object_index << 16) | (object_index >> 16) | (uint16_t)r70;
	r67 = object_index;
	object_type = DATA8(a6);
	r70 = object_type;
	d7 = (uint8_t)object_type;
	for (;;)
	{
		if ((mem_read8(a4 + 2u) & 1u) != 0u)
			d7 = (uint8_t)object_type;
		else
		{
			t36 = d7;
			d7 = (uint8_t)(t36 - 1u);
			if (t36 == 1u)
				break;
		}
		a4 += 0x80u;
		if (a4 < stack)
			continue;
		level_data = (object_index << 16) | (object_index >> 16);
		if ((uint16_t)level_data != 0x1Du && (uint16_t)level_data != 0x2Cu && (uint16_t)level_data != 0xFFBFu && (uint16_t)level_data != 0xFFB5u)
		{
			level_data_ptr += 2u;
			*p_object_index = object_index;
			*p_object_type = object_type;
			*p_level_data = level_data;
			*p_level_data_ptr = level_data_ptr;
			return;
		}
		a4 = object_slots[(level_flags & 0xFu) * 2u];
		a6 = a4;
		do
		{
			mem_write16(a6 + 2u, 0u);
			mem_write16(a6, 0u);
			mem_write16(a6 + 6u, 0u);
			mem_write16(a6 + 4u, 0u);
			mem_write16(a6 + 0x62u, 0u);
			mem_write16(a6 + 0x60u, 0u);
			a6 += 0x80u;
		} while (a6 < stack);
		d7 = (uint8_t)object_type;
		continue;
	}
	count = (uint16_t)(object_type - 1u);
	unused_data = 0u;
	unused_value = 0u;
	a2 = 0u;
	do
	{
		level_data = a2;
		t37 = a4 + 0x80u - 4u;
		mem_write16(t37 + 2u, a2);
		mem_write16(t37, a2 >> 16);
		t38 = t37 - 4u;
		mem_write16(t38 + 2u, level_data);
		mem_write16(t38, level_data >> 16);
		t39 = t38 - 4u;
		mem_write16(t39 + 2u, unused_data);
		mem_write16(t39, unused_data >> 16);
		t40 = t39 - 4u;
		mem_write16(t40 + 2u, unused_value);
		mem_write16(t40, unused_value >> 16);
		t41 = t40 - 4u;
		mem_write16(t41 + 2u, a2);
		mem_write16(t41, a2 >> 16);
		t42 = t41 - 4u;
		mem_write16(t42 + 2u, level_data);
		mem_write16(t42, level_data >> 16);
		t43 = t42 - 4u;
		mem_write16(t43 + 2u, unused_data);
		mem_write16(t43, unused_data >> 16);
		t44 = t43 - 4u;
		mem_write16(t44 + 2u, unused_value);
		mem_write16(t44, unused_value >> 16);
		t45 = t44 - 4u;
		mem_write16(t45 + 2u, a2);
		mem_write16(t45, a2 >> 16);
		t46 = t45 - 4u;
		mem_write16(t46 + 2u, level_data);
		mem_write16(t46, level_data >> 16);
		t47 = t46 - 4u;
		mem_write16(t47 + 2u, unused_data);
		mem_write16(t47, unused_data >> 16);
		t48 = t47 - 4u;
		mem_write16(t48 + 2u, unused_value);
		mem_write16(t48, unused_value >> 16);
		t49 = t48 - 4u;
		mem_write16(t49 + 2u, a2);
		mem_write16(t49, a2 >> 16);
		t50 = t49 - 4u;
		mem_write16(t50 + 2u, level_data);
		mem_write16(t50, level_data >> 16);
		t51 = t50 - 4u;
		mem_write16(t51 + 2u, unused_data);
		mem_write16(t51, unused_data >> 16);
		t52 = t51 - 4u;
		mem_write16(t52 + 2u, unused_value);
		mem_write16(t52, unused_value >> 16);
		t53 = t52 - 4u;
		mem_write16(t53 + 2u, a2);
		mem_write16(t53, a2 >> 16);
		t54 = t53 - 4u;
		mem_write16(t54 + 2u, level_data);
		mem_write16(t54, level_data >> 16);
		t55 = t54 - 4u;
		mem_write16(t55 + 2u, unused_data);
		mem_write16(t55, unused_data >> 16);
		t56 = t55 - 4u;
		mem_write16(t56 + 2u, unused_value);
		mem_write16(t56, unused_value >> 16);
		t57 = t56 - 4u;
		mem_write16(t57 + 2u, a2);
		mem_write16(t57, a2 >> 16);
		t58 = t57 - 4u;
		mem_write16(t58 + 2u, level_data);
		mem_write16(t58, level_data >> 16);
		t59 = t58 - 4u;
		mem_write16(t59 + 2u, unused_data);
		mem_write16(t59, unused_data >> 16);
		t60 = t59 - 4u;
		mem_write16(t60 + 2u, unused_value);
		mem_write16(t60, unused_value >> 16);
		t61 = t60 - 4u;
		mem_write16(t61 + 2u, a2);
		mem_write16(t61, a2 >> 16);
		t62 = t61 - 4u;
		mem_write16(t62 + 2u, level_data);
		mem_write16(t62, level_data >> 16);
		t63 = t62 - 4u;
		mem_write16(t63 + 2u, unused_data);
		mem_write16(t63, unused_data >> 16);
		t64 = t63 - 4u;
		mem_write16(t64 + 2u, unused_value);
		mem_write16(t64, unused_value >> 16);
		t65 = t64 - 4u;
		mem_write16(t65 + 2u, a2);
		mem_write16(t65, a2 >> 16);
		t66 = t65 - 4u;
		mem_write16(t66 + 2u, level_data);
		mem_write16(t66, level_data >> 16);
		t67 = t66 - 4u;
		mem_write16(t67 + 2u, unused_data);
		mem_write16(t67, unused_data >> 16);
		t68 = t67 - 4u;
		mem_write16(t68 + 2u, unused_value);
		mem_write16(t68, unused_value >> 16);
		mem_write8(a4 + 2u, 1u);
		mem_write16(a4 + 0x22u, object_index);
		object_index = (object_index << 16) | (object_index >> 16);
		mem_write8(a4 + 0x20u, object_index);
		object_index = (object_index << 16) | (object_index >> 16);
		r67 = object_index;
		mem_write8(a4 + 0x21u, object_type);
		if ((uint8_t)count == 0u)
		{
			a6 = unk_105CA0_ADDRESS;
			d7_2 = level_flags & 0x70u;
			d7_2 = d7_2 >> 4;
			mem_write8(a4 + 0x2Cu, (uint8_t)d7_2);
			if (unk_105CA0(d7_2) != 0xFFu)
			{
				t69 = a6 + d7_2;
				mem_write8(t69, mem_read8(t69) + 1u);
			}
			mem_write8(a4 + 3u, unk_105841 & 0x40u);
			d7_3 = (uint16_t)((uint32_t)mem_read8(level_data_ptr) << 8);
			level_data_ptr++;
			d7_3 = (uint16_t)((uint32_t)(int8_t)((d7_3 | mem_read8(level_data_ptr)) >> 6) << 1) & 0xFFFCu;
			mem_write32(a4 + 0x50u, ((d7_3 << 16) | (d7_3 >> 16)) + unk_105844);
			level_data = (uint16_t)((uint32_t)(int8_t)((uint32_t)mem_read8(level_data_ptr) << 1) << 1);
			level_data = ((level_data << 16) | (level_data >> 16)) + unk_105848;
			mem_write32(a4 + 0x54u, level_data);
			level_data_ptr++;
		}
		t70 = count - 1u;
		count = t70;
		a4 -= 0x80u;
	} while (t70 != 0xFFFFu);
	r50 = a2;
	r74 = count;
	r79 = unused_value;
	r82 = unused_data;
	r84 = unused_data;
	*p_object_index = object_index;
	*p_object_type = object_type;
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_unused_value = unused_value;
	*p_unused_data = unused_data;
	*p_level_data = level_data;
	*p_level_data_ptr = level_data_ptr;
}

/* Reads the header fields of a level's object block from the level data and calls allocate_level_objects
   to fill the object slots. */
void read_level_object_block_header(uint32_t *p_object_index, uint32_t *p_level_flags, uint32_t *p_count, uint32_t *p_unused_data, uint32_t *p_unused_value, uint32_t *p_level_data_ptr)
{
	uint32_t level_flags = *p_level_flags;
	uint32_t count = *p_count;
	uint32_t level_data_ptr = *p_level_data_ptr;
	uint8_t level_flags_2 = 0;
	uint32_t ignored = 0;

	unk_105844 = (unk_105844 & 0xFFFFu) | ((mem_read16(level_data_ptr) & 0xFFFFu) << 16u);
	unk_105844 &= 0xFFFF0000u;
	level_data_ptr += 2u;
	unk_105848 = (unk_105848 & 0xFFFFu) | ((mem_read16(level_data_ptr) & 0xFFFFu) << 16u);
	unk_105848 &= 0xFFFF0000u;
	level_data_ptr += 2u;
	unk_105841 = mem_read8(level_data_ptr);
	level_data_ptr++;
	level_flags_2 = mem_read8(level_data_ptr);
	level_data_ptr++;
	r67 = (r67 & ~0xFFu) | mem_read8(level_data_ptr);
	level_data_ptr++;
	level_flags = (level_flags & ~0xFFu) | mem_read8(level_data_ptr);
	level_data_ptr++;
	level_flags = (level_flags & ~0xFFFFu) | (uint16_t)(level_flags << 8) | mem_read8(level_data_ptr);
	level_flags = (level_flags & ~0xFFFFu) | (uint16_t)((int16_t)level_flags >> 6);
	r70 = (level_flags & ~0xFFu) | (level_flags & 0xFFu);
	allocate_level_objects(level_flags_2, p_object_index, &level_flags, &count, p_unused_data, p_unused_value, &ignored, &level_data_ptr);
	*p_level_flags = level_flags;
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
	*p_level_data_ptr = level_data_ptr;
}

/* Resets a stage object counter to zero and copies a stage value into the adjacent counter. */
void reset_stage_object_counters(void)
{
	unk_104314 = 0u;
	unk_104326 = unk_106032;
}

/* Increments the spawn timer and triggers timed enemy waves by reading level object block headers at
   fixed timer thresholds. */
void process_timed_spawns(uint32_t *p_level_data_ptr, uint32_t *p_level_flags, uint32_t *p_count, uint32_t *p_spawn_timer, uint32_t *p_spawn_flags, uint32_t *p_spawn_table_ptr)
{
	uint32_t count = *p_count;
	uint32_t spawn_timer = *p_spawn_timer;
	uint32_t spawn_flags = *p_spawn_flags;
	uint32_t spawn_table_ptr = *p_spawn_table_ptr;
	uint16_t d7 = 0;

	d7 = unk_106032;
	spawn_flags = (spawn_flags & ~0xFFFFu) | unk_104326;
	r82 = spawn_flags;
	spawn_timer = (spawn_timer & ~0xFFFFu) | unk_104314;
	r79 = spawn_timer;
	unk_104326 = d7;
	unk_104314 = 0u;
	if (d7 == (uint16_t)spawn_flags && area_bytes_012fbc[unk_104300] != 0u && unk_104007 == 0u && unk_104318 == 0u)
	{
		spawn_timer = (spawn_timer & ~0xFFFFu) | (uint16_t)(spawn_timer + 1u);
		r79 = spawn_timer;
		unk_104314 = spawn_timer;
		if (unk_10432B != 0u || unk_1060AD != 0u)
		{
			if ((uint16_t)spawn_timer >= 0x3840u)
			{
				spawn_table_ptr = timed_spawn_016214_ADDRESS;
				read_level_object_block_header(p_level_data_ptr, p_level_flags, &count, &spawn_timer, &spawn_flags, &spawn_table_ptr);
				unk_104314 = 0u;
			}
		}
		else if ((uint16_t)spawn_timer == 0x384u)
		{
			spawn_table_ptr = timed_spawn_0161ec_ADDRESS;
			read_level_object_block_header(p_level_data_ptr, p_level_flags, &count, &spawn_timer, &spawn_flags, &spawn_table_ptr);
		}
		else if ((uint16_t)spawn_timer == 0x708u)
		{
			spawn_table_ptr = timed_spawn_0161f6_ADDRESS;
			read_level_object_block_header(p_level_data_ptr, p_level_flags, &count, &spawn_timer, &spawn_flags, &spawn_table_ptr);
		}
		else if ((uint16_t)spawn_timer == 0xA8Cu)
		{
			spawn_table_ptr = timed_spawn_016200_ADDRESS;
			read_level_object_block_header(p_level_data_ptr, p_level_flags, &count, &spawn_timer, &spawn_flags, &spawn_table_ptr);
		}
		else if ((uint16_t)spawn_timer >= 0xE10u)
		{
			spawn_table_ptr = timed_spawn_01620a_ADDRESS;
			read_level_object_block_header(p_level_data_ptr, p_level_flags, &count, &spawn_timer, &spawn_flags, &spawn_table_ptr);
			unk_104314 = 0u;
		}
	}
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
	*p_spawn_timer = spawn_timer;
	*p_spawn_flags = spawn_flags;
	*p_spawn_table_ptr = spawn_table_ptr;
}

/* Writes a protection command word to the protection device register. */
void write_protection_word(void)
{
	io_write32(PROTECTION_1C0800, 0xC6012FDEu);
}

/* Runs the object's script step loop, reading each command from the wave data and dispatching it to the
   matching handler until the loop ends. */
void dispatch_object_step(uint32_t *p_speed_x, uint32_t *p_return_value, uint32_t *p_extra_value, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_speeds, uint32_t *p_wave_data, uint32_t *p_object, uint32_t *p_tile_pointer)
{
	uint32_t wave_data = *p_wave_data;
	uint32_t object = *p_object;
	uint32_t a2 = 0, a6 = 0, d7 = 0;
	uint32_t jump_target = 0;

	io_write8(object + 0x1Bu, io_read8(object + 0x1Bu) & 0xFu);
	do
	{
		unk_105804 = 0u;
		if (io_read16(object + 2u) == 0u || io_read16(object + 0x22u) == 0u)
			break;
		a6 = DATA32(0x1B826u + (int16_t)((uint32_t)io_read16(object + 0x22u) << 2));
		d7 = mem_read16(a6 + 4u + (int16_t)((uint32_t)(int8_t)io_read8(object + 0x71u) << 1));
		if ((int16_t)d7 < 0)
			break;
		a2 = mem_read32(a6) + (int16_t)d7;
		r50 = a2 + 4u;
		jump_target = mem_read32(a2);
		switch (jump_target)
		{
		case run_rider_direction_handler_ADDRESS:
			run_rider_direction_handler(object, p_speed_x, p_speed_y, p_speed_z, p_speeds, &wave_data, p_tile_pointer);
			break;
		case run_box_message_frame_ADDRESS:
			run_box_message_frame(object, p_speed_x, p_speed_y, p_speed_z, p_speeds, &wave_data, p_tile_pointer);
			break;
		case rider_run_box_handler_ADDRESS:
			rider_run_box_handler(object, p_speed_x, p_speed_y, p_speed_z, p_speeds, &wave_data, p_tile_pointer);
			break;
		case run_group_part_type_b_handler_ADDRESS:
			run_group_part_type_b_handler(object, p_speed_x, p_speed_y, p_speed_z, p_speeds, &wave_data, p_tile_pointer);
			break;
		case dispatch_boss_step_state_ADDRESS:
			dispatch_boss_step_state(object, p_speed_x, p_speed_y, p_speed_z, p_speeds, &wave_data, p_tile_pointer);
			break;
		case dispatch_object_script_step_ADDRESS:
			dispatch_object_script_step(p_speed_x, p_return_value, p_extra_value, p_speed_y, p_speed_z, p_speeds, &wave_data, &object, p_tile_pointer);
			break;
		case dispatch_enemy_step_state_ADDRESS:
			dispatch_enemy_step_state(object, p_speed_x, p_speed_y, p_speed_z, p_speeds, &wave_data, p_tile_pointer);
			break;
		case dispatch_enemy_combat_action_ADDRESS:
			dispatch_enemy_combat_action(*p_speed_y, object, p_speed_z, p_speeds, &wave_data, p_tile_pointer);
			break;
		case enemy_spawn_check_ADDRESS:
			wave_data = enemy_spawn_check(wave_data, object);
			break;
		case update_enemy_horse_state_ADDRESS:
			update_enemy_horse_state(object);
			break;
		case clear_enemy_slot_table_ADDRESS:
			clear_enemy_slot_table(object);
			break;
		case spawn_enemy_type_0x1c_ADDRESS:
			wave_data = spawn_enemy_type_0x1c(wave_data, object);
			break;
		case spawn_enemy_type_0x1b_ADDRESS:
			wave_data = spawn_enemy_type_0x1b(wave_data, object);
			break;
		case spawn_enemy_horse_ADDRESS:
			spawn_enemy_horse(object);
			break;
		case advance_enemy_sprite_slot_ADDRESS:
			advance_enemy_sprite_slot(object);
			break;
		case set_enemy_speed_ADDRESS:
			set_enemy_speed(object);
			break;
		case update_dying_enemy_fall_ADDRESS:
			update_dying_enemy_fall(object, p_speed_x, p_speed_y, p_speed_z, p_speeds, &wave_data, p_tile_pointer);
			break;
		case update_enemy_death_or_move_ADDRESS:
			update_enemy_death_or_move(object, p_speed_x, p_speed_y, p_speed_z, p_speeds, &wave_data, p_tile_pointer);
			break;
		case update_enemy_death_timer_ADDRESS:
			update_enemy_death_timer(object);
			break;
		case init_enemy_spawn_object_ADDRESS:
			init_enemy_spawn_object(object);
			break;
		case update_enemy_spawn_direction_ADDRESS:
			update_enemy_spawn_direction(object);
			break;
		case update_stream_position_ADDRESS:
			update_stream_position(object);
			break;
		case set_object_state_four_ADDRESS:
			set_object_state_four(object);
			break;
		case tick_wave_timer_and_load_ADDRESS:
			tick_wave_timer_and_load(object, p_speed_x, p_return_value, p_extra_value, p_speed_y, p_speeds, &wave_data, p_tile_pointer);
			break;
		case advance_wave_command_ADDRESS:
			advance_wave_command(object, p_speed_x, p_return_value, p_extra_value, p_speed_y, p_speeds, &wave_data, p_tile_pointer);
			break;
		case parse_delayed_wave_command_ADDRESS:
			parse_delayed_wave_command(object, p_speed_x, p_return_value, p_extra_value, p_speed_y, p_speeds, &wave_data, p_tile_pointer);
			break;
		case advance_frame_if_running_ADDRESS:
			advance_frame_if_running(object);
			break;
		case initialise_wave_from_enemy_ADDRESS:
			initialise_wave_from_enemy(object, p_speed_x, p_speed_y, p_speed_z, p_speeds, &wave_data, p_tile_pointer);
			break;
		case clear_bit_four_advance_frame_ADDRESS:
			clear_bit_four_advance_frame(object);
			break;
		case count_down_frame_delay_ADDRESS:
			count_down_frame_delay(object);
			break;
		case check_flags_advance_frame_ADDRESS:
			check_flags_advance_frame(object);
			break;
		case set_offsets_to_value_ADDRESS:
			*p_return_value = set_offsets_to_value(object);
			break;
		case check_collision_flag_ADDRESS:
			check_collision_flag(object);
			break;
		case check_scroll_range_ADDRESS:
			check_scroll_range(object, p_speeds, &wave_data);
			break;
		case spawn_random_projectile_ADDRESS:
			wave_data = spawn_random_projectile(wave_data, d7, object);
			break;
		case tick_wave_facing_ADDRESS:
			tick_wave_facing(object, p_speed_y, p_speed_z, p_speeds, &wave_data);
			break;
		case advance_enemy_timer_ADDRESS:
			advance_enemy_timer(object);
			break;
		case set_object_flag_and_step_timer_ADDRESS:
			set_object_flag_and_step_timer(object);
			break;
		case advance_object_timer_ADDRESS:
			advance_object_timer(object);
			break;
		case count_down_object_repeat_timer_ADDRESS:
			count_down_object_repeat_timer(object);
			break;
		case dispatch_rider_state_machine_ADDRESS:
			dispatch_rider_state_machine(object, p_speed_x, p_return_value, p_speed_y, p_speed_z, p_speeds, &wave_data);
			break;
		case dispatch_object_state_machine_ADDRESS:
			dispatch_object_state_machine(object, p_speed_x, p_speed_y, p_speed_z, p_speeds, &wave_data, p_tile_pointer);
			break;
		case enemy_init_from_data_ADDRESS:
			enemy_init_from_data(object, p_speed_x, &wave_data);
			break;
		case dispatch_rider_phase_ADDRESS:
			dispatch_rider_phase(object, p_speed_x, p_return_value, p_speed_y, p_speed_z, p_speeds, &wave_data);
			break;
		case update_rider_main_state_ADDRESS:
			update_rider_main_state(object, p_speed_x, p_return_value, p_extra_value, p_speed_y, p_speed_z, p_speeds, &wave_data, p_tile_pointer);
			break;
		case dispatch_hit_effect_state_ADDRESS:
			dispatch_hit_effect_state(object, p_speed_x, p_speed_y, p_speed_z, p_speeds, &wave_data, p_tile_pointer);
			break;
		case advance_object_data_pointer_ADDRESS:
			advance_object_data_pointer(object);
			break;
		case init_object_sprite_group_ADDRESS:
			wave_data = init_object_sprite_group(object);
			break;
		case setup_enemy_group_ADDRESS:
			wave_data = setup_enemy_group(object);
			break;
		case spawn_group_from_data_ADDRESS:
			spawn_group_from_data(d7, object, p_speed_y, &wave_data);
			break;
		case check_group_x_bounds_ADDRESS:
			wave_data = check_group_x_bounds(wave_data, object);
			break;
		case check_group_x_and_advance_ADDRESS:
			wave_data = check_group_x_and_advance(wave_data, object);
			break;
		case update_group_sprite_speeds_ADDRESS:
			update_group_sprite_speeds(object, p_speed_x, p_speed_y, p_speed_z, p_speeds, &wave_data);
			break;
		case group_check_member_flag_ADDRESS:
			group_check_member_flag(object);
			break;
		case spawn_group_facing_player_ADDRESS:
			spawn_group_facing_player(object, p_speeds, &wave_data);
			break;
		case clear_group_member_flags_ADDRESS:
			clear_group_member_flags(object);
			break;
		case group_check_member_flag_no_advance_ADDRESS:
			group_check_member_flag_no_advance(object);
			break;
		case set_object_state_and_delay_ADDRESS:
			set_object_state_and_delay(object);
			break;
		case set_object_script_flag_ADDRESS:
			set_object_script_flag(object);
			break;
		case clear_object_flag_with_delay_ADDRESS:
			clear_object_flag_with_delay(object);
			break;
		case clear_flag_advance_script_ADDRESS:
			clear_flag_advance_script(object);
			break;
		case stagger_group_spacing_ADDRESS:
			stagger_group_spacing(object, p_speeds, &wave_data);
			break;
		case load_delay_and_count_down_ADDRESS:
			load_delay_and_count_down(object);
			break;
		case update_sprite_direction_frame_ADDRESS:
			update_sprite_direction_frame(object, p_speeds, &wave_data);
			break;
		case dispatch_rider_physics_state_ADDRESS:
			dispatch_rider_physics_state(object, p_speed_x, p_speed_y, p_speed_z, p_speeds, &wave_data, p_tile_pointer);
			break;
		case route_rider_collision_state_ADDRESS:
			route_rider_collision_state(object, p_speed_x, p_speed_y, p_speed_z, p_speeds, &wave_data, p_tile_pointer);
			break;
		case dispatch_enemy_action_state_ADDRESS:
			dispatch_enemy_action_state(object, p_speed_x, p_speed_y, p_speed_z, p_speeds, &wave_data, p_tile_pointer);
			break;
		case dispatch_rider_state_collision_ADDRESS:
			dispatch_rider_state_collision(object, p_speed_x, p_speed_y, p_speed_z, p_speeds, &wave_data, p_tile_pointer);
			break;
		}
	} while ((unk_105804 & 1u) != 0u);
	*p_wave_data = wave_data;
	*p_object = object;
}

/* Reads the object's frame data and applies it to its fields, then loops over the frames calling the
   frame routine until the frame runs out or the loop ends. */
void apply_object_frame(uint32_t *p_flags, uint32_t *p_value, uint32_t *p_extra, uint32_t *p_extra_two, uint32_t *p_extra_three, uint32_t *p_extra_four, uint32_t *p_extra_five, uint32_t *p_object, uint32_t *p_data, uint32_t *p_frame_object, uint32_t *p_extra_six, uint32_t *p_extra_seven)
{
	uint32_t object = *p_object;
	uint32_t d7 = 0, left_caller = 0;
	uint16_t t2 = 0;
	uint32_t t1 = 0;

	memory_sp = memory_sp - 4u;
	if (io_read8(object + 2u) == 0u)
		memory_sp = memory_sp + 4u;
	else
	{
		t1 = io_read32(object + 0x4Cu);
		d7 = t1;
		if (t1 == 0u)
			memory_sp = memory_sp + 4u;
		else
		{
			*p_data = mem_read32(d7 + (uint16_t)((uint32_t)io_read8(object + 0x13u) << 2));
			r51 = *p_data;
			*p_flags = (*p_flags & ~0xFFu) | io_read8(object + 0x16u);
			io_write8(object + 0x1Bu, io_read8(object + 0x1Bu) & ~0xFu);
			*p_value = io_read8(object + 0x21u);
			r67 = (uint16_t)(*p_value - 1u);
			*p_frame_object = object;
			for (;;)
			{
				left_caller = 0u;
				run_stage_script(p_flags, p_value, p_extra, p_extra_two, p_extra_three, p_extra_four, p_extra_five, &object, p_data, p_frame_object, p_extra_six, p_extra_seven, &left_caller);
				if (left_caller != 0u)
					break;
				t2 = r67 - 1u;
				r67 = t2;
				*p_frame_object += 0x80u;
				if (t2 == 0xFFFFu)
				{
					memory_sp = memory_sp + 4u;
					break;
				}
			}
		}
	}
	*p_object = object;
}

/* Runs a stage script, parsing frames from the level data, dispatching stream handlers by address, and
   saving or restoring CPU context for nested calls. */
void run_stage_script(uint32_t *p_saved_d0, uint32_t *p_saved_d1, uint32_t *p_saved_d2, uint32_t *p_saved_d3, uint32_t *p_saved_d4, uint32_t *p_saved_d5, uint32_t *p_saved_d6, uint32_t *p_object, uint32_t *p_saved_a3, uint32_t *p_layer, uint32_t *p_stream_pointer, uint32_t *p_saved_a6, uint32_t *p_left_caller)
{
	uint32_t saved_d0 = *p_saved_d0;
	uint32_t saved_d1 = *p_saved_d1;
	uint32_t saved_d2 = *p_saved_d2;
	uint32_t saved_d3 = *p_saved_d3;
	uint32_t saved_d4 = *p_saved_d4;
	uint32_t object = *p_object;
	uint32_t saved_a3 = *p_saved_a3;
	uint32_t layer = *p_layer;
	uint32_t saved_a6 = *p_saved_a6;
	uint32_t left_caller = *p_left_caller;
	uint8_t t3 = 0;
	uint32_t t1 = 0, t2 = 0, jump_target = 0;

	memory_sp = memory_sp - 4u;
	if ((saved_d0 & 8u) == 0u)
	{
		io_write8(object + 0x16u, io_read8(object + 0x16u) | 8u);
		t1 = (saved_a3 & ~0xFFFFu) | (r51 & 0xFFFFu);
		saved_a3 = ((saved_a3 & ~0xFFFFu) | (r51 & 0xFFFFu)) + 2u;
		r51 = saved_a3;
		if ((int16_t)mem_read16(t1) >= 0)
		{
			io_write8(layer + 0x16u, 8u);
			saved_a3 -= 2u;
			t2 = saved_a3;
			saved_a3 += 4u;
			r51 = saved_a3;
			io_write32(layer + 0x1Cu, mem_read32(t2) & 0xFFFFFFu);
			io_write8(layer + 0x17u, 1u);
		}
	}
	if ((io_read8(layer + 0x16u) & 4u) != 0u || io_read8(layer + 0x17u) == 0u)
	{
		if ((io_read8(layer + 0x16u) & 3u) == 0u)
			memory_sp = memory_sp + 4u;
		else
		{
			memory_sp = memory_sp + 4u;
			parse_stage_object_frame(object, layer, &saved_d3, p_saved_d5, p_saved_d6, p_stream_pointer, &saved_a6);
		}
	}
	else
	{
		t3 = io_read8(layer + 0x17u);
		io_write8(layer + 0x17u, t3 - 1u);
		if (t3 != 1u)
		{
			if ((io_read8(layer + 0x16u) & 3u) == 0u)
				memory_sp = memory_sp + 4u;
			else
			{
				memory_sp = memory_sp + 4u;
				parse_stage_object_frame(object, layer, &saved_d3, p_saved_d5, p_saved_d6, p_stream_pointer, &saved_a6);
			}
		}
		else
		{
			saved_a6 = io_read32(layer + 0x1Cu);
			for (;;)
			{
				saved_d3 = (saved_d3 & ~0xFFu) | mem_read8(saved_a6);
				saved_a6++;
				saved_d2 = (saved_d2 & ~0xFFu) | mem_read8(saved_a6);
				r70 = (r70 & ~0xFFu) | (saved_d2 & 0xFFu);
				saved_a6++;
				if ((uint8_t)saved_d3 != 0u)
				{
					mem_write8(layer + 0x1Au, saved_d2);
					mem_write8(layer + 0x17u, saved_d3);
					mem_write32(layer + 0x1Cu, saved_a6);
					parse_stage_object_frame(object, layer, &saved_d3, p_saved_d5, p_saved_d6, p_stream_pointer, &saved_a6);
					memory_sp = memory_sp + 4u;
					break;
				}
				mem_write8(object + 0x1Bu, mem_read8(object + 0x1Bu) | (saved_d2 & 7u));
				if ((saved_d2 & 8u) != 0u)
				{
					mem_write8(object + 0x13u, (uint8_t)mem_read16(saved_a6));
					mem_write8(object + 0x16u, 0u);
					memory_sp = memory_sp + 8u;
					saved_a6 += 2u;
					apply_object_frame(&saved_d0, &saved_d1, &saved_d2, &saved_d3, &saved_d4, p_saved_d5, p_saved_d6, &object, &saved_a3, &layer, p_stream_pointer, &saved_a6);
					left_caller = 1u;
					break;
				}
				if ((saved_d2 & 0x10u) != 0u)
				{
					mem_write16(layer + 2u, mem_read16(saved_a6));
					saved_a6 += 2u;
					mem_write8(layer + 6u, mem_read8(saved_a6));
					saved_a6++;
					mem_write8(layer + 7u, mem_read8(saved_a6));
					saved_a6++;
					mem_write8(layer + 0xFu, (uint8_t)mem_read16(saved_a6));
					saved_a6 += 2u;
					if ((mem_read8(layer + 3u) & 0x80u) != 0u)
					{
						mem_write8(layer + 0x65u, mem_read8(saved_a6));
						saved_a6++;
						mem_write8(layer + 0x67u, mem_read8(saved_a6));
						saved_a6++;
					}
					if ((mem_read8(layer + 3u) & 0x40u) != 0u)
					{
						mem_write8(layer + 0x69u, mem_read8(saved_a6));
						saved_a6++;
						mem_write8(layer + 0x6Bu, mem_read8(saved_a6));
						saved_a6++;
					}
					if ((mem_read8(layer + 3u) & 0xC0u) != 0u)
					{
						mem_write16(layer + 0xAu, mem_read16(saved_a6));
						saved_a6 += 2u;
					}
					mem_write16(layer + 0x14u, 0u);
					mem_write8(layer + 0x18u, 0u);
				}
				if ((saved_d2 & 0x20u) != 0u)
				{
					saved_a6 += 4u;
					mem_write32(memory_sp - 0x2Cu, (saved_d0 & ~0xFF00u) | (r65 & 0xFF00u));
					mem_write32(memory_sp - 0x28u, (saved_d1 & ~0xFFFFu) | (r67 & 0xFFFFu));
					mem_write32(memory_sp - 0x24u, (saved_d2 & ~0xFF00u) | (r70 & 0xFF00u));
					mem_write32(memory_sp - 0x20u, (saved_d3 & ~0xFF00u) | (r74 & 0xFF00u));
					mem_write32(memory_sp - 0x1Cu, (saved_d4 & ~0xFFFFu) | (r76 & 0xFFFFu));
					mem_write32(memory_sp - 0x18u, object);
					mem_write32(memory_sp - 0x14u, r49);
					mem_write32(memory_sp - 0x10u, r50);
					mem_write32(memory_sp - 0xCu, (saved_a3 & ~0xFFFFu) | (r51 & 0xFFFFu));
					mem_write32(memory_sp - 8u, layer);
					mem_write32(memory_sp - 4u, *p_stream_pointer);
					left_caller = 0u;
					memory_sp = memory_sp - 0x2Cu;
					jump_target = mem_read32(saved_a6 - 4u);
					switch (jump_target)
					{
					case stream_handler_013652_ADDRESS:
						stream_handler_013652(object);
						break;
					case stream_handler_013668_ADDRESS:
						stream_handler_013668(layer, p_stream_pointer, &saved_a6);
						break;
					case stream_handler_013688_ADDRESS:
						saved_a6 = stream_handler_013688(layer, saved_a6);
						break;
					case stream_handler_013690_ADDRESS:
						saved_a6 = stream_handler_013690(layer, saved_a6);
						break;
					case stream_handler_01369a_ADDRESS:
						stream_handler_01369a(layer);
						break;
					case stream_handler_0136a2_ADDRESS:
						stream_handler_0136a2(layer);
						break;
					case stream_handler_0136aa_ADDRESS:
						stream_handler_0136aa(layer);
						break;
					case stream_handler_0136b2_ADDRESS:
						stream_handler_0136b2(layer);
						break;
					case stream_handler_0136ba_ADDRESS:
						stream_handler_0136ba(layer);
						break;
					case stream_handler_0136c2_ADDRESS:
						stream_handler_0136c2(layer);
						break;
					case stream_handler_0136ca_ADDRESS:
						stream_handler_0136ca(layer);
						break;
					case stream_handler_0136d2_ADDRESS:
						stream_handler_0136d2(layer);
						break;
					case stream_handler_0136da_ADDRESS:
						stream_handler_0136da(layer);
						break;
					case stream_handler_0136e2_ADDRESS:
						saved_a6 = stream_handler_0136e2(object, saved_a6);
						break;
					case stream_handler_0136f4_ADDRESS:
						saved_a6 = stream_handler_0136f4(layer, saved_a6);
						break;
					case stream_handler_013706_ADDRESS:
						stream_handler_013706(p_stream_pointer, &saved_a6);
						break;
					case stream_handler_013714_ADDRESS:
						stream_handler_013714(p_saved_d5, p_stream_pointer, &saved_a6);
						break;
					case stream_handler_01372a_ADDRESS:
						saved_a6 = stream_handler_01372a(layer, saved_a6);
						break;
					case stream_handler_013732_ADDRESS:
						saved_a6 = stream_handler_013732(layer, saved_a6);
						break;
					case stream_handler_01373a_ADDRESS:
						stream_handler_01373a(layer);
						break;
					case stream_handler_013742_ADDRESS:
						stream_handler_013742(layer);
						break;
					case stream_handler_01374a_ADDRESS:
						stream_handler_01374a(object, p_saved_d6, p_stream_pointer, &saved_a6);
						break;
					case stream_handler_0137c4_ADDRESS:
						stream_handler_0137c4(object, p_saved_d6, p_stream_pointer, &saved_a6);
						break;
					case stream_handler_013818_ADDRESS:
						stream_handler_013818(object);
						break;
					case stream_handler_01382e_ADDRESS:
						stream_handler_01382e(&saved_d0, &saved_d1, &saved_d2, &saved_d3, &saved_d4, p_saved_d5, p_saved_d6, &object, &saved_a3, &layer, p_stream_pointer, &saved_a6, &left_caller);
						break;
					case stream_handler_023d3c_ADDRESS:
						stream_handler_023d3c(object, p_saved_d6, p_stream_pointer, &saved_a6);
						break;
					case stream_handler_023db0_ADDRESS:
						stream_handler_023db0(object, layer);
						break;
					case stream_handler_023db4_ADDRESS:
						stream_handler_023db4(layer);
						break;
					case stream_handler_023dba_ADDRESS:
						stream_handler_023dba(layer);
						break;
					case stream_handler_0247fa_ADDRESS:
						stream_handler_0247fa(object, &saved_d0, &saved_d3, &saved_d4, p_saved_d5, p_saved_d6, &saved_a3, &layer, p_stream_pointer);
						break;
					case stream_handler_025a44_ADDRESS:
						stream_handler_025a44(object, layer);
						break;
					case stream_handler_025a4c_ADDRESS:
						stream_handler_025a4c(layer, p_stream_pointer, &saved_a6);
						break;
					case stream_handler_025a5a_ADDRESS:
						stream_handler_025a5a(layer);
						break;
					case stream_handler_0260dc_ADDRESS:
						stream_handler_0260dc(layer);
						break;
					case stream_handler_026908_ADDRESS:
						saved_d0 = stream_handler_026908(saved_d0, object);
						break;
					case stream_handler_028506_ADDRESS:
						saved_d0 = stream_handler_028506(saved_d0, object, layer);
						break;
					case stream_handler_028580_ADDRESS:
						stream_handler_028580(object, layer);
						break;
					case stream_handler_02859a_ADDRESS:
						stream_handler_02859a(object, layer);
						break;
					case stream_handler_028bd0_ADDRESS:
						saved_d0 = stream_handler_028bd0(saved_d0, object);
						break;
					case stream_handler_028bd6_ADDRESS:
						saved_d0 = stream_handler_028bd6(saved_d0, object);
						break;
					case stream_handler_02b314_ADDRESS:
						stream_handler_02b314(object, &saved_d0, &saved_d3, &saved_d4, p_saved_d5, p_saved_d6, &saved_a3, &layer, p_stream_pointer);
						break;
					}
					if (left_caller != 0u)
					{
						left_caller = 0u;
						break;
					}
					saved_d0 = mem_read32(memory_sp);
					r65 = saved_d0;
					saved_d1 = mem_read32(memory_sp + 4u);
					r67 = saved_d1;
					saved_d2 = mem_read32(memory_sp + 8u);
					r70 = saved_d2;
					saved_d3 = mem_read32(memory_sp + 0xCu);
					r74 = saved_d3;
					saved_d4 = mem_read32(memory_sp + 0x10u);
					r76 = saved_d4;
					object = mem_read32(memory_sp + 0x14u);
					r49 = mem_read32(memory_sp + 0x18u);
					r50 = mem_read32(memory_sp + 0x1Cu);
					saved_a3 = mem_read32(memory_sp + 0x20u);
					r51 = saved_a3;
					layer = mem_read32(memory_sp + 0x24u);
					*p_stream_pointer = mem_read32(memory_sp + 0x28u);
					memory_sp = memory_sp + 0x2Cu;
				}
				if ((saved_d2 & 0x40u) == 0u)
				{
					if ((saved_d2 & 0x80u) != 0u)
						mem_write8(layer + 0x16u, mem_read8(layer + 0x16u) | 4u);
					saved_d3 = mem_read8(saved_a6);
					saved_a6++;
					saved_d2 = (saved_d2 & ~0xFFu) | mem_read8(saved_a6);
					r70 = (r70 & ~0xFFu) | (saved_d2 & 0xFFu);
					saved_a6++;
					mem_write8(layer + 0x1Au, saved_d2);
					mem_write8(layer + 0x17u, saved_d3);
					mem_write32(layer + 0x1Cu, saved_a6);
					parse_stage_object_frame(object, layer, &saved_d3, p_saved_d5, p_saved_d6, p_stream_pointer, &saved_a6);
					memory_sp = memory_sp + 4u;
					break;
				}
				saved_a6 = mem_read32(saved_a6);
			}
		}
	}
	*p_saved_d0 = saved_d0;
	*p_saved_d1 = saved_d1;
	*p_saved_d2 = saved_d2;
	*p_saved_d3 = saved_d3;
	*p_saved_d4 = saved_d4;
	*p_object = object;
	*p_saved_a3 = saved_a3;
	*p_layer = layer;
	*p_saved_a6 = saved_a6;
	*p_left_caller = left_caller;
}

/* Parses one frame of a stage object's animation data from the level ROM, setting its direction, speed,
   animation frame, position and hitbox fields, and advances the data pointer. */
void parse_stage_object_frame(uint32_t level_data, uint32_t object, uint32_t *p_frame_offset, uint32_t *p_extra_offset, uint32_t *p_flags, uint32_t *p_next_data, uint32_t *p_last_block)
{
	uint32_t flags = *p_flags;
	uint32_t carry = 0, extend = 0;
	uint8_t d7 = 0;
	uint16_t d0 = 0, d1 = 0, d2 = 0, d4 = 0, d7_2 = 0, extra_offset = 0;
	uint32_t a6 = 0, frame_offset = 0, last_block = 0, next_data = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t6 = 0;
	uint32_t t5 = 0, t7 = 0;

	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~1u);
	next_data = mem_read32(mem_read32(io_read32(level_data + 0x4Cu) - 4u + (int16_t)(0u - ((io_read8(object + 0x16u) & 0x10u) >> 2))) + (uint16_t)((uint32_t)io_read8(object + 0x1Au) << 2));
	t1 = mem_read8(next_data);
	d7 = t1;
	next_data++;
	if ((int8_t)t1 < 0)
		d7 = (uint8_t)(0u - d7);
	io_write8(object + 0x24u, d7);
	io_write8(object + 0x2Eu, mem_read8(next_data));
	t2 = io_read8(object + 0x24u);
	d7 = t2;
	next_data++;
	if (t2 != 0u)
	{
		a6 = direction_steps_ADDRESS + (uint16_t)((uint32_t)d7 << 1);
		d7 = io_read8(object + 0x26u);
		if (io_read8(level_data + 0x2Bu) != 0u)
			d7 = (uint8_t)(0u - d7);
		d7 -= io_read8(object + 0x2Eu);
		t3 = DATA8(a6);
		carry = (uint8_t)(d7 + t3) < d7;
		extend = carry;
		flags = (flags & ~0xFFu) | DATA8(a6 + 1u);
		io_write8(object + 0x25u, m68k_shift(M68K_LSR, (uint8_t)(d7 + t3), flags & 0x3Fu, extend, 8));
	}
	frame_offset = io_read8(object + 0x25u);
	d4 = (uint16_t)(frame_offset << 1);
	extra_offset = (uint16_t)((uint32_t)d4 << 1);
	if ((int8_t)mem_read8(next_data - 2u) < 0)
	{
		d0 = io_read8(object + 0x24u);
		d1 = (uint16_t)((uint32_t)d0 << 1);
		d2 = (uint16_t)((uint32_t)d1 << 1);
		d7 = mem_read8(next_data + frame_offset);
		if (io_read8(level_data + 0x2Bu) != 0u)
			d7 ^= 0x10u;
		io_write8(object, d7);
		next_data += d0;
		a6 = next_data;
		d7_2 = 0x19u;
		flags = (flags & ~0xFFu) | io_read8(object + 0x61u);
		if ((flags & 0x10u) == 0u && (io_read8(object + 3u) & 0x80u) == 0u && (io_read8(object + 0x2Fu) != 0u || io_read8(level_data + 0x2Fu) != 0u))
			d7_2 = 0xEu;
		if ((io_read8(object + 0x16u) & 0x20u) != 0u)
			flags = (flags & ~0xFFu) | mem_read8(a6 + frame_offset);
		else
		{
			t4 = io_read8(object + 0x6Cu);
			flags = (flags & ~0xFFu) | t4;
			if (t4 == 0u)
				flags = (flags & ~0xFFu) | mem_read8(a6 + frame_offset);
		}
		if ((io_read8(level_data + 2u) & 4u) != 0u)
		{
			t5 = object + d7_2;
			io_write8(t5, io_read8(t5) & 0x60u);
			flags = flags & ~0x60u;
			flags = flags | io_read8(object + d7_2);
		}
		io_write8(object + d7_2, flags);
		next_data += d0;
		io_write16(object + 4u, mem_read16(next_data + d4));
		next_data += d1;
		a6 = next_data;
		if ((io_read8(object + 0x16u) & 0x40u) == 0u)
			io_write8(object + 0xFu, mem_read8(a6 + frame_offset));
		next_data += d0;
		io_write8(object + 7u, mem_read8(next_data + frame_offset));
		next_data += d0;
		a6 = next_data;
		if ((io_read8(object + 0x16u) & 0x80u) == 0u)
		{
			d7_2 = (uint16_t)(int8_t)mem_read8(a6 + d4);
			if (io_read8(level_data + 0x2Bu) != 0u)
				d7_2 = (uint16_t)(0u - d7_2);
			io_write16(object + 0x58u, d7_2);
			d7_2 = (uint16_t)(int8_t)mem_read8(a6 + 1u + d4);
			io_write16(object + 0x5Au, d7_2);
			if (io_read8(object + 0xFu) != 0x20u)
			{
				r84 = 0u;
				flags = io_read8(object + 0xFu);
				io_write16(object + 0x5Au, ((int16_t)d7_2 * flags) >> 5);
				io_write16(object + 0x58u, ((int16_t)io_read16(object + 0x58u) * flags) >> 5);
			}
		}
		next_data += d1;
		if ((io_read8(object) & 0x40u) != 0u)
			io_write16(object + 0x10u, scale_table[io_read8(object + 0xFu)]);
		last_block = next_data;
		d7_2 = mem_read8(last_block + extra_offset);
		io_write16(object + 0x64u, d7_2);
		d7_2 = mem_read8(last_block + 1u + extra_offset);
		io_write16(object + 0x66u, d7_2);
		d7_2 = (uint16_t)(int8_t)mem_read8(last_block + 2u + extra_offset);
		if (io_read8(level_data + 0x2Bu) != 0u)
			d7_2 = (uint16_t)(0u - d7_2);
		io_write16(object + 0x68u, d7_2);
		io_write16(object + 0x6Au, (int8_t)mem_read8(last_block + 3u + extra_offset));
		next_data += d2;
		r70 = d2;
		r74 = frame_offset;
		r76 = d4;
		r79 = extra_offset;
		r82 = flags;
	}
	else
	{
		d7 = mem_read8(mem_read32(next_data) + frame_offset);
		next_data += 4u;
		if (io_read8(level_data + 0x2Bu) != 0u)
			d7 ^= 0x10u;
		io_write8(object, d7);
		a6 = mem_read32(next_data);
		d7_2 = 0x19u;
		flags = (flags & ~0xFFu) | io_read8(object + 0x61u);
		next_data += 4u;
		if ((flags & 0x10u) == 0u && (io_read8(object + 3u) & 0x80u) == 0u && (io_read8(object + 0x2Fu) != 0u || io_read8(level_data + 0x2Fu) != 0u))
			d7_2 = 0xEu;
		if ((io_read8(object + 0x16u) & 0x20u) != 0u)
			flags = (flags & ~0xFFu) | mem_read8(a6 + frame_offset);
		else
		{
			t6 = io_read8(object + 0x6Cu);
			flags = (flags & ~0xFFu) | t6;
			if (t6 == 0u)
				flags = (flags & ~0xFFu) | mem_read8(a6 + frame_offset);
		}
		if ((io_read8(level_data + 2u) & 4u) != 0u)
		{
			t7 = object + d7_2;
			io_write8(t7, io_read8(t7) & 0x60u);
			flags = flags & ~0x60u;
			flags = flags | io_read8(object + d7_2);
		}
		io_write8(object + d7_2, flags);
		io_write16(object + 4u, mem_read16(mem_read32(next_data) + d4));
		next_data += 4u;
		a6 = mem_read32(next_data);
		next_data += 4u;
		if ((io_read8(object + 0x16u) & 0x40u) == 0u)
			io_write8(object + 0xFu, mem_read8(a6 + frame_offset));
		a6 = mem_read32(next_data);
		next_data += 4u;
		if ((io_read8(object + 0x16u) & 0x80u) == 0u)
		{
			d7_2 = (uint16_t)(int8_t)mem_read8(a6 + d4);
			if (io_read8(level_data + 0x2Bu) != 0u)
				d7_2 = (uint16_t)(0u - d7_2);
			io_write16(object + 0x58u, d7_2);
			d7_2 = (uint16_t)(int8_t)mem_read8(a6 + 1u + d4);
			io_write16(object + 0x5Au, d7_2);
			if (io_read8(object + 0xFu) != 0x20u)
			{
				r84 = 0u;
				flags = io_read8(object + 0xFu);
				io_write16(object + 0x5Au, ((int16_t)d7_2 * flags) >> 5);
				io_write16(object + 0x58u, ((int16_t)io_read16(object + 0x58u) * flags) >> 5);
			}
		}
		if ((io_read8(object) & 0x40u) != 0u)
			io_write16(object + 0x10u, scale_table[io_read8(object + 0xFu)]);
		io_write8(object + 7u, mem_read8(mem_read32(next_data) + frame_offset));
		next_data += 4u;
		last_block = mem_read32(next_data);
		d7_2 = mem_read8(last_block + extra_offset);
		io_write16(object + 0x64u, d7_2);
		d7_2 = mem_read8(last_block + 1u + extra_offset);
		io_write16(object + 0x66u, d7_2);
		d7_2 = (uint16_t)(int8_t)mem_read8(last_block + 2u + extra_offset);
		next_data += 4u;
		if (io_read8(level_data + 0x2Bu) != 0u)
			d7_2 = (uint16_t)(0u - d7_2);
		io_write16(object + 0x68u, d7_2);
		io_write16(object + 0x6Au, (int8_t)mem_read8(last_block + 3u + extra_offset));
		r74 = frame_offset;
		r76 = d4;
		r79 = extra_offset;
		r82 = flags;
	}
	*p_frame_offset = frame_offset;
	*p_extra_offset = (*p_extra_offset & 0xFFFF0000u) | extra_offset;
	*p_flags = flags;
	*p_next_data = next_data;
	*p_last_block = last_block;
}

/* Unused: Writes a bullet direction byte to every member of the group starting at the object. */
void unreached_0135d0(uint8_t direction, uint32_t object)
{
	uint16_t count = 0;
	uint32_t a6 = 0;
	uint16_t t1 = 0;

	count = (uint16_t)(mem_read8(object + 0x21u) - 1u);
	a6 = object;
	do
	{
		mem_write8(a6 + 0x25u, direction);
		t1 = count - 1u;
		count = t1;
		a6 += 0x80u;
	} while (t1 != 0xFFFFu);
}

/* Unused: Reads a direction step table entry and updates the bullet direction of one group member if it
   changed. */
void unreached_0135e8(uint32_t object)
{
	uint32_t carry = 0, extend = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0;
	uint8_t t1 = 0, t2 = 0;

	a4 = object;
	t1 = mem_read8(a4 + 0x24u);
	d7 = t1;
	if (t1 != 0u)
	{
		a6 = direction_steps_ADDRESS + (uint16_t)((uint32_t)d7 << 1);
		d7 = (uint8_t)(mem_read8(a4 + 0x26u) - mem_read8(a4 + 0x2Eu));
		t2 = DATA8(a6);
		carry = (uint8_t)(d7 + t2) < d7;
		extend = carry;
		d7 = m68k_shift(M68K_LSR, (uint8_t)(d7 + t2), DATA8(a6 + 1u) & 0x3Fu, extend, 8);
		if (d7 != mem_read8(a4 + 0x25u))
		{
			mem_write8(a4 + 0x16u, mem_read8(a4 + 0x16u) | 1u);
			mem_write8(a4 + 0x25u, d7);
		}
	}
}

/* Unused: Sets bit 0 in the flags of every member of the group starting at the object. */
void unreached_01361e(uint32_t object)
{
	uint16_t count = 0;
	uint32_t a6 = 0;
	uint16_t t1 = 0;

	count = (uint16_t)(mem_read8(object + 0x21u) - 1u);
	a6 = object;
	do
	{
		mem_write8(a6 + 0x16u, mem_read8(a6 + 0x16u) | 1u);
		t1 = count - 1u;
		count = t1;
		a6 += 0x80u;
	} while (t1 != 0xFFFFu);
}

/* Clears bit 2 in the flags of every member of the group starting at the object. */
void clear_group_bullet_active(uint32_t object)
{
	uint16_t count = 0;
	uint32_t a6 = 0;
	uint16_t t1 = 0;

	a6 = object;
	count = (uint16_t)(io_read8(object + 0x21u) - 1u);
	do
	{
		io_write8(a6 + 0x16u, io_read8(a6 + 0x16u) & ~4u);
		t1 = count - 1u;
		count = t1;
		a6 += 0x80u;
	} while (t1 != 0xFFFFu);
}

/* Resets a stream object by clearing its fields at offsets 0, 2, 6, 7 and 0x60 to zero. */
void stream_handler_013652(uint32_t object)
{
	io_write16(object + 2u, 0u);
	io_write16(object + 0x60u, 0u);
	io_write16(object, 0u);
	io_write8(object + 7u, 0u);
	io_write8(object + 6u, 0u);
}

/* Reads two scale-table indices from the data stream and writes them as word values into the object. */
void stream_handler_013668(uint32_t object, uint32_t *p_scale_table_pointer, uint32_t *p_data_pointer)
{
	uint32_t data_pointer = *p_data_pointer;

	*p_scale_table_pointer = scale_table_ADDRESS;
	io_write16(object + 0x14u, scale_table[mem_read8(data_pointer)]);
	data_pointer++;
	io_write16(object + 0x10u, scale_table[mem_read8(data_pointer)]);
	data_pointer++;
	*p_data_pointer = data_pointer;
}

/* ORs a 16-bit mask from the data stream into the object's flag byte and advances the stream pointer. */
uint32_t stream_handler_013688(uint32_t object, uint32_t flag_data)
{
	io_write8(object + 0x16u, io_read8(object + 0x16u) | mem_read16(flag_data));
	flag_data += 2u;
	return flag_data;
}

/* ANDs the complement of a 16-bit mask from the data stream into the object's flag byte and advances the
   stream pointer. */
uint32_t stream_handler_013690(uint32_t object, uint32_t flag_data)
{
	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~mem_read16(flag_data));
	flag_data += 2u;
	return flag_data;
}

/* Sets bits 6 and 7 of the object's byte at offset 0x60 by ORing with 0xC0. */
void stream_handler_01369a(uint32_t object)
{
	io_write8(object + 0x60u, io_read8(object + 0x60u) | 0xC0u);
}

/* Clears bits 6 and 7 of the object's byte at offset 0x60 by ANDing with 0x3F. */
void stream_handler_0136a2(uint32_t object)
{
	io_write8(object + 0x60u, io_read8(object + 0x60u) & 0x3Fu);
}

/* Sets bit 7 of the object's byte at offset 0x60 by ORing with 0x80. */
void stream_handler_0136aa(uint32_t object)
{
	io_write8(object + 0x60u, io_read8(object + 0x60u) | 0x80u);
}

/* Clears bit 7 of the object's byte at offset 0x60 by ANDing with 0x7F. */
void stream_handler_0136b2(uint32_t object)
{
	io_write8(object + 0x60u, io_read8(object + 0x60u) & 0x7Fu);
}

/* Sets bit 6 of the object's byte at offset 0x60. */
void stream_handler_0136ba(uint32_t object)
{
	io_write8(object + 0x60u, io_read8(object + 0x60u) | 0x40u);
}

/* Sets bit 6 of the object's byte at offset 2. */
void stream_handler_0136c2(uint32_t object)
{
	io_write8(object + 2u, io_read8(object + 2u) | 0x40u);
}

/* Clears bit 6 of the object's byte at offset 2. */
void stream_handler_0136ca(uint32_t object)
{
	io_write8(object + 2u, io_read8(object + 2u) & 0xBFu);
}

/* Sets bit 7 of the object's byte at offset 0x16. */
void stream_handler_0136d2(uint32_t object)
{
	io_write8(object + 0x16u, io_read8(object + 0x16u) | 0x80u);
}

/* Sets bit 6 of the object's byte at offset 0x16. */
void stream_handler_0136da(uint32_t object)
{
	io_write8(object + 0x16u, io_read8(object + 0x16u) | 0x40u);
}

/* Adds signed bytes from the data at the pointer to the object's 16-bit fields at offsets 0x50 and 0x54,
   then returns the pointer advanced by two. */
uint32_t stream_handler_0136e2(uint32_t object, uint32_t data_pointer)
{
	io_write16(object + 0x50u, io_read16(object + 0x50u) + (int8_t)mem_read8(data_pointer));
	data_pointer++;
	io_write16(object + 0x54u, io_read16(object + 0x54u) + (int8_t)mem_read8(data_pointer));
	data_pointer++;
	return data_pointer;
}

/* Reads two signed byte deltas from the stream and adds them to the layer's horizontal and vertical
   scroll positions. */
uint32_t stream_handler_0136f4(uint32_t layer, uint32_t stream)
{
	io_write16(layer + 0xCu, io_read16(layer + 0xCu) + (int8_t)mem_read8(stream));
	stream++;
	io_write16(layer + 8u, io_read16(layer + 8u) + (int8_t)mem_read8(stream));
	stream++;
	return stream;
}

/* Reads a sound command byte from the stream data, advances the stream pointer, and queues or plays the
   sound. */
void stream_handler_013706(uint32_t *p_stream_read, uint32_t *p_stream_write)
{
	uint32_t stream_write = *p_stream_write;
	uint8_t sound_byte = 0;

	sound_byte = (uint8_t)mem_read16(stream_write);
	*p_stream_read = stream_write + 2u;
	queue_or_play_sound(sound_byte, stream_write);
	stream_write = *p_stream_read;
	*p_stream_write = stream_write;
}

/* Reads the sound byte from the stream data, plays it through the sound queue, resets the sprite write
   position, and advances the stream pointer past the sound command. */
void stream_handler_013714(uint32_t *p_sprite_write_position, uint32_t *p_data_pointer, uint32_t *p_stream_data)
{
	uint32_t stream_data = *p_stream_data;
	uint8_t sound_byte = 0;
	uint32_t data_pointer = 0;

	sound_byte = (uint8_t)mem_read16(stream_data);
	data_pointer = stream_data + 2u;
	queue_or_play_sound(sound_byte, stream_data);
	data_pointer += 4u;
	*p_sprite_write_position = reset_sprite_write_position();
	stream_data = data_pointer;
	*p_data_pointer = data_pointer;
	*p_stream_data = stream_data;
}

/* Reads a word from the stream and stores it as the layer's scroll speed at offset 0x18. */
uint32_t stream_handler_01372a(uint32_t layer, uint32_t stream)
{
	io_write8(layer + 0x18u, (uint8_t)mem_read16(stream));
	stream += 2u;
	return stream;
}

/* Reads a word from the stream and stores it as the layer's scroll position at offset 6. */
uint32_t stream_handler_013732(uint32_t layer, uint32_t stream)
{
	io_write8(layer + 6u, (uint8_t)mem_read16(stream));
	stream += 2u;
	return stream;
}

/* Sets bit 7 of the layer's control byte at offset 3, raising its display priority. */
void stream_handler_01373a(uint32_t layer)
{
	io_write8(layer + 3u, io_read8(layer + 3u) | 0x80u);
}

/* Clears bit 7 of the layer's control byte at offset 3, lowering its display priority. */
void stream_handler_013742(uint32_t layer)
{
	io_write8(layer + 3u, io_read8(layer + 3u) & 0x7Fu);
}

/* Reads a word from the stream, indexes into a colour table, and writes the result as colour values at
   four offsets in the layer, with a small offset difference depending on the layer's mode byte. */
void stream_handler_01374a(uint32_t layer, uint32_t *p_result, uint32_t *p_table, uint32_t *p_stream)
{
	uint16_t result = 0;

	*p_table = data_013792_ADDRESS;
	result = (uint16_t)((uint32_t)mem_read16(*p_stream) << 2);
	*p_stream += 2u;
	if (io_read8(layer + 0x13u) == 0xBu)
	{
		io_write16(layer + 0x5Cu, TABLE16(data_013792, (uint32_t)(int16_t)result));
		io_write16(layer + 0x15Cu, TABLE16(data_013792, (uint32_t)(int16_t)result));
		io_write16(layer + 0x1DCu, TABLE16(data_013792, (uint32_t)(int16_t)result));
		io_write16(layer + 0x25Cu, TABLE16(data_013792, (uint32_t)(int16_t)result));
		r82 = result;
	}
	else
	{
		io_write16(layer + 0x5Cu, TABLE16(data_013792, (uint32_t)(int16_t)result));
		io_write16(layer + 0x15Cu, TABLE16(data_013792, (uint32_t)(int16_t)result));
		io_write16(layer + 0x1DCu, TABLE16(data_013792, 0x2u + (uint32_t)(int16_t)result));
		io_write16(layer + 0x25Cu, TABLE16(data_013792, 0x2u + (uint32_t)(int16_t)result));
		r82 = result;
	}
	*p_result = (*p_result & 0xFFFF0000u) | result;
}

/* Reads a two-byte entry from the data stream, scales it by four, and writes it as a lookup value into
   the object's five scroll offsets, storing the low byte for the active object. */
void stream_handler_0137c4(uint32_t object, uint32_t *p_scroll_index, uint32_t *p_table_address, uint32_t *p_data_stream)
{
	uint16_t scroll_index = 0;

	*p_table_address = data_013792_ADDRESS;
	scroll_index = (uint16_t)((uint32_t)mem_read16(*p_data_stream) << 2);
	*p_data_stream += 2u;
	if (io_read8(object + 0x13u) == 0xAu)
	{
		io_write16(object + 0x5Cu, TABLE16(data_013792, (uint32_t)(int16_t)scroll_index));
		io_write16(object + 0x35Cu, TABLE16(data_013792, (uint32_t)(int16_t)scroll_index));
		io_write16(object + 0x3DCu, TABLE16(data_013792, (uint32_t)(int16_t)scroll_index));
		io_write16(object + 0x45Cu, TABLE16(data_013792, (uint32_t)(int16_t)scroll_index));
		io_write16(object + 0x4DCu, TABLE16(data_013792, (uint32_t)(int16_t)scroll_index));
		r82 = scroll_index;
	}
	else
	{
		io_write16(object + 0x5Cu, TABLE16(data_013792, (uint32_t)(int16_t)scroll_index));
		io_write16(object + 0x35Cu, TABLE16(data_013792, (uint32_t)(int16_t)scroll_index));
		io_write16(object + 0x3DCu, TABLE16(data_013792, 0x2u + (uint32_t)(int16_t)scroll_index));
		io_write16(object + 0x45Cu, TABLE16(data_013792, 0x2u + (uint32_t)(int16_t)scroll_index));
		io_write16(object + 0x4DCu, TABLE16(data_013792, 0x2u + (uint32_t)(int16_t)scroll_index));
		r82 = scroll_index;
	}
	*p_scroll_index = (*p_scroll_index & 0xFFFF0000u) | scroll_index;
}

/* Clears all five scroll offset fields of the object to zero. */
void stream_handler_013818(uint32_t object)
{
	io_write16(object + 0x5Cu, 0u);
	io_write16(object + 0x35Cu, 0u);
	io_write16(object + 0x3DCu, 0u);
	io_write16(object + 0x45Cu, 0u);
	io_write16(object + 0x4DCu, 0u);
}

/* Restores the saved CPU context and level data pointer from the stack, then calls
   parse_stage_object_frame to continue the stage object's animation. */
void stream_handler_01382e(uint32_t *p_saved_program_counter, uint32_t *p_saved_status_register, uint32_t *p_saved_data, uint32_t *p_frame_offset, uint32_t *p_saved_return_address, uint32_t *p_extra_offset, uint32_t *p_object_flags, uint32_t *p_object, uint32_t *p_saved_link, uint32_t *p_saved_object, uint32_t *p_frame_data_ptr, uint32_t *p_frame_data, uint32_t *p_left_caller)
{
	uint32_t object = *p_object;
	uint32_t frame_data = *p_frame_data;
	uint8_t d3 = 0;
	uint32_t a6 = 0, extra_offset = 0, saved_data = 0, saved_object = 0;

	a6 = mem_read32(frame_data) + (int16_t)((io_read8(object + 0x9Au) - 8u) << 1);
	*p_saved_program_counter = mem_read32(memory_sp);
	r65 = *p_saved_program_counter;
	*p_saved_status_register = mem_read32(memory_sp + 4u);
	r67 = *p_saved_status_register;
	saved_data = mem_read32(memory_sp + 8u);
	r70 = saved_data;
	*p_saved_return_address = mem_read32(memory_sp + 0x10u);
	object = mem_read32(memory_sp + 0x14u);
	r49 = mem_read32(memory_sp + 0x18u);
	r50 = mem_read32(memory_sp + 0x1Cu);
	*p_saved_link = mem_read32(memory_sp + 0x20u);
	r51 = *p_saved_link;
	saved_object = mem_read32(memory_sp + 0x24u);
	a6++;
	saved_data = (saved_data & ~0xFFu) | mem_read8(a6);
	r70 = (r70 & ~0xFFu) | (saved_data & 0xFFu);
	d3 = mem_read8(object + 0x97u);
	memory_sp = memory_sp + 0x2Cu;
	a6++;
	mem_write8(saved_object + 0x1Au, saved_data);
	mem_write8(saved_object + 0x17u, d3);
	mem_write32(saved_object + 0x1Cu, a6);
	parse_stage_object_frame(object, saved_object, p_frame_offset, &extra_offset, p_object_flags, p_frame_data_ptr, &a6);
	*p_left_caller = 1u;
	memory_sp = memory_sp + 4u;
	*p_saved_data = saved_data;
	*p_extra_offset = (*p_extra_offset & 0xFFFF0000u) | (extra_offset & 0xFFFFu);
	*p_object = object;
	*p_saved_object = saved_object;
	*p_frame_data = a6;
}

/* Unused: Sets the object's byte at offset 0x36 to zero. */
void unreached_013852(uint32_t object)
{
	mem_write8(object + 0x36u, 0u);
}

/* Iterates the sub-objects of a wave spawner, dispatching each to update or run the spawner state
   depending on its type. */
void update_wave_spawner_objects(uint32_t object, uint32_t *p_count, uint32_t *p_frame_countdown, uint32_t *p_spawn_direction, uint32_t *p_spawn_speed_x, uint32_t *p_spawn_speed_y, uint32_t *p_frame_table)
{
	uint32_t frame_countdown = *p_frame_countdown;
	uint32_t a4 = 0, count = 0, d0 = 0;
	uint16_t stack = 0;
	uint16_t t1 = 0;
	uint32_t jump_target = 0;

	count = io_read8(object + 0x21u);
	count = (uint16_t)(count - 1u);
	a4 = object;
	do
	{
		stack = count;
		if (io_read32(a4 + 0x48u) != 0u)
		{
			*p_frame_table = io_read32(a4 + 0x48u);
			jump_target = mem_read32(*p_frame_table - 4u);
			switch (jump_target)
			{
			case update_wave_object_ADDRESS:
				update_wave_object(object, a4, &frame_countdown, p_spawn_direction, p_spawn_speed_x, p_spawn_speed_y, p_frame_table);
				break;
			case run_wave_spawner_state_ADDRESS:
				run_wave_spawner_state(object, a4, &frame_countdown, p_spawn_direction, p_spawn_speed_x, p_spawn_speed_y, p_frame_table);
				break;
			}
		}
		d0 = stack;
		t1 = d0 - 1u;
		count = t1;
		a4 += 0x80u;
	} while (t1 != 0xFFFFu);
	r65 = count;
	*p_count = count;
	*p_frame_countdown = (*p_frame_countdown & 0xFFFF0000u) | (frame_countdown & 0xFFFFu);
}

/* Updates a wave spawner object when the player is active, loading frame data or running the wave
   spawner depending on the spawner's type. */
void update_wave_object(uint32_t player, uint32_t spawner, uint32_t *p_frame_countdown, uint32_t *p_spawn_direction, uint32_t *p_spawn_speed_x, uint32_t *p_spawn_speed_y, uint32_t *p_frame_table)
{
	uint32_t frame_countdown = *p_frame_countdown;

	if ((int8_t)io_read8(player + 0x31u) >= 0)
	{
		switch ((uint32_t)(int8_t)io_read8(spawner + 0x36u))
		{
		case 0:
			load_frame_data(spawner, *p_frame_table);
			break;
		case 1:
			update_wave_spawner(player, spawner, &frame_countdown, p_spawn_direction, p_spawn_speed_x, p_spawn_speed_y, p_frame_table);
			break;
		}
	}
	*p_frame_countdown = (*p_frame_countdown & 0xFFFF0000u) | (frame_countdown & 0xFFFFu);
}

/* Reads a byte from the frame table at the current frame index into the object's data byte, reads a
   second byte from the alternate table, and increments the object's frame counter. */
void load_frame_data(uint32_t object, uint32_t frame_table)
{
	uint16_t d7 = 0;

	d7 = (uint16_t)((uint32_t)(int8_t)unk_104310 << 1);
	io_write8(object + 0x37u, mem_read8(mem_read32(frame_table) + (int16_t)d7));
	io_write8(object + 0x38u, mem_read8(mem_read32(frame_table + 4u) + (int16_t)((int16_t)d7 >> 1)));
	io_write8(object + 0x36u, io_read8(object + 0x36u) + 1u);
}

/* Decrements the wave spawner's frame countdown and, when it reaches one, reads the wave data to spawn
   or defer sprites and advances the frame data accordingly. */
void update_wave_spawner(uint32_t player, uint32_t spawner, uint32_t *p_frame_countdown, uint32_t *p_spawn_direction, uint32_t *p_spawn_speed_x, uint32_t *p_spawn_speed_y, uint32_t *p_spawn_data)
{
	uint16_t frame_countdown = (uint16_t)*p_frame_countdown;
	uint32_t spawn_speed_y = *p_spawn_speed_y;
	uint32_t spawn_data = *p_spawn_data;
	uint8_t direction = 0;
	uint16_t d2 = 0, d7 = 0;
	uint32_t a6 = 0, spawn_result = 0, sprite_table = 0;
	uint8_t t1 = 0;

	if ((io_read8(spawner + 0x39u) & 0x10u) != 0u && io_read8(spawner + 0x37u) != 0xFFu)
	{
		t1 = io_read8(spawner + 0x37u);
		io_write8(spawner + 0x37u, t1 - 1u);
		if (t1 == 1u)
		{
			d7 = (uint16_t)((uint32_t)(int8_t)unk_104310 << 1);
			r67 = mem_read16(mem_read32(spawn_data + 8u) + (int16_t)d7);
			spawn_speed_y = (spawn_speed_y & ~0xFFFFu) | mem_read16(mem_read32(spawn_data + 0xCu) + (int16_t)d7);
			r82 = spawn_speed_y;
			if (io_read16(spawner + 0x5Eu) < (uint16_t)spawn_speed_y)
				decrement_sprite_timer(spawner);
			else
			{
				a6 = mem_read32(spawn_data + 0x10u);
				r84 = 0u;
				spawn_speed_y = io_read8(spawner + 0x28u);
				if (io_read8(player + 0x2Bu) != 0u)
					spawn_speed_y = (uint8_t)(0u - spawn_speed_y);
				spawn_speed_y = (uint8_t)(spawn_speed_y + 8u);
				spawn_speed_y = spawn_speed_y >> 4;
				spawn_speed_y = (uint16_t)(spawn_speed_y << 1);
				r82 = spawn_speed_y;
				d2 = (uint16_t)(int8_t)mem_read8(a6 + spawn_speed_y);
				frame_countdown = (uint16_t)(int8_t)mem_read8(a6 + 1u + spawn_speed_y);
				if (io_read8(player + 0x2Bu) != 0u)
					d2 = (uint16_t)(0u - d2);
				r70 = (uint16_t)(d2 + io_read16(player + 0x50u));
				frame_countdown += io_read16(player + 0x54u);
				r74 = frame_countdown;
				direction = io_read8(spawner + 0x28u);
				sprite_table = mem_read32(spawn_data + 0x14u);
				spawn_or_defer_wave(direction, (uint8_t)frame_countdown, spawner, sprite_table, p_spawn_direction, p_spawn_speed_x, &spawn_speed_y, &spawn_result, &spawn_data);
				switch ((uint16_t)(spawn_result << 2))
				{
				case 0:
					spawn_data = advance_frame_data(spawner, spawn_data);
					break;
				case 4:
					set_frame_byte(spawner);
					break;
				case 8:
					decrement_sprite_timer(spawner);
					break;
				case 12:
					reset_sprite_timer(spawner);
					break;
				}
			}
		}
	}
	*p_frame_countdown = (*p_frame_countdown & 0xFFFF0000u) | frame_countdown;
	*p_spawn_speed_y = spawn_speed_y;
	*p_spawn_data = spawn_data;
}

/* Decrements the object's frame countdown; while it is above one it sets a flag and loads the next frame
   byte from the current table, otherwise it resets the flag and decrements the frame counter. */
uint32_t advance_frame_data(uint32_t object, uint32_t fallback_table)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x38u);
	io_write8(object + 0x38u, t1 - 1u);
	if (t1 != 1u)
	{
		io_write8(object + 0x39u, io_read8(object + 0x39u) | 1u);
		fallback_table = io_read32(object + 0x48u);
		io_write8(object + 0x37u, mem_read8(mem_read32(fallback_table) + 1u + (int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		return fallback_table;
	}
	io_write8(object + 0x39u, 1u);
	io_write8(object + 0x36u, io_read8(object + 0x36u) - 1u);
	return fallback_table;
}

/* Sets the object's byte at offset 0x37 to one. */
void set_frame_byte(uint32_t object)
{
	io_write8(object + 0x37u, 1u);
}

/* Sets the object's sprite timer to 2 and decrements its count at offset 0x36. */
void decrement_sprite_timer(uint32_t object)
{
	io_write8(object + 0x39u, 2u);
	io_write8(object + 0x36u, io_read8(object + 0x36u) - 1u);
}

/* Sets the object's sprite timer to 2 and decrements its count at offset 0x36. */
void reset_sprite_timer(uint32_t object)
{
	io_write8(object + 0x39u, 2u);
	io_write8(object + 0x36u, io_read8(object + 0x36u) - 1u);
}

/* Runs the wave spawner's current state: either loads the next frame data or processes the spawner to
   emit the next batch of wave sprites. */
void run_wave_spawner_state(uint32_t spawner_object, uint32_t wave_data, uint32_t *p_y_position, uint32_t *p_sprite_direction, uint32_t *p_speed_x, uint32_t *p_y_speed, uint32_t *p_frame_table)
{
	uint32_t y_position = *p_y_position;

	switch ((uint32_t)(int8_t)io_read8(wave_data + 0x36u))
	{
	case 0:
		load_frame_data(wave_data, *p_frame_table);
		break;
	case 1:
		process_wave_spawner(spawner_object, wave_data, &y_position, p_sprite_direction, p_speed_x, p_y_speed, p_frame_table);
		break;
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Decrements the wave data frame counter, and when it reaches one, loads the y speed from the data table
   and spawns the next batch of wave sprites with direction and speed data. */
void process_wave_spawner(uint32_t object, uint32_t wave_data, uint32_t *p_y_position, uint32_t *p_sprite_direction, uint32_t *p_speed_x, uint32_t *p_y_speed, uint32_t *p_data_pointer)
{
	uint16_t y_position = (uint16_t)*p_y_position;
	uint32_t y_speed = *p_y_speed;
	uint32_t data_pointer = *p_data_pointer;
	uint8_t direction = 0;
	uint16_t d2 = 0, d7 = 0;
	uint32_t a6 = 0, sprite_full = 0, table_address = 0;
	uint8_t t1 = 0;

	if ((io_read8(wave_data + 0x39u) & 0x10u) != 0u && io_read8(wave_data + 0x37u) != 0xFFu)
	{
		t1 = io_read8(wave_data + 0x37u);
		io_write8(wave_data + 0x37u, t1 - 1u);
		if (t1 == 1u)
		{
			d7 = (uint16_t)((uint32_t)(int8_t)unk_104310 << 1);
			r67 = mem_read16(mem_read32(data_pointer + 8u) + (int16_t)d7);
			y_speed = (y_speed & ~0xFFFFu) | mem_read16(mem_read32(data_pointer + 0xCu) + (int16_t)d7);
			r82 = y_speed;
			if (io_read16(wave_data + 0x5Eu) < (uint16_t)y_speed)
				decrement_sprite_timer(wave_data);
			else
			{
				a6 = mem_read32(data_pointer + 0x10u);
				r84 = 0u;
				y_speed = io_read8(wave_data + 0x28u);
				if (io_read8(object + 0x2Bu) != 0u)
					y_speed = (uint8_t)(0u - y_speed);
				y_speed = (uint8_t)(y_speed + 8u);
				y_speed = y_speed >> 4;
				y_speed = (uint16_t)(y_speed << 1);
				d2 = (uint16_t)(int8_t)mem_read8(a6 + y_speed);
				y_position = (uint16_t)(int8_t)mem_read8(a6 + 1u + y_speed);
				if (io_read8(object + 0x2Bu) != 0u)
					d2 = (uint16_t)(0u - d2);
				r70 = (uint16_t)(d2 + io_read16(object + 0x50u));
				y_position += io_read16(object + 0x54u);
				r74 = y_position;
				direction = io_read8(wave_data + 0x28u);
				table_address = mem_read32(data_pointer + 0x14u);
				spawn_wave_sprites(direction, y_position, wave_data, table_address, p_sprite_direction, p_speed_x, &y_speed, &sprite_full, &data_pointer);
				switch ((uint16_t)(sprite_full << 2))
				{
				case 0:
					data_pointer = advance_frame_data(wave_data, data_pointer);
					break;
				case 4:
					set_frame_byte(wave_data);
					break;
				case 8:
					decrement_sprite_timer(wave_data);
					break;
				case 12:
					reset_sprite_timer(wave_data);
					break;
				}
			}
		}
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | y_position;
	*p_y_speed = y_speed;
	*p_data_pointer = data_pointer;
}

/* Spawns wave sprites immediately unless a global deferral flag or a pending-wave flag is set, in which
   case it records the deferral reason instead. */
void spawn_or_defer_wave(uint8_t direction, uint8_t y_position, uint32_t wave_data, uint32_t sprite_table, uint32_t *p_sprite_direction, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_spawn_result, uint32_t *p_data_pointer)
{
	if (unk_105C10 != 0u)
		*p_spawn_result = 1u;
	else if (unk_104308 != 0u || unk_104318 != 0u)
		*p_spawn_result = 2u;
	else
		spawn_wave_sprites(direction, y_position, wave_data, sprite_table, p_sprite_direction, p_speed_x, p_speed_y, p_spawn_result, p_data_pointer);
}

/* Loads the wave's sprite table and initialises each sprite record from it, stopping early when a sprite
   slot cannot be allocated. */
void spawn_wave_sprites(uint8_t direction, uint16_t y_position, uint32_t entity, uint32_t table_address, uint32_t *p_sprite_direction, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_sprite_full, uint32_t *p_data_pointer)
{
	uint32_t carry = 0;
	uint16_t count = 0, x_offset = 0, x_position = 0;
	uint32_t sprite_slot = 0;
	uint16_t t1 = 0;

	x_position = (uint16_t)(r67 & 0xFFFFu);
	x_offset = (uint16_t)(r70 & 0xFFFFu);
	y_position = (uint16_t)((y_position & ~0xFF00u) | (r74 & 0xFF00u));
	*p_sprite_direction = load_sprite_table(direction, x_position, x_offset, y_position, entity, table_address);
	sprite_slot = SPRITE_RAM + 0x3880u;
	*p_data_pointer = 0x105C20u;
	count = unk_105C12;
	do
	{
		init_sprite_from_data(*p_data_pointer, p_sprite_direction, p_speed_x, p_speed_y, &sprite_slot, &carry);
		if (carry)
		{
			*p_sprite_full = 3u;
			r67 = count;
			return;
		}
		*p_data_pointer += 8u;
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	*p_sprite_full = 0u;
	r67 = count;
}

/* Reads a sprite table from memory and writes 8-byte sprite records into a work buffer, applying
   position offsets and masking the direction. */
uint32_t load_sprite_table(uint8_t direction, uint16_t x_position, uint16_t x_offset, uint16_t y_offset, uint32_t object, uint32_t table)
{
	uint8_t d6 = 0, d7 = 0;
	uint32_t a5 = 0, count = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	unk_105C10 |= 1u;
	count = mem_read8(table);
	count = (uint16_t)(count - 1u);
	unk_105C12 = count;
	a5 = 0x105C20u;
	table++;
	do
	{
		mem_write8(a5, mem_read8(table));
		mem_write16(a5 + 6u, x_position);
		table++;
		mem_write16(a5 + 2u, (int8_t)mem_read8(table) + x_offset);
		table++;
		mem_write16(a5 + 4u, (int8_t)mem_read8(table) + y_offset);
		d6 = (uint8_t)direction;
		table++;
		t1 = mem_read8(table);
		table++;
		if (t1 != 0u)
			d6 = io_read8(object + 0x26u);
		d7 = mem_read8(table) & d6;
		table++;
		mem_write8(a5 + 1u, d7 + mem_read8(table));
		t2 = count - 1u;
		count = t2;
		table++;
		a5 += 8u;
	} while (t2 != 0xFFFFu);
	r76 = count;
	r82 = d6;
	return count;
}

/* Finds a free sprite slot, clears preceding entries, writes the sprite's attributes and velocity from
   the data record, and returns the slot and direction. */
void init_sprite_from_data(uint32_t data, uint32_t *p_direction, uint32_t *p_speed, uint32_t *p_x_component, uint32_t *p_sprite_slot, uint32_t *p_carry)
{
	uint32_t direction = *p_direction;
	uint32_t speed = *p_speed;
	uint32_t x_component = *p_x_component;
	uint32_t sprite_slot = *p_sprite_slot;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, y_component = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0, t20 = 0, t21 = 0, t22 = 0, t23 = 0, t24 = 0, t25 = 0, t26 = 0, t27 = 0, t28 = 0, t29 = 0, t30 = 0, t31 = 0, t32 = 0;

	for (;;)
	{
		if ((io_read8(sprite_slot + 2u) & 1u) != 0u)
		{
			sprite_slot += 0x80u;
			if (sprite_slot < SPRITE_RAM + 0x3F80u)
				continue;
			carry = 1u;
			break;
		}
		t1 = sprite_slot + 0x80u - 4u;
		io_write16(t1 + 2u, 0u);
		io_write16(t1, 0u);
		t2 = t1 - 4u;
		io_write16(t2 + 2u, 0u);
		io_write16(t2, 0u);
		t3 = t2 - 4u;
		io_write16(t3 + 2u, 0u);
		io_write16(t3, 0u);
		t4 = t3 - 4u;
		io_write16(t4 + 2u, 0u);
		io_write16(t4, 0u);
		t5 = t4 - 4u;
		io_write16(t5 + 2u, 0u);
		io_write16(t5, 0u);
		t6 = t5 - 4u;
		io_write16(t6 + 2u, 0u);
		io_write16(t6, 0u);
		t7 = t6 - 4u;
		io_write16(t7 + 2u, 0u);
		io_write16(t7, 0u);
		t8 = t7 - 4u;
		io_write16(t8 + 2u, 0u);
		io_write16(t8, 0u);
		t9 = t8 - 4u;
		io_write16(t9 + 2u, 0u);
		io_write16(t9, 0u);
		t10 = t9 - 4u;
		io_write16(t10 + 2u, 0u);
		io_write16(t10, 0u);
		t11 = t10 - 4u;
		io_write16(t11 + 2u, 0u);
		io_write16(t11, 0u);
		t12 = t11 - 4u;
		io_write16(t12 + 2u, 0u);
		io_write16(t12, 0u);
		t13 = t12 - 4u;
		io_write16(t13 + 2u, 0u);
		io_write16(t13, 0u);
		t14 = t13 - 4u;
		io_write16(t14 + 2u, 0u);
		io_write16(t14, 0u);
		t15 = t14 - 4u;
		io_write16(t15 + 2u, 0u);
		io_write16(t15, 0u);
		t16 = t15 - 4u;
		io_write16(t16 + 2u, 0u);
		io_write16(t16, 0u);
		t17 = t16 - 4u;
		io_write16(t17 + 2u, 0u);
		io_write16(t17, 0u);
		t18 = t17 - 4u;
		io_write16(t18 + 2u, 0u);
		io_write16(t18, 0u);
		t19 = t18 - 4u;
		io_write16(t19 + 2u, 0u);
		io_write16(t19, 0u);
		t20 = t19 - 4u;
		io_write16(t20 + 2u, 0u);
		io_write16(t20, 0u);
		t21 = t20 - 4u;
		io_write16(t21 + 2u, 0u);
		io_write16(t21, 0u);
		t22 = t21 - 4u;
		io_write16(t22 + 2u, 0u);
		io_write16(t22, 0u);
		t23 = t22 - 4u;
		io_write16(t23 + 2u, 0u);
		io_write16(t23, 0u);
		t24 = t23 - 4u;
		io_write16(t24 + 2u, 0u);
		io_write16(t24, 0u);
		t25 = t24 - 4u;
		io_write16(t25 + 2u, 0u);
		io_write16(t25, 0u);
		t26 = t25 - 4u;
		io_write16(t26 + 2u, 0u);
		io_write16(t26, 0u);
		t27 = t26 - 4u;
		io_write16(t27 + 2u, 0u);
		io_write16(t27, 0u);
		t28 = t27 - 4u;
		io_write16(t28 + 2u, 0u);
		io_write16(t28, 0u);
		t29 = t28 - 4u;
		io_write16(t29 + 2u, 0u);
		io_write16(t29, 0u);
		t30 = t29 - 4u;
		io_write16(t30 + 2u, 0u);
		io_write16(t30, 0u);
		t31 = t30 - 4u;
		io_write16(t31 + 2u, 0u);
		io_write16(t31, 0u);
		t32 = t31 - 4u;
		io_write16(t32 + 2u, 0u);
		io_write16(t32, 0u);
		io_write8(sprite_slot + 2u, 1u);
		io_write8(sprite_slot + 0x20u, mem_read8(data));
		io_write8(sprite_slot + 0x21u, 1u);
		speed = mem_read16(data + 6u);
		io_write16(sprite_slot + 0x76u, speed);
		direction = mem_read8(data + 1u);
		io_write8(sprite_slot + 0x26u, direction);
		compute_direction_vector((uint16_t)direction, (uint16_t)speed, &x_component, &y_component, &ignored);
		r82 = x_component;
		r84 = x_component;
		io_write16(sprite_slot + 0x78u, (x_component & ~0xFFu) | (r82 & 0xFFu));
		io_write16(sprite_slot + 0x7Cu, y_component);
		io_write16(sprite_slot + 0x50u, mem_read16(data + 2u));
		io_write16(sprite_slot + 0x54u, mem_read16(data + 4u));
		carry = 0u;
		r79 = speed;
		break;
	}
	*p_direction = direction;
	*p_speed = speed;
	*p_x_component = x_component;
	*p_sprite_slot = sprite_slot;
	*p_carry = carry;
}

/* Clears a block of sprite RAM entries by zeroing their coordinates, then zeroes the remaining sprite
   slots in the upper range. */
void clear_extra_sprite_slots(void)
{
	uint32_t a6 = 0;

	clear_sprite_ram_block();
	a6 = SPRITE_RAM + 0x2880u;
	do
	{
		io_write16(a6 + 2u, 0u);
		io_write16(a6 + 0x60u, 0u);
		io_write16(a6, 0u);
		io_write16(a6 + 6u, 0u);
		a6 += 0x80u;
	} while (a6 < SPRITE_RAM + 0x3880u);
}

/* Clears a block of sprite RAM entries by zeroing their coordinates. */
void clear_sprite_ram_block(void)
{
	uint32_t a6 = 0;

	a6 = SPRITE_RAM + 0x3880u;
	do
	{
		io_write16(a6 + 2u, 0u);
		io_write16(a6 + 0x60u, 0u);
		io_write16(a6, 0u);
		io_write16(a6 + 6u, 0u);
		a6 += 0x80u;
	} while (a6 < SPRITE_RAM + 0x3F80u);
}

/* Ticks all game objects with the given scroll and map parameters, then clears the frame counter flag. */
void tick_game_objects_and_clear_flag(uint32_t scroll_flags, uint32_t map_base, uint32_t *p_frame_value, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_sprite_position, uint32_t *p_tile_data_table)
{
	tick_all_game_objects(scroll_flags, map_base, p_frame_value, p_tile_index, p_tile_offset, p_tile_line, p_sprite_position, p_tile_data_table);
	unk_105C10 = 0u;
}

/* Loops over every game object slot, dispatches each active one's state handler by type, applies its
   frame data, moves it by velocity, checks screen bounds, and computes sprite positions. */
void tick_all_game_objects(uint32_t scroll_flags, uint32_t map_base, uint32_t *p_frame_value, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_sprite_position, uint32_t *p_tile_data_table)
{
	uint32_t sprite_position = *p_sprite_position;
	uint32_t a0 = 0, a6 = 0, extra_five = 0, ignored = 0, ignored_2 = 0;

	a0 = SPRITE_RAM + 0x3880u;
	do
	{
		if (io_read8(a0 + 2u) != 0u)
		{
			sprite_position = apply_group_speed_offset(sprite_position, a0);
			reset_object_timer(a0);
			sprite_position = IN_PAGE(sprite_position, io_read8(a0 + 0x20u));
			sprite_position = LINKED(sprite_position, (uint16_t)(int8_t)sprite_position);
			sprite_position = LINKED(sprite_position, (uint16_t)(sprite_position << 2));
			a6 = TABLE32(code_table_015608, (uint32_t)(int16_t)sprite_position);
			sprite_position = IN_PAGE(sprite_position, io_read8(a0 + 0x31u));
			sprite_position = LINKED(sprite_position, (uint16_t)(int8_t)sprite_position);
			sprite_position = LINKED(sprite_position, (uint16_t)(sprite_position << 2));
			switch (a6)
			{
			case dispatch_object_state_ADDRESS:
				dispatch_object_state((uint16_t)sprite_position, a0);
				break;
			case dispatch_object_state_handler_b_ADDRESS:
				dispatch_object_state_handler_b((uint16_t)sprite_position, a0, &scroll_flags, &map_base, p_tile_index, p_tile_offset, p_tile_line, p_tile_data_table);
				break;
			case dispatch_object_state_handler_c_ADDRESS:
				dispatch_object_state_handler_c((uint16_t)sprite_position, a0, &scroll_flags, &map_base, p_tile_index, p_tile_offset, p_tile_line, p_tile_data_table);
				break;
			case dispatch_rider_state_handler_ADDRESS:
				dispatch_rider_state_handler((uint16_t)sprite_position, a0, &scroll_flags, &map_base, p_tile_index, p_tile_offset, p_tile_line, p_tile_data_table);
				break;
			case dispatch_type_51_state_handler_ADDRESS:
				dispatch_type_51_state_handler((uint16_t)sprite_position, a0, &scroll_flags, &map_base, p_tile_index, p_tile_offset, p_tile_line, p_tile_data_table);
				break;
			case dispatch_projectile_state_handler_ADDRESS:
				dispatch_projectile_state_handler((uint16_t)sprite_position, a0, &scroll_flags, &map_base, p_tile_index, p_tile_offset, p_tile_line, p_tile_data_table);
				break;
			}
			apply_object_frame(&scroll_flags, p_frame_value, &map_base, p_tile_index, p_tile_offset, p_tile_line, &extra_five, &a0, &ignored, &ignored_2, p_tile_data_table, &a6);
			apply_subpixel_drift(a0);
			check_object_screen_bounds(a0);
			sprite_position = compute_sprite_positions(sprite_position, a0);
		}
		a0 += 0x80u;
	} while (a0 < SPRITE_RAM + 0x3F80u);
	*p_sprite_position = sprite_position;
}

/* Clears bit 0 of the object's flag byte at offset 0x60 and resets the byte at offset 0x31 to 255 when
   that bit is set. */
void reset_object_timer(uint32_t object)
{
	if ((io_read8(object + 0x60u) & 1u) != 0u)
	{
		io_write8(object + 0x60u, io_read8(object + 0x60u) & 0x7Eu);
		io_write8(object + 0x31u, 0xFFu);
	}
}

/* Computes two 16-bit sprite positions by adding base offsets from the object to the screen coordinates
   at offsets 0x50 and 0x54. */
uint32_t compute_sprite_positions(uint32_t combined_position, uint32_t object)
{
	io_write16(object + 0xCu, io_read16(object + 0x50u) + io_read16(object + 0x58u));
	combined_position = (combined_position & ~0xFFFFu) | io_read16(object + 0x54u);
	combined_position = (combined_position & ~0xFFFFu) | (uint16_t)(combined_position + io_read16(object + 0x5Au));
	io_write16(object + 8u, combined_position);
	io_write16(object + 0x3Cu, io_read16(object + 0x50u) + io_read16(object + 0x68u));
	combined_position = (combined_position & ~0xFFFFu) | io_read16(object + 0x54u);
	combined_position = (combined_position & ~0xFFFFu) | (uint16_t)(combined_position + io_read16(object + 0x6Au));
	io_write16(object + 0x3Eu, combined_position);
	return combined_position;
}

/* Moves the object by its velocity when active, accumulating sub-pixel remainders for smooth scrolling. */
void apply_subpixel_drift(uint32_t object)
{
	uint32_t t1 = 0, t2 = 0;

	if (io_read8(object + 0x13u) == 1u)
	{
		io_write16(object + 0x78u, io_read16(object + 0x78u) + io_read16(object + 0x7Au));
		t1 = io_read32(object + 0x50u) + ((uint32_t)(int16_t)io_read16(object + 0x78u) << 8);
		io_write16(object + 0x52u, t1);
		io_write16(object + 0x50u, t1 >> 16);
		io_write16(object + 0x7Cu, io_read16(object + 0x7Cu) + io_read16(object + 0x7Eu));
		t2 = io_read32(object + 0x54u) + ((uint32_t)(int16_t)io_read16(object + 0x7Cu) << 8);
		io_write16(object + 0x56u, t2);
		io_write16(object + 0x54u, t2 >> 16);
	}
}
