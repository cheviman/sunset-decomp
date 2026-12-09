/**
 *    Name:        video/texts.c
 *    Description: the texts: from the program's tables into the fixed layer, fonts and their display
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    09-12-2026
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
	*p_text_table = p4_lives_ADDRESS;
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
	player_record = p1_lives_ADDRESS;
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
	player_record = p2_lives_ADDRESS;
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
	player_record = p3_lives_ADDRESS;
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
	bool not_active = false, record_nonzero = false, row_pending = false, score_digits_pending = false;
	uint32_t zero = 0;
	uint8_t bcd_count = 0, sprite_rows_remaining = 0, value = 0;
	uint32_t a4 = 0, a6 = 0, credits_pointer = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, score_line_pointer = 0, source_data = 0;
	uint32_t stack = 0;
	uint8_t continue_timer = 0, inner_loop_counter = 0;

	do
	{
		do
		{
			do
			{
				do
				{
					if (not_active || row_pending || score_digits_pending || game_on == 0u)
					{
						if (not_active || !row_pending)
						{
							if (not_active || !row_pending)
							{
								if (not_active || !score_digits_pending)
									not_active = false;
							}
						}
						do
						{
							if (record_nonzero || row_pending || score_digits_pending || free_play != 0u)
							{
								if (record_nonzero || row_pending || !score_digits_pending)
								{
									if (record_nonzero || !row_pending)
									{
										if (record_nonzero || !row_pending)
										{
											record_nonzero = false;
											if (status_screen_shown != 0u)
												draw_wave_digit_string((uint8_t)player_index);
										}
									}
									row_pending = false;
									source_data = word_map_004a2a_ADDRESS;
									tile_flags = IN_PAGE(tile_flags, (uint8_t)vblank_count);
									probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFFu) | (tile_flags & 3u);
									write_sprite_data_pairs(sprite_destination, source_data);
								}
								score_digits_pending = false;
								clear_sprite_block(sprite_destination);
								a4 = sprite_destination - 0x7Au;
								if (status_setting != 0u)
								{
									if (free_play != 0u)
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
										probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFFu) | 5u;
										tile_flags = (tile_flags & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
										a4++;
										write_digit_row_bcd_only((uint8_t)tile_flags, bcd_count, &player_index, &a4, &player_record);
									}
								}
							}
							else
							{
								a6 = p1_credits_ADDRESS;
								if (status_setting != 0u)
								{
									tile_flags = player_index;
									tile_flags = (uint16_t)(tile_flags << 2);
									probe_tile_kind_0_15 = tile_flags;
									a6 = ram_addresses_004834[tile_flags / 4u];
								}
								record_nonzero = mem_read8(a6) != 0u;
								if (!record_nonzero)
								{
									if (mem_read8(player_record + 0xBu) == 0u)
									{
										if (status_screen_shown != 0u)
											draw_wave_digit_string((uint8_t)player_index);
										source_data = word_map_004a02_ADDRESS;
										tile_flags = IN_PAGE(tile_flags, (uint8_t)vblank_count);
										probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFFu) | (tile_flags & 7u);
										write_sprite_data_pairs(sprite_destination, source_data);
										clear_sprite_block(sprite_destination);
									}
									else
									{
										if (status_screen_shown != 0u)
											tile_flags = draw_character_tile((uint8_t)player_index);
										mem_write8(player_record + 0xBu, mem_read8(player_record + 0xBu) - 1u);
										source_data = word_map_004a7a_ADDRESS;
										write_sprite_data_pairs(sprite_destination, source_data);
										clear_sprite_block(sprite_destination);
									}
								}
							}
						} while (record_nonzero);
					}
					else
					{
						if (mem_read8(player_record) == 0u)
						{
							not_active = (players_continuing & shl32(1u, (int)(player_index))) == 0u;
							if (!not_active)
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
								if (zero == 0u && status_screen_shown != 0u && mem_read8(player_record + 0xBu) != 0u)
									mem_write8(player_record + 0xBu, mem_read8(player_record + 0xBu) - 1u);
								if ((vblank_count & 0x3Fu) == 0u)
								{
									continue_timer = mem_read8(player_record + 0xBu);
									mem_write8(player_record + 0xBu, continue_timer - 1u);
									if (continue_timer == 0u)
									{
										players_continuing &= ~shl32(1u, (int)(player_index));
										credits_pointer = p1_credits_ADDRESS;
										if (status_setting != 0u)
											credits_pointer = ram_addresses_004834[player_index & 0x3FFFu];
										if (mem_read8(credits_pointer) == 0u)
											slots_credited &= ~shl32(1u, (int)(player_index));
										mem_write8(player_record + 0xBu, 0x60u);
										if (status_screen_shown != 0u)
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
								if (status_screen_shown != 0u)
								{
									tile_flags = render_wave_screen_digits((uint8_t)player_index, player_record);
									row_pending = free_play != 0u;
									if (!row_pending)
									{
										a6 = p1_credits_ADDRESS;
										if (status_setting != 0u)
										{
											tile_flags = player_index;
											tile_flags = (uint16_t)(tile_flags << 2);
											probe_tile_kind_0_15 = tile_flags;
											a6 = ram_addresses_004834[tile_flags / 4u];
										}
										if (mem_read8(a6) == 0u)
										{
											source_data = word_map_004a02_ADDRESS;
											tile_flags = IN_PAGE(tile_flags, (uint8_t)vblank_count);
											probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFFu) | (tile_flags & 7u);
											write_sprite_data_pairs(sprite_destination, source_data);
											clear_sprite_block(sprite_destination);
											*p_input_flags = (*p_input_flags & 0xFFFFFF00u) | (input_flags & 0xFFu);
											*p_tile_flags = tile_flags;
											*p_player_index = player_index;
											*p_player_record = player_record;
											return;
										}
										row_pending = true;
									}
								}
								if (!row_pending)
								{
									if (!row_pending)
									{
										source_data = word_map_004aca_ADDRESS;
										write_sprite_data_pairs(sprite_destination, source_data);
										draw_score_digits_at(sprite_destination, player_record);
										score_digits_pending = true;
									}
								}
							}
						}
						if (!not_active)
						{
							if (!row_pending)
							{
								if (!row_pending)
								{
									if (!score_digits_pending)
									{
										source_data = word_map_004a52_ADDRESS;
										write_sprite_data_pairs(sprite_destination, source_data);
										tile_flags = LINKED(tile_flags, player_index);
										probe_tile_kind_0_15 = tile_flags;
										stack = player_record;
										draw_score_entry(&tile_flags, &player_index, &ignored, &ignored_2);
										player_record = stack;
										clear_sprite_block(sprite_destination);
										sprite_rows_remaining = mem_read8(player_record);
										value = 0x5Eu;
										score_line_pointer = sprite_destination - 0x78u;
										if (sprite_rows_remaining > 1u)
										{
											sprite_rows_remaining--;
											if (sprite_rows_remaining > 4u)
											{
												score_line_pointer = write_sprite_header(value, score_line_pointer);
												probe_tile_kind_0_15 &= ~0xFFu;
												tile_flags &= ~0xFFu;
												draw_digit_row_with_priority((uint8_t)tile_flags, sprite_rows_remaining, score_line_pointer, &player_index, &player_record, &ignored_2);
												*p_input_flags = (*p_input_flags & 0xFFFFFF00u) | (input_flags & 0xFFu);
												*p_tile_flags = tile_flags;
												*p_player_index = player_index;
												*p_player_record = player_record;
												return;
											}
											do
											{
												score_line_pointer = write_sprite_header(value, score_line_pointer);
												inner_loop_counter = sprite_rows_remaining;
												sprite_rows_remaining = (uint8_t)(inner_loop_counter - 1u);
											} while (inner_loop_counter != 1u);
										}
									}
								}
							}
						}
					}
				} while (not_active);
			} while (row_pending);
		} while (row_pending);
	} while (score_digits_pending);
	*p_input_flags = (*p_input_flags & 0xFFFFFF00u) | (input_flags & 0xFFu);
	*p_tile_flags = tile_flags;
	*p_player_index = player_index;
	*p_player_record = player_record;
}

/* Writes pairs of bytes from a source table to a destination buffer, stopping at a terminator and
   skipping a block on a specific marker byte. */
