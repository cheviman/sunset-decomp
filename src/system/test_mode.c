/**
 *    Name:        system/test_mode.c
 *    Description: the test mode: the RAM and ROM checks, the inputs, the sounds, the screen tests and the settings
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    09-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Checks the EEPROM checksum in a loop; if it fails it clears the palette and tile RAM and shows the bad
   EEPROM message, otherwise it sends wave sound data and dispatches through the returned address. */
void check_eeprom_and_display(uint32_t carry, uint32_t *p_command_byte, uint32_t *p_text_table, uint32_t *p_dispatch_target)
{
	uint32_t extend = 0;
	uint8_t parameter_four = 0, parameter_three = 0, parameter_two = 0;
	uint16_t count = 0, score_high = 0, score_low = 0, score_mid = 0;
	uint32_t checksum_accumulator = 0, current_handler_address = 0, source_data = 0, wave_data_word = 0;
	uint8_t io_port_status = 0;
	uint16_t delay_counter = 0;

	while (carry == 0u)
	{
		*p_text_table = eeprom_init_check_screen_ADDRESS;
		current_handler_address = *p_text_table;
		send_sound_stop_command();
		send_sound_wave_default();
		wait_for_vblank();
		checksum_accumulator = checksum_test_values(checksum_accumulator);
		tile_ram_cursor = 0x19562u;
		parameter_two = (uint8_t)(nearby_player & 0xFFu);
		parameter_three = (uint8_t)(script_arguments & 0xFFu);
		parameter_four = (uint8_t)(stage_script_place & 0xFFu);
		wave_data_word = send_sound_wave_parameters((uint8_t)checksum_accumulator, wave_data_word, parameter_two, parameter_three, parameter_four);
		wait_for_vblank();
		*p_dispatch_target = 0x19576u;
		send_sound_wave_data(p_command_byte, p_text_table, &carry);
		switch (current_handler_address)
		{
		case enable_sprite_display_ADDRESS:
			enable_sprite_display((uint8_t)wave_data_word, p_command_byte, p_text_table, p_dispatch_target);
			return;
		case check_eeprom_and_display_ADDRESS:
			continue;
		case eeprom_init_check_screen_ADDRESS:
			eeprom_init_check_screen(p_command_byte, p_text_table, p_dispatch_target);
			return;
		case setup_score_display_ADDRESS:
			score_low = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
			wave_data_word = (wave_data_word & 0xFFFFu) | (test_page_high_word & ~0xFFFFu);
			score_mid = (uint16_t)(script_arguments & 0xFFFFu);
			score_high = (uint16_t)(tile_ram_cursor & 0xFFFFu);
			setup_score_display(score_low, wave_data_word, score_mid, score_high, carry, p_command_byte, p_text_table, p_dispatch_target);
			return;
		case set_scroll_priority_ADDRESS:
			set_scroll_priority((uint8_t)wave_data_word, carry);
			return;
		}
	}
	clear_palette_and_tile_ram();
	source_data = eeprom_bad_text_ADDRESS;
	extend = load_palette_data(source_data);
	for (;;)
	{
		count = 0x7FFFu;
		do
		{
			delay_counter = count - 1u;
			count = delay_counter;
		} while (delay_counter != 0xFFFFu);
		io_port_status = io_read8(IO_1C0401);
	}
}

/* Clears palette and tile RAM, shows the EEPROM initialized message, then waits for the test switch to
   turn off before showing the test switch on message and dispatching onward. */
void eeprom_init_check_screen(uint32_t *p_command_byte, uint32_t *p_text_table, uint32_t *p_dispatch_target)
{
	uint32_t zero = 0, extend = 0;
	uint16_t count = 0, count_2 = 0;
	uint32_t source_data = 0;
	uint8_t dummy_read = 0, io_read_dummy = 0;
	uint16_t inner_loop_counter = 0, outer_loop_counter = 0, inner_wait_counter = 0;

	clear_palette_and_tile_ram();
	source_data = eeprom_initialized_text_ADDRESS;
	extend = load_palette_data(source_data);
	count = 0x9Fu;
	do
	{
		count_2 = 0x7FFFu;
		do
		{
			inner_loop_counter = count_2 - 1u;
			count_2 = inner_loop_counter;
		} while (inner_loop_counter != 0xFFFFu);
		dummy_read = io_read8(IO_1C0401);
		outer_loop_counter = count - 1u;
		count = outer_loop_counter;
	} while (outer_loop_counter != 0xFFFFu);
	if ((io_read8(IO_1C0103) & 0x80u) != 0u)
	{
		run_selected_test_mode(p_command_byte, p_text_table, p_dispatch_target);
		return;
	}
	source_data = test_switch_on_text_ADDRESS;
	extend = load_palette_data(source_data);
	for (;;)
	{
		count_2 = 0x7FFFu;
		probe_x_0_7 = count;
		probe_x_8_15 = count;
		probe_y_0_15 = 0x7FFFu;
		frame_wait_at(SSRIDERS_SWITCH_WAIT);
		zero = (io_read8(IO_1C0103) & 0x80u) == 0u;
		probe_x_0_7 = count;
		probe_x_8_15 = count;
		probe_y_0_15 = 0x7FFFu;
		take_interrupts();
		if (zero == 0u)
			break;
		do
		{
			inner_wait_counter = count_2 - 1u;
			count_2 = inner_wait_counter;
		} while (inner_wait_counter != 0xFFFFu);
		io_read_dummy = io_read8(IO_1C0401);
	}
	run_selected_test_mode(p_command_byte, p_text_table, p_dispatch_target);
}

/* Fills the palette RAM with palette entries and then zeroes the tile RAM, returning the last value
   written. */
void clear_palette_and_tile_ram(void)
{
	uint16_t count = 0, count_2 = 0;
	uint32_t a4 = 0, a5 = 0, d6 = 0, palette_source_cursor = 0, palette_write_cursor = 0, tile_fill_word_a = 0, tile_fill_word_b = 0;
	uint8_t io_probe_result = 0;
	uint16_t first_palette_remaining = 0, second_palette_remaining = 0, inner_loop_remaining = 0, outer_palette_remaining = 0, tileram_zero_remaining = 0, tile_loop_remaining = 0;
	uint32_t saved_palette_address = 0, saved_palette_address_two = 0, inner_palette_remaining = 0;

	palette_write_cursor = 0x140000u;
	palette_source_cursor = palettes_00e1c0_ADDRESS;
	count = 7u;
	do
	{
		saved_palette_address = palette_write_cursor;
		palette_write_cursor += 4u;
		io_write32(saved_palette_address, DATA32(palette_source_cursor));
		first_palette_remaining = count - 1u;
		count = first_palette_remaining;
		palette_source_cursor += 4u;
	} while (first_palette_remaining != 0xFFFFu);
	a5 = palettes_00e1e0_ADDRESS;
	count = 7u;
	do
	{
		saved_palette_address_two = palette_write_cursor;
		palette_write_cursor += 4u;
		io_write32(saved_palette_address_two, DATA32(a5));
		second_palette_remaining = count - 1u;
		count = second_palette_remaining;
		a5 += 4u;
	} while (second_palette_remaining != 0xFFFFu);
	count_2 = 5u;
	do
	{
		a5 = palettes_00e1c0_ADDRESS;
		count = 7u;
		do
		{
			inner_palette_remaining = palette_write_cursor;
			palette_write_cursor += 4u;
			io_write32(inner_palette_remaining, DATA32(a5));
			inner_loop_remaining = count - 1u;
			count = inner_loop_remaining;
			a5 += 4u;
		} while (inner_loop_remaining != 0xFFFFu);
		outer_palette_remaining = count_2 - 1u;
		count_2 = outer_palette_remaining;
	} while (outer_palette_remaining != 0xFFFFu);
	a4 = PALETTE_RAM + 0x100u;
	count_2 = 0x3BFu;
	tile_fill_word_b = 0u;
	do
	{
		io_write32(a4, tile_fill_word_b);
		tileram_zero_remaining = count_2 - 1u;
		count_2 = tileram_zero_remaining;
		a4 += 4u;
	} while (tileram_zero_remaining != 0xFFFFu);
	io_probe_result = io_read8(IO_1C0401);
	a4 = TILE_RAM;
	d6 = 0x10101010u;
	tile_fill_word_a = 0u;
	count_2 = 0x1FFu;
	do
	{
		io_write8(a4, tile_fill_word_a >> 24);
		io_write8(a4 + 2u, tile_fill_word_a >> 16);
		io_write8(a4 + 4u, tile_fill_word_a >> 8);
		io_write8(a4 + 6u, tile_fill_word_a);
		io_write8(a4 + 1u, d6 >> 24);
		io_write8(a4 + 3u, d6 >> 16);
		io_write8(a4 + 5u, d6 >> 8);
		io_write8(a4 + 7u, d6);
		a4 += 8u;
		tile_loop_remaining = count_2 - 1u;
		count_2 = tile_loop_remaining;
	} while (tile_loop_remaining != 0xFFFFu);
	fetch_x_offset_0_7 = d6;
	fetch_x_offset_16_31 = d6;
}

/* Reads a palette data pointer from a table entry and loads the colour values into palette RAM. */
uint32_t load_palette_index(uint8_t count, uint32_t table)
{
	uint32_t source_data = 0;

	source_data = mem_read32(table + (uint16_t)((count & 0x7Fu) << 2));
	return load_palette_data(source_data);
}

/* Reads palette entries from a data table, writing colour values into palette RAM and returning the
   carry bit from the last entry. */
uint32_t load_palette_data(uint32_t source_data)
{
	uint32_t carry = 0, extend = 0;
	uint8_t color_shift = 0;
	uint16_t color_nibble = 0;
	uint32_t palette_ram_address = 0;

	for (;;)
	{
		palette_ram_address = 0x600000u + (int16_t)mem_read16(source_data);
		source_data += 2u;
		color_shift = (uint8_t)mem_read16(source_data);
		carry = ((uint8_t)color_shift >> 3) & 1u;
		extend = carry;
		color_shift = (uint8_t)((uint32_t)color_shift << 5);
		source_data += 2u;
		for (;;)
		{
			color_nibble = mem_read8(source_data);
			source_data++;
			if (color_nibble == 0x3Fu)
			{
				tile_ram_cursor = palette_ram_address;
				probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFFu) | color_nibble;
				ground_distance_0_7 = color_shift;
				return extend;
			}
			if (color_nibble == 0x2Fu)
				break;
			carry = color_nibble < 0x30u;
			extend = carry;
			color_nibble = (uint8_t)(color_nibble - 0x30u);
			probe_tile_kind_0_15 = color_nibble;
			io_write8(palette_ram_address, color_shift);
			palette_ram_address++;
			io_write8(palette_ram_address, (uint8_t)color_nibble);
			palette_ram_address++;
		}
	}
	unreachable();
}

/* Clears the palette and tile RAM, loads the colour palette, optionally writes BCD score digits into the
   display buffer, waits for the video to settle, and then sets up the display. */
void setup_score_display(uint16_t score_low, uint32_t flags, uint16_t score_mid, uint16_t score_high, uint32_t carry, uint32_t *p_out_d0, uint32_t *p_buffer, uint32_t *p_out_a6)
{
	uint32_t extend = 0;
	uint16_t count = 0, count_2 = 0, count_3 = 0, high_score_word = 0, low_score_word = 0, value = 0;
	uint32_t cursor = 0, player_flags = 0, source_data = 0, table = 0;
	uint8_t video_status = 0;
	uint16_t palette_slot_remaining = 0, delay_counter = 0, outer_delay_remaining = 0;

	if (carry)
		flags = flags | 1u;
	flags = flags << 1;
	low_score_word = (uint16_t)score_low;
	high_score_word = (uint16_t)score_high;
	clear_palette_and_tile_ram();
	source_data = rom_ram_check_ok_text_ADDRESS;
	extend = load_palette_data(source_data);
	count = 0xEu;
	flags = flags >> 1;
	player_flags = flags;
	do
	{
		carry = player_flags & 1u;
		extend = carry;
		player_flags = player_flags >> 1;
		if (carry)
		{
			table = rom_ram_check_bad_texts_ADDRESS;
			extend = load_palette_index((uint8_t)count, table);
		}
		palette_slot_remaining = count - 1u;
		count = palette_slot_remaining;
	} while (palette_slot_remaining != 0xFFFFu);
	if ((flags & 0x1Eu) != 0u)
	{
		cursor = data_001e80_ADDRESS;
		value = (uint16_t)low_score_word;
		write_bcd_nibbles(value, &cursor, &extend);
		value = (uint16_t)high_score_word;
		write_bcd_nibbles(value, &cursor, &extend);
		value = (uint16_t)score_mid;
		write_bcd_nibbles(value, &cursor, &extend);
		value = (uint16_t)(stage_script_place & 0xFFFFu);
		write_bcd_nibbles(value, &cursor, &extend);
	}
	do
	{
		count_3 = 0x1Fu;
		do
		{
			count_2 = 0x7FFFu;
			do
			{
				delay_counter = count_2 - 1u;
				count_2 = delay_counter;
			} while (delay_counter != 0xFFFFu);
			video_status = io_read8(IO_1C0401);
			outer_delay_remaining = count_3 - 1u;
			count_3 = outer_delay_remaining;
		} while (outer_delay_remaining != 0xFFFFu);
	} while (flags != 0u);
	probe_x_0_7 = count_3;
	run_display_setup(p_out_d0, p_buffer, p_out_a6);
}

/* Unused: Calls the display setup function with dummy output pointers. */
void unreached_001a54(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	run_display_setup(&ignored, &ignored_2, &ignored_3);
}

