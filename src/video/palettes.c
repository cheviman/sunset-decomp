/**
 *    Name:        video/palettes.c
 *    Description: the palettes: requests, fades, colour cycles and their effects
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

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

/* Builds the palette lookup table from colour cycles and sets the transition timer, extending it when a
   long-phase flag is set. */
void start_colour_cycle_phase(void)
{
	uint32_t entry_list = 0;

	if (unk_1060AC != 0u)
		return;
	entry_list = colour_cycles_010f70_ADDRESS;
	build_palette_lookup_table(entry_list);
	unk_10400A = 0x78u;
	if (unk_104160 != 0u)
		unk_10400A = 0xF0u;
	unk_10400B++;
}

/* Processes the display list, decrements the wave countdown, and when it expires loads a new object
   batch and positions sprite pairs for the next wave. */
void tick_wave_display_sequence(void)
{
	uint32_t ignored = 0, ignored_3 = 0, object_table = 0;
	uint8_t t1 = 0;

	process_display_list(0u);
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		unk_104100 = 0x6D40u;
		unk_10400A = 0x96u;
		object_table = object_list_070ce2_ADDRESS;
		load_stage_object_batch_setup(object_table, &ignored, &ignored_3);
		io_write16(SPRITES_180078, 0xFEB8u);
		io_write8(SPRITES_18000F, 0x10u);
		io_write16(SPRITES_1800F8, 0xFEB8u);
		io_write8(SPRITES_18008F, 0x10u);
		io_write16(SPRITES_180178, 0xFEB8u);
		io_write8(SPRITES_18010F, 0x10u);
		io_write16(SPRITES_1801F8, 0xFEB8u);
		io_write8(SPRITES_18018F, 0x10u);
		io_write16(SPRITES_180278, 0xFEB8u);
		io_write8(SPRITES_18020F, 0x10u);
		io_write16(SPRITES_1802F8, 0xFEB8u);
		io_write8(SPRITES_18028F, 0x10u);
		io_write16(SPRITES_180378, 0xFEB8u);
		io_write8(SPRITES_18030F, 0x10u);
		io_write16(SPRITES_1803F8, 0xFEB8u);
		io_write8(SPRITES_18038F, 0x10u);
		io_write16(SPRITES_180478, 0xFEB8u);
		io_write8(SPRITES_18040F, 0x10u);
		io_write16(SPRITES_1804F8, 0xFEB8u);
		io_write8(SPRITES_18048F, 0x10u);
		io_write16(SPRITES_180578, 0xFEB8u);
		io_write8(SPRITES_18050F, 0x10u);
		io_write16(SPRITES_1805F8, 0xFEB8u);
		io_write8(SPRITES_18058F, 0x10u);
		unk_10400B++;
	}
}

/* Processes the display list, decrements the delay counter, and when it reaches one clears sprite
   attribute words and resets the scene state. */
void process_display_list_and_clear_sprites(void)
{
	uint8_t t1 = 0;

	process_display_list(0u);
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 != 1u)
		return;
	unk_104100 = 0u;
	unk_10601A &= 0xFFFF0000u;
	unk_10400C = 0u;
	unk_10400D = 0x5Au;
	if (unk_104160 != 0u)
	{
		unk_10400C = 1u;
		unk_10400D = 0xEu;
	}
	io_write16(SPRITES_180078, 0u);
	io_write16(SPRITES_1800F8, 0u);
	io_write16(SPRITES_180178, 0u);
	io_write16(SPRITES_1801F8, 0u);
	io_write16(SPRITES_180278, 0u);
	io_write16(SPRITES_1802F8, 0u);
	io_write16(SPRITES_180378, 0u);
	io_write16(SPRITES_1803F8, 0u);
	io_write16(SPRITES_180478, 0u);
	io_write16(SPRITES_1804F8, 0u);
	io_write16(SPRITES_180578, 0u);
	io_write16(SPRITES_1805F8, 0u);
	unk_10400B++;
}

/* Processes the display list, decrements the phase timer, and when it expires removes the palette lookup
   entry, plays a wave sound, and advances the wave step. */
