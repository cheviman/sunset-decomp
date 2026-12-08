/**
 *    Name:        system/boot.c
 *    Description: the reset, the video and RAM set-up, the CPU's modes and the main loop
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

/* Clears the sprite RAM, sprite buffer area, and main video RAM by filling them with zeros. */
uint32_t clear_all_display_ram(void)
{
	fill_sprite_ram_zeros();
	clear_sprite_buffer_area();
	return clear_main_video_ram();
}

/* Waits for the display to finish scanning, then clears a large block of main video RAM with zeros. */
uint32_t clear_main_video_ram(void)
{
	uint16_t count = 0;
	uint32_t d7 = 0, table = 0;

	do
	{
	} while ((io_read8(IO_1C0103) & 4u) != 0u);
	table = 0x184000u;
	count = 0x3Fu;
	d7 = fill_word_table_with_zeros(count, table);
	return d7;
}

/* Fills the K053245 sprite RAM with an incrementing byte pattern across all 128 sprite slots. */
void clear_sprite_ram_pattern(void)
{
	uint8_t d1 = 0;
	uint16_t count = 0;
	uint32_t a6 = 0;
	uint16_t t1 = 0;

	a6 = SPRITE_RAM;
	count = 0x7Fu;
	d1 = 0u;
	do
	{
		io_write8(a6 + 1u, d1);
		d1++;
		t1 = count - 1u;
		count = t1;
		a6 += 0x80u;
	} while (t1 != 0xFFFFu);
}

/* Unused: Fills the K053245 sprite RAM with a decrementing byte pattern across all 128 sprite slots. */
void unreached_006326(void)
{
	uint16_t count = 0;
	uint32_t a6 = 0;
	uint16_t t1 = 0;

	a6 = SPRITE_RAM;
	count = 0x7Fu;
	do
	{
		io_write8(a6 + 1u, (uint8_t)count);
		t1 = count - 1u;
		count = t1;
		a6 += 0x80u;
	} while (t1 != 0xFFFFu);
}

/* Clears a small block of the sprite buffer with zeros and resets the sprite write index. */
void clear_sprite_buffer_area(void)
{
	uint16_t count = 0;
	uint32_t table = 0;

	table = unk_106000_ADDRESS;
	count = 0xCu;
	fill_word_table_with_zeros(count, table);
	unk_1058FC = 0u;
}

/* Fills a 16-bit word table downward with zero pairs, clearing count entries of the buffer starting at
   the given address. */
