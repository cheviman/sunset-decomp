/**
 *    Name:        video/texts.c
 *    Description: the texts: from the program's tables into the fixed layer, fonts and their display
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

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

/* Processes the display list and decrements a 16-bit countdown, incrementing a line counter when it
   reaches one. */
void advance_display_list_countdown(void)
{
	uint16_t t1 = 0;
	uint32_t unk_10400C_halfword = 0;

	process_display_list(0u);
	t1 = (((uint32_t)unk_10400C << 8u) | unk_10400D);
	unk_10400C_halfword = t1 - 1u;
	unk_10400C = (uint8_t)(unk_10400C_halfword >> 8u);
	unk_10400D = (uint8_t)unk_10400C_halfword;
	if (t1 == 1u)
		unk_10400B++;
}

/* Processes the display list, advances scroll offsets, and starts a new text line from the appropriate
   table once the scroll reaches a threshold. */
void update_text_scroll_position(void)
{
	uint32_t text_command = 0;

	process_display_list(0u);
	unk_1040F8 += (uint32_t)(int16_t)unk_106114 << 8;
	unk_104100 += (uint32_t)(int16_t)unk_106116 << 8;
	unk_10612E += unk_1061A0;
	unk_106130 += unk_1061A0;
	if ((int16_t)(uint16_t)(unk_1040F8 >> 16u) < (int16_t)unk_10611A)
		return;
	io_write16(SPRITES_180078, 0xFFFCu);
	io_write16(SPRITES_1800F8, 0xFFFCu);
	io_write16(SPRITES_180178, 0xFFFCu);
	text_command = data_06ad78_ADDRESS;
	if (unk_104160 != 0u)
		text_command = data_06ad26_ADDRESS;
	start_text_display(text_command);
}

/* Processes the display list, decrements the wave display counter, and on the first tick copies the text
   string table and decodes the palette entries for the wave text. */
void advance_wave_text_display(void)
{
	uint32_t entry_list = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, source_table = 0;
	uint8_t t1 = 0;

	process_display_list(0u);
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		source_table = mem_read32(unk_106158);
		copy_text_string_table(source_table);
		entry_list = fade_06f294_ADDRESS;
		decode_palette_entries(entry_list, &ignored, &ignored_2, &ignored_3, &ignored_4);
		unk_10400B++;
	}
}

/* Processes the display list, flushes sprite RAM, and when a pending update completes, loads a new line
   offset and increments the line counter. */
void flush_sprite_text_and_advance(void)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	process_display_list(0u);
	update_sprite_ram_words(&ignored, &ignored_2, &ignored_3, &carry);
	if (carry)
	{
		unk_106185 = 1u;
		unk_10400A = (uint8_t)mem_read16(unk_106158 + 4u);
		unk_10400B++;
	}
}

/* Copies a text string table from source to destination, converting each pair of ASCII-encoded bytes
   into a single byte, stopping at the 0x3F terminator. */
void copy_text_string_table(uint32_t source_table)
{
	uint8_t d6 = 0, d7 = 0;
	uint32_t a4 = 0;

	for (;;)
	{
		a4 = mem_read32(source_table);
		source_table += 4u;
		d7 = mem_read8(source_table);
		source_table++;
		for (;;)
		{
			d6 = mem_read8(source_table);
			source_table++;
			if (d6 == 0x3Fu)
				return;
			if (d6 == 0x2Fu)
				break;
			mem_write8(a4, d7);
			a4++;
			mem_write8(a4, d6 - 0x30u);
			a4++;
		}
	}
}

/* Reads a source record and expands it into a destination buffer, writing each character followed by a
   spacing byte, stopping at a terminator. */
void build_text_line(uint32_t source_data)
{
	uint8_t d6 = 0, d7 = 0;
	uint32_t a4 = 0;

	for (;;)
	{
		a4 = mem_read32(source_data);
		source_data += 4u;
		d7 = mem_read8(source_data);
		source_data++;
		for (;;)
		{
			d6 = mem_read8(source_data);
			source_data++;
			if (d6 == 0x3Fu)
				return;
			if (d6 == 0x2Fu)
				break;
			mem_write8(a4, d7);
			a4++;
			mem_write8(a4, 0x10u);
			a4++;
		}
	}
}

/* Processes the display list, decrements the wave display counter, and on the first tick decodes the
   second wave's palette entries. */
void advance_wave_palette_display(void)
{
	uint32_t entry_list = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t t1 = 0;

	process_display_list(0u);
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		entry_list = fade_06f2aa_ADDRESS;
		decode_palette_entries(entry_list, &ignored, &ignored_2, &ignored_3, &ignored_4);
		unk_10400B++;
	}
}

/* Processes the display list, flushes sprite RAM, and when a pending update completes, builds the next
   text line from a source record and starts its display. */
void build_and_display_next_text_line(void)
{
	uint32_t carry = 0;
	uint32_t a1 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, source_data = 0;

	process_display_list(0u);
	update_sprite_ram_words(&ignored, &ignored_2, &ignored_3, &carry);
	if (carry == 0u)
		return;
	a1 = unk_106158;
	source_data = mem_read32(a1);
	a1 += 6u;
	build_text_line(source_data);
	start_text_display(a1);
}

/* Reads a text command word; if it is the end marker it signals completion, otherwise stores the
   character count and advances the data pointer. */
void start_text_display(uint32_t text_command)
{
	uint16_t d0 = 0;

	d0 = mem_read16(text_command);
	text_command += 2u;
	if (d0 == 0xFFFFu)
	{
		unk_10400B++;
		unk_10400A = 0x30u;
		return;
	}
	unk_10400A = (uint8_t)d0;
	unk_106158 = text_command;
	unk_10400B = 0xFu;
}

/* Processes the display list, decrements the wave display counter, and on the first tick removes palette
   lookup entries, increments the wave counter, and plays sound zero. */
void advance_wave_fade_display(void)
{
	uint16_t sound_number = 0;
	uint32_t entry_list = 0;
	uint8_t t1 = 0;

	process_display_list(0u);
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 != 1u)
		return;
	entry_list = colour_cycles_011074_ADDRESS;
	remove_palette_lookup_entry(entry_list);
	unk_106157++;
	sound_number = 0u;
	play_wave_sound(sound_number);
	unk_10400B++;
}

/* When the wave display is not yet active, clears the text rows, sets all scroll speeds, builds the
   palette lookup table, and initialises the wave display counter. */
void init_wave_display(void)
{
	uint32_t display_base = 0, entry_list = 0;

	if (unk_1060AC == 0u)
	{
		display_base = SPRITE_RAM + 0x180u;
		clear_text_rows(display_base);
		set_all_scroll_speeds();
		entry_list = colour_cycles_011086_ADDRESS;
		build_palette_lookup_table(entry_list);
		unk_10400A = 0x32u;
		unk_10400B++;
	}
}

/* Writes a fixed value to two consecutive sixteen-bit positions spaced apart, clearing two rows of the
   text display. */
void clear_text_rows(uint32_t display_base)
{
	uint16_t count = 0, d1 = 0;
	uint16_t t1 = 0;

	d1 = 0xD0u;
	count = 2u;
	do
	{
		io_write16(display_base + 0x7Cu, d1);
		display_base += 0x80u;
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
}