void write_sprite_data_pairs(uint32_t destination, uint32_t source_data)
{
	uint8_t first_byte = 0, second_byte = 0;
	uint32_t dest_write_offset = 0;
	uint32_t stack = 0;

	dest_write_offset = destination;
	stack = dest_write_offset;
	for (;;)
	{
		first_byte = mem_read8(source_data);
		source_data++;
		second_byte = mem_read8(source_data);
		source_data++;
		if (second_byte == 0xFFu)
			break;
		if (second_byte == 0xFEu)
		{
			dest_write_offset = stack + 0x80u;
			stack = dest_write_offset;
			continue;
		}
		io_write8(dest_write_offset, first_byte);
		dest_write_offset++;
		io_write8(dest_write_offset, second_byte);
		dest_write_offset++;
	}
}

/* Fills four sprite slots starting from a base address with zeros and a fixed value, then writes two
   more bytes at the end. */
void clear_sprite_block(uint32_t destination)
{
	uint16_t count = 0;
	uint32_t sprite_write_ptr = 0;
	uint16_t slot_count = 0;

	sprite_write_ptr = destination - 0x7Au;
	count = 4u;
	do
	{
		io_write8(sprite_write_ptr, 0u);
		sprite_write_ptr++;
		io_write8(sprite_write_ptr, 0x10u);
		slot_count = count - 1u;
		count = slot_count;
		sprite_write_ptr++;
	} while (slot_count != 0xFFFFu);
	io_write8(sprite_write_ptr, 0x21u);
	io_write8(sprite_write_ptr + 1u, 0x7Au);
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
	uint32_t text_cursor = 0;

	text_cursor = text_destination + 0xEu;
	tile_ram_cursor = text_cursor;
	score_value = mem_read8(score_source + 0xBu);
	priority = 4u;
	draw_score_with_font(priority, score_value, text_cursor);
}

/* Reads the bank number from the wave screen data record and draws the digit string for the wave screen. */
uint32_t render_wave_screen_digits(uint8_t tile_index, uint32_t wave_screen_data)
{
	uint8_t bank_number = 0, tile_index_2 = 0;
	uint32_t digits_result = 0;

	tile_index_2 = (uint8_t)tile_index;
	bank_number = mem_read8(wave_screen_data + 0xBu);
	digits_result = draw_wave_screen_digits(tile_index_2, bank_number);
	return digits_result;
}

/* Draws a character tile from the given index by calling the tile drawing routine and returning the
   result. */
uint32_t draw_character_tile(uint8_t char_index)
{
	uint8_t char_index_2 = 0;
	uint32_t tile_result = 0;

	char_index_2 = (uint8_t)char_index;
	tile_result = draw_char_tile_from_index(char_index_2);
	return tile_result;
}

/* Looks up a data table entry by index and draws a mixed string of character glyphs and sprite digits
   using the string drawing routine. */
void draw_wave_digit_string(uint8_t string_index)
{
	uint8_t font_index = 0, is_sprite = 0;
	uint32_t data_stream = 0, ignored = 0, string_entry = 0;

	string_entry = data_0049e8[string_index & 0x3FFFu];
	tile_ram_cursor = string_entry;
	is_sprite = 5u;
	font_index = 0u;
	data_stream = data_0049f8_ADDRESS;
	draw_mixed_digit_string(is_sprite, font_index, data_stream, &string_entry, &ignored);
}