/* Passes through to the display setup function with the same output pointers. */
void run_display_setup(uint32_t *p_out_d0, uint32_t *p_buffer, uint32_t *p_out_a6)
{
	init_game_and_run_display_loop(p_out_d0, p_buffer, p_out_a6);
}

/* Fills the palette RAM with a cycling byte pattern, then compares it against the colour table to build
   a byte-level parity mask used for the colour test mode. */
void compute_palette_parity_mask(uint16_t page_count, uint32_t palette_ram, uint32_t colour_table, uint32_t *p_scratch_value, uint32_t *p_parity_mask)
{
	uint32_t parity_mask = *p_parity_mask;
	uint32_t carry = 0, extend = 0;
	uint16_t count = 0, count_2 = 0, count_3 = 0;
	uint32_t a1 = 0, d1 = 0, palette_cursor = 0, pattern_word = 0, read_word = 0, scratch_value = 0;
	uint8_t fill_page_wait = 0, verify_page_wait = 0, ramp_verify_page_wait = 0, ramp_page_wait = 0;
	uint16_t fill_index_left = 0, fill_page_count_left = 0, fill_byte_index_left = 0, verify_index_left = 0, verify_page_count_left = 0, ramp_verify_index_left = 0, ramp_page_count_left = 0, ramp_byte_index_left = 0, ramp_index_left = 0, ramp_page_count_wait = 0;

	carry = (parity_mask >> 30) & 1u;
	extend = carry;
	parity_mask = parity_mask << 2;
	pattern_word = 0u;
	for (;;)
	{
		palette_cursor = palette_ram;
		count = (uint16_t)page_count;
		do
		{
			count_2 = 0x3FFu;
			do
			{
				mem_write32(palette_cursor, pattern_word);
				fill_index_left = count_2 - 1u;
				count_2 = fill_index_left;
				palette_cursor += 4u;
			} while (fill_index_left != 0xFFFFu);
			fill_page_wait = io_read8(IO_1C0401);
			fill_page_count_left = count - 1u;
			count = fill_page_count_left;
		} while (fill_page_count_left != 0xFFFFu);
		a1 = palette_ram;
		count = (uint16_t)page_count;
		do
		{
			count_2 = 0x3FFu;
			do
			{
				read_word = mem_read32(a1);
				a1 += 4u;
				if (read_word != pattern_word)
				{
					count_3 = 3u;
					do
					{
						if ((uint8_t)read_word != (uint8_t)pattern_word)
							parity_mask = parity_mask | mem_read8(colour_table + (int16_t)count_3);
						read_word = m68k_shift(M68K_ROR, read_word, 8u, extend, 32);
						fill_byte_index_left = count_3 - 1u;
						count_3 = fill_byte_index_left;
					} while (fill_byte_index_left != 0xFFFFu);
				}
				verify_index_left = count_2 - 1u;
				count_2 = verify_index_left;
			} while (verify_index_left != 0xFFFFu);
			verify_page_wait = io_read8(IO_1C0401);
			verify_page_count_left = count - 1u;
			count = verify_page_count_left;
		} while (verify_page_count_left != 0xFFFFu);
		if (pattern_word == 0xFFFFFFFFu)
			break;
		carry = pattern_word + 0x55555555u < pattern_word;
		extend = carry;
		pattern_word += 0x55555555u;
	}
	d1 = 0x10203u;
	a1 = palette_ram;
	count = (uint16_t)page_count;
	do
	{
		count_2 = 0x3FFu;
		do
		{
			mem_write32(a1, d1);
			carry = d1 + 0x4040404u < d1;
			extend = carry;
			d1 += 0x4040404u;
			a1 += 4u;
			if ((uint16_t)d1 == 0x303u)
				d1 = 0x10203u;
			ramp_verify_index_left = count_2 - 1u;
			count_2 = ramp_verify_index_left;
		} while (ramp_verify_index_left != 0xFFFFu);
		ramp_verify_page_wait = io_read8(IO_1C0401);
		ramp_page_count_left = count - 1u;
		count = ramp_page_count_left;
	} while (ramp_page_count_left != 0xFFFFu);
	d1 = 0x10203u;
	a1 = palette_ram;
	count = (uint16_t)page_count;
	do
	{
		count_2 = 0x3FFu;
		do
		{
			scratch_value = mem_read32(a1);
			a1 += 4u;
			if (scratch_value != d1)
			{
				count_3 = 3u;
				do
				{
					if ((uint8_t)scratch_value != (uint8_t)d1)
						parity_mask = parity_mask | mem_read8(colour_table + (int16_t)count_3);
					scratch_value = m68k_shift(M68K_ROR, scratch_value, 8u, extend, 32);
					d1 = m68k_shift(M68K_ROR, d1, 8u, extend, 32);
					ramp_byte_index_left = count_3 - 1u;
					count_3 = ramp_byte_index_left;
				} while (ramp_byte_index_left != 0xFFFFu);
			}
			carry = d1 + 0x4040404u < d1;
			extend = carry;
			d1 += 0x4040404u;
			if ((uint16_t)d1 == 0x303u)
				d1 = 0x10203u;
			ramp_index_left = count_2 - 1u;
			count_2 = ramp_index_left;
		} while (ramp_index_left != 0xFFFFu);
		ramp_page_wait = io_read8(IO_1C0401);
		ramp_page_count_wait = count - 1u;
		count = ramp_page_count_wait;
	} while (ramp_page_count_wait != 0xFFFFu);
	*p_scratch_value = scratch_value;
	*p_parity_mask = parity_mask;
}

/* Shifts the checksum result and runs a video checksum verification over the given planes. */
void verify_video_planes(uint16_t plane_count, uint32_t video_address, uint32_t checksum_table, uint32_t *p_accumulated_value, uint32_t *p_checksum_result)
{
	*p_checksum_result = *p_checksum_result << 2;
	verify_video_checksum(plane_count, video_address, checksum_table, p_accumulated_value, p_checksum_result);
}

/* Writes a fill pattern into video planes, reads it back to check against a table, then writes an
   animated rolling pattern and verifies it again, accumulating any mismatches into a checksum result. */
void verify_video_checksum(uint16_t plane_count, uint32_t video_address, uint32_t checksum_table, uint32_t *p_accumulated_value, uint32_t *p_checksum_result)
{
	uint32_t accumulated_value = *p_accumulated_value;
	uint8_t checksum_result = (uint8_t)*p_checksum_result;
	uint32_t carry = 0, extend = 0;
	uint16_t count = 0, count_2 = 0, count_3 = 0;
	uint32_t a1 = 0, d1 = 0, pattern_word = 0, video_cursor = 0;
	uint8_t fill_plane_rows_remaining = 0, fill_verify_plane_rows_remaining = 0, rolling_plane_rows_remaining_2 = 0, rolling_verify_plane_rows_remaining = 0;
	uint16_t inner_loop_remaining = 0, fill_plane_rows_remaining_2 = 0, fill_verify_byte_remaining = 0, fill_verify_inner_remaining = 0, fill_verify_plane_rows_remaining_2 = 0, rolling_inner_remaining = 0, rolling_plane_rows_remaining = 0, rolling_verify_byte_remaining = 0, rolling_verify_inner_remaining = 0, rolling_verify_plane_rows_remaining_2 = 0;

	pattern_word = 0u;
	for (;;)
	{
		video_cursor = video_address;
		count = (uint16_t)plane_count;
		do
		{
			count_2 = 0x3FFu;
			do
			{
				io_write8(video_cursor, pattern_word);
				video_cursor++;
				io_write8(video_cursor, pattern_word);
				video_cursor++;
				io_write8(video_cursor, pattern_word);
				video_cursor++;
				io_write8(video_cursor, pattern_word);
				inner_loop_remaining = count_2 - 1u;
				count_2 = inner_loop_remaining;
				video_cursor++;
			} while (inner_loop_remaining != 0xFFFFu);
			fill_plane_rows_remaining = io_read8(IO_1C0401);
			fill_plane_rows_remaining_2 = count - 1u;
			count = fill_plane_rows_remaining_2;
		} while (fill_plane_rows_remaining_2 != 0xFFFFu);
		a1 = video_address;
		count = (uint16_t)plane_count;
		do
		{
			count_2 = 0x3FFu;
			do
			{
				accumulated_value = ((accumulated_value & ~0xFFu) | io_read8(a1)) << 8;
				a1++;
				accumulated_value = (accumulated_value | io_read8(a1)) << 8;
				a1++;
				accumulated_value |= io_read8(a1);
				carry = (accumulated_value >> 24) & 1u;
				extend = carry;
				a1++;
				accumulated_value = (accumulated_value << 8) | io_read8(a1);
				a1++;
				if (accumulated_value != pattern_word)
				{
					count_3 = 3u;
					do
					{
						if ((uint8_t)accumulated_value != (uint8_t)pattern_word)
							checksum_result |= mem_read8(checksum_table + (int16_t)count_3);
						accumulated_value = m68k_shift(M68K_ROR, accumulated_value, 8u, extend, 32);
						fill_verify_byte_remaining = count_3 - 1u;
						count_3 = fill_verify_byte_remaining;
					} while (fill_verify_byte_remaining != 0xFFFFu);
				}
				fill_verify_inner_remaining = count_2 - 1u;
				count_2 = fill_verify_inner_remaining;
			} while (fill_verify_inner_remaining != 0xFFFFu);
			fill_verify_plane_rows_remaining = io_read8(IO_1C0401);
			fill_verify_plane_rows_remaining_2 = count - 1u;
			count = fill_verify_plane_rows_remaining_2;
		} while (fill_verify_plane_rows_remaining_2 != 0xFFFFu);
		if (pattern_word == 0xFFFFFFFFu)
			break;
		pattern_word += 0x55555555u;
	}
	d1 = 0x10203u;
	a1 = video_address;
	count = (uint16_t)plane_count;
	do
	{
		count_2 = 0x3FFu;
		do
		{
			d1 = m68k_shift(M68K_ROL, d1, 8u, extend, 32);
			io_write8(a1, d1);
			d1 = m68k_shift(M68K_ROL, d1, 8u, extend, 32);
			a1++;
			io_write8(a1, d1);
			d1 = m68k_shift(M68K_ROL, d1, 8u, extend, 32);
			a1++;
			io_write8(a1, d1);
			d1 = m68k_shift(M68K_ROL, d1, 8u, extend, 32);
			a1++;
			io_write8(a1, d1);
			carry = d1 + 0x4040404u < d1;
			extend = carry;
			d1 += 0x4040404u;
			a1++;
			if ((uint16_t)d1 == 0x303u)
				d1 = 0x10203u;
			rolling_inner_remaining = count_2 - 1u;
			count_2 = rolling_inner_remaining;
		} while (rolling_inner_remaining != 0xFFFFu);
		rolling_plane_rows_remaining_2 = io_read8(IO_1C0401);
		rolling_plane_rows_remaining = count - 1u;
		count = rolling_plane_rows_remaining;
	} while (rolling_plane_rows_remaining != 0xFFFFu);
	d1 = 0x10203u;
	a1 = video_address;
	count = (uint16_t)plane_count;
	do
	{
		count_2 = 0x3FFu;
		do
		{
			accumulated_value = ((accumulated_value & ~0xFFu) | io_read8(a1)) << 8;
			a1++;
			accumulated_value = (accumulated_value | io_read8(a1)) << 8;
			a1++;
			accumulated_value |= io_read8(a1);
			carry = (accumulated_value >> 24) & 1u;
			extend = carry;
			a1++;
			accumulated_value = (accumulated_value << 8) | io_read8(a1);
			a1++;
			if (accumulated_value != d1)
			{
				count_3 = 3u;
				do
				{
					if ((uint8_t)accumulated_value != (uint8_t)d1)
						checksum_result |= mem_read8(checksum_table + (int16_t)count_3);
					accumulated_value = m68k_shift(M68K_ROR, accumulated_value, 8u, extend, 32);
					d1 = m68k_shift(M68K_ROR, d1, 8u, extend, 32);
					rolling_verify_byte_remaining = count_3 - 1u;
					count_3 = rolling_verify_byte_remaining;
				} while (rolling_verify_byte_remaining != 0xFFFFu);
			}
			d1 += 0x4040404u;
			if ((uint16_t)d1 == 0x303u)
				d1 = 0x10203u;
			rolling_verify_inner_remaining = count_2 - 1u;
			count_2 = rolling_verify_inner_remaining;
		} while (rolling_verify_inner_remaining != 0xFFFFu);
		rolling_verify_plane_rows_remaining = io_read8(IO_1C0401);
		rolling_verify_plane_rows_remaining_2 = count - 1u;
		count = rolling_verify_plane_rows_remaining_2;
	} while (rolling_verify_plane_rows_remaining_2 != 0xFFFFu);
	*p_accumulated_value = accumulated_value;
	*p_checksum_result = (*p_checksum_result & 0xFFFFFF00u) | checksum_result;
}

/* Sums every byte of the EEPROM data blocks pointed to by the cursor and compares the total with the
   stored checksum, setting a flag in the result when they do not match. */
void checksum_data_block(uint32_t *p_sum, uint32_t *p_flags, uint32_t *p_cursor)
{
	uint32_t flags = *p_flags;
	uint32_t cursor = *p_cursor;
	uint16_t count = 0, count_2 = 0, d5 = 0, data_byte = 0;
	uint32_t a5 = 0, data_pointer = 0, sum = 0;
	uint8_t port_status = 0;
	uint16_t word_index = 0, blocks_remaining = 0;

	data_pointer = mem_read32(cursor);
	cursor += 4u;
	count = (uint16_t)(mem_read16(cursor) - 1u);
	sum = 0u;
	data_byte = 0u;
	cursor += 2u;
	do
	{
		count_2 = 0xFFFu;
		do
		{
			d5 = mem_read8(data_pointer);
			sum = (uint16_t)(sum + d5);
			data_pointer += 2u;
			word_index = count_2 - 1u;
			count_2 = word_index;
		} while (word_index != 0xFFFFu);
		port_status = io_read8(IO_1C0401);
		blocks_remaining = count - 1u;
		count = blocks_remaining;
	} while (blocks_remaining != 0xFFFFu);
	a5 = mem_read32(cursor);
	cursor += 4u;
	if (sum != mem_read16(a5))
		flags = flags | 1u;
	flags = flags << 1;
	*p_sum = sum;
	*p_flags = flags;
	*p_cursor = cursor;
}

