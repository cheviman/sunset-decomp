/**
 *    Name:        video/palettes.c
 *    Description: the palettes: requests, fades, colour cycles and their effects
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    09-12-2026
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
	uint16_t color_data_word = 0, count_2 = 0, d6 = 0, d7 = 0, entry_color_scaled = 0, previous_color_scaled = 0, shift_amount = 0;
	uint32_t color_data_ptr = 0, entry_list_cursor = 0, last_shifted_word = 0, vram_write_ptr = 0;
	uint16_t entry_count = 0, color_index = 0, remaining_entries = 0;
	uint32_t first_color_word_ptr = 0, first_shifted_word_ptr = 0, second_color_word_ptr = 0, second_shifted_word_ptr = 0, third_color_word_ptr = 0, third_shifted_word_ptr = 0;

	last_shifted_word = reset_sprite_ram_buffer(last_shifted_word);
	entry_count = mem_read16(entry_list);
	count_2 = entry_count;
	entry_list += 2u;
	if (entry_count != 0u)
	{
		carry = count_2 == 0u;
		extend = carry;
		count_2--;
		shift_amount = mem_read16(entry_list);
		probe_y_0_15 = shift_amount;
		palette_blend_steps = m68k_shift(M68K_LSL, 1u, shift_amount & 0x3Fu, extend, 16);
		entry_list_cursor = entry_list + 2u;
		vram_write_ptr = 0x105300u;
		do
		{
			get_palette_tile_pointer(&entry_list_cursor, &tile_pointer);
			color_data_ptr = mem_read32(entry_list_cursor);
			mem_write32(vram_write_ptr, tile_pointer);
			count = 0xFu;
			entry_list_cursor += 4u;
			vram_write_ptr += 4u;
			do
			{
				color_data_word = mem_read16(color_data_ptr);
				probe_tile_kind_0_15 = color_data_word;
				last_palette_word = mem_read16(tile_pointer);
				ground_distance_0_7 = last_palette_word;
				previous_color_scaled = ((uint32_t)last_palette_word << 8) & 0x1F00u;
				first_color_word_ptr = vram_write_ptr;
				vram_write_ptr += 2u;
				mem_write16(first_color_word_ptr, previous_color_scaled);
				entry_color_scaled = ((uint32_t)color_data_word << 8) & 0x1F00u;
				carry = entry_color_scaled < previous_color_scaled;
				extend = carry;
				first_shifted_word_ptr = vram_write_ptr;
				vram_write_ptr += 2u;
				mem_write16(first_shifted_word_ptr, m68k_shift(M68K_ASR, (uint16_t)(entry_color_scaled - previous_color_scaled), shift_amount & 0x3Fu, extend, 16));
				d7 = ((uint32_t)last_palette_word << 3) & 0x1F00u;
				second_color_word_ptr = vram_write_ptr;
				vram_write_ptr += 2u;
				mem_write16(second_color_word_ptr, d7);
				d6 = ((uint32_t)color_data_word << 3) & 0x1F00u;
				carry = d6 < d7;
				extend = carry;
				second_shifted_word_ptr = vram_write_ptr;
				vram_write_ptr += 2u;
				mem_write16(second_shifted_word_ptr, m68k_shift(M68K_ASR, (uint16_t)(d6 - d7), shift_amount & 0x3Fu, extend, 16));
				d7 = (last_palette_word >> 2) & 0x1F00u;
				third_color_word_ptr = vram_write_ptr;
				vram_write_ptr += 2u;
				mem_write16(third_color_word_ptr, d7);
				last_shifted_word = (color_data_word >> 2) & 0x1F00u;
				carry = last_shifted_word < d7;
				extend = carry;
				last_shifted_word = m68k_shift(M68K_ASR, (uint16_t)(last_shifted_word - d7), shift_amount & 0x3Fu, extend, 16);
				fetch_x_offset_0_7 = last_shifted_word;
				third_shifted_word_ptr = vram_write_ptr;
				vram_write_ptr += 2u;
				mem_write16(third_shifted_word_ptr, last_shifted_word);
				color_index = count - 1u;
				count = color_index;
				probe_tile_number_8_15 = count;
				color_data_ptr += 2u;
				tile_pointer += 2u;
			} while (color_index != 0xFFFFu);
			remaining_entries = count_2 - 1u;
			count_2 = remaining_entries;
		} while (remaining_entries != 0xFFFFu);
	}
	probe_x_8_15 = count_2;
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
void update_sprite_ram_words(uint32_t *p_count, uint32_t *p_packed_nybbles, uint32_t *p_next_write_ptr, uint32_t *p_update_complete)
{
	uint16_t count = (uint16_t)*p_count;
	uint16_t packed_nybbles = (uint16_t)*p_packed_nybbles;
	uint32_t next_write_ptr = *p_next_write_ptr;
	uint32_t update_complete = *p_update_complete;
	uint16_t d7 = 0, word_accumulator = 0;
	uint32_t sprite_read_ptr = 0;
	uint16_t remaining_words = 0, remaining_blend_steps = 0;

	if (palette_blend_steps == 0u)
		update_complete = 1u;
	else
	{
		sprite_read_ptr = 0x105300u;
		do
		{
			next_write_ptr = mem_read32(sprite_read_ptr);
			sprite_read_ptr += 4u;
			if (next_write_ptr == 0u)
				sprite_read_ptr += 0xC0u;
			else
			{
				count = 0xFu;
				do
				{
					word_accumulator = mem_read16(sprite_read_ptr);
					sprite_read_ptr += 2u;
					word_accumulator += mem_read16(sprite_read_ptr);
					sprite_read_ptr += 2u;
					mem_write16(sprite_read_ptr - 4u, word_accumulator);
					packed_nybbles = word_accumulator >> 8;
					d7 = mem_read16(sprite_read_ptr);
					sprite_read_ptr += 2u;
					d7 += mem_read16(sprite_read_ptr);
					sprite_read_ptr += 2u;
					mem_write16(sprite_read_ptr - 4u, d7);
					packed_nybbles |= (d7 & 0x1F00u) >> 3;
					d7 = mem_read16(sprite_read_ptr);
					sprite_read_ptr += 2u;
					d7 += mem_read16(sprite_read_ptr);
					sprite_read_ptr += 2u;
					mem_write16(sprite_read_ptr - 4u, d7);
					packed_nybbles |= (d7 & 0x1F00u) << 2;
					fetch_x_offset_0_7 = packed_nybbles;
					mem_write16(next_write_ptr, packed_nybbles);
					remaining_words = count - 1u;
					count = remaining_words;
					probe_tile_number_8_15 = count;
					next_write_ptr += 2u;
				} while (remaining_words != 0xFFFFu);
			}
		} while (sprite_read_ptr < 0x105798u);
		remaining_blend_steps = palette_blend_steps;
		update_complete = remaining_blend_steps == 0u;
		palette_blend_steps = remaining_blend_steps - 1u;
		if (remaining_blend_steps == 1u)
			update_complete = 1u;
	}
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_packed_nybbles = (*p_packed_nybbles & 0xFFFF0000u) | packed_nybbles;
	*p_next_write_ptr = next_write_ptr;
	*p_update_complete = update_complete;
}

/* Clears the sprite RAM buffer by writing zero into every five-word slot. */
uint32_t reset_sprite_ram_buffer(uint32_t count)
{
	uint32_t sprite_ram_address = 0, sprite_ram_data = 0;
	uint16_t remaining = 0;

	palette_blend_steps = 0u;
	sprite_ram_address = 0x105300u;
	count = (count & ~0xFFFFu) | 5u;
	sprite_ram_data = 0u;
	do
	{
		mem_write32(sprite_ram_address, sprite_ram_data);
		sprite_ram_address += 0xC4u;
		remaining = count - 1u;
		count = (count & ~0xFFFFu) | remaining;
	} while (remaining != 0xFFFFu);
	fetch_x_offset_0_7 = count;
	return count;
}

