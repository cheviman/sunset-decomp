/**
 *    Name:        system/boot.c
 *    Description: the reset, the video and RAM set-up, the CPU's modes and the main loop
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    09-12-2026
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
	uint32_t carry = 0, extend = 0;
	uint8_t dip_scan_slot_index = 0, wave_slot_index = 0;
	uint16_t count = 0, d7 = 0, score_high = 0, score_low = 0, score_mid = 0, wave_read_address = 0;
	uint32_t dip_scan_address = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, palette_ram_write_pointer = 0, palette_source_pointer = 0, source_data = 0, switch_value = 0, test_mode_selector = 0;
	uint8_t saved_interrupt_mask = 0, wave_vblank_wait = 0, dip_scan_vblank_wait = 0, reverse_wave_vblank_wait = 0, reverse_dip_scan_vblank_wait = 0;
	uint16_t palette_remaining = 0;

	write_status(STATUS_SUPERVISOR | STATUS_MASK(6u));
	take_interrupts();
	mem_write8(0x60B801u, 0x13u);
	saved_interrupt_mask = io_read8(IO_1C0401);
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
	tile_rom_banks = 0u;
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
	test_mode_selector = check_eeprom_and_display_ADDRESS;
	palette_ram_write_pointer = PALETTE_RAM;
	palette_source_pointer = palettes_00e1c0_ADDRESS;
	count = 0xFu;
	do
	{
		io_write16(palette_ram_write_pointer, DATA16(palette_source_pointer));
		palette_remaining = count - 1u;
		count = palette_remaining;
		palette_source_pointer += 2u;
		palette_ram_write_pointer += 2u;
	} while (palette_remaining != 0xFFFFu);
	send_sound_stop_command();
	wave_read_address = 0xFE00u;
	wave_slot_index = 0u;
	do
	{
		fetch_x_offset_0_7 = wave_slot_index;
		send_sound_data_bits(wave_read_address);
		wave_vblank_wait = io_read8(IO_1C0401);
		wave_read_address -= 0x200u;
		wave_slot_index++;
	} while (wave_slot_index < 0x80u);
	dip_scan_address = 0xFE00u;
	dip_scan_slot_index = 0u;
	for (;;)
	{
		read_dip_switches((uint16_t)dip_scan_address, &ignored, &switch_value, &ignored_2);
		dip_scan_vblank_wait = io_read8(IO_1C0401);
		if ((uint8_t)switch_value == dip_scan_slot_index)
		{
			dip_scan_address = (uint16_t)(dip_scan_address - 0x200u);
			dip_scan_slot_index++;
			if (dip_scan_slot_index >= 0x80u)
				break;
			continue;
		}
		send_sound_wave_data(&ignored, &ignored_2, &carry);
		carry = 1u;
		switch (test_mode_selector)
		{
		case enable_sprite_display_ADDRESS:
			enable_sprite_display((uint8_t)dip_scan_address, &ignored, &ignored_2, &ignored_3);
			return;
		case check_eeprom_and_display_ADDRESS:
			check_eeprom_and_display(carry, &ignored, &ignored_2, &ignored_3);
			return;
		case eeprom_init_check_screen_ADDRESS:
			nearby_player = palette_source_pointer;
			eeprom_init_check_screen(&ignored, &ignored_2, &ignored_3);
			return;
		case setup_score_display_ADDRESS:
			score_low = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
			dip_scan_address |= test_page_high_word & ~0xFFFFu;
			score_mid = (uint16_t)(script_arguments & 0xFFFFu);
			score_high = (uint16_t)(tile_ram_cursor & 0xFFFFu);
			setup_score_display(score_low, dip_scan_address, score_mid, score_high, carry, &ignored, &ignored_2, &ignored_3);
			return;
		case set_scroll_priority_ADDRESS:
			nearby_player = palette_source_pointer;
			ground_distance_0_7 = wave_slot_index;
			fetch_x_offset_0_7 = dip_scan_slot_index;
			set_scroll_priority((uint8_t)dip_scan_address, carry);
			return;
		}
	}
	d7 = 0xFE00u;
	wave_slot_index = 0xFFu;
	do
	{
		fetch_x_offset_0_7 = wave_slot_index;
		send_sound_data_bits(d7);
		reverse_wave_vblank_wait = io_read8(IO_1C0401);
		d7 -= 0x200u;
		wave_slot_index--;
	} while (wave_slot_index >= 0x80u);
	dip_scan_address = 0xFE00u;
	dip_scan_slot_index = 0xFFu;
	for (;;)
	{
		read_dip_switches((uint16_t)dip_scan_address, &ignored, &switch_value, &ignored_2);
		reverse_dip_scan_vblank_wait = io_read8(IO_1C0401);
		if ((uint8_t)switch_value == dip_scan_slot_index)
		{
			dip_scan_address = (uint16_t)(dip_scan_address - 0x200u);
			dip_scan_slot_index--;
			if (dip_scan_slot_index < 0x80u)
				break;
			continue;
		}
		send_sound_wave_data(&ignored, &ignored_2, &carry);
		carry = 1u;
		switch (test_mode_selector)
		{
		case enable_sprite_display_ADDRESS:
			enable_sprite_display((uint8_t)dip_scan_address, &ignored, &ignored_2, &ignored_3);
			return;
		case check_eeprom_and_display_ADDRESS:
			check_eeprom_and_display(carry, &ignored, &ignored_2, &ignored_3);
			return;
		case eeprom_init_check_screen_ADDRESS:
			nearby_player = palette_source_pointer;
			eeprom_init_check_screen(&ignored, &ignored_2, &ignored_3);
			return;
		case setup_score_display_ADDRESS:
			score_low = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
			dip_scan_address |= test_page_high_word & ~0xFFFFu;
			score_mid = (uint16_t)(script_arguments & 0xFFFFu);
			score_high = (uint16_t)(tile_ram_cursor & 0xFFFFu);
			setup_score_display(score_low, dip_scan_address, score_mid, score_high, carry, &ignored, &ignored_2, &ignored_3);
			return;
		case set_scroll_priority_ADDRESS:
			nearby_player = palette_source_pointer;
			ground_distance_0_7 = wave_slot_index;
			fetch_x_offset_0_7 = dip_scan_slot_index;
			set_scroll_priority((uint8_t)dip_scan_address, carry);
			return;
		}
	}
	send_sound_wave_data(&ignored, &ignored_2, &carry);
	carry = 0u;
	switch (test_mode_selector)
	{
	case enable_sprite_display_ADDRESS:
		enable_sprite_display((uint8_t)dip_scan_address, &ignored, &ignored_2, &ignored_3);
		return;
	case check_eeprom_and_display_ADDRESS:
		check_eeprom_and_display(carry, &ignored, &ignored_2, &ignored_3);
		return;
	case eeprom_init_check_screen_ADDRESS:
		nearby_player = palette_source_pointer;
		eeprom_init_check_screen(&ignored, &ignored_2, &ignored_3);
		return;
	case setup_score_display_ADDRESS:
		score_low = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		dip_scan_address |= test_page_high_word & ~0xFFFFu;
		score_mid = (uint16_t)(script_arguments & 0xFFFFu);
		score_high = (uint16_t)(tile_ram_cursor & 0xFFFFu);
		setup_score_display(score_low, dip_scan_address, score_mid, score_high, carry, &ignored, &ignored_2, &ignored_3);
		return;
	case set_scroll_priority_ADDRESS:
		nearby_player = palette_source_pointer;
		ground_distance_0_7 = wave_slot_index;
		fetch_x_offset_0_7 = dip_scan_slot_index;
		set_scroll_priority((uint8_t)dip_scan_address, carry);
		return;
	}
}

/* Reads the dip switches, then dispatches to the selected hardware test mode (sprite, scroll priority,
   palette, or the full video and RAM check). */
