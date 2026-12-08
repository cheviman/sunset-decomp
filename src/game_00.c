/**
 *    Name:        game_00.c
 *    Description: the game's functions, part 00 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets the CPU to supervisor mode, clears the tile RAM and palette, sets the layer priorities and sprite
   display settings, then loads the palette data and sends the initial wave data to the sound CPU. */
void init_video_and_palette(void)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint8_t d5 = 0, d6 = 0;
	uint16_t count = 0, d7 = 0, score_high = 0, score_low = 0, score_mid = 0;
	uint32_t a0 = 0, a1 = 0, a6 = 0, d7_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, source_data = 0, switch_value = 0;
	uint8_t t1 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;
	uint16_t t2 = 0;

	write_status(STATUS_SUPERVISOR | STATUS_MASK(6u));
	take_interrupts();
	mem_write8(0x60B801u, 0x13u);
	t1 = io_read8(IO_1C0401);
	io_write8(TILES_603A00, 0u);
	send_sound_wave_data(&ignored, &ignored_2, &carry);
	io_write8(PRIORITY_5C0717, 0u);
	io_write8(PRIORITY_5C0719, 4u);
	io_write8(PRIORITY_5C0705, 0x24u);
	io_write8(PRIORITY_5C0709, 0x2Cu);
	io_write8(PRIORITY_5C0707, 0x34u);
	io_write8(PRIORITY_5C070B, 0x2Au);
	io_write8(PRIORITY_5C070D, 0x32u);
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x25u);
	unk_1040A4 = 0u;
	io_write8(TILES_603E00, 0u);
	io_write8(TILES_603B00, 0u);
	io_write8(IO_1C0301, 0u);
	io_write8(IO_1C0201, 0x10u);
	io_write8(SPRITE_CONTROL_5A0008, 0xF4u);
	io_write8(SPRITE_CONTROL_5A000D, 0u);
	io_write8(TILES_603900, 0u);
	io_write8(TILES_603402, 0u);
	io_write8(TILES_603400, 0u);
	io_write8(TILES_603403, 0u);
	io_write8(TILES_603401, 0u);
	io_write8(TILES_603018, 0u);
	io_write8(TILES_603019, 0u);
	io_write8(0x5A0000u, 3u);
	io_write8(SPRITE_CONTROL_5A0001, 0xA3u);
	io_write8(SPRITE_CONTROL_5A0004, 2u);
	io_write8(SPRITE_CONTROL_5A0005, 0xF9u);
	if ((io_read8(IO_1C0103) & 0x80u) != 0u)
	{
		run_selected_test_mode(&ignored, &ignored_2, &ignored_3);
		return;
	}
	clear_palette_and_tile_ram();
	source_data = checking_eeprom_text_ADDRESS;
	extend = load_palette_data(source_data);
	a0 = check_eeprom_and_display_ADDRESS;
	a6 = PALETTE_RAM;
	a1 = palettes_00e1c0_ADDRESS;
	count = 0xFu;
	do
	{
		io_write16(a6, DATA16(a1));
		t2 = count - 1u;
		count = t2;
		a1 += 2u;
		a6 += 2u;
	} while (t2 != 0xFFFFu);
	send_sound_stop_command();
	d7 = 0xFE00u;
	d5 = 0u;
	do
	{
		r82 = d5;
		send_sound_data_bits(d7);
		t3 = io_read8(IO_1C0401);
		d7 -= 0x200u;
		d5++;
	} while (d5 < 0x80u);
	d7_2 = 0xFE00u;
	d6 = 0u;
	for (;;)
	{
		read_dip_switches((uint16_t)d7_2, &ignored, &switch_value, &ignored_2);
		t4 = io_read8(IO_1C0401);
		if ((uint8_t)switch_value == d6)
		{
			d7_2 = (uint16_t)(d7_2 - 0x200u);
			d6++;
			if (d6 >= 0x80u)
				break;
			continue;
		}
		send_sound_wave_data(&ignored, &ignored_2, &carry);
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		switch (a0)
		{
		case enable_sprite_display_ADDRESS:
			enable_sprite_display((uint8_t)d7_2, &ignored, &ignored_2, &ignored_3);
			return;
		case check_eeprom_and_display_ADDRESS:
			check_eeprom_and_display(carry, &ignored, &ignored_2, &ignored_3);
			return;
		case eeprom_init_check_screen_ADDRESS:
			r49 = a1;
			eeprom_init_check_screen(&ignored, &ignored_2, &ignored_3);
			return;
		case setup_score_display_ADDRESS:
			score_low = (uint16_t)(r70 & 0xFFFFu);
			d7_2 |= r47 & ~0xFFFFu;
			score_mid = (uint16_t)(r50 & 0xFFFFu);
			score_high = (uint16_t)(r52 & 0xFFFFu);
			setup_score_display(score_low, d7_2, score_mid, score_high, carry, &ignored, &ignored_2, &ignored_3);
			return;
		case set_scroll_priority_ADDRESS:
			r49 = a1;
			r79 = d5;
			r82 = d6;
			set_scroll_priority((uint8_t)d7_2, carry);
			return;
		}
	}
	d7 = 0xFE00u;
	d5 = 0xFFu;
	do
	{
		r82 = d5;
		send_sound_data_bits(d7);
		t5 = io_read8(IO_1C0401);
		d7 -= 0x200u;
		d5--;
	} while (d5 >= 0x80u);
	d7_2 = 0xFE00u;
	d6 = 0xFFu;
	for (;;)
	{
		read_dip_switches((uint16_t)d7_2, &ignored, &switch_value, &ignored_2);
		t6 = io_read8(IO_1C0401);
		if ((uint8_t)switch_value == d6)
		{
			d7_2 = (uint16_t)(d7_2 - 0x200u);
			d6--;
			if (d6 < 0x80u)
				break;
			continue;
		}
		send_sound_wave_data(&ignored, &ignored_2, &carry);
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		switch (a0)
		{
		case enable_sprite_display_ADDRESS:
			enable_sprite_display((uint8_t)d7_2, &ignored, &ignored_2, &ignored_3);
			return;
		case check_eeprom_and_display_ADDRESS:
			check_eeprom_and_display(carry, &ignored, &ignored_2, &ignored_3);
			return;
		case eeprom_init_check_screen_ADDRESS:
			r49 = a1;
			eeprom_init_check_screen(&ignored, &ignored_2, &ignored_3);
			return;
		case setup_score_display_ADDRESS:
			score_low = (uint16_t)(r70 & 0xFFFFu);
			d7_2 |= r47 & ~0xFFFFu;
			score_mid = (uint16_t)(r50 & 0xFFFFu);
			score_high = (uint16_t)(r52 & 0xFFFFu);
			setup_score_display(score_low, d7_2, score_mid, score_high, carry, &ignored, &ignored_2, &ignored_3);
			return;
		case set_scroll_priority_ADDRESS:
			r49 = a1;
			r79 = d5;
			r82 = d6;
			set_scroll_priority((uint8_t)d7_2, carry);
			return;
		}
	}
	send_sound_wave_data(&ignored, &ignored_2, &carry);
	carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	switch (a0)
	{
	case enable_sprite_display_ADDRESS:
		enable_sprite_display((uint8_t)d7_2, &ignored, &ignored_2, &ignored_3);
		return;
	case check_eeprom_and_display_ADDRESS:
		check_eeprom_and_display(carry, &ignored, &ignored_2, &ignored_3);
		return;
	case eeprom_init_check_screen_ADDRESS:
		r49 = a1;
		eeprom_init_check_screen(&ignored, &ignored_2, &ignored_3);
		return;
	case setup_score_display_ADDRESS:
		score_low = (uint16_t)(r70 & 0xFFFFu);
		d7_2 |= r47 & ~0xFFFFu;
		score_mid = (uint16_t)(r50 & 0xFFFFu);
		score_high = (uint16_t)(r52 & 0xFFFFu);
		setup_score_display(score_low, d7_2, score_mid, score_high, carry, &ignored, &ignored_2, &ignored_3);
		return;
	case set_scroll_priority_ADDRESS:
		r49 = a1;
		r79 = d5;
		r82 = d6;
		set_scroll_priority((uint8_t)d7_2, carry);
		return;
	}
}

/* Reads the dip switches, then dispatches to the selected hardware test mode (sprite, scroll priority,
   palette, or the full video and RAM check). */
void run_selected_test_mode(uint32_t *p_test_results, uint32_t *p_next_stage, uint32_t *p_test_text_address)
{
	uint32_t carry = 0;
	uint16_t score_high = 0, score_low = 0, score_mid = 0, wave_value = 0;
	uint32_t a0 = 0, d7 = 0, switch_value = 0;
	uint8_t t1 = 0;

	a0 = enable_sprite_display_ADDRESS;
	wave_value = 0x3C00u;
	*p_test_text_address = 0x1942Au;
	read_dip_switches(wave_value, p_test_results, &switch_value, p_next_stage);
	r67 = switch_value;
	t1 = io_read8(IO_1C0401);
	carry = 0u;
	d7 = 0x3C00u | (uint8_t)r67;
	switch (a0)
	{
	case enable_sprite_display_ADDRESS:
		enable_sprite_display((uint8_t)d7, p_test_results, p_next_stage, p_test_text_address);
		return;
	case check_eeprom_and_display_ADDRESS:
		check_eeprom_and_display(carry, p_test_results, p_next_stage, p_test_text_address);
		return;
	case eeprom_init_check_screen_ADDRESS:
		eeprom_init_check_screen(p_test_results, p_next_stage, p_test_text_address);
		return;
	case setup_score_display_ADDRESS:
		score_low = (uint16_t)(r70 & 0xFFFFu);
		d7 |= r47 & ~0xFFFFu;
		score_mid = (uint16_t)(r50 & 0xFFFFu);
		score_high = (uint16_t)(r52 & 0xFFFFu);
		setup_score_display(score_low, d7, score_mid, score_high, carry, p_test_results, p_next_stage, p_test_text_address);
		return;
	case set_scroll_priority_ADDRESS:
		set_scroll_priority((uint8_t)d7, carry);
		return;
	}
}

/* Optionally configures the sprite hardware for the test, then calls the full video and RAM test
   sequence. */
void enable_sprite_display(uint8_t test_flags, uint32_t *p_test_results, uint32_t *p_next_stage, uint32_t *p_test_text_address)
{
	uint8_t d1 = 0, d2 = 0;

	d1 = 0u;
	d2 = 0u;
	if ((uint8_t)test_flags != 0u)
	{
		io_write8(0x5A0000u, 0u);
		io_write8(SPRITE_CONTROL_5A0001, 0x5Du);
		io_write8(SPRITE_CONTROL_5A0004, 3u);
		io_write8(SPRITE_CONTROL_5A0005, 0xF9u);
		d1 |= 1u;
		d2 |= 3u;
	}
	io_write8(TILES_603D00, d1);
	io_write8(SPRITE_CONTROL_5A0009, d2);
	run_full_hardware_test(p_test_results, p_next_stage, p_test_text_address);
}

/* Runs the complete hardware diagnostic: palette parity, tile RAM checksums, sound status, and EEPROM
   block verification, accumulating results into a test status word. */
void run_full_hardware_test(uint32_t *p_test_results, uint32_t *p_next_stage, uint32_t *p_test_text_address)
{
	uint32_t extend = 0;
	uint8_t d0 = 0;
	uint16_t a0 = 0, a1 = 0, page_count = 0, plane_count = 0;
	uint32_t checksum_table = 0, colour_table = 0, cursor = 0, d4 = 0, d7 = 0, ignored = 0, palette_ram = 0, source_data = 0, sum = 0, test_page_address = 0, video_address = 0;
	uint8_t t1 = 0;

	d7 = 0u;
	colour_table = ram_test_bits_ADDRESS;
	palette_ram = 0x140000u;
	page_count = 0u;
	compute_palette_parity_mask(page_count, palette_ram, colour_table, &d4, &d7);
	checksum_table = ram_test_bits_ADDRESS + 0x4u;
	video_address = 0x600000u;
	plane_count = 0u;
	verify_video_planes(plane_count, video_address, checksum_table, &d4, &d7);
	video_address = TILE_RAM + 0x1000u;
	plane_count = 0u;
	verify_video_checksum(plane_count, video_address, checksum_table, &d4, &d7);
	video_address = TILE_RAM + 0x2000u;
	plane_count = 0u;
	verify_video_checksum(plane_count, video_address, checksum_table, &d4, &d7);
	clear_palette_and_tile_ram();
	source_data = rom_ram_check_text_ADDRESS;
	extend = load_palette_data(source_data);
	colour_table = ram_test_bits_ADDRESS + 0x8u;
	palette_ram = unk_104000_ADDRESS;
	page_count = 3u;
	compute_palette_parity_mask(page_count, palette_ram, colour_table, &ignored, &d7);
	colour_table = ram_test_bits_ADDRESS + 0xCu;
	palette_ram = 0x180000u;
	page_count = 3u;
	compute_palette_parity_mask(page_count, palette_ram, colour_table, &ignored, &d7);
	do
	{
		t1 = io_read8(SOUND_5C0601);
		d0 = t1;
	} while ((int8_t)t1 >= 0);
	d7 = d7 << 2;
	d7 = d7 | (uint8_t)((d0 & 3u) << 1);
	cursor = checksum_areas_ADDRESS;
	checksum_data_block(&sum, &d7, &cursor);
	a0 = (uint16_t)sum;
	checksum_data_block(&sum, &d7, &cursor);
	a1 = (uint16_t)sum;
	checksum_data_block(&sum, &d7, &cursor);
	r50 = sum;
	checksum_data_block(&sum, &d7, &cursor);
	r51 = sum;
	r70 = a0;
	r52 = a1;
	test_page_address = setup_score_display_ADDRESS;
	read_dip_switches_for_test((uint16_t)d7, test_page_address, p_test_results, p_next_stage, p_test_text_address);
}

