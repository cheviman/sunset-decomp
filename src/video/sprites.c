/**
 *    Name:        video/sprites.c
 *    Description: the sprites: the objects' sprite lists, blocks and their clearing
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    09-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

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
	uint16_t rows_left = 0;

	count = (uint16_t)(mem_read16(source_table) - 1u);
	source_table += 2u;
	do
	{
		OBJECT(dest_address)->sprite_flags = mem_read8(source_table);
		source_table += 2u;
		OBJECT(dest_address)->sprite_code = mem_read16(source_table);
		source_table += 2u;
		OBJECT(dest_address)->sprite_attributes = mem_read16(source_table);
		source_table += 2u;
		OBJECT(dest_address)->sprite_y = mem_read16(source_table);
		source_table += 2u;
		OBJECT(dest_address)->sprite_x = mem_read16(source_table);
		source_table += 2u;
		OBJECT(dest_address)->sprite_zoom_y = mem_read16(source_table);
		source_table += 2u;
		OBJECT(dest_address)->sprite_zoom_x = mem_read16(source_table);
		dest_address += 0x80u;
		rows_left = count - 1u;
		count = rows_left;
		source_table += 2u;
	} while (rows_left != 0xFFFFu);
}

/* Loads four sprite data blocks from source tables into sprite RAM regions, assigning each block an
   index. */
void load_sprite_block_data(void)
{
	uint8_t channel_index = 0;
	uint32_t object = 0, source = 0;

	object = SPRITE_RAM + 0xE00u;
	source = p1_game_controls_ADDRESS;
	channel_index = 0u;
	write_object_pair_if_enabled(channel_index, object, source);
	object = SPRITE_RAM + 0xF00u;
	source = p2_game_controls_ADDRESS;
	channel_index = 1u;
	write_object_pair_if_enabled(channel_index, object, source);
	object = SPRITE_RAM + 0x1000u;
	source = p3_game_controls_ADDRESS;
	channel_index = 2u;
	write_object_pair_if_enabled(channel_index, object, source);
	object = SPRITE_RAM + 0x1100u;
	source = p4_game_controls_ADDRESS;
	channel_index = 3u;
	probe_x_8_15 = 3u;
	write_object_pair_if_enabled(channel_index, object, source);
}

/* Writes two bytes from the source table into the object's offsets 0x40 and 0x41, but only when the bit
   for the given channel index is set in the enable mask. */
void write_object_pair_if_enabled(uint8_t channel_index, uint32_t object, uint32_t source)
{
	if ((players_playing & shl32(1u, (int)(channel_index))) != 0u)
	{
		OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFFFu) | ((mem_read8(source) & 0xFFu) << 24u);
		OBJECT(object)->link = (OBJECT(object)->link & 0xFF00FFFFu) | ((mem_read8(source + 4u) & 0xFFu) << 16u);
	}
}

/* Reads a pointer from a data table using the current index and stores the byte value and the pointer
   into two globals for later sprite setup. */
void load_sprite_pointer_from_table(void)
{
	uint32_t sprite_data_pointer = 0;

	sprite_data_pointer = TABLE32(data_0071ca, (uint32_t)(int16_t)((bounty_index - 1u) << 2));
	timed_spawn_delay = mem_read8(sprite_data_pointer);
	timed_spawn_cursor = sprite_data_pointer + 1u;
}

/* Reads the next event from the wave sequence, finds a free slot, and sets up the next timed wave event
   with a countdown. */
void schedule_next_wave_event(uint32_t event_data)
{
	uint32_t object = 0, wave_sequence_cursor = 0;
	uint8_t spawn_countdown = 0;

	if (timed_spawn_delay == 0u)
		return;
	spawn_countdown = timed_spawn_delay;
	timed_spawn_delay = spawn_countdown - 1u;
	if (spawn_countdown != 1u)
		return;
	wave_sequence_cursor = timed_spawn_cursor;
	event_data = (event_data & ~0xFFu) | mem_read8(wave_sequence_cursor);
	wave_sequence_cursor++;
	if ((uint8_t)event_data > 7u)
	{
		event_data = generate_random_seed(event_data);
		event_data = event_data & 7u;
	}
	for (;;)
	{
		object = 0x180000u + (int16_t)((uint32_t)(uint8_t)event_data << 8);
		if (OBJECT(object)->state == 0u)
			break;
		event_data = (event_data + 1u) & 7u;
	}
	OBJECT(object)->state = 1u;
	OBJECT(object)->target_angle = mem_read8(wave_sequence_cursor);
	wave_sequence_cursor += 2u;
	timed_spawn_delay = mem_read8(wave_sequence_cursor);
	timed_spawn_cursor = wave_sequence_cursor + 1u;
	timed_spawn_count++;
	if (timed_spawn_delay == 0u)
	{
		scene_minor_step++;
		subsubstep_timer = 0x60u;
		return;
	}
}

/* Iterates over sprite RAM entries and dispatches each active object's state, command, or event handler. */
void run_sprite_ram_handlers(uint32_t flags, uint32_t extra_one, uint32_t extra_two, uint32_t sound_number, uint32_t next_object)
{
	uint16_t state_offset = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, object = 0;

	object = SPRITE_RAM;
	do
	{
		if (OBJECT(object)->flags == 0u)
			object += 0x80u;
		else
		{
			state_offset = (uint16_t)((uint32_t)(int8_t)OBJECT(object)->state << 2);
			nearby_player = object + 0x80u;
			switch ((uint32_t)(int8_t)OBJECT(object)->kind)
			{
			case 0:
				sound_number = dispatch_horse_rider_state(sound_number, state_offset, object);
				break;
			case 1:
				next_object = run_boss_state(state_offset, object, next_object);
				break;
			case 2:
				dispatch_object_command(state_offset, object);
				break;
			case 3:
				run_animation_phase_action(state_offset, object, &sound_number, &next_object);
				break;
			case 4:
				dispatch_object_event(state_offset, object);
				break;
			}
			apply_object_frame(&flags, &ignored, &extra_one, &extra_two, &sound_number, &ignored_2, &ignored_3, &object, &ignored_4, &ignored_5, &next_object, &ignored_6);
			update_entity_scroll_position(object);
			update_group_members(&flags, &ignored_3, &ignored_7, &object);
		}
	} while (object < SPRITE_RAM + 0x1300u);
	write_protection_word();
}

/* Configures four sprite slots with link code 3, priority 2, position 0x4100, and assigns each a colour
   from the player colour table. */
void setup_four_player_sprites(void)
{
	OBJECT(SPRITE_RAM + 0xE00u)->kind = 3u;
	OBJECT(SPRITE_RAM + 0xE00u)->parts = 2u;
	OBJECT(SPRITE_RAM + 0xE00u)->status = 0u;
	OBJECT(SPRITE_RAM + 0xE00u)->speed &= 0xFFu;
	OBJECT(SPRITE_RAM + 0xE00u)->speed = (OBJECT(SPRITE_RAM + 0xE00u)->speed & 0xFF00u) | (p1_character & 0xFFu);
	OBJECT(SPRITE_RAM + 0xE00u)->flags = 0x41u;
	OBJECT(SPRITE_RAM + 0xE00u)->contact_mask = 0u;
	OBJECT(SPRITE_RAM + 0xE80u)->flags = 0x41u;
	OBJECT(SPRITE_RAM + 0xE80u)->contact_mask = 0u;
	OBJECT(SPRITE_RAM + 0xF00u)->kind = 3u;
	OBJECT(SPRITE_RAM + 0xF00u)->parts = 2u;
	OBJECT(SPRITE_RAM + 0xF00u)->status = 1u;
	OBJECT(SPRITE_RAM + 0xF00u)->speed &= 0xFFu;
	OBJECT(SPRITE_RAM + 0xF00u)->speed = (OBJECT(SPRITE_RAM + 0xF00u)->speed & 0xFF00u) | (p2_character & 0xFFu);
	OBJECT(SPRITE_RAM + 0xF00u)->flags = 0x41u;
	OBJECT(SPRITE_RAM + 0xF00u)->contact_mask = 0u;
	OBJECT(SPRITE_RAM + 0xF80u)->flags = 0x41u;
	OBJECT(SPRITE_RAM + 0xF80u)->contact_mask = 0u;
	OBJECT(SPRITE_RAM + 0x1000u)->kind = 3u;
	OBJECT(SPRITE_RAM + 0x1000u)->parts = 2u;
	OBJECT(SPRITE_RAM + 0x1000u)->status = 2u;
	OBJECT(SPRITE_RAM + 0x1000u)->speed &= 0xFFu;
	OBJECT(SPRITE_RAM + 0x1000u)->speed = (OBJECT(SPRITE_RAM + 0x1000u)->speed & 0xFF00u) | (p3_character & 0xFFu);
	OBJECT(SPRITE_RAM + 0x1000u)->flags = 0x41u;
	OBJECT(SPRITE_RAM + 0x1000u)->contact_mask = 0u;
	OBJECT(SPRITE_RAM + 0x1080u)->flags = 0x41u;
	OBJECT(SPRITE_RAM + 0x1080u)->contact_mask = 0u;
	OBJECT(SPRITE_RAM + 0x1100u)->kind = 3u;
	OBJECT(SPRITE_RAM + 0x1100u)->parts = 2u;
	OBJECT(SPRITE_RAM + 0x1100u)->status = 3u;
	OBJECT(SPRITE_RAM + 0x1100u)->speed &= 0xFFu;
	OBJECT(SPRITE_RAM + 0x1100u)->speed = (OBJECT(SPRITE_RAM + 0x1100u)->speed & 0xFF00u) | (p4_character & 0xFFu);
	OBJECT(SPRITE_RAM + 0x1100u)->flags = 0x41u;
	OBJECT(SPRITE_RAM + 0x1100u)->contact_mask = 0u;
	OBJECT(SPRITE_RAM + 0x1180u)->flags = 0x41u;
	OBJECT(SPRITE_RAM + 0x1180u)->contact_mask = 0u;
	script_arguments = SPRITE_RAM + 0x1000u;
}

/* Clears eight sprite slots in sprite RAM by writing priority and size words and zeroing their control
   bytes. */
void init_sprite_slots(void)
{
	uint16_t count = 0;
	uint32_t object = 0;
	uint16_t slot_index = 0;

	object = SPRITE_RAM;
	count = 7u;
	do
	{
		OBJECT(object)->flags = 0x41u;
		OBJECT(object)->contact_mask = 0u;
		OBJECT(object + 0x80u)->flags = 0x41u;
		OBJECT(object + 0x80u)->contact_mask = 0u;
		OBJECT(object)->kind = 0u;
		OBJECT(object)->parts = 2u;
		OBJECT(object)->angle = 7u - count;
		slot_index = count - 1u;
		count = slot_index;
		object += 0x100u;
	} while (slot_index != 0xFFFFu);
	probe_x_8_15 = count;
}

/* Configures four sprite slots with link code 1, priority 2, position 0xC100, and assigns each a colour
   from the player colour table. */
