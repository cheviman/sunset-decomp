/**
 *    Name:        system/frame.c
 *    Description: the VBLANK interrupt and the frame's work: the inputs, the game's states and the frame's jobs
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    09-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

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
	uint32_t tile_write_addr = 0;
	uint16_t rows_left = 0;

	tile_write_addr = TILE_RAM + 0x11Au;
	count = 0x1Bu;
	do
	{
		io_write8(tile_write_addr, 0u);
		io_write8(tile_write_addr + 1u, pattern_byte);
		tile_write_addr += 0x80u;
		rows_left = count - 1u;
		count = rows_left;
	} while (rows_left != 0xFFFFu);
}

/* Runs one main game frame: clears a tile flag, processes wave triggers, halts and restores the CPU,
   reads inputs, updates video layers, waits for the watchdog, then dispatches the current game mode. */
void run_main_frame_loop(void)
{
	uint8_t command = 0, sixth_input_value = 0;
	uint32_t input_state_a = 0, input_state_b = 0, input_state_c = 0, input_state_d = 0, saved_sound_command = 0, sprite_control_word = 0;
	uint32_t saved_script_arguments = 0, saved_nearby_player = 0, stack = 0, stack_28 = 0, stack_2C = 0, stack_30 = 0, stack_34 = 0, stack_38 = 0, stack_3C = 0;
	uint8_t watchdog_status = 0;

	stack_3C = (probe_x_0_7 & 0xFFu) | (probe_x_8_15 & 0xFF00u) | (probe_x_16_31 & ~0xFFFFu);
	stack_38 = (probe_y_0_15 & 0xFFFFu) | (probe_y_16_31 & ~0xFFFFu);
	stack_34 = (second_probe_x_0_15 & 0xFFFFu) | (second_probe_x_16_31 & ~0xFFFFu);
	stack_30 = (probe_tile_number_0_7 & 0xFFu) | (probe_tile_number_8_15 & 0xFF00u) | (probe_tile_number_16_31 & ~0xFFFFu);
	stack_2C = (probe_tile_kind_0_15 & 0xFFFFu) | (probe_tile_kind_16_31 & ~0xFFFFu);
	stack_28 = (ground_distance_0_7 & 0xFFu) | (ground_distance_8_31 & ~0xFFu);
	stack = (fetch_x_offset_0_7 & 0xFFu) | (fetch_x_offset_8_15 & 0xFF00u) | (fetch_x_offset_16_31 & ~0xFFFFu);
	saved_nearby_player = nearby_player;
	saved_script_arguments = script_arguments;
	tile_chip_control &= ~4u;
	io_write8(TILES_603A00, tile_chip_control);
	watchdog_status = io_read8(IO_1C0401);
	shift_input_history();
	process_wave_triggers();
	halt_cpu();
	sprite_control_word = stack_3C;
	probe_y_0_15 = stack_38;
	second_probe_x_0_15 = stack_34;
	probe_tile_number_8_15 = stack_30;
	probe_tile_kind_0_15 = stack_2C;
	ground_distance_0_7 = stack_28;
	saved_sound_command = stack;
	fetch_x_offset_0_7 = saved_sound_command;
	fetch_x_offset_16_31 = saved_sound_command;
	nearby_player = saved_nearby_player;
	script_arguments = saved_script_arguments;
	tile_chip_control |= 4u;
	io_write8(TILES_603A00, tile_chip_control);
	if (vblank_busy != 0u)
	{
		return_from_exception();
		return;
	}
	vblank_busy = 0xFFu;
	io_write8(SPRITE_CONTROL_5A000C, sprite_control_word);
	write_status(STATUS_MASK(0u));
	probe_x_0_7 = sprite_control_word;
	probe_x_8_15 = sprite_control_word;
	take_interrupts();
	vblank_count++;
	command = (uint8_t)(fetch_x_offset_0_7 & 0xFFu);
	dequeue_sound_byte(command);
	input_state_a = probe_y_0_15 & 0xFFFFu;
	input_state_b = second_probe_x_0_15 & 0xFF00u;
	input_state_c = probe_tile_number_8_15 & 0xFF00u;
	input_state_d = probe_tile_kind_0_15 & 0xFFFFu;
	sixth_input_value = (uint8_t)(ground_distance_0_7 & 0xFFu);
	read_and_shift_inputs(sixth_input_value, &sprite_control_word, &input_state_a, &input_state_b, &input_state_c, &input_state_d);
	probe_x_8_15 = sprite_control_word;
	probe_y_0_15 = input_state_a;
	second_probe_x_0_15 = input_state_b & 0xFF00u;
	probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFFu) | (input_state_d & 0xFFu);
	update_video_layers();
	vblank_cleared_hold = 0u;
	do
	{
	} while ((io_read8(IO_1C0103) & 4u) != 0u);
	switch ((uint32_t)(int8_t)game_mode)
	{
	case 0:
		dispatch_wave_state();
		break;
	case 1:
		dispatch_score_screen_state(sprite_control_word, input_state_a, input_state_b, input_state_c, input_state_d);
		break;
	case 2:
		dispatch_stage_setup_state(sprite_control_word, input_state_a, input_state_b, input_state_c, input_state_d);
		break;
	case 3:
		dispatch_wave_state_by_phase();
		break;
	}
	credits_this_frame = 0u;
	vblank_busy = 0u;
}