void run_selected_test_mode(uint32_t *p_test_results, uint32_t *p_next_stage, uint32_t *p_test_text_address)
{
	uint32_t carry = 0;
	uint16_t score_high = 0, score_low = 0, score_mid = 0, wave_value = 0;
	uint32_t dip_switch_state = 0, switch_value = 0, test_mode = 0;
	uint8_t coin_lockout_status = 0;

	test_mode = enable_sprite_display_ADDRESS;
	wave_value = 0x3C00u;
	*p_test_text_address = 0x1942Au;
	read_dip_switches(wave_value, p_test_results, &switch_value, p_next_stage);
	probe_y_0_15 = switch_value;
	coin_lockout_status = io_read8(IO_1C0401);
	carry = 0u;
	dip_switch_state = 0x3C00u | (uint8_t)probe_y_0_15;
	switch (test_mode)
	{
	case enable_sprite_display_ADDRESS:
		enable_sprite_display((uint8_t)dip_switch_state, p_test_results, p_next_stage, p_test_text_address);
		return;
	case check_eeprom_and_display_ADDRESS:
		check_eeprom_and_display(carry, p_test_results, p_next_stage, p_test_text_address);
		return;
	case eeprom_init_check_screen_ADDRESS:
		eeprom_init_check_screen(p_test_results, p_next_stage, p_test_text_address);
		return;
	case setup_score_display_ADDRESS:
		score_low = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		dip_switch_state |= test_page_high_word & ~0xFFFFu;
		score_mid = (uint16_t)(script_arguments & 0xFFFFu);
		score_high = (uint16_t)(tile_ram_cursor & 0xFFFFu);
		setup_score_display(score_low, dip_switch_state, score_mid, score_high, carry, p_test_results, p_next_stage, p_test_text_address);
		return;
	case set_scroll_priority_ADDRESS:
		set_scroll_priority((uint8_t)dip_switch_state, carry);
		return;
	}
}

/* Optionally configures the sprite hardware for the test, then calls the full video and RAM test
   sequence. */
void enable_sprite_display(uint8_t test_flags, uint32_t *p_test_results, uint32_t *p_next_stage, uint32_t *p_test_text_address)
{
	uint8_t sprite_display_config = 0, tile_scroll_offset = 0;

	tile_scroll_offset = 0u;
	sprite_display_config = 0u;
	if ((uint8_t)test_flags != 0u)
	{
		io_write8(0x5A0000u, 0u);
		io_write8(SPRITE_CONTROL_5A0001, 0x5Du);
		io_write8(SPRITE_CONTROL_5A0004, 3u);
		io_write8(SPRITE_CONTROL_5A0005, 0xF9u);
		tile_scroll_offset |= 1u;
		sprite_display_config |= 3u;
	}
	io_write8(TILES_603D00, tile_scroll_offset);
	io_write8(SPRITE_CONTROL_5A0009, sprite_display_config);
	run_full_hardware_test(p_test_results, p_next_stage, p_test_text_address);
}

/* Runs the complete hardware diagnostic: palette parity, tile RAM checksums, sound status, and EEPROM
   block verification, accumulating results into a test status word. */
void run_full_hardware_test(uint32_t *p_test_results, uint32_t *p_next_stage, uint32_t *p_test_text_address)
{
	uint32_t extend = 0;
	uint8_t sound_status_bits = 0;
	uint16_t page_count = 0, plane_count = 0, sound_checksum_low = 0, tile_checksum_low = 0;
	uint32_t checksum_table = 0, colour_table = 0, cursor = 0, ignored = 0, palette_ram = 0, source_data = 0, sum = 0, test_flag_accumulator = 0, test_page_address = 0, test_result_word = 0, video_address = 0;
	uint8_t sound_status_byte = 0;

	test_result_word = 0u;
	colour_table = ram_test_bits_ADDRESS;
	palette_ram = 0x140000u;
	page_count = 0u;
	compute_palette_parity_mask(page_count, palette_ram, colour_table, &test_flag_accumulator, &test_result_word);
	checksum_table = ram_test_bits_ADDRESS + 0x4u;
	video_address = 0x600000u;
	plane_count = 0u;
	verify_video_planes(plane_count, video_address, checksum_table, &test_flag_accumulator, &test_result_word);
	video_address = TILE_RAM + 0x1000u;
	plane_count = 0u;
	verify_video_checksum(plane_count, video_address, checksum_table, &test_flag_accumulator, &test_result_word);
	video_address = TILE_RAM + 0x2000u;
	plane_count = 0u;
	verify_video_checksum(plane_count, video_address, checksum_table, &test_flag_accumulator, &test_result_word);
	clear_palette_and_tile_ram();
	source_data = rom_ram_check_text_ADDRESS;
	extend = load_palette_data(source_data);
	colour_table = ram_test_bits_ADDRESS + 0x8u;
	palette_ram = test_area_start_ADDRESS;
	page_count = 3u;
	compute_palette_parity_mask(page_count, palette_ram, colour_table, &ignored, &test_result_word);
	colour_table = ram_test_bits_ADDRESS + 0xCu;
	palette_ram = 0x180000u;
	page_count = 3u;
	compute_palette_parity_mask(page_count, palette_ram, colour_table, &ignored, &test_result_word);
	do
	{
		sound_status_byte = io_read8(SOUND_5C0601);
		sound_status_bits = sound_status_byte;
	} while ((int8_t)sound_status_byte >= 0);
	test_result_word = test_result_word << 2;
	test_result_word = test_result_word | (uint8_t)((sound_status_bits & 3u) << 1);
	cursor = checksum_areas_ADDRESS;
	checksum_data_block(&sum, &test_result_word, &cursor);
	sound_checksum_low = (uint16_t)sum;
	checksum_data_block(&sum, &test_result_word, &cursor);
	tile_checksum_low = (uint16_t)sum;
	checksum_data_block(&sum, &test_result_word, &cursor);
	script_arguments = sum;
	checksum_data_block(&sum, &test_result_word, &cursor);
	stage_script_place = sum;
	second_probe_x_0_15 = sound_checksum_low;
	tile_ram_cursor = tile_checksum_low;
	test_page_address = setup_score_display_ADDRESS;
	read_dip_switches_for_test((uint16_t)test_result_word, test_page_address, p_test_results, p_next_stage, p_test_text_address);
}

