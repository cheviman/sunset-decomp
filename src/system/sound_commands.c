/**
 *    Name:        system/sound_commands.c
 *    Description: the commands to the sound board, queued and sent to the Z80
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Adds a fixed offset to the sound buffer base address in work RAM. */
void advance_sound_buffer_base(void)
{
	unk_1040D4 += 0x10000u;
}

/* Sends a sound command byte, routing it directly to the sound buffer when the game state requires it or
   when the byte is outside the normal range, otherwise playing it through the enabled check. */
uint32_t queue_or_play_sound(uint8_t sound_byte, uint32_t unused_data)
{
	if (unk_104001 == 3u || unk_10418C != 0u)
		return enqueue_sound_byte(sound_byte);
	if ((uint8_t)sound_byte < 0x80u || (uint8_t)sound_byte > 0xFFu)
		return play_sound_if_enabled(sound_byte, unused_data);
	return unused_data;
}

/* Enqueues a sound command byte into the sound buffer when sound is enabled, otherwise returns without
   playing. */
uint32_t play_sound_if_enabled(uint8_t sound_byte, uint32_t unused_data)
{
	if (unk_104391 == 0u)
		return unused_data;
	return enqueue_sound_byte(sound_byte);
}

/* Writes a byte into the circular sound command buffer at the write pointer and advances the pointer,
   wrapping at the buffer end. */
uint32_t enqueue_sound_byte(uint8_t value)
{
	uint32_t a6 = 0;

	a6 = unk_104018;
	mem_write8(a6, value);
	a6++;
	if (a6 > 0x10453Fu)
		a6 = 0x1044C0u;
	unk_104018 = a6;
	return a6;
}

/* Reads the next byte from the circular sound command buffer and sends it along with a command byte to
   the sound CPU. */
void dequeue_sound_byte(uint8_t command)
{
	uint8_t d7 = 0;
	uint32_t a6 = 0;

	a6 = unk_10401C;
	if (a6 == unk_104018)
		return;
	d7 = mem_read8(a6);
	a6++;
	if (a6 > 0x10453Fu)
		a6 = 0x1044C0u;
	unk_10401C = a6;
	io_write8(SOUND_5C0601, d7);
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
	r64 = command_byte;
	r65 = command_byte;
	r67 = 0x4800u;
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
	r64 = 0xCu;
	r65 = 0xCu;
	r67 = 0x4C00u;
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
	r64 = 0xCu;
	r65 = 0xCu;
	r67 = 0x4000u;
	delay_frames();
	send_sound_command(p_data_pointer, &carry);
	*p_carry = carry;
}

/* Delays for a number of frames then shifts out a byte bit by bit to the sound command port, one bit per
   pair of command writes. */
