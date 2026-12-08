/**
 *    Name:        system/frame.c
 *    Description: the VBLANK interrupt and the frame's work: the inputs, the game's states and the frame's jobs
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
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

/* Accumulates sprite and tile-layer scroll offsets over sub-frames, writing tile data to the K053245
   tile RAM and storing the final accumulated scroll position. */
void accumulate_scroll_offsets(uint32_t *p_scroll_x_result, uint32_t *p_tile_write_low, uint32_t *p_tile_write_high)
{
	uint8_t scroll_y = 0;
	uint32_t a0 = 0, d0 = 0, d1 = 0, d2 = 0, d3 = 0;

	d0 = 0u;
	d2 = 0u;
	scroll_y = 0u;
	r67 = 0u;
	r74 = 0u;
	accumulate_sprite_offsets(scroll_y, &d0, &d2, p_tile_write_low, p_tile_write_high);
	r64 = d0;
	r65 = d0;
	r70 = (r70 & ~0xFF00u) | (d2 & 0xFF00u);
	unk_105E00 = (r64 & 0xFFu) | (r65 & 0xFF00u);
	unk_105E02 = (d2 & ~0xFF00u) | (r70 & 0xFF00u);
	a0 = unk_105E04_ADDRESS;
	set_interrupt_mask_six();
	unk_1040A1 &= ~4u;
	io_write8(TILES_603A00, unk_1040A1);
	d0 = 0u;
	d2 = 0u;
	r67 = 0u;
	d3 = 0u;
	r74 = 0u;
	if (unk_105E09 == 0u)
	{
		unk_1040A4 = 0x3210u;
		io_write8(TILES_603E00, 0x10u);
		io_write8(TILES_603B00, 0x32u);
		d1 = 0u;
		d3 = 0u;
		accumulate_tile_layer_sums(&d0, &d1, &d2, &d3);
		r67 = d1;
		r74 = d3;
		if (unk_105E09 == 0u)
		{
			unk_1040A4 = 0x7654u;
			io_write8(TILES_603E00, 0x54u);
			io_write8(TILES_603B00, 0x76u);
			d1 = r67 & 0xFFFFu;
			d3 = (d3 & ~0xFF00u) | (r74 & 0xFF00u);
			accumulate_tile_layer_sums(&d0, &d1, &d2, &d3);
			r67 = d1;
			r74 = d3;
			if (unk_105E09 == 0u)
			{
				unk_1040A4 = 0xBA98u;
				io_write8(TILES_603E00, 0x98u);
				io_write8(TILES_603B00, 0xBAu);
				d1 = r67 & 0xFFFFu;
				d3 = (d3 & ~0xFF00u) | (r74 & 0xFF00u);
				accumulate_tile_layer_sums(&d0, &d1, &d2, &d3);
				r67 = d1;
				r74 = d3;
				if (unk_105E09 == 0u)
				{
					unk_1040A4 = 0xFEDCu;
					io_write8(TILES_603E00, 0xDCu);
					io_write8(TILES_603B00, 0xFEu);
					d1 = r67 & 0xFFFFu;
					d3 = (d3 & ~0xFF00u) | (r74 & 0xFF00u);
					accumulate_tile_layer_sums(&d0, &d1, &d2, &d3);
					r67 = d1;
					r74 = d3;
				}
			}
		}
	}
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 + r67);
	d2 = (uint16_t)(d2 + ((d3 & ~0xFF00u) | (r74 & 0xFF00u)));
	unk_105E04 = d0;
	unk_105E06 = d2;
	unk_1040A4 = 0u;
	io_write8(TILES_603E00, 0u);
	io_write8(TILES_603B00, 0u);
	unk_105E08 = 0u;
	r64 = d0;
	r65 = d0;
	r70 = (r70 & ~0xFF00u) | (d2 & 0xFF00u);
	set_interrupt_mask_zero();
	unk_1040A1 |= 4u;
	io_write8(TILES_603A00, unk_1040A1);
	r64 = d0;
	r65 = d0;
	r70 = d2;
	*p_scroll_x_result = d0;
}

/* Reads sprite offset registers to accumulate the scrolling position, writing tile data to the K053245
   tile RAM until the count expires or an interrupt fires. */