/* Initializes the game hardware, loads graphics and scores, then runs the main display command loop. */
void init_game_and_run_display_loop(uint32_t *p_display_state, uint32_t *p_switch_table, uint32_t *p_switch_table_end)
{
	uint32_t negative = 0;
	uint8_t control_value = 0, d1_3 = 0, d2_2 = 0, d4_2 = 0, d5_2 = 0, d6 = 0, d7 = 0;
	uint16_t count = 0, count_2 = 0, count_3 = 0, count_4 = 0, d1_2 = 0, d7_2 = 0;
	uint32_t a0 = 0, a1 = 0, a5 = 0, a6 = 0, d0 = 0, d1 = 0, d2 = 0, d4 = 0, d5 = 0, destination = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0, record = 0, value2 = 0, value3 = 0, value6 = 0, value8 = 0;
	uint8_t t3 = 0, t5 = 0, t7 = 0;
	uint16_t t1 = 0, t2 = 0, t4 = 0, t6 = 0, t8 = 0, t9 = 0, t10 = 0;

	unk_1041B0 = 0u;
	control_value = (uint8_t)(r64 & 0xFFu);
	wait_and_set_sprite_control(control_value);
	clear_tile_ram();
	clear_main_video_ram();
	record = palette_record_00d1aa_ADDRESS;
	copy_palette_from_record(record, &ignored_2, &ignored, &ignored_3);
	a6 = TILE_RAM;
	d0 = 0u;
	d1 = 0x2C2D2C2Du;
	d2 = 0x2E2F2E2Fu;
	count_4 = 0xFu;
	do
	{
		count_2 = 0xFu;
		do
		{
			io_write8(a6 + 0x80u, d0 >> 24);
			io_write8(a6 + 0x82u, d0 >> 16);
			io_write8(a6 + 0x84u, d0 >> 8);
			io_write8(a6 + 0x86u, d0);
			io_write8(a6 + 0x81u, d2 >> 24);
			io_write8(a6 + 0x83u, d2 >> 16);
			io_write8(a6 + 0x85u, d2 >> 8);
			io_write8(a6 + 0x87u, d2);
			io_write8(a6, d0 >> 24);
			io_write8(a6 + 2u, d0 >> 16);
			io_write8(a6 + 4u, d0 >> 8);
			io_write8(a6 + 6u, d0);
			io_write8(a6 + 1u, d1 >> 24);
			io_write8(a6 + 3u, d1 >> 16);
			io_write8(a6 + 5u, d1 >> 8);
			io_write8(a6 + 7u, d1);
			t1 = count_2 - 1u;
			count_2 = t1;
			a6 += 8u;
		} while (t1 != 0xFFFFu);
		t2 = count_4 - 1u;
		count_4 = t2;
		a6 += 0x80u;
	} while (t2 != 0xFFFFu);
	t3 = io_read8(IO_1C0401);
	count = 0x80u;
	do
	{
		d1_2 = 0x3000u;
		do
		{
			t4 = d1_2;
			d1_2 = (uint16_t)(t4 - 1u);
		} while (t4 != 1u);
		t5 = io_read8(IO_1C0401);
		t6 = count - 1u;
		count = t6;
	} while (t6 != 0xFFFFu);
	destination = 0x104A00u;
	count = 9u;
	clear_sprite_data_block(count, destination, &d1, &ignored_4, &ignored_5, &d4, &d5, &ignored_6, &a1);
	destination = 0x108000u;
	count = 0x31u;
	value2 = r70 & 0xFF00u;
	value3 = r74 & 0xFF00u;
	value6 = r84 & ~0xFFFFu;
	value8 = r50;
	fill_sprite_data_block(count, d1, value2, value3, d4, d5, value6, a1, value8, destination);
	t7 = io_read8(IO_1C0401);
	unk_1058FC = 0u;
	a0 = 0x104540u;
	unk_104014 = 0x104540u;
	unk_104010 = 0x104540u;
	d0 = 0xFFFFFFFFu;
	count_3 = 0x6Fu;
	do
	{
		mem_write32(a0, d0);
		t8 = count_3 - 1u;
		count_3 = t8;
		a0 += 4u;
	} while (t8 != 0xFFFFu);
	a0 = 0x1044C0u;
	unk_10401C = 0x1044C0u;
	unk_104018 = 0x1044C0u;
	count_3 = 0x1Fu;
	do
	{
		mem_write32(a0, d0);
		t9 = count_3 - 1u;
		count_3 = t9;
		a0 += 4u;
	} while (t9 != 0xFFFFu);
	load_default_high_scores();
	read_dip_switch_settings(&a5, &a6);
	d6 = unk_104382;
	r82 = d6;
	d7 = unk_104383;
	d5_2 = (uint8_t)d7;
	r79 = d5_2;
	d4_2 = (uint8_t)(d6 + unk_104381);
	r76 = (r76 & ~0xFFu) | d4_2;
	unk_104021 = d4_2;
	unk_104022 = d5_2;
	unk_104023 = d6;
	unk_104024 = d7;
	unk_104026 = d4_2;
	unk_104027 = d5_2;
	unk_104028 = d6;
	unk_104029 = d7;
	unk_10402B = d4_2;
	unk_10402C = d5_2;
	unk_10402D = d6;
	unk_10402E = d7;
	r49 = 0x10402Fu;
	unk_104030 = d4_2;
	unk_104031 = d5_2;
	unk_104032 = d6;
	unk_104033 = d7;
	unk_104050 = 0u;
	unk_104051 = 0xA1u;
	unk_104052 = 0u;
	d0 = 0u;
	r64 = 0u;
	r65 = 0u;
	unk_1040A0 = 0u;
	io_write8(IO_1C0301, 0u);
	unk_1040AD = 0x10u;
	io_write8(IO_1C0201, 0x10u);
	io_write8(SOUND_5C0601, 0u);
	io_write8(SOUND_5C0605, 0u);
	io_write8(0x5A0000u, 3u);
	io_write8(SPRITE_CONTROL_5A0001, 0xA3u);
	io_write8(SPRITE_CONTROL_5A0004, 2u);
	io_write8(SPRITE_CONTROL_5A0005, 0xF9u);
	d1_3 = 0u;
	r67 &= ~0xFFu;
	d2_2 = 0u;
	r70 &= ~0xFFu;
	if (unk_10439E != 0u)
	{
		io_write8(0x5A0000u, 0u);
		io_write8(SPRITE_CONTROL_5A0001, 0x5Du);
		io_write8(SPRITE_CONTROL_5A0004, 3u);
		io_write8(SPRITE_CONTROL_5A0005, 0xF9u);
		d1_3 |= 1u;
		r67 |= d1_3;
		d2_2 |= 3u;
		r70 |= d2_2;
	}
	io_write8(TILES_603D00, d1_3);
	unk_1040A7 = d1_3;
	io_write8(SPRITE_CONTROL_5A0009, d2_2);
	unk_1040AC = d2_2;
	write_status(STATUS_MASK(0u));
	take_interrupts();
	unk_1040A1 |= 4u;
	io_write8(TILES_603A00, unk_1040A1);
	for (;;)
	{
		a0 = unk_104014;
		frame_wait();
		t10 = mem_read16(a0);
		negative = t10 >> 15;
		d1_2 = t10;
		r67 = d1_2;
		take_interrupts();
		if (negative)
			continue;
		d7_2 = (uint8_t)d1_2;
		d1_2 = (d1_2 & 0x3F00u) >> 6;
		r67 = d1_2;
		mem_write16(a0, 0xFFFFu);
		a0 += 2u;
		if (a0 > 0x1046FFu)
			a0 = 0x104540u;
		unk_104014 = a0;
		switch (d1_2)
		{
		case 0:
			a6 = fill_test_screen_layers((uint8_t)d7_2, a6);
			break;
		case 4:
			a6 = render_score_digits(d7_2);
			break;
		case 8:
			set_score_digit_palette((uint8_t)d7_2);
			break;
		case 12:
			set_score_extra_value((uint8_t)d7_2);
			break;
		case 16:
			update_bonus_score_display((uint8_t)d7_2, &ignored_5, &ignored_8, &ignored_2, &a5, &a6);
			break;
		case 20:
			reset_score_caches((uint8_t)d7_2);
			break;
		case 24:
			draw_scoreboard_entries((uint8_t)d7_2, &a5, &a6);
			break;
		case 28:
			execute_display_command_list((uint8_t)d7_2, &d0, &a5, &a6);
			break;
		case 32:
			update_wave_display((uint8_t)d7_2, &a5, &a6);
			break;
		case 36:
			expand_text_block(d7_2, &a5, &a6);
			break;
		case 40:
			load_stage_text_entry(&a5, &a6);
			break;
		case 44:
			draw_score_line(&a5, &a6);
			break;
		case 48:
			draw_stage_score_header((uint8_t)d7_2, &a5, &a6);
			break;
		case 52:
			clear_text_buffer();
			break;
		case 56:
			a6 = draw_test_mode_record_entry();
			break;
		case 60:
			draw_stage_score_digits(d7_2, &a5, &a6);
			break;
		case 64:
			draw_stage_text_block((uint8_t)d7_2, &a5, &a6);
			break;
		case 68:
		case 92:
			a6 = fill_text_tile_rows((uint8_t)d7_2);
			break;
		case 72:
			accumulate_scroll_offsets(&d0, &a5, &a6);
			break;
		case 76:
			render_scroll_phases(&d0, &ignored_7, &ignored_4, &ignored_5, &ignored_8, &ignored_2, &ignored_6, &a5, &a6);
			break;
		case 80:
			init_scroll_layer_display(d7_2, &d0, &a5, &a6);
			break;
		case 84:
			setup_wave_stage_scene(d7_2, &d0, &a5, &a6);
			break;
		case 88:
			a6 = fill_screen_tile_background((uint8_t)d7_2);
			break;
		case 96:
			init_stage_display(d7_2, &d0, &a5, &a6);
			break;
		case 100:
			a6 = decompress_tile_data(d7_2);
			break;
		case 104:
			init_display_for_stage(d7_2, &d0, &a6);
			break;
		case 108:
			init_display_with_protection(d7_2, &d0, &a6);
			break;
		case 112:
			load_graphics_table(&d0, &a6);
			break;
		case 116:
			send_wave_intro_data(&d0, &a5, &a6);
			break;
		case 120:
			run_wave_command_handler(d7_2, &d0, &a5, &a6);
			break;
		case 124:
			dispatch_wave_setup_phase(&d0, &a5, &a6);
			break;
		case 128:
			dispatch_wave_command_phase(&d0, &a5, &a6);
			break;
		}
	}
}

/* Waits until the input port bit is cleared, then writes the value to the sprite control register. */
void wait_and_set_sprite_control(uint8_t control_value)
{
	do
	{
	} while ((io_read8(IO_1C0103) & 4u) != 0u);
	io_write8(SPRITE_CONTROL_5A000D, control_value);
}

/* Fills tile RAM banks with a repeating pattern and resets the K052109 scroll and layer registers. */
void clear_tile_ram(void)
{
	uint16_t count = 0;
	uint32_t destination = 0, first_value = 0, second_value = 0;

	first_value = 0u;
	second_value = 0x10101010u;
	destination = TILE_RAM + 0x1000u;
	count = 0xFu;
	fill_interleaved_word_pairs(count, first_value, second_value, destination);
	destination = TILE_RAM + 0x2000u;
	count = 0xFu;
	fill_interleaved_word_pairs(count, first_value, second_value, destination);
	destination = TILE_RAM + 0x3000u;
	count = 0xFu;
	fill_interleaved_word_pairs(count, first_value, second_value, destination);
	io_write8(TILES_603900, 0u);
	io_write8(TILES_603402, 0u);
	io_write8(TILES_603400, 0u);
	io_write8(TILES_603018, 0u);
	io_write8(TILES_603403, 0u);
	io_write8(TILES_603401, 0u);
	io_write8(TILES_603019, 0u);
}

/* Unused: Empty function body with no operations. */
void unreached_0011f0(void)
{
}

/* Zeroes a set of result variables and then fills a block of work RAM with the resulting values. */
void clear_sprite_data_block(uint16_t count, uint32_t destination, uint32_t *p_value_one, uint32_t *p_value_two, uint32_t *p_value_three, uint32_t *p_value_four, uint32_t *p_value_five, uint32_t *p_value_six, uint32_t *p_value_seven)
{
	uint32_t value8 = 0;

	*p_value_one = 0u;
	r70 = 0u;
	r74 = 0u;
	*p_value_four = 0u;
	*p_value_five = 0u;
	r84 = 0u;
	*p_value_seven = 0u;
	r50 = 0u;
	*p_value_two = 0u;
	*p_value_three = 0u;
	*p_value_six = 0u;
	value8 = 0u;
	fill_sprite_data_block(count, *p_value_one, *p_value_two, *p_value_three, *p_value_four, *p_value_five, *p_value_six, *p_value_seven, value8, destination);
}

/* Fills a block of work RAM with eight repeated groups of eight 32-bit values, writing each group
   downward from the destination pointer. */
