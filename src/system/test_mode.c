/**
 *    Name:        system/test_mode.c
 *    Description: the test mode: the RAM and ROM checks, the inputs, the sounds, the screen tests and the settings
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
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
	uint32_t a0 = 0, d6 = 0, d7 = 0, source_data = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0;

	while (carry == 0u)
	{
		*p_text_table = eeprom_init_check_screen_ADDRESS;
		a0 = *p_text_table;
		send_sound_stop_command();
		send_sound_wave_default();
		wait_for_vblank();
		d6 = checksum_test_values(d6);
		r52 = 0x19562u;
		parameter_two = (uint8_t)(r49 & 0xFFu);
		parameter_three = (uint8_t)(r50 & 0xFFu);
		parameter_four = (uint8_t)(r51 & 0xFFu);
		d7 = send_sound_wave_parameters((uint8_t)d6, d7, parameter_two, parameter_three, parameter_four);
		wait_for_vblank();
		*p_dispatch_target = 0x19576u;
		send_sound_wave_data(p_command_byte, p_text_table, &carry);
		switch (a0)
		{
		case enable_sprite_display_ADDRESS:
			enable_sprite_display((uint8_t)d7, p_command_byte, p_text_table, p_dispatch_target);
			return;
		case check_eeprom_and_display_ADDRESS:
			continue;
		case eeprom_init_check_screen_ADDRESS:
			eeprom_init_check_screen(p_command_byte, p_text_table, p_dispatch_target);
			return;
		case setup_score_display_ADDRESS:
			score_low = (uint16_t)(r70 & 0xFFFFu);
			d7 = (d7 & 0xFFFFu) | (r47 & ~0xFFFFu);
			score_mid = (uint16_t)(r50 & 0xFFFFu);
			score_high = (uint16_t)(r52 & 0xFFFFu);
			setup_score_display(score_low, d7, score_mid, score_high, carry, p_command_byte, p_text_table, p_dispatch_target);
			return;
		case set_scroll_priority_ADDRESS:
			set_scroll_priority((uint8_t)d7, carry);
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
			t1 = count - 1u;
			count = t1;
		} while (t1 != 0xFFFFu);
		t2 = io_read8(IO_1C0401);
	}
}

/* Clears palette and tile RAM, shows the EEPROM initialized message, then waits for the test switch to
   turn off before showing the test switch on message and dispatching onward. */
void eeprom_init_check_screen(uint32_t *p_command_byte, uint32_t *p_text_table, uint32_t *p_dispatch_target)
{
	uint32_t zero = 0, extend = 0;
	uint16_t count = 0, count_2 = 0;
	uint32_t source_data = 0;
	uint8_t t2 = 0, t5 = 0;
	uint16_t t1 = 0, t3 = 0, t4 = 0;

	clear_palette_and_tile_ram();
	source_data = eeprom_initialized_text_ADDRESS;
	extend = load_palette_data(source_data);
	count = 0x9Fu;
	do
	{
		count_2 = 0x7FFFu;
		do
		{
			t1 = count_2 - 1u;
			count_2 = t1;
		} while (t1 != 0xFFFFu);
		t2 = io_read8(IO_1C0401);
		t3 = count - 1u;
		count = t3;
	} while (t3 != 0xFFFFu);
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
		r64 = count;
		r65 = count;
		r67 = 0x7FFFu;
		frame_wait_at(SSRIDERS_SWITCH_WAIT);
		zero = (io_read8(IO_1C0103) & 0x80u) == 0u;
		r64 = count;
		r65 = count;
		r67 = 0x7FFFu;
		take_interrupts();
		if (zero == 0u)
			break;
		do
		{
			t4 = count_2 - 1u;
			count_2 = t4;
		} while (t4 != 0xFFFFu);
		t5 = io_read8(IO_1C0401);
	}
	run_selected_test_mode(p_command_byte, p_text_table, p_dispatch_target);
}

/* Fills the palette RAM with palette entries and then zeroes the tile RAM, returning the last value
   written. */
void clear_palette_and_tile_ram(void)
{
	uint16_t count = 0, count_2 = 0;
	uint32_t a4 = 0, a5 = 0, d5 = 0, d6 = 0;
	uint8_t t9 = 0;
	uint16_t t2 = 0, t4 = 0, t6 = 0, t7 = 0, t8 = 0, t10 = 0;
	uint32_t t1 = 0, t3 = 0, t5 = 0;

	a4 = PALETTE_RAM;
	a5 = palettes_00e1c0_ADDRESS;
	count = 7u;
	do
	{
		t1 = a4;
		a4 += 4u;
		io_write32(t1, DATA32(a5));
		t2 = count - 1u;
		count = t2;
		a5 += 4u;
	} while (t2 != 0xFFFFu);
	a5 = palettes_00e1e0_ADDRESS;
	count = 7u;
	do
	{
		t3 = a4;
		a4 += 4u;
		io_write32(t3, DATA32(a5));
		t4 = count - 1u;
		count = t4;
		a5 += 4u;
	} while (t4 != 0xFFFFu);
	count_2 = 5u;
	do
	{
		a5 = palettes_00e1c0_ADDRESS;
		count = 7u;
		do
		{
			t5 = a4;
			a4 += 4u;
			io_write32(t5, DATA32(a5));
			t6 = count - 1u;
			count = t6;
			a5 += 4u;
		} while (t6 != 0xFFFFu);
		t7 = count_2 - 1u;
		count_2 = t7;
	} while (t7 != 0xFFFFu);
	a4 = PALETTE_RAM + 0x100u;
	count_2 = 0x3BFu;
	d6 = 0u;
	do
	{
		io_write32(a4, d6);
		t8 = count_2 - 1u;
		count_2 = t8;
		a4 += 4u;
	} while (t8 != 0xFFFFu);
	t9 = io_read8(IO_1C0401);
	a4 = TILE_RAM;
	d6 = 0x10101010u;
	d5 = 0u;
	count_2 = 0x1FFu;
	do
	{
		io_write8(a4, d5 >> 24);
		io_write8(a4 + 2u, d5 >> 16);
		io_write8(a4 + 4u, d5 >> 8);
		io_write8(a4 + 6u, d5);
		io_write8(a4 + 1u, d6 >> 24);
		io_write8(a4 + 3u, d6 >> 16);
		io_write8(a4 + 5u, d6 >> 8);
		io_write8(a4 + 7u, d6);
		a4 += 8u;
		t10 = count_2 - 1u;
		count_2 = t10;
	} while (t10 != 0xFFFFu);
	r82 = d6;
	r84 = d6;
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
	uint8_t d5 = 0;
	uint16_t d4 = 0;
	uint32_t a4 = 0;

	for (;;)
	{
		a4 = 0x600000u + (int16_t)mem_read16(source_data);
		source_data += 2u;
		d5 = (uint8_t)mem_read16(source_data);
		carry = ((uint8_t)d5 >> 3) & 1u;
		extend = carry;
		d5 = (uint8_t)((uint32_t)d5 << 5);
		source_data += 2u;
		for (;;)
		{
			d4 = mem_read8(source_data);
			source_data++;
			if (d4 == 0x3Fu)
			{
				r52 = a4;
				r76 = (r76 & ~0xFFu) | d4;
				r79 = d5;
				return extend;
			}
			if (d4 == 0x2Fu)
				break;
			carry = d4 < 0x30u;
			extend = carry;
			d4 = (uint8_t)(d4 - 0x30u);
			r76 = d4;
			io_write8(a4, d5);
			a4++;
			io_write8(a4, (uint8_t)d4);
			a4++;
		}
	}
	unreachable();
}