uint32_t fill_word_table_with_zeros(uint16_t count, uint32_t table)
{
	uint32_t d7 = 0, eighth_output = 0, fifth_output = 0, first_output = 0, fourth_output = 0, second_output = 0, sixth_output = 0, third_output = 0;
	uint16_t t65 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0, t20 = 0, t21 = 0, t22 = 0, t23 = 0, t24 = 0, t25 = 0, t26 = 0, t27 = 0, t28 = 0, t29 = 0, t30 = 0, t31 = 0, t32 = 0, t33 = 0, t34 = 0, t35 = 0, t36 = 0, t37 = 0, t38 = 0, t39 = 0, t40 = 0, t41 = 0, t42 = 0, t43 = 0, t44 = 0, t45 = 0, t46 = 0, t47 = 0, t48 = 0, t49 = 0, t50 = 0, t51 = 0, t52 = 0, t53 = 0, t54 = 0, t55 = 0, t56 = 0, t57 = 0, t58 = 0, t59 = 0, t60 = 0, t61 = 0, t62 = 0, t63 = 0, t64 = 0;

	zero_output_parameters(&first_output, &second_output, &third_output, &fourth_output, &fifth_output, &sixth_output, &d7, &eighth_output);
	do
	{
		t1 = table - 4u;
		mem_write16(t1 + 2u, eighth_output);
		mem_write16(t1, eighth_output >> 16);
		t2 = t1 - 4u;
		mem_write16(t2 + 2u, d7);
		mem_write16(t2, d7 >> 16);
		t3 = t2 - 4u;
		mem_write16(t3 + 2u, sixth_output);
		mem_write16(t3, sixth_output >> 16);
		t4 = t3 - 4u;
		mem_write16(t4 + 2u, fifth_output);
		mem_write16(t4, fifth_output >> 16);
		t5 = t4 - 4u;
		mem_write16(t5 + 2u, fourth_output);
		mem_write16(t5, fourth_output >> 16);
		t6 = t5 - 4u;
		mem_write16(t6 + 2u, third_output);
		mem_write16(t6, third_output >> 16);
		t7 = t6 - 4u;
		mem_write16(t7 + 2u, second_output);
		mem_write16(t7, second_output >> 16);
		t8 = t7 - 4u;
		mem_write16(t8 + 2u, first_output);
		mem_write16(t8, first_output >> 16);
		t9 = t8 - 4u;
		mem_write16(t9 + 2u, eighth_output);
		mem_write16(t9, eighth_output >> 16);
		t10 = t9 - 4u;
		mem_write16(t10 + 2u, d7);
		mem_write16(t10, d7 >> 16);
		t11 = t10 - 4u;
		mem_write16(t11 + 2u, sixth_output);
		mem_write16(t11, sixth_output >> 16);
		t12 = t11 - 4u;
		mem_write16(t12 + 2u, fifth_output);
		mem_write16(t12, fifth_output >> 16);
		t13 = t12 - 4u;
		mem_write16(t13 + 2u, fourth_output);
		mem_write16(t13, fourth_output >> 16);
		t14 = t13 - 4u;
		mem_write16(t14 + 2u, third_output);
		mem_write16(t14, third_output >> 16);
		t15 = t14 - 4u;
		mem_write16(t15 + 2u, second_output);
		mem_write16(t15, second_output >> 16);
		t16 = t15 - 4u;
		mem_write16(t16 + 2u, first_output);
		mem_write16(t16, first_output >> 16);
		t17 = t16 - 4u;
		mem_write16(t17 + 2u, eighth_output);
		mem_write16(t17, eighth_output >> 16);
		t18 = t17 - 4u;
		mem_write16(t18 + 2u, d7);
		mem_write16(t18, d7 >> 16);
		t19 = t18 - 4u;
		mem_write16(t19 + 2u, sixth_output);
		mem_write16(t19, sixth_output >> 16);
		t20 = t19 - 4u;
		mem_write16(t20 + 2u, fifth_output);
		mem_write16(t20, fifth_output >> 16);
		t21 = t20 - 4u;
		mem_write16(t21 + 2u, fourth_output);
		mem_write16(t21, fourth_output >> 16);
		t22 = t21 - 4u;
		mem_write16(t22 + 2u, third_output);
		mem_write16(t22, third_output >> 16);
		t23 = t22 - 4u;
		mem_write16(t23 + 2u, second_output);
		mem_write16(t23, second_output >> 16);
		t24 = t23 - 4u;
		mem_write16(t24 + 2u, first_output);
		mem_write16(t24, first_output >> 16);
		t25 = t24 - 4u;
		mem_write16(t25 + 2u, eighth_output);
		mem_write16(t25, eighth_output >> 16);
		t26 = t25 - 4u;
		mem_write16(t26 + 2u, d7);
		mem_write16(t26, d7 >> 16);
		t27 = t26 - 4u;
		mem_write16(t27 + 2u, sixth_output);
		mem_write16(t27, sixth_output >> 16);
		t28 = t27 - 4u;
		mem_write16(t28 + 2u, fifth_output);
		mem_write16(t28, fifth_output >> 16);
		t29 = t28 - 4u;
		mem_write16(t29 + 2u, fourth_output);
		mem_write16(t29, fourth_output >> 16);
		t30 = t29 - 4u;
		mem_write16(t30 + 2u, third_output);
		mem_write16(t30, third_output >> 16);
		t31 = t30 - 4u;
		mem_write16(t31 + 2u, second_output);
		mem_write16(t31, second_output >> 16);
		t32 = t31 - 4u;
		mem_write16(t32 + 2u, first_output);
		mem_write16(t32, first_output >> 16);
		t33 = t32 - 4u;
		mem_write16(t33 + 2u, eighth_output);
		mem_write16(t33, eighth_output >> 16);
		t34 = t33 - 4u;
		mem_write16(t34 + 2u, d7);
		mem_write16(t34, d7 >> 16);
		t35 = t34 - 4u;
		mem_write16(t35 + 2u, sixth_output);
		mem_write16(t35, sixth_output >> 16);
		t36 = t35 - 4u;
		mem_write16(t36 + 2u, fifth_output);
		mem_write16(t36, fifth_output >> 16);
		t37 = t36 - 4u;
		mem_write16(t37 + 2u, fourth_output);
		mem_write16(t37, fourth_output >> 16);
		t38 = t37 - 4u;
		mem_write16(t38 + 2u, third_output);
		mem_write16(t38, third_output >> 16);
		t39 = t38 - 4u;
		mem_write16(t39 + 2u, second_output);
		mem_write16(t39, second_output >> 16);
		t40 = t39 - 4u;
		mem_write16(t40 + 2u, first_output);
		mem_write16(t40, first_output >> 16);
		t41 = t40 - 4u;
		mem_write16(t41 + 2u, eighth_output);
		mem_write16(t41, eighth_output >> 16);
		t42 = t41 - 4u;
		mem_write16(t42 + 2u, d7);
		mem_write16(t42, d7 >> 16);
		t43 = t42 - 4u;
		mem_write16(t43 + 2u, sixth_output);
		mem_write16(t43, sixth_output >> 16);
		t44 = t43 - 4u;
		mem_write16(t44 + 2u, fifth_output);
		mem_write16(t44, fifth_output >> 16);
		t45 = t44 - 4u;
		mem_write16(t45 + 2u, fourth_output);
		mem_write16(t45, fourth_output >> 16);
		t46 = t45 - 4u;
		mem_write16(t46 + 2u, third_output);
		mem_write16(t46, third_output >> 16);
		t47 = t46 - 4u;
		mem_write16(t47 + 2u, second_output);
		mem_write16(t47, second_output >> 16);
		t48 = t47 - 4u;
		mem_write16(t48 + 2u, first_output);
		mem_write16(t48, first_output >> 16);
		t49 = t48 - 4u;
		mem_write16(t49 + 2u, eighth_output);
		mem_write16(t49, eighth_output >> 16);
		t50 = t49 - 4u;
		mem_write16(t50 + 2u, d7);
		mem_write16(t50, d7 >> 16);
		t51 = t50 - 4u;
		mem_write16(t51 + 2u, sixth_output);
		mem_write16(t51, sixth_output >> 16);
		t52 = t51 - 4u;
		mem_write16(t52 + 2u, fifth_output);
		mem_write16(t52, fifth_output >> 16);
		t53 = t52 - 4u;
		mem_write16(t53 + 2u, fourth_output);
		mem_write16(t53, fourth_output >> 16);
		t54 = t53 - 4u;
		mem_write16(t54 + 2u, third_output);
		mem_write16(t54, third_output >> 16);
		t55 = t54 - 4u;
		mem_write16(t55 + 2u, second_output);
		mem_write16(t55, second_output >> 16);
		t56 = t55 - 4u;
		mem_write16(t56 + 2u, first_output);
		mem_write16(t56, first_output >> 16);
		t57 = t56 - 4u;
		mem_write16(t57 + 2u, eighth_output);
		mem_write16(t57, eighth_output >> 16);
		t58 = t57 - 4u;
		mem_write16(t58 + 2u, d7);
		mem_write16(t58, d7 >> 16);
		t59 = t58 - 4u;
		mem_write16(t59 + 2u, sixth_output);
		mem_write16(t59, sixth_output >> 16);
		t60 = t59 - 4u;
		mem_write16(t60 + 2u, fifth_output);
		mem_write16(t60, fifth_output >> 16);
		t61 = t60 - 4u;
		mem_write16(t61 + 2u, fourth_output);
		mem_write16(t61, fourth_output >> 16);
		t62 = t61 - 4u;
		mem_write16(t62 + 2u, third_output);
		mem_write16(t62, third_output >> 16);
		t63 = t62 - 4u;
		mem_write16(t63 + 2u, second_output);
		mem_write16(t63, second_output >> 16);
		t64 = t63 - 4u;
		mem_write16(t64 + 2u, first_output);
		mem_write16(t64, first_output >> 16);
		table = t64;
		t65 = count - 1u;
		count = t65;
	} while (t65 != 0xFFFFu);
	return d7;
}