/* Builds the palette lookup table for the current bank from the palette table entry if it is not empty. */
void build_current_palette_table(void)
{
	uint32_t palette_entry = 0;

	palette_entry = palette_table_00d16a[stage_number];
	if (mem_read16(palette_entry) == 0u)
		return;
	build_palette_lookup_table(palette_entry);
}

/* Walks the entry list and fills a ten-byte-per-slot lookup table with palette colour words and tile
   addresses, marking entries with the highlight bit when the bank is zero. */
void build_palette_lookup_table(uint32_t entry_list)
{
	uint16_t colour_word = 0, count = 0;
	uint32_t entry_reader = 0, lookup_table_head = 0, palette_bank = 0, palette_entry = 0, video_ram_address = 0;
	uint16_t entry_count = 0, slots_remaining = 0;

	entry_count = mem_read16(entry_list);
	count = entry_count;
	entry_list += 2u;
	if (entry_count == 0u)
		return;
	count--;
	lookup_table_head = 0x104736u;
	entry_reader = entry_list;
	do
	{
		palette_entry = mem_read32(entry_reader);
		entry_reader += 4u;
		do
		{
			lookup_table_head += 0xAu;
			if (lookup_table_head >= 0x1049C0u)
				return;
		} while (mem_read8(lookup_table_head + 1u) != 0u);
		load_palette_entry(&palette_bank, &video_ram_address, &palette_entry);
		for (;;)
		{
			colour_word = mem_read16(palette_entry);
			palette_entry += 2u;
			if ((colour_word & 0x4000u) == 0u)
				break;
			palette_entry = mem_read32(palette_entry);
		}
		colour_word &= 0xFFu;
		if ((uint8_t)palette_bank == 0u)
			colour_word |= 0x2000u;
		mem_write16(lookup_table_head, colour_word);
		mem_write16(video_ram_address, mem_read16(palette_entry));
		mem_write32(lookup_table_head + 2u, palette_entry + 2u);
		mem_write32(lookup_table_head + 6u, video_ram_address);
		slots_remaining = count - 1u;
		count = slots_remaining;
	} while (slots_remaining != 0xFFFFu);
}

/* Reads a palette entry from the source record, selects the colour bank from the upper bits, and returns
   the video RAM address to write it to. */
void load_palette_entry(uint32_t *p_palette_bank, uint32_t *p_video_ram_address, uint32_t *p_source_pointer)
{
	uint32_t source_pointer = *p_source_pointer;
	uint8_t palette_bank = 0;
	uint16_t bank_offset_bits = 0;

	bank_offset_bits = mem_read8(source_pointer) & 0x30u;
	palette_bank = (uint8_t)bank_offset_bits;
	*p_video_ram_address = TABLE32(palette_banks_00ce52, bank_offset_bits >> 2) + (uint16_t)((mem_read16(source_pointer) & 0xFFFu) << 1);
	source_pointer += 2u;
	*p_palette_bank = (*p_palette_bank & 0xFFFFFF00u) | palette_bank;
	*p_source_pointer = source_pointer;
}

/* Searches the palette lookup table for the tile address matching each entry in the list and clears the
   matching slot to remove it. */