/* Initializes the game hardware, loads graphics and scores, then runs the main display command loop. */
void init_game_and_run_display_loop(uint32_t *p_display_state, uint32_t *p_switch_table, uint32_t *p_switch_table_end)
{
	uint32_t negative = 0;
	uint8_t coins_per_coin = 0, coins_per_credit_setting = 0, command_list_argument = 0, control_value = 0, credits_per_coins_setting = 0, tile_flip_flags = 0, total_coins_per_credit = 0;
	uint16_t command_data_byte = 0, command_parameter = 0, count = 0, count_2 = 0, count_3 = 0, count_4 = 0, d1_2 = 0;
	uint32_t a0 = 0, a6 = 0, command_list_argument_2 = 0, command_list_argument_3 = 0, command_list_end = 0, d0 = 0, d1 = 0, destination = 0, dip_switch_data = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0, record = 0, tile_clear_address = 0, tile_color_pattern = 0, tile_color_pattern_2 = 0, tile_color_pattern_3 = 0, tile_ram_address = 0, value2 = 0, value3 = 0, value6 = 0, value8 = 0;
	uint8_t screen_refresh_counter = 0, screen_refresh_counter_2 = 0, screen_refresh_counter_3 = 0;
	uint16_t inner_loop_counter = 0, outer_loop_counter = 0, delay_loop_counter = 0, delay_outer_counter = 0, clear_loop_counter = 0, sound_clear_loop_counter = 0, queue_entry_word = 0;

	exception_pending = 0u;
	control_value = (uint8_t)(probe_x_0_7 & 0xFFu);
	wait_and_set_sprite_control(control_value);
	clear_tile_ram();
	clear_main_video_ram();
	record = palette_record_00d1aa_ADDRESS;
	copy_palette_from_record(record, &ignored_2, &ignored, &ignored_3);
	tile_ram_address = TILE_RAM;
	tile_color_pattern = 0u;
	tile_color_pattern_2 = 0x2C2D2C2Du;
	tile_color_pattern_3 = 0x2E2F2E2Fu;
	count_4 = 0xFu;
	do
	{
		count_2 = 0xFu;
		do
		{
			io_write8(tile_ram_address + 0x80u, tile_color_pattern >> 24);
			io_write8(tile_ram_address + 0x82u, tile_color_pattern >> 16);
			io_write8(tile_ram_address + 0x84u, tile_color_pattern >> 8);
			io_write8(tile_ram_address + 0x86u, tile_color_pattern);
			io_write8(tile_ram_address + 0x81u, tile_color_pattern_3 >> 24);
			io_write8(tile_ram_address + 0x83u, tile_color_pattern_3 >> 16);
			io_write8(tile_ram_address + 0x85u, tile_color_pattern_3 >> 8);
			io_write8(tile_ram_address + 0x87u, tile_color_pattern_3);
			io_write8(tile_ram_address, tile_color_pattern >> 24);
			io_write8(tile_ram_address + 2u, tile_color_pattern >> 16);
			io_write8(tile_ram_address + 4u, tile_color_pattern >> 8);
			io_write8(tile_ram_address + 6u, tile_color_pattern);
			io_write8(tile_ram_address + 1u, tile_color_pattern_2 >> 24);
			io_write8(tile_ram_address + 3u, tile_color_pattern_2 >> 16);
			io_write8(tile_ram_address + 5u, tile_color_pattern_2 >> 8);
			io_write8(tile_ram_address + 7u, tile_color_pattern_2);
			inner_loop_counter = count_2 - 1u;
			count_2 = inner_loop_counter;
			tile_ram_address += 8u;
		} while (inner_loop_counter != 0xFFFFu);
		outer_loop_counter = count_4 - 1u;
		count_4 = outer_loop_counter;
		tile_ram_address += 0x80u;
	} while (outer_loop_counter != 0xFFFFu);
	screen_refresh_counter = io_read8(IO_1C0401);
	count = 0x80u;
	do
	{
		command_parameter = 0x3000u;
		do
		{
			delay_loop_counter = command_parameter;
			command_parameter = (uint16_t)(delay_loop_counter - 1u);
		} while (delay_loop_counter != 1u);
		screen_refresh_counter_2 = io_read8(IO_1C0401);
		delay_outer_counter = count - 1u;
		count = delay_outer_counter;
	} while (delay_outer_counter != 0xFFFFu);
	destination = 0x104A00u;
	count = 9u;
	clear_sprite_data_block(count, destination, &d1, &ignored_4, &ignored_5, &command_list_argument_2, &command_list_argument_3, &ignored_6, &command_list_end);
	destination = 0x108000u;
	count = 0x31u;
	value2 = second_probe_x_0_15 & 0xFF00u;
	value3 = probe_tile_number_8_15 & 0xFF00u;
	value6 = fetch_x_offset_16_31 & ~0xFFFFu;
	value8 = script_arguments;
	fill_sprite_data_block(count, d1, value2, value3, command_list_argument_2, command_list_argument_3, value6, command_list_end, value8, destination);
	screen_refresh_counter_3 = io_read8(IO_1C0401);
	protection_command = 0u;
	tile_clear_address = 0x104540u;
	job_queue_read = 0x104540u;
	job_queue_write = 0x104540u;
	d0 = 0xFFFFFFFFu;
	count_3 = 0x6Fu;
	do
	{
		mem_write32(tile_clear_address, d0);
		clear_loop_counter = count_3 - 1u;
		count_3 = clear_loop_counter;
		tile_clear_address += 4u;
	} while (clear_loop_counter != 0xFFFFu);
	a0 = 0x1044C0u;
	sound_queue_read = 0x1044C0u;
	sound_queue_write = 0x1044C0u;
	count_3 = 0x1Fu;
	do
	{
		mem_write32(a0, d0);
		sound_clear_loop_counter = count_3 - 1u;
		count_3 = sound_clear_loop_counter;
		a0 += 4u;
	} while (sound_clear_loop_counter != 0xFFFFu);
	load_default_high_scores();
	read_dip_switch_settings(&dip_switch_data, &a6);
	coins_per_credit_setting = coins_per_credit;
	fetch_x_offset_0_7 = coins_per_credit_setting;
	credits_per_coins_setting = credits_per_coins;
	coins_per_coin = (uint8_t)credits_per_coins_setting;
	ground_distance_0_7 = coins_per_coin;
	total_coins_per_credit = (uint8_t)(coins_per_credit_setting + first_credit_extra_coins);
	probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFFu) | total_coins_per_credit;
	slot_1_first_coins = total_coins_per_credit;
	slot_1_first_credits = coins_per_coin;
	slot_1_coins_per_credit = coins_per_credit_setting;
	slot_1_credits_per_coins = credits_per_coins_setting;
	slot_2_first_coins = total_coins_per_credit;
	slot_2_first_credits = coins_per_coin;
	slot_2_coins_per_credit = coins_per_credit_setting;
	slot_2_credits_per_coins = credits_per_coins_setting;
	slot_3_first_coins = total_coins_per_credit;
	slot_3_first_credits = coins_per_coin;
	slot_3_coins_per_credit = coins_per_credit_setting;
	slot_3_credits_per_coins = credits_per_coins_setting;
	nearby_player = 0x10402Fu;
	slot_4_first_coins = total_coins_per_credit;
	slot_4_first_credits = coins_per_coin;
	slot_4_coins_per_credit = coins_per_credit_setting;
	slot_4_credits_per_coins = credits_per_coins_setting;
	boot_cleared_byte = 0u;
	boot_marker = 0xA1u;
	boot_cleared_byte_2 = 0u;
	d0 = 0u;
	probe_x_0_7 = 0u;
	probe_x_8_15 = 0u;
	board_output = 0u;
	io_write8(IO_1C0301, 0u);
	eeprom_port_latch = 0x10u;
	io_write8(IO_1C0201, 0x10u);
	io_write8(SOUND_5C0601, 0u);
	io_write8(SOUND_5C0605, 0u);
	io_write8(0x5A0000u, 3u);
	io_write8(SPRITE_CONTROL_5A0001, 0xA3u);
	io_write8(SPRITE_CONTROL_5A0004, 2u);
	io_write8(SPRITE_CONTROL_5A0005, 0xF9u);
	tile_flip_flags = 0u;
	probe_y_0_15 &= ~0xFFu;
	command_list_argument = 0u;
	second_probe_x_0_15 &= ~0xFFu;
	if (flip_screen != 0u)
	{
		io_write8(0x5A0000u, 0u);
		io_write8(SPRITE_CONTROL_5A0001, 0x5Du);
		io_write8(SPRITE_CONTROL_5A0004, 3u);
		io_write8(SPRITE_CONTROL_5A0005, 0xF9u);
		tile_flip_flags |= 1u;
		probe_y_0_15 |= tile_flip_flags;
		command_list_argument |= 3u;
		second_probe_x_0_15 |= command_list_argument;
	}
	io_write8(TILES_603D00, tile_flip_flags);
	tile_flip_latch = tile_flip_flags;
	io_write8(SPRITE_CONTROL_5A0009, command_list_argument);
	sprite_control_latch = command_list_argument;
	write_status(STATUS_MASK(0u));
	take_interrupts();
	tile_chip_control |= 4u;
	io_write8(TILES_603A00, tile_chip_control);
	for (;;)
	{
		a0 = job_queue_read;
		frame_wait();
		queue_entry_word = mem_read16(a0);
		negative = queue_entry_word >> 15;
		d1_2 = queue_entry_word;
		probe_y_0_15 = d1_2;
		take_interrupts();
		if (negative)
			continue;
		command_data_byte = (uint8_t)d1_2;
		d1_2 = (d1_2 & 0x3F00u) >> 6;
		probe_y_0_15 = d1_2;
		mem_write16(a0, 0xFFFFu);
		a0 += 2u;
		if (a0 > 0x1046FFu)
			a0 = 0x104540u;
		job_queue_read = a0;
		switch (d1_2)
		{
		case 0:
			a6 = fill_test_screen_layers((uint8_t)command_data_byte, a6);
			break;
		case 4:
			a6 = render_score_digits(command_data_byte);
			break;
		case 8:
			set_score_digit_palette((uint8_t)command_data_byte);
			break;
		case 12:
			set_score_extra_value((uint8_t)command_data_byte);
			break;
		case 16:
			update_bonus_score_display((uint8_t)command_data_byte, &ignored_5, &ignored_8, &ignored_2, &dip_switch_data, &a6);
			break;
		case 20:
			reset_score_caches((uint8_t)command_data_byte);
			break;
		case 24:
			draw_scoreboard_entries((uint8_t)command_data_byte, &dip_switch_data, &a6);
			break;
		case 28:
			execute_display_command_list((uint8_t)command_data_byte, &d0, &dip_switch_data, &a6);
			break;
		case 32:
			update_wave_display((uint8_t)command_data_byte, &dip_switch_data, &a6);
			break;
		case 36:
			expand_text_block(command_data_byte, &dip_switch_data, &a6);
			break;
		case 40:
			load_stage_text_entry(&dip_switch_data, &a6);
			break;
		case 44:
			draw_score_line(&dip_switch_data, &a6);
			break;
		case 48:
			draw_stage_score_header((uint8_t)command_data_byte, &dip_switch_data, &a6);
			break;
		case 52:
			clear_text_buffer();
			break;
		case 56:
			a6 = draw_test_mode_record_entry();
			break;
		case 60:
			draw_stage_score_digits(command_data_byte, &dip_switch_data, &a6);
			break;
		case 64:
			draw_stage_text_block((uint8_t)command_data_byte, &dip_switch_data, &a6);
			break;
		case 68:
		case 92:
			a6 = fill_text_tile_rows((uint8_t)command_data_byte);
			break;
		case 72:
			accumulate_scroll_offsets(&d0, &dip_switch_data, &a6);
			break;
		case 76:
			render_scroll_phases(&d0, &ignored_7, &ignored_4, &ignored_5, &ignored_8, &ignored_2, &ignored_6, &dip_switch_data, &a6);
			break;
		case 80:
			init_scroll_layer_display(command_data_byte, &d0, &dip_switch_data, &a6);
			break;
		case 84:
			setup_wave_stage_scene(command_data_byte, &d0, &dip_switch_data, &a6);
			break;
		case 88:
			a6 = fill_screen_tile_background((uint8_t)command_data_byte);
			break;
		case 96:
			init_stage_display(command_data_byte, &d0, &dip_switch_data, &a6);
			break;
		case 100:
			a6 = decompress_tile_data(command_data_byte);
			break;
		case 104:
			init_display_for_stage(command_data_byte, &d0, &a6);
			break;
		case 108:
			init_display_with_protection(command_data_byte, &d0, &a6);
			break;
		case 112:
			load_graphics_table(&d0, &a6);
			break;
		case 116:
			send_wave_intro_data(&d0, &dip_switch_data, &a6);
			break;
		case 120:
			run_wave_command_handler(command_data_byte, &d0, &dip_switch_data, &a6);
			break;
		case 124:
			dispatch_wave_setup_phase(&d0, &dip_switch_data, &a6);
			break;
		case 128:
			dispatch_wave_command_phase(&d0, &dip_switch_data, &a6);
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
	second_probe_x_0_15 = 0u;
	probe_tile_number_8_15 = 0u;
	*p_value_four = 0u;
	*p_value_five = 0u;
	fetch_x_offset_16_31 = 0u;
	*p_value_seven = 0u;
	script_arguments = 0u;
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
	uint16_t rows_left = 0;
	uint32_t fill_cursor = 0, fill_cursor_2 = 0, fill_cursor_3 = 0, fill_cursor_4 = 0, fill_cursor_5 = 0, fill_cursor_6 = 0, fill_cursor_7 = 0, fill_cursor_8 = 0, fill_cursor_9 = 0, fill_cursor_10 = 0, fill_cursor_11 = 0, fill_cursor_12 = 0, fill_cursor_13 = 0, fill_cursor_14 = 0, fill_cursor_15 = 0, fill_cursor_16 = 0, fill_cursor_17 = 0, fill_cursor_18 = 0, fill_cursor_19 = 0, fill_cursor_20 = 0, fill_cursor_21 = 0, fill_cursor_22 = 0, fill_cursor_23 = 0, fill_cursor_24 = 0, fill_cursor_25 = 0, fill_cursor_26 = 0, fill_cursor_27 = 0, fill_cursor_28 = 0, fill_cursor_29 = 0, fill_cursor_30 = 0, fill_cursor_31 = 0, fill_cursor_32 = 0, fill_cursor_33 = 0, fill_cursor_34 = 0, fill_cursor_35 = 0, fill_cursor_36 = 0, fill_cursor_37 = 0, fill_cursor_38 = 0, fill_cursor_39 = 0, fill_cursor_40 = 0, fill_cursor_41 = 0, fill_cursor_42 = 0, fill_cursor_43 = 0, fill_cursor_44 = 0, fill_cursor_45 = 0, fill_cursor_46 = 0, fill_cursor_47 = 0, fill_cursor_48 = 0, fill_cursor_49 = 0, fill_cursor_50 = 0, fill_cursor_51 = 0, fill_cursor_52 = 0, fill_cursor_53 = 0, fill_cursor_54 = 0, fill_cursor_55 = 0, fill_cursor_56 = 0, fill_cursor_57 = 0, fill_cursor_58 = 0, fill_cursor_59 = 0, fill_cursor_60 = 0, fill_cursor_61 = 0, fill_cursor_62 = 0, fill_cursor_63 = 0, fill_cursor_64 = 0;

	do
	{
		fill_cursor = destination - 4u;
		mem_write16(fill_cursor + 2u, value8);
		mem_write16(fill_cursor, value8 >> 16);
		fill_cursor_2 = fill_cursor - 4u;
		mem_write16(fill_cursor_2 + 2u, value7);
		mem_write16(fill_cursor_2, value7 >> 16);
		fill_cursor_3 = fill_cursor_2 - 4u;
		mem_write16(fill_cursor_3 + 2u, value6);
		mem_write16(fill_cursor_3, value6 >> 16);
		fill_cursor_4 = fill_cursor_3 - 4u;
		mem_write16(fill_cursor_4 + 2u, value5);
		mem_write16(fill_cursor_4, value5 >> 16);
		fill_cursor_5 = fill_cursor_4 - 4u;
		mem_write16(fill_cursor_5 + 2u, value4);
		mem_write16(fill_cursor_5, value4 >> 16);
		fill_cursor_6 = fill_cursor_5 - 4u;
		mem_write16(fill_cursor_6 + 2u, value3);
		mem_write16(fill_cursor_6, value3 >> 16);
		fill_cursor_7 = fill_cursor_6 - 4u;
		mem_write16(fill_cursor_7 + 2u, value2);
		mem_write16(fill_cursor_7, value2 >> 16);
		fill_cursor_8 = fill_cursor_7 - 4u;
		mem_write16(fill_cursor_8 + 2u, value1);
		mem_write16(fill_cursor_8, value1 >> 16);
		fill_cursor_9 = fill_cursor_8 - 4u;
		mem_write16(fill_cursor_9 + 2u, value8);
		mem_write16(fill_cursor_9, value8 >> 16);
		fill_cursor_10 = fill_cursor_9 - 4u;
		mem_write16(fill_cursor_10 + 2u, value7);
		mem_write16(fill_cursor_10, value7 >> 16);
		fill_cursor_11 = fill_cursor_10 - 4u;
		mem_write16(fill_cursor_11 + 2u, value6);
		mem_write16(fill_cursor_11, value6 >> 16);
		fill_cursor_12 = fill_cursor_11 - 4u;
		mem_write16(fill_cursor_12 + 2u, value5);
		mem_write16(fill_cursor_12, value5 >> 16);
		fill_cursor_13 = fill_cursor_12 - 4u;
		mem_write16(fill_cursor_13 + 2u, value4);
		mem_write16(fill_cursor_13, value4 >> 16);
		fill_cursor_14 = fill_cursor_13 - 4u;
		mem_write16(fill_cursor_14 + 2u, value3);
		mem_write16(fill_cursor_14, value3 >> 16);
		fill_cursor_15 = fill_cursor_14 - 4u;
		mem_write16(fill_cursor_15 + 2u, value2);
		mem_write16(fill_cursor_15, value2 >> 16);
		fill_cursor_16 = fill_cursor_15 - 4u;
		mem_write16(fill_cursor_16 + 2u, value1);
		mem_write16(fill_cursor_16, value1 >> 16);
		fill_cursor_17 = fill_cursor_16 - 4u;
		mem_write16(fill_cursor_17 + 2u, value8);
		mem_write16(fill_cursor_17, value8 >> 16);
		fill_cursor_18 = fill_cursor_17 - 4u;
		mem_write16(fill_cursor_18 + 2u, value7);
		mem_write16(fill_cursor_18, value7 >> 16);
		fill_cursor_19 = fill_cursor_18 - 4u;
		mem_write16(fill_cursor_19 + 2u, value6);
		mem_write16(fill_cursor_19, value6 >> 16);
		fill_cursor_20 = fill_cursor_19 - 4u;
		mem_write16(fill_cursor_20 + 2u, value5);
		mem_write16(fill_cursor_20, value5 >> 16);
		fill_cursor_21 = fill_cursor_20 - 4u;
		mem_write16(fill_cursor_21 + 2u, value4);
		mem_write16(fill_cursor_21, value4 >> 16);
		fill_cursor_22 = fill_cursor_21 - 4u;
		mem_write16(fill_cursor_22 + 2u, value3);
		mem_write16(fill_cursor_22, value3 >> 16);
		fill_cursor_23 = fill_cursor_22 - 4u;
		mem_write16(fill_cursor_23 + 2u, value2);
		mem_write16(fill_cursor_23, value2 >> 16);
		fill_cursor_24 = fill_cursor_23 - 4u;
		mem_write16(fill_cursor_24 + 2u, value1);
		mem_write16(fill_cursor_24, value1 >> 16);
		fill_cursor_25 = fill_cursor_24 - 4u;
		mem_write16(fill_cursor_25 + 2u, value8);
		mem_write16(fill_cursor_25, value8 >> 16);
		fill_cursor_26 = fill_cursor_25 - 4u;
		mem_write16(fill_cursor_26 + 2u, value7);
		mem_write16(fill_cursor_26, value7 >> 16);
		fill_cursor_27 = fill_cursor_26 - 4u;
		mem_write16(fill_cursor_27 + 2u, value6);
		mem_write16(fill_cursor_27, value6 >> 16);
		fill_cursor_28 = fill_cursor_27 - 4u;
		mem_write16(fill_cursor_28 + 2u, value5);
		mem_write16(fill_cursor_28, value5 >> 16);
		fill_cursor_29 = fill_cursor_28 - 4u;
		mem_write16(fill_cursor_29 + 2u, value4);
		mem_write16(fill_cursor_29, value4 >> 16);
		fill_cursor_30 = fill_cursor_29 - 4u;
		mem_write16(fill_cursor_30 + 2u, value3);
		mem_write16(fill_cursor_30, value3 >> 16);
		fill_cursor_31 = fill_cursor_30 - 4u;
		mem_write16(fill_cursor_31 + 2u, value2);
		mem_write16(fill_cursor_31, value2 >> 16);
		fill_cursor_32 = fill_cursor_31 - 4u;
		mem_write16(fill_cursor_32 + 2u, value1);
		mem_write16(fill_cursor_32, value1 >> 16);
		fill_cursor_33 = fill_cursor_32 - 4u;
		mem_write16(fill_cursor_33 + 2u, value8);
		mem_write16(fill_cursor_33, value8 >> 16);
		fill_cursor_34 = fill_cursor_33 - 4u;
		mem_write16(fill_cursor_34 + 2u, value7);
		mem_write16(fill_cursor_34, value7 >> 16);
		fill_cursor_35 = fill_cursor_34 - 4u;
		mem_write16(fill_cursor_35 + 2u, value6);
		mem_write16(fill_cursor_35, value6 >> 16);
		fill_cursor_36 = fill_cursor_35 - 4u;
		mem_write16(fill_cursor_36 + 2u, value5);
		mem_write16(fill_cursor_36, value5 >> 16);
		fill_cursor_37 = fill_cursor_36 - 4u;
		mem_write16(fill_cursor_37 + 2u, value4);
		mem_write16(fill_cursor_37, value4 >> 16);
		fill_cursor_38 = fill_cursor_37 - 4u;
		mem_write16(fill_cursor_38 + 2u, value3);
		mem_write16(fill_cursor_38, value3 >> 16);
		fill_cursor_39 = fill_cursor_38 - 4u;
		mem_write16(fill_cursor_39 + 2u, value2);
		mem_write16(fill_cursor_39, value2 >> 16);
		fill_cursor_40 = fill_cursor_39 - 4u;
		mem_write16(fill_cursor_40 + 2u, value1);
		mem_write16(fill_cursor_40, value1 >> 16);
		fill_cursor_41 = fill_cursor_40 - 4u;
		mem_write16(fill_cursor_41 + 2u, value8);
		mem_write16(fill_cursor_41, value8 >> 16);
		fill_cursor_42 = fill_cursor_41 - 4u;
		mem_write16(fill_cursor_42 + 2u, value7);
		mem_write16(fill_cursor_42, value7 >> 16);
		fill_cursor_43 = fill_cursor_42 - 4u;
		mem_write16(fill_cursor_43 + 2u, value6);
		mem_write16(fill_cursor_43, value6 >> 16);
		fill_cursor_44 = fill_cursor_43 - 4u;
		mem_write16(fill_cursor_44 + 2u, value5);
		mem_write16(fill_cursor_44, value5 >> 16);
		fill_cursor_45 = fill_cursor_44 - 4u;
		mem_write16(fill_cursor_45 + 2u, value4);
		mem_write16(fill_cursor_45, value4 >> 16);
		fill_cursor_46 = fill_cursor_45 - 4u;
		mem_write16(fill_cursor_46 + 2u, value3);
		mem_write16(fill_cursor_46, value3 >> 16);
		fill_cursor_47 = fill_cursor_46 - 4u;
		mem_write16(fill_cursor_47 + 2u, value2);
		mem_write16(fill_cursor_47, value2 >> 16);
		fill_cursor_48 = fill_cursor_47 - 4u;
		mem_write16(fill_cursor_48 + 2u, value1);
		mem_write16(fill_cursor_48, value1 >> 16);
		fill_cursor_49 = fill_cursor_48 - 4u;
		mem_write16(fill_cursor_49 + 2u, value8);
		mem_write16(fill_cursor_49, value8 >> 16);
		fill_cursor_50 = fill_cursor_49 - 4u;
		mem_write16(fill_cursor_50 + 2u, value7);
		mem_write16(fill_cursor_50, value7 >> 16);
		fill_cursor_51 = fill_cursor_50 - 4u;
		mem_write16(fill_cursor_51 + 2u, value6);
		mem_write16(fill_cursor_51, value6 >> 16);
		fill_cursor_52 = fill_cursor_51 - 4u;
		mem_write16(fill_cursor_52 + 2u, value5);
		mem_write16(fill_cursor_52, value5 >> 16);
		fill_cursor_53 = fill_cursor_52 - 4u;
		mem_write16(fill_cursor_53 + 2u, value4);
		mem_write16(fill_cursor_53, value4 >> 16);
		fill_cursor_54 = fill_cursor_53 - 4u;
		mem_write16(fill_cursor_54 + 2u, value3);
		mem_write16(fill_cursor_54, value3 >> 16);
		fill_cursor_55 = fill_cursor_54 - 4u;
		mem_write16(fill_cursor_55 + 2u, value2);
		mem_write16(fill_cursor_55, value2 >> 16);
		fill_cursor_56 = fill_cursor_55 - 4u;
		mem_write16(fill_cursor_56 + 2u, value1);
		mem_write16(fill_cursor_56, value1 >> 16);
		fill_cursor_57 = fill_cursor_56 - 4u;
		mem_write16(fill_cursor_57 + 2u, value8);
		mem_write16(fill_cursor_57, value8 >> 16);
		fill_cursor_58 = fill_cursor_57 - 4u;
		mem_write16(fill_cursor_58 + 2u, value7);
		mem_write16(fill_cursor_58, value7 >> 16);
		fill_cursor_59 = fill_cursor_58 - 4u;
		mem_write16(fill_cursor_59 + 2u, value6);
		mem_write16(fill_cursor_59, value6 >> 16);
		fill_cursor_60 = fill_cursor_59 - 4u;
		mem_write16(fill_cursor_60 + 2u, value5);
		mem_write16(fill_cursor_60, value5 >> 16);
		fill_cursor_61 = fill_cursor_60 - 4u;
		mem_write16(fill_cursor_61 + 2u, value4);
		mem_write16(fill_cursor_61, value4 >> 16);
		fill_cursor_62 = fill_cursor_61 - 4u;
		mem_write16(fill_cursor_62 + 2u, value3);
		mem_write16(fill_cursor_62, value3 >> 16);
		fill_cursor_63 = fill_cursor_62 - 4u;
		mem_write16(fill_cursor_63 + 2u, value2);
		mem_write16(fill_cursor_63, value2 >> 16);
		fill_cursor_64 = fill_cursor_63 - 4u;
		mem_write16(fill_cursor_64 + 2u, value1);
		mem_write16(fill_cursor_64, value1 >> 16);
		destination = fill_cursor_64;
		rows_left = count - 1u;
		count = rows_left;
	} while (rows_left != 0xFFFFu);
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
	uint16_t rows_left = 0;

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
		rows_left = count - 1u;
		count = rows_left;
	} while (rows_left != 0xFFFFu);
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
	uint32_t clear_result = 0, table = 0;

	do
	{
	} while ((io_read8(IO_1C0103) & 4u) != 0u);
	table = 0x184000u;
	count = 0x3Fu;
	clear_result = fill_word_table_with_zeros(count, table);
	return clear_result;
}