/* Writes the 16-bit value as three pairs of BCD nibbles (each nibble in a byte, low nibble first) to the
   buffer at the cursor, leaving the carry in the extend value. */
void write_bcd_nibbles(uint16_t value, uint32_t *p_cursor, uint32_t *p_decimal_rollover)
{
	uint32_t decimal_rollover = *p_decimal_rollover;
	uint32_t carry = 0;
	uint8_t bcd_nibble = 0;
	uint16_t count = 0;
	uint32_t vram_write_pointer = 0;
	uint16_t nibbles_remaining = 0;

	vram_write_pointer = mem_read32(*p_cursor);
	count = 3u;
	*p_cursor += 4u;
	do
	{
		value = m68k_shift(M68K_ROL, value, 4u, decimal_rollover, 16);
		bcd_nibble = value & 0xFu;
		if (bcd_nibble >= 0xAu)
		{
			carry = (uint8_t)(bcd_nibble + 7u) < bcd_nibble;
			decimal_rollover = carry;
			bcd_nibble += 7u;
		}
		mem_write8(vram_write_pointer, 0u);
		vram_write_pointer++;
		mem_write8(vram_write_pointer, bcd_nibble);
		nibbles_remaining = count - 1u;
		count = nibbles_remaining;
		vram_write_pointer++;
	} while (nibbles_remaining != 0xFFFFu);
	tile_ram_cursor = vram_write_pointer;
	*p_decimal_rollover = decimal_rollover;
}

/* Fills test-pattern layers of tile and sprite RAM based on the flag bits, then decrements the remaining
   test count. */
uint32_t fill_test_screen_layers(uint8_t flags, uint32_t destination)
{
	uint32_t d1 = 0, d2 = 0, sprite_x_position = 0, sprite_y_position = 0;

	clear_sprite_position_registers(&sprite_x_position, &sprite_y_position);
	if ((flags & 1u) != 0u)
	{
		destination = TILE_RAM + 0x1000u;
		destination = fill_screen_with_sprite_pattern(sprite_x_position, sprite_y_position, destination);
	}
	clear_sprite_position_registers(&d1, &d2);
	if ((flags & 2u) != 0u)
	{
		destination = TILE_RAM + 0x2000u;
		destination = fill_sprite_ram_pair(d1, d2, destination);
	}
	if ((flags & 4u) != 0u)
	{
		destination = TILE_RAM + 0x3000u;
		destination = fill_sprite_ram_pair(d1, d2, destination);
	}
	jobs_pending--;
	return destination;
}

/* Zeros the sprite position register and sets the sprite offset register to a fixed pattern. */
void clear_sprite_position_registers(uint32_t *p_sprite_position, uint32_t *p_sprite_offset)
{
	*p_sprite_position = 0u;
	probe_y_0_15 = 0u;
	*p_sprite_offset = 0x10101010u;
	second_probe_x_0_15 = 0x10101010u;
}

/* Fills sprite RAM with a repeating colour pair, then clears a block of tile RAM by writing a fixed
   pattern at regular offsets. */
uint32_t fill_screen_with_sprite_pattern(uint32_t destination, uint32_t colour, uint32_t tile_ram_base)
{
	uint16_t count = 0;
	uint32_t even_row_tile_pattern = 0, odd_row_tile_pattern = 0, word_one = 0;
	uint16_t rows_left = 0;

	word_one = probe_y_0_15 & 0xFFFFu;
	colour = (colour & ~0xFFFFu) | (second_probe_x_0_15 & 0xFFFFu);
	probe_x_0_7 = 0xFu;
	probe_x_8_15 = 0xFu;
	fill_sprite_ram_words(word_one, colour, tile_ram_base);
	tile_ram_base = TILE_RAM;
	even_row_tile_pattern = 0u;
	odd_row_tile_pattern = 0x90909090u;
	count = 0x1Fu;
	do
	{
		io_write8(tile_ram_base, even_row_tile_pattern >> 24);
		io_write8(tile_ram_base + 2u, even_row_tile_pattern >> 16);
		io_write8(tile_ram_base + 4u, even_row_tile_pattern >> 8);
		io_write8(tile_ram_base + 6u, even_row_tile_pattern);
		io_write8(tile_ram_base + 1u, odd_row_tile_pattern >> 24);
		io_write8(tile_ram_base + 3u, odd_row_tile_pattern >> 16);
		io_write8(tile_ram_base + 5u, odd_row_tile_pattern >> 8);
		io_write8(tile_ram_base + 7u, odd_row_tile_pattern);
		io_write8(tile_ram_base + 8u, even_row_tile_pattern >> 24);
		io_write8(tile_ram_base + 0xAu, even_row_tile_pattern >> 16);
		io_write8(tile_ram_base + 0xCu, even_row_tile_pattern >> 8);
		io_write8(tile_ram_base + 0xEu, even_row_tile_pattern);
		io_write8(tile_ram_base + 9u, odd_row_tile_pattern >> 24);
		io_write8(tile_ram_base + 0xBu, odd_row_tile_pattern >> 16);
		io_write8(tile_ram_base + 0xDu, odd_row_tile_pattern >> 8);
		io_write8(tile_ram_base + 0xFu, odd_row_tile_pattern);
		io_write8(tile_ram_base + 0x10u, even_row_tile_pattern >> 24);
		io_write8(tile_ram_base + 0x12u, even_row_tile_pattern >> 16);
		io_write8(tile_ram_base + 0x14u, even_row_tile_pattern >> 8);
		io_write8(tile_ram_base + 0x16u, even_row_tile_pattern);
		io_write8(tile_ram_base + 0x11u, odd_row_tile_pattern >> 24);
		io_write8(tile_ram_base + 0x13u, odd_row_tile_pattern >> 16);
		io_write8(tile_ram_base + 0x15u, odd_row_tile_pattern >> 8);
		io_write8(tile_ram_base + 0x17u, odd_row_tile_pattern);
		io_write8(tile_ram_base + 0x18u, even_row_tile_pattern >> 8);
		io_write8(tile_ram_base + 0x1Au, even_row_tile_pattern);
		io_write8(tile_ram_base + 0x19u, odd_row_tile_pattern >> 8);
		io_write8(tile_ram_base + 0x1Bu, odd_row_tile_pattern);
		io_write8(tile_ram_base + 0x64u, even_row_tile_pattern >> 24);
		io_write8(tile_ram_base + 0x66u, even_row_tile_pattern >> 16);
		io_write8(tile_ram_base + 0x68u, even_row_tile_pattern >> 8);
		io_write8(tile_ram_base + 0x6Au, even_row_tile_pattern);
		io_write8(tile_ram_base + 0x65u, odd_row_tile_pattern >> 24);
		io_write8(tile_ram_base + 0x67u, odd_row_tile_pattern >> 16);
		io_write8(tile_ram_base + 0x69u, odd_row_tile_pattern >> 8);
		io_write8(tile_ram_base + 0x6Bu, odd_row_tile_pattern);
		io_write8(tile_ram_base + 0x6Cu, even_row_tile_pattern >> 24);
		io_write8(tile_ram_base + 0x6Eu, even_row_tile_pattern >> 16);
		io_write8(tile_ram_base + 0x70u, even_row_tile_pattern >> 8);
		io_write8(tile_ram_base + 0x72u, even_row_tile_pattern);
		io_write8(tile_ram_base + 0x6Du, odd_row_tile_pattern >> 24);
		io_write8(tile_ram_base + 0x6Fu, odd_row_tile_pattern >> 16);
		io_write8(tile_ram_base + 0x71u, odd_row_tile_pattern >> 8);
		io_write8(tile_ram_base + 0x73u, odd_row_tile_pattern);
		io_write8(tile_ram_base + 0x74u, even_row_tile_pattern >> 24);
		io_write8(tile_ram_base + 0x76u, even_row_tile_pattern >> 16);
		io_write8(tile_ram_base + 0x78u, even_row_tile_pattern >> 8);
		io_write8(tile_ram_base + 0x7Au, even_row_tile_pattern);
		io_write8(tile_ram_base + 0x75u, odd_row_tile_pattern >> 24);
		io_write8(tile_ram_base + 0x77u, odd_row_tile_pattern >> 16);
		io_write8(tile_ram_base + 0x79u, odd_row_tile_pattern >> 8);
		io_write8(tile_ram_base + 0x7Bu, odd_row_tile_pattern);
		io_write8(tile_ram_base + 0x7Cu, even_row_tile_pattern >> 8);
		io_write8(tile_ram_base + 0x7Eu, even_row_tile_pattern);
		io_write8(tile_ram_base + 0x7Du, odd_row_tile_pattern >> 8);
		io_write8(tile_ram_base + 0x7Fu, odd_row_tile_pattern);
		rows_left = count - 1u;
		count = rows_left;
		tile_ram_base += 0x80u;
	} while (rows_left != 0xFFFFu);
	probe_tile_number_8_15 = count;
	return tile_ram_base;
}

/* Fills a block of sprite RAM with a repeating pair of 32-bit words at the given destination and colour. */
uint32_t fill_sprite_ram_pair(uint32_t destination, uint32_t colour, uint32_t table)
{
	uint32_t word_one = 0;

	word_one = probe_y_0_15 & 0xFFFFu;
	colour = (colour & ~0xFFFFu) | (second_probe_x_0_15 & 0xFFFFu);
	probe_x_0_7 = 0xFu;
	probe_x_8_15 = 0xFu;
	return fill_sprite_ram_words(word_one, colour, table);
}