uint32_t remove_palette_lookup_entry(uint32_t entry_list)
{
	uint16_t count = 0;
	uint32_t entry_read_ptr = 0, found_tile_address = 0, ignored = 0, lookup_table_ptr = 0, source_pointer = 0;
	uint16_t remaining_entries = 0;

	count = (uint16_t)(mem_read16(entry_list) - 1u);
	lookup_table_ptr = 0x104736u;
	entry_read_ptr = entry_list + 2u;
	do
	{
		source_pointer = mem_read32(entry_read_ptr);
		entry_read_ptr += 4u;
		load_palette_entry(&ignored, &found_tile_address, &source_pointer);
		do
		{
			lookup_table_ptr += 0xAu;
			if (lookup_table_ptr >= 0x1049C0u)
				return found_tile_address;
		} while (mem_read8(lookup_table_ptr + 1u) == 0u || found_tile_address != mem_read32(lookup_table_ptr + 6u));
		mem_write8(lookup_table_ptr + 1u, 0u);
		mem_write16(lookup_table_ptr + 8u, 0u);
		mem_write16(lookup_table_ptr + 6u, 0u);
		mem_write16(lookup_table_ptr + 4u, 0u);
		mem_write16(lookup_table_ptr + 2u, 0u);
		remaining_entries = count - 1u;
		count = remaining_entries;
	} while (remaining_entries != 0xFFFFu);
	return found_tile_address;
}

/* Walks a display list of 63 entries, following pointers and flags to copy word values into a buffer and
   track which entries are active. */
uint32_t process_display_list(uint32_t count)
{
	uint8_t control_byte = 0;
	uint32_t data_write_ptr = 0, entry_base_ptr = 0, list_read_ptr = 0;
	uint8_t entry_timer = 0;
	uint16_t remaining = 0;

	display_list_bits = 0u;
	entry_base_ptr = 0x104740u;
	count = (count & ~0xFFFFu) | 0x3Fu;
	do
	{
		if (mem_read8(entry_base_ptr + 1u) != 0u)
		{
			entry_timer = mem_read8(entry_base_ptr + 1u);
			mem_write8(entry_base_ptr + 1u, entry_timer - 1u);
			if (entry_timer == 1u)
			{
				list_read_ptr = mem_read32(entry_base_ptr + 2u);
				data_write_ptr = mem_read32(entry_base_ptr + 6u);
				for (;;)
				{
					control_byte = mem_read8(list_read_ptr);
					probe_tile_kind_0_15 = control_byte;
					display_list_bits |= control_byte & 0xFu;
					if ((control_byte & 0x80u) != 0u)
					{
						mem_write8(entry_base_ptr + 1u, 0u);
						break;
					}
					if ((control_byte & 0x40u) != 0u)
					{
						list_read_ptr = mem_read32(list_read_ptr + 2u);
						continue;
					}
					if ((control_byte & 0x20u) != 0u)
						break;
					if ((control_byte & 0x10u) != 0u)
						mem_write8(entry_base_ptr, mem_read8(entry_base_ptr) ^ 0x10u);
					mem_write8(entry_base_ptr + 1u, mem_read8(list_read_ptr + 1u));
					mem_write16(data_write_ptr, mem_read16(list_read_ptr + 2u));
					if ((mem_read8(entry_base_ptr) & 0x10u) != 0u)
						list_read_ptr -= 4u;
					else
						list_read_ptr += 4u;
					mem_write32(entry_base_ptr + 2u, list_read_ptr);
					break;
				}
			}
		}
		entry_base_ptr += 0xAu;
		remaining = count - 1u;
		count = (count & ~0xFFFFu) | remaining;
	} while (remaining != 0xFFFFu);
	probe_tile_number_8_15 = count;
	return count;
}

/* Processes the display text entries, counting down timers and copying characters from linked lists into
   their slots while tracking a flag. */
void process_display_text_entries(void)
{
	uint8_t entry_byte = 0;
	uint16_t count = 0;
	uint32_t char_data_ptr = 0, linked_entry_ptr = 0, text_entry_ptr = 0;
	uint8_t entry_timer = 0;
	uint16_t slots_remaining = 0;

	display_list_bits = 0u;
	text_entry_ptr = 0x104740u;
	count = 0x3Fu;
	do
	{
		if ((mem_read8(text_entry_ptr) & 0x20u) != 0u && mem_read8(text_entry_ptr + 1u) != 0u)
		{
			entry_timer = mem_read8(text_entry_ptr + 1u);
			mem_write8(text_entry_ptr + 1u, entry_timer - 1u);
			if (entry_timer == 1u)
			{
				linked_entry_ptr = mem_read32(text_entry_ptr + 2u);
				char_data_ptr = mem_read32(text_entry_ptr + 6u);
				for (;;)
				{
					entry_byte = mem_read8(linked_entry_ptr);
					display_list_bits |= entry_byte & 0xFu;
					if ((entry_byte & 0x80u) != 0u)
					{
						mem_write8(text_entry_ptr + 1u, 0u);
						break;
					}
					if ((entry_byte & 0x40u) != 0u)
					{
						linked_entry_ptr = mem_read32(linked_entry_ptr + 2u);
						continue;
					}
					if ((entry_byte & 0x20u) != 0u)
						break;
					if ((entry_byte & 0x10u) != 0u)
						mem_write8(text_entry_ptr, mem_read8(text_entry_ptr) ^ 0x10u);
					mem_write8(text_entry_ptr + 1u, mem_read8(linked_entry_ptr + 1u));
					mem_write16(char_data_ptr, mem_read16(linked_entry_ptr + 2u));
					if ((mem_read8(text_entry_ptr) & 0x10u) != 0u)
						linked_entry_ptr -= 4u;
					else
						linked_entry_ptr += 4u;
					mem_write32(text_entry_ptr + 2u, linked_entry_ptr);
					break;
				}
			}
		}
		text_entry_ptr += 0xAu;
		slots_remaining = count - 1u;
		count = slots_remaining;
	} while (slots_remaining != 0xFFFFu);
}

/* Copies one palette bank from the table selected by the current bank index and step position, advancing
   the step counter. */
