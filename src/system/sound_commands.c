/**
 *    Name:        system/sound_commands.c
 *    Description: the commands to the sound board, queued and sent to the Z80
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    09-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Adds a fixed offset to the sound buffer base address in work RAM. */
void advance_sound_buffer_base(void)
{
	layer_b_scroll_y += 0x10000u;
}

/* Sends a sound command byte, routing it directly to the sound buffer when the game state requires it or
   when the byte is outside the normal range, otherwise playing it through the enabled check. */
uint32_t queue_or_play_sound(uint8_t sound_byte, uint32_t unused_data)
{
	if (game_mode == 3u || game_on != 0u)
		return enqueue_sound_byte(sound_byte);
	if ((uint8_t)sound_byte < 0x80u || (uint8_t)sound_byte > 0xFFu)
		return play_sound_if_enabled(sound_byte, unused_data);
	return unused_data;
}

/* Enqueues a sound command byte into the sound buffer when sound is enabled, otherwise returns without
   playing. */
uint32_t play_sound_if_enabled(uint8_t sound_byte, uint32_t unused_data)
{
	if (demo_sounds == 0u)
		return unused_data;
	return enqueue_sound_byte(sound_byte);
}

/* Writes a byte into the circular sound command buffer at the write pointer and advances the pointer,
   wrapping at the buffer end. */
uint32_t enqueue_sound_byte(uint8_t value)
{
	uint32_t write_cursor = 0;

	write_cursor = sound_queue_write;
	mem_write8(write_cursor, value);
	write_cursor++;
	if (write_cursor > 0x10453Fu)
		write_cursor = 0x1044C0u;
	sound_queue_write = write_cursor;
	return write_cursor;
}

/* Reads the next byte from the circular sound command buffer and sends it along with a command byte to
   the sound CPU. */
void dequeue_sound_byte(uint8_t command)
{
	uint8_t command_byte = 0;
	uint32_t read_cursor = 0;

	read_cursor = sound_queue_read;
	if (read_cursor == sound_queue_write)
		return;
	command_byte = mem_read8(read_cursor);
	read_cursor++;
	if (read_cursor > 0x10453Fu)
		read_cursor = 0x1044C0u;
	sound_queue_read = read_cursor;
	io_write8(SOUND_5C0601, command_byte);
	io_write8(SOUND_5C0605, command);
}

/* Unused: Sends a wave sound command to the sound CPU with a fixed data value, using send_sound_command. */
void unreached_019758(uint16_t command_byte)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;

	io_write8(IO_1C0201, 0x10u);
	carry = delay_loop();
	command_byte = (uint16_t)((command_byte & ~0xFFu) | 0xCu);
	probe_x_0_7 = command_byte;
	probe_x_8_15 = command_byte;
	probe_y_0_15 = 0x4800u;
	delay_frames();
	send_sound_command(&ignored, &carry);
}

/* Sends a sound stop command to the sound CPU by setting the command and data registers and calling
   send_sound_command. */
void send_sound_stop_command(void)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;

	io_write8(IO_1C0201, 0x10u);
	carry = delay_loop();
	probe_x_0_7 = 0xCu;
	probe_x_8_15 = 0xCu;
	probe_y_0_15 = 0x4C00u;
	delay_frames();
	send_sound_command(&ignored, &carry);
}

/* Writes a sequence of command bytes to the sound command port to send a command to the sound CPU. */
void send_sound_command(uint32_t *p_next_stage, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	io_write8(IO_1C0201, 0x12u);
	carry = delay_loop();
	io_write8(IO_1C0201, 0x10u);
	carry = delay_loop();
	io_write8(IO_1C0201, 0x14u);
	carry = delay_loop();
	*p_next_stage = 0x197DCu;
	io_write8(IO_1C0201, 0x10u);
	carry = delay_loop();
	*p_carry = carry;
}

/* Sets the sound command and data registers for a wave sound and sends the command via
   send_sound_command. */
void send_sound_wave_data(uint32_t *p_command_byte, uint32_t *p_data_pointer, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	*p_command_byte = 0xCu;
	probe_x_0_7 = 0xCu;
	probe_x_8_15 = 0xCu;
	probe_y_0_15 = 0x4000u;
	delay_frames();
	send_sound_command(p_data_pointer, &carry);
	*p_carry = carry;
}

/* Delays for a number of frames then shifts out a byte bit by bit to the sound command port, one bit per
   pair of command writes. */