/* Fills the K053245 sprite RAM with an incrementing byte pattern across all 128 sprite slots. */
void clear_sprite_ram_pattern(void)
{
	uint8_t sprite_priority = 0;
	uint16_t count = 0;
	uint32_t object = 0;
	uint16_t remaining = 0;

	object = SPRITE_RAM;
	count = 0x7Fu;
	sprite_priority = 0u;
	do
	{
		OBJECT(object)->sprite_priority = sprite_priority;
		sprite_priority++;
		remaining = count - 1u;
		count = remaining;
		object += 0x80u;
	} while (remaining != 0xFFFFu);
}

/* Unused: Fills the K053245 sprite RAM with a decrementing byte pattern across all 128 sprite slots. */
void unreached_006326(void)
{
	uint16_t sprite_priority = 0;
	uint32_t object = 0;
	uint16_t next_priority = 0;

	object = SPRITE_RAM;
	sprite_priority = 0x7Fu;
	do
	{
		OBJECT(object)->sprite_priority = (uint8_t)sprite_priority;
		next_priority = sprite_priority - 1u;
		sprite_priority = next_priority;
		object += 0x80u;
	} while (next_priority != 0xFFFFu);
}

/* Clears a small block of the sprite buffer with zeros and resets the sprite write index. */
void clear_sprite_buffer_area(void)
{
	uint16_t count = 0;
	uint32_t table = 0;

	table = push_speed_x_ADDRESS;
	count = 0xCu;
	fill_word_table_with_zeros(count, table);
	protection_command = 0u;
}