/* Shifts the saved input port readings down a history chain, pushing the current inverted input port
   byte as the newest entry. */
void shift_input_history(void)
{
	coin_inputs_oldest = coin_inputs_before;
	coin_inputs_before = coin_inputs_last;
	coin_inputs_last = coin_inputs;
	coin_inputs = ~io_read8(IO_1C0101);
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
	uint8_t player1_controls = 0, player2_controls = 0;
	uint32_t fifth_input_sign_extended = 0, first_input_sign_extended = 0, fourth_input_sign_extended = 0, second_input_sign_extended = 0, third_input_sign_extended = 0;
	uint16_t stack = 0, stack_4 = 0, stack_6 = 0, stack_8 = 0, stack_A = 0, stack_C = 0;

	system_inputs_oldest = system_inputs_before;
	system_inputs_before = system_inputs_last;
	system_inputs_last = system_inputs;
	board_inputs_oldest = board_inputs_before;
	board_inputs_before = board_inputs_last;
	board_inputs_last = board_inputs;
	controls_three_frames_ago = controls_two_frames_ago;
	controls_two_frames_ago = (((uint32_t)p1_controls_last << 24u) | ((uint32_t)p2_controls_last << 16u) | ((uint32_t)p3_controls_last << 8u) | p4_controls_last);
	p1_controls_last = p1_controls;
	p2_controls_last = p2_controls;
	p3_controls_last = p3_controls;
	p4_controls_last = p4_controls;
	stack_C = first_input_value;
	stack_A = second_input_value;
	stack_8 = third_input_value;
	stack_6 = fourth_input_value;
	stack_4 = fifth_input_value;
	stack = sixth_input_value;
	system_inputs = ~io_read8(IO_1C0101);
	player1_controls = (uint8_t)~io_read8(IO_1C0001);
	p1_controls = player1_controls;
	player2_controls = (uint8_t)~io_read8(IO_1C0003);
	p2_controls = player2_controls;
	random_input_mix += player1_controls + player2_controls;
	p3_controls = ~io_read8(IO_1C0005);
	p4_controls = ~io_read8(IO_1C0007);
	board_inputs = ~io_read8(IO_1C0103);
	first_input_sign_extended = (int16_t)stack_C;
	second_input_sign_extended = (int16_t)stack_A;
	third_input_sign_extended = (int16_t)stack_8;
	fourth_input_sign_extended = (int16_t)stack_6;
	fifth_input_sign_extended = (int16_t)stack_4;
	probe_tile_kind_0_15 = fifth_input_sign_extended;
	ground_distance_0_7 = (int16_t)stack;
	*p_first_input_value = first_input_sign_extended;
	*p_second_input_value = second_input_sign_extended;
	*p_third_input_value = third_input_sign_extended;
	*p_fourth_input_value = fourth_input_sign_extended;
	*p_fifth_input_value = fifth_input_sign_extended;
}