void end_colour_cycle_phase(void)
{
	uint16_t sound_number = 0;
	uint32_t entry_list = 0;
	uint16_t t1 = 0;
	uint32_t unk_10400C_halfword = 0;

	process_display_list(0u);
	t1 = (((uint32_t)unk_10400C << 8u) | unk_10400D);
	unk_10400C_halfword = t1 - 1u;
	unk_10400C = (uint8_t)(unk_10400C_halfword >> 8u);
	unk_10400D = (uint8_t)unk_10400C_halfword;
	if (t1 != 1u)
		return;
	entry_list = colour_cycles_010f70_ADDRESS;
	remove_palette_lookup_entry(entry_list);
	unk_106157++;
	sound_number = 0u;
	play_wave_sound(sound_number);
	unk_10400B++;
}

/* Sets up the scroll layer pointers and initial values when the layer is not yet active. */
void init_scroll_layer_pointers(void)
{
	if (unk_1060AC == 0u)
	{
		unk_1040F8 = 0xFFFB6DB0u;
		unk_1040FC = 0x4925u;
		AT32(unk_106032, -2) = scroll_list_070436_ADDRESS;
		unk_106036 = scroll_list_0707da_ADDRESS;
		unk_10400A = 0x38u;
		unk_10400B++;
		unk_10400C = 1u;
	}
}

/* Plays the countdown beep, renders the scroll tile layers, and counts down a frame timer; when it
   expires it sets the scroll position and text pointer to the stage name and advances the boss
   sub-state. */
void advance_boss_countdown_phase(void)
{
	uint8_t t1 = 0;

	play_countdown_beep();
	render_scroll_tile_layers();
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		unk_106012 &= 0xFFFF0000u;
		unk_106016 &= 0xFFFF0000u;
		unk_1040F8 = 0xFFFB13B0u;
		unk_1040FC = 0x4EC5u;
		unk_10400A = 0x34u;
		unk_10400B++;
	}
}

/* Plays the countdown beep, renders the scroll tile layers, and counts down a timer; when it expires it
   sets the scroll and text pointer to the tally name text and advances the boss sub-state. */
void advance_boss_name_phase(void)
{
	uint8_t t1 = 0;

	play_countdown_beep();
	render_scroll_tile_layers();
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		unk_106012 &= 0xFFFF0000u;
		unk_106016 &= 0xFFFF0000u;
		unk_1040F8 = 0xFFFAAAA8u;
		unk_1040FC = tally_name_texts_0_ADDRESS + 0xCu;
		unk_10400A = 0x30u;
		unk_10400B++;
	}
}

/* Plays the countdown beep, renders the tile layers, and when the wave timer reaches one, reloads the
   timer, advances the wave counter, and resets the group speed fields. */
void play_countdown_and_advance_wave(void)
{
	uint8_t t1 = 0;

	play_countdown_beep();
	render_scroll_tile_layers();
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		unk_106012 &= 0xFFFF0000u;
		unk_106016 &= 0xFFFF0000u;
		unk_1040F8 = 0xFFFA2E88u;
		unk_1040FC = 0x5D18u;
		unk_10400A = 0x2Cu;
		unk_10400B++;
	}
}

/* Plays the countdown beep, renders the tile layers, and when the wave timer reaches one, reloads the
   timer with a different speed offset, advances the wave counter, and resets the group speed fields. */
void play_countdown_and_advance_wave_variant(void)
{
	uint8_t t1 = 0;

	play_countdown_beep();
	render_scroll_tile_layers();
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		unk_106012 &= 0xFFFF0000u;
		unk_106016 &= 0xFFFF0000u;
		unk_1040F8 = 0xFFF99998u;
		unk_1040FC = 0x6668u;
		unk_10400A = 0x28u;
		unk_10400B++;
	}
}

/* Plays the countdown beep, renders the tile layers, and when the wave timer reaches one, removes a
   palette lookup entry and clears the associated flag. */
void countdown_and_remove_palette_entry(void)
{
	uint32_t entry_list = 0;
	uint8_t t1 = 0;

	play_countdown_beep();
	render_scroll_tile_layers();
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 != 1u)
		return;
	entry_list = colour_cycles_010f70_ADDRESS;
	remove_palette_lookup_entry(entry_list);
	unk_106157 = 0u;
}