/* Unused: Looks up a digit table entry by index and clears matching sprite digit glyphs from it. */
void unreached_0049ba(uint8_t digit_index)
{
	uint32_t data_stream = 0, digit_table_entry = 0;

	digit_table_entry = data_0049e8[(uint8_t)digit_index];
	tile_ram_cursor = digit_table_entry;
	ground_distance_0_7 = 0u;
	data_stream = data_0049f8_ADDRESS;
	clear_sprite_digits(digit_table_entry, data_stream);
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
	tile_ram_cursor = *p_hex_value;
	data_pointer += 4u;
	fetch_x_offset_0_7 = mem_read8(data_pointer);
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
	uint8_t nibble_code = 0;
	uint32_t advance_tile_data_address = 0, advance_tile_x_address = 0, nibble_tile_x_address = 0, nibble_tile_data_address = 0;

	for (;;)
	{
		nibble_code = mem_read8(*p_data_pointer);
		(*p_data_pointer)++;
		if (nibble_code == 0x3Fu)
			break;
		if (nibble_code == 0x2Fu)
		{
			read_hex_word_from_data(&hex_value, p_data_pointer, &extend);
			break;
		}
		if (nibble_code == 0x5Bu)
		{
			advance_tile_data_address = (hex_value & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
			hex_value = ((hex_value & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 1u;
			mem_write8(advance_tile_data_address, fetch_x_offset_0_7 | 1u);
			advance_tile_x_address = hex_value;
			hex_value++;
			tile_ram_cursor = hex_value;
			mem_write8(advance_tile_x_address, 0xEDu);
			continue;
		}
		carry = nibble_code < 0x30u;
		extend = carry;
		nibble_tile_x_address = (hex_value & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
		hex_value = ((hex_value & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 1u;
		mem_write8(nibble_tile_x_address, fetch_x_offset_0_7);
		nibble_tile_data_address = hex_value;
		hex_value++;
		tile_ram_cursor = hex_value;
		mem_write8(nibble_tile_data_address, nibble_code - 0x30u);
	}
	*p_hex_value = hex_value;
	*p_extend = extend;
}

/* Decompresses a text entry from the table, writing character bytes interleaved with a spacing value
   until the end marker is reached. */
uint32_t decompress_text_entry(uint32_t entry_table)
{
	uint8_t char_spacing = 0, character_byte = 0;
	uint32_t tile_address = 0;

	for (;;)
	{
		tile_address = mem_read32(entry_table);
		entry_table += 4u;
		char_spacing = mem_read8(entry_table);
		entry_table++;
		for (;;)
		{
			character_byte = mem_read8(entry_table);
			entry_table++;
			if (character_byte == 0x3Fu)
			{
				tile_ram_cursor = tile_address;
				fetch_x_offset_0_7 = char_spacing;
				return entry_table;
			}
			if (character_byte == 0x2Fu)
				break;
			mem_write8(tile_address, char_spacing);
			tile_address++;
			mem_write8(tile_address, 0x10u);
			tile_address++;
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
	uint32_t ignored = 0, read_cursor = 0, source_pointer = 0;

	text_display_mode = command_flags;
	if (command_flags != 0u)
	{
		read_cursor = display_list_cursor;
		if ((command_flags & 1u) != 0u)
		{
			command_stream = mem_read32(read_cursor);
			read_cursor += 4u;
			command_stream = copy_text_tile_block(tile_ram_base, *p_source_pointer, command_stream);
		}
		if ((text_display_mode & 2u) != 0u)
		{
			command_stream = mem_read32(read_cursor);
			read_cursor += 4u;
			load_upper_small_map_section(tile_ram_base, p_source_pointer, &command_stream);
		}
		if ((text_display_mode & 4u) != 0u)
		{
			command_stream = mem_read32(read_cursor);
			read_cursor += 4u;
			load_lower_small_map_section(tile_ram_base, p_source_pointer, &command_stream);
		}
		if ((text_display_mode & 8u) != 0u)
		{
			command_stream = mem_read32(read_cursor);
			read_cursor += 4u;
			load_upper_large_map_section(tile_ram_base, p_source_pointer, &command_stream);
		}
		if ((text_display_mode & 0x10u) != 0u)
		{
			command_stream = mem_read32(read_cursor);
			read_cursor += 4u;
			load_lower_large_map_section(tile_ram_base, p_source_pointer, &command_stream);
		}
		if ((text_display_mode & 0x20u) != 0u)
		{
			command_stream = mem_read32(read_cursor);
			read_cursor += 4u;
			load_metatile_block(&tile_ram_base, p_source_pointer, &command_stream);
		}
		if ((text_display_mode & 0x40u) != 0u)
		{
			command_stream = mem_read32(read_cursor);
			read_cursor += 4u;
			command_stream = dispatch_display_command(command_stream);
		}
	}
	else
	{
		read_cursor = 0x8DFEu + (uint16_t)((uint32_t)stage_area << 3);
		source_pointer = DATA32(read_cursor);
		read_cursor += 4u;
		load_upper_large_map_section(tile_ram_base, &ignored, &source_pointer);
		command_stream = DATA32(read_cursor);
		load_lower_large_map_section(tile_ram_base, p_source_pointer, &command_stream);
	}
	jobs_pending--;
	stage_script_place = read_cursor;
	*p_tile_ram_base = tile_ram_base;
	*p_command_stream = command_stream;
}

/* Updates or loads wave tile data depending on the mode flag, then decrements the wave display counter. */
void update_wave_display(uint8_t mode, uint32_t *p_tile_data, uint32_t *p_source_data)
{
	text_display_mode = mode;
	if ((mode & 1u) == 0u)
		update_wave_tile_display(p_tile_data, p_source_data);
	else
		load_wave_tile_data(p_tile_data, p_source_data);
	jobs_pending--;
}

/* Expands a text block from the stage text table, decompressing each entry by interleaving a fill byte
   with source bytes and advancing the output and table pointers. */
void expand_text_block(uint16_t text_index, uint32_t *p_output_end, uint32_t *p_table_end)
{
	uint8_t char_code = 0, fill_byte = 0;
	uint16_t count = 0, count_2 = 0;
	uint32_t output_end = 0, table_end = 0, tile_write_addr = 0;
	uint16_t inner_remaining = 0, outer_remaining = 0;

	table_end = stage_texts[text_index & 0x3FFFu];
	count = mem_read16(table_end);
	table_end += 2u;
	output_end = table_end + (int16_t)(count * 6u);
	count = (uint16_t)((count & ~0xFFu) | (uint8_t)(count - 1u));
	do
	{
		tile_write_addr = mem_read32(table_end);
		table_end += 4u;
		count_2 = mem_read8(table_end);
		count_2 = (uint8_t)(count_2 - 1u);
		table_end++;
		char_code = mem_read8(table_end);
		table_end++;
		do
		{
			fill_byte = mem_read8(output_end);
			mem_write8(tile_write_addr, char_code);
			tile_write_addr++;
			mem_write8(tile_write_addr, fill_byte);
			inner_remaining = count_2 - 1u;
			count_2 = inner_remaining;
			output_end++;
			tile_write_addr++;
		} while (inner_remaining != 0xFFFFu);
		outer_remaining = count - 1u;
		count = outer_remaining;
	} while (outer_remaining != 0xFFFFu);
	tile_ram_cursor = tile_write_addr;
	probe_tile_number_8_15 = count;
	probe_tile_kind_0_15 = count_2;
	fetch_x_offset_0_7 = fill_byte;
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
	if (free_play != 0u)
		*p_text_entry = load_test_text_entry(text_index);
	else if (p1_credits == 0u)
	{
		text_index = 3u;
		*p_text_entry = load_test_text_entry(text_index);
	}
	else
	{
		text_index = 0u;
		load_test_text_entry(text_index);
		bcd_count = p1_credits;
		probe_tile_kind_0_15 = 6u;
		digit_value = 6u;
		vram_base = rom_test_texts_0 + 0xEu;
		draw_digit_row_with_priority(digit_value, bcd_count, vram_base, &ignored, p_vram_base, p_text_entry);
	}
}

/* Draws one or more rows of score digits at the text area, using draw_six_digit_score for a two-digit
   score or init_text_line for each remaining row. */
void draw_score_line(uint32_t *p_bcd_result, uint32_t *p_hex_result)
{
	uint8_t rows_remaining = 0;
	uint16_t digits_to_draw = 0;
	uint32_t a4 = 0, destination = 0, tile_line = 0;
	uint8_t saved_digit_fill = 0;
	uint8_t counter = 0;

	destination = TILE_RAM + 0x208u;
	tile_ram_cursor = TILE_RAM + 0x208u;
	pad_text_line(destination);
	rows_remaining = mem_read8(0u);
	ground_distance_0_7 = rows_remaining;
	if (rows_remaining <= 1u)
		return;
	rows_remaining--;
	if (rows_remaining > 4u)
	{
		a4 = TILE_RAM + 0x208u;
		a4 = init_text_line(a4);
		saved_digit_fill = digit_fill;
		digit_fill = 0u;
		digits_to_draw = mem_read8(0u);
		digits_to_draw = (uint8_t)(digits_to_draw - 1u);
		a4 = (a4 & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
		draw_six_digit_score(digits_to_draw, a4, p_bcd_result, p_hex_result);
		digit_fill = saved_digit_fill;
		return;
	}
	tile_line = TILE_RAM + 0x208u;
	tile_ram_cursor = TILE_RAM + 0x208u;
	do
	{
		tile_line = (tile_line & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
		tile_line = init_text_line(tile_line);
		counter = rows_remaining;
		rows_remaining = (uint8_t)(counter - 1u);
	} while (counter != 1u);
	ground_distance_0_7 = rows_remaining;
}

/* Writes a zero byte and a spacing byte at the destination to start a new text line. */
uint32_t init_text_line(uint32_t destination)
{
	uint32_t spacing_byte_address = 0;

	io_write8(destination, 0u);
	destination++;
	spacing_byte_address = destination;
	destination++;
	tile_ram_cursor = destination;
	io_write8(spacing_byte_address, 0x78u);
	return destination;
}

/* Pads three character-spacing pairs with a zero value and a fixed spacing byte after the current write
   position. */
void pad_text_line(uint32_t destination)
{
	uint8_t spacing_byte = 0, zero_byte = 0;
	uint16_t count = 0;
	uint16_t remaining_pairs = 0;
	uint32_t tile_ram_word_address = 0, next_tile_ram_address = 0;

	count = 3u;
	spacing_byte = 0x10u;
	zero_byte = 0u;
	do
	{
		tile_ram_word_address = (destination & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
		destination = ((destination & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 1u;
		mem_write8(tile_ram_word_address, zero_byte);
		next_tile_ram_address = destination;
		destination++;
		tile_ram_cursor = destination;
		mem_write8(next_tile_ram_address, spacing_byte);
		remaining_pairs = count - 1u;
		count = remaining_pairs;
	} while (remaining_pairs != 0xFFFFu);
	fetch_x_offset_0_7 = zero_byte;
}

/* Draws stage score digits for the current stage, storing the stage index and selecting the font table
   and text data stream for the stage display. */
void draw_stage_score_header(uint8_t stage_index, uint32_t *p_font_table, uint32_t *p_data_stream)
{
	uint8_t flags = 0, glyph_index = 0;
	uint16_t digit_value = 0;
	uint32_t ignored = 0, ignored_2 = 0, tile_line = 0;

	if ((int8_t)stage_index < 0)
	{
		digit_value = 0x8Au;
		draw_stage_score_digits(digit_value, &ignored, &ignored_2);
		digit_value = 0x82u;
		draw_stage_score_digits(digit_value, p_font_table, p_data_stream);
		return;
	}
	text_display_mode = stage_index;
	if (second_loop != 0u)
	{
		digit_value = 0xAu;
		draw_stage_score_digits(digit_value, &ignored, &ignored_2);
	}
	digit_value = 2u;
	draw_stage_score_digits(digit_value, &ignored, p_data_stream);
	tile_line = stage_texts_2 + 0xCu;
	tile_ram_cursor = tile_line;
	glyph_index = (uint8_t)(stage_number + 1u + text_display_mode);
	*p_font_table = font_0090ec_ADDRESS;
	probe_tile_kind_0_15 = (uint8_t)((uint32_t)rom_009E26 << 5);
	flags = (uint8_t)probe_tile_kind_0_15;
	write_text_glyph(flags, glyph_index, tile_line, *p_font_table);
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

	if (further_extends_on == 0u)
	{
		buffer = rom_008FD4 + 0xFu;
		record = first_extend_at_ADDRESS;
		draw_record_digits_with_blanks(buffer, record);
		text_index = 6u;
		return load_test_text_entry(text_index);
	}
	buffer = rom_008FD4 + 0xFu;
	record = first_extend_at_ADDRESS;
	draw_record_digits_with_blanks(buffer, record);
	buffer = rom_test_texts_7 + 0xFu;
	record = further_extend_top_ADDRESS;
	draw_record_digits_with_blanks(buffer, record);
	text_index = 7u;
	return load_test_text_entry(text_index);
}

/* Selects the font size from the upper bits of the value and draws or clears the stage score digits from
   the stage text data stream. */
void draw_stage_score_digits(uint16_t digit_value, uint32_t *p_font_table, uint32_t *p_data_stream)
{
	uint16_t font_size_bits = 0;
	uint32_t ignored = 0;

	font_size_bits = (digit_value >> 4) & 4u;
	*p_font_table = font_table_0090e4[font_size_bits / 4u];
	if ((digit_value & 0x80u) != 0u)
	{
		*p_data_stream = stage_texts[digit_value & 0x3Fu];
		ground_distance_0_7 = font_size_bits;
		clear_sprites_to_terminator(&ignored, p_data_stream);
		return;
	}
	*p_data_stream = stage_texts[digit_value & 0x3Fu];
	ground_distance_0_7 = font_size_bits;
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
	mem_write8((text_destination & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu), 0u);
	mem_write8(((text_destination & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 1u, 0x10u);
	mem_write8(((text_destination & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 2u, 0u);
	mem_write8(((text_destination & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 3u, 0x10u);
	mem_write8(((text_destination & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x80u, 0u);
	mem_write8(((text_destination & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x81u, 0x10u);
	mem_write8(((text_destination & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x82u, 0u);
	mem_write8(((text_destination & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x83u, 0x10u);
	memory_sp = memory_sp + 4u;
	write_font_string(priority, text_destination);
}

/* Writes a string of font glyphs from the string pointer table to the text destination at the given
   priority, decrementing a character count for each glyph. */
void write_font_string(uint8_t priority, uint32_t text_destination)
{
	uint8_t flags = 0, glyph_index = 0;
	uint16_t count = 0;
	uint32_t glyph_table = 0, string_pointer = 0;
	uint8_t character_code = 0;
	uint16_t glyphs_remaining = 0, space_count = 0;

	probe_tile_kind_0_15 = (uint8_t)((uint32_t)priority << 5);
	count = 1u;
	string_pointer = memory_sp;
	for (;;)
	{
		character_code = mem_read8(string_pointer);
		glyph_index = character_code;
		if (character_code != 0u)
		{
			do
			{
				glyph_index = mem_read8(string_pointer);
				glyph_table = font_0090ec_ADDRESS;
				flags = (uint8_t)(probe_tile_kind_0_15 & 0xFFu);
				string_pointer++;
				text_destination = write_text_glyph(flags, glyph_index, text_destination, glyph_table);
				glyphs_remaining = count - 1u;
				count = glyphs_remaining;
			} while (glyphs_remaining != 0xFFFFu);
			break;
		}
		string_pointer++;
		space_count = count - 1u;
		count = space_count;
		if (space_count == 0xFFFFu)
		{
			glyph_table = font_0090ec_ADDRESS;
			flags = (uint8_t)probe_tile_kind_0_15;
			write_text_glyph(flags, glyph_index, text_destination, glyph_table);
			break;
		}
	}
	memory_sp = string_pointer + 4u;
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
	mem_write8((tile_ram_base & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu), 0u);
	mem_write8(((tile_ram_base & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 1u, 0x10u);
	mem_write8(((tile_ram_base & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 2u, 0u);
	mem_write8(((tile_ram_base & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 3u, 0x10u);
	mem_write8(((tile_ram_base & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 4u, 0u);
	mem_write8(((tile_ram_base & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 5u, 0x10u);
	mem_write8(((tile_ram_base & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 6u, 0u);
	mem_write8(((tile_ram_base & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 7u, 0x10u);
	mem_write8(((tile_ram_base & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x80u, 0u);
	mem_write8(((tile_ram_base & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x81u, 0x10u);
	mem_write8(((tile_ram_base & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x82u, 0u);
	mem_write8(((tile_ram_base & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x83u, 0x10u);
	mem_write8(((tile_ram_base & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x84u, 0u);
	mem_write8(((tile_ram_base & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x85u, 0x10u);
	mem_write8(((tile_ram_base & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x86u, 0u);
	mem_write8(((tile_ram_base & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x87u, 0x10u);
	memory_sp = memory_sp + 4u;
	draw_font_text_row(priority, tile_ram_base);
}

/* Draws one row of font sprites from a stack table of glyph indices, using draw_sprite_quad_row for each
   glyph. */
void draw_font_text_row(uint8_t priority, uint32_t tile_ram)
{
	uint8_t sprite_index = 0;
	uint16_t count = 0;
	uint32_t glyph_data_pointer = 0, tile_data = 0;
	uint8_t glyph_index = 0;
	uint16_t glyph_count = 0, rows_remaining = 0;

	priority = (uint8_t)((uint32_t)priority << 5);
	count = 1u;
	glyph_data_pointer = memory_sp;
	for (;;)
	{
		glyph_index = mem_read8(glyph_data_pointer);
		sprite_index = glyph_index;
		if (glyph_index != 0u)
		{
			do
			{
				sprite_index = mem_read8(glyph_data_pointer);
				tile_data = font_0091b0_ADDRESS;
				glyph_data_pointer++;
				tile_ram = draw_sprite_quad_row(priority, sprite_index, tile_ram, tile_data);
				glyph_count = count - 1u;
				count = glyph_count;
			} while (glyph_count != 0xFFFFu);
			break;
		}
		glyph_data_pointer++;
		rows_remaining = count - 1u;
		count = rows_remaining;
		if (rows_remaining == 0xFFFFu)
		{
			tile_data = font_0091b0_ADDRESS;
			draw_sprite_quad_row(priority, sprite_index, tile_ram, tile_data);
			break;
		}
	}
	memory_sp = glyph_data_pointer + 4u;
}

/* Clears a block of tile RAM for the score area, then draws five font sprite rows from a stack table,
   inserting a separator glyph at the third row. */
void draw_bonus_score_row(uint8_t priority, uint16_t bcd_value, uint32_t tile_ram)
{
	uint8_t sprite_index = 0;
	uint16_t count = 0;
	uint32_t ignored = 0, ignored_2 = 0, stack_pointer = 0, tile_data = 0;
	uint8_t font_entry = 0;
	uint16_t rows_left = 0, rows_left_prev = 0;

	memory_sp = memory_sp - 4u;
	convert_bcd_to_hex(bcd_value, &ignored, &ignored_2);
	mem_write8((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu), 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 1u, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 2u, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 3u, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 4u, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 5u, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 6u, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 7u, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 8u, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 9u, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0xAu, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0xBu, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0xCu, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0xDu, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0xEu, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0xFu, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x10u, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x11u, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x12u, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x13u, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x14u, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x15u, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x80u, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x81u, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x82u, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x83u, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x84u, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x85u, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x86u, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x87u, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x88u, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x89u, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x8Au, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x8Bu, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x8Cu, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x8Du, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x8Eu, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x8Fu, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x90u, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x91u, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x92u, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x93u, 0x10u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x94u, 0u);
	mem_write8(((tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 0x95u, 0x10u);
	priority = (uint8_t)((uint32_t)priority << 5);
	count = 5u;
	stack_pointer = memory_sp;
	for (;;)
	{
		font_entry = mem_read8(stack_pointer);
		sprite_index = font_entry;
		if (font_entry != 0u)
		{
			do
			{
				sprite_index = mem_read8(stack_pointer);
				tile_data = font_0091b0_ADDRESS;
				stack_pointer++;
				tile_ram = draw_sprite_quad_row(priority, sprite_index, tile_ram, tile_data);
				if (count == 3u)
				{
					sprite_index = 0xFCu;
					tile_data = font_0091b0_ADDRESS;
					tile_ram = draw_sprite_quad_row(priority, sprite_index, tile_ram, tile_data);
				}
				rows_left = count - 1u;
				count = rows_left;
			} while (rows_left != 0xFFFFu);
			break;
		}
		rows_left_prev = count - 1u;
		count = rows_left_prev;
		stack_pointer++;
		if (rows_left_prev == 0xFFFFu)
		{
			tile_data = font_0091b0_ADDRESS;
			draw_sprite_quad_row(priority, sprite_index, tile_ram, tile_data);
			break;
		}
	}
	memory_sp = stack_pointer + 4u;
}

/* Resets the sprite write position counter to zero. */
uint32_t reset_sprite_write_position(void)
{
	uint32_t sprite_write_position = 0;

	sprite_write_position = 0u;
	ground_distance_0_7 = 0u;
	return sprite_write_position;
}

/* Sets the sprite write position counter to its maximum value. */
uint32_t set_sprite_write_position_max(void)
{
	uint32_t sprite_write_position = 0;

	sprite_write_position = 0xFFFFFFFFu;
	ground_distance_0_7 = 0xFFFFFFFFu;
	return sprite_write_position;
}

/* Unused: Iterates over blocks in a table, drawing text pixels with fill_text_pixels for each row until
   a sentinel value ends the block. */
void unreached_00972c(uint8_t clear_flag, uint32_t block_table)
{
	uint8_t colour_high_bits = 0, pixel_colour = 0, pixel_row = 0;
	uint16_t row_sentinel = 0;
	uint32_t pixel_data = 0;

	for (;;)
	{
		pixel_data = mem_read32(block_table);
		block_table += 4u;
		colour_high_bits = (uint8_t)((uint32_t)mem_read16(block_table) << 5);
		block_table += 2u;
		for (;;)
		{
			row_sentinel = mem_read16(block_table);
			block_table += 2u;
			if (row_sentinel == 0xFFFFu)
				return;
			if (row_sentinel == 0u)
				break;
			pixel_colour = mem_read8(block_table - 2u) | colour_high_bits;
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
	uint32_t bg_color = 0, fg_color = 0, tile_base_address = 0;

	load_char_palette(char_index, &fg_color, &bg_color, &tile_base_address);
	if ((char_index & 1u) != 0u)
	{
		tile_base_address = TILE_RAM + 0x1000u;
		tile_base_address = fill_text_rows_from_palette(fg_color, bg_color, tile_base_address);
	}
	if ((char_index & 2u) != 0u)
	{
		tile_base_address = TILE_RAM + 0x2000u;
		tile_base_address = fill_text_rows_from_palette_b(fg_color, bg_color, tile_base_address);
	}
	if ((char_index & 4u) != 0u)
	{
		tile_base_address = TILE_RAM + 0x3000u;
		tile_base_address = fill_text_rows_from_palette_b(fg_color, bg_color, tile_base_address);
	}
	jobs_pending--;
	return tile_base_address;
}

/* Builds foreground and background colour words for a character from two palette tables and stores them
   for the text renderer. */
void load_char_palette(uint8_t char_index, uint32_t *p_foreground_word, uint32_t *p_background_word, uint32_t *p_palette_source)
{
	uint16_t palette_row_index = 0;
	uint32_t background_word = 0, foreground_word = 0;

	*p_palette_source = data_009858_ADDRESS;
	palette_row_index = (char_index & 0xF0u) >> 3;
	foreground_word = (uint16_t)((uint32_t)data_009858[palette_row_index] << 8) | data_009858[palette_row_index];
	foreground_word = (foreground_word << 16) | (foreground_word >> 16) | data_009858[palette_row_index];
	foreground_word = (foreground_word & ~0xFFFFu) | (uint16_t)(foreground_word << 8);
	probe_y_0_15 = foreground_word | data_009858[palette_row_index];
	background_word = (uint16_t)((uint32_t)rom_009859[palette_row_index] << 8) | rom_009859[palette_row_index];
	background_word = (background_word << 16) | (background_word >> 16) | rom_009859[palette_row_index];
	background_word = (background_word & ~0xFFFFu) | (uint16_t)(background_word << 8);
	second_probe_x_0_15 = background_word | rom_009859[palette_row_index];
	fetch_x_offset_0_7 = palette_row_index;
	*p_foreground_word = foreground_word;
	*p_background_word = background_word;
}

/* Fills eight rows of tile RAM at a tile address using the foreground and background colour words from
   the palette registers. */
uint32_t fill_text_rows_from_palette(uint32_t foreground_palette, uint32_t background_palette, uint32_t tile_address)
{
	foreground_palette = (foreground_palette & ~0xFFFFu) | (probe_y_0_15 & 0xFFFFu);
	background_palette = (background_palette & ~0xFFFFu) | (second_probe_x_0_15 & 0xFFFFu);
	probe_x_0_7 = 0x7Fu;
	probe_x_8_15 = 0x7Fu;
	return fill_text_rows(foreground_palette, background_palette, tile_address);
}

/* Fills eight rows of tile RAM at a tile address using the foreground and background colour words from
   the palette registers, second variant. */
uint32_t fill_text_rows_from_palette_b(uint32_t foreground_palette, uint32_t background_palette, uint32_t tile_address)
{
	foreground_palette = (foreground_palette & ~0xFFFFu) | (probe_y_0_15 & 0xFFFFu);
	background_palette = (background_palette & ~0xFFFFu) | (second_probe_x_0_15 & 0xFFFFu);
	probe_x_0_7 = 0x7Fu;
	probe_x_8_15 = 0x7Fu;
	return fill_text_rows(foreground_palette, background_palette, tile_address);
}

/* Writes foreground and background colour pairs into eight rows of tile RAM at a fixed stride, filling a
   block of text pixels. */
uint32_t fill_text_rows(uint32_t foreground_word, uint32_t background_word, uint32_t tile_address)
{
	uint16_t text_row_counter = 0;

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
		text_row_counter = ((probe_x_0_7 & 0xFFu) | (probe_x_8_15 & 0xFF00u)) - 1u;
		probe_x_0_7 = text_row_counter;
		probe_x_8_15 = probe_x_0_7;
	} while (text_row_counter != 0xFFFFu);
	return tile_address;
}

/* Fills two text blocks in work RAM with a fixed colour and row pattern, clearing the display area. */
void clear_text_area(void)
{
	uint8_t tile_color_high = 0, tile_color_low = 0;
	uint16_t count = 0, count_2 = 0;
	uint32_t tile_line_address = 0;
	uint16_t column_index = 0, rows_left = 0;

	tile_color_high = 0xC1u;
	tile_color_low = 0xFDu;
	count = 2u;
	do
	{
		tile_line_address = TABLE32(data_009892, (uint32_t)(int16_t)((uint32_t)count << 2));
		count_2 = 0x11u;
		do
		{
			mem_write8(tile_line_address, tile_color_high);
			mem_write8(tile_line_address + 1u, tile_color_low);
			column_index = count_2 - 1u;
			count_2 = column_index;
			tile_line_address += 0x80u;
		} while (column_index != 0xFFFFu);
		rows_left = count - 1u;
		count = rows_left;
	} while (rows_left != 0xFFFFu);
}

/* Draws a mixed digit string from a wave screen data table and builds its character tiles into tile RAM. */
uint32_t draw_wave_screen_digits(uint16_t tile_index, uint8_t bank_number)
{
	uint8_t char_index = 0, font_index = 0, is_sprite = 0;
	uint32_t data_stream = 0, ignored = 0, tile_index_saved = 0, wave_screen_data = 0;
	uint16_t stack = 0, stack_4 = 0;

	tile_index = (uint16_t)tile_index;
	stack_4 = tile_index;
	stack = bank_number;
	wave_screen_data = data_009940[tile_index & 0x3FFFu];
	tile_ram_cursor = wave_screen_data;
	is_sprite = 4u;
	font_index = 0u;
	data_stream = data_009950_ADDRESS;
	draw_mixed_digit_string(is_sprite, font_index, data_stream, &wave_screen_data, &ignored);
	tile_index_saved = stack_4;
	fetch_x_offset_16_31 = tile_index_saved;
	char_index = (uint8_t)stack;
	wave_screen_data = (wave_screen_data & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
	return build_char_tiles(tile_index_saved, char_index, wave_screen_data);
}

/* Builds character tile data from a pattern table, writing colour and pattern bytes into tile RAM for
   rendering. */
uint32_t build_char_tiles(uint32_t tile_base, uint8_t char_index, uint32_t tile_ram)
{
	uint8_t tile_line_base = 0;
	uint16_t count_2 = 0, d6 = 0, pattern_nibble = 0;
	uint32_t count = 0, pattern_source_ptr = 0;
	uint16_t pixels_remaining = 0, rows_remaining = 0;

	pattern_source_ptr = data_00a058_ADDRESS + (uint16_t)((char_index & 0x1Fu) * 0x24u);
	count = 8u;
	tile_ram += 0x1F0u;
	do
	{
		count_2 = 3u;
		tile_line_base = 0x40u;
		do
		{
			pattern_nibble = DATA8(pattern_source_ptr) >> 4;
			mem_write8(tile_ram, tile_line_base);
			tile_ram++;
			mem_write8(tile_ram, data_00995a[pattern_nibble]);
			d6 = DATA8(pattern_source_ptr) & 0xFu;
			tile_ram++;
			mem_write8(tile_ram, tile_line_base);
			tile_ram++;
			mem_write8(tile_ram, data_00995a[d6]);
			pixels_remaining = count_2 - 1u;
			count_2 = pixels_remaining;
			tile_ram++;
			pattern_source_ptr++;
		} while (pixels_remaining != 0xFFFFu);
		rows_remaining = count - 1u;
		count = rows_remaining;
		tile_ram += 0x70u;
	} while (rows_remaining != 0xFFFFu);
	probe_tile_kind_0_15 = count;
	return count;
}

/* Clears the sprite digits at the indexed data position and then builds character tile data for
   rendering from the tile RAM base. */
uint32_t draw_char_tile_from_index(uint16_t char_index)
{
	uint8_t char_index_2 = 0;
	uint32_t char_slot_index = 0, data_stream = 0, tile_ram_address = 0;
	uint16_t stack = 0;

	char_index = (uint16_t)char_index;
	stack = char_index;
	tile_ram_address = data_009940[char_index & 0x3FFFu];
	tile_ram_cursor = tile_ram_address;
	ground_distance_0_7 = 0u;
	data_stream = data_009950_ADDRESS;
	tile_ram_address = clear_sprite_digits(tile_ram_address, data_stream);
	char_slot_index = stack;
	fetch_x_offset_16_31 = char_slot_index;
	char_index_2 = 0x14u;
	tile_ram_address = (tile_ram_address & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
	return build_char_tiles(char_slot_index, char_index_2, tile_ram_address);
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
	uint16_t tens_digit = 0;

	tens_digit = (uint16_t)score_value;
	carry = (tens_digit >> 3) & 1u;
	extend = carry;
	tens_digit = tens_digit >> 4;
	write_bcd_digit(tens_digit, &buffer_pointer, &extend);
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
	uint16_t combined_substep_counter = 0;
	uint32_t subsubstep_timer_halfword = 0;

	process_display_list(0u);
	combined_substep_counter = (((uint32_t)subsubstep_timer << 8u) | scene_minor_step);
	subsubstep_timer_halfword = combined_substep_counter - 1u;
	subsubstep_timer = (uint8_t)(subsubstep_timer_halfword >> 8u);
	scene_minor_step = (uint8_t)subsubstep_timer_halfword;
	if (combined_substep_counter == 1u)
		scene_subsubstep++;
}

/* Processes the display list, advances scroll offsets, and starts a new text line from the appropriate
   table once the scroll reaches a threshold. */
void update_text_scroll_position(void)
{
	uint32_t text_command = 0;

	process_display_list(0u);
	layer_a_speed_x += (uint32_t)layer_a_rate_step << 8;
	layer_b_speed_x += (uint32_t)layer_b_rate_step << 8;
	b_parallax_divisor_one += parallax_divisor_step;
	b_parallax_divisor_two += parallax_divisor_step;
	if ((int16_t)(uint16_t)(layer_a_speed_x >> 16u) < (int16_t)layer_a_rate_target)
		return;
	OBJECT(SPRITE_RAM)->x_speed = -4;
	OBJECT(SPRITE_RAM + 0x80u)->x_speed = -4;
	OBJECT(SPRITE_RAM + 0x100u)->x_speed = -4;
	text_command = data_06ad78_ADDRESS;
	if (region_variant != 0u)
		text_command = data_06ad26_ADDRESS;
	start_text_display(text_command);
}

/* Processes the display list, decrements the wave display counter, and on the first tick copies the text
   string table and decodes the palette entries for the wave text. */
void advance_wave_text_display(void)
{
	uint32_t entry_list = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, source_table = 0;
	uint8_t substep_timer_snapshot = 0;

	process_display_list(0u);
	substep_timer_snapshot = substep_timer;
	substep_timer = substep_timer_snapshot - 1u;
	if (substep_timer_snapshot == 1u)
	{
		source_table = mem_read32(featured_object);
		copy_text_string_table(source_table);
		entry_list = fade_06f294_ADDRESS;
		decode_palette_entries(entry_list, &ignored, &ignored_2, &ignored_3, &ignored_4);
		scene_subsubstep++;
	}
}

/* Processes the display list, flushes sprite RAM, and when a pending update completes, loads a new line
   offset and increments the line counter. */
void flush_sprite_text_and_advance(void)
{
	uint32_t update_complete = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	process_display_list(0u);
	update_sprite_ram_words(&ignored, &ignored_2, &ignored_3, &update_complete);
	if (update_complete)
	{
		boss_helper_count = 1u;
		substep_timer = (uint8_t)mem_read16(featured_object + 4u);
		scene_subsubstep++;
	}
}

/* Copies a text string table from source to destination, converting each pair of ASCII-encoded bytes
   into a single byte, stopping at the 0x3F terminator. */
void copy_text_string_table(uint32_t source_table)
{
	uint8_t encoded_char = 0, high_nibble_char = 0;
	uint32_t dest_write_ptr = 0;

	for (;;)
	{
		dest_write_ptr = mem_read32(source_table);
		source_table += 4u;
		high_nibble_char = mem_read8(source_table);
		source_table++;
		for (;;)
		{
			encoded_char = mem_read8(source_table);
			source_table++;
			if (encoded_char == 0x3Fu)
				return;
			if (encoded_char == 0x2Fu)
				break;
			mem_write8(dest_write_ptr, high_nibble_char);
			dest_write_ptr++;
			mem_write8(dest_write_ptr, encoded_char - 0x30u);
			dest_write_ptr++;
		}
	}
}

/* Reads a source record and expands it into a destination buffer, writing each character followed by a
   spacing byte, stopping at a terminator. */
void build_text_line(uint32_t source_data)
{
	uint8_t char_byte = 0, space_byte = 0;
	uint32_t dest_buffer = 0;

	for (;;)
	{
		dest_buffer = mem_read32(source_data);
		source_data += 4u;
		space_byte = mem_read8(source_data);
		source_data++;
		for (;;)
		{
			char_byte = mem_read8(source_data);
			source_data++;
			if (char_byte == 0x3Fu)
				return;
			if (char_byte == 0x2Fu)
				break;
			mem_write8(dest_buffer, space_byte);
			dest_buffer++;
			mem_write8(dest_buffer, 0x10u);
			dest_buffer++;
		}
	}
}

/* Processes the display list, decrements the wave display counter, and on the first tick decodes the
   second wave's palette entries. */
void advance_wave_palette_display(void)
{
	uint32_t entry_list = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t wave_display_counter = 0;

	process_display_list(0u);
	wave_display_counter = substep_timer;
	substep_timer = wave_display_counter - 1u;
	if (wave_display_counter == 1u)
	{
		entry_list = fade_06f2aa_ADDRESS;
		decode_palette_entries(entry_list, &ignored, &ignored_2, &ignored_3, &ignored_4);
		scene_subsubstep++;
	}
}

/* Processes the display list, flushes sprite RAM, and when a pending update completes, builds the next
   text line from a source record and starts its display. */
void build_and_display_next_text_line(void)
{
	uint32_t update_complete = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, source_data = 0, text_record_pointer = 0;

	process_display_list(0u);
	update_sprite_ram_words(&ignored, &ignored_2, &ignored_3, &update_complete);
	if (update_complete == 0u)
		return;
	text_record_pointer = featured_object;
	source_data = mem_read32(text_record_pointer);
	text_record_pointer += 6u;
	build_text_line(source_data);
	start_text_display(text_record_pointer);
}

/* Reads a text command word; if it is the end marker it signals completion, otherwise stores the
   character count and advances the data pointer. */
void start_text_display(uint32_t text_command)
{
	uint16_t text_command_word = 0;

	text_command_word = mem_read16(text_command);
	text_command += 2u;
	if (text_command_word == 0xFFFFu)
	{
		scene_subsubstep++;
		substep_timer = 0x30u;
		return;
	}
	substep_timer = (uint8_t)text_command_word;
	featured_object = text_command;
	scene_subsubstep = 0xFu;
}

/* Processes the display list, decrements the wave display counter, and on the first tick removes palette
   lookup entries, increments the wave counter, and plays sound zero. */
void advance_wave_fade_display(void)
{
	uint16_t sound_number = 0;
	uint32_t entry_list = 0;
	uint8_t substep_remaining = 0;

	process_display_list(0u);
	substep_remaining = substep_timer;
	substep_timer = substep_remaining - 1u;
	if (substep_remaining != 1u)
		return;
	entry_list = colour_cycles_011074_ADDRESS;
	remove_palette_lookup_entry(entry_list);
	boss_encounter_state++;
	sound_number = 0u;
	play_wave_sound(sound_number);
	scene_subsubstep++;
}

/* When the wave display is not yet active, clears the text rows, sets all scroll speeds, builds the
   palette lookup table, and initialises the wave display counter. */
void init_wave_display(void)
{
	uint32_t display_base = 0, entry_list = 0;

	if (screen_building == 0u)
	{
		display_base = SPRITE_RAM + 0x180u;
		clear_text_rows(display_base);
		set_all_scroll_speeds();
		entry_list = colour_cycles_011086_ADDRESS;
		build_palette_lookup_table(entry_list);
		substep_timer = 0x32u;
		scene_subsubstep++;
	}
}

/* Writes a fixed value to two consecutive sixteen-bit positions spaced apart, clearing two rows of the
   text display. */
void clear_text_rows(uint32_t display_base)
{
	uint16_t count = 0, y_speed = 0;
	uint16_t remaining = 0;

	y_speed = 0xD0u;
	count = 2u;
	do
	{
		OBJECT(display_base)->y_speed = y_speed;
		display_base += 0x80u;
		remaining = count - 1u;
		count = remaining;
	} while (remaining != 0xFFFFu);
}