uint32_t load_next_palette_bank(void)
{
	uint32_t more_palette_banks = 0;
	uint8_t bank_mask = 0;
	uint16_t d7 = 0, step_shifted = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, palette_bank_address = 0;

	step_shifted = stage_number;
	step_shifted = (uint8_t)((uint32_t)step_shifted << 2);
	palette_bank_address = palette_table_00d3c2[step_shifted / 4u];
	d7 = palette_load_step;
	d7 = (uint8_t)((uint32_t)d7 << 1);
	palette_load_step++;
	bank_mask = (uint8_t)palette_step_bits_00d000[d7 / 2u];
	d7 = (uint8_t)((uint32_t)d7 << 1);
	palette_bank_address += d7;
	copy_palette_banks_by_mask(bank_mask, palette_bank_address, &ignored, &ignored_2, &ignored_3);
	more_palette_banks = palette_load_step < 4u;
	return more_palette_banks;
}

/* Copies one palette bank from an alternate table selected by the current bank index and step position,
   advancing the step counter. */
uint32_t load_next_palette_bank_alt(void)
{
	uint32_t palette_steps_left = 0;
	uint8_t bank_mask = 0;
	uint16_t d7 = 0, palette_lookup_offset = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, palette_source_address = 0;

	palette_lookup_offset = stage_number;
	palette_lookup_offset = (uint8_t)((uint32_t)palette_lookup_offset << 2);
	palette_source_address = palette_table_00d18a[palette_lookup_offset / 4u];
	d7 = palette_load_step;
	d7 = (uint8_t)((uint32_t)d7 << 1);
	palette_load_step++;
	bank_mask = (uint8_t)palette_step_bits_00d046[d7 / 2u];
	d7 = (uint8_t)((uint32_t)d7 << 1);
	palette_source_address += d7;
	copy_palette_banks_by_mask(bank_mask, palette_source_address, &ignored, &ignored_2, &ignored_3);
	palette_steps_left = palette_load_step < 4u;
	return palette_steps_left;
}

/* Reads a bank mask from the start of a palette record and copies the palette entries into the palette
   RAM banks selected by that mask. */
void copy_palette_from_record(uint32_t record, uint32_t *p_entry_count, uint32_t *p_fill_mask, uint32_t *p_first_entry)
{
	uint8_t bank_mask = 0;

	probe_tile_kind_0_15 = mem_read16(record);
	bank_mask = (uint8_t)(probe_tile_kind_0_15 & 0xFFu);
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
		tile_ram_cursor = PALETTE_RAM + 0xC00u;
		ground_distance_0_7 = 0x1Fu;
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
	tile_ram_cursor = dest;
	ground_distance_0_7 = count;
	*p_source_list += 4u;
	copy_display_entries(dest, &count, p_first_entry);
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
}

/* Copies display entries from the source list to the destination buffer, advancing both pointers by the
   entry size for each remaining count. */
