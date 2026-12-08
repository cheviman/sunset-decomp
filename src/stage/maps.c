/**
 *    Name:        stage/maps.c
 *    Description: the stages' maps and the tiles they bring in
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Reads the wave's tile data from the source, decoding compressed rows into the tile data buffer and
   updating the source pointer. */
void load_wave_tile_data(uint32_t *p_tile_data, uint32_t *p_source_data)
{
	uint32_t tile_data = *p_tile_data;
	uint32_t source_data = *p_source_data;
	uint8_t row_index = 0;
	uint16_t count = 0, d7 = 0;
	uint32_t a1 = 0, a3 = 0, a4 = 0, a6 = 0, d6 = 0, d7_2 = 0, end_pointer = 0;
	uint16_t t1 = 0;

	d7 = unk_104301;
	d7 = (uint8_t)((uint32_t)d7 << 2);
	a6 = mem_read32(source_data + d7);
	a1 = mem_read32(a6 - 4u);
	r50 = mem_read32(a6);
	a6 += 4u;
	count = (uint16_t)(mem_read16(a6) - 1u);
	a4 = 0x1052F0u;
	a3 = a6 + 2u;
	source_data = a1 + (int16_t)mem_read16(a3);
	a3 += 2u;
	for (;;)
	{
		a4 += 0x10u;
		if (a4 >= unk_105800_ADDRESS)
			break;
		if (mem_read8(a4 + 1u) != 0u)
			continue;
		d7_2 = mem_read8(source_data);
		d7_2 = (uint8_t)(d7_2 << 2);
		tile_data = data_00c6c4[d7_2 / 4u];
		source_data++;
		d7_2 = mem_read8(source_data);
		d6 = d7_2;
		d7_2 = d7_2 & 0xFu;
		d7_2 = (uint8_t)(d7_2 << 3);
		d6 = d6 & 0xF0u;
		d6 = (uint16_t)(d6 << 5);
		tile_data = tile_data + d7_2 + d6;
		source_data++;
		for (;;)
		{
			d7 = mem_read16(source_data);
			source_data += 2u;
			if ((d7 & 0x8000u) == 0u)
				break;
			source_data = mem_read32(source_data);
		}
		mem_write16(a4, d7 & 0xFFu);
		row_index = (uint8_t)mem_read16(source_data);
		source_data += 2u;
		mem_write32(a4 + 2u, source_data);
		mem_write32(a4 + 6u, tile_data);
		mem_write32(a4 + 8u, r50);
		read_compressed_tile_row(row_index, a4, &end_pointer, &tile_data);
		r50 = end_pointer;
		t1 = count - 1u;
		count = t1;
		if (t1 == 0xFFFFu)
			break;
		source_data = a1 + (int16_t)mem_read16(a3);
		a3 += 2u;
	}
	r49 = a1;
	r51 = a3;
	r52 = a4;
	r64 = count;
	r65 = count;
	*p_tile_data = tile_data;
	*p_source_data = source_data;
}

/* Reads a compressed tile row from a table into the destination buffer, copying bytes and padding with
   zeros across gaps. */
void read_compressed_tile_row(uint8_t row_index, uint32_t table_base, uint32_t *p_end_pointer, uint32_t *p_destination)
{
	uint32_t destination = *p_destination;
	uint32_t count = 0, end_pointer = 0;
	uint16_t t9 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0;

	end_pointer = mem_read32(table_base + 8u) + (uint16_t)((row_index & 0xFFu) << 5);
	count = 3u;
	do
	{
		t1 = destination;
		destination++;
		mem_write8(t1, mem_read8(end_pointer));
		end_pointer++;
		t2 = destination;
		destination++;
		mem_write8(t2, mem_read8(end_pointer));
		end_pointer++;
		t3 = destination;
		destination++;
		mem_write8(t3, mem_read8(end_pointer));
		end_pointer++;
		t4 = destination;
		destination++;
		mem_write8(t4, mem_read8(end_pointer));
		end_pointer++;
		t5 = destination;
		destination++;
		mem_write8(t5, mem_read8(end_pointer));
		end_pointer++;
		t6 = destination;
		destination++;
		mem_write8(t6, mem_read8(end_pointer));
		end_pointer++;
		t7 = destination;
		destination++;
		mem_write8(t7, mem_read8(end_pointer));
		end_pointer++;
		t8 = destination;
		mem_write8(t8, mem_read8(end_pointer));
		destination += 0x79u;
		t9 = count - 1u;
		count = t9;
		end_pointer++;
	} while (t9 != 0xFFFFu);
	r82 = count;
	r84 = count;
	*p_end_pointer = end_pointer;
	*p_destination = destination;
}

/* Updates the wave display by iterating through 80 tile slots, decoding compressed tile data and
   managing animation state for each slot. */