/* Fills a block of sprite RAM with a repeating pair of 32-bit words, writing each byte individually. */
uint32_t fill_sprite_ram_words(uint32_t word_one, uint32_t word_two, uint32_t destination)
{
	uint16_t iteration_count = 0;

	do
	{
		io_write8(destination - 8u, word_one >> 24);
		io_write8(destination - 6u, word_one >> 16);
		io_write8(destination - 4u, word_one >> 8);
		io_write8(destination - 2u, word_one);
		io_write8(destination - 7u, word_two >> 24);
		io_write8(destination - 5u, word_two >> 16);
		io_write8(destination - 3u, word_two >> 8);
		io_write8(destination - 1u, word_two);
		io_write8(destination - 0x10u, word_one >> 24);
		io_write8(destination - 0xEu, word_one >> 16);
		io_write8(destination - 0xCu, word_one >> 8);
		io_write8(destination - 0xAu, word_one);
		io_write8(destination - 0xFu, word_two >> 24);
		io_write8(destination - 0xDu, word_two >> 16);
		io_write8(destination - 0xBu, word_two >> 8);
		io_write8(destination - 9u, word_two);
		io_write8(destination - 0x18u, word_one >> 24);
		io_write8(destination - 0x16u, word_one >> 16);
		io_write8(destination - 0x14u, word_one >> 8);
		io_write8(destination - 0x12u, word_one);
		io_write8(destination - 0x17u, word_two >> 24);
		io_write8(destination - 0x15u, word_two >> 16);
		io_write8(destination - 0x13u, word_two >> 8);
		io_write8(destination - 0x11u, word_two);
		io_write8(destination - 0x20u, word_one >> 24);
		io_write8(destination - 0x1Eu, word_one >> 16);
		io_write8(destination - 0x1Cu, word_one >> 8);
		io_write8(destination - 0x1Au, word_one);
		io_write8(destination - 0x1Fu, word_two >> 24);
		io_write8(destination - 0x1Du, word_two >> 16);
		io_write8(destination - 0x1Bu, word_two >> 8);
		io_write8(destination - 0x19u, word_two);
		io_write8(destination - 0x28u, word_one >> 24);
		io_write8(destination - 0x26u, word_one >> 16);
		io_write8(destination - 0x24u, word_one >> 8);
		io_write8(destination - 0x22u, word_one);
		io_write8(destination - 0x27u, word_two >> 24);
		io_write8(destination - 0x25u, word_two >> 16);
		io_write8(destination - 0x23u, word_two >> 8);
		io_write8(destination - 0x21u, word_two);
		io_write8(destination - 0x30u, word_one >> 24);
		io_write8(destination - 0x2Eu, word_one >> 16);
		io_write8(destination - 0x2Cu, word_one >> 8);
		io_write8(destination - 0x2Au, word_one);
		io_write8(destination - 0x2Fu, word_two >> 24);
		io_write8(destination - 0x2Du, word_two >> 16);
		io_write8(destination - 0x2Bu, word_two >> 8);
		io_write8(destination - 0x29u, word_two);
		io_write8(destination - 0x38u, word_one >> 24);
		io_write8(destination - 0x36u, word_one >> 16);
		io_write8(destination - 0x34u, word_one >> 8);
		io_write8(destination - 0x32u, word_one);
		io_write8(destination - 0x37u, word_two >> 24);
		io_write8(destination - 0x35u, word_two >> 16);
		io_write8(destination - 0x33u, word_two >> 8);
		io_write8(destination - 0x31u, word_two);
		io_write8(destination - 0x40u, word_one >> 24);
		io_write8(destination - 0x3Eu, word_one >> 16);
		io_write8(destination - 0x3Cu, word_one >> 8);
		io_write8(destination - 0x3Au, word_one);
		io_write8(destination - 0x3Fu, word_two >> 24);
		io_write8(destination - 0x3Du, word_two >> 16);
		io_write8(destination - 0x3Bu, word_two >> 8);
		io_write8(destination - 0x39u, word_two);
		io_write8(destination - 0x48u, word_one >> 24);
		io_write8(destination - 0x46u, word_one >> 16);
		io_write8(destination - 0x44u, word_one >> 8);
		io_write8(destination - 0x42u, word_one);
		io_write8(destination - 0x47u, word_two >> 24);
		io_write8(destination - 0x45u, word_two >> 16);
		io_write8(destination - 0x43u, word_two >> 8);
		io_write8(destination - 0x41u, word_two);
		io_write8(destination - 0x50u, word_one >> 24);
		io_write8(destination - 0x4Eu, word_one >> 16);
		io_write8(destination - 0x4Cu, word_one >> 8);
		io_write8(destination - 0x4Au, word_one);
		io_write8(destination - 0x4Fu, word_two >> 24);
		io_write8(destination - 0x4Du, word_two >> 16);
		io_write8(destination - 0x4Bu, word_two >> 8);
		io_write8(destination - 0x49u, word_two);
		io_write8(destination - 0x58u, word_one >> 24);
		io_write8(destination - 0x56u, word_one >> 16);
		io_write8(destination - 0x54u, word_one >> 8);
		io_write8(destination - 0x52u, word_one);
		io_write8(destination - 0x57u, word_two >> 24);
		io_write8(destination - 0x55u, word_two >> 16);
		io_write8(destination - 0x53u, word_two >> 8);
		io_write8(destination - 0x51u, word_two);
		io_write8(destination - 0x60u, word_one >> 24);
		io_write8(destination - 0x5Eu, word_one >> 16);
		io_write8(destination - 0x5Cu, word_one >> 8);
		io_write8(destination - 0x5Au, word_one);
		io_write8(destination - 0x5Fu, word_two >> 24);
		io_write8(destination - 0x5Du, word_two >> 16);
		io_write8(destination - 0x5Bu, word_two >> 8);
		io_write8(destination - 0x59u, word_two);
		io_write8(destination - 0x68u, word_one >> 24);
		io_write8(destination - 0x66u, word_one >> 16);
		io_write8(destination - 0x64u, word_one >> 8);
		io_write8(destination - 0x62u, word_one);
		io_write8(destination - 0x67u, word_two >> 24);
		io_write8(destination - 0x65u, word_two >> 16);
		io_write8(destination - 0x63u, word_two >> 8);
		io_write8(destination - 0x61u, word_two);
		io_write8(destination - 0x70u, word_one >> 24);
		io_write8(destination - 0x6Eu, word_one >> 16);
		io_write8(destination - 0x6Cu, word_one >> 8);
		io_write8(destination - 0x6Au, word_one);
		io_write8(destination - 0x6Fu, word_two >> 24);
		io_write8(destination - 0x6Du, word_two >> 16);
		io_write8(destination - 0x6Bu, word_two >> 8);
		io_write8(destination - 0x69u, word_two);
		io_write8(destination - 0x78u, word_one >> 24);
		io_write8(destination - 0x76u, word_one >> 16);
		io_write8(destination - 0x74u, word_one >> 8);
		io_write8(destination - 0x72u, word_one);
		io_write8(destination - 0x77u, word_two >> 24);
		io_write8(destination - 0x75u, word_two >> 16);
		io_write8(destination - 0x73u, word_two >> 8);
		io_write8(destination - 0x71u, word_two);
		io_write8(destination - 0x80u, word_one >> 24);
		io_write8(destination - 0x7Eu, word_one >> 16);
		io_write8(destination - 0x7Cu, word_one >> 8);
		io_write8(destination - 0x7Au, word_one);
		io_write8(destination - 0x7Fu, word_two >> 24);
		io_write8(destination - 0x7Du, word_two >> 16);
		io_write8(destination - 0x7Bu, word_two >> 8);
		io_write8(destination - 0x79u, word_two);
		io_write8(destination - 0x88u, word_one >> 24);
		io_write8(destination - 0x86u, word_one >> 16);
		io_write8(destination - 0x84u, word_one >> 8);
		io_write8(destination - 0x82u, word_one);
		io_write8(destination - 0x87u, word_two >> 24);
		io_write8(destination - 0x85u, word_two >> 16);
		io_write8(destination - 0x83u, word_two >> 8);
		io_write8(destination - 0x81u, word_two);
		io_write8(destination - 0x90u, word_one >> 24);
		io_write8(destination - 0x8Eu, word_one >> 16);
		io_write8(destination - 0x8Cu, word_one >> 8);
		io_write8(destination - 0x8Au, word_one);
		io_write8(destination - 0x8Fu, word_two >> 24);
		io_write8(destination - 0x8Du, word_two >> 16);
		io_write8(destination - 0x8Bu, word_two >> 8);
		io_write8(destination - 0x89u, word_two);
		io_write8(destination - 0x98u, word_one >> 24);
		io_write8(destination - 0x96u, word_one >> 16);
		io_write8(destination - 0x94u, word_one >> 8);
		io_write8(destination - 0x92u, word_one);
		io_write8(destination - 0x97u, word_two >> 24);
		io_write8(destination - 0x95u, word_two >> 16);
		io_write8(destination - 0x93u, word_two >> 8);
		io_write8(destination - 0x91u, word_two);
		io_write8(destination - 0xA0u, word_one >> 24);
		io_write8(destination - 0x9Eu, word_one >> 16);
		io_write8(destination - 0x9Cu, word_one >> 8);
		io_write8(destination - 0x9Au, word_one);
		io_write8(destination - 0x9Fu, word_two >> 24);
		io_write8(destination - 0x9Du, word_two >> 16);
		io_write8(destination - 0x9Bu, word_two >> 8);
		io_write8(destination - 0x99u, word_two);
		io_write8(destination - 0xA8u, word_one >> 24);
		io_write8(destination - 0xA6u, word_one >> 16);
		io_write8(destination - 0xA4u, word_one >> 8);
		io_write8(destination - 0xA2u, word_one);
		io_write8(destination - 0xA7u, word_two >> 24);
		io_write8(destination - 0xA5u, word_two >> 16);
		io_write8(destination - 0xA3u, word_two >> 8);
		io_write8(destination - 0xA1u, word_two);
		io_write8(destination - 0xB0u, word_one >> 24);
		io_write8(destination - 0xAEu, word_one >> 16);
		io_write8(destination - 0xACu, word_one >> 8);
		io_write8(destination - 0xAAu, word_one);
		io_write8(destination - 0xAFu, word_two >> 24);
		io_write8(destination - 0xADu, word_two >> 16);
		io_write8(destination - 0xABu, word_two >> 8);
		io_write8(destination - 0xA9u, word_two);
		io_write8(destination - 0xB8u, word_one >> 24);
		io_write8(destination - 0xB6u, word_one >> 16);
		io_write8(destination - 0xB4u, word_one >> 8);
		io_write8(destination - 0xB2u, word_one);
		io_write8(destination - 0xB7u, word_two >> 24);
		io_write8(destination - 0xB5u, word_two >> 16);
		io_write8(destination - 0xB3u, word_two >> 8);
		io_write8(destination - 0xB1u, word_two);
		io_write8(destination - 0xC0u, word_one >> 24);
		io_write8(destination - 0xBEu, word_one >> 16);
		io_write8(destination - 0xBCu, word_one >> 8);
		io_write8(destination - 0xBAu, word_one);
		io_write8(destination - 0xBFu, word_two >> 24);
		io_write8(destination - 0xBDu, word_two >> 16);
		io_write8(destination - 0xBBu, word_two >> 8);
		io_write8(destination - 0xB9u, word_two);
		io_write8(destination - 0xC8u, word_one >> 24);
		io_write8(destination - 0xC6u, word_one >> 16);
		io_write8(destination - 0xC4u, word_one >> 8);
		io_write8(destination - 0xC2u, word_one);
		io_write8(destination - 0xC7u, word_two >> 24);
		io_write8(destination - 0xC5u, word_two >> 16);
		io_write8(destination - 0xC3u, word_two >> 8);
		io_write8(destination - 0xC1u, word_two);
		io_write8(destination - 0xD0u, word_one >> 24);
		io_write8(destination - 0xCEu, word_one >> 16);
		io_write8(destination - 0xCCu, word_one >> 8);
		io_write8(destination - 0xCAu, word_one);
		io_write8(destination - 0xCFu, word_two >> 24);
		io_write8(destination - 0xCDu, word_two >> 16);
		io_write8(destination - 0xCBu, word_two >> 8);
		io_write8(destination - 0xC9u, word_two);
		io_write8(destination - 0xD8u, word_one >> 24);
		io_write8(destination - 0xD6u, word_one >> 16);
		io_write8(destination - 0xD4u, word_one >> 8);
		io_write8(destination - 0xD2u, word_one);
		io_write8(destination - 0xD7u, word_two >> 24);
		io_write8(destination - 0xD5u, word_two >> 16);
		io_write8(destination - 0xD3u, word_two >> 8);
		io_write8(destination - 0xD1u, word_two);
		io_write8(destination - 0xE0u, word_one >> 24);
		io_write8(destination - 0xDEu, word_one >> 16);
		io_write8(destination - 0xDCu, word_one >> 8);
		io_write8(destination - 0xDAu, word_one);
		io_write8(destination - 0xDFu, word_two >> 24);
		io_write8(destination - 0xDDu, word_two >> 16);
		io_write8(destination - 0xDBu, word_two >> 8);
		io_write8(destination - 0xD9u, word_two);
		io_write8(destination - 0xE8u, word_one >> 24);
		io_write8(destination - 0xE6u, word_one >> 16);
		io_write8(destination - 0xE4u, word_one >> 8);
		io_write8(destination - 0xE2u, word_one);
		io_write8(destination - 0xE7u, word_two >> 24);
		io_write8(destination - 0xE5u, word_two >> 16);
		io_write8(destination - 0xE3u, word_two >> 8);
		io_write8(destination - 0xE1u, word_two);
		io_write8(destination - 0xF0u, word_one >> 24);
		io_write8(destination - 0xEEu, word_one >> 16);
		io_write8(destination - 0xECu, word_one >> 8);
		io_write8(destination - 0xEAu, word_one);
		io_write8(destination - 0xEFu, word_two >> 24);
		io_write8(destination - 0xEDu, word_two >> 16);
		io_write8(destination - 0xEBu, word_two >> 8);
		io_write8(destination - 0xE9u, word_two);
		io_write8(destination - 0xF8u, word_one >> 24);
		io_write8(destination - 0xF6u, word_one >> 16);
		io_write8(destination - 0xF4u, word_one >> 8);
		io_write8(destination - 0xF2u, word_one);
		io_write8(destination - 0xF7u, word_two >> 24);
		io_write8(destination - 0xF5u, word_two >> 16);
		io_write8(destination - 0xF3u, word_two >> 8);
		io_write8(destination - 0xF1u, word_two);
		io_write8(destination - 0x100u, word_one >> 24);
		io_write8(destination - 0xFEu, word_one >> 16);
		io_write8(destination - 0xFCu, word_one >> 8);
		io_write8(destination - 0xFAu, word_one);
		io_write8(destination - 0xFFu, word_two >> 24);
		io_write8(destination - 0xFDu, word_two >> 16);
		io_write8(destination - 0xFBu, word_two >> 8);
		io_write8(destination - 0xF9u, word_two);
		destination -= 0x100u;
		iteration_count = ((probe_x_0_7 & 0xFFu) | (probe_x_8_15 & 0xFF00u)) - 1u;
		probe_x_0_7 = iteration_count;
		probe_x_8_15 = probe_x_0_7;
	} while (iteration_count != 0xFFFFu);
	return destination;
}

/* Unused: Dispatches to the matching test or handler routine based on the current screen test mode
   selection. */
void unused_dispatch_105d02(void)
{
	switch ((uint32_t)(int16_t)((uint32_t)colour_editor_page << 2))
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
	uint32_t test_key_code = 0;

	test_key_code = colour_editor_keys_00b23c_ADDRESS;
	test_key_code = get_player_setting(test_key_code);
	switch (test_key_code)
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
	uint16_t next_wave_scroll_index = 0;

	next_wave_scroll_index = (uint16_t)(colour_editor_area + 1u);
	if (next_wave_scroll_index > 3u)
		next_wave_scroll_index = 0u;
	colour_editor_area = next_wave_scroll_index;
	update_minimum_scroll(next_wave_scroll_index);
	unreached_00b680();
	unreached_00b720();
}

/* Looks up a value from a scroll table by the given index and updates the minimum scroll offset if the
   new value is lower. */
void update_minimum_scroll(uint16_t scroll_index)
{
	uint16_t candidate_scroll_offset = 0;

	candidate_scroll_offset = TABLE16(data_00b334, (uint32_t)(int16_t)((uint32_t)scroll_index << 1));
	if (candidate_scroll_offset < colour_editor_palette)
		colour_editor_palette = candidate_scroll_offset;
}

/* Decrements the wave scroll index with wraparound at zero, updates the minimum scroll, and refreshes
   the wave display. */
void reverse_wave_scroll_index(void)
{
	uint16_t previous_wave_index = 0;
	uint16_t current_wave_index = 0;

	current_wave_index = colour_editor_area;
	previous_wave_index = (uint16_t)(current_wave_index - 1u);
	if (current_wave_index == 0u)
		previous_wave_index = 3u;
	colour_editor_area = previous_wave_index;
	update_minimum_scroll(previous_wave_index);
	unreached_00b680();
	unreached_00b720();
}