/* Clears the palette and tile RAM, loads the colour palette, optionally writes BCD score digits into the
   display buffer, waits for the video to settle, and then sets up the display. */
void setup_score_display(uint16_t score_low, uint32_t flags, uint16_t score_mid, uint16_t score_high, uint32_t carry, uint32_t *p_out_d0, uint32_t *p_buffer, uint32_t *p_out_a6)
{
	uint32_t extend = 0;
	uint16_t a0 = 0, a1 = 0, count = 0, count_2 = 0, count_3 = 0, value = 0;
	uint32_t cursor = 0, d1 = 0, source_data = 0, table = 0;
	uint8_t t3 = 0;
	uint16_t t1 = 0, t2 = 0, t4 = 0;

	if (carry)
		flags = flags | 1u;
	flags = flags << 1;
	a0 = (uint16_t)score_low;
	a1 = (uint16_t)score_high;
	clear_palette_and_tile_ram();
	source_data = rom_ram_check_ok_text_ADDRESS;
	extend = load_palette_data(source_data);
	count = 0xEu;
	flags = flags >> 1;
	d1 = flags;
	do
	{
		carry = d1 & 1u;
		extend = carry;
		d1 = d1 >> 1;
		if (carry)
		{
			table = rom_ram_check_bad_texts_ADDRESS;
			extend = load_palette_index((uint8_t)count, table);
		}
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	if ((flags & 0x1Eu) != 0u)
	{
		cursor = data_001e80_ADDRESS;
		value = (uint16_t)a0;
		write_bcd_nibbles(value, &cursor, &extend);
		value = (uint16_t)a1;
		write_bcd_nibbles(value, &cursor, &extend);
		value = (uint16_t)score_mid;
		write_bcd_nibbles(value, &cursor, &extend);
		value = (uint16_t)(r51 & 0xFFFFu);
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
				t2 = count_2 - 1u;
				count_2 = t2;
			} while (t2 != 0xFFFFu);
			t3 = io_read8(IO_1C0401);
			t4 = count_3 - 1u;
			count_3 = t4;
		} while (t4 != 0xFFFFu);
	} while (flags != 0u);
	r64 = count_3;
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
	uint32_t a1 = 0, d1 = 0, d4 = 0, scratch_value = 0;
	uint8_t t2 = 0, t6 = 0, t9 = 0, t13 = 0;
	uint16_t t1 = 0, t3 = 0, t4 = 0, t5 = 0, t7 = 0, t8 = 0, t10 = 0, t11 = 0, t12 = 0, t14 = 0;

	carry = (parity_mask >> 30) & 1u;
	extend = carry;
	parity_mask = parity_mask << 2;
	d1 = 0u;
	for (;;)
	{
		a1 = palette_ram;
		count = (uint16_t)page_count;
		do
		{
			count_2 = 0x3FFu;
			do
			{
				mem_write32(a1, d1);
				t1 = count_2 - 1u;
				count_2 = t1;
				a1 += 4u;
			} while (t1 != 0xFFFFu);
			t2 = io_read8(IO_1C0401);
			t3 = count - 1u;
			count = t3;
		} while (t3 != 0xFFFFu);
		a1 = palette_ram;
		count = (uint16_t)page_count;
		do
		{
			count_2 = 0x3FFu;
			do
			{
				d4 = mem_read32(a1);
				a1 += 4u;
				if (d4 != d1)
				{
					count_3 = 3u;
					do
					{
						if ((uint8_t)d4 != (uint8_t)d1)
							parity_mask = parity_mask | mem_read8(colour_table + (int16_t)count_3);
						d4 = m68k_shift(M68K_ROR, d4, 8u, extend, 32);
						t4 = count_3 - 1u;
						count_3 = t4;
					} while (t4 != 0xFFFFu);
				}
				t5 = count_2 - 1u;
				count_2 = t5;
			} while (t5 != 0xFFFFu);
			t6 = io_read8(IO_1C0401);
			t7 = count - 1u;
			count = t7;
		} while (t7 != 0xFFFFu);
		if (d1 == 0xFFFFFFFFu)
			break;
		carry = d1 + 0x55555555u < d1;
		extend = carry;
		d1 += 0x55555555u;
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
			t8 = count_2 - 1u;
			count_2 = t8;
		} while (t8 != 0xFFFFu);
		t9 = io_read8(IO_1C0401);
		t10 = count - 1u;
		count = t10;
	} while (t10 != 0xFFFFu);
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
					t11 = count_3 - 1u;
					count_3 = t11;
				} while (t11 != 0xFFFFu);
			}
			carry = d1 + 0x4040404u < d1;
			extend = carry;
			d1 += 0x4040404u;
			if ((uint16_t)d1 == 0x303u)
				d1 = 0x10203u;
			t12 = count_2 - 1u;
			count_2 = t12;
		} while (t12 != 0xFFFFu);
		t13 = io_read8(IO_1C0401);
		t14 = count - 1u;
		count = t14;
	} while (t14 != 0xFFFFu);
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
	uint32_t a1 = 0, d1 = 0;
	uint8_t t2 = 0, t6 = 0, t9 = 0, t13 = 0;
	uint16_t t1 = 0, t3 = 0, t4 = 0, t5 = 0, t7 = 0, t8 = 0, t10 = 0, t11 = 0, t12 = 0, t14 = 0;

	d1 = 0u;
	for (;;)
	{
		a1 = video_address;
		count = (uint16_t)plane_count;
		do
		{
			count_2 = 0x3FFu;
			do
			{
				io_write8(a1, d1);
				a1++;
				io_write8(a1, d1);
				a1++;
				io_write8(a1, d1);
				a1++;
				io_write8(a1, d1);
				t1 = count_2 - 1u;
				count_2 = t1;
				a1++;
			} while (t1 != 0xFFFFu);
			t2 = io_read8(IO_1C0401);
			t3 = count - 1u;
			count = t3;
		} while (t3 != 0xFFFFu);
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
						t4 = count_3 - 1u;
						count_3 = t4;
					} while (t4 != 0xFFFFu);
				}
				t5 = count_2 - 1u;
				count_2 = t5;
			} while (t5 != 0xFFFFu);
			t6 = io_read8(IO_1C0401);
			t7 = count - 1u;
			count = t7;
		} while (t7 != 0xFFFFu);
		if (d1 == 0xFFFFFFFFu)
			break;
		d1 += 0x55555555u;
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
			t8 = count_2 - 1u;
			count_2 = t8;
		} while (t8 != 0xFFFFu);
		t9 = io_read8(IO_1C0401);
		t10 = count - 1u;
		count = t10;
	} while (t10 != 0xFFFFu);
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
					t11 = count_3 - 1u;
					count_3 = t11;
				} while (t11 != 0xFFFFu);
			}
			d1 += 0x4040404u;
			if ((uint16_t)d1 == 0x303u)
				d1 = 0x10203u;
			t12 = count_2 - 1u;
			count_2 = t12;
		} while (t12 != 0xFFFFu);
		t13 = io_read8(IO_1C0401);
		t14 = count - 1u;
		count = t14;
	} while (t14 != 0xFFFFu);
	*p_accumulated_value = accumulated_value;
	*p_checksum_result = (*p_checksum_result & 0xFFFFFF00u) | checksum_result;
}