void fill_sprite_data_block(uint16_t count, uint32_t value1, uint32_t value2, uint32_t value3, uint32_t value4, uint32_t value5, uint32_t value6, uint32_t value7, uint32_t value8, uint32_t destination)
{
	uint16_t t65 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0, t20 = 0, t21 = 0, t22 = 0, t23 = 0, t24 = 0, t25 = 0, t26 = 0, t27 = 0, t28 = 0, t29 = 0, t30 = 0, t31 = 0, t32 = 0, t33 = 0, t34 = 0, t35 = 0, t36 = 0, t37 = 0, t38 = 0, t39 = 0, t40 = 0, t41 = 0, t42 = 0, t43 = 0, t44 = 0, t45 = 0, t46 = 0, t47 = 0, t48 = 0, t49 = 0, t50 = 0, t51 = 0, t52 = 0, t53 = 0, t54 = 0, t55 = 0, t56 = 0, t57 = 0, t58 = 0, t59 = 0, t60 = 0, t61 = 0, t62 = 0, t63 = 0, t64 = 0;

	do
	{
		t1 = destination - 4u;
		mem_write16(t1 + 2u, value8);
		mem_write16(t1, value8 >> 16);
		t2 = t1 - 4u;
		mem_write16(t2 + 2u, value7);
		mem_write16(t2, value7 >> 16);
		t3 = t2 - 4u;
		mem_write16(t3 + 2u, value6);
		mem_write16(t3, value6 >> 16);
		t4 = t3 - 4u;
		mem_write16(t4 + 2u, value5);
		mem_write16(t4, value5 >> 16);
		t5 = t4 - 4u;
		mem_write16(t5 + 2u, value4);
		mem_write16(t5, value4 >> 16);
		t6 = t5 - 4u;
		mem_write16(t6 + 2u, value3);
		mem_write16(t6, value3 >> 16);
		t7 = t6 - 4u;
		mem_write16(t7 + 2u, value2);
		mem_write16(t7, value2 >> 16);
		t8 = t7 - 4u;
		mem_write16(t8 + 2u, value1);
		mem_write16(t8, value1 >> 16);
		t9 = t8 - 4u;
		mem_write16(t9 + 2u, value8);
		mem_write16(t9, value8 >> 16);
		t10 = t9 - 4u;
		mem_write16(t10 + 2u, value7);
		mem_write16(t10, value7 >> 16);
		t11 = t10 - 4u;
		mem_write16(t11 + 2u, value6);
		mem_write16(t11, value6 >> 16);
		t12 = t11 - 4u;
		mem_write16(t12 + 2u, value5);
		mem_write16(t12, value5 >> 16);
		t13 = t12 - 4u;
		mem_write16(t13 + 2u, value4);
		mem_write16(t13, value4 >> 16);
		t14 = t13 - 4u;
		mem_write16(t14 + 2u, value3);
		mem_write16(t14, value3 >> 16);
		t15 = t14 - 4u;
		mem_write16(t15 + 2u, value2);
		mem_write16(t15, value2 >> 16);
		t16 = t15 - 4u;
		mem_write16(t16 + 2u, value1);
		mem_write16(t16, value1 >> 16);
		t17 = t16 - 4u;
		mem_write16(t17 + 2u, value8);
		mem_write16(t17, value8 >> 16);
		t18 = t17 - 4u;
		mem_write16(t18 + 2u, value7);
		mem_write16(t18, value7 >> 16);
		t19 = t18 - 4u;
		mem_write16(t19 + 2u, value6);
		mem_write16(t19, value6 >> 16);
		t20 = t19 - 4u;
		mem_write16(t20 + 2u, value5);
		mem_write16(t20, value5 >> 16);
		t21 = t20 - 4u;
		mem_write16(t21 + 2u, value4);
		mem_write16(t21, value4 >> 16);
		t22 = t21 - 4u;
		mem_write16(t22 + 2u, value3);
		mem_write16(t22, value3 >> 16);
		t23 = t22 - 4u;
		mem_write16(t23 + 2u, value2);
		mem_write16(t23, value2 >> 16);
		t24 = t23 - 4u;
		mem_write16(t24 + 2u, value1);
		mem_write16(t24, value1 >> 16);
		t25 = t24 - 4u;
		mem_write16(t25 + 2u, value8);
		mem_write16(t25, value8 >> 16);
		t26 = t25 - 4u;
		mem_write16(t26 + 2u, value7);
		mem_write16(t26, value7 >> 16);
		t27 = t26 - 4u;
		mem_write16(t27 + 2u, value6);
		mem_write16(t27, value6 >> 16);
		t28 = t27 - 4u;
		mem_write16(t28 + 2u, value5);
		mem_write16(t28, value5 >> 16);
		t29 = t28 - 4u;
		mem_write16(t29 + 2u, value4);
		mem_write16(t29, value4 >> 16);
		t30 = t29 - 4u;
		mem_write16(t30 + 2u, value3);
		mem_write16(t30, value3 >> 16);
		t31 = t30 - 4u;
		mem_write16(t31 + 2u, value2);
		mem_write16(t31, value2 >> 16);
		t32 = t31 - 4u;
		mem_write16(t32 + 2u, value1);
		mem_write16(t32, value1 >> 16);
		t33 = t32 - 4u;
		mem_write16(t33 + 2u, value8);
		mem_write16(t33, value8 >> 16);
		t34 = t33 - 4u;
		mem_write16(t34 + 2u, value7);
		mem_write16(t34, value7 >> 16);
		t35 = t34 - 4u;
		mem_write16(t35 + 2u, value6);
		mem_write16(t35, value6 >> 16);
		t36 = t35 - 4u;
		mem_write16(t36 + 2u, value5);
		mem_write16(t36, value5 >> 16);
		t37 = t36 - 4u;
		mem_write16(t37 + 2u, value4);
		mem_write16(t37, value4 >> 16);
		t38 = t37 - 4u;
		mem_write16(t38 + 2u, value3);
		mem_write16(t38, value3 >> 16);
		t39 = t38 - 4u;
		mem_write16(t39 + 2u, value2);
		mem_write16(t39, value2 >> 16);
		t40 = t39 - 4u;
		mem_write16(t40 + 2u, value1);
		mem_write16(t40, value1 >> 16);
		t41 = t40 - 4u;
		mem_write16(t41 + 2u, value8);
		mem_write16(t41, value8 >> 16);
		t42 = t41 - 4u;
		mem_write16(t42 + 2u, value7);
		mem_write16(t42, value7 >> 16);
		t43 = t42 - 4u;
		mem_write16(t43 + 2u, value6);
		mem_write16(t43, value6 >> 16);
		t44 = t43 - 4u;
		mem_write16(t44 + 2u, value5);
		mem_write16(t44, value5 >> 16);
		t45 = t44 - 4u;
		mem_write16(t45 + 2u, value4);
		mem_write16(t45, value4 >> 16);
		t46 = t45 - 4u;
		mem_write16(t46 + 2u, value3);
		mem_write16(t46, value3 >> 16);
		t47 = t46 - 4u;
		mem_write16(t47 + 2u, value2);
		mem_write16(t47, value2 >> 16);
		t48 = t47 - 4u;
		mem_write16(t48 + 2u, value1);
		mem_write16(t48, value1 >> 16);
		t49 = t48 - 4u;
		mem_write16(t49 + 2u, value8);
		mem_write16(t49, value8 >> 16);
		t50 = t49 - 4u;
		mem_write16(t50 + 2u, value7);
		mem_write16(t50, value7 >> 16);
		t51 = t50 - 4u;
		mem_write16(t51 + 2u, value6);
		mem_write16(t51, value6 >> 16);
		t52 = t51 - 4u;
		mem_write16(t52 + 2u, value5);
		mem_write16(t52, value5 >> 16);
		t53 = t52 - 4u;
		mem_write16(t53 + 2u, value4);
		mem_write16(t53, value4 >> 16);
		t54 = t53 - 4u;
		mem_write16(t54 + 2u, value3);
		mem_write16(t54, value3 >> 16);
		t55 = t54 - 4u;
		mem_write16(t55 + 2u, value2);
		mem_write16(t55, value2 >> 16);
		t56 = t55 - 4u;
		mem_write16(t56 + 2u, value1);
		mem_write16(t56, value1 >> 16);
		t57 = t56 - 4u;
		mem_write16(t57 + 2u, value8);
		mem_write16(t57, value8 >> 16);
		t58 = t57 - 4u;
		mem_write16(t58 + 2u, value7);
		mem_write16(t58, value7 >> 16);
		t59 = t58 - 4u;
		mem_write16(t59 + 2u, value6);
		mem_write16(t59, value6 >> 16);
		t60 = t59 - 4u;
		mem_write16(t60 + 2u, value5);
		mem_write16(t60, value5 >> 16);
		t61 = t60 - 4u;
		mem_write16(t61 + 2u, value4);
		mem_write16(t61, value4 >> 16);
		t62 = t61 - 4u;
		mem_write16(t62 + 2u, value3);
		mem_write16(t62, value3 >> 16);
		t63 = t62 - 4u;
		mem_write16(t63 + 2u, value2);
		mem_write16(t63, value2 >> 16);
		t64 = t63 - 4u;
		mem_write16(t64 + 2u, value1);
		mem_write16(t64, value1 >> 16);
		destination = t64;
		t65 = count - 1u;
		count = t65;
	} while (t65 != 0xFFFFu);
}

/* Unused: Fills a buffer with a repeating pair of zero words. */
void unreached_001238(uint16_t count, uint32_t destination)
{
	uint32_t first_value = 0, second_value = 0;

	first_value = 0u;
	second_value = 0u;
	fill_interleaved_word_pairs(count, first_value, second_value, destination);
}

/* Fills a buffer with the same pair of 32-bit values written as interleaved byte quads, repeating for
   the given count. */