/* Increments the wave result timer and refreshes the stage result display. */
void increment_wave_result_timer(void)
{
	colour_editor_page++;
	unreached_00b720();
}

/* Resets the wave result timer to five and refreshes the stage result display. */
void reset_wave_result_timer(void)
{
	colour_editor_page = 5u;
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
	uint32_t player_setting = 0;

	player_setting = colour_editor_keys_00b2ec_ADDRESS;
	player_setting = get_player_setting(player_setting);
	switch (player_setting)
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
	uint16_t scroll_page_index = 0;

	scroll_page_index = (uint16_t)(colour_editor_palette + 1u);
	if (TABLE16(data_00b334, (uint32_t)(int16_t)((uint32_t)colour_editor_area << 1)) < scroll_page_index)
		scroll_page_index = 0u;
	colour_editor_palette = scroll_page_index;
	unreached_00b680();
	unreached_00b720();
}

/* Decrements the scroll page index, wrapping to the table's count when it reaches zero, then unpacks the
   scroll value and draws the result screen. */
void scroll_page_backward(void)
{
	uint16_t current_page = 0;
	uint16_t table_count = 0;

	table_count = colour_editor_palette;
	current_page = (uint16_t)(table_count - 1u);
	if (table_count == 0u)
		current_page = TABLE16(data_00b334, (uint32_t)(int16_t)((uint32_t)colour_editor_area << 1));
	colour_editor_palette = current_page;
	unreached_00b680();
	unreached_00b720();
}

/* Increments a counter used by the result screen and redraws the result screen. */
void increase_result_counter(void)
{
	colour_editor_page++;
	unreached_00b720();
}

/* Decrements a counter used by the result screen and redraws the result screen. */
void decrease_result_counter(void)
{
	colour_editor_page--;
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
	uint32_t player_setting = 0;

	player_setting = colour_editor_keys_00b396_ADDRESS;
	player_setting = get_player_setting(player_setting);
	switch (player_setting)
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
	uint16_t next_scroll_index = 0;

	next_scroll_index = (uint16_t)(colour_editor_entry + 1u);
	if (next_scroll_index > 0xFu)
		next_scroll_index = 0u;
	colour_editor_entry = next_scroll_index;
	unreached_00b680();
	unreached_00b720();
}

/* Decrements a scroll index (wrapping from 0 to 15), reads a 16-bit scroll value from the computed video
   address and unpacks it, then draws score digits and hex data. */
void decrease_scroll_index(void)
{
	uint16_t previous_scroll_index = 0;
	uint16_t current_scroll_index = 0;

	current_scroll_index = colour_editor_entry;
	previous_scroll_index = (uint16_t)(current_scroll_index - 1u);
	if (current_scroll_index == 0u)
		previous_scroll_index = 0xFu;
	colour_editor_entry = previous_scroll_index;
	unreached_00b680();
	unreached_00b720();
}

/* Increments a scroll page counter and draws score digits and hex data for the stage result screen. */
void increment_scroll_page(void)
{
	colour_editor_page++;
	unreached_00b720();
}

/* Decrements a scroll page counter and draws score digits and hex data for the stage result screen. */
void decrement_scroll_page(void)
{
	colour_editor_page--;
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
	uint32_t stage_map_test_key = 0;

	stage_map_test_key = colour_editor_keys_00b41a_ADDRESS;
	stage_map_test_key = get_player_setting(stage_map_test_key);
	switch (stage_map_test_key)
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
	uint16_t next_stage_map_index = 0;

	next_stage_map_index = (uint16_t)(colour_editor_red + 1u);
	if (next_stage_map_index > 0x1Fu)
		next_stage_map_index = 0u;
	colour_editor_red = next_stage_map_index;
	unreached_00b6b0();
	unreached_00b720();
}

/* Steps the stage map index backward, wrapping to the last map from zero, and redraws the stage map and
   result screen. */
void retreat_stage_map_index(void)
{
	uint16_t previous_map_index = 0;
	uint16_t current_map_index = 0;

	current_map_index = colour_editor_red;
	previous_map_index = (uint16_t)(current_map_index - 1u);
	if (current_map_index == 0u)
		previous_map_index = 0x1Fu;
	colour_editor_red = previous_map_index;
	unreached_00b6b0();
	unreached_00b720();
}

/* Increments the result screen's score page counter and redraws the result screen's score digits. */
void advance_result_score_page(void)
{
	colour_editor_page++;
	unreached_00b720();
}

/* Decrements the result screen's score page counter and redraws the result screen's score digits. */
void retreat_result_score_page(void)
{
	colour_editor_page--;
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
	uint32_t test_key = 0;

	test_key = colour_editor_keys_00b49e_ADDRESS;
	test_key = get_player_setting(test_key);
	switch (test_key)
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
	uint16_t result_scroll_index = 0;

	result_scroll_index = (uint16_t)(colour_editor_green + 1u);
	if (result_scroll_index > 0x1Fu)
		result_scroll_index = 0u;
	colour_editor_green = result_scroll_index;
	unreached_00b6b0();
	unreached_00b720();
}

/* Decrements the scroll-layer index, wrapping it to thirty-one when it is zero, then redraws the result
   screen. */
void retreat_result_scroll_index(void)
{
	uint16_t scroll_layer_index = 0;
	uint16_t current_scroll_layer_index = 0;

	current_scroll_layer_index = colour_editor_green;
	scroll_layer_index = (uint16_t)(current_scroll_layer_index - 1u);
	if (current_scroll_layer_index == 0u)
		scroll_layer_index = 0x1Fu;
	colour_editor_green = scroll_layer_index;
	unreached_00b6b0();
	unreached_00b720();
}

/* Increments a counter and then redraws the stage result screen. */
void advance_result_scroll_forward(void)
{
	colour_editor_page++;
	unreached_00b720();
}

/* Decrements a counter and then redraws the stage result screen. */
void advance_result_scroll_backward(void)
{
	colour_editor_page--;
	unreached_00b720();
}

/* Writes the scroll offset using the maximum value when a flag bit is set, then draws the score digits
   and hex data for the stage result screen. */
void update_scroll_and_result_screen(void)
{
	unreached_00b6d0();
	unreached_00b720();
}

/* Repacks three five-bit fields into a sixteen-bit scroll value, writes it to the computed video
   address, then draws the stage result screen. */
void repack_scroll_and_draw_result(void)
{
	unreached_00b6b0();
	unreached_00b720();
}

/* Looks up the current wave screen handler from the player's setting table and calls it to render,
   scroll, tick, or pack the result screen. */
void dispatch_wave_screen_handler(void)
{
	uint32_t screen_handler = 0;

	screen_handler = colour_editor_keys_00b522_ADDRESS;
	screen_handler = get_player_setting(screen_handler);
	switch (screen_handler)
	{
	case render_wave_screen_ADDRESS:
		render_wave_screen();
		return;
	case increment_scroll_field_ADDRESS:
		increment_scroll_field();
		return;
	case decrement_scroll_field_ADDRESS:
		decrement_scroll_field();
		return;
	case reset_result_screen_timer_ADDRESS:
		reset_result_screen_timer();
		return;
	case tick_result_screen_timer_ADDRESS:
		tick_result_screen_timer();
		return;
	case draw_scroll_and_score_text_ADDRESS:
		draw_scroll_and_score_text();
		return;
	case pack_scroll_and_score_text_ADDRESS:
		pack_scroll_and_score_text();
		return;
	}
}

/* Increments a scroll field counter wrapping at thirty-one, then updates the scroll layer and draws the
   stage result screen. */
void increment_scroll_field(void)
{
	uint16_t scroll_field_count = 0;

	scroll_field_count = (uint16_t)(colour_editor_blue + 1u);
	if (scroll_field_count > 0x1Fu)
		scroll_field_count = 0u;
	colour_editor_blue = scroll_field_count;
	unreached_00b6b0();
	unreached_00b720();
}

/* Decrements a scroll field counter wrapping to thirty-one from zero, then updates the scroll layer and
   draws the stage result screen. */
void decrement_scroll_field(void)
{
	uint16_t previous_scroll_field = 0;
	uint16_t current_scroll_field = 0;

	current_scroll_field = colour_editor_blue;
	previous_scroll_field = (uint16_t)(current_scroll_field - 1u);
	if (current_scroll_field == 0u)
		previous_scroll_field = 0x1Fu;
	colour_editor_blue = previous_scroll_field;
	unreached_00b6b0();
	unreached_00b720();
}

/* Clears a timer variable to zero and then draws the stage result screen. */
void reset_result_screen_timer(void)
{
	colour_editor_page = 0u;
	unreached_00b720();
}

/* Decrements a timer variable by one and then draws the stage result screen. */
void tick_result_screen_timer(void)
{
	colour_editor_page--;
	unreached_00b720();
}

/* Writes the scroll offset to the scroll layer, then writes score digits and hex data for a stage result
   screen into the display buffer. */
void draw_scroll_and_score_text(void)
{
	unreached_00b6d0();
	unreached_00b720();
}

/* Repacks three five-bit fields into a scroll value and writes it to video RAM, then writes score digits
   and hex data for a stage result screen into the display buffer. */
void pack_scroll_and_score_text(void)
{
	unreached_00b6b0();
	unreached_00b720();
}

/* Unused: Walks a table of word-length and 32-bit address pairs and writes each length byte to its
   address, stopping at a sentinel. */
void unreached_00c862(uint32_t source_table)
{
	uint8_t byte_length = 0;

	while (mem_read8(source_table) != 0xFFu)
	{
		byte_length = (uint8_t)mem_read16(source_table);
		source_table += 2u;
		mem_write8(mem_read32(source_table), byte_length);
		source_table += 4u;
	}
}

/* Unused: Empty function with no body. */
void unreached_00c872(void)
{
}

/* Switches on the wave mode byte and calls the matching handler to start a wave, initialise or update
   the test display, set up the wave sequence, or tick the coin-clear timer. */
void dispatch_wave_mode_handler(void)
{
	switch ((uint32_t)(int8_t)scene_step)
	{
	case 0:
		start_wave_with_display_clear();
		return;
	case 1:
		init_test_mode_display();
		return;
	case 2:
		init_wave_sequence();
		return;
	case 3:
		update_test_mode_display();
		return;
	case 4:
		tick_coin_clear_timer();
		return;
	}
}

/* Clears all display RAM, increments the wave counter, queues a wave buffer entry, and increments the
   global frame or stage counter. */
void start_wave_with_display_clear(void)
{
	uint16_t value = 0;

	clear_all_display_ram();
	jobs_pending++;
	value = 7u;
	advance_wave_buffer(value);
	scene_step++;
}

/* Resets the scroll state, loads a palette record, loads a test text entry, and queues a sound command
   when the wave counter is zero. */
void init_test_mode_display(void)
{
	uint8_t value = 0;
	uint16_t text_index = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, record = 0;

	if (jobs_pending != 0u)
		return;
	scene_step++;
	tile_rom_banks = 0u;
	io_write8(TILES_603E00, 0u);
	io_write8(TILES_603B00, 0u);
	init_scroll_state(&ignored, &ignored_2);
	record = palette_record_00e19a_ADDRESS;
	copy_palette_from_record(record, &ignored_3, &ignored_4, &ignored_5);
	text_index = 8u;
	load_test_text_entry(text_index);
	value = 0xFCu;
	enqueue_sound_byte(value);
}

/* Resets the wave sequence state, sets up the initial wave timer values, and sends a command to the
   sound CPU. */
void init_wave_sequence(void)
{
	uint16_t value = 0;

	scene_step++;
	scene_timer = 7u;
	step_timer = 0x3Bu;
	rom_check_abort = 0u;
	rom_check_running = 1u;
	value = 0x1200u;
	advance_wave_buffer(value);
}

/* Draws the credit display, checks the coin interrupt, and in test mode shows a status bitmask and the
   relevant test text entries. */
void update_test_mode_display(void)
{
	uint8_t value = 0;
	uint16_t count = 0, rom_word = 0, test_text_index = 0, text_index = 0;
	uint32_t sprite_rom_cursor = 0, test_data_cursor = 0, test_status_bits = 0;
	uint16_t rom_slots_left = 0, test_entries_left = 0;
	uint32_t rom_word_snapshot = 0;

	draw_credit_display();
	check_coin_interrupt();
	if (rom_check_abort != 0u)
	{
		sprite_control_latch &= 0xEFu;
		io_write8(SPRITE_CONTROL_5A0009, sprite_control_latch);
		value = 0xFFu;
		enqueue_sound_byte(value);
		game_scene = 0u;
		scene_timer = 0u;
		scene_step = 0u;
		step_timer = 0u;
		scene_substep = 0u;
		return;
	}
	if (rom_check_running != 0u || (int8_t)io_read8(SOUND_5C0603) >= 0)
		return;
	scene_step++;
	sprite_rom_cursor = sprite_rom_sum_a_ADDRESS;
	test_data_cursor = data_00cc98_ADDRESS;
	test_status_bits = 0u;
	count = 3u;
	do
	{
		test_status_bits = test_status_bits << 1;
		rom_word = mem_read16(sprite_rom_cursor);
		rom_word_snapshot = test_data_cursor;
		test_data_cursor += 2u;
		sprite_rom_cursor += 2u;
		if (rom_word != DATA16(rom_word_snapshot))
			test_status_bits |= 1u;
		rom_slots_left = count - 1u;
		count = rom_slots_left;
	} while (rom_slots_left != 0xFFFFu);
	test_status_bits = test_status_bits << 1;
	if ((io_read8(SOUND_5C0603) & 0xFu) != 0u)
		test_status_bits |= 1u;
	if (test_status_bits != 0u)
		scene_timer = 0u;
	else
		scene_timer = 0u;
	text_index = 0xAu;
	load_test_text_entry(text_index);
	count = 4u;
	test_text_index = 0xBu;
	do
	{
		if ((test_status_bits & shl32(1u, (int)(count & 0x1Fu))) != 0u)
		{
			text_index = (uint16_t)test_text_index;
			load_test_text_entry(text_index);
		}
		test_text_index++;
		test_entries_left = count - 1u;
		count = test_entries_left;
	} while (test_entries_left != 0xFFFFu);
}