/* Fills a 16-bit word table downward with zero pairs, clearing count entries of the buffer starting at
   the given address. */
uint32_t fill_word_table_with_zeros(uint16_t count, uint32_t table)
{
	uint32_t eighth_output = 0, fifth_output = 0, first_output = 0, fourth_output = 0, second_output = 0, seventh_output = 0, sixth_output = 0, third_output = 0;
	uint16_t rows_left = 0;
	uint32_t fill_cursor = 0, fill_cursor_2 = 0, fill_cursor_3 = 0, fill_cursor_4 = 0, fill_cursor_5 = 0, fill_cursor_6 = 0, fill_cursor_7 = 0, fill_cursor_8 = 0, fill_cursor_9 = 0, fill_cursor_10 = 0, fill_cursor_11 = 0, fill_cursor_12 = 0, fill_cursor_13 = 0, fill_cursor_14 = 0, fill_cursor_15 = 0, fill_cursor_16 = 0, fill_cursor_17 = 0, fill_cursor_18 = 0, fill_cursor_19 = 0, fill_cursor_20 = 0, fill_cursor_21 = 0, fill_cursor_22 = 0, fill_cursor_23 = 0, fill_cursor_24 = 0, fill_cursor_25 = 0, fill_cursor_26 = 0, fill_cursor_27 = 0, fill_cursor_28 = 0, fill_cursor_29 = 0, fill_cursor_30 = 0, fill_cursor_31 = 0, fill_cursor_32 = 0, fill_cursor_33 = 0, fill_cursor_34 = 0, fill_cursor_35 = 0, fill_cursor_36 = 0, fill_cursor_37 = 0, fill_cursor_38 = 0, fill_cursor_39 = 0, fill_cursor_40 = 0, fill_cursor_41 = 0, fill_cursor_42 = 0, fill_cursor_43 = 0, fill_cursor_44 = 0, fill_cursor_45 = 0, fill_cursor_46 = 0, fill_cursor_47 = 0, fill_cursor_48 = 0, fill_cursor_49 = 0, fill_cursor_50 = 0, fill_cursor_51 = 0, fill_cursor_52 = 0, fill_cursor_53 = 0, fill_cursor_54 = 0, fill_cursor_55 = 0, fill_cursor_56 = 0, fill_cursor_57 = 0, fill_cursor_58 = 0, fill_cursor_59 = 0, fill_cursor_60 = 0, fill_cursor_61 = 0, fill_cursor_62 = 0, fill_cursor_63 = 0, fill_cursor_64 = 0;

	zero_output_parameters(&first_output, &second_output, &third_output, &fourth_output, &fifth_output, &sixth_output, &seventh_output, &eighth_output);
	do
	{
		fill_cursor = table - 4u;
		mem_write16(fill_cursor + 2u, eighth_output);
		mem_write16(fill_cursor, eighth_output >> 16);
		fill_cursor_2 = fill_cursor - 4u;
		mem_write16(fill_cursor_2 + 2u, seventh_output);
		mem_write16(fill_cursor_2, seventh_output >> 16);
		fill_cursor_3 = fill_cursor_2 - 4u;
		mem_write16(fill_cursor_3 + 2u, sixth_output);
		mem_write16(fill_cursor_3, sixth_output >> 16);
		fill_cursor_4 = fill_cursor_3 - 4u;
		mem_write16(fill_cursor_4 + 2u, fifth_output);
		mem_write16(fill_cursor_4, fifth_output >> 16);
		fill_cursor_5 = fill_cursor_4 - 4u;
		mem_write16(fill_cursor_5 + 2u, fourth_output);
		mem_write16(fill_cursor_5, fourth_output >> 16);
		fill_cursor_6 = fill_cursor_5 - 4u;
		mem_write16(fill_cursor_6 + 2u, third_output);
		mem_write16(fill_cursor_6, third_output >> 16);
		fill_cursor_7 = fill_cursor_6 - 4u;
		mem_write16(fill_cursor_7 + 2u, second_output);
		mem_write16(fill_cursor_7, second_output >> 16);
		fill_cursor_8 = fill_cursor_7 - 4u;
		mem_write16(fill_cursor_8 + 2u, first_output);
		mem_write16(fill_cursor_8, first_output >> 16);
		fill_cursor_9 = fill_cursor_8 - 4u;
		mem_write16(fill_cursor_9 + 2u, eighth_output);
		mem_write16(fill_cursor_9, eighth_output >> 16);
		fill_cursor_10 = fill_cursor_9 - 4u;
		mem_write16(fill_cursor_10 + 2u, seventh_output);
		mem_write16(fill_cursor_10, seventh_output >> 16);
		fill_cursor_11 = fill_cursor_10 - 4u;
		mem_write16(fill_cursor_11 + 2u, sixth_output);
		mem_write16(fill_cursor_11, sixth_output >> 16);
		fill_cursor_12 = fill_cursor_11 - 4u;
		mem_write16(fill_cursor_12 + 2u, fifth_output);
		mem_write16(fill_cursor_12, fifth_output >> 16);
		fill_cursor_13 = fill_cursor_12 - 4u;
		mem_write16(fill_cursor_13 + 2u, fourth_output);
		mem_write16(fill_cursor_13, fourth_output >> 16);
		fill_cursor_14 = fill_cursor_13 - 4u;
		mem_write16(fill_cursor_14 + 2u, third_output);
		mem_write16(fill_cursor_14, third_output >> 16);
		fill_cursor_15 = fill_cursor_14 - 4u;
		mem_write16(fill_cursor_15 + 2u, second_output);
		mem_write16(fill_cursor_15, second_output >> 16);
		fill_cursor_16 = fill_cursor_15 - 4u;
		mem_write16(fill_cursor_16 + 2u, first_output);
		mem_write16(fill_cursor_16, first_output >> 16);
		fill_cursor_17 = fill_cursor_16 - 4u;
		mem_write16(fill_cursor_17 + 2u, eighth_output);
		mem_write16(fill_cursor_17, eighth_output >> 16);
		fill_cursor_18 = fill_cursor_17 - 4u;
		mem_write16(fill_cursor_18 + 2u, seventh_output);
		mem_write16(fill_cursor_18, seventh_output >> 16);
		fill_cursor_19 = fill_cursor_18 - 4u;
		mem_write16(fill_cursor_19 + 2u, sixth_output);
		mem_write16(fill_cursor_19, sixth_output >> 16);
		fill_cursor_20 = fill_cursor_19 - 4u;
		mem_write16(fill_cursor_20 + 2u, fifth_output);
		mem_write16(fill_cursor_20, fifth_output >> 16);
		fill_cursor_21 = fill_cursor_20 - 4u;
		mem_write16(fill_cursor_21 + 2u, fourth_output);
		mem_write16(fill_cursor_21, fourth_output >> 16);
		fill_cursor_22 = fill_cursor_21 - 4u;
		mem_write16(fill_cursor_22 + 2u, third_output);
		mem_write16(fill_cursor_22, third_output >> 16);
		fill_cursor_23 = fill_cursor_22 - 4u;
		mem_write16(fill_cursor_23 + 2u, second_output);
		mem_write16(fill_cursor_23, second_output >> 16);
		fill_cursor_24 = fill_cursor_23 - 4u;
		mem_write16(fill_cursor_24 + 2u, first_output);
		mem_write16(fill_cursor_24, first_output >> 16);
		fill_cursor_25 = fill_cursor_24 - 4u;
		mem_write16(fill_cursor_25 + 2u, eighth_output);
		mem_write16(fill_cursor_25, eighth_output >> 16);
		fill_cursor_26 = fill_cursor_25 - 4u;
		mem_write16(fill_cursor_26 + 2u, seventh_output);
		mem_write16(fill_cursor_26, seventh_output >> 16);
		fill_cursor_27 = fill_cursor_26 - 4u;
		mem_write16(fill_cursor_27 + 2u, sixth_output);
		mem_write16(fill_cursor_27, sixth_output >> 16);
		fill_cursor_28 = fill_cursor_27 - 4u;
		mem_write16(fill_cursor_28 + 2u, fifth_output);
		mem_write16(fill_cursor_28, fifth_output >> 16);
		fill_cursor_29 = fill_cursor_28 - 4u;
		mem_write16(fill_cursor_29 + 2u, fourth_output);
		mem_write16(fill_cursor_29, fourth_output >> 16);
		fill_cursor_30 = fill_cursor_29 - 4u;
		mem_write16(fill_cursor_30 + 2u, third_output);
		mem_write16(fill_cursor_30, third_output >> 16);
		fill_cursor_31 = fill_cursor_30 - 4u;
		mem_write16(fill_cursor_31 + 2u, second_output);
		mem_write16(fill_cursor_31, second_output >> 16);
		fill_cursor_32 = fill_cursor_31 - 4u;
		mem_write16(fill_cursor_32 + 2u, first_output);
		mem_write16(fill_cursor_32, first_output >> 16);
		fill_cursor_33 = fill_cursor_32 - 4u;
		mem_write16(fill_cursor_33 + 2u, eighth_output);
		mem_write16(fill_cursor_33, eighth_output >> 16);
		fill_cursor_34 = fill_cursor_33 - 4u;
		mem_write16(fill_cursor_34 + 2u, seventh_output);
		mem_write16(fill_cursor_34, seventh_output >> 16);
		fill_cursor_35 = fill_cursor_34 - 4u;
		mem_write16(fill_cursor_35 + 2u, sixth_output);
		mem_write16(fill_cursor_35, sixth_output >> 16);
		fill_cursor_36 = fill_cursor_35 - 4u;
		mem_write16(fill_cursor_36 + 2u, fifth_output);
		mem_write16(fill_cursor_36, fifth_output >> 16);
		fill_cursor_37 = fill_cursor_36 - 4u;
		mem_write16(fill_cursor_37 + 2u, fourth_output);
		mem_write16(fill_cursor_37, fourth_output >> 16);
		fill_cursor_38 = fill_cursor_37 - 4u;
		mem_write16(fill_cursor_38 + 2u, third_output);
		mem_write16(fill_cursor_38, third_output >> 16);
		fill_cursor_39 = fill_cursor_38 - 4u;
		mem_write16(fill_cursor_39 + 2u, second_output);
		mem_write16(fill_cursor_39, second_output >> 16);
		fill_cursor_40 = fill_cursor_39 - 4u;
		mem_write16(fill_cursor_40 + 2u, first_output);
		mem_write16(fill_cursor_40, first_output >> 16);
		fill_cursor_41 = fill_cursor_40 - 4u;
		mem_write16(fill_cursor_41 + 2u, eighth_output);
		mem_write16(fill_cursor_41, eighth_output >> 16);
		fill_cursor_42 = fill_cursor_41 - 4u;
		mem_write16(fill_cursor_42 + 2u, seventh_output);
		mem_write16(fill_cursor_42, seventh_output >> 16);
		fill_cursor_43 = fill_cursor_42 - 4u;
		mem_write16(fill_cursor_43 + 2u, sixth_output);
		mem_write16(fill_cursor_43, sixth_output >> 16);
		fill_cursor_44 = fill_cursor_43 - 4u;
		mem_write16(fill_cursor_44 + 2u, fifth_output);
		mem_write16(fill_cursor_44, fifth_output >> 16);
		fill_cursor_45 = fill_cursor_44 - 4u;
		mem_write16(fill_cursor_45 + 2u, fourth_output);
		mem_write16(fill_cursor_45, fourth_output >> 16);
		fill_cursor_46 = fill_cursor_45 - 4u;
		mem_write16(fill_cursor_46 + 2u, third_output);
		mem_write16(fill_cursor_46, third_output >> 16);
		fill_cursor_47 = fill_cursor_46 - 4u;
		mem_write16(fill_cursor_47 + 2u, second_output);
		mem_write16(fill_cursor_47, second_output >> 16);
		fill_cursor_48 = fill_cursor_47 - 4u;
		mem_write16(fill_cursor_48 + 2u, first_output);
		mem_write16(fill_cursor_48, first_output >> 16);
		fill_cursor_49 = fill_cursor_48 - 4u;
		mem_write16(fill_cursor_49 + 2u, eighth_output);
		mem_write16(fill_cursor_49, eighth_output >> 16);
		fill_cursor_50 = fill_cursor_49 - 4u;
		mem_write16(fill_cursor_50 + 2u, seventh_output);
		mem_write16(fill_cursor_50, seventh_output >> 16);
		fill_cursor_51 = fill_cursor_50 - 4u;
		mem_write16(fill_cursor_51 + 2u, sixth_output);
		mem_write16(fill_cursor_51, sixth_output >> 16);
		fill_cursor_52 = fill_cursor_51 - 4u;
		mem_write16(fill_cursor_52 + 2u, fifth_output);
		mem_write16(fill_cursor_52, fifth_output >> 16);
		fill_cursor_53 = fill_cursor_52 - 4u;
		mem_write16(fill_cursor_53 + 2u, fourth_output);
		mem_write16(fill_cursor_53, fourth_output >> 16);
		fill_cursor_54 = fill_cursor_53 - 4u;
		mem_write16(fill_cursor_54 + 2u, third_output);
		mem_write16(fill_cursor_54, third_output >> 16);
		fill_cursor_55 = fill_cursor_54 - 4u;
		mem_write16(fill_cursor_55 + 2u, second_output);
		mem_write16(fill_cursor_55, second_output >> 16);
		fill_cursor_56 = fill_cursor_55 - 4u;
		mem_write16(fill_cursor_56 + 2u, first_output);
		mem_write16(fill_cursor_56, first_output >> 16);
		fill_cursor_57 = fill_cursor_56 - 4u;
		mem_write16(fill_cursor_57 + 2u, eighth_output);
		mem_write16(fill_cursor_57, eighth_output >> 16);
		fill_cursor_58 = fill_cursor_57 - 4u;
		mem_write16(fill_cursor_58 + 2u, seventh_output);
		mem_write16(fill_cursor_58, seventh_output >> 16);
		fill_cursor_59 = fill_cursor_58 - 4u;
		mem_write16(fill_cursor_59 + 2u, sixth_output);
		mem_write16(fill_cursor_59, sixth_output >> 16);
		fill_cursor_60 = fill_cursor_59 - 4u;
		mem_write16(fill_cursor_60 + 2u, fifth_output);
		mem_write16(fill_cursor_60, fifth_output >> 16);
		fill_cursor_61 = fill_cursor_60 - 4u;
		mem_write16(fill_cursor_61 + 2u, fourth_output);
		mem_write16(fill_cursor_61, fourth_output >> 16);
		fill_cursor_62 = fill_cursor_61 - 4u;
		mem_write16(fill_cursor_62 + 2u, third_output);
		mem_write16(fill_cursor_62, third_output >> 16);
		fill_cursor_63 = fill_cursor_62 - 4u;
		mem_write16(fill_cursor_63 + 2u, second_output);
		mem_write16(fill_cursor_63, second_output >> 16);
		fill_cursor_64 = fill_cursor_63 - 4u;
		mem_write16(fill_cursor_64 + 2u, first_output);
		mem_write16(fill_cursor_64, first_output >> 16);
		table = fill_cursor_64;
		rows_left = count - 1u;
		count = rows_left;
	} while (rows_left != 0xFFFFu);
	return seventh_output;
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
	uint32_t eighth_output = 0, fifth_output = 0, first_output = 0, fourth_output = 0, second_output = 0, seventh_output = 0, sixth_output = 0, sprite_ram_cursor = 0, third_output = 0;
	uint16_t remaining_blocks = 0;
	uint32_t block_addr_minus = 0, block_addr_minus_8 = 0, block_addr_minus_c = 0, block_addr_minus_10 = 0, block_addr_minus_14 = 0, block_addr_minus_18 = 0, block_addr_minus_1c = 0, block_addr_minus_20 = 0, block_addr_minus_3c = 0, block_addr_minus_40 = 0, block_addr_minus_44 = 0, block_addr_minus_48 = 0, block_addr_minus_4c = 0, block_addr_minus_50 = 0, block_addr_minus_54 = 0, block_addr_minus_58 = 0;

	sprite_ram_cursor = 0x104A00u;
	count = 0xAu;
	zero_output_parameters(&first_output, &second_output, &third_output, &fourth_output, &fifth_output, &sixth_output, &seventh_output, &eighth_output);
	do
	{
		block_addr_minus = sprite_ram_cursor - 4u;
		mem_write16(block_addr_minus + 2u, eighth_output);
		mem_write16(block_addr_minus, eighth_output >> 16);
		block_addr_minus_8 = block_addr_minus - 4u;
		mem_write16(block_addr_minus_8 + 2u, seventh_output);
		mem_write16(block_addr_minus_8, seventh_output >> 16);
		block_addr_minus_c = block_addr_minus_8 - 4u;
		mem_write16(block_addr_minus_c + 2u, sixth_output);
		mem_write16(block_addr_minus_c, sixth_output >> 16);
		block_addr_minus_10 = block_addr_minus_c - 4u;
		mem_write16(block_addr_minus_10 + 2u, fifth_output);
		mem_write16(block_addr_minus_10, fifth_output >> 16);
		block_addr_minus_14 = block_addr_minus_10 - 4u;
		mem_write16(block_addr_minus_14 + 2u, fourth_output);
		mem_write16(block_addr_minus_14, fourth_output >> 16);
		block_addr_minus_18 = block_addr_minus_14 - 4u;
		mem_write16(block_addr_minus_18 + 2u, third_output);
		mem_write16(block_addr_minus_18, third_output >> 16);
		block_addr_minus_1c = block_addr_minus_18 - 4u;
		mem_write16(block_addr_minus_1c + 2u, second_output);
		mem_write16(block_addr_minus_1c, second_output >> 16);
		block_addr_minus_20 = block_addr_minus_1c - 4u;
		mem_write16(block_addr_minus_20 + 2u, first_output);
		mem_write16(block_addr_minus_20, first_output >> 16);
		block_addr_minus_3c = block_addr_minus_20 - 4u;
		mem_write16(block_addr_minus_3c + 2u, eighth_output);
		mem_write16(block_addr_minus_3c, eighth_output >> 16);
		block_addr_minus_40 = block_addr_minus_3c - 4u;
		mem_write16(block_addr_minus_40 + 2u, seventh_output);
		mem_write16(block_addr_minus_40, seventh_output >> 16);
		block_addr_minus_44 = block_addr_minus_40 - 4u;
		mem_write16(block_addr_minus_44 + 2u, sixth_output);
		mem_write16(block_addr_minus_44, sixth_output >> 16);
		block_addr_minus_48 = block_addr_minus_44 - 4u;
		mem_write16(block_addr_minus_48 + 2u, fifth_output);
		mem_write16(block_addr_minus_48, fifth_output >> 16);
		block_addr_minus_4c = block_addr_minus_48 - 4u;
		mem_write16(block_addr_minus_4c + 2u, fourth_output);
		mem_write16(block_addr_minus_4c, fourth_output >> 16);
		block_addr_minus_50 = block_addr_minus_4c - 4u;
		mem_write16(block_addr_minus_50 + 2u, third_output);
		mem_write16(block_addr_minus_50, third_output >> 16);
		block_addr_minus_54 = block_addr_minus_50 - 4u;
		mem_write16(block_addr_minus_54 + 2u, second_output);
		mem_write16(block_addr_minus_54, second_output >> 16);
		block_addr_minus_58 = block_addr_minus_54 - 4u;
		mem_write16(block_addr_minus_58 + 2u, first_output);
		mem_write16(block_addr_minus_58, first_output >> 16);
		sprite_ram_cursor = block_addr_minus_58;
		remaining_blocks = count - 1u;
		count = remaining_blocks;
	} while (remaining_blocks != 0xFFFFu);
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
	target_address = stage_number_ADDRESS;
	probe_x_8_15 = 0x7Fu;
	fill_memory_pattern(count, target_address);
}

