/**
 *    Name:        stage/maps.c
 *    Description: the stages' maps and the tiles they bring in
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    09-12-2026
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
	uint16_t count = 0, d7_2 = 0, stage_area_offset = 0;
	uint32_t d7 = 0, end_pointer = 0, tile_row_index = 0, tile_row_offset = 0, tile_slot = 0, wave_data_base = 0, wave_header = 0, wave_row_offset_table = 0;
	uint16_t rows_remaining = 0;

	stage_area_offset = stage_area;
	stage_area_offset = (uint8_t)((uint32_t)stage_area_offset << 2);
	wave_header = mem_read32(source_data + stage_area_offset);
	wave_data_base = mem_read32(wave_header - 4u);
	script_arguments = mem_read32(wave_header);
	wave_header += 4u;
	count = (uint16_t)(mem_read16(wave_header) - 1u);
	tile_slot = 0x1052F0u;
	wave_row_offset_table = wave_header + 2u;
	source_data = wave_data_base + (int16_t)mem_read16(wave_row_offset_table);
	wave_row_offset_table += 2u;
	for (;;)
	{
		tile_slot += 0x10u;
		if (tile_slot >= palette_load_step_ADDRESS)
			break;
		if (mem_read8(tile_slot + 1u) != 0u)
			continue;
		tile_row_index = mem_read8(source_data);
		tile_row_index = (uint8_t)(tile_row_index << 2);
		tile_data = data_00c6c4[tile_row_index / 4u];
		source_data++;
		d7 = mem_read8(source_data);
		tile_row_offset = d7;
		d7 = d7 & 0xFu;
		d7 = (uint8_t)(d7 << 3);
		tile_row_offset = tile_row_offset & 0xF0u;
		tile_row_offset = (uint16_t)(tile_row_offset << 5);
		tile_data = tile_data + d7 + tile_row_offset;
		source_data++;
		for (;;)
		{
			d7_2 = mem_read16(source_data);
			source_data += 2u;
			if ((d7_2 & 0x8000u) == 0u)
				break;
			source_data = mem_read32(source_data);
		}
		mem_write16(tile_slot, d7_2 & 0xFFu);
		row_index = (uint8_t)mem_read16(source_data);
		source_data += 2u;
		mem_write32(tile_slot + 2u, source_data);
		mem_write32(tile_slot + 6u, tile_data);
		mem_write32(tile_slot + 8u, script_arguments);
		read_compressed_tile_row(row_index, tile_slot, &end_pointer, &tile_data);
		script_arguments = end_pointer;
		rows_remaining = count - 1u;
		count = rows_remaining;
		if (rows_remaining == 0xFFFFu)
			break;
		source_data = wave_data_base + (int16_t)mem_read16(wave_row_offset_table);
		wave_row_offset_table += 2u;
	}
	nearby_player = wave_data_base;
	stage_script_place = wave_row_offset_table;
	tile_ram_cursor = tile_slot;
	probe_x_0_7 = count;
	probe_x_8_15 = count;
	*p_tile_data = tile_data;
	*p_source_data = source_data;
}

/* Reads a compressed tile row from a table into the destination buffer, copying bytes and padding with
   zeros across gaps. */