void setup_four_sprites_high_priority(void)
{
	OBJECT(SPRITE_RAM + 0x800u)->kind = 1u;
	OBJECT(SPRITE_RAM + 0x800u)->parts = 2u;
	OBJECT(SPRITE_RAM + 0x800u)->status = 0u;
	OBJECT(SPRITE_RAM + 0x800u)->speed &= 0xFFu;
	OBJECT(SPRITE_RAM + 0x800u)->speed = (OBJECT(SPRITE_RAM + 0x800u)->speed & 0xFF00u) | (p1_character & 0xFFu);
	OBJECT(SPRITE_RAM + 0x800u)->flags = 0xC1u;
	OBJECT(SPRITE_RAM + 0x800u)->contact_mask = 0u;
	OBJECT(SPRITE_RAM + 0x880u)->flags = 0xC1u;
	OBJECT(SPRITE_RAM + 0x880u)->contact_mask = 0u;
	OBJECT(SPRITE_RAM + 0x900u)->kind = 1u;
	OBJECT(SPRITE_RAM + 0x900u)->parts = 2u;
	OBJECT(SPRITE_RAM + 0x900u)->status = 1u;
	OBJECT(SPRITE_RAM + 0x900u)->speed &= 0xFFu;
	OBJECT(SPRITE_RAM + 0x900u)->speed = (OBJECT(SPRITE_RAM + 0x900u)->speed & 0xFF00u) | (p2_character & 0xFFu);
	OBJECT(SPRITE_RAM + 0x900u)->flags = 0xC1u;
	OBJECT(SPRITE_RAM + 0x900u)->contact_mask = 0u;
	OBJECT(SPRITE_RAM + 0x980u)->flags = 0xC1u;
	OBJECT(SPRITE_RAM + 0x980u)->contact_mask = 0u;
	OBJECT(SPRITE_RAM + 0xA00u)->kind = 1u;
	OBJECT(SPRITE_RAM + 0xA00u)->parts = 2u;
	OBJECT(SPRITE_RAM + 0xA00u)->status = 2u;
	OBJECT(SPRITE_RAM + 0xA00u)->speed &= 0xFFu;
	OBJECT(SPRITE_RAM + 0xA00u)->speed = (OBJECT(SPRITE_RAM + 0xA00u)->speed & 0xFF00u) | (p3_character & 0xFFu);
	OBJECT(SPRITE_RAM + 0xA00u)->flags = 0xC1u;
	OBJECT(SPRITE_RAM + 0xA00u)->contact_mask = 0u;
	OBJECT(SPRITE_RAM + 0xA80u)->flags = 0xC1u;
	OBJECT(SPRITE_RAM + 0xA80u)->contact_mask = 0u;
	OBJECT(SPRITE_RAM + 0xB00u)->kind = 1u;
	OBJECT(SPRITE_RAM + 0xB00u)->parts = 2u;
	OBJECT(SPRITE_RAM + 0xB00u)->status = 3u;
	OBJECT(SPRITE_RAM + 0xB00u)->speed &= 0xFFu;
	OBJECT(SPRITE_RAM + 0xB00u)->speed = (OBJECT(SPRITE_RAM + 0xB00u)->speed & 0xFF00u) | (p4_character & 0xFFu);
	OBJECT(SPRITE_RAM + 0xB00u)->flags = 0xC1u;
	OBJECT(SPRITE_RAM + 0xB00u)->contact_mask = 0u;
	OBJECT(SPRITE_RAM + 0xB80u)->flags = 0xC1u;
	OBJECT(SPRITE_RAM + 0xB80u)->contact_mask = 0u;
}

/* Configures two sprite slots with link code 2, priority 1, and position 0xC100. */
void setup_two_sprites_link_one(void)
{
	OBJECT(SPRITE_RAM + 0xC00u)->kind = 2u;
	OBJECT(SPRITE_RAM + 0xC00u)->parts = 1u;
	OBJECT(SPRITE_RAM + 0xC00u)->status = 0u;
	OBJECT(SPRITE_RAM + 0xC00u)->flags = 0xC1u;
	OBJECT(SPRITE_RAM + 0xC00u)->contact_mask = 0u;
	OBJECT(SPRITE_RAM + 0xC80u)->kind = 2u;
	OBJECT(SPRITE_RAM + 0xC80u)->parts = 1u;
	OBJECT(SPRITE_RAM + 0xC80u)->status = 1u;
	OBJECT(SPRITE_RAM + 0xC80u)->flags = 0xC1u;
	OBJECT(SPRITE_RAM + 0xC80u)->contact_mask = 0u;
}

/* Writes fixed values to two sprite slots to configure an explosion or effect sprite pair. */
void setup_explosion_sprite_pair(void)
{
	OBJECT(SPRITE_RAM + 0x1200u)->kind = 4u;
	OBJECT(SPRITE_RAM + 0x1200u)->parts = 2u;
	OBJECT(SPRITE_RAM + 0x1200u)->flags = 0xC1u;
	OBJECT(SPRITE_RAM + 0x1200u)->contact_mask = 0u;
	OBJECT(SPRITE_RAM + 0x1280u)->flags = 0xC1u;
	OBJECT(SPRITE_RAM + 0x1280u)->contact_mask = 0u;
}

/* Increments a single byte at a sprite RAM address by one. */
void increment_sprite_field(void)
{
	OBJECT(SPRITE_RAM + 0x1200u)->state++;
}

/* Walks a data stream clearing sprite pairs with clear_sprite_pair until it reaches the 0x3F terminator
   byte, outputting the final VRAM position and stream pointer. */