/* Sets eight output parameters to zero through their pointers. */
void zero_output_parameters(uint32_t *p_first_output, uint32_t *p_second_output, uint32_t *p_third_output, uint32_t *p_fourth_output, uint32_t *p_fifth_output, uint32_t *p_sixth_output, uint32_t *p_seventh_output, uint32_t *p_eighth_output)
{
	*p_first_output = 0u;
	*p_second_output = 0u;
	*p_third_output = 0u;
	*p_fourth_output = 0u;
	*p_fifth_output = 0u;
	*p_sixth_output = 0u;
	*p_seventh_output = 0u;
	*p_eighth_output = 0u;
}

/* Fills the sprite RAM with zeros by writing 320 words of zero starting from the end of the block. */
void fill_sprite_ram_zeros(void)
{
	uint16_t count = 0;
	uint32_t a6 = 0, eighth_output = 0, fifth_output = 0, first_output = 0, fourth_output = 0, second_output = 0, seventh_output = 0, sixth_output = 0, third_output = 0;
	uint16_t t17 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0;

	a6 = 0x104A00u;
	count = 0xAu;
	zero_output_parameters(&first_output, &second_output, &third_output, &fourth_output, &fifth_output, &sixth_output, &seventh_output, &eighth_output);
	do
	{
		t1 = a6 - 4u;
		mem_write16(t1 + 2u, eighth_output);
		mem_write16(t1, eighth_output >> 16);
		t2 = t1 - 4u;
		mem_write16(t2 + 2u, seventh_output);
		mem_write16(t2, seventh_output >> 16);
		t3 = t2 - 4u;
		mem_write16(t3 + 2u, sixth_output);
		mem_write16(t3, sixth_output >> 16);
		t4 = t3 - 4u;
		mem_write16(t4 + 2u, fifth_output);
		mem_write16(t4, fifth_output >> 16);
		t5 = t4 - 4u;
		mem_write16(t5 + 2u, fourth_output);
		mem_write16(t5, fourth_output >> 16);
		t6 = t5 - 4u;
		mem_write16(t6 + 2u, third_output);
		mem_write16(t6, third_output >> 16);
		t7 = t6 - 4u;
		mem_write16(t7 + 2u, second_output);
		mem_write16(t7, second_output >> 16);
		t8 = t7 - 4u;
		mem_write16(t8 + 2u, first_output);
		mem_write16(t8, first_output >> 16);
		t9 = t8 - 4u;
		mem_write16(t9 + 2u, eighth_output);
		mem_write16(t9, eighth_output >> 16);
		t10 = t9 - 4u;
		mem_write16(t10 + 2u, seventh_output);
		mem_write16(t10, seventh_output >> 16);
		t11 = t10 - 4u;
		mem_write16(t11 + 2u, sixth_output);
		mem_write16(t11, sixth_output >> 16);
		t12 = t11 - 4u;
		mem_write16(t12 + 2u, fifth_output);
		mem_write16(t12, fifth_output >> 16);
		t13 = t12 - 4u;
		mem_write16(t13 + 2u, fourth_output);
		mem_write16(t13, fourth_output >> 16);
		t14 = t13 - 4u;
		mem_write16(t14 + 2u, third_output);
		mem_write16(t14, third_output >> 16);
		t15 = t14 - 4u;
		mem_write16(t15 + 2u, second_output);
		mem_write16(t15, second_output >> 16);
		t16 = t15 - 4u;
		mem_write16(t16 + 2u, first_output);
		mem_write16(t16, first_output >> 16);
		a6 = t16;
		t17 = count - 1u;
		count = t17;
	} while (t17 != 0xFFFFu);
}