void send_sound_data_bits(uint16_t wave_value)
{
	uint32_t carry = 0;
	uint8_t bit_flags = 0;
	uint16_t count = 0;
	uint16_t bit_count = 0;

	probe_x_0_7 = 5u;
	probe_x_8_15 = 5u;
	probe_y_0_15 = 0x7000u;
	delay_frames();
	probe_x_0_7 = 6u;
	probe_x_8_15 = 6u;
	probe_y_0_15 = (uint16_t)wave_value;
	delay_frames();
	count = 7u;
	do
	{
		bit_flags = 2u;
		carry = (uint8_t)fetch_x_offset_0_7 >> 7;
		fetch_x_offset_0_7 = (uint8_t)(fetch_x_offset_0_7 << 1);
		if (carry)
			bit_flags |= 1u;
		bit_flags |= 0x10u;
		io_write8(IO_1C0201, bit_flags);
		carry = delay_loop();
		io_write8(IO_1C0201, bit_flags | 4u | 0x10u);
		carry = delay_loop();
		bit_count = count - 1u;
		count = bit_count;
	} while (bit_count != 0xFFFFu);
	io_write8(IO_1C0201, 0x12u);
	carry = delay_loop();
	io_write8(IO_1C0201, 0x10u);
	carry = delay_loop();
	io_write8(IO_1C0201, 0x14u);
	carry = delay_loop();
	io_write8(IO_1C0201, 0x10u);
	carry = delay_loop();
	wait_for_vblank();
}

/* Spins in a loop until the VBlank interrupt flag is set in the status register. */
void wait_for_vblank(void)
{
	do
	{
	} while ((io_read8(IO_1C0103) & 2u) == 0u);
}

/* Spins in a loop until the VBlank interrupt flag is set in the status register. */
void wait_for_vblank_status(void)
{
	do
	{
	} while ((io_read8(IO_1C0103) & 2u) == 0u);
}

/* Sends four wave parameters to the sound CPU one at a time using send_sound_data_bits, reading the
   status register after each. */
uint32_t send_sound_wave_parameters(uint8_t parameter_one, uint32_t base_value, uint8_t parameter_two, uint8_t parameter_three, uint8_t parameter_four)
{
	uint8_t status_byte_one = 0, status_byte_two = 0, status_byte_three = 0, status_byte_four = 0;

	base_value = (base_value & ~0xFFFFu) | 0xFC00u;
	fetch_x_offset_0_7 = parameter_one;
	send_sound_data_bits((uint16_t)base_value);
	status_byte_one = io_read8(IO_1C0401);
	base_value = (base_value & ~0xFFFFu) | 0xFE00u;
	fetch_x_offset_0_7 = (uint16_t)parameter_two;
	send_sound_data_bits((uint16_t)base_value);
	status_byte_two = io_read8(IO_1C0401);
	base_value = (base_value & ~0xFFFFu) | 0xEC00u;
	fetch_x_offset_0_7 = parameter_three;
	send_sound_data_bits((uint16_t)base_value);
	status_byte_three = io_read8(IO_1C0401);
	base_value = (base_value & ~0xFFFFu) | 0xEE00u;
	fetch_x_offset_0_7 = parameter_four;
	send_sound_data_bits((uint16_t)base_value);
	status_byte_four = io_read8(IO_1C0401);
	return base_value;
}

/* Sums 127 bytes of a data block, stores the two's complement as a 16-bit checksum, and advances the
   pointer past the block. */
void compute_block_checksum(uint32_t *p_checksum, uint32_t *p_data_pointer)
{
	uint32_t data_pointer = *p_data_pointer;
	uint16_t block_byte = 0, checksum = 0, count = 0, d0 = 0, running_sum = 0;
	uint16_t byte_count = 0;

	block_byte = 0u;
	running_sum = 0u;
	count = 0x7Fu;
	do
	{
		d0 = mem_read8(data_pointer);
		running_sum += d0;
		byte_count = count - 1u;
		count = byte_count;
		data_pointer++;
	} while (byte_count != 0xFFFFu);
	d0 = (uint16_t)(0xFFFFu - running_sum);
	checksum = running_sum >> 8;
	data_pointer = (int16_t)running_sum;
	stage_script_place = (int16_t)d0;
	script_arguments = d0 >> 8;
	second_probe_x_0_15 = count;
	*p_checksum = (*p_checksum & 0xFFFF0000u) | checksum;
	*p_data_pointer = data_pointer;
}

/* Sums 119 bytes of a data table and 5 test-mode values, stores the 16-bit checksum in the low half of
   the argument, and returns the updated value. */
uint32_t checksum_test_values(uint32_t checksum)
{
	uint16_t count = 0, d0 = 0, running_sum = 0, table_byte = 0;
	uint32_t a1 = 0, table_cursor = 0;
	uint16_t byte_count = 0, test_count = 0;

	table_cursor = data_019a52_ADDRESS;
	table_byte = 0u;
	running_sum = 0u;
	count = 0x77u;
	do
	{
		d0 = DATA8(table_cursor);
		running_sum += d0;
		byte_count = count - 1u;
		count = byte_count;
		table_cursor++;
	} while (byte_count != 0xFFFFu);
	a1 = test_values_001dc6_ADDRESS;
	count = 5u;
	do
	{
		d0 = DATA8(a1);
		running_sum += d0;
		test_count = count - 1u;
		count = test_count;
		a1++;
	} while (test_count != 0xFFFFu);
	d0 = data_019ad0;
	running_sum += d0;
	d0 = rom_019AD1;
	running_sum += d0;
	d0 = (uint16_t)(0xFFFFu - running_sum);
	checksum = (checksum & ~0xFFFFu) | running_sum;
	checksum = (checksum & ~0xFFFFu) | ((uint16_t)checksum >> 8);
	nearby_player = (int16_t)running_sum;
	stage_script_place = (int16_t)d0;
	script_arguments = d0 >> 8;
	second_probe_x_0_15 = count;
	return checksum;
}