void copy_display_entries(uint32_t dest, uint32_t *p_count, uint32_t *p_src)
{
	uint16_t count = (uint16_t)*p_count;
	uint32_t src_read_offset = 0;
	uint16_t next_count = 0;
	uint32_t src_entry_word0 = 0, dest_entry_word0 = 0, src_entry_word1 = 0, dest_entry_word1 = 0, src_entry_word2 = 0, dest_entry_word2 = 0, src_entry_word3 = 0, dest_entry_word3 = 0, src_entry_word4 = 0, src_entry_word5 = 0, src_entry_word6 = 0, dest_entry_word5 = 0, src_entry_word7 = 0, dest_entry_word6 = 0, src_entry_word8 = 0, dest_entry_word7 = 0;

	do
	{
		src_read_offset = mem_read32(*p_src);
		src_entry_word0 = src_read_offset;
		src_read_offset += 4u;
		dest_entry_word0 = (dest & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
		dest = ((dest & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 4u;
		mem_write32(dest_entry_word0, mem_read32(src_entry_word0));
		src_entry_word1 = src_read_offset;
		src_read_offset += 4u;
		dest_entry_word1 = dest;
		dest += 4u;
		mem_write32(dest_entry_word1, mem_read32(src_entry_word1));
		src_entry_word2 = src_read_offset;
		src_read_offset += 4u;
		dest_entry_word2 = dest;
		dest += 4u;
		mem_write32(dest_entry_word2, mem_read32(src_entry_word2));
		src_entry_word3 = src_read_offset;
		src_read_offset += 4u;
		dest_entry_word3 = dest;
		dest += 4u;
		mem_write32(dest_entry_word3, mem_read32(src_entry_word3));
		src_entry_word4 = src_read_offset;
		src_read_offset += 4u;
		src_entry_word5 = dest;
		dest += 4u;
		mem_write32(src_entry_word5, mem_read32(src_entry_word4));
		src_entry_word6 = src_read_offset;
		src_read_offset += 4u;
		dest_entry_word5 = dest;
		dest += 4u;
		mem_write32(dest_entry_word5, mem_read32(src_entry_word6));
		src_entry_word7 = src_read_offset;
		src_read_offset += 4u;
		dest_entry_word6 = dest;
		dest += 4u;
		mem_write32(dest_entry_word6, mem_read32(src_entry_word7));
		src_entry_word8 = src_read_offset;
		stage_script_place = src_read_offset + 4u;
		dest_entry_word7 = dest;
		dest += 4u;
		tile_ram_cursor = dest;
		mem_write32(dest_entry_word7, mem_read32(src_entry_word8));
		next_count = ((count & ~0xFFu) | (ground_distance_0_7 & 0xFFu)) - 1u;
		count = next_count;
		ground_distance_0_7 = count;
		*p_src += 4u;
	} while (next_count != 0xFFFFu);
	*p_count = (*p_count & 0xFFFF0000u) | count;
}

/* Unused: Copies count rows of longwords from a source list, adding a fixed offset to each value and
   writing the results into a destination table. */
void unreached_00d0c6(uint16_t count, uint32_t dest_table, uint32_t source_list)
{
	uint32_t source_list_ptr = 0, source_read_ptr = 0;
	uint16_t rows_left = 0;
	uint32_t src_entry = 0, dst_entry = 0, src_entry_1 = 0, dst_entry_1 = 0, src_entry_2 = 0, dst_entry_2 = 0, src_entry_3 = 0, dst_entry_3 = 0, src_entry_4 = 0, dst_entry_4 = 0, src_entry_5 = 0, dst_entry_5 = 0, src_entry_6 = 0, dst_entry_6 = 0, dst_entry_7 = 0;

	source_list_ptr = mem_read32(source_list);
	do
	{
		source_read_ptr = mem_read32(source_list_ptr);
		src_entry = source_read_ptr;
		source_read_ptr += 4u;
		dst_entry = dest_table;
		dest_table += 4u;
		mem_write32(dst_entry, mem_read32(src_entry) + 0x42104210u);
		src_entry_1 = source_read_ptr;
		source_read_ptr += 4u;
		dst_entry_1 = dest_table;
		dest_table += 4u;
		mem_write32(dst_entry_1, mem_read32(src_entry_1) + 0x42104210u);
		src_entry_2 = source_read_ptr;
		source_read_ptr += 4u;
		dst_entry_2 = dest_table;
		dest_table += 4u;
		mem_write32(dst_entry_2, mem_read32(src_entry_2) + 0x42104210u);
		src_entry_3 = source_read_ptr;
		source_read_ptr += 4u;
		dst_entry_3 = dest_table;
		dest_table += 4u;
		mem_write32(dst_entry_3, mem_read32(src_entry_3) + 0x42104210u);
		src_entry_4 = source_read_ptr;
		source_read_ptr += 4u;
		dst_entry_4 = dest_table;
		dest_table += 4u;
		mem_write32(dst_entry_4, mem_read32(src_entry_4) + 0x42104210u);
		src_entry_5 = source_read_ptr;
		source_read_ptr += 4u;
		dst_entry_5 = dest_table;
		dest_table += 4u;
		mem_write32(dst_entry_5, mem_read32(src_entry_5) + 0x42104210u);
		src_entry_6 = source_read_ptr;
		dst_entry_6 = dest_table;
		dest_table += 4u;
		mem_write32(dst_entry_6, mem_read32(src_entry_6) + 0x42104210u);
		dst_entry_7 = dest_table;
		dest_table += 4u;
		mem_write32(dst_entry_7, mem_read32(source_read_ptr + 4u) + 0x42104210u);
		rows_left = count - 1u;
		count = rows_left;
		source_list_ptr += 4u;
	} while (rows_left != 0xFFFFu);
}

/* Fills entries of a linked structure with a repeating mask pattern, advancing the write pointer and
   decrementing the count each iteration. */
void fill_linked_list_with_mask(uint32_t list_base, uint32_t *p_count, uint32_t *p_fill_value)
{
	uint16_t count = (uint16_t)*p_count;
	uint32_t fill_value = 0;
	uint16_t remaining_count = 0;
	uint32_t linked_entry_pointer = 0, next_linked_entry_pointer = 0;

	fill_value = 0x1F001Fu;
	do
	{
		linked_entry_pointer = LINKED(list_base, tile_ram_cursor & 0xFFFFu);
		list_base = LINKED(list_base, tile_ram_cursor & 0xFFFFu) + 4u;
		mem_write32(linked_entry_pointer, fill_value);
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
		next_linked_entry_pointer = list_base;
		list_base += 4u;
		tile_ram_cursor = list_base;
		mem_write32(next_linked_entry_pointer, fill_value);
		remaining_count = ((count & ~0xFFu) | (ground_distance_0_7 & 0xFFu)) - 1u;
		count = remaining_count;
		ground_distance_0_7 = count;
	} while (remaining_count != 0xFFFFu);
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_fill_value = fill_value;
}

/* Unused: Reads a palette bank index and an offset from the data to form a destination address, then
   copies display entries into it in a loop driven by a count read from the data header. */
void unreached_00d13c(uint32_t data)
{
	uint16_t count = 0;
	uint32_t count_2 = 0, data_read_cursor = 0, palette_dest_address = 0;
	uint16_t remaining_bank_count = 0;

	data_read_cursor = data;
	count = (uint16_t)(mem_read16(data_read_cursor) - 1u);
	data_read_cursor += 2u;
	do
	{
		palette_dest_address = palette_banks_00ce52[mem_read8(data_read_cursor) & 3u];
		data_read_cursor++;
		palette_dest_address += (uint16_t)((uint32_t)mem_read8(data_read_cursor) << 5);
		count_2 = 0u;
		tile_ram_cursor = palette_dest_address;
		ground_distance_0_7 = 0u;
		data_read_cursor++;
		copy_display_entries(palette_dest_address, &count_2, &data_read_cursor);
		remaining_bank_count = count - 1u;
		count = remaining_bank_count;
	} while (remaining_bank_count != 0xFFFFu);
}

/* Builds the palette lookup table from colour cycles and sets the transition timer, extending it when a
   long-phase flag is set. */
void start_colour_cycle_phase(void)
{
	uint32_t entry_list = 0;

	if (screen_building != 0u)
		return;
	entry_list = colour_cycles_010f70_ADDRESS;
	build_palette_lookup_table(entry_list);
	substep_timer = 0x78u;
	if (region_variant != 0u)
		substep_timer = 0xF0u;
	scene_subsubstep++;
}

/* Processes the display list, decrements the wave countdown, and when it expires loads a new object
   batch and positions sprite pairs for the next wave. */
void tick_wave_display_sequence(void)
{
	uint32_t ignored = 0, ignored_3 = 0, object_table = 0;
	uint8_t wave_countdown = 0;

	process_display_list(0u);
	wave_countdown = substep_timer;
	substep_timer = wave_countdown - 1u;
	if (wave_countdown == 1u)
	{
		layer_b_speed_x = 0x6D40;
		substep_timer = 0x96u;
		object_table = object_list_070ce2_ADDRESS;
		load_stage_object_batch_setup(object_table, &ignored, &ignored_3);
		OBJECT(SPRITE_RAM)->x_speed = -0x148;
		OBJECT(SPRITE_RAM)->scale = 0x10u;
		OBJECT(SPRITE_RAM + 0x80u)->x_speed = -0x148;
		OBJECT(SPRITE_RAM + 0x80u)->scale = 0x10u;
		OBJECT(SPRITE_RAM + 0x100u)->x_speed = -0x148;
		OBJECT(SPRITE_RAM + 0x100u)->scale = 0x10u;
		OBJECT(SPRITE_RAM + 0x180u)->x_speed = -0x148;
		OBJECT(SPRITE_RAM + 0x180u)->scale = 0x10u;
		OBJECT(SPRITE_RAM + 0x200u)->x_speed = -0x148;
		OBJECT(SPRITE_RAM + 0x200u)->scale = 0x10u;
		OBJECT(SPRITE_RAM + 0x280u)->x_speed = -0x148;
		OBJECT(SPRITE_RAM + 0x280u)->scale = 0x10u;
		OBJECT(SPRITE_RAM + 0x300u)->x_speed = -0x148;
		OBJECT(SPRITE_RAM + 0x300u)->scale = 0x10u;
		OBJECT(SPRITE_RAM + 0x380u)->x_speed = -0x148;
		OBJECT(SPRITE_RAM + 0x380u)->scale = 0x10u;
		OBJECT(SPRITE_RAM + 0x400u)->x_speed = -0x148;
		OBJECT(SPRITE_RAM + 0x400u)->scale = 0x10u;
		OBJECT(SPRITES_180480_ADDRESS)->x_speed = -0x148;
		OBJECT(SPRITES_180480_ADDRESS)->scale = 0x10u;
		OBJECT(SPRITE_RAM + 0x500u)->x_speed = -0x148;
		OBJECT(SPRITE_RAM + 0x500u)->scale = 0x10u;
		OBJECT(SPRITE_RAM + 0x580u)->x_speed = -0x148;
		OBJECT(SPRITE_RAM + 0x580u)->scale = 0x10u;
		scene_subsubstep++;
	}
}

/* Processes the display list, decrements the delay counter, and when it reaches one clears sprite
   attribute words and resets the scene state. */
void process_display_list_and_clear_sprites(void)
{
	uint8_t remaining_substeps = 0;

	process_display_list(0u);
	remaining_substeps = substep_timer;
	substep_timer = remaining_substeps - 1u;
	if (remaining_substeps != 1u)
		return;
	layer_b_speed_x = 0;
	layer_b_x &= 0xFFFF0000u;
	subsubstep_timer = 0u;
	scene_minor_step = 0x5Au;
	if (region_variant != 0u)
	{
		subsubstep_timer = 1u;
		scene_minor_step = 0xEu;
	}
	OBJECT(SPRITE_RAM)->x_speed = 0;
	OBJECT(SPRITE_RAM + 0x80u)->x_speed = 0;
	OBJECT(SPRITE_RAM + 0x100u)->x_speed = 0;
	OBJECT(SPRITE_RAM + 0x180u)->x_speed = 0;
	OBJECT(SPRITE_RAM + 0x200u)->x_speed = 0;
	OBJECT(SPRITE_RAM + 0x280u)->x_speed = 0;
	OBJECT(SPRITE_RAM + 0x300u)->x_speed = 0;
	OBJECT(SPRITE_RAM + 0x380u)->x_speed = 0;
	OBJECT(SPRITE_RAM + 0x400u)->x_speed = 0;
	OBJECT(SPRITES_180480_ADDRESS)->x_speed = 0;
	OBJECT(SPRITE_RAM + 0x500u)->x_speed = 0;
	OBJECT(SPRITE_RAM + 0x580u)->x_speed = 0;
	scene_subsubstep++;
}

/* Processes the display list, decrements the phase timer, and when it expires removes the palette lookup
   entry, plays a wave sound, and advances the wave step. */
void end_colour_cycle_phase(void)
{
	uint16_t sound_number = 0;
	uint32_t entry_list = 0;
	uint16_t combined_phase_timer = 0;
	uint32_t subsubstep_timer_halfword = 0;

	process_display_list(0u);
	combined_phase_timer = (((uint32_t)subsubstep_timer << 8u) | scene_minor_step);
	subsubstep_timer_halfword = combined_phase_timer - 1u;
	subsubstep_timer = (uint8_t)(subsubstep_timer_halfword >> 8u);
	scene_minor_step = (uint8_t)subsubstep_timer_halfword;
	if (combined_phase_timer != 1u)
		return;
	entry_list = colour_cycles_010f70_ADDRESS;
	remove_palette_lookup_entry(entry_list);
	boss_encounter_state++;
	sound_number = 0u;
	play_wave_sound(sound_number);
	scene_subsubstep++;
}

/* Sets up the scroll layer pointers and initial values when the layer is not yet active. */
void init_scroll_layer_pointers(void)
{
	if (screen_building == 0u)
	{
		layer_a_speed_x = -0x49250;
		layer_a_speed_y = 0x4925;
		AT32(layer_a_progress, -2) = scroll_list_070436_ADDRESS;
		layer_b_progress = scroll_list_0707da_ADDRESS;
		substep_timer = 0x38u;
		scene_subsubstep++;
		subsubstep_timer = 1u;
	}
}

/* Plays the countdown beep, renders the scroll tile layers, and counts down a frame timer; when it
   expires it sets the scroll position and text pointer to the stage name and advances the boss
   sub-state. */
void advance_boss_countdown_phase(void)
{
	uint8_t countdown_frames_remaining = 0;

	play_countdown_beep();
	render_scroll_tile_layers();
	countdown_frames_remaining = substep_timer;
	substep_timer = countdown_frames_remaining - 1u;
	if (countdown_frames_remaining == 1u)
	{
		layer_a_x &= 0xFFFF0000u;
		layer_a_y &= 0xFFFF0000u;
		layer_a_speed_x = -0x4EC50;
		layer_a_speed_y = 0x4EC5;
		substep_timer = 0x34u;
		scene_subsubstep++;
	}
}

/* Plays the countdown beep, renders the scroll tile layers, and counts down a timer; when it expires it
   sets the scroll and text pointer to the tally name text and advances the boss sub-state. */
void advance_boss_name_phase(void)
{
	uint8_t remaining = 0;

	play_countdown_beep();
	render_scroll_tile_layers();
	remaining = substep_timer;
	substep_timer = remaining - 1u;
	if (remaining == 1u)
	{
		layer_a_x &= 0xFFFF0000u;
		layer_a_y &= 0xFFFF0000u;
		layer_a_speed_x = -0x55558;
		layer_a_speed_y = 0x5558;
		substep_timer = 0x30u;
		scene_subsubstep++;
	}
}

/* Plays the countdown beep, renders the tile layers, and when the wave timer reaches one, reloads the
   timer, advances the wave counter, and resets the group speed fields. */
void play_countdown_and_advance_wave(void)
{
	uint8_t remaining_timer = 0;

	play_countdown_beep();
	render_scroll_tile_layers();
	remaining_timer = substep_timer;
	substep_timer = remaining_timer - 1u;
	if (remaining_timer == 1u)
	{
		layer_a_x &= 0xFFFF0000u;
		layer_a_y &= 0xFFFF0000u;
		layer_a_speed_x = -0x5D178;
		layer_a_speed_y = 0x5D18;
		substep_timer = 0x2Cu;
		scene_subsubstep++;
	}
}

/* Plays the countdown beep, renders the tile layers, and when the wave timer reaches one, reloads the
   timer with a different speed offset, advances the wave counter, and resets the group speed fields. */
void play_countdown_and_advance_wave_variant(void)
{
	uint8_t saved_substep_timer = 0;

	play_countdown_beep();
	render_scroll_tile_layers();
	saved_substep_timer = substep_timer;
	substep_timer = saved_substep_timer - 1u;
	if (saved_substep_timer == 1u)
	{
		layer_a_x &= 0xFFFF0000u;
		layer_a_y &= 0xFFFF0000u;
		layer_a_speed_x = -0x66668;
		layer_a_speed_y = 0x6668;
		substep_timer = 0x28u;
		scene_subsubstep++;
	}
}

/* Plays the countdown beep, renders the tile layers, and when the wave timer reaches one, removes a
   palette lookup entry and clears the associated flag. */
void countdown_and_remove_palette_entry(void)
{
	uint32_t entry_list = 0;
	uint8_t remaining = 0;

	play_countdown_beep();
	render_scroll_tile_layers();
	remaining = substep_timer;
	substep_timer = remaining - 1u;
	if (remaining != 1u)
		return;
	entry_list = colour_cycles_010f70_ADDRESS;
	remove_palette_lookup_entry(entry_list);
	boss_encounter_state = 0u;
}

/* Decrements the countdown timer and, when it reaches one, plays a sound and reloads the timer to
   continue the countdown. */
void play_countdown_beep(void)
{
	uint8_t sound_byte = 0;
	uint8_t saved_substep_timer = 0;

	saved_substep_timer = subsubstep_timer;
	subsubstep_timer = saved_substep_timer - 1u;
	if (saved_substep_timer == 1u)
	{
		sound_byte = 0x69u;
		queue_or_play_sound(sound_byte, 0u);
		subsubstep_timer = 0x24u;
	}
}

/* Copies the next palette record from the palette table into palette RAM, cycling through four records. */
void copy_next_palette_record(uint32_t *p_palette_record_index, uint32_t *p_more_palette_records)
{
	uint16_t palette_record_index = (uint16_t)*p_palette_record_index;
	uint32_t more_palette_records = *p_more_palette_records;
	uint32_t ignored = 0, ignored_2 = 0, palette_byte_offset = 0, palette_entry_address = 0;

	palette_entry_address = palette_table_06d6c0[palette_record_index & 0x3FFFu];
	palette_byte_offset = (uint16_t)(int8_t)palette_load_step * 6u;
	palette_load_step++;
	palette_entry_address += (int16_t)palette_byte_offset;
	copy_palette_from_record(palette_entry_address, &ignored, &palette_byte_offset, &ignored_2);
	more_palette_records = palette_load_step < 4u;
	*p_palette_record_index = palette_byte_offset;
	*p_more_palette_records = more_palette_records;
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
	uint32_t colour = 0, last_palette_result = 0;

	colour = 0u;
	last_palette_result = fill_palette_range(colour);
	io_write8(PRIORITY_5C0713, 0xCu);
	io_write8(PRIORITY_5C0715, 0x36u);
	return last_palette_result;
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
	uint32_t colour = 0, last_palette_index = 0;

	colour = 0x7FFF7FFFu;
	last_palette_index = fill_palette_range(colour);
	io_write8(PRIORITY_5C0713, 0xCu);
	io_write8(PRIORITY_5C0715, 0x36u);
	return last_palette_index;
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
	uint32_t palette_write_addr = 0;
	uint16_t remaining_entries = 0;

	palette_write_addr = PALETTE_RAM + 0xC00u;
	count = 0x1Fu;
	do
	{
		io_write32(palette_write_addr, colour);
		palette_write_addr += 4u;
		io_write32(palette_write_addr, colour);
		palette_write_addr += 4u;
		io_write32(palette_write_addr, colour);
		palette_write_addr += 4u;
		io_write32(palette_write_addr, colour);
		palette_write_addr += 4u;
		io_write32(palette_write_addr, colour);
		palette_write_addr += 4u;
		io_write32(palette_write_addr, colour);
		palette_write_addr += 4u;
		io_write32(palette_write_addr, colour);
		palette_write_addr += 4u;
		io_write32(palette_write_addr, colour);
		remaining_entries = count - 1u;
		count = remaining_entries;
		palette_write_addr += 4u;
	} while (remaining_entries != 0xFFFFu);
	return palette_write_addr;
}

/* Reads compressed palette records from the source, expands each entry into multiple palette RAM writes,
   and returns the updated offsets and address. */
void decompress_palette_records(uint32_t source, uint32_t *p_count, uint32_t *p_palette_offset, uint32_t *p_result, uint32_t *p_palette_ram_address)
{
	uint16_t count = (uint16_t)*p_count;
	uint16_t palette_offset = (uint16_t)*p_palette_offset;
	uint32_t palette_ram_address = *p_palette_ram_address;
	uint32_t carry = 0, extend = 0;
	uint16_t blend_step_count = 0, count_2 = 0, d4 = 0, d7 = 0, extracted_color = 0, shifted_color = 0;
	uint32_t palette_data_ptr = 0, palette_write_ptr = 0, result = 0, source_read_cursor = 0;
	uint16_t record_count = 0, entry_count = 0, remaining_records = 0;
	uint32_t palette_red_entry = 0, palette_blend_entry = 0, palette_green_entry = 0, palette_blend_green_entry = 0, palette_blue_entry = 0, palette_blend_blue_entry = 0;

	result = clear_palette_banks(result);
	record_count = mem_read16(source);
	count_2 = record_count;
	source += 2u;
	if (record_count != 0u)
	{
		carry = count_2 == 0u;
		extend = carry;
		count_2--;
		blend_step_count = mem_read16(source);
		probe_y_0_15 = blend_step_count;
		palette_blend_steps = m68k_shift(M68K_LSL, 1u, blend_step_count & 0x3Fu, extend, 16);
		source_read_cursor = source + 2u;
		palette_write_ptr = 0x105300u;
		do
		{
			read_palette_record_entry(&source_read_cursor, &palette_ram_address);
			palette_data_ptr = mem_read32(source_read_cursor);
			mem_write32(palette_write_ptr, palette_ram_address);
			count = 0xFu;
			source_read_cursor += 4u;
			palette_write_ptr += 4u;
			do
			{
				result = mem_read16(palette_data_ptr);
				fetch_x_offset_0_7 = result;
				palette_offset = mem_read16(palette_ram_address);
				ground_distance_0_7 = palette_offset;
				extracted_color = (result << 8) & 0x1F00u;
				shifted_color = ((uint32_t)palette_offset << 8) & 0x1F00u;
				palette_red_entry = palette_write_ptr;
				palette_write_ptr += 2u;
				mem_write16(palette_red_entry, shifted_color);
				carry = extracted_color < shifted_color;
				extend = carry;
				palette_blend_entry = palette_write_ptr;
				palette_write_ptr += 2u;
				mem_write16(palette_blend_entry, m68k_shift(M68K_ASR, (uint16_t)(extracted_color - shifted_color), blend_step_count & 0x3Fu, extend, 16));
				d7 = (result << 3) & 0x1F00u;
				d4 = ((uint32_t)palette_offset << 3) & 0x1F00u;
				palette_green_entry = palette_write_ptr;
				palette_write_ptr += 2u;
				mem_write16(palette_green_entry, d4);
				carry = d7 < d4;
				extend = carry;
				palette_blend_green_entry = palette_write_ptr;
				palette_write_ptr += 2u;
				mem_write16(palette_blend_green_entry, m68k_shift(M68K_ASR, (uint16_t)(d7 - d4), blend_step_count & 0x3Fu, extend, 16));
				d7 = (result >> 2) & 0x1F00u;
				d4 = (palette_offset >> 2) & 0x1F00u;
				probe_tile_kind_0_15 = d4;
				palette_blue_entry = palette_write_ptr;
				palette_write_ptr += 2u;
				mem_write16(palette_blue_entry, d4);
				carry = d7 < d4;
				extend = carry;
				palette_blend_blue_entry = palette_write_ptr;
				palette_write_ptr += 2u;
				mem_write16(palette_blend_blue_entry, m68k_shift(M68K_ASR, (uint16_t)(d7 - d4), blend_step_count & 0x3Fu, extend, 16));
				entry_count = count - 1u;
				count = entry_count;
				probe_tile_number_8_15 = count;
				palette_data_ptr += 2u;
				palette_ram_address += 2u;
			} while (entry_count != 0xFFFFu);
			remaining_records = count_2 - 1u;
			count_2 = remaining_records;
		} while (remaining_records != 0xFFFFu);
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
	protection_argument = mem_read16(record_pointer);
	protection_command = 0x6007u;
	*p_palette_ram_address += (int16_t)((uint32_t)io_read16(PROTECTION_1C0800) << 5);
	record_pointer += 2u;
	*p_record_pointer = record_pointer;
}

/* Clears a block of palette RAM entries starting at the palette bank base, writing zero words at each
   entry until the requested count is reached. */
uint32_t clear_palette_banks(uint32_t count)
{
	uint32_t palette_address = 0, palette_word = 0;
	uint16_t remaining_entries = 0;

	palette_address = 0x105300u;
	count = (count & ~0xFFFFu) | 5u;
	palette_word = 0u;
	do
	{
		mem_write32(palette_address, palette_word);
		palette_address += 0xC4u;
		remaining_entries = count - 1u;
		count = (count & ~0xFFFFu) | remaining_entries;
	} while (remaining_entries != 0xFFFFu);
	fetch_x_offset_0_7 = count;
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