/* Writes scroll and layer registers for both K052109 planes, uploading sprite pattern data when the
   alternate mode flag is set. */
void update_video_layers(void)
{
	uint32_t dest_sprite_ram = 0, first_source_table = 0, second_source_table = 0, third_source_table = 0;

	if ((layer_a_scroll_flags & 4u) == 0u)
	{
		io_write8(TILES_603402, layer_a_scroll_x_high);
		io_write8(TILES_603400, layer_a_scroll_x_low);
	}
	else
	{
		dest_sprite_ram = TILES_603400;
		third_source_table = layer_a_scroll_x_high_ADDRESS;
		first_source_table = a_band_one_scroll_ADDRESS;
		second_source_table = a_band_two_scroll_ADDRESS;
		upload_sprite_pattern_data(dest_sprite_ram, third_source_table, first_source_table, second_source_table);
		a_band_one_delayed_more = a_band_one_delayed;
		a_band_two_delayed_more = a_band_two_delayed;
		a_band_one_delayed = a_band_one_scroll;
		a_band_two_delayed = a_band_two_scroll;
	}
	layer_a_x_older = layer_a_last_x;
	layer_a_last_x = AT32(layer_a_scroll_x_high, -3);
	io_write8(TILES_603018, (uint8_t)(layer_a_scroll_y >> 16u));
	layer_a_y_older = layer_a_last_y;
	layer_a_last_y = layer_a_scroll_y;
	if ((layer_b_scroll_flags & 4u) == 0u)
	{
		io_write8(TILES_603403, (uint8_t)(layer_b_scroll_x >> 24u));
		io_write8(TILES_603401, (uint8_t)(layer_b_scroll_x >> 16u));
	}
	else
	{
		dest_sprite_ram = TILES_603401;
		third_source_table = layer_b_scroll_x_ADDRESS;
		first_source_table = b_band_one_scroll_ADDRESS;
		second_source_table = b_band_two_scroll_ADDRESS;
		upload_sprite_pattern_data(dest_sprite_ram, third_source_table, first_source_table, second_source_table);
		b_band_one_delayed_more = b_band_one_delayed;
		b_band_two_delayed_more = b_band_two_delayed;
		b_band_one_delayed = b_band_one_scroll;
		b_band_two_delayed = b_band_two_scroll;
	}
	layer_b_x_older = layer_b_last_x;
	layer_b_last_x = layer_b_scroll_x;
	io_write8(TILES_603019, (uint8_t)(layer_b_scroll_y >> 16u));
	layer_b_y_older = layer_b_last_y;
	layer_b_last_y = layer_b_scroll_y;
	third_layer_x_older = third_layer_last_x;
	third_layer_last_x = third_scroll_x;
	third_layer_y_older = third_layer_last_y;
	third_layer_last_y = third_scroll_y;
}

/* Writes sprite pattern data from three source tables into the K053245 sprite RAM in a repeating
   two-byte-per-line format. */