void clear_sprites_to_terminator(uint32_t *p_output_vram_pos, uint32_t *p_data_stream)
{
	uint32_t data_stream = *p_data_stream;
	uint8_t clear_count = 0, opcode = 0;
	uint32_t output_vram_pos = 0;

	for (;;)
	{
		output_vram_pos = mem_read32(data_stream);
		tile_ram_cursor = output_vram_pos;
		data_stream += 5u;
		for (;;)
		{
			opcode = mem_read8(data_stream);
			data_stream++;
			if (opcode == 0x3Fu)
			{
				fetch_x_offset_0_7 = opcode;
				*p_output_vram_pos = output_vram_pos;
				*p_data_stream = data_stream;
				return;
			}
			if (opcode == 0x2Fu)
				break;
			clear_count = (uint8_t)(ground_distance_0_7 & 0xFFu);
			output_vram_pos = (output_vram_pos & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
			output_vram_pos = clear_sprite_pair(clear_count, output_vram_pos);
		}
	}
}

/* Clears one or two sprites at the tile RAM position to color zero with priority 0x10 and advances the
   pointer. */
uint32_t clear_sprite_pair(uint8_t clear_count, uint32_t tile_ram)
{
	uint32_t second_sprite_base_address = 0, first_sprite_base_address = 0;

	if (clear_count != 0u)
	{
		mem_write8(tile_ram + 0x80u, 0u);
		mem_write8(tile_ram + 0x81u, 0x10u);
		mem_write8(tile_ram, 0u);
		tile_ram++;
		mem_write8(tile_ram, 0x10u);
		tile_ram++;
		mem_write8(tile_ram + 0x80u, 0u);
		mem_write8(tile_ram + 0x81u, 0x10u);
		mem_write8(tile_ram, 0u);
		tile_ram++;
		second_sprite_base_address = tile_ram;
		tile_ram++;
		tile_ram_cursor = tile_ram;
		mem_write8(second_sprite_base_address, 0x10u);
		return tile_ram;
	}
	mem_write8(tile_ram + 0x80u, 0u);
	mem_write8(tile_ram + 0x81u, 0x10u);
	mem_write8(tile_ram, 0u);
	tile_ram++;
	first_sprite_base_address = tile_ram;
	tile_ram++;
	tile_ram_cursor = tile_ram;
	mem_write8(first_sprite_base_address, 0x10u);
	return tile_ram;
}

/* Loads the VRAM position from the record, advances past it, and draws a mixed string of character
   glyphs and sprite digits. */
void draw_mixed_score_record(uint32_t record, uint32_t *p_vram_position, uint32_t *p_font_table)
{
	*p_vram_position = mem_read32(record);
	tile_ram_cursor = *p_vram_position;
	record += 4u;
	draw_mixed_digit_record(record, p_vram_position, p_font_table);
}

/* Reads two control bytes from the record and draws a mixed string of character glyphs and sprite digits
   from the remaining data. */
void draw_mixed_digit_record(uint32_t record, uint32_t *p_vram_position, uint32_t *p_font_table)
{
	uint8_t font_index = 0, is_sprite = 0;

	is_sprite = mem_read8(record);
	record++;
	font_index = mem_read8(record);
	record++;
	draw_mixed_digit_string(is_sprite, font_index, record, p_vram_position, p_font_table);
}

/* Reads a VRAM position and glyph count from the command data, then clears the matching sprite digit
   pairs at that position. */
void clear_score_display(uint32_t command_data)
{
	uint32_t vram_position = 0;

	vram_position = mem_read32(command_data);
	tile_ram_cursor = vram_position;
	command_data += 5u;
	ground_distance_0_7 = mem_read8(command_data);
	command_data++;
	clear_sprite_digits(vram_position, command_data);
}

/* Draws a mixed string of character glyphs and sprite digits from the data stream, switching from glyph
   mode to sprite-digit mode when it hits the separator byte. */
void draw_mixed_digit_string(uint8_t is_sprite, uint16_t font_index, uint32_t data_stream, uint32_t *p_vram_position, uint32_t *p_font_table)
{
	uint8_t stream_byte = 0;

	font_index = (uint16_t)((font_index & 1u) << 2);
	*p_font_table = font_table_0090e4[font_index / 4u];
	probe_tile_kind_0_15 = (uint8_t)((uint32_t)is_sprite << 5);
	for (;;)
	{
		stream_byte = mem_read8(data_stream);
		data_stream++;
		if (stream_byte == 0x3Fu)
		{
			return;
		}
		if (stream_byte == 0x2Fu)
			break;
		stream_byte -= 0x30u;
		*p_vram_position = draw_sprite_or_glyph((uint8_t)font_index, stream_byte, *p_vram_position, *p_font_table);
	}
	ground_distance_0_7 = font_index;
	draw_sprite_digits(*p_font_table, p_vram_position, &data_stream);
}

/* Reads digit glyphs from the data stream and clears matching sprite pairs at the tile RAM position
   until it reaches the terminator. */
uint32_t clear_sprite_digits(uint32_t vram_position, uint32_t data_stream)
{
	uint8_t clear_count = 0, opcode = 0;
	uint32_t result_vram_position = 0;

	for (;;)
	{
		opcode = mem_read8(data_stream);
		data_stream++;
		if (opcode == 0x3Fu)
			return vram_position;
		if (opcode == 0x2Fu)
			break;
		clear_count = (uint8_t)(ground_distance_0_7 & 0xFFu);
		vram_position = (vram_position & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
		vram_position = clear_sprite_pair(clear_count, vram_position);
	}
	clear_sprites_to_terminator(&result_vram_position, &data_stream);
	return result_vram_position;
}

/* Draws a stage's text block from its stage-text table, clearing blank cells and writing glyphs for the
   ones with sprite data, until it reaches the end marker. */
void draw_stage_text_block(uint8_t stage_index, uint32_t *p_sprite_table, uint32_t *p_end_pointer)
{
	uint8_t priority = 0, text_byte = 0;
	uint16_t glyph_code = 0;
	uint32_t a4 = 0, end_pointer = 0, tile_address = 0;

	*p_sprite_table = draw_score_with_font_ADDRESS;
	if ((stage_index & 0x80u) != 0u)
	{
		end_pointer = stage_texts_33[stage_index & 0x7Fu];
		for (;;)
		{
			a4 = mem_read32(end_pointer);
			tile_ram_cursor = a4;
			end_pointer += 5u;
			for (;;)
			{
				text_byte = mem_read8(end_pointer);
				end_pointer++;
				if (text_byte == 0x3Fu)
				{
					fetch_x_offset_0_7 = text_byte;
					*p_end_pointer = end_pointer;
					return;
				}
				if (text_byte == 0x2Fu)
					break;
				a4 = (a4 & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
				a4 = clear_sprite_quad_large(a4);
			}
		}
	}
	end_pointer = stage_texts_33[stage_index & 0x7Fu];
	for (;;)
	{
		tile_address = mem_read32(end_pointer);
		tile_ram_cursor = tile_address;
		end_pointer += 4u;
		probe_tile_kind_0_15 = (uint8_t)((uint32_t)mem_read8(end_pointer) << 5);
		end_pointer++;
		for (;;)
		{
			glyph_code = mem_read8(end_pointer);
			end_pointer++;
			if (glyph_code == 0x3Fu)
			{
				fetch_x_offset_0_7 = glyph_code;
				*p_end_pointer = end_pointer;
				return;
			}
			if (glyph_code == 0x2Fu)
				break;
			glyph_code = (uint8_t)(glyph_code - 0x30u);
			priority = (uint8_t)(probe_tile_kind_0_15 & 0xFFu);
			tile_address = (tile_address & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
			tile_address = draw_sprite_quad_large(priority, glyph_code, tile_address, *p_sprite_table);
		}
	}
}

/* Writes two quads of sprite data from the tile table into tile RAM at four layer offsets, applies
   priority, and advances the tile pointer. */
uint32_t draw_sprite_quad_large(uint8_t priority, uint16_t sprite_index, uint32_t tile_ram, uint32_t tile_data)
{
	uint8_t priority_byte = 0;
	uint32_t quad_base = 0;

	if (sprite_index == 0xFEu)
	{
		tile_ram += 4u;
		tile_ram_cursor = tile_ram;
		return tile_ram;
	}
	priority_byte = (uint8_t)priority;
	if (sprite_index != 0x10u)
	{
		priority_byte += 0x1Eu;
		if (sprite_index <= 9u)
			priority_byte++;
	}
	sprite_index = (uint16_t)((uint32_t)sprite_index << 3);
	mem_write8(tile_ram + 0x180u, priority_byte);
	mem_write8(tile_ram + 0x181u, mem_read8(tile_data + 3u + sprite_index));
	mem_write8(tile_ram + 0x100u, priority_byte);
	mem_write8(tile_ram + 0x101u, mem_read8(tile_data + 2u + sprite_index));
	mem_write8(tile_ram + 0x80u, priority_byte);
	mem_write8(tile_ram + 0x81u, mem_read8(tile_data + 1u + sprite_index));
	mem_write8(tile_ram, priority_byte);
	tile_ram++;
	mem_write8(tile_ram, mem_read8(tile_data + sprite_index));
	tile_ram++;
	mem_write8(tile_ram + 0x180u, priority_byte);
	mem_write8(tile_ram + 0x181u, mem_read8(tile_data + 7u + sprite_index));
	mem_write8(tile_ram + 0x100u, priority_byte);
	mem_write8(tile_ram + 0x101u, mem_read8(tile_data + 6u + sprite_index));
	mem_write8(tile_ram + 0x80u, priority_byte);
	mem_write8(tile_ram + 0x81u, mem_read8(tile_data + 5u + sprite_index));
	mem_write8(tile_ram, priority_byte);
	tile_ram++;
	quad_base = tile_ram;
	tile_ram++;
	tile_ram_cursor = tile_ram;
	mem_write8(quad_base, mem_read8(tile_data + 4u + sprite_index));
	return tile_ram;
}

/* Clears two quads of sprite data at four layer offsets in tile RAM to color zero with priority 0x10 and
   advances the tile pointer. */
uint32_t clear_sprite_quad_large(uint32_t tile_ram)
{
	uint32_t second_tile_base = 0;

	mem_write8(tile_ram + 0x180u, 0u);
	mem_write8(tile_ram + 0x181u, 0x10u);
	mem_write8(tile_ram + 0x100u, 0u);
	mem_write8(tile_ram + 0x101u, 0x10u);
	mem_write8(tile_ram + 0x80u, 0u);
	mem_write8(tile_ram + 0x81u, 0x10u);
	mem_write8(tile_ram, 0u);
	tile_ram++;
	mem_write8(tile_ram, 0x10u);
	tile_ram++;
	mem_write8(tile_ram + 0x180u, 0u);
	mem_write8(tile_ram + 0x181u, 0x10u);
	mem_write8(tile_ram + 0x100u, 0u);
	mem_write8(tile_ram + 0x101u, 0x10u);
	mem_write8(tile_ram + 0x80u, 0u);
	mem_write8(tile_ram + 0x81u, 0x10u);
	mem_write8(tile_ram, 0u);
	tile_ram++;
	second_tile_base = tile_ram;
	tile_ram++;
	tile_ram_cursor = tile_ram;
	mem_write8(second_tile_base, 0x10u);
	return tile_ram;
}

/* Unused: Draws sprite quads for each glyph in a text block at the given priority, reading a new tile
   address and priority when it hits a section separator. */
void unreached_009512(uint8_t priority, uint32_t tile_ram, uint32_t text_data)
{
	uint16_t glyph_code = 0;
	uint32_t tile_data = 0;

	tile_data = draw_score_with_font_ADDRESS;
	priority = (uint8_t)((uint32_t)priority << 5);
	for (;;)
	{
		glyph_code = mem_read8(text_data);
		text_data++;
		if (glyph_code == 0x3Fu)
			break;
		if (glyph_code == 0x2Fu)
		{
			tile_ram = mem_read32(text_data);
			tile_ram_cursor = tile_ram;
			text_data += 4u;
			priority = (uint8_t)((uint32_t)mem_read8(text_data) << 5);
			text_data++;
			continue;
		}
		glyph_code = (uint8_t)(glyph_code - 0x30u);
		tile_ram = (tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
		tile_ram = draw_sprite_quad_large(priority, glyph_code, tile_ram, tile_data);
	}
}

/* Unused: Clears sprite quads for each glyph in a text block, reading a new tile address at section
   separators, until the end marker. */
void unreached_00951e(uint32_t tile_ram, uint32_t text_data)
{
	uint8_t text_byte = 0;

	for (;;)
	{
		text_byte = mem_read8(text_data);
		text_data++;
		if (text_byte == 0x3Fu)
			break;
		if (text_byte == 0x2Fu)
		{
			tile_ram = mem_read32(text_data);
			tile_ram_cursor = tile_ram;
			text_data += 5u;
			continue;
		}
		tile_ram = (tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
		tile_ram = clear_sprite_quad_large(tile_ram);
	}
}

/* Computes the differences between pairs of 16-bit score values and stores them as deltas. */
void update_score_differences(void)
{
	layer_a_moved_x = (((uint32_t)layer_a_scroll_x_high << 8u) | layer_a_scroll_x_low) - (uint16_t)(layer_a_last_x >> 16u);
	layer_a_moved_y = (uint16_t)(layer_a_scroll_y >> 16u) - (uint16_t)(layer_a_last_y >> 16u);
	layer_b_moved_x = (uint16_t)(layer_b_scroll_x >> 16u) - (uint16_t)(layer_b_last_x >> 16u);
	layer_b_moved_y = (uint16_t)(layer_b_scroll_y >> 16u) - (uint16_t)(layer_b_last_y >> 16u);
	third_layer_moved_x = (uint16_t)(third_scroll_x >> 16u) - (uint16_t)(third_layer_last_x >> 16u);
	third_layer_moved_y = (uint16_t)(third_scroll_y >> 16u) - (uint16_t)(third_layer_last_y >> 16u);
}

/* Resolves sprite overlaps by checking players, linking explosion shrapnel, updating shadows, copying
   direction and flags to upper sprites, and setting lower sprite priorities. */
void resolve_all_sprite_overlaps(void)
{
	resolve_sprite_overlaps();
	if (vblank_cleared_hold == 0u)
	{
		link_explosion_shrapnel_sprites();
		update_sprite_shadows();
	}
	copy_direction_to_upper_sprites();
	sync_flags_to_upper_sprites();
	set_priority_for_lower_sprites();
}

/* Checks each active player sprite against the four fixed sprites and updates their priority and flip
   when they overlap. */
void resolve_sprite_overlaps(void)
{
	uint16_t box_height = 0, box_width = 0, box_x = 0, box_y = 0, combined_height = 0, combined_width = 0, d4 = 0, d5 = 0, d6 = 0, d7 = 0, x_distance = 0, y_distance = 0;
	uint32_t object = 0, object_2 = 0;
	uint16_t box_x_2 = 0, box_y_2 = 0, box_x_3 = 0, box_y_3 = 0, box_x_4 = 0, box_y_4 = 0, box_x_5 = 0, box_y_5 = 0;

	object = SPRITE_RAM;
	do
	{
		if ((OBJECT(object)->combat & 0x80u) != 0u)
		{
			box_x = OBJECT(object)->box_x;
			box_y = OBJECT(object)->box_y;
			box_width = OBJECT(object)->box_width;
			box_height = OBJECT(object)->box_height;
			object_2 = SPRITE_RAM + 0x1C80u;
			if ((OBJECT(SPRITE_RAM + 0x1C80u)->flags & 1u) != 0u)
			{
				combined_width = (uint16_t)(OBJECT(object_2)->box_width + box_width);
				box_x_2 = OBJECT(object_2)->box_x;
				x_distance = (uint16_t)(box_x_2 - box_x);
				if (box_x_2 < box_x)
					x_distance = (uint16_t)(0u - x_distance);
				if (x_distance <= combined_width)
				{
					combined_height = (uint16_t)(OBJECT(object_2)->box_height + box_height);
					box_y_2 = OBJECT(object_2)->box_y;
					y_distance = (uint16_t)(box_y_2 - box_y);
					if (box_y_2 < box_y)
						y_distance = (uint16_t)(0u - y_distance);
					if (y_distance <= combined_height && OBJECT(object_2)->state != 4u)
						update_sprite_priority_and_flip(object, object_2);
				}
			}
			object_2 = SPRITE_RAM + 0x1F80u;
			if ((OBJECT(SPRITE_RAM + 0x1F80u)->flags & 1u) != 0u)
			{
				d6 = (uint16_t)(OBJECT(object_2)->box_width + box_width);
				box_x_3 = OBJECT(object_2)->box_x;
				d4 = (uint16_t)(box_x_3 - box_x);
				if (box_x_3 < box_x)
					d4 = (uint16_t)(0u - d4);
				if (d4 <= d6)
				{
					d7 = (uint16_t)(OBJECT(object_2)->box_height + box_height);
					box_y_3 = OBJECT(object_2)->box_y;
					d5 = (uint16_t)(box_y_3 - box_y);
					if (box_y_3 < box_y)
						d5 = (uint16_t)(0u - d5);
					if (d5 <= d7 && OBJECT(object_2)->state != 4u)
						update_sprite_priority_and_flip(object, object_2);
				}
			}
			object_2 = SPRITE_RAM + 0x2280u;
			if ((OBJECT(SPRITE_RAM + 0x2280u)->flags & 1u) != 0u)
			{
				d6 = (uint16_t)(OBJECT(object_2)->box_width + box_width);
				box_x_4 = OBJECT(object_2)->box_x;
				d4 = (uint16_t)(box_x_4 - box_x);
				if (box_x_4 < box_x)
					d4 = (uint16_t)(0u - d4);
				if (d4 <= d6)
				{
					d7 = (uint16_t)(OBJECT(object_2)->box_height + box_height);
					box_y_4 = OBJECT(object_2)->box_y;
					d5 = (uint16_t)(box_y_4 - box_y);
					if (box_y_4 < box_y)
						d5 = (uint16_t)(0u - d5);
					if (d5 <= d7 && OBJECT(object_2)->state != 4u)
						update_sprite_priority_and_flip(object, object_2);
				}
			}
			object_2 = SPRITE_RAM + 0x2580u;
			if ((OBJECT(SPRITE_RAM + 0x2580u)->flags & 1u) != 0u)
			{
				d6 = (uint16_t)(OBJECT(object_2)->box_width + box_width);
				box_x_5 = OBJECT(object_2)->box_x;
				d4 = (uint16_t)(box_x_5 - box_x);
				if (box_x_5 < box_x)
					d4 = (uint16_t)(0u - d4);
				if (d4 <= d6)
				{
					d7 = (uint16_t)(OBJECT(object_2)->box_height + box_height);
					box_y_5 = OBJECT(object_2)->box_y;
					d5 = (uint16_t)(box_y_5 - box_y);
					if (box_y_5 < box_y)
						d5 = (uint16_t)(0u - d5);
					if (d5 <= d7 && OBJECT(object_2)->state != 4u)
						update_sprite_priority_and_flip(object, object_2);
				}
			}
		}
		object += 0x80u;
	} while (object != SPRITE_RAM + 0x200u);
}

/* Sets the sprite's layer priority and flip flag based on a state value, and updates a second sprite's
   priority and flip when conditions are met. */
void update_sprite_priority_and_flip(uint32_t sprite, uint32_t related_sprite)
{
	uint8_t attack_state = 0, priority = 0;
	uint8_t attack_type = 0;

	attack_type = OBJECT(sprite)->attack & 0xFu;
	attack_state = attack_type;
	if (attack_type == 0u)
	{
		priority = 0u;
		if ((OBJECT(sprite)->combat & 1u) == 0u)
		{
			set_active_sprite_priority(priority, sprite, related_sprite);
			return;
		}
		return;
	}
	if ((OBJECT(related_sprite)->combat & 1u) != 0u || OBJECT(sprite)->hit == 0xAu)
		return;
	if (attack_state != 0xEu)
	{
		if (attack_state == 0xFu && (OBJECT(related_sprite)->target_angle & 2u) != 0u)
		{
			priority = 0xBu;
			set_active_sprite_priority(priority, sprite, related_sprite);
			OBJECT(related_sprite)->hit = ((OBJECT(sprite)->angle + 8u) & 0xF0u) | (OBJECT(sprite)->attack & 0xFu);
			OBJECT(related_sprite)->combat |= 1u;
			return;
		}
		priority = 0xAu;
		set_active_sprite_priority(priority, sprite, related_sprite);
		OBJECT(related_sprite)->hit = ((OBJECT(sprite)->angle + 8u) & 0xF0u) | (OBJECT(sprite)->attack & 0xFu);
		OBJECT(related_sprite)->combat |= 1u;
		return;
	}
	if ((OBJECT(related_sprite)->target_angle & 1u) == 0u)
	{
		priority = 0xAu;
		set_active_sprite_priority(priority, sprite, related_sprite);
	}
	else
	{
		priority = 0xBu;
		set_active_sprite_priority(priority, sprite, related_sprite);
	}
	OBJECT(related_sprite)->hit = ((OBJECT(sprite)->angle + 8u) & 0xF0u) | (OBJECT(sprite)->attack & 0xFu);
	OBJECT(related_sprite)->combat |= 1u;
}

/* Sets the sprite's priority tier (1, 2, 4 or 8) based on its sprite RAM address and enables it. */
void set_active_sprite_priority(uint8_t priority, uint32_t sprite, uint32_t sprite_ram)
{
	uint8_t priority_tier = 0;

	priority_tier = 1u;
	if (sprite_ram >= SPRITE_RAM + 0x1F80u)
	{
		priority_tier = 2u;
		if (sprite_ram >= SPRITE_RAM + 0x2280u)
		{
			priority_tier = 4u;
			if (sprite_ram >= SPRITE_RAM + 0x2580u)
				priority_tier = 8u;
		}
	}
	OBJECT(sprite)->combat_detail = (OBJECT(sprite)->combat_detail & ~0xFu) | priority_tier;
	OBJECT(sprite)->combat = 1u;
	OBJECT(sprite)->hit = priority;
}

/* For each visible explosion, copies its facing and colour onto nearby shrapnel sprites when they
   overlap, falling back to further sprites if the closest ones are busy or out of range. */
void link_explosion_shrapnel_sprites(void)
{
	bool first_candidate_rejected = false, second_candidate_rejected = false;
	uint16_t box_height = 0, box_x = 0, box_y = 0, combined_height = 0, combined_width = 0, d4 = 0, d5 = 0, d6 = 0, d7 = 0, explosion_width = 0, horizontal_distance = 0, vertical_distance = 0;
	uint32_t object = 0, object_2 = 0;
	uint16_t box_width = 0, box_x_2 = 0, box_y_2 = 0, box_x_3 = 0, box_y_3 = 0, box_x_4 = 0, box_y_4 = 0, box_x_5 = 0, box_y_5 = 0;

	object = SPRITE_RAM + 0x200u;
	do
	{
		if ((OBJECT(object)->combat & 0x80u) != 0u)
		{
			box_x = OBJECT(object)->box_x;
			box_y = OBJECT(object)->box_y;
			box_width = OBJECT(object)->box_width;
			explosion_width = box_width;
			if (box_width != 0u)
			{
				box_height = OBJECT(object)->box_height;
				object_2 = SPRITE_RAM + 0x1C80u;
				first_candidate_rejected = (OBJECT(SPRITE_RAM + 0x1C80u)->combat & 0x80u) == 0u || (OBJECT(object_2)->contact_mask & 0x30u & OBJECT(object)->contact_mask) == 0u;
				if (!first_candidate_rejected)
				{
					combined_width = (uint16_t)(OBJECT(object_2)->box_width + explosion_width);
					box_x_2 = OBJECT(object_2)->box_x;
					horizontal_distance = (uint16_t)(box_x_2 - box_x);
					if (box_x_2 < box_x)
						horizontal_distance = (uint16_t)(0u - horizontal_distance);
					first_candidate_rejected = combined_width < horizontal_distance;
					if (!first_candidate_rejected)
					{
						combined_height = (uint16_t)(OBJECT(object_2)->box_height + box_height);
						box_y_2 = OBJECT(object_2)->box_y;
						vertical_distance = (uint16_t)(box_y_2 - box_y);
						if (box_y_2 < box_y)
							vertical_distance = (uint16_t)(0u - vertical_distance);
						first_candidate_rejected = combined_height < vertical_distance;
						if (!first_candidate_rejected)
							copy_sprite_direction_to_target(object, object_2);
					}
				}
				if (first_candidate_rejected)
				{
					object_2 = SPRITE_RAM + 0x1F80u;
					second_candidate_rejected = (OBJECT(SPRITE_RAM + 0x1F80u)->combat & 0x80u) == 0u || (OBJECT(object_2)->contact_mask & 0x30u & OBJECT(object)->contact_mask) == 0u;
					if (!second_candidate_rejected)
					{
						d6 = (uint16_t)(OBJECT(object_2)->box_width + explosion_width);
						box_x_3 = OBJECT(object_2)->box_x;
						d4 = (uint16_t)(box_x_3 - box_x);
						if (box_x_3 < box_x)
							d4 = (uint16_t)(0u - d4);
						second_candidate_rejected = d6 < d4;
						if (!second_candidate_rejected)
						{
							d7 = (uint16_t)(OBJECT(object_2)->box_height + box_height);
							box_y_3 = OBJECT(object_2)->box_y;
							d5 = (uint16_t)(box_y_3 - box_y);
							if (box_y_3 < box_y)
								d5 = (uint16_t)(0u - d5);
							second_candidate_rejected = d7 < d5;
							if (!second_candidate_rejected)
								copy_sprite_direction_to_target(object, object_2);
						}
					}
					if (second_candidate_rejected)
					{
						object_2 = SPRITE_RAM + 0x2280u;
						if ((OBJECT(SPRITE_RAM + 0x2280u)->combat & 0x80u) == 0u || (OBJECT(object_2)->contact_mask & 0x30u & OBJECT(object)->contact_mask) == 0u)
						{
							object_2 = SPRITE_RAM + 0x2580u;
							if ((OBJECT(SPRITE_RAM + 0x2580u)->combat & 0x80u) != 0u && (OBJECT(object_2)->contact_mask & 0x30u & OBJECT(object)->contact_mask) != 0u)
							{
								d6 = (uint16_t)(OBJECT(object_2)->box_width + explosion_width);
								box_x_4 = OBJECT(object_2)->box_x;
								d4 = (uint16_t)(box_x_4 - box_x);
								if (box_x_4 < box_x)
									d4 = (uint16_t)(0u - d4);
								if (d4 <= d6)
								{
									d7 = (uint16_t)(OBJECT(object_2)->box_height + box_height);
									box_y_4 = OBJECT(object_2)->box_y;
									d5 = (uint16_t)(box_y_4 - box_y);
									if (box_y_4 < box_y)
										d5 = (uint16_t)(0u - d5);
									if (d5 <= d7)
										copy_sprite_direction_to_target(object, object_2);
								}
							}
						}
						else
						{
							d6 = (uint16_t)(OBJECT(object_2)->box_width + explosion_width);
							box_x_5 = OBJECT(object_2)->box_x;
							d4 = (uint16_t)(box_x_5 - box_x);
							if (box_x_5 < box_x)
								d4 = (uint16_t)(0u - d4);
							if (d6 < d4)
							{
								object_2 = SPRITE_RAM + 0x2580u;
								if ((OBJECT(SPRITE_RAM + 0x2580u)->combat & 0x80u) != 0u && (OBJECT(object_2)->contact_mask & 0x30u & OBJECT(object)->contact_mask) != 0u)
								{
									d6 = (uint16_t)(OBJECT(object_2)->box_width + explosion_width);
									box_x_4 = OBJECT(object_2)->box_x;
									d4 = (uint16_t)(box_x_4 - box_x);
									if (box_x_4 < box_x)
										d4 = (uint16_t)(0u - d4);
									if (d4 <= d6)
									{
										d7 = (uint16_t)(OBJECT(object_2)->box_height + box_height);
										box_y_4 = OBJECT(object_2)->box_y;
										d5 = (uint16_t)(box_y_4 - box_y);
										if (box_y_4 < box_y)
											d5 = (uint16_t)(0u - d5);
										if (d5 <= d7)
											copy_sprite_direction_to_target(object, object_2);
									}
								}
							}
							else
							{
								d7 = (uint16_t)(OBJECT(object_2)->box_height + box_height);
								box_y_5 = OBJECT(object_2)->box_y;
								d5 = (uint16_t)(box_y_5 - box_y);
								if (box_y_5 < box_y)
									d5 = (uint16_t)(0u - d5);
								if (d7 < d5)
								{
									object_2 = SPRITE_RAM + 0x2580u;
									if ((OBJECT(SPRITE_RAM + 0x2580u)->combat & 0x80u) != 0u && (OBJECT(object_2)->contact_mask & 0x30u & OBJECT(object)->contact_mask) != 0u)
									{
										d6 = (uint16_t)(OBJECT(object_2)->box_width + explosion_width);
										box_x_4 = OBJECT(object_2)->box_x;
										d4 = (uint16_t)(box_x_4 - box_x);
										if (box_x_4 < box_x)
											d4 = (uint16_t)(0u - d4);
										if (d4 <= d6)
										{
											d7 = (uint16_t)(OBJECT(object_2)->box_height + box_height);
											box_y_4 = OBJECT(object_2)->box_y;
											d5 = (uint16_t)(box_y_4 - box_y);
											if (box_y_4 < box_y)
												d5 = (uint16_t)(0u - d5);
											if (d5 <= d7)
												copy_sprite_direction_to_target(object, object_2);
										}
									}
								}
								else
									copy_sprite_direction_to_target(object, object_2);
							}
						}
					}
				}
			}
		}
		object += 0x80u;
	} while (object != SPRITE_RAM + 0x1C80u);
}

/* If the target sprite is not busy, copies the source's facing bit and colour nibble into the target's
   data word. */
void copy_sprite_direction_to_target(uint32_t source, uint32_t target)
{
	uint32_t carry = 0, extend = 0;
	uint16_t box_x = 0;
	uint8_t combat = 0;
	uint16_t box_x_2 = 0;

	combat = OBJECT(target)->combat;
	OBJECT(target)->combat = combat | 1u;
	if ((combat & 1u) == 0u)
	{
		box_x = OBJECT(target)->box_x;
		box_x_2 = OBJECT(source)->box_x;
		carry = box_x < box_x_2;
		extend = carry;
		OBJECT(target)->hit = (m68k_shift(M68K_ROXR, (uint8_t)(box_x - box_x_2), 1u, extend, 8) & 0x80u) | (OBJECT(source)->attack & 0xFu);
	}
}

/* For each active sprite in the shadow range, copies its angle and colour onto nearby shadow sprites
   when they are in range and not busy. */
void update_sprite_shadows(void)
{
	bool first_candidate_missed = false, second_candidate_missed = false;
	uint16_t box_height = 0, box_width = 0, box_x = 0, box_y = 0, combined_height = 0, combined_width = 0, d4 = 0, d5 = 0, d6 = 0, d7 = 0, x_distance = 0, y_distance = 0;
	uint32_t object = 0, object_2 = 0;
	uint16_t box_x_2 = 0, box_y_2 = 0, box_x_3 = 0, box_y_3 = 0, box_x_4 = 0, box_y_4 = 0, box_x_5 = 0, box_y_5 = 0;

	object = SPRITE_RAM + 0x3880u;
	do
	{
		if ((OBJECT(object)->combat & 0x80u) != 0u)
		{
			box_x = OBJECT(object)->box_x;
			box_y = OBJECT(object)->box_y;
			box_width = OBJECT(object)->box_width;
			box_height = OBJECT(object)->box_height;
			object_2 = SPRITE_RAM + 0x1C80u;
			first_candidate_missed = (OBJECT(SPRITE_RAM + 0x1C80u)->combat & 0x40u) == 0u;
			if (!first_candidate_missed)
			{
				combined_width = (uint16_t)(OBJECT(object_2)->box_width + box_width);
				box_x_2 = OBJECT(object_2)->box_x;
				x_distance = (uint16_t)(box_x_2 - box_x);
				if (box_x_2 < box_x)
					x_distance = (uint16_t)(0u - x_distance);
				first_candidate_missed = combined_width < x_distance;
				if (!first_candidate_missed)
				{
					combined_height = (uint16_t)(OBJECT(object_2)->box_height + box_height);
					box_y_2 = OBJECT(object_2)->box_y;
					y_distance = (uint16_t)(box_y_2 - box_y);
					if (box_y_2 < box_y)
						y_distance = (uint16_t)(0u - y_distance);
					first_candidate_missed = combined_height < y_distance;
					if (!first_candidate_missed)
						copy_sprite_angle_to_target(object, object_2);
				}
			}
			if (first_candidate_missed)
			{
				object_2 = SPRITE_RAM + 0x1F80u;
				second_candidate_missed = (OBJECT(SPRITE_RAM + 0x1F80u)->combat & 0x40u) == 0u;
				if (!second_candidate_missed)
				{
					d6 = (uint16_t)(OBJECT(object_2)->box_width + box_width);
					box_x_3 = OBJECT(object_2)->box_x;
					d4 = (uint16_t)(box_x_3 - box_x);
					if (box_x_3 < box_x)
						d4 = (uint16_t)(0u - d4);
					second_candidate_missed = d6 < d4;
					if (!second_candidate_missed)
					{
						d7 = (uint16_t)(OBJECT(object_2)->box_height + box_height);
						box_y_3 = OBJECT(object_2)->box_y;
						d5 = (uint16_t)(box_y_3 - box_y);
						if (box_y_3 < box_y)
							d5 = (uint16_t)(0u - d5);
						second_candidate_missed = d7 < d5;
						if (!second_candidate_missed)
							copy_sprite_angle_to_target(object, object_2);
					}
				}
				if (second_candidate_missed)
				{
					object_2 = SPRITE_RAM + 0x2280u;
					if ((OBJECT(SPRITE_RAM + 0x2280u)->combat & 0x40u) == 0u)
					{
						object_2 = SPRITE_RAM + 0x2580u;
						if ((OBJECT(SPRITE_RAM + 0x2580u)->combat & 0x40u) != 0u)
						{
							d6 = (uint16_t)(OBJECT(object_2)->box_width + box_width);
							box_x_4 = OBJECT(object_2)->box_x;
							d4 = (uint16_t)(box_x_4 - box_x);
							if (box_x_4 < box_x)
								d4 = (uint16_t)(0u - d4);
							if (d4 <= d6)
							{
								d7 = (uint16_t)(OBJECT(object_2)->box_height + box_height);
								box_y_4 = OBJECT(object_2)->box_y;
								d5 = (uint16_t)(box_y_4 - box_y);
								if (box_y_4 < box_y)
									d5 = (uint16_t)(0u - d5);
								if (d5 <= d7)
									copy_sprite_angle_to_target(object, object_2);
							}
						}
					}
					else
					{
						d6 = (uint16_t)(OBJECT(object_2)->box_width + box_width);
						box_x_5 = OBJECT(object_2)->box_x;
						d4 = (uint16_t)(box_x_5 - box_x);
						if (box_x_5 < box_x)
							d4 = (uint16_t)(0u - d4);
						if (d6 < d4)
						{
							object_2 = SPRITE_RAM + 0x2580u;
							if ((OBJECT(SPRITE_RAM + 0x2580u)->combat & 0x40u) != 0u)
							{
								d6 = (uint16_t)(OBJECT(object_2)->box_width + box_width);
								box_x_4 = OBJECT(object_2)->box_x;
								d4 = (uint16_t)(box_x_4 - box_x);
								if (box_x_4 < box_x)
									d4 = (uint16_t)(0u - d4);
								if (d4 <= d6)
								{
									d7 = (uint16_t)(OBJECT(object_2)->box_height + box_height);
									box_y_4 = OBJECT(object_2)->box_y;
									d5 = (uint16_t)(box_y_4 - box_y);
									if (box_y_4 < box_y)
										d5 = (uint16_t)(0u - d5);
									if (d5 <= d7)
										copy_sprite_angle_to_target(object, object_2);
								}
							}
						}
						else
						{
							d7 = (uint16_t)(OBJECT(object_2)->box_height + box_height);
							box_y_5 = OBJECT(object_2)->box_y;
							d5 = (uint16_t)(box_y_5 - box_y);
							if (box_y_5 < box_y)
								d5 = (uint16_t)(0u - d5);
							if (d7 < d5)
							{
								object_2 = SPRITE_RAM + 0x2580u;
								if ((OBJECT(SPRITE_RAM + 0x2580u)->combat & 0x40u) != 0u)
								{
									d6 = (uint16_t)(OBJECT(object_2)->box_width + box_width);
									box_x_4 = OBJECT(object_2)->box_x;
									d4 = (uint16_t)(box_x_4 - box_x);
									if (box_x_4 < box_x)
										d4 = (uint16_t)(0u - d4);
									if (d4 <= d6)
									{
										d7 = (uint16_t)(OBJECT(object_2)->box_height + box_height);
										box_y_4 = OBJECT(object_2)->box_y;
										d5 = (uint16_t)(box_y_4 - box_y);
										if (box_y_4 < box_y)
											d5 = (uint16_t)(0u - d5);
										if (d5 <= d7)
											copy_sprite_angle_to_target(object, object_2);
									}
								}
							}
							else
								copy_sprite_angle_to_target(object, object_2);
						}
					}
				}
			}
		}
		object += 0x80u;
	} while (object != SPRITE_RAM + 0x3F80u);
}

/* If the target sprite is not busy, copies the source's rotation byte (offset by 8) and colour nibble
   into the target's data word and enables it. */
void copy_sprite_angle_to_target(uint32_t source, uint32_t target)
{
	uint8_t combat = 0;

	combat = OBJECT(target)->combat;
	OBJECT(target)->combat = combat | 1u;
	if ((combat & 1u) == 0u)
	{
		OBJECT(target)->hit = ((OBJECT(source)->angle + 8u) & 0xF0u) | (OBJECT(source)->attack & 0xFu);
		OBJECT(source)->combat |= 1u;
	}
}

/* Copies the facing direction from each active upper sprite to the lower sprites whose bounding boxes
   overlap it. */
void copy_direction_to_upper_sprites(void)
{
	uint16_t box_height = 0, box_width = 0, box_x = 0, box_y = 0, combined_height = 0, combined_width = 0, x_overlap = 0, y_overlap = 0;
	uint32_t object = 0, object_2 = 0;
	uint16_t box_x_2 = 0, box_y_2 = 0;

	object = SPRITE_RAM;
	do
	{
		if ((OBJECT(object)->combat & 0x40u) != 0u)
		{
			box_x = OBJECT(object)->box_x;
			box_y = OBJECT(object)->box_y;
			box_width = OBJECT(object)->box_width;
			box_height = OBJECT(object)->box_height;
			object_2 = SPRITE_RAM + 0x900u;
			do
			{
				if ((OBJECT(object_2)->combat & 0x80u) != 0u && (OBJECT(object_2)->contact_mask & 0x30u & OBJECT(object)->contact_mask) != 0u)
				{
					combined_width = (uint16_t)(OBJECT(object_2)->box_width + box_width);
					box_x_2 = OBJECT(object_2)->box_x;
					x_overlap = (uint16_t)(box_x_2 - box_x);
					if (box_x_2 < box_x)
						x_overlap = (uint16_t)(0u - x_overlap);
					if (x_overlap <= combined_width)
					{
						combined_height = (uint16_t)(OBJECT(object_2)->box_height + box_height);
						box_y_2 = OBJECT(object_2)->box_y;
						y_overlap = (uint16_t)(box_y_2 - box_y);
						if (box_y_2 < box_y)
							y_overlap = (uint16_t)(0u - y_overlap);
						if (y_overlap <= combined_height)
						{
							copy_sprite_direction_from_target(object, object_2);
							break;
						}
					}
				}
				object_2 += 0x80u;
			} while (object_2 != SPRITE_RAM + 0xC00u);
		}
		object += 0x80u;
	} while (object != SPRITE_RAM + 0x200u);
}

/* If the target sprite is not busy, clears its priority bits and copies the source's facing bit and
   colour nibble into the target's data word. */
void copy_sprite_direction_from_target(uint32_t target, uint32_t source)
{
	uint32_t carry = 0, extend = 0;
	uint16_t box_x = 0;
	uint8_t combat = 0;
	uint16_t box_x_2 = 0;

	combat = OBJECT(source)->combat;
	OBJECT(source)->combat = combat | 1u;
	if ((combat & 1u) == 0u)
	{
		OBJECT(target)->combat |= 1u;
		OBJECT(target)->combat_detail &= ~0xFu;
		box_x = OBJECT(target)->box_x;
		box_x_2 = OBJECT(source)->box_x;
		carry = box_x < box_x_2;
		extend = carry;
		OBJECT(target)->hit = (m68k_shift(M68K_ROXR, (uint8_t)(box_x - box_x_2), 1u, extend, 8) & 0x80u) | (OBJECT(source)->attack & 0xFu);
	}
}

/* Synchronises layer flags from each active lower sprite to the upper sprites whose bounding boxes
   overlap it. */
void sync_flags_to_upper_sprites(void)
{
	uint16_t box_height = 0, box_width = 0, box_x = 0, box_y = 0, combined_height = 0, combined_width = 0, x_axis_distance = 0, y_axis_distance = 0;
	uint32_t object = 0, object_2 = 0;
	uint16_t box_x_2 = 0, box_y_2 = 0;

	object = SPRITE_RAM + 0xC00u;
	do
	{
		if ((OBJECT(object)->combat & 0x40u) != 0u)
		{
			box_x = OBJECT(object)->box_x;
			box_y = OBJECT(object)->box_y;
			box_width = OBJECT(object)->box_width;
			box_height = OBJECT(object)->box_height;
			object_2 = SPRITE_RAM + 0x200u;
			do
			{
				if ((OBJECT(object_2)->combat & 0x80u) != 0u && (OBJECT(object_2)->contact_mask & 0x30u & OBJECT(object)->contact_mask) != 0u)
				{
					combined_width = (uint16_t)(OBJECT(object_2)->box_width + box_width);
					box_x_2 = OBJECT(object_2)->box_x;
					x_axis_distance = (uint16_t)(box_x_2 - box_x);
					if (box_x_2 < box_x)
						x_axis_distance = (uint16_t)(0u - x_axis_distance);
					if (x_axis_distance <= combined_width)
					{
						combined_height = (uint16_t)(OBJECT(object_2)->box_height + box_height);
						box_y_2 = OBJECT(object_2)->box_y;
						y_axis_distance = (uint16_t)(box_y_2 - box_y);
						if (box_y_2 < box_y)
							y_axis_distance = (uint16_t)(0u - y_axis_distance);
						if (y_axis_distance <= combined_height)
						{
							sync_sprite_layer_flags(object, object_2);
							break;
						}
					}
				}
				object_2 += 0x80u;
			} while (object_2 != SPRITE_RAM + 0xC00u);
		}
		object += 0x80u;
	} while (object != SPRITE_RAM + 0x1C80u);
}

/* Copies the active flag and lower nibble of one sprite slot's control byte to a target slot, and writes
   the signed difference of their Y positions into the target's byte at offset 0x6F. */
void sync_sprite_layer_flags(uint32_t target_slot, uint32_t source_slot)
{
	uint32_t carry = 0, extend = 0;
	uint8_t source_layer_nibble = 0;
	uint16_t box_x = 0;
	uint8_t combat = 0;
	uint16_t box_x_2 = 0;

	combat = OBJECT(source_slot)->combat;
	OBJECT(source_slot)->combat = combat | 1u;
	if ((combat & 1u) == 0u)
	{
		OBJECT(target_slot)->combat |= 1u;
		source_layer_nibble = OBJECT(source_slot)->combat_detail & 0xFu;
		OBJECT(target_slot)->combat_detail &= ~0xFu;
		OBJECT(target_slot)->combat_detail |= source_layer_nibble;
		box_x = OBJECT(target_slot)->box_x;
		box_x_2 = OBJECT(source_slot)->box_x;
		carry = box_x < box_x_2;
		extend = carry;
		OBJECT(target_slot)->hit = (m68k_shift(M68K_ROXR, (uint8_t)(box_x - box_x_2), 1u, extend, 8) & 0x80u) | (OBJECT(source_slot)->attack & 0xFu);
	}
}

/* Sets layer priority on each lower sprite based on which upper sprite's bounding box it overlaps,
   scanning in reverse. */
void set_priority_for_lower_sprites(void)
{
	uint16_t box_height = 0, box_width = 0, box_x = 0, box_y = 0, combined_box_height = 0, combined_box_width = 0, x_overlap_distance = 0, y_overlap_distance = 0;
	uint32_t object = 0, object_2 = 0;
	uint16_t x = 0, y = 0;

	object = SPRITE_RAM + 0x1C00u;
	do
	{
		if ((OBJECT(object)->combat & 0x40u) != 0u)
		{
			box_x = OBJECT(object)->box_x;
			box_y = OBJECT(object)->box_y;
			box_width = OBJECT(object)->box_width;
			box_height = OBJECT(object)->box_height;
			object_2 = SPRITE_RAM + 0x2880u;
			do
			{
				if ((OBJECT(object_2)->combat & 0x80u) != 0u)
				{
					combined_box_width = (uint16_t)(OBJECT(object_2)->box_width + box_width);
					x = OBJECT(object_2)->x;
					x_overlap_distance = (uint16_t)(x - box_x);
					if (x < box_x)
						x_overlap_distance = (uint16_t)(0u - x_overlap_distance);
					if (x_overlap_distance <= combined_box_width)
					{
						combined_box_height = (uint16_t)(OBJECT(object_2)->box_height + box_height);
						y = OBJECT(object_2)->y;
						y_overlap_distance = (uint16_t)(y - box_y);
						if (y < box_y)
							y_overlap_distance = (uint16_t)(0u - y_overlap_distance);
						if (y_overlap_distance <= combined_box_height)
						{
							set_copy_sprite_priority(object, object_2);
							break;
						}
					}
				}
				object_2 += 0x80u;
			} while (object_2 != SPRITE_RAM + 0x3880u);
		}
		object -= 0x80u;
	} while (object != 0x17FF80u);
}

/* Assigns a layer priority (1, 2, 4, or 8) to a target sprite slot based on which sprite RAM region the
   source slot belongs to, and copies the source's tile data into the target's byte at offset 0x6F. */
void set_copy_sprite_priority(uint32_t target_slot, uint32_t source_slot)
{
	uint8_t layer_priority = 0;
	uint8_t combat = 0;

	combat = OBJECT(source_slot)->combat;
	OBJECT(source_slot)->combat = combat | 1u;
	if ((combat & 1u) != 0u)
		return;
	layer_priority = 1u;
	if (source_slot >= SPRITE_RAM + 0x2C80u)
	{
		layer_priority = 2u;
		if (source_slot >= SPRITE_RAM + 0x3080u)
		{
			layer_priority = 4u;
			if (source_slot >= SPRITE_RAM + 0x3480u)
				layer_priority = 8u;
		}
	}
	if (OBJECT(target_slot)->health == 0xFFFFu || (OBJECT(target_slot)->combat & 1u) == 0u)
	{
		OBJECT(target_slot)->combat_detail = (OBJECT(target_slot)->combat_detail & ~0xFu) | layer_priority;
		OBJECT(target_slot)->combat |= 1u;
		OBJECT(target_slot)->hit = ((OBJECT(source_slot)->angle + 8u) & 0xF0u) | (OBJECT(source_slot)->attack & 0xFu);
	}
}

/* Scans sprite slots from the start of the sprite RAM for the nearest active one within range of the
   given position, returning its tile number and Y distance, or clears the result when none is found. */
void find_nearest_active_sprite(uint16_t x_offset, uint16_t y_offset, uint32_t position_object, uint32_t *p_tile_number, uint32_t *p_y_distance, uint32_t *p_found_slot, uint32_t *p_zero, uint32_t *p_negative, uint32_t *p_overflow, uint32_t *p_carry, uint32_t *p_extend)
{
	uint32_t tile_number = *p_tile_number;
	uint16_t y_distance = (uint16_t)*p_y_distance;
	uint32_t zero = *p_zero;
	uint32_t negative = *p_negative;
	uint32_t overflow = *p_overflow;
	uint32_t carry = *p_carry;
	uint32_t extend = *p_extend;
	uint16_t box_width = 0, box_y = 0, target_x_position = 0;
	uint32_t object = 0;
	uint16_t box_x = 0, candidate_x_position = 0, box_y_2 = 0, candidate_y_position = 0;

	target_x_position = (uint16_t)(x_offset + OBJECT(position_object)->x);
	box_y = (uint16_t)(y_offset + OBJECT(position_object)->y);
	object = SPRITE_RAM + 0x200u;
	for (;;)
	{
		if ((OBJECT(object)->combat & 0x20u) != 0u)
		{
			y_distance = (uint16_t)box_y;
			ground_distance_0_7 = y_distance;
			box_x = OBJECT(object)->box_x;
			candidate_x_position = target_x_position;
			box_width = (uint16_t)(candidate_x_position - box_x);
			probe_tile_kind_0_15 = box_width;
			if (candidate_x_position < box_x)
			{
				box_width = (uint16_t)(0u - box_width);
				probe_tile_kind_0_15 = box_width;
			}
			if (box_width <= OBJECT(object)->box_width)
			{
				box_y_2 = OBJECT(object)->box_y;
				candidate_y_position = y_distance;
				y_distance = (uint16_t)(candidate_y_position - box_y_2);
				ground_distance_0_7 = y_distance;
				if (candidate_y_position < box_y_2)
				{
					y_distance = (uint16_t)(0u - y_distance);
					ground_distance_0_7 = y_distance;
				}
				if (y_distance <= OBJECT(object)->box_height)
				{
					probe_tile_number_8_15 = 0u;
					tile_number = OBJECT(object)->attack;
					tile_number = tile_number >> 4;
					if (OBJECT(object)->box_y <= box_y)
					{
						y_distance = (uint16_t)(0u - (y_distance - OBJECT(object)->box_height));
						ground_distance_0_7 = y_distance;
					}
					else
					{
						y_distance += OBJECT(object)->box_height;
						ground_distance_0_7 = y_distance;
					}
					extend = 1u;
					negative = 0u;
					zero = 0u;
					overflow = 0u;
					carry = 1u;
					probe_y_0_15 = box_y;
					break;
				}
			}
		}
		object += 0x80u;
		if (object == SPRITE_RAM + 0xC00u)
		{
			extend = 0u;
			negative = 0u;
			zero = 0u;
			overflow = 0u;
			carry = 0u;
			probe_y_0_15 = box_y;
			break;
		}
	}
	*p_tile_number = tile_number;
	*p_y_distance = (*p_y_distance & 0xFFFF0000u) | y_distance;
	*p_found_slot = object;
	*p_zero = zero;
	*p_negative = negative;
	*p_overflow = overflow;
	*p_carry = carry;
	*p_extend = extend;
}

/* Searches backwards through sprite slots from the end of a block to find the closest active one within
   a threshold distance of a target point, returning its slot and distance. */
void find_closest_sprite_to_point(uint16_t target_x, uint16_t target_y, uint32_t offset_source, uint32_t *p_found_flags, uint32_t *p_distance, uint32_t *p_sprite_slot, uint32_t *p_sprite_found)
{
	uint32_t found_flags = *p_found_flags;
	uint16_t distance = (uint16_t)*p_distance;
	uint32_t sprite_found = *p_sprite_found;
	uint16_t adjusted_target_x = 0, box_width = 0, box_y = 0;
	uint32_t object = 0;
	uint16_t box_x = 0, target_x_copy = 0, box_y_2 = 0, target_y_copy = 0;

	adjusted_target_x = (uint16_t)(target_x + OBJECT(offset_source)->x);
	box_y = (uint16_t)(target_y + OBJECT(offset_source)->y);
	object = SPRITE_RAM + 0xB80u;
	for (;;)
	{
		if ((OBJECT(object)->combat & 0x10u) != 0u)
		{
			distance = (uint16_t)box_y;
			ground_distance_0_7 = distance;
			box_x = OBJECT(object)->box_x;
			target_x_copy = adjusted_target_x;
			box_width = (uint16_t)(target_x_copy - box_x);
			probe_tile_kind_0_15 = box_width;
			if (target_x_copy < box_x)
			{
				box_width = (uint16_t)(0u - box_width);
				probe_tile_kind_0_15 = box_width;
			}
			if (box_width <= OBJECT(object)->box_width)
			{
				box_y_2 = OBJECT(object)->box_y;
				target_y_copy = distance;
				distance = (uint16_t)(target_y_copy - box_y_2);
				ground_distance_0_7 = distance;
				if (target_y_copy < box_y_2)
				{
					distance = (uint16_t)(0u - distance);
					ground_distance_0_7 = distance;
				}
				if (distance <= OBJECT(object)->box_height)
				{
					probe_tile_number_8_15 = 0u;
					found_flags = OBJECT(object)->attack;
					found_flags = found_flags >> 4;
					if (OBJECT(object)->box_y <= box_y)
					{
						distance = (uint16_t)(0u - (distance - OBJECT(object)->box_height));
						ground_distance_0_7 = distance;
					}
					else
					{
						distance += OBJECT(object)->box_height;
						ground_distance_0_7 = distance;
					}
					sprite_found = 1u;
					probe_y_0_15 = box_y;
					break;
				}
			}
		}
		object -= 0x80u;
		if (object == SPRITE_RAM + 0x180u)
		{
			sprite_found = 0u;
			probe_y_0_15 = box_y;
			break;
		}
	}
	*p_found_flags = found_flags;
	*p_distance = (*p_distance & 0xFFFF0000u) | distance;
	*p_sprite_slot = object;
	*p_sprite_found = sprite_found;
}

/* Scans sprite slots for one that is active, matches the window's type mask, and falls within the given
   distance range, copying its priority and flags into the window. */
void find_visible_sprite_in_window(uint32_t window, uint32_t *p_y_range, uint32_t *p_x_range, uint32_t *p_y_distance, uint32_t *p_sprite_slot)
{
	uint16_t x_range = (uint16_t)*p_x_range;
	uint16_t y_distance = (uint16_t)*p_y_distance;
	uint16_t box_height = 0, box_width = 0, box_x = 0, box_y = 0, x_separation = 0, y_separation = 0;
	uint32_t object = 0;
	uint16_t box_x_2 = 0, box_y_2 = 0;

	box_x = OBJECT(window)->box_x;
	box_y = OBJECT(window)->box_y;
	box_width = OBJECT(window)->box_width;
	box_height = OBJECT(window)->box_height;
	object = SPRITE_RAM + 0x900u;
	do
	{
		if ((OBJECT(object)->combat & 0x80u) != 0u && (OBJECT(object)->contact_mask & 0x30u & OBJECT(window)->contact_mask) != 0u)
		{
			y_distance = (uint16_t)(OBJECT(object)->box_width + box_width);
			fetch_x_offset_0_7 = y_distance;
			box_x_2 = OBJECT(object)->box_x;
			x_separation = (uint16_t)(box_x_2 - box_x);
			probe_tile_kind_0_15 = x_separation;
			if (box_x_2 < box_x)
			{
				x_separation = (uint16_t)(0u - x_separation);
				probe_tile_kind_0_15 = x_separation;
			}
			if (x_separation <= y_distance)
			{
				y_separation = (uint16_t)(OBJECT(object)->box_height + box_height);
				box_y_2 = OBJECT(object)->box_y;
				x_range = (uint16_t)(box_y_2 - box_y);
				ground_distance_0_7 = x_range;
				if (box_y_2 < box_y)
				{
					x_range = (uint16_t)(0u - x_range);
					ground_distance_0_7 = x_range;
				}
				if (x_range <= y_separation)
				{
					copy_sprite_priority_and_flags(window, object);
					break;
				}
			}
		}
		object += 0x80u;
	} while (object != SPRITE_RAM + 0xC00u);
	probe_y_0_15 = box_y;
	second_probe_x_0_15 = box_width;
	probe_tile_number_8_15 = box_height;
	*p_y_range = (*p_y_range & 0xFFFF0000u) | box_height;
	*p_x_range = (*p_x_range & 0xFFFF0000u) | x_range;
	*p_y_distance = (*p_y_distance & 0xFFFF0000u) | y_distance;
	*p_sprite_slot = object;
}

/* Copies the priority nibble and low-nibble flags from a source sprite slot to a destination, and sets
   the destination's enable bit. */
void copy_sprite_priority_and_flags(uint32_t destination, uint32_t source)
{
	uint32_t carry = 0, extend = 0;
	uint8_t source_attack_flags = 0, source_priority_nibble = 0;
	uint16_t box_x = 0;
	uint16_t box_x_2 = 0;

	OBJECT(source)->countdown = (OBJECT(source)->countdown & 0xFF00u) | 0xFFu;
	OBJECT(destination)->combat |= 1u;
	source_priority_nibble = OBJECT(source)->combat_detail & 0xFu;
	OBJECT(destination)->combat_detail &= ~0xFu;
	OBJECT(destination)->combat_detail |= source_priority_nibble;
	box_x = OBJECT(destination)->box_x;
	box_x_2 = OBJECT(source)->box_x;
	carry = box_x < box_x_2;
	extend = carry;
	source_attack_flags = OBJECT(source)->attack & 0xFu;
	OBJECT(destination)->hit = (m68k_shift(M68K_ROXR, (uint8_t)(box_x - box_x_2), 1u, extend, 8) & 0x80u) | source_attack_flags;
	fetch_x_offset_0_7 = source_attack_flags;
}

/* Advances a layer's horizontal scroll position by its speed, clamps it, and resets when it reaches the
   end. */
uint32_t advance_scroll_with_clamp(uint32_t scroll_value, uint32_t layer)
{
	uint32_t y_position_fixed = 0;

	if ((OBJECT(layer + 0x180u)->flags & 0x40u) != 0u || (uint16_t)OBJECT(layer + 0x180u)->y_acceleration == 0u)
		return scroll_value;
	OBJECT(layer + 0x180u)->y_speed += OBJECT(layer + 0x180u)->y_acceleration;
	if ((uint16_t)OBJECT(layer + 0x180u)->y_speed < 0xF900u)
		OBJECT(layer + 0x180u)->y_speed = -0x700;
	scroll_value = (uint32_t)OBJECT(layer + 0x180u)->y_speed << 8;
	y_position_fixed = OBJECT(layer + 0x180u)->y_fixed + scroll_value;
	OBJECT(layer + 0x180u)->y_fraction = y_position_fixed;
	OBJECT(layer + 0x180u)->y = y_position_fixed >> 16;
	OBJECT(layer + 0x180u)->sprite_y = OBJECT(layer + 0x180u)->y;
	scroll_value = (scroll_value & ~0xFFFFu) | (uint16_t)(OBJECT(layer + 0x180u)->link >> 16u);
	probe_x_8_15 = scroll_value;
	if (OBJECT(layer + 0x180u)->y <= (uint16_t)scroll_value)
	{
		OBJECT(layer + 0x180u)->sprite_y = scroll_value;
		OBJECT(layer + 0x180u)->y_acceleration = 0;
		OBJECT(layer + 0x180u)->y_speed = 0;
	}
	return scroll_value;
}

/* Clears the sprite table and fills it with the addresses of sprites whose animation matches a
   particular code. */
uint32_t collect_active_sprites(void)
{
	uint32_t a1 = 0, count = 0, object = 0, sprite_table_cursor = 0;
	uint16_t slot_index = 0;

	sprite_table_cursor = boss_objects_ADDRESS;
	count = 7u;
	do
	{
		mem_write16(sprite_table_cursor + 2u, 0u);
		mem_write16(sprite_table_cursor, 0u);
		slot_index = count - 1u;
		count = slot_index;
		sprite_table_cursor += 4u;
	} while (slot_index != 0xFFFFu);
	a1 = boss_objects_ADDRESS;
	object = SPRITE_RAM + 0x200u;
	do
	{
		if (OBJECT(object)->flags != 0u && OBJECT(object)->kind == 0xEAu)
		{
			mem_write32(a1, object);
			a1 += 4u;
		}
		object += 0x80u;
	} while (object < SPRITE_RAM + 0x900u);
	nearby_player = a1;
	probe_x_8_15 = count;
	return count;
}

/* Dispatches on the object's sub-type to the routine that loads its parts, resets it and clears the
   stage, or clears the stage data. */
uint32_t dispatch_type_minus_22(uint32_t return_value, uint16_t sub_type, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_02862e, 0x8u + (uint32_t)(int16_t)sub_type);
	switch (jump_target)
	{
	case load_type_minus_22_parts_ADDRESS:
		return load_type_minus_22_parts(object);
	case reset_object_and_clear_stage_ADDRESS:
		reset_object_and_clear_stage(object);
		return return_value;
	case clear_stage_data_ADDRESS:
		clear_stage_data();
		return return_value;
	}
	unreachable();
}

/* Loads the type minus 22 parts from its ROM table into the object, sets its state bytes, and advances
   the part counter. */
uint32_t load_type_minus_22_parts(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, part_data = 0;

	OBJECT(object)->animations = 0x3BD4Cu;
	data_pointer = type_minus_22_parts_ADDRESS;
	load_object_data_from_table(object, &part_data, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 0x10u;
	OBJECT(object)->animation = 0xAu;
	OBJECT(object)->state++;
	return part_data;
}

/* Resets the object's part counter to one and clears the sprite list table. */
void reset_object_and_clear_stage(uint32_t object)
{
	OBJECT(object)->state = 1u;
	clear_stage_data();
}

/* Clears the sprite list table so it can be filled again. */
void clear_stage_data(void)
{
}

/* Iterates over the sprite pair table for the horizontal scroll layer, decoding entries and drawing each
   sprite batch until the table is exhausted. */
void draw_sprites_scroll_x(uint32_t *p_colour_a, uint32_t *p_colour_b, uint32_t *p_flags, uint32_t *p_source_table)
{
	uint32_t carry = 0;
	uint16_t x_offset = 0;
	uint32_t sprite_list_cursor = 0, sprite_pair_x_position = 0, sprite_pair_y_position = 0, table = 0;
	uint16_t sprite_list_read_position = 0, sprite_list_end_position = 0;

	for (;;)
	{
		sprite_list_cursor = layer_a_object_list;
		sprite_list_read_position = layer_a_progress;
		sprite_list_end_position = mem_read16(sprite_list_cursor);
		x_offset = (uint16_t)(sprite_list_end_position - sprite_list_read_position);
		sprite_list_cursor += 2u;
		if (sprite_list_read_position < sprite_list_end_position)
			break;
		decode_sprite_pair_entry(x_offset, &sprite_pair_x_position, &sprite_pair_y_position, &sprite_list_cursor, &carry);
		if (carry)
			break;
		layer_a_object_list = sprite_list_cursor;
		*p_flags = 1u;
		table = script_arguments;
		draw_sprite_batch((uint8_t)*p_flags, (uint16_t)sprite_pair_x_position, (uint16_t)sprite_pair_y_position, table, p_colour_a, p_colour_b, p_source_table);
	}
}

/* Iterates over the sprite pair table for the vertical scroll layer, decoding entries and drawing each
   sprite batch until the table is exhausted. */
void draw_sprites_scroll_y(uint32_t *p_colour_a, uint32_t *p_colour_b, uint32_t *p_flags, uint32_t *p_source_table)
{
	uint32_t carry = 0;
	uint16_t x_offset = 0;
	uint32_t object_list_cursor = 0, sprite_x_position = 0, sprite_y_position = 0, table = 0;
	uint16_t current_scroll_position = 0, next_scroll_position = 0;

	for (;;)
	{
		object_list_cursor = layer_b_object_list;
		current_scroll_position = (uint16_t)(layer_b_progress >> 16u);
		next_scroll_position = mem_read16(object_list_cursor);
		x_offset = (uint16_t)(next_scroll_position - current_scroll_position);
		object_list_cursor += 2u;
		if (current_scroll_position < next_scroll_position)
			break;
		decode_sprite_pair_entry(x_offset, &sprite_y_position, &sprite_x_position, &object_list_cursor, &carry);
		if (carry)
			break;
		layer_b_object_list = object_list_cursor;
		*p_flags = 2u;
		table = script_arguments;
		draw_sprite_batch((uint8_t)*p_flags, (uint16_t)sprite_y_position, (uint16_t)sprite_x_position, table, p_colour_a, p_colour_b, p_source_table);
	}
}

/* Decodes a sprite pair entry: reads the x and y values, applies scroll offsets, and searches the sprite
   table for a matching slot, leaving the screen coordinates and a found flag. */
void decode_sprite_pair_entry(uint16_t x_offset, uint32_t *p_x_screen, uint32_t *p_y_screen, uint32_t *p_entry_pointer, uint32_t *p_carry)
{
	uint32_t entry_pointer = *p_entry_pointer;
	uint32_t carry = *p_carry;
	uint16_t count = 0, d1 = 0, scroll_offset = 0, slot_type_byte = 0, x_screen = 0, y_screen = 0;
	uint32_t sprite_slot_pointer = 0, sprite_type_pointer = 0;
	uint16_t slot_count_remaining = 0, slots_remaining = 0;

	x_screen = mem_read16(entry_pointer);
	scroll_offset = (uint16_t)x_offset;
	entry_pointer += 2u;
	if ((uint16_t)(layer_a_speed_x >> 16u) != 0u)
	{
		if ((int16_t)(uint16_t)(layer_a_speed_x >> 16u) < 0)
			x_offset = (uint16_t)(0u - x_offset);
		x_screen += x_offset;
	}
	y_screen = mem_read16(entry_pointer);
	entry_pointer += 2u;
	if ((uint16_t)(layer_a_speed_y >> 16u) != 0u)
	{
		if ((int16_t)(uint16_t)(layer_a_speed_y >> 16u) < 0)
			scroll_offset = (uint16_t)(0u - scroll_offset);
		y_screen += scroll_offset;
	}
	sprite_type_pointer = data_068996_ADDRESS + (int16_t)mem_read16(entry_pointer);
	slot_type_byte = DATA16(sprite_type_pointer);
	slot_type_byte = (uint16_t)((slot_type_byte & ~0xFFu) | (uint8_t)(slot_type_byte + 1u));
	sprite_slot_pointer = sprite_pair_slots_ADDRESS;
	d1 = 0x2Du;
	entry_pointer += 2u;
	if (sprite_pair_slots != 0u)
	{
		slot_count_remaining = d1 - 1u;
		count = slot_count_remaining;
		sprite_slot_pointer += 0xCu;
		if (slot_count_remaining != 0xFFFFu)
		{
			for (;;)
			{
				carry = 0u;
				if (mem_read8(sprite_slot_pointer) == 0u)
					break;
				slots_remaining = count - 1u;
				count = slots_remaining;
				sprite_slot_pointer += 0xCu;
				if (slots_remaining == 0xFFFFu)
				{
					carry = 1u;
					break;
				}
			}
			script_arguments = sprite_type_pointer;
		}
		else
		{
			carry = 1u;
			script_arguments = sprite_type_pointer;
		}
	}
	else
	{
		carry = slot_type_byte == 0u;
		if (slot_type_byte == 1u)
			script_arguments = sprite_type_pointer;
		else
		{
			slot_count_remaining = d1 - 1u;
			count = slot_count_remaining;
			sprite_slot_pointer += 0xCu;
			if (slot_count_remaining != 0xFFFFu)
			{
				for (;;)
				{
					carry = 0u;
					if (mem_read8(sprite_slot_pointer) == 0u)
						break;
					slots_remaining = count - 1u;
					count = slots_remaining;
					sprite_slot_pointer += 0xCu;
					if (slots_remaining == 0xFFFFu)
					{
						carry = 1u;
						break;
					}
				}
				script_arguments = sprite_type_pointer;
			}
			else
			{
				carry = 1u;
				script_arguments = sprite_type_pointer;
			}
		}
	}
	*p_x_screen = (*p_x_screen & 0xFFFF0000u) | x_screen;
	*p_y_screen = (*p_y_screen & 0xFFFF0000u) | y_screen;
	*p_entry_pointer = entry_pointer;
	*p_carry = carry;
}

/* Iterates over a table of sprite entries, placing each one into a free sprite slot at the running
   position with its tile data. */
void draw_sprite_batch(uint8_t flags, uint16_t start_x, uint16_t start_y, uint32_t table, uint32_t *p_colour_a, uint32_t *p_colour_b, uint32_t *p_source_table)
{
	uint32_t table_full = 0;
	uint16_t count = 0;
	uint32_t ignored = 0, layer_state = 0, slot_pointer = 0, tile_row_address = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, stack_10 = 0, stack_14 = 0, saved_fetch_x_offset_16 = 0;
	uint16_t remaining_entries = 0;

	saved_fetch_x_offset_16 = fetch_x_offset_16_31;
	count = mem_read16(table);
	table += 2u;
	do
	{
		stack_10 = count;
		stack_C = flags;
		stack_8 = start_x;
		stack = start_y;
		find_next_sprite_slot(&slot_pointer, &table_full);
		if (table_full == 0u)
		{
			*p_source_table = clear_sprite_pair_slots(slot_pointer);
			mem_write8(slot_pointer, flags);
			start_x += mem_read16(table);
			table += 2u;
			start_y += mem_read16(table);
			mem_write16(slot_pointer + 2u, start_x);
			mem_write16(slot_pointer + 4u, start_y);
			table += 2u;
			tile_row_address = data_068be4_ADDRESS + (int16_t)mem_read16(table);
			table += 2u;
			stack_14 = table;
			mem_write32(slot_pointer + 8u, tile_row_address);
			layer_state = slot_pointer;
			script_arguments = table;
			advance_text_layer_row(layer_state, p_colour_a, p_colour_b, &ignored, p_source_table);
			table = stack_14;
		}
		flags = (uint8_t)stack_C;
		start_x = (uint16_t)stack_8;
		start_y = (uint16_t)stack;
		remaining_entries = stack_10 - 1u;
		count = remaining_entries;
	} while (remaining_entries != 0xFFFFu);
	fetch_x_offset_16_31 = saved_fetch_x_offset_16;
	script_arguments = table;
}

/* Scans the sprite table for the next free slot by checking each entry's byte for zero, up to the
   table's capacity. */
void find_next_sprite_slot(uint32_t *p_slot_pointer, uint32_t *p_table_full)
{
	uint32_t table_full = *p_table_full;
	uint16_t count = 0;
	uint32_t slot_pointer = 0;
	uint16_t slots_remaining = 0;

	slot_pointer = sprite_pair_slots_ADDRESS;
	count = 0x2Du;
	for (;;)
	{
		table_full = 0u;
		if (mem_read8(slot_pointer) == 0u)
			break;
		slots_remaining = count - 1u;
		count = slots_remaining;
		slot_pointer += 0xCu;
		if (slots_remaining == 0xFFFFu)
		{
			table_full = 1u;
			break;
		}
	}
	*p_slot_pointer = slot_pointer;
	*p_table_full = table_full;
}

/* Clears two consecutive sprite pair slots by writing zeros to their x, y, and size fields. */
uint32_t clear_sprite_pair_slots(uint32_t sprite_table)
{
	uint16_t count = 0;
	uint32_t sprite_slot_address = 0;
	uint16_t rows_left = 0;

	sprite_slot_address = sprite_table;
	count = 2u;
	do
	{
		mem_write16(sprite_slot_address + 2u, 0u);
		mem_write16(sprite_slot_address, 0u);
		rows_left = count - 1u;
		count = rows_left;
		sprite_slot_address += 4u;
	} while (rows_left != 0xFFFFu);
	return sprite_slot_address;
}

/* Decrements the delay frame counter and clears a state flag when it reaches one. */
void tick_delay_frame_counter_b(void)
{
	uint8_t delay_frame_remaining = 0;

	delay_frame_remaining = substep_timer;
	substep_timer = delay_frame_remaining - 1u;
	if (delay_frame_remaining != 1u)
		return;
	boss_encounter_state = 0u;
}

/* Dispatches the current sprite window action by scrolling up, scrolling down, or clearing sprite RAM
   based on the action state. */
uint32_t dispatch_sprite_scroll_action(void)
{
	switch ((uint32_t)(int8_t)scene_minor_step)
	{
	case 0:
		return scroll_sprite_window_up();
	case 1:
		return scroll_sprite_window_down();
	case 2:
		return clear_sprite_ram_batch();
	}
	unreachable();
}

/* Writes sprite RAM values to scroll a sprite window upward and advances the frame counter when the
   window is not already at the top. */
uint32_t scroll_sprite_window_up(void)
{
	uint32_t carry = 0;
	uint32_t object = 0;

	object = SPRITE_RAM;
	if (OBJECT(SPRITE_RAM)->frame_time == 0u)
	{
		OBJECT(object)->x_speed = -0xA8;
		OBJECT(object)->y_speed = 0xC0;
		OBJECT(object)->y_acceleration = -6;
		subsubstep_timer = 0x18u;
		scene_minor_step++;
	}
	carry = 1u;
	nearby_player = object;
	return carry;
}

/* Writes sprite RAM values to scroll a sprite window downward and advances the frame counter when the
   sub-counter reaches one. */
uint32_t scroll_sprite_window_down(void)
{
	uint32_t scroll_step_done = 0;
	uint8_t subsubstep_remaining = 0;

	subsubstep_remaining = subsubstep_timer;
	subsubstep_timer = subsubstep_remaining - 1u;
	if (subsubstep_remaining == 1u)
	{
		nearby_player = 0x180000u;
		OBJECT(SPRITE_RAM)->x_speed = -0x180;
		OBJECT(SPRITE_RAM)->y_speed = 0;
		OBJECT(SPRITE_RAM)->y_acceleration = -0x10;
		subsubstep_timer = 8u;
		scene_minor_step++;
	}
	scroll_step_done = 1u;
	return scroll_step_done;
}

/* Clears the sprite RAM entries by writing zeros, using a countdown to spread the work across frames. */
uint32_t clear_sprite_ram_batch(void)
{
	uint32_t carry = 0;
	uint16_t count = 0;
	uint32_t sprite_ram_address = 0;
	uint8_t subsubstep_remaining = 0;
	uint16_t slot_index = 0;

	subsubstep_remaining = subsubstep_timer;
	subsubstep_timer = subsubstep_remaining - 1u;
	if (subsubstep_remaining != 1u)
	{
		carry = 1u;
		return carry;
	}
	sprite_ram_address = SPRITE_RAM;
	count = 0x1Fu;
	do
	{
		mem_write16(sprite_ram_address + 2u, 0u);
		mem_write16(sprite_ram_address, 0u);
		slot_index = count - 1u;
		count = slot_index;
		sprite_ram_address += 4u;
	} while (slot_index != 0xFFFFu);
	carry = 0u;
	nearby_player = sprite_ram_address;
	return carry;
}