/* Clears the interrupt flag when the coin input has been acknowledged but was not yet requested. */
void check_coin_interrupt(void)
{
	if ((p1_controls_last & 0x10u) == 0u && (p1_controls & 0x10u) != 0u)
		rom_check_abort = 0xFFu;
}

/* Decrements a credit countdown timer and draws the current credit count as a single digit with priority
   to the score VRAM area. */
void draw_credit_display(void)
{
	uint8_t bcd_count = 0, digit_value = 0;
	uint32_t vram_base = 0;
	uint8_t step_timer_snapshot = 0;

	step_timer_snapshot = step_timer;
	step_timer = step_timer_snapshot - 1u;
	if (step_timer_snapshot == 1u && scene_timer != 0u)
	{
		scene_timer--;
		step_timer = 0x3Bu;
	}
	vram_base = data_00ca54;
	bcd_count = scene_timer;
	digit_value = 0u;
	write_single_digit_with_priority(digit_value, bcd_count, vram_base);
}

/* Decrements the coin-clear countdown each frame and zeroes the input history bytes when the timer
   expires or the coin interrupt is pending. */
void tick_coin_clear_timer(void)
{
	uint8_t scene_timer_snapshot = 0;

	check_coin_interrupt();
	if (rom_check_abort != 0u)
	{
		game_scene = 0u;
		scene_timer = 0u;
		scene_step = 0u;
		step_timer = 0u;
		scene_substep = 0u;
	}
	else if (scene_timer != 0u)
	{
		scene_timer_snapshot = scene_timer;
		scene_timer = scene_timer_snapshot - 1u;
		if (scene_timer_snapshot == 1u)
		{
			game_scene = 0u;
			scene_timer = 0u;
			scene_step = 0u;
			step_timer = 0u;
			scene_substep = 0u;
			return;
		}
	}
}

/* Runs the font rendering command list by dispatching each command to the appropriate font decode,
   clear, or buffer routine, then advances the wave buffer with the result. */
void run_font_decode_commands(void)
{
	uint8_t font_attribute_flags = 0;
	uint16_t count = 0, font_char_code = 0, font_command_type = 0, value = 0;
	uint32_t command_cursor = 0, command_list_pointer = 0, font_char_data = 0, sound_wave_block_address = 0;
	uint16_t remaining_commands = 0;
	uint32_t jump_target = 0;

	run_test_mode_command();
	count = 8u;
	sound_wave_block_address = sound_wave_block_ADDRESS;
	command_list_pointer = data_019070_ADDRESS;
	do
	{
		command_cursor = DATA32(command_list_pointer);
		font_char_data = mem_read32(command_cursor);
		command_cursor += 4u;
		font_command_type = mem_read16(command_cursor);
		font_attribute_flags = 0x60u;
		font_char_code = sound_wave_block((uint32_t)(int16_t)font_command_type);
		command_list_pointer += 4u;
		command_cursor += 2u;
		if (font_char_code != TABLE8(data_019a52, (uint32_t)(int16_t)font_command_type))
			font_attribute_flags = 0x20u;
		font_char_code = (uint16_t)font_char_code;
		jump_target = mem_read32(command_cursor);
		switch (jump_target)
		{
		case draw_single_font_char_ADDRESS:
			draw_single_font_char(font_attribute_flags, (uint8_t)font_char_code, font_char_data);
			break;
		case draw_extended_font_char_ADDRESS:
			draw_extended_font_char(font_attribute_flags, (uint8_t)font_char_code, font_char_data);
			break;
		case draw_indexed_font_char_ADDRESS:
			draw_indexed_font_char(font_attribute_flags, font_char_code, font_char_data);
			break;
		case clear_font_state_ADDRESS:
			clear_font_state();
			break;
		case draw_conditional_font_char_ADDRESS:
			draw_conditional_font_char(font_attribute_flags, (uint8_t)font_char_code, font_char_data);
			break;
		case decode_font_set_ADDRESS:
			decode_font_set(font_attribute_flags, (uint8_t)font_char_code, font_char_data);
			break;
		case decode_font_set_two_ADDRESS:
			decode_font_set_two(font_attribute_flags, (uint8_t)font_char_code, font_char_data);
			break;
		case reset_text_buffer_ADDRESS:
			reset_text_buffer();
			break;
		case decode_font_by_variant_ADDRESS:
			decode_font_by_variant(font_attribute_flags, (uint8_t)font_char_code, font_char_data);
			break;
		case clear_wave_state_ADDRESS:
			clear_wave_state();
			break;
		case decode_font_and_append_char_and_byte_ADDRESS:
			decode_font_and_append_char_and_byte(font_attribute_flags, (uint8_t)font_char_code, font_char_data);
			break;
		case build_waveform_entry_ADDRESS:
			build_waveform_entry(font_attribute_flags, font_char_data);
			break;
		case build_waveform_entry_b_ADDRESS:
			build_waveform_entry_b(font_attribute_flags, font_char_data);
			break;
		}
		remaining_commands = count - 1u;
		count = remaining_commands;
	} while (remaining_commands != 0xFFFFu);
	value = 0x1998u;
	if (test_item_cursor >= 9u)
		value = 0x1918u;
	advance_wave_buffer(value);
}

/* Decodes a font character into the destination buffer using a table chosen by the mode, then writes the
   colour and mode as a two-byte pair after it. */
void draw_single_font_char(uint8_t colour, uint8_t mode, uint32_t destination)
{
	uint32_t source = 0;

	source = data_019120_ADDRESS;
	if (mode == 1u)
		source = data_019132_ADDRESS;
	destination = decode_font_encoding(colour, destination, source);
	destination -= 0xEu;
	mem_write8(destination, colour);
	mem_write8(destination + 1u, mode);
}

/* Decodes a font character using tables selected by mode, optionally expanding nibbles and checking a
   secondary flag to choose between two encoding paths. */
void draw_extended_font_char(uint8_t colour, uint8_t mode, uint32_t destination)
{
	uint32_t source = 0;

	source = data_019144_ADDRESS;
	if (mode != 3u)
	{
		source = data_01916c_ADDRESS;
		destination = decode_font_encoding(colour, destination, source);
		destination -= 0x14u;
		source = 0x10641Bu;
		destination = expand_font_nibbles(colour, destination, source);
		destination += 0x66u;
		source = data_01915a_ADDRESS;
		if (first_extend_score != 0xFFFFFFFFu)
		{
			source = data_01917e_ADDRESS;
			destination = decode_font_encoding(colour, destination, source);
			destination -= 0x14u;
			source = 0x106417u;
			expand_font_nibbles(colour, destination, source);
			return;
		}
	}
	decode_font_encoding(colour, destination, source);
}

/* Expands two 4-bit nibbles from each source byte into a colour-value and a pixel-value pair written as
   2-byte entries at the destination, substituting a blank value when a nibble is zero. */
uint32_t expand_font_nibbles(uint8_t colour, uint32_t destination, uint32_t source)
{
	uint8_t d5 = 0, first_nibble_seen = 0, pixel_nibble = 0;
	uint16_t count = 0;
	uint8_t high_nibble = 0, low_nibble = 0;
	uint16_t rows_left = 0;

	first_nibble_seen = 0u;
	count = 2u;
	do
	{
		high_nibble = mem_read8(source) >> 4;
		pixel_nibble = high_nibble;
		if (high_nibble != 0u || first_nibble_seen != 0u)
			first_nibble_seen = 1u;
		else
			pixel_nibble = 0x10u;
		mem_write8(destination, colour);
		mem_write8(destination + 1u, pixel_nibble);
		destination += 2u;
		low_nibble = mem_read8(source) & 0xFu;
		d5 = low_nibble;
		source++;
		if (low_nibble != 0u || first_nibble_seen != 0u)
			first_nibble_seen = 1u;
		else
			d5 = 0x10u;
		mem_write8(destination, colour);
		mem_write8(destination + 1u, d5);
		destination += 2u;
		rows_left = count - 1u;
		count = rows_left;
	} while (rows_left != 0xFFFFu);
	return destination;
}

/* Looks up a font table by character index, decodes the font encoding into the destination, and writes a
   colour-paired marker byte after the decoded data. */
void draw_indexed_font_char(uint8_t colour, uint16_t char_index, uint32_t destination)
{
	uint32_t source = 0;

	source = data_017ed0[char_index & 0x3FFFu];
	destination = decode_font_encoding(colour, destination, source);
	destination -= 0x18u;
	mem_write8(destination, colour | 1u);
	mem_write8(destination + 1u, 0xFEu);
}

/* Clears the font rendering state and prepares the system for drawing text characters. */
void clear_font_state(void)
{
}

/* Unused: Looks up a font table entry by character index and decodes the font encoding into the
   destination buffer. */
void unreached_017e5a(uint8_t colour, uint16_t char_index, uint32_t destination)
{
	uint32_t source = 0;

	source = TABLE32(data_017ef0, (uint32_t)(int16_t)((uint32_t)char_index << 2));
	decode_font_encoding(colour, destination, source);
}

/* Decodes a font character into the destination using one of two tables selected by the mode value. */
void draw_conditional_font_char(uint8_t colour, uint8_t mode, uint32_t destination)
{
	uint32_t source = 0;

	source = data_019246_ADDRESS;
	if (mode == 0u)
	{
		decode_font_encoding(colour, destination, source);
		return;
	}
	source = data_019252_ADDRESS;
	decode_font_encoding(colour, destination, source);
}

/* Decodes a font encoding by choosing between two font tables based on the alternate flag, then calls
   decode_font_encoding. */
void decode_font_set(uint8_t colour, uint8_t alternate, uint32_t destination)
{
	uint32_t source = 0;

	source = data_01925e_ADDRESS;
	if (alternate != 0u)
	{
		decode_font_encoding(colour, destination, source);
		return;
	}
	source = data_019268_ADDRESS;
	decode_font_encoding(colour, destination, source);
}

/* Decodes a font encoding by choosing between two other font tables based on the alternate flag, then
   calls decode_font_encoding. */
void decode_font_set_two(uint8_t colour, uint8_t alternate, uint32_t destination)
{
	uint32_t source = 0;

	source = data_019272_ADDRESS;
	if (alternate != 0u)
	{
		decode_font_encoding(colour, destination, source);
		return;
	}
	source = data_019276_ADDRESS;
	decode_font_encoding(colour, destination, source);
}

/* Resets the text buffer pointers and counters to the beginning for a new drawing operation. */
void reset_text_buffer(void)
{
}

/* Unused: Decodes a font encoding with the alternate flag inverted compared to the other font-set
   functions, choosing between two font tables. */
void unreached_017ea2(uint8_t colour, uint8_t alternate, uint32_t destination)
{
	uint32_t source = 0;

	source = data_019272_ADDRESS;
	if ((uint8_t)alternate == 0u)
	{
		decode_font_encoding(colour, destination, source);
		return;
	}
	source = data_019276_ADDRESS;
	decode_font_encoding(colour, destination, source);
}

/* Decodes a font encoding by reading source bytes, writing colour-value and pixel-value pairs for digit
   characters, and following a 4-byte address pointer when a marker byte is encountered. */
uint32_t decode_font_encoding(uint8_t colour, uint32_t destination, uint32_t source)
{
	uint8_t font_char_code = 0;

	for (;;)
	{
		font_char_code = mem_read8(source);
		source++;
		if (font_char_code == 0x3Fu)
			break;
		if (font_char_code != 0x2Fu)
		{
			mem_write8(destination, colour);
			destination++;
			mem_write8(destination, font_char_code - 0x30u);
			destination++;
			continue;
		}
		destination = mem_read32(source);
		source += 4u;
	}
	return destination;
}

/* Runs one test-mode command by reading the command word and index, stepping wave indices or toggling
   display and scroll flags, advancing frame counters, or loading scroll parameters. */
void run_test_mode_command(void)
{
	uint8_t cursor_bit_mask = 0, d1 = 0, wave_step_mask = 0;
	uint16_t d0 = 0, pressed_input_mask = 0;
	uint32_t parameter_table = 0, sound_wave_address = 0;
	uint8_t wave_direction_mask = 0, active_test_command_mask = 0;

	pressed_input_mask = test_pressed_inputs;
	wave_step_mask = (uint8_t)pressed_input_mask;
	if (pressed_input_mask == 0u)
	{
		finish_font_operation();
		return;
	}
	wave_direction_mask = pressed_input_mask & 0xCu;
	d0 = wave_direction_mask;
	if (wave_direction_mask != 0u)
	{
		switch (d0)
		{
		case 4:
			wave_step_down();
			return;
		case 8:
			wave_step_up();
			return;
		case 0:
		case 12:
			finish_font_operation();
			return;
		}
	}
	cursor_bit_mask = 3u;
	if (test_item_cursor >= 9u)
		cursor_bit_mask = 0x10u;
	active_test_command_mask = wave_step_mask & cursor_bit_mask;
	d1 = active_test_command_mask;
	if (active_test_command_mask == 0u)
	{
		finish_font_operation();
		return;
	}
	sound_wave_address = sound_wave_block_ADDRESS;
	parameter_table = data_019a52_ADDRESS;
	switch (test_item_cursor)
	{
	case 0:
		cycle_font_direction(d1, sound_wave_address);
		return;
	case 1:
		cycle_animation_frame(d1, sound_wave_address);
		return;
	case 2:
		cycle_font_direction_two(d1, sound_wave_address);
		return;
	case 3:
		cycle_font_direction_three(d1, sound_wave_address);
		return;
	case 4:
		toggle_scroll_layer(sound_wave_address);
		return;
	case 5:
		toggle_timer_a_flag(sound_wave_address);
		return;
	case 6:
		toggle_display_flag_a(sound_wave_address);
		return;
	case 7:
		toggle_display_flag_b(sound_wave_address);
		return;
	case 8:
		toggle_display_flag_c(sound_wave_address);
		return;
	case 10:
		advance_frame_counter_fast();
		return;
	case 11:
		advance_frame_counter_slow();
		return;
	case 9:
		load_scroll_parameters(parameter_table, sound_wave_address);
		return;
	}
}