/* Fills a one-byte slot and then a fifty-two byte payload with a decrementing byte pattern, handing back
   the payload result. */
void fill_first_data_block(uint32_t *p_count, uint32_t *p_result)
{
	uint8_t count = 0;
	uint32_t target_address = 0;

	count = 1u;
	target_address = p1_lives_ADDRESS;
	probe_x_8_15 = 1u;
	fill_memory_pattern(count, target_address);
	*p_count = 0x34u;
	target_address = p1_continue_timer_ADDRESS;
	probe_x_8_15 = 0x34u;
	*p_result = fill_memory_pattern((uint16_t)*p_count, target_address);
}

/* Fills a one-byte slot and then a fifty-two byte payload with a decrementing byte pattern, handing back
   the payload result. */
void fill_second_data_block(uint32_t *p_count, uint32_t *p_result)
{
	uint8_t count = 0;
	uint32_t target_address = 0;

	count = 1u;
	target_address = p2_lives_ADDRESS;
	probe_x_8_15 = 1u;
	fill_memory_pattern(count, target_address);
	*p_count = 0x34u;
	target_address = p2_continue_timer_ADDRESS;
	probe_x_8_15 = 0x34u;
	*p_result = fill_memory_pattern((uint16_t)*p_count, target_address);
}

/* Fills a one-byte slot and then a fifty-two byte payload with a decrementing byte pattern, handing back
   the payload result. */