/* Fills all four data blocks and a work RAM area with decrementing byte patterns for the test mode. */
void fill_all_test_patterns(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	fill_first_data_block(&ignored, &ignored_2);
	fill_second_data_block(&ignored, &ignored_2);
	fill_third_data_block(&ignored, &ignored_2);
	fill_fourth_data_block(&ignored, &ignored_2);
	fill_work_ram_pattern();
}

/* Fills a large block of work RAM with a decrementing byte pattern. */
void fill_work_ram_pattern(void)
{
	uint8_t count = 0;
	uint32_t target_address = 0;

	count = 0x7Fu;
	target_address = unk_104300_ADDRESS;
	r65 = 0x7Fu;
	fill_memory_pattern(count, target_address);
}

/* Fills a one-byte slot and then a fifty-two byte payload with a decrementing byte pattern, handing back
   the payload result. */
void fill_first_data_block(uint32_t *p_count, uint32_t *p_result)
{
	uint8_t count = 0;
	uint32_t target_address = 0;

	count = 1u;
	target_address = unk_104200_ADDRESS;
	r65 = 1u;
	fill_memory_pattern(count, target_address);
	*p_count = 0x34u;
	target_address = unk_10420B_ADDRESS;
	r65 = 0x34u;
	*p_result = fill_memory_pattern((uint16_t)*p_count, target_address);
}