void upload_sprite_pattern_data(uint32_t dest_sprite_ram, uint32_t third_source_table, uint32_t first_source_table, uint32_t second_source_table)
{
	uint16_t count = 0, count_2 = 0;
	uint8_t first_rows_remaining = 0, second_rows_remaining = 0;
	uint16_t first_slot_remaining = 0, second_slot_remaining = 0, third_slot_remaining = 0;

	count = 0x1Fu;
	fetch_x_offset_16_31 = 0u;
	count_2 = parallax_rows_one;
	do
	{
		io_write8(dest_sprite_ram + 2u, mem_read8(first_source_table));
		io_write8(dest_sprite_ram, mem_read8(first_source_table + 1u));
		first_rows_remaining = count - 1u;
		count = first_rows_remaining;
		dest_sprite_ram += 0x20u;
		if ((int8_t)first_rows_remaining < 0)
			return;
		first_slot_remaining = count_2 - 1u;
		count_2 = first_slot_remaining;
	} while (first_slot_remaining != 0xFFFFu);
	fetch_x_offset_16_31 = 0u;
	count_2 = parallax_rows_two;
	do
	{
		io_write8(dest_sprite_ram + 2u, mem_read8(second_source_table));
		io_write8(dest_sprite_ram, mem_read8(second_source_table + 1u));
		second_rows_remaining = count - 1u;
		count = second_rows_remaining;
		dest_sprite_ram += 0x20u;
		if ((int8_t)second_rows_remaining < 0)
			return;
		second_slot_remaining = count_2 - 1u;
		count_2 = second_slot_remaining;
	} while (second_slot_remaining != 0xFFFFu);
	do
	{
		io_write8(dest_sprite_ram + 2u, mem_read8(third_source_table));
		io_write8(dest_sprite_ram, mem_read8(third_source_table + 1u));
		third_slot_remaining = count - 1u;
		count = third_slot_remaining;
		dest_sprite_ram += 0x20u;
	} while (third_slot_remaining != 0xFFFFu);
}

/* Accumulates sprite and tile-layer scroll offsets over sub-frames, writing tile data to the K053245
   tile RAM and storing the final accumulated scroll position. */