void fill_third_data_block(uint32_t *p_count, uint32_t *p_result)
{
	uint8_t count = 0;
	uint32_t target_address = 0;

	count = 1u;
	target_address = p3_lives_ADDRESS;
	probe_x_8_15 = 1u;
	fill_memory_pattern(count, target_address);
	*p_count = 0x34u;
	target_address = p3_continue_timer_ADDRESS;
	probe_x_8_15 = 0x34u;
	*p_result = fill_memory_pattern((uint16_t)*p_count, target_address);
}

/* Fills a one-byte slot and then a fifty-two byte payload with a decrementing byte pattern, handing back
   the payload result. */
void fill_fourth_data_block(uint32_t *p_count, uint32_t *p_result)
{
	uint8_t count = 0;
	uint32_t target_address = 0;

	count = 1u;
	target_address = p4_lives_ADDRESS;
	probe_x_8_15 = 1u;
	fill_memory_pattern(count, target_address);
	*p_count = 0x34u;
	target_address = p4_continue_timer_ADDRESS;
	probe_x_8_15 = 0x34u;
	*p_result = fill_memory_pattern((uint16_t)*p_count, target_address);
}

/* Writes a decrementing byte pattern into memory starting at the given address, using the high byte of
   the counter from a global register. */
uint32_t fill_memory_pattern(uint16_t count, uint32_t target_address)
{
	uint32_t fill_byte = 0;
	uint16_t pattern_counter = 0;

	fill_byte = 0u;
	do
	{
		mem_write8(target_address, fill_byte);
		pattern_counter = ((count & ~0xFF00u) | (probe_x_8_15 & 0xFF00u)) - 1u;
		count = pattern_counter;
		probe_x_8_15 = count;
		target_address++;
	} while (pattern_counter != 0xFFFFu);
	probe_y_0_15 = fill_byte;
	return fill_byte;
}