void accumulate_sprite_offsets(uint16_t scroll_y, uint32_t *p_scroll_x, uint32_t *p_scroll_y_accum, uint32_t *p_tile_write_low, uint32_t *p_tile_write_high)
{
	uint16_t scroll_x = (uint16_t)*p_scroll_x;
	uint16_t scroll_y_accum = (uint16_t)*p_scroll_y_accum;
	uint16_t d1 = 0, d7 = 0;
	uint32_t a1 = 0, a2 = 0, a3 = 0, a4 = 0, d4 = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;
	uint32_t t5 = 0;

	d4 = 0x7FFFFu;
	*p_tile_write_low = 0x5A0010u;
	*p_tile_write_high = 0x5A0014u;
	a1 = 0x5A001Cu;
	a2 = 0x5A001Du;
	a3 = 0x5A0018u;
	a4 = 0x5A0019u;
	d7 = 0u;
	unk_1040AC |= 0x10u;
	io_write8(SPRITE_CONTROL_5A0009, unk_1040AC);
	do
	{
		io_write16(*p_tile_write_low, d4);
		d4 = (d4 << 16) | (d4 >> 16);
		io_write16(*p_tile_write_high, d4);
		d4 = (d4 << 16) | (d4 >> 16);
		t1 = io_read8(a1);
		d7 = t1;
		(void)t1;
		scroll_x += d7;
		t2 = io_read8(a2);
		d7 = t2;
		(void)t2;
		d1 = (uint16_t)(r67 + d7);
		r67 = d1;
		t3 = io_read8(a3);
		d7 = t3;
		(void)t3;
		scroll_y_accum += d7;
		t4 = io_read8(a4);
		d7 = t4;
		(void)t4;
		scroll_y = (uint16_t)(((scroll_y & ~0xFF00u) | (r74 & 0xFF00u)) + d7);
		r74 = scroll_y;
		if (unk_105E09 != 0u)
			break;
		t5 = d4;
		d4 = t5 - 1u;
	} while (t5 != 0u);
	unk_1040AC &= 0xEFu;
	io_write8(SPRITE_CONTROL_5A0009, unk_1040AC);
	scroll_x += d1;
	scroll_y_accum += scroll_y;
	r49 = a1;
	r50 = a2;
	r51 = a3;
	r52 = a4;
	r76 = d4;
	*p_scroll_x = (*p_scroll_x & 0xFFFF0000u) | scroll_x;
	*p_scroll_y_accum = (*p_scroll_y_accum & 0xFFFF0000u) | scroll_y_accum;
}

/* Accumulates the colour sums of each tile layer over 32 sub-frames while reading inputs and checking
   the coin interrupt between frames. */
void accumulate_tile_layer_sums(uint32_t *p_sum_blue, uint32_t *p_sum_green, uint32_t *p_sum_red, uint32_t *p_sum_alpha)
{
	uint8_t d4 = 0;
	uint16_t count = 0, d7 = 0;
	uint32_t a4 = 0, d4_2 = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0;

	d4 = 0u;
	r76 = 0u;
	d7 = 0u;
	do
	{
		io_write8(TILES_603C00, d4);
		count = 0x7FFu;
		a4 = TILE_RAM;
		unk_1040A0 |= 8u;
		io_write8(IO_1C0301, unk_1040A0);
		do
		{
			d7 = io_read8(a4);
			*p_sum_alpha = (uint16_t)(*p_sum_alpha + d7);
			a4 += 2u;
			d7 = io_read8(a4);
			*p_sum_red = (uint16_t)(*p_sum_red + d7);
			a4 += 2u;
			d7 = io_read8(a4);
			*p_sum_green = (uint16_t)(*p_sum_green + d7);
			a4 += 2u;
			d7 = io_read8(a4);
			*p_sum_blue = (uint16_t)(*p_sum_blue + d7);
			t1 = count - 1u;
			count = t1;
			a4 += 2u;
		} while (t1 != 0xFFFFu);
		t2 = io_read8(IO_1C0401);
		d4_2 = r76 & 0xFFFFu;
		read_and_shift_inputs((uint8_t)count, p_sum_blue, p_sum_green, p_sum_red, p_sum_alpha, &d4_2);
		r76 = (r76 & ~0xFFu) | (d4_2 & 0xFFu);
		check_coin_interrupt();
		if (unk_105E09 != 0u)
			break;
		unk_1040A0 &= ~8u;
		io_write8(IO_1C0301, unk_1040A0);
		d4 = (uint8_t)(r76 + 1u);
		r76 = (r76 & ~0xFFu) | d4;
	} while (d4 < 0x20u);
	unk_1040A0 &= ~8u;
	io_write8(IO_1C0301, unk_1040A0);
	r52 = a4;
}