/* Decrements the countdown timer and, when it reaches one, plays a sound and reloads the timer to
   continue the countdown. */
void play_countdown_beep(void)
{
	uint8_t sound_byte = 0;
	uint8_t t1 = 0;

	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 == 1u)
	{
		sound_byte = 0x69u;
		queue_or_play_sound(sound_byte, 0u);
		unk_10400C = 0x24u;
	}
}

/* Copies the next palette record from the palette table into palette RAM, cycling through four records. */
void copy_next_palette_record(uint32_t *p_palette_record_index, uint32_t *p_carry)
{
	uint16_t palette_record_index = (uint16_t)*p_palette_record_index;
	uint32_t carry = *p_carry;
	uint32_t a6 = 0, d7 = 0, ignored = 0, ignored_2 = 0;

	a6 = palette_table_06d6c0[palette_record_index & 0x3FFFu];
	d7 = (uint16_t)(int8_t)unk_105800 * 6u;
	unk_105800++;
	a6 += (int16_t)d7;
	copy_palette_from_record(a6, &ignored, &d7, &ignored_2);
	carry = unk_105800 < 4u;
	*p_palette_record_index = d7;
	*p_carry = carry;
}

/* Sets the K053251 priority register to layer 4 with value 0x25. */
void set_priority_layer_four(void)
{
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x25u);
}

/* Fills a range of palette entries with black and sets the video layer priorities. */
uint32_t fill_palette_with_black(void)
{
	uint32_t a4 = 0, colour = 0;

	colour = 0u;
	a4 = fill_palette_range(colour);
	io_write8(PRIORITY_5C0713, 0xCu);
	io_write8(PRIORITY_5C0715, 0x36u);
	return a4;
}

/* Sets the K053251 priority register to layer 4 with value 0x36. */
void set_priority_layer_four_alt(void)
{
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x36u);
}

/* Fills a range of palette entries with white and sets the video layer priorities. */
uint32_t fill_palette_with_white(void)
{
	uint32_t a4 = 0, colour = 0;

	colour = 0x7FFF7FFFu;
	a4 = fill_palette_range(colour);
	io_write8(PRIORITY_5C0713, 0xCu);
	io_write8(PRIORITY_5C0715, 0x36u);
	return a4;
}

/* Sets the K053251 priority register to layer 4 with value 0x3F. */
void set_priority_layer_four_max(void)
{
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x3Fu);
}

/* Fills 31 consecutive palette entries starting at offset 0xC00 with the given colour value. */
uint32_t fill_palette_range(uint32_t colour)
{
	uint16_t count = 0;
	uint32_t a4 = 0;
	uint16_t t1 = 0;

	a4 = PALETTE_RAM + 0xC00u;
	count = 0x1Fu;
	do
	{
		io_write32(a4, colour);
		a4 += 4u;
		io_write32(a4, colour);
		a4 += 4u;
		io_write32(a4, colour);
		a4 += 4u;
		io_write32(a4, colour);
		a4 += 4u;
		io_write32(a4, colour);
		a4 += 4u;
		io_write32(a4, colour);
		a4 += 4u;
		io_write32(a4, colour);
		a4 += 4u;
		io_write32(a4, colour);
		t1 = count - 1u;
		count = t1;
		a4 += 4u;
	} while (t1 != 0xFFFFu);
	return a4;
}

/* Reads compressed palette records from the source, expands each entry into multiple palette RAM writes,
   and returns the updated offsets and address. */