/* Sends a block of wave data bytes from a table to the sound CPU, then a short trailer, using
   send_sound_data_bits. */
void send_sound_wave_table(uint32_t data_table)
{
	uint16_t count = 0, wave_base = 0;
	uint8_t status_byte_one = 0, status_byte_two = 0;
	uint16_t loop_count = 0, trailer_count = 0;

	wave_base = 0u;
	count = 0x75u;
	do
	{
		fetch_x_offset_0_7 = mem_read8(data_table);
		data_table++;
		send_sound_data_bits(wave_base);
		status_byte_one = io_read8(IO_1C0401);
		wave_base += 0x200u;
		loop_count = count - 1u;
		count = loop_count;
	} while (loop_count != 0xFFFFu);
	wave_base += 0x400u;
	data_table += 2u;
	count = 5u;
	do
	{
		fetch_x_offset_0_7 = mem_read8(data_table);
		data_table++;
		send_sound_data_bits(wave_base);
		status_byte_two = io_read8(IO_1C0401);
		wave_base += 0x200u;
		trailer_count = count - 1u;
		count = trailer_count;
	} while (trailer_count != 0xFFFFu);
	nearby_player = data_table;
	ground_distance_0_7 = count;
}

/* Sends the default wave data from a built-in table and a short trailer to the sound CPU using
   send_sound_data_bits. */
void send_sound_wave_default(void)
{
	uint16_t count = 0, wave_base = 0;
	uint32_t a1 = 0, table_cursor = 0;
	uint8_t status_byte_one = 0, status_byte_two = 0;
	uint16_t loop_count = 0, trailer_count = 0;

	table_cursor = data_019a52_ADDRESS;
	wave_base = 0u;
	count = 0x75u;
	do
	{
		fetch_x_offset_0_7 = DATA8(table_cursor);
		table_cursor++;
		send_sound_data_bits(wave_base);
		status_byte_one = io_read8(IO_1C0401);
		wave_base += 0x200u;
		loop_count = count - 1u;
		count = loop_count;
	} while (loop_count != 0xFFFFu);
	wave_base += 0x400u;
	a1 = test_values_001dc6_ADDRESS;
	count = 5u;
	do
	{
		fetch_x_offset_0_7 = DATA8(a1);
		a1++;
		send_sound_data_bits(wave_base);
		status_byte_two = io_read8(IO_1C0401);
		wave_base += 0x200u;
		trailer_count = count - 1u;
		count = trailer_count;
	} while (trailer_count != 0xFFFFu);
	ground_distance_0_7 = count;
}

/* Unused: Copies tile data from a table into video RAM at a destination address, writing each byte
   followed by a spacing byte derived from the data or a fixed value. */
void unreached_0199fe(uint16_t tile_index, uint32_t dest_address)
{
	uint8_t d6 = 0, d7 = 0, tile_color_byte = 0, tile_command_byte = 0;
	uint32_t a0 = 0, a4 = 0, table_cursor = 0, vram_write_pointer = 0;

	tile_index = (uint16_t)((uint32_t)tile_index << 2);
	if ((tile_index & 0x200u) != 0u)
	{
		a4 = TABLE32(data_019ad2, tile_index & 0x1FFu);
		for (;;)
		{
			a0 = mem_read32(a4);
			a4 += 4u;
			d6 = mem_read8(a4);
			a4++;
			for (;;)
			{
				d7 = mem_read8(a4);
				a4++;
				if (d7 == 0x7Eu)
				{
					invalid_jump(dest_address);
					return;
				}
				if (d7 == 0x7Fu)
					break;
				mem_write8(a0, d6);
				a0++;
				mem_write8(a0, 0x10u);
				a0++;
			}
		}
	}
	table_cursor = TABLE32(data_019ad2, (uint32_t)(int16_t)tile_index);
	for (;;)
	{
		vram_write_pointer = mem_read32(table_cursor);
		table_cursor += 4u;
		tile_color_byte = mem_read8(table_cursor);
		table_cursor++;
		for (;;)
		{
			tile_command_byte = mem_read8(table_cursor);
			table_cursor++;
			if (tile_command_byte == 0x7Eu)
			{
				invalid_jump(dest_address);
				return;
			}
			if (tile_command_byte == 0x7Fu)
				break;
			mem_write8(vram_write_pointer, tile_color_byte);
			vram_write_pointer++;
			mem_write8(vram_write_pointer, tile_command_byte - 0x30u);
			vram_write_pointer++;
		}
	}
}

/* Unused: Traps execution by jumping to an invalid address. */
void unreached_019a50(uint32_t dest_address)
{
	invalid_jump(dest_address);
}