void fill_interleaved_word_pairs(uint16_t count, uint32_t first_value, uint32_t second_value, uint32_t destination)
{
	uint16_t t1 = 0;

	do
	{
		io_write8(destination - 8u, first_value >> 24);
		io_write8(destination - 6u, first_value >> 16);
		io_write8(destination - 4u, first_value >> 8);
		io_write8(destination - 2u, first_value);
		io_write8(destination - 7u, second_value >> 24);
		io_write8(destination - 5u, second_value >> 16);
		io_write8(destination - 3u, second_value >> 8);
		io_write8(destination - 1u, second_value);
		io_write8(destination - 0x10u, first_value >> 24);
		io_write8(destination - 0xEu, first_value >> 16);
		io_write8(destination - 0xCu, first_value >> 8);
		io_write8(destination - 0xAu, first_value);
		io_write8(destination - 0xFu, second_value >> 24);
		io_write8(destination - 0xDu, second_value >> 16);
		io_write8(destination - 0xBu, second_value >> 8);
		io_write8(destination - 9u, second_value);
		io_write8(destination - 0x18u, first_value >> 24);
		io_write8(destination - 0x16u, first_value >> 16);
		io_write8(destination - 0x14u, first_value >> 8);
		io_write8(destination - 0x12u, first_value);
		io_write8(destination - 0x17u, second_value >> 24);
		io_write8(destination - 0x15u, second_value >> 16);
		io_write8(destination - 0x13u, second_value >> 8);
		io_write8(destination - 0x11u, second_value);
		io_write8(destination - 0x20u, first_value >> 24);
		io_write8(destination - 0x1Eu, first_value >> 16);
		io_write8(destination - 0x1Cu, first_value >> 8);
		io_write8(destination - 0x1Au, first_value);
		io_write8(destination - 0x1Fu, second_value >> 24);
		io_write8(destination - 0x1Du, second_value >> 16);
		io_write8(destination - 0x1Bu, second_value >> 8);
		io_write8(destination - 0x19u, second_value);
		io_write8(destination - 0x28u, first_value >> 24);
		io_write8(destination - 0x26u, first_value >> 16);
		io_write8(destination - 0x24u, first_value >> 8);
		io_write8(destination - 0x22u, first_value);
		io_write8(destination - 0x27u, second_value >> 24);
		io_write8(destination - 0x25u, second_value >> 16);
		io_write8(destination - 0x23u, second_value >> 8);
		io_write8(destination - 0x21u, second_value);
		io_write8(destination - 0x30u, first_value >> 24);
		io_write8(destination - 0x2Eu, first_value >> 16);
		io_write8(destination - 0x2Cu, first_value >> 8);
		io_write8(destination - 0x2Au, first_value);
		io_write8(destination - 0x2Fu, second_value >> 24);
		io_write8(destination - 0x2Du, second_value >> 16);
		io_write8(destination - 0x2Bu, second_value >> 8);
		io_write8(destination - 0x29u, second_value);
		io_write8(destination - 0x38u, first_value >> 24);
		io_write8(destination - 0x36u, first_value >> 16);
		io_write8(destination - 0x34u, first_value >> 8);
		io_write8(destination - 0x32u, first_value);
		io_write8(destination - 0x37u, second_value >> 24);
		io_write8(destination - 0x35u, second_value >> 16);
		io_write8(destination - 0x33u, second_value >> 8);
		io_write8(destination - 0x31u, second_value);
		io_write8(destination - 0x40u, first_value >> 24);
		io_write8(destination - 0x3Eu, first_value >> 16);
		io_write8(destination - 0x3Cu, first_value >> 8);
		io_write8(destination - 0x3Au, first_value);
		io_write8(destination - 0x3Fu, second_value >> 24);
		io_write8(destination - 0x3Du, second_value >> 16);
		io_write8(destination - 0x3Bu, second_value >> 8);
		io_write8(destination - 0x39u, second_value);
		io_write8(destination - 0x48u, first_value >> 24);
		io_write8(destination - 0x46u, first_value >> 16);
		io_write8(destination - 0x44u, first_value >> 8);
		io_write8(destination - 0x42u, first_value);
		io_write8(destination - 0x47u, second_value >> 24);
		io_write8(destination - 0x45u, second_value >> 16);
		io_write8(destination - 0x43u, second_value >> 8);
		io_write8(destination - 0x41u, second_value);
		io_write8(destination - 0x50u, first_value >> 24);
		io_write8(destination - 0x4Eu, first_value >> 16);
		io_write8(destination - 0x4Cu, first_value >> 8);
		io_write8(destination - 0x4Au, first_value);
		io_write8(destination - 0x4Fu, second_value >> 24);
		io_write8(destination - 0x4Du, second_value >> 16);
		io_write8(destination - 0x4Bu, second_value >> 8);
		io_write8(destination - 0x49u, second_value);
		io_write8(destination - 0x58u, first_value >> 24);
		io_write8(destination - 0x56u, first_value >> 16);
		io_write8(destination - 0x54u, first_value >> 8);
		io_write8(destination - 0x52u, first_value);
		io_write8(destination - 0x57u, second_value >> 24);
		io_write8(destination - 0x55u, second_value >> 16);
		io_write8(destination - 0x53u, second_value >> 8);
		io_write8(destination - 0x51u, second_value);
		io_write8(destination - 0x60u, first_value >> 24);
		io_write8(destination - 0x5Eu, first_value >> 16);
		io_write8(destination - 0x5Cu, first_value >> 8);
		io_write8(destination - 0x5Au, first_value);
		io_write8(destination - 0x5Fu, second_value >> 24);
		io_write8(destination - 0x5Du, second_value >> 16);
		io_write8(destination - 0x5Bu, second_value >> 8);
		io_write8(destination - 0x59u, second_value);
		io_write8(destination - 0x68u, first_value >> 24);
		io_write8(destination - 0x66u, first_value >> 16);
		io_write8(destination - 0x64u, first_value >> 8);
		io_write8(destination - 0x62u, first_value);
		io_write8(destination - 0x67u, second_value >> 24);
		io_write8(destination - 0x65u, second_value >> 16);
		io_write8(destination - 0x63u, second_value >> 8);
		io_write8(destination - 0x61u, second_value);
		io_write8(destination - 0x70u, first_value >> 24);
		io_write8(destination - 0x6Eu, first_value >> 16);
		io_write8(destination - 0x6Cu, first_value >> 8);
		io_write8(destination - 0x6Au, first_value);
		io_write8(destination - 0x6Fu, second_value >> 24);
		io_write8(destination - 0x6Du, second_value >> 16);
		io_write8(destination - 0x6Bu, second_value >> 8);
		io_write8(destination - 0x69u, second_value);
		io_write8(destination - 0x78u, first_value >> 24);
		io_write8(destination - 0x76u, first_value >> 16);
		io_write8(destination - 0x74u, first_value >> 8);
		io_write8(destination - 0x72u, first_value);
		io_write8(destination - 0x77u, second_value >> 24);
		io_write8(destination - 0x75u, second_value >> 16);
		io_write8(destination - 0x73u, second_value >> 8);
		io_write8(destination - 0x71u, second_value);
		io_write8(destination - 0x80u, first_value >> 24);
		io_write8(destination - 0x7Eu, first_value >> 16);
		io_write8(destination - 0x7Cu, first_value >> 8);
		io_write8(destination - 0x7Au, first_value);
		io_write8(destination - 0x7Fu, second_value >> 24);
		io_write8(destination - 0x7Du, second_value >> 16);
		io_write8(destination - 0x7Bu, second_value >> 8);
		io_write8(destination - 0x79u, second_value);
		io_write8(destination - 0x88u, first_value >> 24);
		io_write8(destination - 0x86u, first_value >> 16);
		io_write8(destination - 0x84u, first_value >> 8);
		io_write8(destination - 0x82u, first_value);
		io_write8(destination - 0x87u, second_value >> 24);
		io_write8(destination - 0x85u, second_value >> 16);
		io_write8(destination - 0x83u, second_value >> 8);
		io_write8(destination - 0x81u, second_value);
		io_write8(destination - 0x90u, first_value >> 24);
		io_write8(destination - 0x8Eu, first_value >> 16);
		io_write8(destination - 0x8Cu, first_value >> 8);
		io_write8(destination - 0x8Au, first_value);
		io_write8(destination - 0x8Fu, second_value >> 24);
		io_write8(destination - 0x8Du, second_value >> 16);
		io_write8(destination - 0x8Bu, second_value >> 8);
		io_write8(destination - 0x89u, second_value);
		io_write8(destination - 0x98u, first_value >> 24);
		io_write8(destination - 0x96u, first_value >> 16);
		io_write8(destination - 0x94u, first_value >> 8);
		io_write8(destination - 0x92u, first_value);
		io_write8(destination - 0x97u, second_value >> 24);
		io_write8(destination - 0x95u, second_value >> 16);
		io_write8(destination - 0x93u, second_value >> 8);
		io_write8(destination - 0x91u, second_value);
		io_write8(destination - 0xA0u, first_value >> 24);
		io_write8(destination - 0x9Eu, first_value >> 16);
		io_write8(destination - 0x9Cu, first_value >> 8);
		io_write8(destination - 0x9Au, first_value);
		io_write8(destination - 0x9Fu, second_value >> 24);
		io_write8(destination - 0x9Du, second_value >> 16);
		io_write8(destination - 0x9Bu, second_value >> 8);
		io_write8(destination - 0x99u, second_value);
		io_write8(destination - 0xA8u, first_value >> 24);
		io_write8(destination - 0xA6u, first_value >> 16);
		io_write8(destination - 0xA4u, first_value >> 8);
		io_write8(destination - 0xA2u, first_value);
		io_write8(destination - 0xA7u, second_value >> 24);
		io_write8(destination - 0xA5u, second_value >> 16);
		io_write8(destination - 0xA3u, second_value >> 8);
		io_write8(destination - 0xA1u, second_value);
		io_write8(destination - 0xB0u, first_value >> 24);
		io_write8(destination - 0xAEu, first_value >> 16);
		io_write8(destination - 0xACu, first_value >> 8);
		io_write8(destination - 0xAAu, first_value);
		io_write8(destination - 0xAFu, second_value >> 24);
		io_write8(destination - 0xADu, second_value >> 16);
		io_write8(destination - 0xABu, second_value >> 8);
		io_write8(destination - 0xA9u, second_value);
		io_write8(destination - 0xB8u, first_value >> 24);
		io_write8(destination - 0xB6u, first_value >> 16);
		io_write8(destination - 0xB4u, first_value >> 8);
		io_write8(destination - 0xB2u, first_value);
		io_write8(destination - 0xB7u, second_value >> 24);
		io_write8(destination - 0xB5u, second_value >> 16);
		io_write8(destination - 0xB3u, second_value >> 8);
		io_write8(destination - 0xB1u, second_value);
		io_write8(destination - 0xC0u, first_value >> 24);
		io_write8(destination - 0xBEu, first_value >> 16);
		io_write8(destination - 0xBCu, first_value >> 8);
		io_write8(destination - 0xBAu, first_value);
		io_write8(destination - 0xBFu, second_value >> 24);
		io_write8(destination - 0xBDu, second_value >> 16);
		io_write8(destination - 0xBBu, second_value >> 8);
		io_write8(destination - 0xB9u, second_value);
		io_write8(destination - 0xC8u, first_value >> 24);
		io_write8(destination - 0xC6u, first_value >> 16);
		io_write8(destination - 0xC4u, first_value >> 8);
		io_write8(destination - 0xC2u, first_value);
		io_write8(destination - 0xC7u, second_value >> 24);
		io_write8(destination - 0xC5u, second_value >> 16);
		io_write8(destination - 0xC3u, second_value >> 8);
		io_write8(destination - 0xC1u, second_value);
		io_write8(destination - 0xD0u, first_value >> 24);
		io_write8(destination - 0xCEu, first_value >> 16);
		io_write8(destination - 0xCCu, first_value >> 8);
		io_write8(destination - 0xCAu, first_value);
		io_write8(destination - 0xCFu, second_value >> 24);
		io_write8(destination - 0xCDu, second_value >> 16);
		io_write8(destination - 0xCBu, second_value >> 8);
		io_write8(destination - 0xC9u, second_value);
		io_write8(destination - 0xD8u, first_value >> 24);
		io_write8(destination - 0xD6u, first_value >> 16);
		io_write8(destination - 0xD4u, first_value >> 8);
		io_write8(destination - 0xD2u, first_value);
		io_write8(destination - 0xD7u, second_value >> 24);
		io_write8(destination - 0xD5u, second_value >> 16);
		io_write8(destination - 0xD3u, second_value >> 8);
		io_write8(destination - 0xD1u, second_value);
		io_write8(destination - 0xE0u, first_value >> 24);
		io_write8(destination - 0xDEu, first_value >> 16);
		io_write8(destination - 0xDCu, first_value >> 8);
		io_write8(destination - 0xDAu, first_value);
		io_write8(destination - 0xDFu, second_value >> 24);
		io_write8(destination - 0xDDu, second_value >> 16);
		io_write8(destination - 0xDBu, second_value >> 8);
		io_write8(destination - 0xD9u, second_value);
		io_write8(destination - 0xE8u, first_value >> 24);
		io_write8(destination - 0xE6u, first_value >> 16);
		io_write8(destination - 0xE4u, first_value >> 8);
		io_write8(destination - 0xE2u, first_value);
		io_write8(destination - 0xE7u, second_value >> 24);
		io_write8(destination - 0xE5u, second_value >> 16);
		io_write8(destination - 0xE3u, second_value >> 8);
		io_write8(destination - 0xE1u, second_value);
		io_write8(destination - 0xF0u, first_value >> 24);
		io_write8(destination - 0xEEu, first_value >> 16);
		io_write8(destination - 0xECu, first_value >> 8);
		io_write8(destination - 0xEAu, first_value);
		io_write8(destination - 0xEFu, second_value >> 24);
		io_write8(destination - 0xEDu, second_value >> 16);
		io_write8(destination - 0xEBu, second_value >> 8);
		io_write8(destination - 0xE9u, second_value);
		io_write8(destination - 0xF8u, first_value >> 24);
		io_write8(destination - 0xF6u, first_value >> 16);
		io_write8(destination - 0xF4u, first_value >> 8);
		io_write8(destination - 0xF2u, first_value);
		io_write8(destination - 0xF7u, second_value >> 24);
		io_write8(destination - 0xF5u, second_value >> 16);
		io_write8(destination - 0xF3u, second_value >> 8);
		io_write8(destination - 0xF1u, second_value);
		io_write8(destination - 0x100u, first_value >> 24);
		io_write8(destination - 0xFEu, first_value >> 16);
		io_write8(destination - 0xFCu, first_value >> 8);
		io_write8(destination - 0xFAu, first_value);
		io_write8(destination - 0xFFu, second_value >> 24);
		io_write8(destination - 0xFDu, second_value >> 16);
		io_write8(destination - 0xFBu, second_value >> 8);
		io_write8(destination - 0xF9u, second_value);
		destination -= 0x100u;
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
}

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

/* Saves the status register, raises the supervisor bit and sets the interrupt mask to level 6, then
   restores the caller's mask and re-enables interrupts. */
void set_interrupt_mask_six(void)
{
	uint16_t caller_status = 0;

	caller_status = read_status();
	write_status(STATUS_SUPERVISOR | STATUS_MASK(6u));
	take_interrupts();
	caller_status |= STATUS_MASK(6u);
	write_status(caller_status);
	take_interrupts();
}

/* Saves the status register, raises the supervisor bit and clears the interrupt mask to level 0, then
   restores the caller's mask and re-enables interrupts. */
void set_interrupt_mask_zero(void)
{
	uint16_t caller_status = 0;

	caller_status = read_status();
	write_status(STATUS_SUPERVISOR | STATUS_MASK(0u));
	take_interrupts();
	caller_status &= ~STATUS_MASK(7u);
	write_status(caller_status);
	take_interrupts();
}

/* Enters supervisor mode, enables interrupts, clears the tile RAM display control, and runs the display
   setup routine. */
void reset_and_setup_display_a(uint32_t *p_out_d0, uint32_t *p_buffer)
{
	uint32_t ignored = 0;

	write_status(STATUS_SUPERVISOR | STATUS_MASK(6u));
	take_interrupts();
	io_write8(TILES_603A00, 0u);
	run_full_hardware_test(p_out_d0, p_buffer, &ignored);
}

/* Enters supervisor mode, enables interrupts, clears the tile RAM display control, and runs the
   alternate display setup routine. */
void reset_and_setup_display_b(uint32_t *p_out_d0, uint32_t *p_buffer)
{
	uint32_t ignored = 0;

	write_status(STATUS_SUPERVISOR | STATUS_MASK(6u));
	take_interrupts();
	io_write8(TILES_603A00, 0u);
	init_game_and_run_display_loop(p_out_d0, p_buffer, &ignored);
}

/* Spins in an endless loop, never returning, as a final halt or trap. */
void halt_forever(void)
{
	for (;;)
	{
	}
}

/* Unused: Fills a block of tile RAM rows with a two-byte pattern of zero and the given byte, stepping by
   a fixed stride. */
void unreached_001ed8(uint8_t pattern_byte)
{
	uint16_t count = 0;
	uint32_t a0 = 0;
	uint16_t t1 = 0;

	a0 = TILE_RAM + 0x11Au;
	count = 0x1Bu;
	do
	{
		io_write8(a0, 0u);
		io_write8(a0 + 1u, pattern_byte);
		a0 += 0x80u;
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
}

/* Runs one main game frame: clears a tile flag, processes wave triggers, halts and restores the CPU,
   reads inputs, updates video layers, waits for the watchdog, then dispatches the current game mode. */
void run_main_frame_loop(void)
{
	uint8_t command = 0, sixth_input_value = 0;
	uint32_t d0 = 0, d1 = 0, d2 = 0, d3 = 0, d4 = 0, d6 = 0;
	uint32_t saved_r50 = 0, saved_r49 = 0, stack = 0, stack_28 = 0, stack_2C = 0, stack_30 = 0, stack_34 = 0, stack_38 = 0, stack_3C = 0;
	uint8_t t1 = 0;

	stack_3C = (r64 & 0xFFu) | (r65 & 0xFF00u) | (r66 & ~0xFFFFu);
	stack_38 = (r67 & 0xFFFFu) | (r69 & ~0xFFFFu);
	stack_34 = (r70 & 0xFFFFu) | (r72 & ~0xFFFFu);
	stack_30 = (r73 & 0xFFu) | (r74 & 0xFF00u) | (r75 & ~0xFFFFu);
	stack_2C = (r76 & 0xFFFFu) | (r78 & ~0xFFFFu);
	stack_28 = (r79 & 0xFFu) | (r80 & ~0xFFu);
	stack = (r82 & 0xFFu) | (r83 & 0xFF00u) | (r84 & ~0xFFFFu);
	saved_r49 = r49;
	saved_r50 = r50;
	unk_1040A1 &= ~4u;
	io_write8(TILES_603A00, unk_1040A1);
	t1 = io_read8(IO_1C0401);
	shift_input_history();
	process_wave_triggers();
	halt_cpu();
	d0 = stack_3C;
	r67 = stack_38;
	r70 = stack_34;
	r74 = stack_30;
	r76 = stack_2C;
	r79 = stack_28;
	d6 = stack;
	r82 = d6;
	r84 = d6;
	r49 = saved_r49;
	r50 = saved_r50;
	unk_1040A1 |= 4u;
	io_write8(TILES_603A00, unk_1040A1);
	if (unk_10473E != 0u)
	{
		return_from_exception();
		return;
	}
	unk_10473E = 0xFFu;
	io_write8(SPRITE_CONTROL_5A000C, d0);
	write_status(STATUS_MASK(0u));
	r64 = d0;
	r65 = d0;
	take_interrupts();
	unk_104176++;
	command = (uint8_t)(r82 & 0xFFu);
	dequeue_sound_byte(command);
	d1 = r67 & 0xFFFFu;
	d2 = r70 & 0xFF00u;
	d3 = r74 & 0xFF00u;
	d4 = r76 & 0xFFFFu;
	sixth_input_value = (uint8_t)(r79 & 0xFFu);
	read_and_shift_inputs(sixth_input_value, &d0, &d1, &d2, &d3, &d4);
	r65 = d0;
	r67 = d1;
	r70 = d2 & 0xFF00u;
	r76 = (r76 & ~0xFFu) | (d4 & 0xFFu);
	update_video_layers();
	unk_104162 = 0u;
	do
	{
	} while ((io_read8(IO_1C0103) & 4u) != 0u);
	switch ((uint32_t)(int8_t)unk_104001)
	{
	case 0:
		dispatch_wave_state();
		break;
	case 1:
		dispatch_score_screen_state(d0, d1, d2, d3, d4);
		break;
	case 2:
		dispatch_stage_setup_state(d0, d1, d2, d3, d4);
		break;
	case 3:
		dispatch_wave_state_by_phase();
		break;
	}
	unk_10404C = 0u;
	unk_10473E = 0u;
}

/* Shifts the saved input port readings down a history chain, pushing the current inverted input port
   byte as the newest entry. */
void shift_input_history(void)
{
	unk_104043 = unk_104042;
	unk_104042 = unk_104041;
	unk_104041 = unk_104040;
	unk_104040 = ~io_read8(IO_1C0101);
}

/* Reads the input ports (joysticks, buttons, dip switches), saves them into shift-history chains, and
   passes the six values through sign-extended back to the caller. */
void read_and_shift_inputs(uint8_t sixth_input_value, uint32_t *p_first_input_value, uint32_t *p_second_input_value, uint32_t *p_third_input_value, uint32_t *p_fourth_input_value, uint32_t *p_fifth_input_value)
{
	uint16_t first_input_value = (uint16_t)*p_first_input_value;
	uint16_t second_input_value = (uint16_t)*p_second_input_value;
	uint16_t third_input_value = (uint16_t)*p_third_input_value;
	uint16_t fourth_input_value = (uint16_t)*p_fourth_input_value;
	uint16_t fifth_input_value = (uint16_t)*p_fifth_input_value;
	uint8_t d1 = 0, d2 = 0;
	uint32_t d0 = 0, d1_2 = 0, d2_2 = 0, d3 = 0, d4 = 0;
	uint16_t stack = 0, stack_4 = 0, stack_6 = 0, stack_8 = 0, stack_A = 0, stack_C = 0;

	unk_104057 = unk_104056;
	unk_104056 = unk_104055;
	unk_104055 = unk_104054;
	unk_104073 = unk_104072;
	unk_104072 = unk_104071;
	unk_104071 = unk_104070;
	unk_104064 = unk_104060;
	unk_104060 = (((uint32_t)unk_10405C << 24u) | ((uint32_t)unk_10405D << 16u) | ((uint32_t)unk_10405E << 8u) | unk_10405F);
	unk_10405C = unk_104058;
	unk_10405D = unk_104059;
	unk_10405E = unk_10405A;
	unk_10405F = unk_10405B;
	stack_C = first_input_value;
	stack_A = second_input_value;
	stack_8 = third_input_value;
	stack_6 = fourth_input_value;
	stack_4 = fifth_input_value;
	stack = sixth_input_value;
	unk_104054 = ~io_read8(IO_1C0101);
	d1 = (uint8_t)~io_read8(IO_1C0001);
	unk_104058 = d1;
	d2 = (uint8_t)~io_read8(IO_1C0003);
	unk_104059 = d2;
	unk_104194 += d1 + d2;
	unk_10405A = ~io_read8(IO_1C0005);
	unk_10405B = ~io_read8(IO_1C0007);
	unk_104070 = ~io_read8(IO_1C0103);
	d0 = (int16_t)stack_C;
	d1_2 = (int16_t)stack_A;
	d2_2 = (int16_t)stack_8;
	d3 = (int16_t)stack_6;
	d4 = (int16_t)stack_4;
	r76 = d4;
	r79 = (int16_t)stack;
	*p_first_input_value = d0;
	*p_second_input_value = d1_2;
	*p_third_input_value = d2_2;
	*p_fourth_input_value = d3;
	*p_fifth_input_value = d4;
}

/* Writes scroll and layer registers for both K052109 planes, uploading sprite pattern data when the
   alternate mode flag is set. */
void update_video_layers(void)
{
	uint32_t dest_sprite_ram = 0, first_source_table = 0, second_source_table = 0, third_source_table = 0;

	if ((unk_106118 & 4u) == 0u)
	{
		io_write8(TILES_603402, unk_1040C8);
		io_write8(TILES_603400, unk_1040C9);
	}
	else
	{
		dest_sprite_ram = TILES_603400;
		third_source_table = unk_1040C8_ADDRESS;
		first_source_table = unk_106132_ADDRESS;
		second_source_table = unk_10616C_ADDRESS;
		upload_sprite_pattern_data(dest_sprite_ram, third_source_table, first_source_table, second_source_table);
		unk_10613A = unk_106136;
		unk_106174 = unk_106170;
		unk_106136 = unk_106132;
		unk_106170 = unk_10616C;
	}
	unk_104080 = unk_1040E0;
	unk_1040E0 = AT32(unk_1040C8, -3);
	io_write8(TILES_603018, (uint8_t)(unk_1040CC >> 16u));
	unk_104084 = unk_1040E4;
	unk_1040E4 = unk_1040CC;
	if ((unk_106119 & 4u) == 0u)
	{
		io_write8(TILES_603403, (uint8_t)(unk_1040D0 >> 24u));
		io_write8(TILES_603401, (uint8_t)(unk_1040D0 >> 16u));
	}
	else
	{
		dest_sprite_ram = TILES_603401;
		third_source_table = unk_1040D0_ADDRESS;
		first_source_table = unk_10613E_ADDRESS;
		second_source_table = unk_106178_ADDRESS;
		upload_sprite_pattern_data(dest_sprite_ram, third_source_table, first_source_table, second_source_table);
		unk_106146 = unk_106142;
		unk_106180 = unk_10617C;
		unk_106142 = unk_10613E;
		unk_10617C = unk_106178;
	}
	unk_104088 = unk_1040E8;
	unk_1040E8 = unk_1040D0;
	io_write8(TILES_603019, (uint8_t)(unk_1040D4 >> 16u));
	unk_10408C = unk_1040EC;
	unk_1040EC = unk_1040D4;
	unk_104090 = unk_1040F0;
	unk_1040F0 = unk_1040D8;
	unk_104094 = unk_1040F4;
	unk_1040F4 = unk_1040DC;
}

/* Writes sprite pattern data from three source tables into the K053245 sprite RAM in a repeating
   two-byte-per-line format. */
void upload_sprite_pattern_data(uint32_t dest_sprite_ram, uint32_t third_source_table, uint32_t first_source_table, uint32_t second_source_table)
{
	uint16_t count = 0, count_2 = 0;
	uint8_t t1 = 0, t3 = 0;
	uint16_t t2 = 0, t4 = 0, t5 = 0;

	count = 0x1Fu;
	r84 = 0u;
	count_2 = unk_106121;
	do
	{
		io_write8(dest_sprite_ram + 2u, mem_read8(first_source_table));
		io_write8(dest_sprite_ram, mem_read8(first_source_table + 1u));
		t1 = count - 1u;
		count = t1;
		dest_sprite_ram += 0x20u;
		if ((int8_t)t1 < 0)
			return;
		t2 = count_2 - 1u;
		count_2 = t2;
	} while (t2 != 0xFFFFu);
	r84 = 0u;
	count_2 = unk_106163;
	do
	{
		io_write8(dest_sprite_ram + 2u, mem_read8(second_source_table));
		io_write8(dest_sprite_ram, mem_read8(second_source_table + 1u));
		t3 = count - 1u;
		count = t3;
		dest_sprite_ram += 0x20u;
		if ((int8_t)t3 < 0)
			return;
		t4 = count_2 - 1u;
		count_2 = t4;
	} while (t4 != 0xFFFFu);
	do
	{
		io_write8(dest_sprite_ram + 2u, mem_read8(third_source_table));
		io_write8(dest_sprite_ram, mem_read8(third_source_table + 1u));
		t5 = count - 1u;
		count = t5;
		dest_sprite_ram += 0x20u;
	} while (t5 != 0xFFFFu);
}

/* Dispatches the current wave state through start_wave_playback, advance_wave_step_when_idle, or
   update_player_countdown, then resets the wave on start. */
void dispatch_wave_state(void)
{
	switch ((uint32_t)(int8_t)(uint8_t)unk_104002)
	{
	case 0:
		start_wave_playback();
		break;
	case 1:
		advance_wave_step_when_idle();
		break;
	case 2:
		update_player_countdown();
		break;
	}
	reset_wave_on_start();
}

/* Resets the scroll and wave state, sends the sound command for the wave, and writes the first wave
   value into the buffer. */
void start_wave_playback(void)
{
	uint8_t value = 0;
	uint16_t value_2 = 0;

	unk_1040A4 = 0u;
	io_write8(TILES_603E00, 0u);
	io_write8(TILES_603B00, 0u);
	set_scroll_direction();
	unk_10418C = 0u;
	value = 0xFAu;
	if (unk_104394 != 0u)
		value = 0xFBu;
	enqueue_sound_byte(value);
	unk_104164 = 1u;
	unk_104002 = (unk_104002 & 0xFF00u) | ((uint8_t)unk_104002 + 1u & 0xFFu);
	unk_104136++;
	value_2 = 1u;
	advance_wave_buffer(value_2);
}

/* Advances the wave step counter when the wave playback counter is zero, and sets the ready flag. */
void advance_wave_step_when_idle(void)
{
	if (unk_104136 == 0u)
	{
		set_flag_one();
		unk_104002 = (unk_104002 & 0xFF00u) | ((uint8_t)unk_104002 + 1u & 0xFFu);
	}
}

/* Sets a single-byte work-RAM flag to one, marking a state or condition for later use. */
void set_flag_one(void)
{
	unk_104004 = 1u;
}

/* Decrements the player countdown; when it reaches one, or the game is not waiting, or a scroll
   condition holds, it advances the frame counter and clears the low byte of the state word. */
void update_player_countdown(void)
{
	uint8_t t1 = 0;

	t1 = unk_104004;
	unk_104004 = t1 - 1u;
	if (t1 == 1u || unk_10404C != 0u || (((unk_104058 | unk_104059 | unk_10405A | unk_10405B) & 0x30u) != 0u && unk_104380 != 0u))
	{
		unk_104001++;
		unk_104002 &= 0xFF00u;
		return;
	}
}

/* Sets the scroll direction and flips the sprite display mode, toggling between normal and reversed scan
   order for the background and sprite layers. */
void set_scroll_direction(void)
{
	uint8_t d6 = 0, d7 = 0;

	d7 = unk_1040A7 & ~1u;
	d6 = unk_1040AC & ~3u;
	io_write8(0x5A0000u, 3u);
	io_write8(SPRITE_CONTROL_5A0001, 0xA3u);
	io_write8(SPRITE_CONTROL_5A0004, 2u);
	io_write8(SPRITE_CONTROL_5A0005, 0xF9u);
	if (unk_10439E != 0u)
	{
		d7 ^= 1u;
		d6 ^= 3u;
		io_write8(0x5A0000u, 0u);
		io_write8(SPRITE_CONTROL_5A0001, 0x5Du);
		io_write8(SPRITE_CONTROL_5A0004, 3u);
		io_write8(SPRITE_CONTROL_5A0005, 0xF9u);
	}
	unk_1040A7 = d7;
	io_write8(TILES_603D00, d7);
	unk_1040AC = d6;
	io_write8(SPRITE_CONTROL_5A0009, d6);
}

/* Dispatches the score-screen state machine, processes player wave input, and advances to the next
   screen state when the transition flag is set. */
void dispatch_score_screen_state(uint32_t input_byte, uint32_t input_word, uint32_t input_word_high, uint32_t input_word_mid, uint32_t input_word_low)
{
	uint8_t sound_byte = 0;

	switch ((uint32_t)(int8_t)(uint8_t)unk_104002)
	{
	case 0:
		reset_score_display();
		break;
	case 1:
		dispatch_wave_display_step();
		break;
	case 2:
		advance_score_display_counter();
		break;
	case 3:
		reset_score_state_if_needed();
		break;
	case 4:
		dispatch_wave_screen_state();
		break;
	case 5:
		dispatch_wave_main_state(input_byte, input_word, input_word_high, input_word_mid, input_word_low);
		break;
	case 6:
		tick_score_display_subcounter();
		break;
	case 7:
		run_score_state_machine();
		break;
	case 8:
		run_wave_progress_phase();
		break;
	case 9:
		run_wave_state();
		break;
	}
	process_wave_player_input();
	if (unk_1041E0 != 0u)
	{
		sound_byte = 0u;
		queue_or_play_sound(sound_byte, 0u);
		unk_104002 &= 0xFF00u;
		unk_104005 = 0u;
		unk_104007 = 0u;
		unk_104009 = 0u;
		unk_104001++;
	}
	reset_wave_on_start();
}

/* Dispatches the wave state, clearing score and sound when the score flag is set. */
void run_wave_state(void)
{
	if (unk_10404C != 0u)
	{
		clear_score_and_sound();
		return;
	}
	switch ((uint32_t)(int8_t)unk_104005)
	{
	case 0:
		advance_display_sequence();
		return;
	case 1:
		restart_scroll_when_wave_idle();
		return;
	case 2:
		reset_player_countdown();
		return;
	}
}

/* Clears the display RAM, advances the display sequence counter, queues a wave buffer entry, and
   increments the display step counter. */
void advance_display_sequence(void)
{
	uint16_t value = 0;

	clear_all_display_ram();
	unk_104136++;
	value = 7u;
	advance_wave_buffer(value);
	unk_104005++;
}

/* Reinitialises the scroll state and advances the wave step counter when the wave playback counter is
   zero. */
void restart_scroll_when_wave_idle(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	if (unk_104136 == 0u)
	{
		init_scroll_state(&ignored, &ignored_2);
		set_flag_one();
		unk_104005++;
	}
}

/* Decrements the player countdown and when it reaches one, clears the low byte of the state word and
   zeroes all four player position fields. */
void reset_player_countdown(void)
{
	uint8_t t1 = 0;

	t1 = unk_104004;
	unk_104004 = t1 - 1u;
	if (t1 == 1u)
	{
		unk_104002 &= 0xFF00u;
		unk_104005 = 0u;
		unk_104007 = 0u;
		unk_104009 = 0u;
		unk_10400B = 0u;
	}
}

/* Resets the scroll tile pointers to the base address, zeroes the scroll offsets and tile map layer
   registers, and clears the scroll state variables. */
void init_scroll_state(uint32_t *p_scroll_index, uint32_t *p_map_index)
{
	io_write8(TILES_603900, 0u);
	AT32(unk_1040C8, -3) = 0x60000u;
	unk_1040D8 = 0x60000u;
	unk_1040CC = 0u;
	unk_1040DC = 0u;
	unk_1040D0 = 0x60000u;
	unk_1040D4 = 0u;
	unk_1040E0 = 0x60000u;
	unk_1040F0 = 0x60000u;
	unk_1040E4 = 0u;
	unk_1040F4 = 0u;
	unk_1040E8 = 0x60000u;
	unk_1040EC = 0u;
	unk_104080 = 0x60000u;
	unk_104090 = 0x60000u;
	unk_104084 = 0u;
	unk_104094 = 0u;
	unk_104088 = 0x60000u;
	unk_10408C = 0u;
	unk_1040F8 = 0u;
	unk_1040FC = 0u;
	unk_104100 = 0u;
	unk_104104 = 0u;
	unk_104108 = 0u;
	unk_10410C = 0u;
	unk_104110 = 0u;
	unk_104112 = 0u;
	unk_104114 = 0u;
	unk_104116 = 0u;
	unk_104118 = 0u;
	unk_10411A = 0u;
	io_write8(TILES_603400, 6u);
	*p_scroll_index = 0u;
	io_write8(TILES_603402, 0u);
	io_write8(TILES_603018, 0u);
	io_write8(TILES_603401, 6u);
	*p_map_index = 0u;
	io_write8(TILES_603403, 0u);
	r74 = 0u;
	io_write8(TILES_603019, 0u);
}

/* Empty function body; does nothing. */
void skip_score_screen_step(void)
{
}

/* Empty function body; does nothing. */
void skip_main_loop_step(void)
{
}

/* Stops the main game loop. */
void stop_main_loop(void)
{
}

/* Stops the CPU from executing further instructions. */
void halt_cpu(void)
{
}

/* Disables interrupt handling on the CPU. */
void disable_interrupts(void)
{
}

/* Resets the processor to its initial state. */
void reset_processor(void)
{
}

/* Jumps the program counter to the boot address. */
void jump_to_boot(void)
{
}

/* Enters the monitor mode for debugging. */
void enter_monitor_mode(void)
{
}

/* Does nothing; left as an empty stub in the wave state code. */
void reset_wave_state(void)
{
}

/* Dispatches the stage-setup state machine covering stage initialization, player joins, bonus phase, and
   wave display, then resets the wave on start. */
void dispatch_stage_setup_state(uint32_t input_byte, uint32_t input_word, uint32_t input_word_high, uint32_t input_word_mid, uint32_t input_word_low)
{
	switch ((uint32_t)(int8_t)unk_104005)
	{
	case 0:
		dispatch_stage_init_state();
		break;
	case 1:
		reset_player_join_state();
		break;
	case 2:
		dispatch_bonus_phase();
		break;
	case 3:
		process_wave_init_sequence();
		break;
	case 4:
		run_main_game_loop(input_word_high, input_word_mid, input_word_low);
		break;
	case 5:
		update_bounty_screen_state(input_byte, input_word, input_word_high, input_word_mid, input_word_low);
		break;
	case 6:
		begin_wave_display();
		break;
	case 7:
		dispatch_wave_main_phase();
		break;
	case 8:
		run_bonus_stage_phase_dispatch();
		break;
	}
	reset_wave_on_start();
}

/* Resets the wave state to zero when the start flag is set and the state is not already reset. */
void reset_wave_on_start(void)
{
	if ((unk_104070 & 0x80u) != 0u && unk_104001 != 3u)
	{
		unk_104001 = 3u;
		unk_104002 = 0u;
		unk_104004 = 0u;
		unk_104005 = 0u;
		unk_104006 = 0u;
		unk_104007 = 0u;
		unk_104008 = 0u;
		unk_104009 = 0u;
		unk_10400A = 0u;
		unk_10400B = 0u;
		unk_10400C = 0u;
		unk_10400D = 0u;
		unk_10400E = 0u;
		unk_10400F = 0u;
	}
}

/* Dispatches the current wave state to either the plain command dispatch or the masked dispatch,
   depending on the phase byte. */
void dispatch_wave_state_by_phase(void)
{
	switch ((uint8_t)unk_104002)
	{
	case 0:
		dispatch_wave_state_command();
		return;
	case 1:
		dispatch_wave_state_with_mask();
		return;
	}
}

/* Writes a value into the wave buffer at the current pointer and advances the pointer, wrapping to the
   buffer start. */
void advance_wave_buffer(uint16_t value)
{
	uint32_t a6 = 0;

	a6 = unk_104010;
	mem_write16(a6, value);
	a6 += 2u;
	if (a6 > 0x1046FFu)
		a6 = 0x104540u;
	unk_104010 = a6;
}

/* Reads sixteen-bit values from the table at the given address and writes each into the wave buffer
   until it hits the end sentinel. */
void load_wave_from_table(uint32_t wave_table)
{
	uint16_t d7 = 0;

	for (;;)
	{
		d7 = mem_read16(wave_table);
		wave_table += 2u;
		if (d7 == 0xFFFFu)
			break;
		advance_wave_buffer(d7);
	}
}

/* Unused: Clears the wave state flag and the wave buffer start, then returns from exception. */
void unreached_002690(void)
{
	unk_104000 = 0u;
	unk_1041B0 = 0u;
	return_from_exception();
}

/* Updates wave timers, syncs the trigger byte to the hardware, checks enemy wave triggers, then
   processes up to four wave steps and four score counters based on the active trigger flags. */
void process_wave_triggers(void)
{
	uint8_t counter_index = 0, d0 = 0, wave_index = 0;
	uint32_t accumulator_a = 0, accumulator_b = 0, score_pointer = 0, step_counter = 0, timer_record = 0, unused = 0, value_pointer = 0;

	timer_record = unk_104034_ADDRESS;
	update_wave_timer(timer_record);
	d0 = unk_1040A0 & ~1u;
	if (unk_104034 != 0u)
		d0 |= 1u;
	unk_1040A0 = d0;
	io_write8(IO_1C0301, d0);
	timer_record = unk_104037_ADDRESS;
	update_wave_timer(timer_record);
	d0 = unk_1040A0 & ~2u;
	if (unk_104037 != 0u)
		d0 |= 2u;
	unk_1040A0 = d0;
	io_write8(IO_1C0301, d0);
	check_enemy_wave_trigger();
	if ((unk_10404E & 1u) != 0u)
	{
		step_counter = 0x104020u;
		unused = unk_104034_ADDRESS;
		accumulator_a = unk_104044_ADDRESS;
		accumulator_b = unk_104200_ADDRESS;
		wave_index = 0u;
		update_wave_step(wave_index, step_counter, unused, accumulator_a, accumulator_b);
	}
	if ((unk_10404E & 2u) != 0u)
	{
		step_counter = 0x104025u;
		unused = unk_104034_ADDRESS;
		accumulator_a = unk_104046_ADDRESS;
		accumulator_b = unk_104240_ADDRESS;
		wave_index = 1u;
		update_wave_step(wave_index, step_counter, unused, accumulator_a, accumulator_b);
	}
	if ((unk_10404E & 4u) != 0u)
	{
		step_counter = 0x10402Au;
		unused = unk_104034_ADDRESS;
		accumulator_a = unk_104048_ADDRESS;
		accumulator_b = unk_104280_ADDRESS;
		wave_index = 2u;
		update_wave_step(wave_index, step_counter, unused, accumulator_a, accumulator_b);
	}
	if ((unk_10404E & 8u) != 0u)
	{
		step_counter = 0x10402Fu;
		unused = unk_104034_ADDRESS;
		accumulator_a = unk_10404A_ADDRESS;
		accumulator_b = unk_1042C0_ADDRESS;
		wave_index = 3u;
		update_wave_step(wave_index, step_counter, unused, accumulator_a, accumulator_b);
	}
	if ((unk_10404E & 0x10u) != 0u)
	{
		score_pointer = unk_104044_ADDRESS;
		value_pointer = unk_104200_ADDRESS;
		counter_index = 0u;
		advance_score_counter(counter_index, score_pointer, value_pointer);
	}
	if ((unk_10404E & 0x20u) != 0u)
	{
		score_pointer = unk_104046_ADDRESS;
		value_pointer = unk_104240_ADDRESS;
		counter_index = 1u;
		advance_score_counter(counter_index, score_pointer, value_pointer);
	}
	if ((unk_10404E & 0x40u) != 0u)
	{
		score_pointer = unk_104048_ADDRESS;
		value_pointer = unk_104280_ADDRESS;
		counter_index = 2u;
		advance_score_counter(counter_index, score_pointer, value_pointer);
	}
	if ((unk_10404E & 0x80u) != 0u)
	{
		score_pointer = unk_10404A_ADDRESS;
		value_pointer = unk_1042C0_ADDRESS;
		counter_index = 3u;
		advance_score_counter(counter_index, score_pointer, value_pointer);
	}
}

/* Decrements a wave timer byte, resets it to a lower value when it expires and a counter is still
   positive, and clears the timer's active flag when it reaches a threshold. */
void update_wave_timer(uint32_t timer_record)
{
	uint8_t d0 = 0;
	uint8_t t1 = 0;

	t1 = mem_read8(timer_record + 2u);
	d0 = t1;
	if (t1 == 0u)
	{
		if (mem_read8(timer_record + 1u) != 0u)
		{
			mem_write8(timer_record + 1u, mem_read8(timer_record + 1u) - 1u);
			mem_write8(timer_record, 1u);
			mem_write8(timer_record + 2u, 0x3Cu);
		}
	}
	else
	{
		d0--;
		mem_write8(timer_record + 2u, d0);
		if (d0 == 0x1Eu)
			mem_write8(timer_record, 0u);
	}
}

/* Computes the combined trigger mask from the enemy states and sends a sound command when a trigger
   fires and the game is not in demo mode. */
void check_enemy_wave_trigger(void)
{
	uint8_t d0 = 0, value = 0;

	unk_10404E = 0u;
	if (unk_104001 != 3u)
	{
		d0 = ~(unk_104041 | unk_104042) & unk_104040;
		unk_10404E = d0;
		if (d0 != 0u && unk_104001 != 3u)
		{
			if (unk_10418C != 0u)
			{
				value = 1u;
				enqueue_sound_byte(value);
			}
			else
			{
				value = 1u;
				enqueue_sound_byte(value);
			}
		}
	}
}

/* Increments a wave step counter, and when it reaches the target adds a wave value (scaled or direct) to
   one of two accumulators, clamping at 255, then marks the wave as fired. */
void update_wave_step(uint8_t wave_index, uint32_t step_counter, uint32_t unused, uint32_t accumulator_a, uint32_t accumulator_b)
{
	uint32_t carry = 0;
	uint8_t d7 = 0;
	uint16_t d2 = 0, d3 = 0;
	uint8_t t1 = 0, t2 = 0;

	d2 = 1u;
	d3 = 2u;
	if (unk_104381 != 0u && (unk_10404F & shl32(1u, (int)(wave_index))) != 0u)
	{
		d2 = 3u;
		d3 = 4u;
	}
	unk_104035++;
	mem_write8(step_counter, mem_read8(step_counter) + 1u);
	if (mem_read8(step_counter) != mem_read8(step_counter + d2))
		return;
	if ((unk_10404D & shl32(1u, (int)(wave_index))) == 0u)
	{
		unk_10404C |= shl32(1u, (int)(wave_index));
		d7 = mem_read8(step_counter + d3);
		t1 = mem_read8(accumulator_a);
		carry = (uint8_t)(d7 + t1) < d7;
		d7 += t1;
		if (carry)
			d7 = 0xFFu;
		mem_write8(accumulator_a, d7);
	}
	else
	{
		d7 = (uint8_t)((uint32_t)unk_104390 * mem_read8(step_counter + d3));
		t2 = mem_read8(accumulator_b);
		carry = (uint8_t)(d7 + t2) < (uint8_t)d7;
		d7 += t2;
		if (carry)
			d7 = 0xFFu;
		mem_write8(accumulator_b, d7);
	}
	mem_write8(step_counter, 0u);
	unk_10404F |= shl32(1u, (int)(wave_index));
}

/* Increments a score digit at the given pointer, or adds a value from another pointer, depending on
   which flag bit is set for the counter index. */
void advance_score_counter(uint8_t counter_index, uint32_t score_pointer, uint32_t value_pointer)
{
	uint32_t carry = 0;
	uint8_t d7 = 0;
	uint8_t t1 = 0;

	if ((unk_10404D & shl32(1u, (int)(counter_index))) == 0u)
	{
		unk_10404C |= shl32(1u, (int)(counter_index));
		d7 = mem_read8(score_pointer);
		carry = (uint8_t)(d7 + 1u) < d7;
		d7++;
		if (carry)
			d7 = 0xFFu;
		mem_write8(score_pointer, d7);
	}
	else
	{
		d7 = unk_104390;
		t1 = mem_read8(value_pointer);
		carry = (uint8_t)(d7 + t1) < d7;
		d7 += t1;
		if (carry)
			d7 = 0xFFu;
		mem_write8(value_pointer, d7);
	}
	unk_10404F |= shl32(1u, (int)(counter_index));
}

/* Resets the score display counters to zero and advances the low byte of the main counter. */
void reset_score_display(void)
{
	unk_104002 = (unk_104002 & 0xFF00u) | ((uint8_t)unk_104002 + 1u & 0xFFu);
	unk_104005 = 0u;
	unk_104007 = 0u;
	unk_104009 = 0u;
}

/* Dispatches the wave display step, loading the stage data or advancing to the next wave sub-step. */
void dispatch_wave_display_step(void)
{
	switch ((uint32_t)(int8_t)unk_104005)
	{
	case 0:
		dispatch_display_state();
		return;
	case 1:
		load_stage_display_data();
		return;
	case 2:
		dispatch_wave_substep();
		return;
	}
}

/* Dispatches the display state to start the sequence or reset layer priority when the wave is idle. */
void dispatch_display_state(void)
{
	switch ((uint32_t)(int8_t)unk_104007)
	{
	case 0:
		start_sequence_if_idle();
		return;
	case 1:
		reset_layer_priority_on_wave_done();
		return;
	}
}

/* If the display sequence is not already running, clears the display RAM, advances the sequence, resets
   the wave counter, and plays sound command zero. */
void start_sequence_if_idle(void)
{
	uint8_t sound_byte = 0;
	uint16_t value = 0;

	if (unk_104136 != 0u)
		return;
	clear_all_display_ram();
	unk_104136++;
	value = 7u;
	advance_wave_buffer(value);
	unk_104007++;
	sound_byte = 0u;
	play_sound_if_enabled(sound_byte, 0u);
}

/* Resets the layer priorities, scroll state and step counters when the wave playback counter is zero, or
   advances the step counter if enemies are still active. */
void reset_layer_priority_on_wave_done(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	if (unk_104136 != 0u)
		return;
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x25u);
	io_write8(PRIORITY_5C070B, 0x26u);
	unk_1040A0 &= 0xFu;
	io_write8(IO_1C0301, unk_1040A0);
	init_scroll_state(&ignored, &ignored_2);
	set_scroll_direction();
	if ((unk_104044 | unk_104046 | unk_104048 | unk_10404A | unk_104380) == 0u)
	{
		unk_104002 = (unk_104002 & 0xFF00u) | ((uint8_t)unk_104002 + 1u & 0xFFu);
		unk_104005 = 0u;
		unk_104007 = 0u;
		return;
	}
	unk_104005++;
	unk_104007 = 0u;
}

/* Increments the display step, loads the stage palette from its record, builds the palette lookup table,
   clears sprite RAM, and loads the wave table into the wave buffer. */
void load_stage_display_data(void)
{
	uint32_t entry_list = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, record = 0, wave_table = 0;

	unk_104005++;
	unk_104007 = 0u;
	record = palette_record_00dbbc_ADDRESS;
	copy_palette_from_record(record, &ignored, &ignored_2, &ignored_3);
	entry_list = colour_cycles_010da4_ADDRESS;
	build_palette_lookup_table(entry_list);
	clear_sprite_ram_pattern();
	wave_table = queued_words_002c88_ADDRESS;
	load_wave_from_table(wave_table);
}

/* Dispatches the wave sub-step, writing wave sprites and loading the wave buffer or updating the score
   display timer. */
void dispatch_wave_substep(void)
{
	switch ((uint32_t)(int8_t)unk_104007)
	{
	case 0:
		write_wave_sprites_and_load();
		return;
	case 1:
		update_score_display_timer();
		return;
	}
}

/* Writes sprite table entries for each active wave slot into sprite RAM, loads the wave buffer from a
   table when no wave is queued, and resets the wave state. */
void write_wave_sprites_and_load(void)
{
	uint32_t dest_address = 0, source_table = 0, wave_table = 0;

	if ((unk_104044 | unk_104380) != 0u)
	{
		source_table = sprite_list_002b66_ADDRESS;
		dest_address = 0x180000u;
		write_sprite_table_entries(dest_address, source_table);
	}
	if ((unk_104046 | unk_104380) != 0u)
	{
		source_table = sprite_list_002b84_ADDRESS;
		dest_address = SPRITE_RAM + 0x100u;
		write_sprite_table_entries(dest_address, source_table);
	}
	if ((unk_104048 | unk_104380) != 0u)
	{
		source_table = sprite_list_002ba2_ADDRESS;
		dest_address = SPRITE_RAM + 0x200u;
		write_sprite_table_entries(dest_address, source_table);
	}
	if ((unk_10404A | unk_104380) != 0u)
	{
		source_table = sprite_list_002bc0_ADDRESS;
		dest_address = SPRITE_RAM + 0x300u;
		write_sprite_table_entries(dest_address, source_table);
	}
	if (unk_104160 == 0u)
	{
		wave_table = queued_words_002c94_ADDRESS;
		load_wave_from_table(wave_table);
	}
	unk_104004 = 0xEu;
	unk_104006 = 0u;
	unk_104007++;
}

/* Decrements a countdown timer when the display is active, otherwise processes the display list, fills
   sprite RAM with zeros, and advances the display page counter each time the timer expires. */
void update_score_display_timer(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t t1 = 0;

	if (unk_10404C != 0u)
	{
		unk_104007--;
		return;
	}
	process_display_list(0u);
	draw_third_score_digit_row(&ignored, &ignored_2, &ignored_3, &ignored_4);
	if ((unk_104176 & 0x3Fu) == 0u)
	{
		t1 = unk_104004;
		unk_104004 = t1 - 1u;
		if (t1 == 1u)
		{
			fill_sprite_ram_zeros();
			unk_104002 = (unk_104002 & 0xFF00u) | ((uint8_t)unk_104002 + 1u & 0xFFu);
			unk_104005 = 0u;
			unk_104007 = 0u;
		}
	}
}

/* Clears the score display fields, writes a masked value to the sound command register, and resets the
   main counter. */
void clear_score_and_sound(void)
{
	uint8_t d7 = 0;

	d7 = unk_1040A0 & 0x8Fu;
	unk_1040A0 = d7;
	io_write8(IO_1C0301, d7);
	unk_104005 = 0u;
	unk_104007 = 0u;
	unk_104009 = 0u;
	unk_10400B = 0u;
	unk_104002 = (unk_104002 & 0xFF00u) | 0x1u;
}

/* Increments the score display sub-counter when the score is active, or clears the score and sound when
   the score is being reset. */
void advance_score_display_counter(void)
{
	if (unk_10404C != 0u)
	{
		clear_score_and_sound();
		return;
	}
	unk_104002 = (unk_104002 & 0xFF00u) | ((uint8_t)unk_104002 + 1u & 0xFFu);
	unk_104005 = 0u;
	unk_104007 = 0u;
}

/* Checks the score-entry state: clears the score display and sound when the reset flag is set, otherwise
   resets the score state variables or dispatches the current state. */
void reset_score_state_if_needed(void)
{
	if (unk_10404C != 0u)
	{
		clear_score_and_sound();
		return;
	}
	if (unk_104161 == 0u)
	{
		switch ((uint32_t)(int8_t)unk_104005)
		{
		case 0:
			dispatch_score_state();
			break;
		}
		return;
	}
	unk_104002 = (unk_104002 & 0xFF00u) | 0x5u;
	unk_104005 = 0u;
	unk_104007 = 0u;
	unk_104009 = 0u;
	unk_10400B = 0u;
	unk_10400D = 0u;
	unk_10400F = 0u;
}

/* Dispatches the current score state from the state variable, then clears the score entry counters. */
void dispatch_score_state(void)
{
	switch ((uint32_t)(int8_t)unk_104007)
	{
	case 0:
		break;
	}
	dispatch_and_clear_scores();
}

/* Dispatches the current wave state, then clears the score entry counters when the score-entry flag is
   inactive. */
void dispatch_and_clear_scores(void)
{
	dispatch_wave_sequence();
	if (unk_106157 == 0u)
	{
		unk_104002 = (unk_104002 & 0xFF00u) | ((uint8_t)unk_104002 + 1u & 0xFFu);
		unk_104005 = 0u;
		unk_104007 = 0u;
		unk_104009 = 0u;
		unk_10400B = 0u;
		unk_10400D = 0u;
		unk_10400F = 0u;
	}
}

/* Dispatches the wave screen state, clearing score and sound when the score flag is set. */
void dispatch_wave_screen_state(void)
{
	if (unk_10404C != 0u)
	{
		clear_score_and_sound();
		return;
	}
	switch ((uint32_t)(int8_t)unk_104005)
	{
	case 0:
		reset_display_for_transition();
		break;
	case 1:
		init_display_if_idle();
		break;
	case 2:
		step_wave_animation();
		break;
	case 3:
		update_display_countdown();
		break;
	case 4:
		reset_score_scroll_state();
		break;
	}
}

/* Increments the display step and sequence counters, queues a wave buffer entry, and clears the display
   RAM for a scene transition. */
void reset_display_for_transition(void)
{
	uint16_t value = 0;

	unk_104005++;
	unk_104136++;
	value = 7u;
	advance_wave_buffer(value);
	clear_all_display_ram();
}

/* When the display sequence is idle, resets the scroll state and priority register, loads the stage
   palette, clears sprite RAM, and zeroes the display counters. */
void init_display_if_idle(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, record = 0;

	if (unk_104136 == 0u)
	{
		unk_1040A0 &= 0xFu;
		io_write8(IO_1C0301, unk_1040A0);
		init_scroll_state(&ignored, &ignored_2);
		record = palette_record_00dde0_ADDRESS;
		copy_palette_from_record(record, &ignored_3, &ignored_4, &ignored_5);
		clear_sprite_ram_pattern();
		unk_104005++;
		unk_104006 = 0u;
		unk_104007 = 0u;
	}
}

/* Steps the wave animation sequence by processing the display list and advancing through the sprite,
   star position, star scale and palette initialisation phases. */
void step_wave_animation(void)
{
	process_display_list(0u);
	if (unk_104160 != 0u)
	{
		unk_104004 = 1u;
		unk_104005++;
		return;
	}
	switch ((uint32_t)(int8_t)unk_104007)
	{
	case 0:
		load_wave_sprite_table();
		return;
	case 1:
		update_star_sprite_position();
		return;
	case 2:
		animate_star_scale();
		return;
	case 3:
		init_wave_palette_and_sprites();
		return;
	}
}

/* Processes the display list, decrements the countdown timer, and when it reaches one, advances the
   display sequence and clears the display RAM. */
void update_display_countdown(void)
{
	uint16_t value = 0;
	uint8_t t1 = 0;

	process_display_list(0u);
	t1 = unk_104004;
	unk_104004 = t1 - 1u;
	if (t1 != 1u)
		return;
	unk_104005++;
	unk_104136++;
	value = 7u;
	advance_wave_buffer(value);
	clear_all_display_ram();
}

/* Increments the score display sub-counter and resets the scroll state and counters when the scroll
   reset flag is not set. */
void reset_score_scroll_state(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	if (unk_104136 != 0u)
		return;
	unk_104002 = (unk_104002 & 0xFF00u) | ((uint8_t)unk_104002 + 1u & 0xFFu);
	unk_104005 = 0u;
	unk_104007 = 0u;
	unk_104009 = 0u;
	init_scroll_state(&ignored, &ignored_2);
}

/* Loads a sprite table into the sprite RAM buffer from a fixed list and increments the wave frame
   counter. */
void load_wave_sprite_table(void)
{
	uint32_t source_table = 0;

	source_table = sprite_list_002f2e_ADDRESS;
	load_sprite_table_to_buffer(source_table);
	unk_104007++;
}

/* Moves two star sprites apart horizontally by two pixels each frame, and advances a frame counter when
   one reaches its position. */
void update_star_sprite_position(void)
{
	io_write16(SPRITES_18000C, io_read16(SPRITES_18000C) - 2u);
	io_write16(SPRITES_18008C, io_read16(SPRITES_18008C) + 2u);
	if (io_read16(SPRITES_18000C) == 0x80u)
	{
		unk_104007++;
		unk_104006 = 0u;
	}
}

/* Animates two star sprites by scaling them from lookup tables based on a frame counter, advancing the
   counter each frame. */
void animate_star_scale(void)
{
	uint16_t d2 = 0, d3 = 0, d4 = 0, d5 = 0, d6 = 0, d7 = 0;

	d7 = (uint16_t)((uint32_t)unk_104006 << 1);
	d4 = scale_steps_003012[d7 / 2u];
	d2 = (uint16_t)(((int16_t)d4 * 0x40u) >> 5);
	d5 = scale_steps_003042[d7 / 2u];
	d3 = (uint16_t)(((int16_t)d5 * 0x35u) >> 5);
	io_write16(SPRITES_18000C, 0x100u - d2);
	io_write16(SPRITES_180008, 0xC5u - d3);
	io_write16(SPRITES_18008C, 0x100u + d2);
	io_write16(SPRITES_180088, 0xC5u - d3);
	d6 = (uint16_t)((uint32_t)d4 << 1);
	io_write16(SPRITES_180014, TABLE16(scale_table, (uint32_t)(int16_t)d6));
	io_write16(SPRITES_180094, TABLE16(scale_table, (uint32_t)(int16_t)d6));
	d7 = (uint16_t)((uint32_t)d5 << 1);
	io_write16(SPRITES_180010, TABLE16(scale_table, (uint32_t)(int16_t)d7));
	io_write16(SPRITES_180090, TABLE16(scale_table, (uint32_t)(int16_t)d7));
	unk_104006++;
	if (unk_104006 >= 0x18u)
		unk_104007++;
}

/* Builds the palette lookup table, loads the sprite table and wave buffer, then resets all wave state
   variables for a fresh sequence. */
void init_wave_palette_and_sprites(void)
{
	uint32_t entry_list = 0, source_table = 0, wave_table = 0;

	entry_list = colour_cycles_01116a_ADDRESS;
	build_palette_lookup_table(entry_list);
	source_table = sprite_list_0030a8_ADDRESS;
	load_sprite_table_to_buffer(source_table);
	wave_table = queued_words_0030d4_ADDRESS;
	load_wave_from_table(wave_table);
	unk_104004 = 0xFFu;
	unk_104005++;
	unk_104006 = 0u;
	unk_104007 = 0u;
}

/* Dispatches the wave main state to its handler, or clears the score and sound when the clear flag is
   set. */
void dispatch_wave_main_state(uint32_t sound_number, uint32_t text_number, uint32_t stage_counter, uint32_t scroll_value, uint32_t direction)
{
	if (unk_10404C != 0u)
	{
		clear_score_and_sound();
		return;
	}
	switch ((uint32_t)(int8_t)unk_104005)
	{
	case 0:
		initialize_wave_stage();
		return;
	case 8:
		restart_wave_sequence();
		return;
	case 1:
		reset_player_join_state();
		return;
	case 2:
		dispatch_bonus_phase();
		return;
	case 3:
		process_wave_init_sequence();
		return;
	case 4:
		run_main_game_loop(stage_counter, scroll_value, direction);
		return;
	case 5:
		update_bounty_screen_state(sound_number, text_number, stage_counter, scroll_value, direction);
		return;
	case 6:
		begin_wave_display();
		return;
	case 7:
		dispatch_wave_main_phase();
		return;
	}
}

/* Clears the display, fills work RAM with test patterns, sets up wave buffer pointers, loads demo data
   for the current stage, and resets wave state variables. */
void initialize_wave_stage(void)
{
	uint16_t d7 = 0;
	uint32_t a6 = 0, ignored = 0, ignored_3 = 0;

	clear_all_display_ram();
	fill_work_ram_pattern();
	fill_first_data_block(&ignored, &ignored_3);
	fill_second_data_block(&ignored, &ignored_3);
	fill_third_data_block(&ignored, &ignored_3);
	fill_fourth_data_block(&ignored, &ignored_3);
	unk_107000 = 0x107004u;
	unk_107400 = 0x107404u;
	unk_107800 = 0x107804u;
	unk_107C00 = 0x107C04u;
	d7 = (uint16_t)((uint32_t)unk_104195 << 2);
	a6 = demos[d7 / 4u];
	unk_104300 = mem_read8(a6);
	unk_104171 = 1u;
	unk_104170 = mem_read8(a6 + 1u);
	unk_104172 = mem_read8(a6 + 1u);
	unk_104200 = mem_read8(a6 + 2u);
	unk_104240 = mem_read8(a6 + 3u);
	unk_104280 = mem_read8(a6 + 4u);
	unk_1042C0 = mem_read8(a6 + 5u);
	unk_1041A4 = mem_read8(a6 + 6u);
	unk_1041A5 = mem_read8(a6 + 7u);
	unk_1041A6 = mem_read8(a6 + 8u);
	unk_1041A7 = mem_read8(a6 + 9u);
	unk_104173 = 0u;
	d7 = (uint16_t)((uint32_t)d7 << 2);
	unk_10417C = demo_inputs[d7 / 4u];
	unk_104180 = rom_00326A[d7 / 4u];
	unk_104184 = rom_00326E[d7 / 4u];
	unk_104188 = rom_003272[d7 / 4u];
	unk_104178 = 1u;
	unk_104179 = 1u;
	unk_10417A = 1u;
	unk_10417B = 1u;
	unk_104176 = 0u;
	unk_104192 = 0u;
	unk_104005++;
	unk_104007 = 0u;
}

/* Resets the wave animation state variables and sound counter, and cycles the wave palette index to
   begin a new wave sequence. */
void restart_wave_sequence(void)
{
	uint8_t sound_byte = 0;

	unk_104195++;
	if (unk_104195 >= 2u)
		unk_104195 = 0u;
	sound_byte = 0u;
	queue_or_play_sound(sound_byte, 0u);
	unk_104171 = 0u;
	unk_104170 = 0u;
	unk_104172 = 0u;
	unk_104173 = 0u;
	unk_104002 = (unk_104002 & 0xFF00u) | ((uint8_t)unk_104002 + 1u & 0xFFu);
	unk_104005 = 0u;
	unk_104007 = 0u;
	unk_104009 = 0u;
	unk_10400B = 0u;
}

/* Advances the score display sub-counter and clears the score and sound when the score is being reset,
   otherwise checks the sub-counter and ticks the low score byte. */
void tick_score_display_subcounter(void)
{
	if (unk_10404C != 0u)
	{
		clear_score_and_sound();
		return;
	}
	switch ((uint32_t)(int8_t)unk_104005)
	{
	case 0:
		break;
	}
	advance_score_counter_low();
}

/* Advances the low byte of the main score counter and resets the score display sub-counters to zero. */
void advance_score_counter_low(void)
{
	unk_104002 = (unk_104002 & 0xFF00u) | ((uint8_t)unk_104002 + 1u & 0xFFu);
	unk_104005 = 0u;
	unk_104007 = 0u;
	unk_104009 = 0u;
}

/* Runs the score-entry state machine, dispatching one of seven states each frame or clearing the display
   when the reset flag is active. */
void run_score_state_machine(void)
{
	if (unk_10404C != 0u)
	{
		clear_score_and_sound();
		return;
	}
	switch ((uint32_t)(int8_t)unk_104005)
	{
	case 0:
		advance_wave_frame();
		break;
	case 1:
		init_scroll_on_score_reset();
		break;
	case 2:
		advance_player_timer();
		break;
	case 3:
		increment_timer_counter();
		break;
	case 4:
		advance_timer_when_active();
		break;
	case 5:
		run_high_score_phase();
		break;
	case 6:
		reset_short_timer_counters();
		break;
	}
}

/* Clears the display, increments the wave frame counter, advances the wave buffer with a step value, and
   increments the main frame counter. */
void advance_wave_frame(void)
{
	uint16_t value = 0;

	clear_all_display_ram();
	unk_104136++;
	value = 7u;
	advance_wave_buffer(value);
	unk_104005++;
}

/* Increments the score display sub-counter and reinitialises the scroll state when the scroll reset flag
   is not set. */
void init_scroll_on_score_reset(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	if (unk_104136 == 0u)
	{
		unk_104005++;
		set_scroll_direction();
		init_scroll_state(&ignored, &ignored_2);
	}
}

/* Increments the low byte of the player timer counter. */
void advance_player_timer(void)
{
	unk_104005++;
}

/* Increments the low byte of the player timer counter. */
void increment_timer_counter(void)
{
	unk_104005++;
}

/* Increments the player timer counter only when the active flag is zero. */
void advance_timer_when_active(void)
{
	if (unk_104136 == 0u)
		unk_104005++;
}

/* Dispatches the high-score phase: initialises the display or draws the next high-score entry depending
   on the phase counter. */
void run_high_score_phase(void)
{
	skip_score_screen_step();
	switch ((uint32_t)(int8_t)unk_104009)
	{
	case 0:
		handle_wave_init_state();
		return;
	case 1:
		process_and_draw_high_scores();
		return;
	}
}

/* Increments the high byte of the timer counter and clears four short timer bytes. */
void reset_short_timer_counters(void)
{
	unk_104002 = (unk_104002 & 0xFF00u) | ((uint8_t)unk_104002 + 1u & 0xFFu);
	unk_104005 = 0u;
	unk_104007 = 0u;
	unk_104009 = 0u;
	unk_10400B = 0u;
}

/* Runs the wave progress phase: clears the score and sound when the flag is set, otherwise resets
   progress, advances the timer, or runs the stage setup step. */
void run_wave_progress_phase(void)
{
	if (unk_10404C != 0u)
	{
		clear_score_and_sound();
		return;
	}
	switch ((uint32_t)(int8_t)unk_104005)
	{
	case 0:
		reset_wave_progress();
		break;
	case 1:
		advance_timer_if_inactive();
		break;
	case 2:
		run_stage_setup_with_timers();
		break;
	}
}

/* Resets the wave state by clearing timers and display RAM when not paused, or only resets timers when
   the pause flag is set. */
void reset_wave_progress(void)
{
	uint16_t value = 0;

	if (unk_104160 != 0u)
	{
		reset_long_timer_counters();
		return;
	}
	unk_104136++;
	value = 7u;
	advance_wave_buffer(value);
	clear_all_display_ram();
	clear_sprite_ram_pattern();
	unk_104005++;
	unk_104006 = 0u;
	unk_104007 = 0u;
	unk_104008 = 0u;
	unk_104009 = 0u;
	unk_10400A = 0u;
	unk_10400B = 0u;
	unk_10400C = 0u;
	unk_10400D = 0u;
	unk_10400E = 0u;
	unk_10400F = 0u;
}

/* Increments the player timer counter only when the active flag is zero. */
void advance_timer_if_inactive(void)
{
	if (unk_104136 == 0u)
		unk_104005++;
}

/* Runs the current stage setup step, then resets the long timer counters when the timer flag is clear. */
void run_stage_setup_with_timers(void)
{
	run_stage_setup_step();
	if (unk_106157 != 0u)
		return;
	reset_long_timer_counters();
}

/* Increments the high byte of the timer counter and clears twelve timer bytes. */
void reset_long_timer_counters(void)
{
	unk_104002 = (unk_104002 & 0xFF00u) | ((uint8_t)unk_104002 + 1u & 0xFFu);
	unk_104004 = 0u;
	unk_104005 = 0u;
	unk_104006 = 0u;
	unk_104007 = 0u;
	unk_104008 = 0u;
	unk_104009 = 0u;
	unk_10400A = 0u;
	unk_10400B = 0u;
	unk_10400C = 0u;
	unk_10400D = 0u;
	unk_10400E = 0u;
	unk_10400F = 0u;
}

/* Copies sprite table entries from the given source table into the sprite RAM buffer at a fixed
   destination address. */
void load_sprite_table_to_buffer(uint32_t source_table)
{
	uint32_t dest_address = 0;

	dest_address = 0x180000u;
	write_sprite_table_entries(dest_address, source_table);
}

/* Copies sprite entries from a source table into a destination buffer, writing one byte and five words
   per entry with a stride of 0x80 in the destination. */
void write_sprite_table_entries(uint32_t dest_address, uint32_t source_table)
{
	uint16_t count = 0;
	uint16_t t1 = 0;

	count = (uint16_t)(mem_read16(source_table) - 1u);
	source_table += 2u;
	do
	{
		io_write8(dest_address, mem_read8(source_table));
		source_table += 2u;
		io_write16(dest_address + 4u, mem_read16(source_table));
		source_table += 2u;
		io_write16(dest_address + 0x18u, mem_read16(source_table));
		source_table += 2u;
		io_write16(dest_address + 8u, mem_read16(source_table));
		source_table += 2u;
		io_write16(dest_address + 0xCu, mem_read16(source_table));
		source_table += 2u;
		io_write16(dest_address + 0x10u, mem_read16(source_table));
		source_table += 2u;
		io_write16(dest_address + 0x14u, mem_read16(source_table));
		dest_address += 0x80u;
		t1 = count - 1u;
		count = t1;
		source_table += 2u;
	} while (t1 != 0xFFFFu);
}

/* Reads the player 1 through 4 input buttons and stores the masked player 2 and 3 input flags into the
   low bytes of the given flag words. */
void update_player23_input_flags(uint32_t *p_input_flags, uint32_t *p_player3_flags)
{
	uint32_t zero = 0;
	uint32_t d2 = 0, d3 = 0;

	zero = check_player1_input();
	update_player2_input_flags(&d2, &zero);
	update_player3_input_flags(&d3, &zero);
	zero = check_player4_input();
	*p_input_flags = (*p_input_flags & 0xFFFFFF00u) | (d2 & 0xFFu);
	*p_player3_flags = (*p_player3_flags & 0xFFFFFF00u) | (d3 & 0xFFu);
}

/* Tests the player 1 input bits for a specific combination and returns whether the result is zero,
   storing the masked value. */
uint32_t check_player1_input(void)
{
	uint32_t zero = 0;
	uint8_t t1 = 0;

	t1 = (unk_104058 ^ unk_10405C) & unk_104058 & 0x30u;
	zero = t1 == 0u;
	r67 = t1;
	return zero;
}

/* Tests the player 2 input bits for a specific combination, stores the masked result in the low byte of
   the flags word, and returns whether the result is zero. */
void update_player2_input_flags(uint32_t *p_input_flags, uint32_t *p_zero)
{
	uint32_t zero = *p_zero;
	uint8_t input_flags = 0;
	uint8_t t1 = 0;

	t1 = (unk_104059 ^ unk_10405D) & unk_104059 & 0x30u;
	zero = t1 == 0u;
	input_flags = t1;
	*p_input_flags = (*p_input_flags & 0xFFFFFF00u) | input_flags;
	*p_zero = zero;
}

/* Tests the player 3 input bits for a specific combination, stores the masked result in the low byte of
   the flags word, and returns whether the result is zero. */
void update_player3_input_flags(uint32_t *p_input_flags, uint32_t *p_zero)
{
	uint32_t zero = *p_zero;
	uint8_t input_flags = 0;
	uint8_t t1 = 0;

	t1 = (unk_10405A ^ unk_10405E) & unk_10405A & 0x30u;
	zero = t1 == 0u;
	input_flags = t1;
	*p_input_flags = (*p_input_flags & 0xFFFFFF00u) | input_flags;
	*p_zero = zero;
}

/* Tests the player 4 input bits for a specific combination and returns whether the result is zero,
   storing the masked value. */
uint32_t check_player4_input(void)
{
	uint32_t zero = 0;
	uint8_t t1 = 0;

	t1 = (unk_10405B ^ unk_10405F) & unk_10405B & 0x30u;
	zero = t1 == 0u;
	r76 = t1;
	return zero;
}

/* Unused: Calls clear_unused_state, a placeholder with no effect; nothing in the program calls this
   function. */
void unreached_003f38(void)
{
	no_op_stub();
}

/* Empty function with no effect, likely a placeholder or unused stub. */
void no_op_stub(void)
{
}

/* Unused: an empty function body with no effect. */
void unreached_003f72(void)
{
}