/* Fills a one-byte slot and then a fifty-two byte payload with a decrementing byte pattern, handing back
   the payload result. */
void fill_second_data_block(uint32_t *p_count, uint32_t *p_result)
{
	uint8_t count = 0;
	uint32_t target_address = 0;

	count = 1u;
	target_address = unk_104240_ADDRESS;
	r65 = 1u;
	fill_memory_pattern(count, target_address);
	*p_count = 0x34u;
	target_address = unk_10424B_ADDRESS;
	r65 = 0x34u;
	*p_result = fill_memory_pattern((uint16_t)*p_count, target_address);
}

/* Fills a one-byte slot and then a fifty-two byte payload with a decrementing byte pattern, handing back
   the payload result. */
void fill_third_data_block(uint32_t *p_count, uint32_t *p_result)
{
	uint8_t count = 0;
	uint32_t target_address = 0;

	count = 1u;
	target_address = unk_104280_ADDRESS;
	r65 = 1u;
	fill_memory_pattern(count, target_address);
	*p_count = 0x34u;
	target_address = unk_10428B_ADDRESS;
	r65 = 0x34u;
	*p_result = fill_memory_pattern((uint16_t)*p_count, target_address);
}

/* Fills a one-byte slot and then a fifty-two byte payload with a decrementing byte pattern, handing back
   the payload result. */
void fill_fourth_data_block(uint32_t *p_count, uint32_t *p_result)
{
	uint8_t count = 0;
	uint32_t target_address = 0;

	count = 1u;
	target_address = unk_1042C0_ADDRESS;
	r65 = 1u;
	fill_memory_pattern(count, target_address);
	*p_count = 0x34u;
	target_address = unk_1042CB_ADDRESS;
	r65 = 0x34u;
	*p_result = fill_memory_pattern((uint16_t)*p_count, target_address);
}

/* Writes a decrementing byte pattern into memory starting at the given address, using the high byte of
   the counter from a global register. */
uint32_t fill_memory_pattern(uint16_t count, uint32_t target_address)
{
	uint32_t d1 = 0;
	uint16_t t1 = 0;

	d1 = 0u;
	do
	{
		mem_write8(target_address, d1);
		t1 = ((count & ~0xFF00u) | (r65 & 0xFF00u)) - 1u;
		count = t1;
		r65 = count;
		target_address++;
	} while (t1 != 0xFFFFu);
	r67 = d1;
	return d1;
}