void update_wave_tile_display(uint32_t *p_tile_data, uint32_t *p_source_data)
{
	uint32_t source_data = *p_source_data;
	uint8_t d4 = 0, row_index = 0;
	uint16_t count = 0;
	uint32_t a4 = 0, end_pointer = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	unk_10419B = 0u;
	a4 = 0x105300u;
	count = 0x4Fu;
	do
	{
		if (mem_read8(a4 + 1u) != 0u)
		{
			t1 = mem_read8(a4 + 1u);
			mem_write8(a4 + 1u, t1 - 1u);
			if (t1 == 1u)
			{
				source_data = mem_read32(a4 + 2u);
				*p_tile_data = mem_read32(a4 + 6u);
				for (;;)
				{
					d4 = mem_read8(source_data);
					r76 = d4;
					unk_10419B |= d4 & 0xFu;
					if ((d4 & 0x80u) != 0u)
					{
						mem_write8(a4 + 1u, 0u);
						break;
					}
					if ((d4 & 0x40u) != 0u)
					{
						source_data = mem_read32(source_data + 2u);
						continue;
					}
					if ((d4 & 0x20u) != 0u)
						break;
					if ((d4 & 0x10u) != 0u)
						mem_write8(a4, mem_read8(a4) ^ 0x10u);
					mem_write8(a4 + 1u, mem_read8(source_data + 1u));
					row_index = (uint8_t)mem_read16(source_data + 2u);
					read_compressed_tile_row(row_index, a4, &end_pointer, p_tile_data);
					r50 = end_pointer;
					if ((mem_read8(a4) & 0x10u) != 0u)
						source_data -= 4u;
					else
						source_data += 4u;
					mem_write32(a4 + 2u, source_data);
					break;
				}
			}
		}
		a4 += 0x10u;
		t2 = count - 1u;
		count = t2;
	} while (t2 != 0xFFFFu);
	r52 = a4;
	r74 = count;
	*p_source_data = source_data;
}

/* Parses a map block command from the stream, plays an optional sound, loads the metatile block, and
   advances the stream pointer. */
void parse_map_block_command(uint32_t *p_map_block_result, uint32_t *p_record_base, uint32_t *p_command_stream)
{
	uint32_t command_stream = *p_command_stream;
	uint8_t sound_byte = 0;
	uint16_t d7 = 0;
	uint32_t a4 = 0, a5 = 0, record_pointer = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0;

	a4 = unk_105900_ADDRESS;
	a5 = mem_read32(command_stream - 4u);
	unk_105902 = a5;
	for (;;)
	{
		d7 = mem_read16(command_stream);
		command_stream += 2u;
		if ((d7 & 0x8000u) == 0u)
			break;
		command_stream = a5 + (int16_t)mem_read16(command_stream);
	}
	if ((d7 & 0x2000u) != 0u)
	{
		stack = d7;
		sound_byte = (uint8_t)mem_read16(command_stream);
		stack_8 = command_stream + 2u;
		queue_or_play_sound(sound_byte, command_stream);
		command_stream = stack_8;
		d7 = (uint16_t)stack;
	}
	unk_105900 = d7 & 0xFFu;
	stack_C = a4;
	stack_8 = a5;
	stack = command_stream;
	record_pointer = a5 + (int16_t)mem_read16(command_stream);
	*p_map_block_result = load_map_block_from_record(record_pointer);
	a4 = stack_C;
	*p_record_base = stack_8;
	command_stream = stack + 2u;
	unk_105906 = command_stream;
	r52 = a4;
	*p_command_stream = command_stream;
}

/* Executes the next pending map block command, handling its optional sound, video effect, and metatile
   block load, then advances the command stream. */
void execute_next_map_command(void)
{
	uint8_t sound_byte = 0;
	uint16_t d4 = 0;
	uint32_t a4 = 0, a5 = 0, a6 = 0, record_pointer = 0;
	uint32_t stack = 0, stack_C = 0;
	uint8_t t1 = 0;
	uint32_t jump_target = 0;

	a4 = unk_105900_ADDRESS;
	unk_10419C = 0u;
	if ((uint8_t)unk_105900 != 0u)
	{
		t1 = (uint8_t)unk_105900;
		AS8(unk_105900) = t1 - 1u;
		if (t1 != 1u)
			return;
		a6 = unk_105906;
		a5 = unk_105902;
		for (;;)
		{
			d4 = mem_read16(a6);
			unk_10419C |= (d4 >> 8) & 0xFu;
			a6 += 2u;
			if ((d4 & 0x8000u) != 0u)
			{
				AS8(unk_105900) = 0u;
				return;
			}
			if ((d4 & 0x4000u) == 0u)
				break;
			a6 = a5 + (int16_t)mem_read16(a6);
		}
		if ((d4 & 0x2000u) != 0u)
		{
			sound_byte = (uint8_t)mem_read16(a6);
			stack = a6 + 2u;
			queue_or_play_sound(sound_byte, a6);
			a6 = stack;
		}
		if ((d4 & 0x1000u) != 0u)
		{
			stack = a6 + 4u;
			jump_target = mem_read32(a6);
			switch (jump_target)
			{
			case set_priority_layer_four_ADDRESS:
				set_priority_layer_four();
				break;
			case fill_palette_with_black_ADDRESS:
				a4 = fill_palette_with_black();
				break;
			case set_priority_layer_four_alt_ADDRESS:
				set_priority_layer_four_alt();
				break;
			case fill_palette_with_white_ADDRESS:
				a4 = fill_palette_with_white();
				break;
			case set_priority_layer_four_max_ADDRESS:
				set_priority_layer_four_max();
				break;
			}
			a6 = stack;
		}
		mem_write8(a4 + 1u, (uint8_t)d4);
		stack_C = a4;
		stack = a6;
		record_pointer = a5 + (int16_t)mem_read16(a6);
		load_map_block_from_record(record_pointer);
		a4 = stack_C;
		a6 = stack;
		if ((mem_read8(a4) & 0x10u) != 0u)
			a6 -= 4u;
		else
			a6 += 2u;
		mem_write32(a4 + 6u, a6);
	}
}