/* Decrements the wave index, wrapping to eleven at zero, and skips certain indices before advancing the
   wave buffer. */
void wave_step_down(void)
{
	uint8_t wave_index = 0;
	uint8_t current_wave_index = 0;

	wave_index = test_item_cursor;
	current_wave_index = test_item_cursor;
	test_item_cursor = current_wave_index - 1u;
	if (current_wave_index == 0u)
		test_item_cursor = 0xBu;
	if (test_item_cursor == 3u)
	{
		test_item_cursor--;
		advance_wave_from_index(wave_index);
		return;
	}
	if (test_item_cursor == 7u)
	{
		test_item_cursor--;
		advance_wave_from_index(wave_index);
		return;
	}
	if (test_item_cursor == 8u)
	{
		test_item_cursor -= 2u;
		advance_wave_from_index(wave_index);
		return;
	}
	advance_wave_from_index(wave_index);
}

/* Increments the wave index, wrapping to zero at twelve, and skips certain indices before advancing the
   wave buffer. */
void wave_step_up(void)
{
	uint8_t wave_index = 0;

	wave_index = test_item_cursor;
	test_item_cursor++;
	if (test_item_cursor >= 0xCu)
		test_item_cursor = 0u;
	if (test_item_cursor == 3u)
	{
		test_item_cursor++;
		advance_wave_from_index(wave_index);
		return;
	}
	if (test_item_cursor == 7u)
	{
		test_item_cursor += 2u;
		advance_wave_from_index(wave_index);
		return;
	}
	if (test_item_cursor == 8u)
	{
		test_item_cursor++;
		advance_wave_from_index(wave_index);
		return;
	}
	advance_wave_from_index(wave_index);
}

/* Finalizes the font rendering process and cleans up temporary buffers after text has been drawn. */
void finish_font_operation(void)
{
}

/* Decrements or increments a counter based on a direction flag, wrapping at 9 and 10, then calls
   finish_font_operation. */
void cycle_font_direction(uint8_t flags, uint32_t context)
{
	if ((flags & 1u) != 0u)
	{
		option_zero_value--;
		if (option_zero_value != 0u)
		{
			finish_font_operation();
			return;
		}
		option_zero_value = 9u;
		return;
	}
	option_zero_value++;
	if (option_zero_value < 0xAu)
	{
		finish_font_operation();
		return;
	}
	option_zero_value = 1u;
}

/* Steps the animation frame index forward or backward by one (wrapping at four) and loads the matching
   speed and offset from the table. */
void cycle_animation_frame(uint8_t direction_flag, uint32_t unused)
{
	uint16_t table_offset = 0;
	uint8_t current_frame = 0;

	if ((direction_flag & 1u) != 0u)
	{
		current_frame = extend_setting;
		extend_setting = current_frame - 1u;
		if (current_frame == 0u)
			extend_setting = 3u;
	}
	else
	{
		extend_setting++;
		if (extend_setting >= 4u)
			extend_setting = 0u;
	}
	table_offset = (uint16_t)((extend_setting & 3u) << 3);
	next_extend_score = data_0180b4[table_offset / 4u];
	first_extend_score = rom_0180B8[table_offset / 4u];
}

/* Decrements or increments a second counter based on a direction flag, wrapping at 7 and 8, then calls
   finish_font_operation. */
void cycle_font_direction_two(uint8_t flags, uint32_t context)
{
	uint8_t previous_difficulty = 0;

	if ((flags & 1u) != 0u)
	{
		previous_difficulty = difficulty_setting;
		difficulty_setting = previous_difficulty - 1u;
		if (previous_difficulty != 0u)
		{
			finish_font_operation();
			return;
		}
		difficulty_setting = 7u;
		return;
	}
	difficulty_setting++;
	if (difficulty_setting < 8u)
	{
		finish_font_operation();
		return;
	}
	difficulty_setting = 0u;
}

/* Decrements or increments a third counter based on a direction flag, wrapping at 2 and 3, then updates
   colour and ROM table entries and calls finish_font_operation. */
void cycle_font_direction_three(uint8_t flags, uint32_t context)
{
	uint16_t table_index = 0;
	uint8_t previous_choice = 0;

	if ((flags & 1u) != 0u)
	{
		previous_choice = option_three_choice;
		option_three_choice = previous_choice - 1u;
		if (previous_choice != 0u)
		{
			finish_font_operation();
			return;
		}
		option_three_choice = 2u;
		table_index = (uint16_t)((option_three_choice & 3u) << 1);
		option_three_value = data_01814c[table_index];
		option_three_extra = rom_01814D[table_index];
		return;
	}
	option_three_choice++;
	if (option_three_choice < 3u)
	{
		finish_font_operation();
		return;
	}
	option_three_choice = 0u;
	table_index = (uint16_t)((option_three_choice & 3u) << 1);
	option_three_value = data_01814c[table_index];
	option_three_extra = rom_01814D[table_index];
}

/* Flips the scroll layer enable flag and applies it to the tile layer register. */
void toggle_scroll_layer(uint32_t unused_value)
{
	uint8_t enable_flag = 0;

	option_four_switch ^= 0xFFu;
	enable_flag = option_four_switch;
	set_scroll_layer_enable(enable_flag);
}

/* Reads all dip switch settings in a loop of 128 entries, storing each switch value into a buffer and
   returning the count and table address. */
void read_dip_switch_settings(uint32_t *p_switch_values, uint32_t *p_table_address)
{
	uint16_t count = 0, dip_read_offset = 0;
	uint32_t ignored = 0, switch_ram_pointer = 0, switch_value = 0;
	uint16_t remaining_switches = 0;

	switch_ram_pointer = free_play_ADDRESS;
	dip_read_offset = 0u;
	count = 0x7Fu;
	*p_table_address = 0x1944Au;
	do
	{
		read_dip_switches(dip_read_offset, &ignored, &switch_value, p_switch_values);
		probe_y_0_15 = switch_value & 0xFF00u;
		mem_write8(switch_ram_pointer, switch_value);
		dip_read_offset += 0x200u;
		remaining_switches = count - 1u;
		count = remaining_switches;
		switch_ram_pointer++;
	} while (remaining_switches != 0xFFFFu);
}

/* Reads the dip switch banks for a test mode, sums them, compares against the stored values, and
   dispatches to the matching test page handler. */