void send_sound_data_bits(uint16_t wave_value)
{
	uint32_t carry = 0;
	uint8_t d3 = 0;
	uint16_t count = 0;
	uint16_t t1 = 0;

	r64 = 5u;
	r65 = 5u;
	r67 = 0x7000u;
	delay_frames();
	r64 = 6u;
	r65 = 6u;
	r67 = (uint16_t)wave_value;
	delay_frames();
	count = 7u;
	do
	{
		d3 = 2u;
		carry = (uint8_t)r82 >> 7;
		r82 = (uint8_t)(r82 << 1);
		if (carry)
			d3 |= 1u;
		d3 |= 0x10u;
		io_write8(IO_1C0201, d3);
		carry = delay_loop();
		io_write8(IO_1C0201, d3 | 4u | 0x10u);
		carry = delay_loop();
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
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
	uint8_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	base_value = (base_value & ~0xFFFFu) | 0xFC00u;
	r82 = parameter_one;
	send_sound_data_bits((uint16_t)base_value);
	t1 = io_read8(IO_1C0401);
	base_value = (base_value & ~0xFFFFu) | 0xFE00u;
	r82 = (uint16_t)parameter_two;
	send_sound_data_bits((uint16_t)base_value);
	t2 = io_read8(IO_1C0401);
	base_value = (base_value & ~0xFFFFu) | 0xEC00u;
	r82 = parameter_three;
	send_sound_data_bits((uint16_t)base_value);
	t3 = io_read8(IO_1C0401);
	base_value = (base_value & ~0xFFFFu) | 0xEE00u;
	r82 = parameter_four;
	send_sound_data_bits((uint16_t)base_value);
	t4 = io_read8(IO_1C0401);
	return base_value;
}

/* Sums 127 bytes of a data block, stores the two's complement as a 16-bit checksum, and advances the
   pointer past the block. */
void compute_block_checksum(uint32_t *p_checksum, uint32_t *p_data_pointer)
{
	uint32_t data_pointer = *p_data_pointer;
	uint16_t checksum = 0, count = 0, d0 = 0, d1 = 0;
	uint16_t t1 = 0;

	d0 = 0u;
	d1 = 0u;
	count = 0x7Fu;
	do
	{
		d0 = mem_read8(data_pointer);
		d1 += d0;
		t1 = count - 1u;
		count = t1;
		data_pointer++;
	} while (t1 != 0xFFFFu);
	d0 = (uint16_t)(0xFFFFu - d1);
	checksum = d1 >> 8;
	data_pointer = (int16_t)d1;
	r51 = (int16_t)d0;
	r50 = d0 >> 8;
	r70 = count;
	*p_checksum = (*p_checksum & 0xFFFF0000u) | checksum;
	*p_data_pointer = data_pointer;
}

/* Sums 119 bytes of a data table and 5 test-mode values, stores the 16-bit checksum in the low half of
   the argument, and returns the updated value. */
uint32_t checksum_test_values(uint32_t checksum)
{
	uint16_t count = 0, d0 = 0, d1 = 0;
	uint32_t a1 = 0;
	uint16_t t1 = 0, t2 = 0;

	a1 = data_019a52_ADDRESS;
	d0 = 0u;
	d1 = 0u;
	count = 0x77u;
	do
	{
		d0 = DATA8(a1);
		d1 += d0;
		t1 = count - 1u;
		count = t1;
		a1++;
	} while (t1 != 0xFFFFu);
	a1 = test_values_001dc6_ADDRESS;
	count = 5u;
	do
	{
		d0 = DATA8(a1);
		d1 += d0;
		t2 = count - 1u;
		count = t2;
		a1++;
	} while (t2 != 0xFFFFu);
	d0 = data_019ad0;
	d1 += d0;
	d0 = rom_019AD1;
	d1 += d0;
	d0 = (uint16_t)(0xFFFFu - d1);
	checksum = (checksum & ~0xFFFFu) | d1;
	checksum = (checksum & ~0xFFFFu) | ((uint16_t)checksum >> 8);
	r49 = (int16_t)d1;
	r51 = (int16_t)d0;
	r50 = d0 >> 8;
	r70 = count;
	return checksum;
}

/* Sends a block of wave data bytes from a table to the sound CPU, then a short trailer, using
   send_sound_data_bits. */
void send_sound_wave_table(uint32_t data_table)
{
	uint16_t count = 0, d7 = 0;
	uint8_t t1 = 0, t3 = 0;
	uint16_t t2 = 0, t4 = 0;

	d7 = 0u;
	count = 0x75u;
	do
	{
		r82 = mem_read8(data_table);
		data_table++;
		send_sound_data_bits(d7);
		t1 = io_read8(IO_1C0401);
		d7 += 0x200u;
		t2 = count - 1u;
		count = t2;
	} while (t2 != 0xFFFFu);
	d7 += 0x400u;
	data_table += 2u;
	count = 5u;
	do
	{
		r82 = mem_read8(data_table);
		data_table++;
		send_sound_data_bits(d7);
		t3 = io_read8(IO_1C0401);
		d7 += 0x200u;
		t4 = count - 1u;
		count = t4;
	} while (t4 != 0xFFFFu);
	r49 = data_table;
	r79 = count;
}

/* Sends the default wave data from a built-in table and a short trailer to the sound CPU using
   send_sound_data_bits. */
void send_sound_wave_default(void)
{
	uint16_t count = 0, d7 = 0;
	uint32_t a1 = 0;
	uint8_t t1 = 0, t3 = 0;
	uint16_t t2 = 0, t4 = 0;

	a1 = data_019a52_ADDRESS;
	d7 = 0u;
	count = 0x75u;
	do
	{
		r82 = DATA8(a1);
		a1++;
		send_sound_data_bits(d7);
		t1 = io_read8(IO_1C0401);
		d7 += 0x200u;
		t2 = count - 1u;
		count = t2;
	} while (t2 != 0xFFFFu);
	d7 += 0x400u;
	a1 = test_values_001dc6_ADDRESS;
	count = 5u;
	do
	{
		r82 = DATA8(a1);
		a1++;
		send_sound_data_bits(d7);
		t3 = io_read8(IO_1C0401);
		d7 += 0x200u;
		t4 = count - 1u;
		count = t4;
	} while (t4 != 0xFFFFu);
	r79 = count;
}

/* Unused: Copies tile data from a table into video RAM at a destination address, writing each byte
   followed by a spacing byte derived from the data or a fixed value. */
void unreached_0199fe(uint16_t tile_index, uint32_t dest_address)
{
	uint8_t d6 = 0, d7 = 0;
	uint32_t a0 = 0, a4 = 0;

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
	a4 = TABLE32(data_019ad2, (uint32_t)(int16_t)tile_index);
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
			mem_write8(a0, d7 - 0x30u);
			a0++;
		}
	}
}

/* Unused: Traps execution by jumping to an invalid address. */
void unreached_019a50(uint32_t dest_address)
{
	invalid_jump(dest_address);
}