void accumulate_scroll_offsets(uint32_t *p_scroll_x_result, uint32_t *p_tile_write_low, uint32_t *p_tile_write_high)
{
	uint8_t scroll_y = 0;
	uint32_t d0 = 0, d1 = 0, d2 = 0, tile_rom_address = 0, tile_scroll_accumulator = 0, tile_scroll_accumulator_hi = 0, tile_scroll_number = 0, tile_scroll_y = 0;

	tile_scroll_accumulator = 0u;
	tile_scroll_accumulator_hi = 0u;
	scroll_y = 0u;
	probe_y_0_15 = 0u;
	probe_tile_number_8_15 = 0u;
	accumulate_sprite_offsets(scroll_y, &tile_scroll_accumulator, &tile_scroll_accumulator_hi, p_tile_write_low, p_tile_write_high);
	probe_x_0_7 = tile_scroll_accumulator;
	probe_x_8_15 = tile_scroll_accumulator;
	second_probe_x_0_15 = (second_probe_x_0_15 & ~0xFF00u) | (tile_scroll_accumulator_hi & 0xFF00u);
	sprite_rom_sum_a = (probe_x_0_7 & 0xFFu) | (probe_x_8_15 & 0xFF00u);
	sprite_rom_sum_b = (tile_scroll_accumulator_hi & ~0xFF00u) | (second_probe_x_0_15 & 0xFF00u);
	tile_rom_address = tile_rom_sum_a_ADDRESS;
	set_interrupt_mask_six();
	tile_chip_control &= ~4u;
	io_write8(TILES_603A00, tile_chip_control);
	d0 = 0u;
	d2 = 0u;
	probe_y_0_15 = 0u;
	tile_scroll_number = 0u;
	probe_tile_number_8_15 = 0u;
	if (rom_check_abort == 0u)
	{
		tile_rom_banks = 0x3210u;
		io_write8(TILES_603E00, 0x10u);
		io_write8(TILES_603B00, 0x32u);
		tile_scroll_y = 0u;
		tile_scroll_number = 0u;
		accumulate_tile_layer_sums(&d0, &tile_scroll_y, &d2, &tile_scroll_number);
		probe_y_0_15 = tile_scroll_y;
		probe_tile_number_8_15 = tile_scroll_number;
		if (rom_check_abort == 0u)
		{
			tile_rom_banks = 0x7654u;
			io_write8(TILES_603E00, 0x54u);
			io_write8(TILES_603B00, 0x76u);
			d1 = probe_y_0_15 & 0xFFFFu;
			tile_scroll_number = (tile_scroll_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
			accumulate_tile_layer_sums(&d0, &d1, &d2, &tile_scroll_number);
			probe_y_0_15 = d1;
			probe_tile_number_8_15 = tile_scroll_number;
			if (rom_check_abort == 0u)
			{
				tile_rom_banks = 0xBA98u;
				io_write8(TILES_603E00, 0x98u);
				io_write8(TILES_603B00, 0xBAu);
				d1 = probe_y_0_15 & 0xFFFFu;
				tile_scroll_number = (tile_scroll_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
				accumulate_tile_layer_sums(&d0, &d1, &d2, &tile_scroll_number);
				probe_y_0_15 = d1;
				probe_tile_number_8_15 = tile_scroll_number;
				if (rom_check_abort == 0u)
				{
					tile_rom_banks = 0xFEDCu;
					io_write8(TILES_603E00, 0xDCu);
					io_write8(TILES_603B00, 0xFEu);
					d1 = probe_y_0_15 & 0xFFFFu;
					tile_scroll_number = (tile_scroll_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
					accumulate_tile_layer_sums(&d0, &d1, &d2, &tile_scroll_number);
					probe_y_0_15 = d1;
					probe_tile_number_8_15 = tile_scroll_number;
				}
			}
		}
	}
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 + probe_y_0_15);
	d2 = (uint16_t)(d2 + ((tile_scroll_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u)));
	tile_rom_sum_a = d0;
	tile_rom_sum_b = d2;
	tile_rom_banks = 0u;
	io_write8(TILES_603E00, 0u);
	io_write8(TILES_603B00, 0u);
	rom_check_running = 0u;
	probe_x_0_7 = d0;
	probe_x_8_15 = d0;
	second_probe_x_0_15 = (second_probe_x_0_15 & ~0xFF00u) | (d2 & 0xFF00u);
	set_interrupt_mask_zero();
	tile_chip_control |= 4u;
	io_write8(TILES_603A00, tile_chip_control);
	probe_x_0_7 = d0;
	probe_x_8_15 = d0;
	second_probe_x_0_15 = d2;
	*p_scroll_x_result = d0;
}

/* Reads sprite offset registers to accumulate the scrolling position, writing tile data to the K053245
   tile RAM until the count expires or an interrupt fires. */
void accumulate_sprite_offsets(uint16_t scroll_y, uint32_t *p_scroll_x, uint32_t *p_scroll_y_accum, uint32_t *p_tile_write_low, uint32_t *p_tile_write_high)
{
	uint16_t scroll_x = (uint16_t)*p_scroll_x;
	uint16_t scroll_y_accum = (uint16_t)*p_scroll_y_accum;
	uint16_t d7 = 0, port_byte = 0, y_low_sum = 0;
	uint32_t scroll_x_port = 0, scroll_y_port = 0, sweep_countdown = 0, tile_y_port = 0, y_low_port = 0;
	uint8_t scroll_x_byte = 0, y_low_byte = 0, scroll_y_byte = 0, tile_y_byte = 0;
	uint32_t countdown_before_decrement = 0;

	sweep_countdown = 0x7FFFFu;
	*p_tile_write_low = 0x5A0010u;
	*p_tile_write_high = 0x5A0014u;
	scroll_x_port = 0x5A001Cu;
	y_low_port = 0x5A001Du;
	scroll_y_port = 0x5A0018u;
	tile_y_port = 0x5A0019u;
	port_byte = 0u;
	sprite_control_latch |= 0x10u;
	io_write8(SPRITE_CONTROL_5A0009, sprite_control_latch);
	do
	{
		io_write16(*p_tile_write_low, sweep_countdown);
		sweep_countdown = (sweep_countdown << 16) | (sweep_countdown >> 16);
		io_write16(*p_tile_write_high, sweep_countdown);
		sweep_countdown = (sweep_countdown << 16) | (sweep_countdown >> 16);
		scroll_x_byte = io_read8(scroll_x_port);
		d7 = scroll_x_byte;
		(void)scroll_x_byte;
		scroll_x += d7;
		y_low_byte = io_read8(y_low_port);
		d7 = y_low_byte;
		(void)y_low_byte;
		y_low_sum = (uint16_t)(probe_y_0_15 + d7);
		probe_y_0_15 = y_low_sum;
		scroll_y_byte = io_read8(scroll_y_port);
		d7 = scroll_y_byte;
		(void)scroll_y_byte;
		scroll_y_accum += d7;
		tile_y_byte = io_read8(tile_y_port);
		d7 = tile_y_byte;
		(void)tile_y_byte;
		scroll_y = (uint16_t)(((scroll_y & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u)) + d7);
		probe_tile_number_8_15 = scroll_y;
		if (rom_check_abort != 0u)
			break;
		countdown_before_decrement = sweep_countdown;
		sweep_countdown = countdown_before_decrement - 1u;
	} while (countdown_before_decrement != 0u);
	sprite_control_latch &= 0xEFu;
	io_write8(SPRITE_CONTROL_5A0009, sprite_control_latch);
	scroll_x += y_low_sum;
	scroll_y_accum += scroll_y;
	nearby_player = scroll_x_port;
	script_arguments = y_low_port;
	stage_script_place = scroll_y_port;
	tile_ram_cursor = tile_y_port;
	probe_tile_kind_0_15 = sweep_countdown;
	*p_scroll_x = (*p_scroll_x & 0xFFFF0000u) | scroll_x;
	*p_scroll_y_accum = (*p_scroll_y_accum & 0xFFFF0000u) | scroll_y_accum;
}

/* Accumulates the colour sums of each tile layer over 32 sub-frames while reading inputs and checking
   the coin interrupt between frames. */
void accumulate_tile_layer_sums(uint32_t *p_sum_blue, uint32_t *p_sum_green, uint32_t *p_sum_red, uint32_t *p_sum_alpha)
{
	uint8_t current_layer = 0;
	uint16_t colour_sample = 0, count = 0, d7 = 0;
	uint32_t shifted_input_byte = 0, tile_ram_address = 0;
	uint8_t tile_status = 0;
	uint16_t pixel_count = 0;

	current_layer = 0u;
	probe_tile_kind_0_15 = 0u;
	colour_sample = 0u;
	do
	{
		io_write8(TILES_603C00, current_layer);
		count = 0x7FFu;
		tile_ram_address = TILE_RAM;
		board_output |= 8u;
		io_write8(IO_1C0301, board_output);
		do
		{
			d7 = io_read8(tile_ram_address);
			*p_sum_alpha = (uint16_t)(*p_sum_alpha + d7);
			tile_ram_address += 2u;
			d7 = io_read8(tile_ram_address);
			*p_sum_red = (uint16_t)(*p_sum_red + d7);
			tile_ram_address += 2u;
			d7 = io_read8(tile_ram_address);
			*p_sum_green = (uint16_t)(*p_sum_green + d7);
			tile_ram_address += 2u;
			d7 = io_read8(tile_ram_address);
			*p_sum_blue = (uint16_t)(*p_sum_blue + d7);
			pixel_count = count - 1u;
			count = pixel_count;
			tile_ram_address += 2u;
		} while (pixel_count != 0xFFFFu);
		tile_status = io_read8(IO_1C0401);
		shifted_input_byte = probe_tile_kind_0_15 & 0xFFFFu;
		read_and_shift_inputs((uint8_t)count, p_sum_blue, p_sum_green, p_sum_red, p_sum_alpha, &shifted_input_byte);
		probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFFu) | (shifted_input_byte & 0xFFu);
		check_coin_interrupt();
		if (rom_check_abort != 0u)
			break;
		board_output &= ~8u;
		io_write8(IO_1C0301, board_output);
		current_layer = (uint8_t)(probe_tile_kind_0_15 + 1u);
		probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFFu) | current_layer;
	} while (current_layer < 0x20u);
	board_output &= ~8u;
	io_write8(IO_1C0301, board_output);
	tile_ram_cursor = tile_ram_address;
}