void decompress_palette_records(uint32_t source, uint32_t *p_count, uint32_t *p_palette_offset, uint32_t *p_result, uint32_t *p_palette_ram_address)
{
	uint16_t count = (uint16_t)*p_count;
	uint16_t palette_offset = (uint16_t)*p_palette_offset;
	uint32_t palette_ram_address = *p_palette_ram_address;
	uint32_t carry = 0, extend = 0;
	uint16_t count_2 = 0, d1 = 0, d4 = 0, d7 = 0;
	uint32_t a3 = 0, a4 = 0, a6 = 0, result = 0;
	uint16_t t1 = 0, t8 = 0, t9 = 0;
	uint32_t t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	result = clear_palette_banks(result);
	t1 = mem_read16(source);
	count_2 = t1;
	source += 2u;
	if (t1 != 0u)
	{
		carry = count_2 == 0u;
		extend = carry;
		count_2--;
		d1 = mem_read16(source);
		r67 = d1;
		unk_105802 = m68k_shift(M68K_LSL, 1u, d1 & 0x3Fu, extend, 16);
		a3 = source + 2u;
		a4 = 0x105300u;
		do
		{
			read_palette_record_entry(&a3, &palette_ram_address);
			a6 = mem_read32(a3);
			mem_write32(a4, palette_ram_address);
			count = 0xFu;
			a3 += 4u;
			a4 += 4u;
			do
			{
				result = mem_read16(a6);
				r82 = result;
				palette_offset = mem_read16(palette_ram_address);
				r79 = palette_offset;
				d7 = (result << 8) & 0x1F00u;
				d4 = ((uint32_t)palette_offset << 8) & 0x1F00u;
				t2 = a4;
				a4 += 2u;
				mem_write16(t2, d4);
				carry = d7 < d4;
				extend = carry;
				t3 = a4;
				a4 += 2u;
				mem_write16(t3, m68k_shift(M68K_ASR, (uint16_t)(d7 - d4), d1 & 0x3Fu, extend, 16));
				d7 = (result << 3) & 0x1F00u;
				d4 = ((uint32_t)palette_offset << 3) & 0x1F00u;
				t4 = a4;
				a4 += 2u;
				mem_write16(t4, d4);
				carry = d7 < d4;
				extend = carry;
				t5 = a4;
				a4 += 2u;
				mem_write16(t5, m68k_shift(M68K_ASR, (uint16_t)(d7 - d4), d1 & 0x3Fu, extend, 16));
				d7 = (result >> 2) & 0x1F00u;
				d4 = (palette_offset >> 2) & 0x1F00u;
				r76 = d4;
				t6 = a4;
				a4 += 2u;
				mem_write16(t6, d4);
				carry = d7 < d4;
				extend = carry;
				t7 = a4;
				a4 += 2u;
				mem_write16(t7, m68k_shift(M68K_ASR, (uint16_t)(d7 - d4), d1 & 0x3Fu, extend, 16));
				t8 = count - 1u;
				count = t8;
				r74 = count;
				a6 += 2u;
				palette_ram_address += 2u;
			} while (t8 != 0xFFFFu);
			t9 = count_2 - 1u;
			count_2 = t9;
		} while (t9 != 0xFFFFu);
	}
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_palette_offset = (*p_palette_offset & 0xFFFF0000u) | palette_offset;
	*p_result = (*p_result & 0xFFFF0000u) | (result & 0xFFFFu);
	*p_palette_ram_address = palette_ram_address;
}

/* Reads a palette record entry, stores the raw word, sets the palette mode, and computes the K053245
   palette RAM address from the record's colour bank and the protection word. */
void read_palette_record_entry(uint32_t *p_record_pointer, uint32_t *p_palette_ram_address)
{
	uint32_t record_pointer = *p_record_pointer;

	*p_palette_ram_address = TABLE32(palette_banks_05c358, (mem_read16(record_pointer) & 0x700u) >> 6);
	unk_105A0A = mem_read16(record_pointer);
	unk_1058FC = 0x6007u;
	*p_palette_ram_address += (int16_t)((uint32_t)io_read16(PROTECTION_1C0800) << 5);
	record_pointer += 2u;
	*p_record_pointer = record_pointer;
}

/* Clears a block of palette RAM entries starting at the palette bank base, writing zero words at each
   entry until the requested count is reached. */
uint32_t clear_palette_banks(uint32_t count)
{
	uint32_t a4 = 0, d7 = 0;
	uint16_t t1 = 0;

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

/* Loads the colour palette for the current stage from the predefined palette record into the palette
   RAM. */
void load_stage_palette(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, record = 0;

	record = palette_record_00dea4_ADDRESS;
	copy_palette_from_record(record, &ignored, &ignored_2, &ignored_3);
}