void read_compressed_tile_row(uint8_t row_index, uint32_t table_base, uint32_t *p_end_pointer, uint32_t *p_destination)
{
	uint32_t destination = *p_destination;
	uint32_t count = 0, end_pointer = 0;
	uint16_t loop_count = 0;
	uint32_t tile_byte = 0, tile_byte_1 = 0, tile_byte_2 = 0, tile_byte_3 = 0, tile_byte_4 = 0, tile_byte_5 = 0, tile_byte_6 = 0, tile_byte_7 = 0;

	end_pointer = mem_read32(table_base + 8u) + (uint16_t)((row_index & 0xFFu) << 5);
	count = 3u;
	do
	{
		tile_byte = destination;
		destination++;
		mem_write8(tile_byte, mem_read8(end_pointer));
		end_pointer++;
		tile_byte_1 = destination;
		destination++;
		mem_write8(tile_byte_1, mem_read8(end_pointer));
		end_pointer++;
		tile_byte_2 = destination;
		destination++;
		mem_write8(tile_byte_2, mem_read8(end_pointer));
		end_pointer++;
		tile_byte_3 = destination;
		destination++;
		mem_write8(tile_byte_3, mem_read8(end_pointer));
		end_pointer++;
		tile_byte_4 = destination;
		destination++;
		mem_write8(tile_byte_4, mem_read8(end_pointer));
		end_pointer++;
		tile_byte_5 = destination;
		destination++;
		mem_write8(tile_byte_5, mem_read8(end_pointer));
		end_pointer++;
		tile_byte_6 = destination;
		destination++;
		mem_write8(tile_byte_6, mem_read8(end_pointer));
		end_pointer++;
		tile_byte_7 = destination;
		mem_write8(tile_byte_7, mem_read8(end_pointer));
		destination += 0x79u;
		loop_count = count - 1u;
		count = loop_count;
		end_pointer++;
	} while (loop_count != 0xFFFFu);
	fetch_x_offset_0_7 = count;
	fetch_x_offset_16_31 = count;
	*p_end_pointer = end_pointer;
	*p_destination = destination;
}

/* Updates the wave display by iterating through 80 tile slots, decoding compressed tile data and
   managing animation state for each slot. */
void update_wave_tile_display(uint32_t *p_tile_data, uint32_t *p_source_data)
{
	uint32_t source_data = *p_source_data;
	uint8_t row_index = 0, tile_flags = 0;
	uint16_t count = 0;
	uint32_t end_pointer = 0, tile_slot_address = 0;
	uint8_t tile_countdown = 0;
	uint16_t slot_remaining = 0;

	tile_slot_bits = 0u;
	tile_slot_address = 0x105300u;
	count = 0x4Fu;
	do
	{
		if (mem_read8(tile_slot_address + 1u) != 0u)
		{
			tile_countdown = mem_read8(tile_slot_address + 1u);
			mem_write8(tile_slot_address + 1u, tile_countdown - 1u);
			if (tile_countdown == 1u)
			{
				source_data = mem_read32(tile_slot_address + 2u);
				*p_tile_data = mem_read32(tile_slot_address + 6u);
				for (;;)
				{
					tile_flags = mem_read8(source_data);
					probe_tile_kind_0_15 = tile_flags;
					tile_slot_bits |= tile_flags & 0xFu;
					if ((tile_flags & 0x80u) != 0u)
					{
						mem_write8(tile_slot_address + 1u, 0u);
						break;
					}
					if ((tile_flags & 0x40u) != 0u)
					{
						source_data = mem_read32(source_data + 2u);
						continue;
					}
					if ((tile_flags & 0x20u) != 0u)
						break;
					if ((tile_flags & 0x10u) != 0u)
						mem_write8(tile_slot_address, mem_read8(tile_slot_address) ^ 0x10u);
					mem_write8(tile_slot_address + 1u, mem_read8(source_data + 1u));
					row_index = (uint8_t)mem_read16(source_data + 2u);
					read_compressed_tile_row(row_index, tile_slot_address, &end_pointer, p_tile_data);
					script_arguments = end_pointer;
					if ((mem_read8(tile_slot_address) & 0x10u) != 0u)
						source_data -= 4u;
					else
						source_data += 4u;
					mem_write32(tile_slot_address + 2u, source_data);
					break;
				}
			}
		}
		tile_slot_address += 0x10u;
		slot_remaining = count - 1u;
		count = slot_remaining;
	} while (slot_remaining != 0xFFFFu);
	tile_ram_cursor = tile_slot_address;
	probe_tile_number_8_15 = count;
	*p_source_data = source_data;
}

/* Parses a map block command from the stream, plays an optional sound, loads the metatile block, and
   advances the stream pointer. */