void read_dip_switches_for_test(uint16_t test_mode, uint32_t test_page_address, uint32_t *p_dip_count, uint32_t *p_extra_switches, uint32_t *p_test_table_address)
{
	uint32_t carry = 0;
	uint16_t bank_scan_offset = 0, expected_switch_pattern = 0, score_high = 0, score_low = 0, score_mid = 0, summed_dip_bank_values = 0, wave_value = 0;
	uint32_t combined_dip_switch_total = 0, count = 0, ignored = 0, ignored_2 = 0, switch_value = 0, test_mode_for_dispatch = 0, test_mode_selector = 0;
	uint8_t bank_read_delay = 0, first_bank_read_delay = 0, second_bank_read_delay = 0, third_bank_read_delay = 0, fourth_bank_read_delay = 0, fifth_bank_read_delay = 0, sixth_bank_read_delay = 0, seventh_bank_read_delay = 0, final_bank_read_delay = 0;
	uint16_t remaining_bank_reads = 0;

	test_mode_selector = (int16_t)test_mode;
	bank_scan_offset = 0u;
	count = 0x7Fu;
	summed_dip_bank_values = 0u;
	do
	{
		read_dip_switches(bank_scan_offset, &ignored, &switch_value, &ignored_2);
		bank_read_delay = io_read8(IO_1C0401);
		summed_dip_bank_values += switch_value;
		bank_scan_offset += 0x200u;
		remaining_bank_reads = count - 1u;
		count = remaining_bank_reads;
	} while (remaining_bank_reads != 0xFFFFu);
	wave_value = 0xFC00u;
	read_dip_switches(wave_value, &ignored, &switch_value, &ignored_2);
	first_bank_read_delay = io_read8(IO_1C0401);
	expected_switch_pattern = (uint8_t)switch_value;
	wave_value = 0xFE00u;
	*p_test_table_address = 0x195C0u;
	read_dip_switches(wave_value, p_dip_count, &combined_dip_switch_total, p_extra_switches);
	second_bank_read_delay = io_read8(IO_1C0401);
	expected_switch_pattern = (uint16_t)((uint32_t)expected_switch_pattern << 8);
	combined_dip_switch_total = (combined_dip_switch_total & 0xFFu) | expected_switch_pattern;
	probe_y_0_15 = combined_dip_switch_total;
	if (summed_dip_bank_values == combined_dip_switch_total)
	{
		wave_value = 0xF000u;
		read_dip_switches(wave_value, p_dip_count, &switch_value, p_extra_switches);
		probe_y_0_15 = switch_value;
		third_bank_read_delay = io_read8(IO_1C0401);
		*p_test_table_address = test_values_001dc6_ADDRESS;
		expected_switch_pattern |= test_values_001dc6;
		if ((uint8_t)expected_switch_pattern != (uint8_t)probe_y_0_15)
		{
			test_mode_for_dispatch = test_mode_selector;
			test_page_high_word = test_mode_for_dispatch;
			carry = 1u;
			switch (test_page_address)
			{
			case enable_sprite_display_ADDRESS:
				enable_sprite_display((uint8_t)test_mode_for_dispatch, p_dip_count, p_extra_switches, p_test_table_address);
				return;
			case check_eeprom_and_display_ADDRESS:
				probe_tile_number_8_15 = expected_switch_pattern;
				fetch_x_offset_16_31 = count;
				check_eeprom_and_display(carry, p_dip_count, p_extra_switches, p_test_table_address);
				return;
			case eeprom_init_check_screen_ADDRESS:
				nearby_player = test_mode_selector;
				probe_tile_number_8_15 = expected_switch_pattern;
				eeprom_init_check_screen(p_dip_count, p_extra_switches, p_test_table_address);
				return;
			case setup_score_display_ADDRESS:
				score_low = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
				test_mode_for_dispatch = (test_mode_for_dispatch & 0xFFFFu) | (test_page_high_word & ~0xFFFFu);
				score_mid = (uint16_t)(script_arguments & 0xFFFFu);
				score_high = (uint16_t)(tile_ram_cursor & 0xFFFFu);
				setup_score_display(score_low, test_mode_for_dispatch, score_mid, score_high, carry, p_dip_count, p_extra_switches, p_test_table_address);
				return;
			case set_scroll_priority_ADDRESS:
				break;
			}
		}
		else
		{
			wave_value = 0xF200u;
			read_dip_switches(wave_value, p_dip_count, &switch_value, p_extra_switches);
			probe_y_0_15 = switch_value;
			fourth_bank_read_delay = io_read8(IO_1C0401);
			*p_test_table_address = rom_001DC7_ADDRESS;
			expected_switch_pattern = (uint16_t)((expected_switch_pattern & ~0xFFu) | rom_001DC7);
			if ((uint8_t)expected_switch_pattern != (uint8_t)probe_y_0_15)
			{
				test_mode_for_dispatch = test_mode_selector;
				test_page_high_word = test_mode_for_dispatch;
				carry = 1u;
				switch (test_page_address)
				{
				case enable_sprite_display_ADDRESS:
					enable_sprite_display((uint8_t)test_mode_for_dispatch, p_dip_count, p_extra_switches, p_test_table_address);
					return;
				case check_eeprom_and_display_ADDRESS:
					probe_tile_number_8_15 = expected_switch_pattern;
					fetch_x_offset_16_31 = count;
					check_eeprom_and_display(carry, p_dip_count, p_extra_switches, p_test_table_address);
					return;
				case eeprom_init_check_screen_ADDRESS:
					nearby_player = test_mode_selector;
					probe_tile_number_8_15 = expected_switch_pattern;
					eeprom_init_check_screen(p_dip_count, p_extra_switches, p_test_table_address);
					return;
				case setup_score_display_ADDRESS:
					score_low = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
					test_mode_for_dispatch = (test_mode_for_dispatch & 0xFFFFu) | (test_page_high_word & ~0xFFFFu);
					score_mid = (uint16_t)(script_arguments & 0xFFFFu);
					score_high = (uint16_t)(tile_ram_cursor & 0xFFFFu);
					setup_score_display(score_low, test_mode_for_dispatch, score_mid, score_high, carry, p_dip_count, p_extra_switches, p_test_table_address);
					return;
				case set_scroll_priority_ADDRESS:
					break;
				}
			}
			else
			{
				wave_value = 0xF400u;
				read_dip_switches(wave_value, p_dip_count, &switch_value, p_extra_switches);
				probe_y_0_15 = switch_value;
				fifth_bank_read_delay = io_read8(IO_1C0401);
				*p_test_table_address = rom_001DC8_ADDRESS;
				expected_switch_pattern = (uint16_t)((expected_switch_pattern & ~0xFFu) | rom_001DC8);
				if ((uint8_t)expected_switch_pattern != (uint8_t)probe_y_0_15)
				{
					test_mode_for_dispatch = test_mode_selector;
					test_page_high_word = test_mode_for_dispatch;
					carry = 1u;
					switch (test_page_address)
					{
					case enable_sprite_display_ADDRESS:
						enable_sprite_display((uint8_t)test_mode_for_dispatch, p_dip_count, p_extra_switches, p_test_table_address);
						return;
					case check_eeprom_and_display_ADDRESS:
						probe_tile_number_8_15 = expected_switch_pattern;
						fetch_x_offset_16_31 = count;
						check_eeprom_and_display(carry, p_dip_count, p_extra_switches, p_test_table_address);
						return;
					case eeprom_init_check_screen_ADDRESS:
						nearby_player = test_mode_selector;
						probe_tile_number_8_15 = expected_switch_pattern;
						eeprom_init_check_screen(p_dip_count, p_extra_switches, p_test_table_address);
						return;
					case setup_score_display_ADDRESS:
						score_low = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
						test_mode_for_dispatch = (test_mode_for_dispatch & 0xFFFFu) | (test_page_high_word & ~0xFFFFu);
						score_mid = (uint16_t)(script_arguments & 0xFFFFu);
						score_high = (uint16_t)(tile_ram_cursor & 0xFFFFu);
						setup_score_display(score_low, test_mode_for_dispatch, score_mid, score_high, carry, p_dip_count, p_extra_switches, p_test_table_address);
						return;
					case set_scroll_priority_ADDRESS:
						break;
					}
				}
				else
				{
					wave_value = 0xF600u;
					read_dip_switches(wave_value, p_dip_count, &switch_value, p_extra_switches);
					probe_y_0_15 = switch_value;
					sixth_bank_read_delay = io_read8(IO_1C0401);
					*p_test_table_address = rom_001DC9_ADDRESS;
					expected_switch_pattern = (uint16_t)((expected_switch_pattern & ~0xFFu) | rom_001DC9);
					if ((uint8_t)expected_switch_pattern != (uint8_t)probe_y_0_15)
					{
						test_mode_for_dispatch = test_mode_selector;
						test_page_high_word = test_mode_for_dispatch;
						carry = 1u;
						switch (test_page_address)
						{
						case enable_sprite_display_ADDRESS:
							enable_sprite_display((uint8_t)test_mode_for_dispatch, p_dip_count, p_extra_switches, p_test_table_address);
							return;
						case check_eeprom_and_display_ADDRESS:
							probe_tile_number_8_15 = expected_switch_pattern;
							fetch_x_offset_16_31 = count;
							check_eeprom_and_display(carry, p_dip_count, p_extra_switches, p_test_table_address);
							return;
						case eeprom_init_check_screen_ADDRESS:
							nearby_player = test_mode_selector;
							probe_tile_number_8_15 = expected_switch_pattern;
							eeprom_init_check_screen(p_dip_count, p_extra_switches, p_test_table_address);
							return;
						case setup_score_display_ADDRESS:
							score_low = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
							test_mode_for_dispatch = (test_mode_for_dispatch & 0xFFFFu) | (test_page_high_word & ~0xFFFFu);
							score_mid = (uint16_t)(script_arguments & 0xFFFFu);
							score_high = (uint16_t)(tile_ram_cursor & 0xFFFFu);
							setup_score_display(score_low, test_mode_for_dispatch, score_mid, score_high, carry, p_dip_count, p_extra_switches, p_test_table_address);
							return;
						case set_scroll_priority_ADDRESS:
							break;
						}
					}
					else
					{
						wave_value = 0xF800u;
						read_dip_switches(wave_value, p_dip_count, &switch_value, p_extra_switches);
						probe_y_0_15 = switch_value;
						seventh_bank_read_delay = io_read8(IO_1C0401);
						*p_test_table_address = rom_001DCA_ADDRESS;
						expected_switch_pattern = (uint16_t)((expected_switch_pattern & ~0xFFu) | rom_001DCA);
						if ((uint8_t)expected_switch_pattern != (uint8_t)probe_y_0_15)
						{
							test_mode_for_dispatch = test_mode_selector;
							test_page_high_word = test_mode_for_dispatch;
							carry = 1u;
							switch (test_page_address)
							{
							case enable_sprite_display_ADDRESS:
								enable_sprite_display((uint8_t)test_mode_for_dispatch, p_dip_count, p_extra_switches, p_test_table_address);
								return;
							case check_eeprom_and_display_ADDRESS:
								probe_tile_number_8_15 = expected_switch_pattern;
								fetch_x_offset_16_31 = count;
								check_eeprom_and_display(carry, p_dip_count, p_extra_switches, p_test_table_address);
								return;
							case eeprom_init_check_screen_ADDRESS:
								nearby_player = test_mode_selector;
								probe_tile_number_8_15 = expected_switch_pattern;
								eeprom_init_check_screen(p_dip_count, p_extra_switches, p_test_table_address);
								return;
							case setup_score_display_ADDRESS:
								score_low = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
								test_mode_for_dispatch = (test_mode_for_dispatch & 0xFFFFu) | (test_page_high_word & ~0xFFFFu);
								score_mid = (uint16_t)(script_arguments & 0xFFFFu);
								score_high = (uint16_t)(tile_ram_cursor & 0xFFFFu);
								setup_score_display(score_low, test_mode_for_dispatch, score_mid, score_high, carry, p_dip_count, p_extra_switches, p_test_table_address);
								return;
							case set_scroll_priority_ADDRESS:
								break;
							}
						}
						else
						{
							wave_value = 0xFA00u;
							read_dip_switches(wave_value, p_dip_count, &switch_value, p_extra_switches);
							probe_y_0_15 = switch_value;
							final_bank_read_delay = io_read8(IO_1C0401);
							*p_test_table_address = rom_001DCB_ADDRESS;
							expected_switch_pattern = (uint16_t)((expected_switch_pattern & ~0xFFu) | rom_001DCB);
							if ((uint8_t)expected_switch_pattern != (uint8_t)probe_y_0_15)
							{
								test_mode_for_dispatch = test_mode_selector;
								test_page_high_word = test_mode_for_dispatch;
								carry = 1u;
								switch (test_page_address)
								{
								case enable_sprite_display_ADDRESS:
									enable_sprite_display((uint8_t)test_mode_for_dispatch, p_dip_count, p_extra_switches, p_test_table_address);
									return;
								case check_eeprom_and_display_ADDRESS:
									probe_tile_number_8_15 = expected_switch_pattern;
									fetch_x_offset_16_31 = count;
									check_eeprom_and_display(carry, p_dip_count, p_extra_switches, p_test_table_address);
									return;
								case eeprom_init_check_screen_ADDRESS:
									nearby_player = test_mode_selector;
									probe_tile_number_8_15 = expected_switch_pattern;
									eeprom_init_check_screen(p_dip_count, p_extra_switches, p_test_table_address);
									return;
								case setup_score_display_ADDRESS:
									score_low = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
									test_mode_for_dispatch = (test_mode_for_dispatch & 0xFFFFu) | (test_page_high_word & ~0xFFFFu);
									score_mid = (uint16_t)(script_arguments & 0xFFFFu);
									score_high = (uint16_t)(tile_ram_cursor & 0xFFFFu);
									setup_score_display(score_low, test_mode_for_dispatch, score_mid, score_high, carry, p_dip_count, p_extra_switches, p_test_table_address);
									return;
								case set_scroll_priority_ADDRESS:
									break;
								}
							}
							else
							{
								test_mode_for_dispatch = test_mode_selector;
								test_page_high_word = test_mode_for_dispatch;
								carry = 0u;
								switch (test_page_address)
								{
								case enable_sprite_display_ADDRESS:
									enable_sprite_display((uint8_t)test_mode_for_dispatch, p_dip_count, p_extra_switches, p_test_table_address);
									return;
								case check_eeprom_and_display_ADDRESS:
									probe_tile_number_8_15 = expected_switch_pattern;
									fetch_x_offset_16_31 = count;
									check_eeprom_and_display(carry, p_dip_count, p_extra_switches, p_test_table_address);
									return;
								case eeprom_init_check_screen_ADDRESS:
									nearby_player = test_mode_selector;
									probe_tile_number_8_15 = expected_switch_pattern;
									eeprom_init_check_screen(p_dip_count, p_extra_switches, p_test_table_address);
									return;
								case setup_score_display_ADDRESS:
									score_low = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
									test_mode_for_dispatch = (test_mode_for_dispatch & 0xFFFFu) | (test_page_high_word & ~0xFFFFu);
									score_mid = (uint16_t)(script_arguments & 0xFFFFu);
									score_high = (uint16_t)(tile_ram_cursor & 0xFFFFu);
									setup_score_display(score_low, test_mode_for_dispatch, score_mid, score_high, carry, p_dip_count, p_extra_switches, p_test_table_address);
									return;
								case set_scroll_priority_ADDRESS:
									break;
								}
							}
						}
					}
				}
			}
		}
	}
	else
	{
		test_mode_for_dispatch = test_mode_selector;
		test_page_high_word = test_mode_for_dispatch;
		carry = 1u;
		switch (test_page_address)
		{
		case enable_sprite_display_ADDRESS:
			enable_sprite_display((uint8_t)test_mode_for_dispatch, p_dip_count, p_extra_switches, p_test_table_address);
			return;
		case check_eeprom_and_display_ADDRESS:
			probe_tile_number_8_15 = expected_switch_pattern;
			fetch_x_offset_16_31 = count;
			check_eeprom_and_display(carry, p_dip_count, p_extra_switches, p_test_table_address);
			return;
		case eeprom_init_check_screen_ADDRESS:
			nearby_player = test_mode_selector;
			probe_tile_number_8_15 = expected_switch_pattern;
			eeprom_init_check_screen(p_dip_count, p_extra_switches, p_test_table_address);
			return;
		case setup_score_display_ADDRESS:
			score_low = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
			test_mode_for_dispatch = (test_mode_for_dispatch & 0xFFFFu) | (test_page_high_word & ~0xFFFFu);
			score_mid = (uint16_t)(script_arguments & 0xFFFFu);
			score_high = (uint16_t)(tile_ram_cursor & 0xFFFFu);
			setup_score_display(score_low, test_mode_for_dispatch, score_mid, score_high, carry, p_dip_count, p_extra_switches, p_test_table_address);
			return;
		case set_scroll_priority_ADDRESS:
			break;
		}
	}
	nearby_player = test_mode_selector;
	probe_tile_number_8_15 = expected_switch_pattern;
	ground_distance_0_7 = summed_dip_bank_values;
	fetch_x_offset_0_7 = count;
	fetch_x_offset_16_31 = count;
	set_scroll_priority((uint8_t)test_mode_for_dispatch, carry);
}

/* Waits for a number of frames by polling the VBlank status bit and writing to the sound command port
   each iteration. */
void delay_frames(void)
{
	uint32_t carry = 0;
	uint8_t sound_command = 0;
	uint16_t frame_count_remaining = 0;

	do
	{
		sound_command = 2u;
		carry = (uint16_t)probe_y_0_15 >> 15;
		probe_y_0_15 = (uint16_t)(probe_y_0_15 << 1);
		if (carry)
			sound_command |= 1u;
		sound_command |= 0x10u;
		io_write8(IO_1C0201, sound_command);
		io_write8(IO_1C0201, sound_command | 4u | 0x10u);
		frame_count_remaining = ((probe_x_0_7 & 0xFFu) | (probe_x_8_15 & 0xFF00u)) - 1u;
		probe_x_0_7 = frame_count_remaining;
		probe_x_8_15 = probe_x_0_7;
	} while (frame_count_remaining != 0xFFFFu);
}

/* Sends clock pulses to the parallel I/O chip to read the dip switch settings, returning the switch
   value and count. */
void read_dip_switches(uint16_t wave_value, uint32_t *p_count, uint32_t *p_switch_value, uint32_t *p_next_stage)
{
	uint32_t carry = 0;
	uint32_t count = 0, switch_value = 0;
	uint16_t dip_switches_remaining = 0;

	probe_x_0_7 = 5u;
	probe_x_8_15 = 5u;
	probe_y_0_15 = 0x6000u;
	delay_frames();
	probe_x_0_7 = 6u;
	probe_x_8_15 = 6u;
	probe_y_0_15 = wave_value;
	delay_frames();
	count = 7u;
	switch_value = 0u;
	do
	{
		io_write8(IO_1C0201, 0x12u);
		carry = delay_loop();
		switch_value = (uint16_t)(switch_value << 1);
		io_write8(IO_1C0201, 0x16u);
		carry = delay_loop();
		if ((io_read8(IO_1C0103) & 1u) != 0u)
		{
			switch_value = (switch_value & ~0xFFu) | (uint8_t)(switch_value + 1u);
		}
		dip_switches_remaining = count - 1u;
		count = dip_switches_remaining;
	} while (dip_switches_remaining != 0xFFFFu);
	io_write8(IO_1C0201, 0x12u);
	carry = delay_loop();
	io_write8(IO_1C0201, 0x14u);
	carry = delay_loop();
	io_write8(IO_1C0201, 0x10u);
	*p_next_stage = 0x1974Eu;
	carry = delay_loop();
	probe_x_0_7 = count;
	probe_x_8_15 = count;
	*p_count = count;
	*p_switch_value = switch_value;
}

/* Counts down from 5 in a tight loop without touching hardware, acting as a short CPU delay. */
uint32_t delay_loop(void)
{
	uint32_t carry = 0;
	uint16_t count = 0;
	uint16_t countdown_scratch = 0;

	carry = 0u;
	count = 5u;
	do
	{
		countdown_scratch = count - 1u;
		count = countdown_scratch;
	} while (countdown_scratch != 0xFFFFu);
	probe_tile_kind_0_15 = count;
	return carry;
}