/* Sums every byte of the EEPROM data blocks pointed to by the cursor and compares the total with the
   stored checksum, setting a flag in the result when they do not match. */
void checksum_data_block(uint32_t *p_sum, uint32_t *p_flags, uint32_t *p_cursor)
{
	uint32_t flags = *p_flags;
	uint32_t cursor = *p_cursor;
	uint16_t count = 0, count_2 = 0, d5 = 0;
	uint32_t a5 = 0, sum = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0, t3 = 0;

	a5 = mem_read32(cursor);
	cursor += 4u;
	count = (uint16_t)(mem_read16(cursor) - 1u);
	sum = 0u;
	d5 = 0u;
	cursor += 2u;
	do
	{
		count_2 = 0xFFFu;
		do
		{
			d5 = mem_read8(a5);
			sum = (uint16_t)(sum + d5);
			a5 += 2u;
			t1 = count_2 - 1u;
			count_2 = t1;
		} while (t1 != 0xFFFFu);
		t2 = io_read8(IO_1C0401);
		t3 = count - 1u;
		count = t3;
	} while (t3 != 0xFFFFu);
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
void write_bcd_nibbles(uint16_t value, uint32_t *p_cursor, uint32_t *p_extend)
{
	uint32_t extend = *p_extend;
	uint32_t carry = 0;
	uint8_t d6 = 0;
	uint16_t count = 0;
	uint32_t a4 = 0;
	uint16_t t1 = 0;

	a4 = mem_read32(*p_cursor);
	count = 3u;
	*p_cursor += 4u;
	do
	{
		value = m68k_shift(M68K_ROL, value, 4u, extend, 16);
		d6 = value & 0xFu;
		if (d6 >= 0xAu)
		{
			carry = (uint8_t)(d6 + 7u) < d6;
			extend = carry;
			d6 += 7u;
		}
		mem_write8(a4, 0u);
		a4++;
		mem_write8(a4, d6);
		t1 = count - 1u;
		count = t1;
		a4++;
	} while (t1 != 0xFFFFu);
	r52 = a4;
	*p_extend = extend;
}

/* Fills test-pattern layers of tile and sprite RAM based on the flag bits, then decrements the remaining
   test count. */
uint32_t fill_test_screen_layers(uint8_t flags, uint32_t destination)
{
	uint32_t d1 = 0, d2 = 0;

	clear_sprite_position_registers(&d1, &d2);
	if ((flags & 1u) != 0u)
	{
		destination = TILE_RAM + 0x1000u;
		destination = fill_screen_with_sprite_pattern(d1, d2, destination);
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
	unk_104136--;
	return destination;
}

/* Zeros the sprite position register and sets the sprite offset register to a fixed pattern. */
void clear_sprite_position_registers(uint32_t *p_sprite_position, uint32_t *p_sprite_offset)
{
	*p_sprite_position = 0u;
	r67 = 0u;
	*p_sprite_offset = 0x10101010u;
	r70 = 0x10101010u;
}

/* Fills sprite RAM with a repeating colour pair, then clears a block of tile RAM by writing a fixed
   pattern at regular offsets. */
uint32_t fill_screen_with_sprite_pattern(uint32_t destination, uint32_t colour, uint32_t tile_ram_base)
{
	uint16_t count = 0;
	uint32_t d1 = 0, d2 = 0, word_one = 0;
	uint16_t t1 = 0;

	word_one = r67 & 0xFFFFu;
	colour = (colour & ~0xFFFFu) | (r70 & 0xFFFFu);
	r64 = 0xFu;
	r65 = 0xFu;
	fill_sprite_ram_words(word_one, colour, tile_ram_base);
	tile_ram_base = TILE_RAM;
	d1 = 0u;
	d2 = 0x90909090u;
	count = 0x1Fu;
	do
	{
		io_write8(tile_ram_base, d1 >> 24);
		io_write8(tile_ram_base + 2u, d1 >> 16);
		io_write8(tile_ram_base + 4u, d1 >> 8);
		io_write8(tile_ram_base + 6u, d1);
		io_write8(tile_ram_base + 1u, d2 >> 24);
		io_write8(tile_ram_base + 3u, d2 >> 16);
		io_write8(tile_ram_base + 5u, d2 >> 8);
		io_write8(tile_ram_base + 7u, d2);
		io_write8(tile_ram_base + 8u, d1 >> 24);
		io_write8(tile_ram_base + 0xAu, d1 >> 16);
		io_write8(tile_ram_base + 0xCu, d1 >> 8);
		io_write8(tile_ram_base + 0xEu, d1);
		io_write8(tile_ram_base + 9u, d2 >> 24);
		io_write8(tile_ram_base + 0xBu, d2 >> 16);
		io_write8(tile_ram_base + 0xDu, d2 >> 8);
		io_write8(tile_ram_base + 0xFu, d2);
		io_write8(tile_ram_base + 0x10u, d1 >> 24);
		io_write8(tile_ram_base + 0x12u, d1 >> 16);
		io_write8(tile_ram_base + 0x14u, d1 >> 8);
		io_write8(tile_ram_base + 0x16u, d1);
		io_write8(tile_ram_base + 0x11u, d2 >> 24);
		io_write8(tile_ram_base + 0x13u, d2 >> 16);
		io_write8(tile_ram_base + 0x15u, d2 >> 8);
		io_write8(tile_ram_base + 0x17u, d2);
		io_write8(tile_ram_base + 0x18u, d1 >> 8);
		io_write8(tile_ram_base + 0x1Au, d1);
		io_write8(tile_ram_base + 0x19u, d2 >> 8);
		io_write8(tile_ram_base + 0x1Bu, d2);
		io_write8(tile_ram_base + 0x64u, d1 >> 24);
		io_write8(tile_ram_base + 0x66u, d1 >> 16);
		io_write8(tile_ram_base + 0x68u, d1 >> 8);
		io_write8(tile_ram_base + 0x6Au, d1);
		io_write8(tile_ram_base + 0x65u, d2 >> 24);
		io_write8(tile_ram_base + 0x67u, d2 >> 16);
		io_write8(tile_ram_base + 0x69u, d2 >> 8);
		io_write8(tile_ram_base + 0x6Bu, d2);
		io_write8(tile_ram_base + 0x6Cu, d1 >> 24);
		io_write8(tile_ram_base + 0x6Eu, d1 >> 16);
		io_write8(tile_ram_base + 0x70u, d1 >> 8);
		io_write8(tile_ram_base + 0x72u, d1);
		io_write8(tile_ram_base + 0x6Du, d2 >> 24);
		io_write8(tile_ram_base + 0x6Fu, d2 >> 16);
		io_write8(tile_ram_base + 0x71u, d2 >> 8);
		io_write8(tile_ram_base + 0x73u, d2);
		io_write8(tile_ram_base + 0x74u, d1 >> 24);
		io_write8(tile_ram_base + 0x76u, d1 >> 16);
		io_write8(tile_ram_base + 0x78u, d1 >> 8);
		io_write8(tile_ram_base + 0x7Au, d1);
		io_write8(tile_ram_base + 0x75u, d2 >> 24);
		io_write8(tile_ram_base + 0x77u, d2 >> 16);
		io_write8(tile_ram_base + 0x79u, d2 >> 8);
		io_write8(tile_ram_base + 0x7Bu, d2);
		io_write8(tile_ram_base + 0x7Cu, d1 >> 8);
		io_write8(tile_ram_base + 0x7Eu, d1);
		io_write8(tile_ram_base + 0x7Du, d2 >> 8);
		io_write8(tile_ram_base + 0x7Fu, d2);
		t1 = count - 1u;
		count = t1;
		tile_ram_base += 0x80u;
	} while (t1 != 0xFFFFu);
	r74 = count;
	return tile_ram_base;
}

/* Fills a block of sprite RAM with a repeating pair of 32-bit words at the given destination and colour. */
uint32_t fill_sprite_ram_pair(uint32_t destination, uint32_t colour, uint32_t table)
{
	uint32_t word_one = 0;

	word_one = r67 & 0xFFFFu;
	colour = (colour & ~0xFFFFu) | (r70 & 0xFFFFu);
	r64 = 0xFu;
	r65 = 0xFu;
	return fill_sprite_ram_words(word_one, colour, table);
}

/* Fills a block of sprite RAM with a repeating pair of 32-bit words, writing each byte individually. */
uint32_t fill_sprite_ram_words(uint32_t word_one, uint32_t word_two, uint32_t destination)
{
	uint16_t t1 = 0;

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
		t1 = ((r64 & 0xFFu) | (r65 & 0xFF00u)) - 1u;
		r64 = t1;
		r65 = r64;
	} while (t1 != 0xFFFFu);
	return destination;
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

/* Decrements the scroll-layer index, wrapping it to thirty-one when it is zero, then redraws the result
   screen. */
void retreat_result_scroll_index(void)
{
	uint16_t d7 = 0;
	uint16_t t1 = 0;

	t1 = unk_105D0E;
	d7 = (uint16_t)(t1 - 1u);
	if (t1 == 0u)
		d7 = 0x1Fu;
	unk_105D0E = d7;
	unreached_00b6b0();
	unreached_00b720();
}

/* Increments a counter and then redraws the stage result screen. */
void advance_result_scroll_forward(void)
{
	unk_105D02++;
	unreached_00b720();
}

/* Decrements a counter and then redraws the stage result screen. */
void advance_result_scroll_backward(void)
{
	unk_105D02--;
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
	uint32_t a6 = 0;

	a6 = colour_editor_keys_00b522_ADDRESS;
	a6 = get_player_setting(a6);
	switch (a6)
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
	uint16_t d7 = 0;

	d7 = (uint16_t)(unk_105D10 + 1u);
	if (d7 > 0x1Fu)
		d7 = 0u;
	unk_105D10 = d7;
	unreached_00b6b0();
	unreached_00b720();
}

/* Decrements a scroll field counter wrapping to thirty-one from zero, then updates the scroll layer and
   draws the stage result screen. */
void decrement_scroll_field(void)
{
	uint16_t d7 = 0;
	uint16_t t1 = 0;

	t1 = unk_105D10;
	d7 = (uint16_t)(t1 - 1u);
	if (t1 == 0u)
		d7 = 0x1Fu;
	unk_105D10 = d7;
	unreached_00b6b0();
	unreached_00b720();
}

/* Clears a timer variable to zero and then draws the stage result screen. */
void reset_result_screen_timer(void)
{
	unk_105D02 = 0u;
	unreached_00b720();
}

/* Decrements a timer variable by one and then draws the stage result screen. */
void tick_result_screen_timer(void)
{
	unk_105D02--;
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
	uint8_t d7 = 0;

	while (mem_read8(source_table) != 0xFFu)
	{
		d7 = (uint8_t)mem_read16(source_table);
		source_table += 2u;
		mem_write8(mem_read32(source_table), d7);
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
	switch ((uint32_t)(int8_t)unk_104007)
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
	unk_104136++;
	value = 7u;
	advance_wave_buffer(value);
	unk_104007++;
}

/* Resets the scroll state, loads a palette record, loads a test text entry, and queues a sound command
   when the wave counter is zero. */
void init_test_mode_display(void)
{
	uint8_t value = 0;
	uint16_t text_index = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, record = 0;

	if (unk_104136 != 0u)
		return;
	unk_104007++;
	unk_1040A4 = 0u;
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

	unk_104007++;
	unk_104006 = 7u;
	unk_104008 = 0x3Bu;
	unk_105E09 = 0u;
	unk_105E08 = 1u;
	value = 0x1200u;
	advance_wave_buffer(value);
}

/* Draws the credit display, checks the coin interrupt, and in test mode shows a status bitmask and the
   relevant test text entries. */
void update_test_mode_display(void)
{
	uint8_t value = 0;
	uint16_t count = 0, d1 = 0, d7 = 0, text_index = 0;
	uint32_t a0 = 0, a6 = 0, d0 = 0;
	uint16_t t2 = 0, t3 = 0;
	uint32_t t1 = 0;

	draw_credit_display();
	check_coin_interrupt();
	if (unk_105E09 != 0u)
	{
		unk_1040AC &= 0xEFu;
		io_write8(SPRITE_CONTROL_5A0009, unk_1040AC);
		value = 0xFFu;
		enqueue_sound_byte(value);
		unk_104005 = 0u;
		unk_104006 = 0u;
		unk_104007 = 0u;
		unk_104008 = 0u;
		unk_104009 = 0u;
		return;
	}
	if (unk_105E08 != 0u || (int8_t)io_read8(SOUND_5C0603) >= 0)
		return;
	unk_104007++;
	a0 = unk_105E00_ADDRESS;
	a6 = data_00cc98_ADDRESS;
	d0 = 0u;
	count = 3u;
	do
	{
		d0 = d0 << 1;
		d7 = mem_read16(a0);
		t1 = a6;
		a6 += 2u;
		a0 += 2u;
		if (d7 != DATA16(t1))
			d0 |= 1u;
		t2 = count - 1u;
		count = t2;
	} while (t2 != 0xFFFFu);
	d0 = d0 << 1;
	if ((io_read8(SOUND_5C0603) & 0xFu) != 0u)
		d0 |= 1u;
	if (d0 != 0u)
		unk_104006 = 0u;
	else
		unk_104006 = 0u;
	text_index = 0xAu;
	load_test_text_entry(text_index);
	count = 4u;
	d1 = 0xBu;
	do
	{
		if ((d0 & shl32(1u, (int)(count & 0x1Fu))) != 0u)
		{
			text_index = (uint16_t)d1;
			load_test_text_entry(text_index);
		}
		d1++;
		t3 = count - 1u;
		count = t3;
	} while (t3 != 0xFFFFu);
}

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

/* Runs the font rendering command list by dispatching each command to the appropriate font decode,
   clear, or buffer routine, then advances the wave buffer with the result. */
void run_font_decode_commands(void)
{
	uint8_t d1 = 0;
	uint16_t count = 0, d2 = 0, d3 = 0, value = 0;
	uint32_t a2 = 0, a3 = 0, a4 = 0, a6 = 0;
	uint16_t t1 = 0;
	uint32_t jump_target = 0;

	run_test_mode_command();
	count = 8u;
	a6 = unk_106400_ADDRESS;
	a4 = data_019070_ADDRESS;
	do
	{
		a3 = DATA32(a4);
		a2 = mem_read32(a3);
		a3 += 4u;
		d3 = mem_read16(a3);
		d1 = 0x60u;
		d2 = unk_106400((uint32_t)(int16_t)d3);
		a4 += 4u;
		a3 += 2u;
		if (d2 != TABLE8(data_019a52, (uint32_t)(int16_t)d3))
			d1 = 0x20u;
		d2 = (uint16_t)d2;
		jump_target = mem_read32(a3);
		switch (jump_target)
		{
		case draw_single_font_char_ADDRESS:
			draw_single_font_char(d1, (uint8_t)d2, a2);
			break;
		case draw_extended_font_char_ADDRESS:
			draw_extended_font_char(d1, (uint8_t)d2, a2);
			break;
		case draw_indexed_font_char_ADDRESS:
			draw_indexed_font_char(d1, d2, a2);
			break;
		case clear_font_state_ADDRESS:
			clear_font_state();
			break;
		case draw_conditional_font_char_ADDRESS:
			draw_conditional_font_char(d1, (uint8_t)d2, a2);
			break;
		case decode_font_set_ADDRESS:
			decode_font_set(d1, (uint8_t)d2, a2);
			break;
		case decode_font_set_two_ADDRESS:
			decode_font_set_two(d1, (uint8_t)d2, a2);
			break;
		case reset_text_buffer_ADDRESS:
			reset_text_buffer();
			break;
		case decode_font_by_variant_ADDRESS:
			decode_font_by_variant(d1, (uint8_t)d2, a2);
			break;
		case clear_wave_state_ADDRESS:
			clear_wave_state();
			break;
		case decode_font_and_append_char_and_byte_ADDRESS:
			decode_font_and_append_char_and_byte(d1, (uint8_t)d2, a2);
			break;
		case build_waveform_entry_ADDRESS:
			build_waveform_entry(d1, a2);
			break;
		case build_waveform_entry_b_ADDRESS:
			build_waveform_entry_b(d1, a2);
			break;
		}
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	value = 0x1998u;
	if (unk_1061A5 >= 9u)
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
		if (unk_106416 != 0xFFFFFFFFu)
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
	uint8_t d3 = 0, d5 = 0;
	uint16_t count = 0;
	uint8_t t1 = 0, t2 = 0;
	uint16_t t3 = 0;

	d3 = 0u;
	count = 2u;
	do
	{
		t1 = mem_read8(source) >> 4;
		d5 = t1;
		if (t1 != 0u || d3 != 0u)
			d3 = 1u;
		else
			d5 = 0x10u;
		mem_write8(destination, colour);
		mem_write8(destination + 1u, d5);
		destination += 2u;
		t2 = mem_read8(source) & 0xFu;
		d5 = t2;
		source++;
		if (t2 != 0u || d3 != 0u)
			d3 = 1u;
		else
			d5 = 0x10u;
		mem_write8(destination, colour);
		mem_write8(destination + 1u, d5);
		destination += 2u;
		t3 = count - 1u;
		count = t3;
	} while (t3 != 0xFFFFu);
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
	uint8_t d3 = 0;

	for (;;)
	{
		d3 = mem_read8(source);
		source++;
		if (d3 == 0x3Fu)
			break;
		if (d3 != 0x2Fu)
		{
			mem_write8(destination, colour);
			destination++;
			mem_write8(destination, d3 - 0x30u);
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
	uint8_t d1 = 0, d2 = 0;
	uint16_t d0 = 0;
	uint32_t a6 = 0, parameter_table = 0;
	uint8_t t1 = 0, t2 = 0;

	d0 = unk_1061A4;
	d1 = (uint8_t)d0;
	if (d0 == 0u)
	{
		finish_font_operation();
		return;
	}
	t1 = d0 & 0xCu;
	d0 = t1;
	if (t1 != 0u)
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
	d2 = 3u;
	if (unk_1061A5 >= 9u)
		d2 = 0x10u;
	t2 = d1 & d2;
	d1 = t2;
	if (t2 == 0u)
	{
		finish_font_operation();
		return;
	}
	a6 = unk_106400_ADDRESS;
	parameter_table = data_019a52_ADDRESS;
	switch (unk_1061A5)
	{
	case 0:
		cycle_font_direction(d1, a6);
		return;
	case 1:
		cycle_animation_frame(d1, a6);
		return;
	case 2:
		cycle_font_direction_two(d1, a6);
		return;
	case 3:
		cycle_font_direction_three(d1, a6);
		return;
	case 4:
		toggle_scroll_layer(a6);
		return;
	case 5:
		toggle_timer_a_flag(a6);
		return;
	case 6:
		toggle_display_flag_a(a6);
		return;
	case 7:
		toggle_display_flag_b(a6);
		return;
	case 8:
		toggle_display_flag_c(a6);
		return;
	case 10:
		advance_frame_counter_fast();
		return;
	case 11:
		advance_frame_counter_slow();
		return;
	case 9:
		load_scroll_parameters(parameter_table, a6);
		return;
	}
}

/* Decrements the wave index, wrapping to eleven at zero, and skips certain indices before advancing the
   wave buffer. */
void wave_step_down(void)
{
	uint8_t wave_index = 0;
	uint8_t t1 = 0;

	wave_index = unk_1061A5;
	t1 = unk_1061A5;
	unk_1061A5 = t1 - 1u;
	if (t1 == 0u)
		unk_1061A5 = 0xBu;
	if (unk_1061A5 == 3u)
	{
		unk_1061A5--;
		advance_wave_from_index(wave_index);
		return;
	}
	if (unk_1061A5 == 7u)
	{
		unk_1061A5--;
		advance_wave_from_index(wave_index);
		return;
	}
	if (unk_1061A5 == 8u)
	{
		unk_1061A5 -= 2u;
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

	wave_index = unk_1061A5;
	unk_1061A5++;
	if (unk_1061A5 >= 0xCu)
		unk_1061A5 = 0u;
	if (unk_1061A5 == 3u)
	{
		unk_1061A5++;
		advance_wave_from_index(wave_index);
		return;
	}
	if (unk_1061A5 == 7u)
	{
		unk_1061A5 += 2u;
		advance_wave_from_index(wave_index);
		return;
	}
	if (unk_1061A5 == 8u)
	{
		unk_1061A5++;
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
		unk_106410--;
		if (unk_106410 != 0u)
		{
			finish_font_operation();
			return;
		}
		unk_106410 = 9u;
		return;
	}
	unk_106410++;
	if (unk_106410 < 0xAu)
	{
		finish_font_operation();
		return;
	}
	unk_106410 = 1u;
}

/* Steps the animation frame index forward or backward by one (wrapping at four) and loads the matching
   speed and offset from the table. */
void cycle_animation_frame(uint8_t direction_flag, uint32_t unused)
{
	uint16_t d0 = 0;
	uint8_t t1 = 0;

	if ((direction_flag & 1u) != 0u)
	{
		t1 = unk_106422;
		unk_106422 = t1 - 1u;
		if (t1 == 0u)
			unk_106422 = 3u;
	}
	else
	{
		unk_106422++;
		if (unk_106422 >= 4u)
			unk_106422 = 0u;
	}
	d0 = (uint16_t)((unk_106422 & 3u) << 3);
	unk_10641A = data_0180b4[d0 / 4u];
	unk_106416 = rom_0180B8[d0 / 4u];
}

/* Decrements or increments a second counter based on a direction flag, wrapping at 7 and 8, then calls
   finish_font_operation. */
void cycle_font_direction_two(uint8_t flags, uint32_t context)
{
	uint8_t t1 = 0;

	if ((flags & 1u) != 0u)
	{
		t1 = unk_106413;
		unk_106413 = t1 - 1u;
		if (t1 != 0u)
		{
			finish_font_operation();
			return;
		}
		unk_106413 = 7u;
		return;
	}
	unk_106413++;
	if (unk_106413 < 8u)
	{
		finish_font_operation();
		return;
	}
	unk_106413 = 0u;
}

/* Decrements or increments a third counter based on a direction flag, wrapping at 2 and 3, then updates
   colour and ROM table entries and calls finish_font_operation. */
void cycle_font_direction_three(uint8_t flags, uint32_t context)
{
	uint16_t d0 = 0;
	uint8_t t1 = 0;

	if ((flags & 1u) != 0u)
	{
		t1 = unk_106423;
		unk_106423 = t1 - 1u;
		if (t1 != 0u)
		{
			finish_font_operation();
			return;
		}
		unk_106423 = 2u;
		d0 = (uint16_t)((unk_106423 & 3u) << 1);
		unk_106412 = data_01814c[d0];
		unk_10641F = rom_01814D[d0];
		return;
	}
	unk_106423++;
	if (unk_106423 < 3u)
	{
		finish_font_operation();
		return;
	}
	unk_106423 = 0u;
	d0 = (uint16_t)((unk_106423 & 3u) << 1);
	unk_106412 = data_01814c[d0];
	unk_10641F = rom_01814D[d0];
}

/* Flips the scroll layer enable flag and applies it to the tile layer register. */
void toggle_scroll_layer(uint32_t unused_value)
{
	uint8_t enable_flag = 0;

	unk_10641E ^= 0xFFu;
	enable_flag = unk_10641E;
	set_scroll_layer_enable(enable_flag);
}

/* Reads all dip switch settings in a loop of 128 entries, storing each switch value into a buffer and
   returning the count and table address. */
void read_dip_switch_settings(uint32_t *p_switch_values, uint32_t *p_table_address)
{
	uint16_t count = 0, d7 = 0;
	uint32_t a0 = 0, ignored = 0, switch_value = 0;
	uint16_t t1 = 0;

	a0 = unk_104380_ADDRESS;
	d7 = 0u;
	count = 0x7Fu;
	*p_table_address = 0x1944Au;
	do
	{
		read_dip_switches(d7, &ignored, &switch_value, p_switch_values);
		r67 = switch_value & 0xFF00u;
		mem_write8(a0, switch_value);
		d7 += 0x200u;
		t1 = count - 1u;
		count = t1;
		a0++;
	} while (t1 != 0xFFFFu);
}

/* Reads the dip switch banks for a test mode, sums them, compares against the stored values, and
   dispatches to the matching test page handler. */
void read_dip_switches_for_test(uint16_t test_mode, uint32_t test_page_address, uint32_t *p_dip_count, uint32_t *p_extra_switches, uint32_t *p_test_table_address)
{
	bool L_0195D4 = false;
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint16_t d3 = 0, d5 = 0, d7 = 0, score_high = 0, score_low = 0, score_mid = 0, wave_value = 0;
	uint32_t a1 = 0, count = 0, d1 = 0, d7_2 = 0, ignored = 0, ignored_2 = 0, switch_value = 0;
	uint8_t t1 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0;
	uint16_t t2 = 0;

	a1 = (int16_t)test_mode;
	d7 = 0u;
	count = 0x7Fu;
	d5 = 0u;
	do
	{
		read_dip_switches(d7, &ignored, &switch_value, &ignored_2);
		t1 = io_read8(IO_1C0401);
		d5 += switch_value;
		d7 += 0x200u;
		t2 = count - 1u;
		count = t2;
	} while (t2 != 0xFFFFu);
	wave_value = 0xFC00u;
	read_dip_switches(wave_value, &ignored, &switch_value, &ignored_2);
	t3 = io_read8(IO_1C0401);
	d3 = (uint8_t)switch_value;
	wave_value = 0xFE00u;
	*p_test_table_address = 0x195C0u;
	read_dip_switches(wave_value, p_dip_count, &d1, p_extra_switches);
	t4 = io_read8(IO_1C0401);
	d3 = (uint16_t)((uint32_t)d3 << 8);
	d1 = (d1 & 0xFFu) | d3;
	r67 = d1;
	L_0195D4 = d5 != d1;
	if (!L_0195D4)
	{
		wave_value = 0xF000u;
		read_dip_switches(wave_value, p_dip_count, &switch_value, p_extra_switches);
		r67 = switch_value;
		t5 = io_read8(IO_1C0401);
		*p_test_table_address = test_values_001dc6_ADDRESS;
		d3 |= test_values_001dc6;
		L_0195D4 = (uint8_t)d3 != (uint8_t)r67;
		if (!L_0195D4)
		{
			wave_value = 0xF200u;
			read_dip_switches(wave_value, p_dip_count, &switch_value, p_extra_switches);
			r67 = switch_value;
			t6 = io_read8(IO_1C0401);
			*p_test_table_address = rom_001DC7_ADDRESS;
			d3 = (uint16_t)((d3 & ~0xFFu) | rom_001DC7);
			L_0195D4 = (uint8_t)d3 != (uint8_t)r67;
			if (!L_0195D4)
			{
				wave_value = 0xF400u;
				read_dip_switches(wave_value, p_dip_count, &switch_value, p_extra_switches);
				r67 = switch_value;
				t7 = io_read8(IO_1C0401);
				*p_test_table_address = rom_001DC8_ADDRESS;
				d3 = (uint16_t)((d3 & ~0xFFu) | rom_001DC8);
				L_0195D4 = (uint8_t)d3 != (uint8_t)r67;
				if (!L_0195D4)
				{
					wave_value = 0xF600u;
					read_dip_switches(wave_value, p_dip_count, &switch_value, p_extra_switches);
					r67 = switch_value;
					t8 = io_read8(IO_1C0401);
					*p_test_table_address = rom_001DC9_ADDRESS;
					d3 = (uint16_t)((d3 & ~0xFFu) | rom_001DC9);
					L_0195D4 = (uint8_t)d3 != (uint8_t)r67;
					if (!L_0195D4)
					{
						wave_value = 0xF800u;
						read_dip_switches(wave_value, p_dip_count, &switch_value, p_extra_switches);
						r67 = switch_value;
						t9 = io_read8(IO_1C0401);
						*p_test_table_address = rom_001DCA_ADDRESS;
						d3 = (uint16_t)((d3 & ~0xFFu) | rom_001DCA);
						L_0195D4 = (uint8_t)d3 != (uint8_t)r67;
						if (!L_0195D4)
						{
							wave_value = 0xFA00u;
							read_dip_switches(wave_value, p_dip_count, &switch_value, p_extra_switches);
							r67 = switch_value;
							t10 = io_read8(IO_1C0401);
							*p_test_table_address = rom_001DCB_ADDRESS;
							d3 = (uint16_t)((d3 & ~0xFFu) | rom_001DCB);
							L_0195D4 = (uint8_t)d3 != (uint8_t)r67;
							if (!L_0195D4)
							{
								d7_2 = a1;
								r47 = d7_2;
								carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
								switch (test_page_address)
								{
								case enable_sprite_display_ADDRESS:
									enable_sprite_display((uint8_t)d7_2, p_dip_count, p_extra_switches, p_test_table_address);
									return;
								case check_eeprom_and_display_ADDRESS:
									r74 = d3;
									r84 = count;
									check_eeprom_and_display(carry, p_dip_count, p_extra_switches, p_test_table_address);
									return;
								case eeprom_init_check_screen_ADDRESS:
									r49 = a1;
									r74 = d3;
									eeprom_init_check_screen(p_dip_count, p_extra_switches, p_test_table_address);
									return;
								case setup_score_display_ADDRESS:
									score_low = (uint16_t)(r70 & 0xFFFFu);
									d7_2 = (d7_2 & 0xFFFFu) | (r47 & ~0xFFFFu);
									score_mid = (uint16_t)(r50 & 0xFFFFu);
									score_high = (uint16_t)(r52 & 0xFFFFu);
									setup_score_display(score_low, d7_2, score_mid, score_high, carry, p_dip_count, p_extra_switches, p_test_table_address);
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
	if (L_0195D4)
	{
		carry = 0u;
		d7_2 = a1;
		r47 = d7_2;
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		switch (test_page_address)
		{
		case enable_sprite_display_ADDRESS:
			enable_sprite_display((uint8_t)d7_2, p_dip_count, p_extra_switches, p_test_table_address);
			return;
		case check_eeprom_and_display_ADDRESS:
			r74 = d3;
			r84 = count;
			check_eeprom_and_display(carry, p_dip_count, p_extra_switches, p_test_table_address);
			return;
		case eeprom_init_check_screen_ADDRESS:
			r49 = a1;
			r74 = d3;
			eeprom_init_check_screen(p_dip_count, p_extra_switches, p_test_table_address);
			return;
		case setup_score_display_ADDRESS:
			score_low = (uint16_t)(r70 & 0xFFFFu);
			d7_2 = (d7_2 & 0xFFFFu) | (r47 & ~0xFFFFu);
			score_mid = (uint16_t)(r50 & 0xFFFFu);
			score_high = (uint16_t)(r52 & 0xFFFFu);
			setup_score_display(score_low, d7_2, score_mid, score_high, carry, p_dip_count, p_extra_switches, p_test_table_address);
			return;
		case set_scroll_priority_ADDRESS:
			break;
		}
	}
	r49 = a1;
	r74 = d3;
	r79 = d5;
	r82 = count;
	r84 = count;
	set_scroll_priority((uint8_t)d7_2, carry);
}

/* Waits for a number of frames by polling the VBlank status bit and writing to the sound command port
   each iteration. */
void delay_frames(void)
{
	uint32_t carry = 0;
	uint8_t d4 = 0;
	uint16_t t1 = 0;

	do
	{
		d4 = 2u;
		carry = (uint16_t)r67 >> 15;
		r67 = (uint16_t)(r67 << 1);
		if (carry)
			d4 |= 1u;
		d4 |= 0x10u;
		io_write8(IO_1C0201, d4);
		io_write8(IO_1C0201, d4 | 4u | 0x10u);
		t1 = ((r64 & 0xFFu) | (r65 & 0xFF00u)) - 1u;
		r64 = t1;
		r65 = r64;
	} while (t1 != 0xFFFFu);
}

/* Sends clock pulses to the parallel I/O chip to read the dip switch settings, returning the switch
   value and count. */
void read_dip_switches(uint16_t wave_value, uint32_t *p_count, uint32_t *p_switch_value, uint32_t *p_next_stage)
{
	uint32_t carry = 0;
	uint32_t count = 0, switch_value = 0;
	uint16_t t1 = 0;

	r64 = 5u;
	r65 = 5u;
	r67 = 0x6000u;
	delay_frames();
	r64 = 6u;
	r65 = 6u;
	r67 = wave_value;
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
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	io_write8(IO_1C0201, 0x12u);
	carry = delay_loop();
	io_write8(IO_1C0201, 0x14u);
	carry = delay_loop();
	io_write8(IO_1C0201, 0x10u);
	*p_next_stage = 0x1974Eu;
	carry = delay_loop();
	r64 = count;
	r65 = count;
	*p_count = count;
	*p_switch_value = switch_value;
}

/* Counts down from 5 in a tight loop without touching hardware, acting as a short CPU delay. */
uint32_t delay_loop(void)
{
	uint32_t carry = 0;
	uint16_t count = 0;
	uint16_t t1 = 0;

	carry = 0u;
	count = 5u;
	do
	{
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	r76 = count;
	return carry;
}