void parse_map_block_command(uint32_t *p_map_block_result, uint32_t *p_record_base, uint32_t *p_command_stream)
{
	uint32_t command_stream = *p_command_stream;
	uint8_t sound_byte = 0;
	uint16_t command_word = 0;
	uint32_t a4 = 0, record_base = 0, record_pointer = 0, tile_ram_base = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0;

	tile_ram_base = map_command_delay_ADDRESS;
	record_base = mem_read32(command_stream - 4u);
	map_command_base = record_base;
	for (;;)
	{
		command_word = mem_read16(command_stream);
		command_stream += 2u;
		if ((command_word & 0x8000u) == 0u)
			break;
		command_stream = record_base + (int16_t)mem_read16(command_stream);
	}
	if ((command_word & 0x2000u) != 0u)
	{
		stack = command_word;
		sound_byte = (uint8_t)mem_read16(command_stream);
		stack_8 = command_stream + 2u;
		queue_or_play_sound(sound_byte, command_stream);
		command_stream = stack_8;
		command_word = (uint16_t)stack;
	}
	map_command_delay = command_word & 0xFFu;
	stack_C = tile_ram_base;
	stack_8 = record_base;
	stack = command_stream;
	record_pointer = record_base + (int16_t)mem_read16(command_stream);
	*p_map_block_result = load_map_block_from_record(record_pointer);
	a4 = stack_C;
	record_base = stack_8;
	command_stream = stack + 2u;
	map_command_cursor = command_stream;
	tile_ram_cursor = a4;
	*p_record_base = record_base;
	*p_command_stream = command_stream;
}

/* Executes the next pending map block command, handling its optional sound, video effect, and metatile
   block load, then advances the command stream. */
void execute_next_map_command(void)
{
	uint8_t sound_byte = 0;
	uint16_t command_word = 0;
	uint32_t a4 = 0, a6 = 0, command_base = 0, command_cursor = 0, command_delay_ptr = 0, record_pointer = 0;
	uint32_t stack = 0, stack_C = 0;
	uint8_t delay_count = 0;
	uint32_t jump_target = 0;

	command_delay_ptr = map_command_delay_ADDRESS;
	map_command_bits = 0u;
	if ((uint8_t)map_command_delay != 0u)
	{
		delay_count = (uint8_t)map_command_delay;
		AS8(map_command_delay) = delay_count - 1u;
		if (delay_count != 1u)
			return;
		command_cursor = map_command_cursor;
		command_base = map_command_base;
		for (;;)
		{
			command_word = mem_read16(command_cursor);
			map_command_bits |= (command_word >> 8) & 0xFu;
			command_cursor += 2u;
			if ((command_word & 0x8000u) != 0u)
			{
				AS8(map_command_delay) = 0u;
				return;
			}
			if ((command_word & 0x4000u) == 0u)
				break;
			command_cursor = command_base + (int16_t)mem_read16(command_cursor);
		}
		if ((command_word & 0x2000u) != 0u)
		{
			sound_byte = (uint8_t)mem_read16(command_cursor);
			stack = command_cursor + 2u;
			queue_or_play_sound(sound_byte, command_cursor);
			command_cursor = stack;
		}
		if ((command_word & 0x1000u) != 0u)
		{
			stack = command_cursor + 4u;
			jump_target = mem_read32(command_cursor);
			switch (jump_target)
			{
			case set_priority_layer_four_ADDRESS:
				set_priority_layer_four();
				break;
			case fill_palette_with_black_ADDRESS:
				command_delay_ptr = fill_palette_with_black();
				break;
			case set_priority_layer_four_alt_ADDRESS:
				set_priority_layer_four_alt();
				break;
			case fill_palette_with_white_ADDRESS:
				command_delay_ptr = fill_palette_with_white();
				break;
			case set_priority_layer_four_max_ADDRESS:
				set_priority_layer_four_max();
				break;
			}
			command_cursor = stack;
		}
		mem_write8(command_delay_ptr + 1u, (uint8_t)command_word);
		stack_C = command_delay_ptr;
		stack = command_cursor;
		record_pointer = command_base + (int16_t)mem_read16(command_cursor);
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
