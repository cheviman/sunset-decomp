/**
 *    Name:        video/sprites.c
 *    Description: the sprites: the objects' sprite lists, blocks and their clearing
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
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

/* Loads four sprite data blocks from source tables into sprite RAM regions, assigning each block an
   index. */
void load_sprite_block_data(void)
{
	uint8_t channel_index = 0;
	uint32_t object = 0, source = 0;

	object = SPRITE_RAM + 0xE00u;
	source = unk_104068_ADDRESS;
	channel_index = 0u;
	write_object_pair_if_enabled(channel_index, object, source);
	object = SPRITE_RAM + 0xF00u;
	source = unk_104069_ADDRESS;
	channel_index = 1u;
	write_object_pair_if_enabled(channel_index, object, source);
	object = SPRITE_RAM + 0x1000u;
	source = unk_10406A_ADDRESS;
	channel_index = 2u;
	write_object_pair_if_enabled(channel_index, object, source);
	object = SPRITE_RAM + 0x1100u;
	source = unk_10406B_ADDRESS;
	channel_index = 3u;
	r65 = 3u;
	write_object_pair_if_enabled(channel_index, object, source);
}

/* Writes two bytes from the source table into the object's offsets 0x40 and 0x41, but only when the bit
   for the given channel index is set in the enable mask. */
void write_object_pair_if_enabled(uint8_t channel_index, uint32_t object, uint32_t source)
{
	if ((unk_104170 & shl32(1u, (int)(channel_index))) != 0u)
	{
		io_write8(object + 0x40u, mem_read8(source));
		io_write8(object + 0x41u, mem_read8(source + 4u));
	}
}

/* Reads a pointer from a data table using the current index and stores the byte value and the pointer
   into two globals for later sprite setup. */
void load_sprite_pointer_from_table(void)
{
	uint32_t a3 = 0;

	a3 = TABLE32(data_0071ca, (uint32_t)(int16_t)((unk_10432C - 1u) << 2));
	unk_10581B = mem_read8(a3);
	unk_10581C = a3 + 1u;
}

/* Reads the next event from the wave sequence, finds a free slot, and sets up the next timed wave event
   with a countdown. */
void schedule_next_wave_event(uint32_t event_data)
{
	uint32_t a3 = 0, a4 = 0;
	uint8_t t1 = 0;

	if (unk_10581B == 0u)
		return;
	t1 = unk_10581B;
	unk_10581B = t1 - 1u;
	if (t1 != 1u)
		return;
	a3 = unk_10581C;
	event_data = (event_data & ~0xFFu) | mem_read8(a3);
	a3++;
	if ((uint8_t)event_data > 7u)
	{
		event_data = generate_random_seed(event_data);
		event_data = event_data & 7u;
	}
	for (;;)
	{
		a4 = 0x180000u + (int16_t)((uint32_t)(uint8_t)event_data << 8);
		if (io_read8(a4 + 0x31u) == 0u)
			break;
		event_data = (event_data + 1u) & 7u;
	}
	io_write8(a4 + 0x31u, 1u);
	io_write8(a4 + 0x27u, mem_read8(a3));
	a3 += 2u;
	unk_10581B = mem_read8(a3);
	unk_10581C = a3 + 1u;
	unk_10581A++;
	if (unk_10581B == 0u)
	{
		unk_10400D++;
		unk_10400C = 0x60u;
		return;
	}
}

/* Iterates over sprite RAM entries and dispatches each active object's state, command, or event handler. */
void run_sprite_ram_handlers(uint32_t flags, uint32_t extra_one, uint32_t extra_two, uint32_t sound_number, uint32_t next_object)
{
	uint16_t d7 = 0;
	uint32_t a0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;

	a0 = SPRITE_RAM;
	do
	{
		if (io_read8(a0 + 2u) == 0u)
			a0 += 0x80u;
		else
		{
			d7 = (uint16_t)((uint32_t)(int8_t)io_read8(a0 + 0x31u) << 2);
			r49 = a0 + 0x80u;
			switch ((uint32_t)(int8_t)io_read8(a0 + 0x20u))
			{
			case 0:
				sound_number = dispatch_horse_rider_state(sound_number, d7, a0);
				break;
			case 1:
				next_object = run_boss_state(d7, a0, next_object);
				break;
			case 2:
				dispatch_object_command(d7, a0);
				break;
			case 3:
				run_animation_phase_action(d7, a0, &sound_number, &next_object);
				break;
			case 4:
				dispatch_object_event(d7, a0);
				break;
			}
			apply_object_frame(&flags, &ignored, &extra_one, &extra_two, &sound_number, &ignored_2, &ignored_3, &a0, &ignored_4, &ignored_5, &next_object, &ignored_6);
			update_entity_scroll_position(a0);
			update_group_members(&flags, &ignored_3, &ignored_7, &a0);
		}
	} while (a0 < SPRITE_RAM + 0x1300u);
	write_protection_word();
}

/* Configures four sprite slots with link code 3, priority 2, position 0x4100, and assigns each a colour
   from the player colour table. */
void setup_four_player_sprites(void)
{
	io_write8(SPRITES_180E20, 3u);
	io_write8(SPRITES_180E21, 2u);
	io_write16(SPRITES_180E22, 0u);
	io_write8(SPRITES_180E76, 0u);
	io_write8(SPRITES_180E77, unk_1041A4);
	io_write16(SPRITES_180E02, 0x4100u);
	io_write16(SPRITES_180E82, 0x4100u);
	io_write8(SPRITES_180F20, 3u);
	io_write8(SPRITES_180F21, 2u);
	io_write16(SPRITES_180F22, 1u);
	io_write8(SPRITES_180F76, 0u);
	io_write8(SPRITES_180F77, unk_1041A5);
	io_write16(SPRITES_180F02, 0x4100u);
	io_write16(SPRITES_180F82, 0x4100u);
	io_write8(SPRITES_181020, 3u);
	io_write8(SPRITES_181021, 2u);
	io_write16(SPRITES_181022, 2u);
	io_write8(SPRITES_181076, 0u);
	io_write8(SPRITES_181077, unk_1041A6);
	io_write16(SPRITES_181002, 0x4100u);
	io_write16(SPRITES_181082, 0x4100u);
	io_write8(SPRITES_181120, 3u);
	io_write8(SPRITES_181121, 2u);
	io_write16(SPRITES_181122, 3u);
	io_write8(SPRITES_181176, 0u);
	io_write8(SPRITES_181177, unk_1041A7);
	io_write16(SPRITES_181102, 0x4100u);
	io_write16(SPRITES_181182, 0x4100u);
	r50 = SPRITE_RAM + 0x1000u;
}

/* Clears eight sprite slots in sprite RAM by writing priority and size words and zeroing their control
   bytes. */
void init_sprite_slots(void)
{
	uint16_t count = 0;
	uint32_t a0 = 0;
	uint16_t t1 = 0;

	a0 = SPRITE_RAM;
	count = 7u;
	do
	{
		io_write16(a0 + 2u, 0x4100u);
		io_write16(a0 + 0x82u, 0x4100u);
		io_write8(a0 + 0x20u, 0u);
		io_write8(a0 + 0x21u, 2u);
		io_write8(a0 + 0x26u, 7u - count);
		t1 = count - 1u;
		count = t1;
		a0 += 0x100u;
	} while (t1 != 0xFFFFu);
	r65 = count;
}

/* Configures four sprite slots with link code 1, priority 2, position 0xC100, and assigns each a colour
   from the player colour table. */
void setup_four_sprites_high_priority(void)
{
	io_write8(SPRITES_180820, 1u);
	io_write8(SPRITES_180821, 2u);
	io_write16(SPRITES_180822, 0u);
	io_write8(SPRITES_180876, 0u);
	io_write8(SPRITES_180877, unk_1041A4);
	io_write16(SPRITES_180802, 0xC100u);
	io_write16(SPRITES_180882, 0xC100u);
	io_write8(SPRITES_180920, 1u);
	io_write8(SPRITES_180921, 2u);
	io_write16(SPRITES_180922, 1u);
	io_write8(SPRITES_180976, 0u);
	io_write8(SPRITES_180977, unk_1041A5);
	io_write16(SPRITES_180902, 0xC100u);
	io_write16(SPRITES_180982, 0xC100u);
	io_write8(SPRITES_180A20, 1u);
	io_write8(SPRITES_180A21, 2u);
	io_write16(SPRITES_180A22, 2u);
	io_write8(SPRITES_180A76, 0u);
	io_write8(SPRITES_180A77, unk_1041A6);
	io_write16(SPRITES_180A02, 0xC100u);
	io_write16(SPRITES_180A82, 0xC100u);
	io_write8(SPRITES_180B20, 1u);
	io_write8(SPRITES_180B21, 2u);
	io_write16(SPRITES_180B22, 3u);
	io_write8(SPRITES_180B76, 0u);
	io_write8(SPRITES_180B77, unk_1041A7);
	io_write16(SPRITES_180B02, 0xC100u);
	io_write16(SPRITES_180B82, 0xC100u);
}

/* Configures two sprite slots with link code 2, priority 1, and position 0xC100. */
void setup_two_sprites_link_one(void)
{
	io_write8(SPRITES_180C20, 2u);
	io_write8(SPRITES_180C21, 1u);
	io_write16(SPRITES_180C22, 0u);
	io_write16(SPRITES_180C02, 0xC100u);
	io_write8(SPRITES_180CA0, 2u);
	io_write8(SPRITES_180CA1, 1u);
	io_write16(SPRITES_180CA2, 1u);
	io_write16(SPRITES_180C82, 0xC100u);
}

/* Writes fixed values to two sprite slots to configure an explosion or effect sprite pair. */
void setup_explosion_sprite_pair(void)
{
	io_write8(SPRITES_181220, 4u);
	io_write8(SPRITES_181221, 2u);
	io_write16(SPRITES_181202, 0xC100u);
	io_write16(SPRITES_181282, 0xC100u);
}

/* Increments a single byte at a sprite RAM address by one. */
void increment_sprite_field(void)
{
	io_write8(SPRITES_181231, io_read8(SPRITES_181231) + 1u);
}

/* Walks a data stream clearing sprite pairs with clear_sprite_pair until it reaches the 0x3F terminator
   byte, outputting the final VRAM position and stream pointer. */
void clear_sprites_to_terminator(uint32_t *p_output_vram_pos, uint32_t *p_data_stream)
{
	uint32_t data_stream = *p_data_stream;
	uint8_t clear_count = 0, d6 = 0;
	uint32_t output_vram_pos = 0;

	for (;;)
	{
		output_vram_pos = mem_read32(data_stream);
		r52 = output_vram_pos;
		data_stream += 5u;
		for (;;)
		{
			d6 = mem_read8(data_stream);
			data_stream++;
			if (d6 == 0x3Fu)
			{
				r82 = d6;
				*p_output_vram_pos = output_vram_pos;
				*p_data_stream = data_stream;
				return;
			}
			if (d6 == 0x2Fu)
				break;
			clear_count = (uint8_t)(r79 & 0xFFu);
			output_vram_pos = (output_vram_pos & ~0xFFFFu) | (r52 & 0xFFFFu);
			output_vram_pos = clear_sprite_pair(clear_count, output_vram_pos);
		}
	}
}

/* Clears one or two sprites at the tile RAM position to color zero with priority 0x10 and advances the
   pointer. */
uint32_t clear_sprite_pair(uint8_t clear_count, uint32_t tile_ram)
{
	uint32_t t1 = 0, t2 = 0;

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
		t1 = tile_ram;
		tile_ram++;
		r52 = tile_ram;
		mem_write8(t1, 0x10u);
		return tile_ram;
	}
	mem_write8(tile_ram + 0x80u, 0u);
	mem_write8(tile_ram + 0x81u, 0x10u);
	mem_write8(tile_ram, 0u);
	tile_ram++;
	t2 = tile_ram;
	tile_ram++;
	r52 = tile_ram;
	mem_write8(t2, 0x10u);
	return tile_ram;
}

/* Loads the VRAM position from the record, advances past it, and draws a mixed string of character
   glyphs and sprite digits. */
void draw_mixed_score_record(uint32_t record, uint32_t *p_vram_position, uint32_t *p_font_table)
{
	*p_vram_position = mem_read32(record);
	r52 = *p_vram_position;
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
	uint32_t a4 = 0;

	a4 = mem_read32(command_data);
	r52 = a4;
	command_data += 5u;
	r79 = mem_read8(command_data);
	command_data++;
	clear_sprite_digits(a4, command_data);
}

/* Draws a mixed string of character glyphs and sprite digits from the data stream, switching from glyph
   mode to sprite-digit mode when it hits the separator byte. */
void draw_mixed_digit_string(uint8_t is_sprite, uint16_t font_index, uint32_t data_stream, uint32_t *p_vram_position, uint32_t *p_font_table)
{
	uint8_t d6 = 0;

	font_index = (uint16_t)((font_index & 1u) << 2);
	*p_font_table = font_table_0090e4[font_index / 4u];
	r76 = (uint8_t)((uint32_t)is_sprite << 5);
	for (;;)
	{
		d6 = mem_read8(data_stream);
		data_stream++;
		if (d6 == 0x3Fu)
		{
			return;
		}
		if (d6 == 0x2Fu)
			break;
		d6 -= 0x30u;
		*p_vram_position = draw_sprite_or_glyph((uint8_t)font_index, d6, *p_vram_position, *p_font_table);
	}
	r79 = font_index;
	draw_sprite_digits(*p_font_table, p_vram_position, &data_stream);
}

/* Reads digit glyphs from the data stream and clears matching sprite pairs at the tile RAM position
   until it reaches the terminator. */
uint32_t clear_sprite_digits(uint32_t vram_position, uint32_t data_stream)
{
	uint8_t clear_count = 0, d6 = 0;
	uint32_t a4 = 0;

	for (;;)
	{
		d6 = mem_read8(data_stream);
		data_stream++;
		if (d6 == 0x3Fu)
			return vram_position;
		if (d6 == 0x2Fu)
			break;
		clear_count = (uint8_t)(r79 & 0xFFu);
		vram_position = (vram_position & ~0xFFFFu) | (r52 & 0xFFFFu);
		vram_position = clear_sprite_pair(clear_count, vram_position);
	}
	clear_sprites_to_terminator(&a4, &data_stream);
	return a4;
}

/* Draws a stage's text block from its stage-text table, clearing blank cells and writing glyphs for the
   ones with sprite data, until it reaches the end marker. */
void draw_stage_text_block(uint8_t stage_index, uint32_t *p_sprite_table, uint32_t *p_end_pointer)
{
	uint8_t d6_2 = 0, priority = 0;
	uint16_t d6 = 0;
	uint32_t a4 = 0, end_pointer = 0;

	*p_sprite_table = draw_score_with_font_ADDRESS;
	if ((stage_index & 0x80u) != 0u)
	{
		end_pointer = stage_texts_33[stage_index & 0x7Fu];
		for (;;)
		{
			a4 = mem_read32(end_pointer);
			r52 = a4;
			end_pointer += 5u;
			for (;;)
			{
				d6_2 = mem_read8(end_pointer);
				end_pointer++;
				if (d6_2 == 0x3Fu)
				{
					r82 = d6_2;
					*p_end_pointer = end_pointer;
					return;
				}
				if (d6_2 == 0x2Fu)
					break;
				a4 = (a4 & ~0xFFFFu) | (r52 & 0xFFFFu);
				a4 = clear_sprite_quad_large(a4);
			}
		}
	}
	end_pointer = stage_texts_33[stage_index & 0x7Fu];
	for (;;)
	{
		a4 = mem_read32(end_pointer);
		r52 = a4;
		end_pointer += 4u;
		r76 = (uint8_t)((uint32_t)mem_read8(end_pointer) << 5);
		end_pointer++;
		for (;;)
		{
			d6 = mem_read8(end_pointer);
			end_pointer++;
			if (d6 == 0x3Fu)
			{
				r82 = d6;
				*p_end_pointer = end_pointer;
				return;
			}
			if (d6 == 0x2Fu)
				break;
			d6 = (uint8_t)(d6 - 0x30u);
			priority = (uint8_t)(r76 & 0xFFu);
			a4 = (a4 & ~0xFFFFu) | (r52 & 0xFFFFu);
			a4 = draw_sprite_quad_large(priority, d6, a4, *p_sprite_table);
		}
	}
}

/* Writes two quads of sprite data from the tile table into tile RAM at four layer offsets, applies
   priority, and advances the tile pointer. */
uint32_t draw_sprite_quad_large(uint8_t priority, uint16_t sprite_index, uint32_t tile_ram, uint32_t tile_data)
{
	uint8_t d7 = 0;
	uint32_t t1 = 0;

	if (sprite_index == 0xFEu)
	{
		tile_ram += 4u;
		r52 = tile_ram;
		return tile_ram;
	}
	d7 = (uint8_t)priority;
	if (sprite_index != 0x10u)
	{
		d7 += 0x1Eu;
		if (sprite_index <= 9u)
			d7++;
	}
	sprite_index = (uint16_t)((uint32_t)sprite_index << 3);
	mem_write8(tile_ram + 0x180u, d7);
	mem_write8(tile_ram + 0x181u, mem_read8(tile_data + 3u + sprite_index));
	mem_write8(tile_ram + 0x100u, d7);
	mem_write8(tile_ram + 0x101u, mem_read8(tile_data + 2u + sprite_index));
	mem_write8(tile_ram + 0x80u, d7);
	mem_write8(tile_ram + 0x81u, mem_read8(tile_data + 1u + sprite_index));
	mem_write8(tile_ram, d7);
	tile_ram++;
	mem_write8(tile_ram, mem_read8(tile_data + sprite_index));
	tile_ram++;
	mem_write8(tile_ram + 0x180u, d7);
	mem_write8(tile_ram + 0x181u, mem_read8(tile_data + 7u + sprite_index));
	mem_write8(tile_ram + 0x100u, d7);
	mem_write8(tile_ram + 0x101u, mem_read8(tile_data + 6u + sprite_index));
	mem_write8(tile_ram + 0x80u, d7);
	mem_write8(tile_ram + 0x81u, mem_read8(tile_data + 5u + sprite_index));
	mem_write8(tile_ram, d7);
	tile_ram++;
	t1 = tile_ram;
	tile_ram++;
	r52 = tile_ram;
	mem_write8(t1, mem_read8(tile_data + 4u + sprite_index));
	return tile_ram;
}

/* Clears two quads of sprite data at four layer offsets in tile RAM to color zero with priority 0x10 and
   advances the tile pointer. */
uint32_t clear_sprite_quad_large(uint32_t tile_ram)
{
	uint32_t t1 = 0;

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
	t1 = tile_ram;
	tile_ram++;
	r52 = tile_ram;
	mem_write8(t1, 0x10u);
	return tile_ram;
}

/* Unused: Draws sprite quads for each glyph in a text block at the given priority, reading a new tile
   address and priority when it hits a section separator. */
void unreached_009512(uint8_t priority, uint32_t tile_ram, uint32_t text_data)
{
	uint16_t d6 = 0;
	uint32_t tile_data = 0;

	tile_data = draw_score_with_font_ADDRESS;
	priority = (uint8_t)((uint32_t)priority << 5);
	for (;;)
	{
		d6 = mem_read8(text_data);
		text_data++;
		if (d6 == 0x3Fu)
			break;
		if (d6 == 0x2Fu)
		{
			tile_ram = mem_read32(text_data);
			r52 = tile_ram;
			text_data += 4u;
			priority = (uint8_t)((uint32_t)mem_read8(text_data) << 5);
			text_data++;
			continue;
		}
		d6 = (uint8_t)(d6 - 0x30u);
		tile_ram = (tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu);
		tile_ram = draw_sprite_quad_large(priority, d6, tile_ram, tile_data);
	}
}

/* Unused: Clears sprite quads for each glyph in a text block, reading a new tile address at section
   separators, until the end marker. */
void unreached_00951e(uint32_t tile_ram, uint32_t text_data)
{
	uint8_t d6 = 0;

	for (;;)
	{
		d6 = mem_read8(text_data);
		text_data++;
		if (d6 == 0x3Fu)
			break;
		if (d6 == 0x2Fu)
		{
			tile_ram = mem_read32(text_data);
			r52 = tile_ram;
			text_data += 5u;
			continue;
		}
		tile_ram = (tile_ram & ~0xFFFFu) | (r52 & 0xFFFFu);
		tile_ram = clear_sprite_quad_large(tile_ram);
	}
}

/* Computes the differences between pairs of 16-bit score values and stores them as deltas. */
void update_score_differences(void)
{
	unk_104110 = (((uint32_t)unk_1040C8 << 8u) | unk_1040C9) - (uint16_t)(unk_1040E0 >> 16u);
	unk_104112 = (uint16_t)(unk_1040CC >> 16u) - (uint16_t)(unk_1040E4 >> 16u);
	unk_104114 = (uint16_t)(unk_1040D0 >> 16u) - (uint16_t)(unk_1040E8 >> 16u);
	unk_104116 = (uint16_t)(unk_1040D4 >> 16u) - (uint16_t)(unk_1040EC >> 16u);
	unk_104118 = (uint16_t)(unk_1040D8 >> 16u) - (uint16_t)(unk_1040F0 >> 16u);
	unk_10411A = (uint16_t)(unk_1040DC >> 16u) - (uint16_t)(unk_1040F4 >> 16u);
}

/* Resolves sprite overlaps by checking players, linking explosion shrapnel, updating shadows, copying
   direction and flags to upper sprites, and setting lower sprite priorities. */
void resolve_all_sprite_overlaps(void)
{
	resolve_sprite_overlaps();
	if (unk_104162 == 0u)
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
	uint16_t d0 = 0, d1 = 0, d2 = 0, d3 = 0, d4 = 0, d5 = 0, d6 = 0, d7 = 0;
	uint32_t a4 = 0, a5 = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0;

	a4 = SPRITE_RAM;
	do
	{
		if ((io_read8(a4 + 0x60u) & 0x80u) != 0u)
		{
			d0 = io_read16(a4 + 0x3Cu);
			d1 = io_read16(a4 + 0x3Eu);
			d2 = io_read16(a4 + 0x64u);
			d3 = io_read16(a4 + 0x66u);
			a5 = SPRITE_RAM + 0x1C80u;
			if ((io_read8(SPRITES_181C82) & 1u) != 0u)
			{
				d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
				t1 = io_read16(a5 + 0x3Cu);
				d4 = (uint16_t)(t1 - d0);
				if (t1 < d0)
					d4 = (uint16_t)(0u - d4);
				if (d4 <= d6)
				{
					d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
					t2 = io_read16(a5 + 0x3Eu);
					d5 = (uint16_t)(t2 - d1);
					if (t2 < d1)
						d5 = (uint16_t)(0u - d5);
					if (d5 <= d7 && io_read8(a5 + 0x31u) != 4u)
						update_sprite_priority_and_flip(a4, a5);
				}
			}
			a5 = SPRITE_RAM + 0x1F80u;
			if ((io_read8(SPRITES_181F82) & 1u) != 0u)
			{
				d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
				t3 = io_read16(a5 + 0x3Cu);
				d4 = (uint16_t)(t3 - d0);
				if (t3 < d0)
					d4 = (uint16_t)(0u - d4);
				if (d4 <= d6)
				{
					d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
					t4 = io_read16(a5 + 0x3Eu);
					d5 = (uint16_t)(t4 - d1);
					if (t4 < d1)
						d5 = (uint16_t)(0u - d5);
					if (d5 <= d7 && io_read8(a5 + 0x31u) != 4u)
						update_sprite_priority_and_flip(a4, a5);
				}
			}
			a5 = SPRITE_RAM + 0x2280u;
			if ((io_read8(SPRITES_182282) & 1u) != 0u)
			{
				d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
				t5 = io_read16(a5 + 0x3Cu);
				d4 = (uint16_t)(t5 - d0);
				if (t5 < d0)
					d4 = (uint16_t)(0u - d4);
				if (d4 <= d6)
				{
					d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
					t6 = io_read16(a5 + 0x3Eu);
					d5 = (uint16_t)(t6 - d1);
					if (t6 < d1)
						d5 = (uint16_t)(0u - d5);
					if (d5 <= d7 && io_read8(a5 + 0x31u) != 4u)
						update_sprite_priority_and_flip(a4, a5);
				}
			}
			a5 = SPRITE_RAM + 0x2580u;
			if ((io_read8(SPRITES_182582) & 1u) != 0u)
			{
				d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
				t7 = io_read16(a5 + 0x3Cu);
				d4 = (uint16_t)(t7 - d0);
				if (t7 < d0)
					d4 = (uint16_t)(0u - d4);
				if (d4 <= d6)
				{
					d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
					t8 = io_read16(a5 + 0x3Eu);
					d5 = (uint16_t)(t8 - d1);
					if (t8 < d1)
						d5 = (uint16_t)(0u - d5);
					if (d5 <= d7 && io_read8(a5 + 0x31u) != 4u)
						update_sprite_priority_and_flip(a4, a5);
				}
			}
		}
		a4 += 0x80u;
	} while (a4 != SPRITE_RAM + 0x200u);
}

/* Sets the sprite's layer priority and flip flag based on a state value, and updates a second sprite's
   priority and flip when conditions are met. */
void update_sprite_priority_and_flip(uint32_t sprite, uint32_t related_sprite)
{
	uint8_t d7 = 0, priority = 0;
	uint8_t t1 = 0;

	t1 = io_read8(sprite + 0x6Eu) & 0xFu;
	d7 = t1;
	if (t1 == 0u)
	{
		priority = 0u;
		if ((io_read8(sprite + 0x60u) & 1u) == 0u)
		{
			set_active_sprite_priority(priority, sprite, related_sprite);
			return;
		}
		return;
	}
	if ((io_read8(related_sprite + 0x60u) & 1u) != 0u || io_read8(sprite + 0x6Fu) == 0xAu)
		return;
	if (d7 != 0xEu)
	{
		if (d7 == 0xFu && (io_read8(related_sprite + 0x27u) & 2u) != 0u)
		{
			priority = 0xBu;
			set_active_sprite_priority(priority, sprite, related_sprite);
			io_write8(related_sprite + 0x6Fu, ((io_read8(sprite + 0x26u) + 8u) & 0xF0u) | (io_read8(sprite + 0x6Eu) & 0xFu));
			io_write8(related_sprite + 0x60u, io_read8(related_sprite + 0x60u) | 1u);
			return;
		}
		priority = 0xAu;
		set_active_sprite_priority(priority, sprite, related_sprite);
		io_write8(related_sprite + 0x6Fu, ((io_read8(sprite + 0x26u) + 8u) & 0xF0u) | (io_read8(sprite + 0x6Eu) & 0xFu));
		io_write8(related_sprite + 0x60u, io_read8(related_sprite + 0x60u) | 1u);
		return;
	}
	if ((io_read8(related_sprite + 0x27u) & 1u) == 0u)
	{
		priority = 0xAu;
		set_active_sprite_priority(priority, sprite, related_sprite);
	}
	else
	{
		priority = 0xBu;
		set_active_sprite_priority(priority, sprite, related_sprite);
	}
	io_write8(related_sprite + 0x6Fu, ((io_read8(sprite + 0x26u) + 8u) & 0xF0u) | (io_read8(sprite + 0x6Eu) & 0xFu));
	io_write8(related_sprite + 0x60u, io_read8(related_sprite + 0x60u) | 1u);
}

/* Sets the sprite's priority tier (1, 2, 4 or 8) based on its sprite RAM address and enables it. */
void set_active_sprite_priority(uint8_t priority, uint32_t sprite, uint32_t sprite_ram)
{
	uint8_t d6 = 0;

	d6 = 1u;
	if (sprite_ram >= SPRITE_RAM + 0x1F80u)
	{
		d6 = 2u;
		if (sprite_ram >= SPRITE_RAM + 0x2280u)
		{
			d6 = 4u;
			if (sprite_ram >= SPRITE_RAM + 0x2580u)
				d6 = 8u;
		}
	}
	io_write8(sprite + 0x61u, (io_read8(sprite + 0x61u) & ~0xFu) | d6);
	io_write8(sprite + 0x60u, 1u);
	io_write8(sprite + 0x6Fu, priority);
}

/* For each visible explosion, copies its facing and colour onto nearby shrapnel sprites when they
   overlap, falling back to further sprites if the closest ones are busy or out of range. */
void link_explosion_shrapnel_sprites(void)
{
	bool L_012134 = false, L_012180 = false;
	uint16_t d0 = 0, d1 = 0, d2 = 0, d3 = 0, d4 = 0, d5 = 0, d6 = 0, d7 = 0;
	uint32_t a4 = 0, a5 = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0;

	a4 = SPRITE_RAM + 0x200u;
	do
	{
		if ((io_read8(a4 + 0x60u) & 0x80u) != 0u)
		{
			d0 = io_read16(a4 + 0x3Cu);
			d1 = io_read16(a4 + 0x3Eu);
			t1 = io_read16(a4 + 0x64u);
			d2 = t1;
			if (t1 != 0u)
			{
				d3 = io_read16(a4 + 0x66u);
				a5 = SPRITE_RAM + 0x1C80u;
				L_012134 = (io_read8(SPRITES_181CE0) & 0x80u) == 0u || (io_read8(a5 + 3u) & 0x30u & io_read8(a4 + 3u)) == 0u;
				if (!L_012134)
				{
					d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
					t2 = io_read16(a5 + 0x3Cu);
					d4 = (uint16_t)(t2 - d0);
					if (t2 < d0)
						d4 = (uint16_t)(0u - d4);
					L_012134 = d6 < d4;
					if (!L_012134)
					{
						d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
						t3 = io_read16(a5 + 0x3Eu);
						d5 = (uint16_t)(t3 - d1);
						if (t3 < d1)
							d5 = (uint16_t)(0u - d5);
						L_012134 = d7 < d5;
						if (!L_012134)
							copy_sprite_direction_to_target(a4, a5);
					}
				}
				if (L_012134)
				{
					a5 = SPRITE_RAM + 0x1F80u;
					L_012180 = (io_read8(SPRITES_181FE0) & 0x80u) == 0u || (io_read8(a5 + 3u) & 0x30u & io_read8(a4 + 3u)) == 0u;
					if (!L_012180)
					{
						d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
						t4 = io_read16(a5 + 0x3Cu);
						d4 = (uint16_t)(t4 - d0);
						if (t4 < d0)
							d4 = (uint16_t)(0u - d4);
						L_012180 = d6 < d4;
						if (!L_012180)
						{
							d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
							t5 = io_read16(a5 + 0x3Eu);
							d5 = (uint16_t)(t5 - d1);
							if (t5 < d1)
								d5 = (uint16_t)(0u - d5);
							L_012180 = d7 < d5;
							if (!L_012180)
								copy_sprite_direction_to_target(a4, a5);
						}
					}
					if (L_012180)
					{
						a5 = SPRITE_RAM + 0x2280u;
						if ((io_read8(SPRITES_1822E0) & 0x80u) == 0u || (io_read8(a5 + 3u) & 0x30u & io_read8(a4 + 3u)) == 0u)
						{
							a5 = SPRITE_RAM + 0x2580u;
							if ((io_read8(SPRITES_1825E0) & 0x80u) != 0u && (io_read8(a5 + 3u) & 0x30u & io_read8(a4 + 3u)) != 0u)
							{
								d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
								t6 = io_read16(a5 + 0x3Cu);
								d4 = (uint16_t)(t6 - d0);
								if (t6 < d0)
									d4 = (uint16_t)(0u - d4);
								if (d4 <= d6)
								{
									d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
									t7 = io_read16(a5 + 0x3Eu);
									d5 = (uint16_t)(t7 - d1);
									if (t7 < d1)
										d5 = (uint16_t)(0u - d5);
									if (d5 <= d7)
										copy_sprite_direction_to_target(a4, a5);
								}
							}
						}
						else
						{
							d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
							t8 = io_read16(a5 + 0x3Cu);
							d4 = (uint16_t)(t8 - d0);
							if (t8 < d0)
								d4 = (uint16_t)(0u - d4);
							if (d6 < d4)
							{
								a5 = SPRITE_RAM + 0x2580u;
								if ((io_read8(SPRITES_1825E0) & 0x80u) != 0u && (io_read8(a5 + 3u) & 0x30u & io_read8(a4 + 3u)) != 0u)
								{
									d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
									t6 = io_read16(a5 + 0x3Cu);
									d4 = (uint16_t)(t6 - d0);
									if (t6 < d0)
										d4 = (uint16_t)(0u - d4);
									if (d4 <= d6)
									{
										d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
										t7 = io_read16(a5 + 0x3Eu);
										d5 = (uint16_t)(t7 - d1);
										if (t7 < d1)
											d5 = (uint16_t)(0u - d5);
										if (d5 <= d7)
											copy_sprite_direction_to_target(a4, a5);
									}
								}
							}
							else
							{
								d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
								t9 = io_read16(a5 + 0x3Eu);
								d5 = (uint16_t)(t9 - d1);
								if (t9 < d1)
									d5 = (uint16_t)(0u - d5);
								if (d7 < d5)
								{
									a5 = SPRITE_RAM + 0x2580u;
									if ((io_read8(SPRITES_1825E0) & 0x80u) != 0u && (io_read8(a5 + 3u) & 0x30u & io_read8(a4 + 3u)) != 0u)
									{
										d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
										t6 = io_read16(a5 + 0x3Cu);
										d4 = (uint16_t)(t6 - d0);
										if (t6 < d0)
											d4 = (uint16_t)(0u - d4);
										if (d4 <= d6)
										{
											d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
											t7 = io_read16(a5 + 0x3Eu);
											d5 = (uint16_t)(t7 - d1);
											if (t7 < d1)
												d5 = (uint16_t)(0u - d5);
											if (d5 <= d7)
												copy_sprite_direction_to_target(a4, a5);
										}
									}
								}
								else
									copy_sprite_direction_to_target(a4, a5);
							}
						}
					}
				}
			}
		}
		a4 += 0x80u;
	} while (a4 != SPRITE_RAM + 0x1C80u);
}

/* If the target sprite is not busy, copies the source's facing bit and colour nibble into the target's
   data word. */
void copy_sprite_direction_to_target(uint32_t source, uint32_t target)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	t1 = io_read8(target + 0x60u);
	io_write8(target + 0x60u, t1 | 1u);
	if ((t1 & 1u) == 0u)
	{
		d7 = io_read16(target + 0x3Cu);
		t2 = io_read16(source + 0x3Cu);
		carry = d7 < t2;
		extend = carry;
		io_write8(target + 0x6Fu, (m68k_shift(M68K_ROXR, (uint8_t)(d7 - t2), 1u, extend, 8) & 0x80u) | (io_read8(source + 0x6Eu) & 0xFu));
	}
}

/* For each active sprite in the shadow range, copies its angle and colour onto nearby shadow sprites
   when they are in range and not busy. */
void update_sprite_shadows(void)
{
	bool L_0122A6 = false, L_0122E4 = false;
	uint16_t d0 = 0, d1 = 0, d2 = 0, d3 = 0, d4 = 0, d5 = 0, d6 = 0, d7 = 0;
	uint32_t a4 = 0, a5 = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0;

	a4 = SPRITE_RAM + 0x3880u;
	do
	{
		if ((io_read8(a4 + 0x60u) & 0x80u) != 0u)
		{
			d0 = io_read16(a4 + 0x3Cu);
			d1 = io_read16(a4 + 0x3Eu);
			d2 = io_read16(a4 + 0x64u);
			d3 = io_read16(a4 + 0x66u);
			a5 = SPRITE_RAM + 0x1C80u;
			L_0122A6 = (io_read8(SPRITES_181CE0) & 0x40u) == 0u;
			if (!L_0122A6)
			{
				d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
				t1 = io_read16(a5 + 0x3Cu);
				d4 = (uint16_t)(t1 - d0);
				if (t1 < d0)
					d4 = (uint16_t)(0u - d4);
				L_0122A6 = d6 < d4;
				if (!L_0122A6)
				{
					d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
					t2 = io_read16(a5 + 0x3Eu);
					d5 = (uint16_t)(t2 - d1);
					if (t2 < d1)
						d5 = (uint16_t)(0u - d5);
					L_0122A6 = d7 < d5;
					if (!L_0122A6)
						copy_sprite_angle_to_target(a4, a5);
				}
			}
			if (L_0122A6)
			{
				a5 = SPRITE_RAM + 0x1F80u;
				L_0122E4 = (io_read8(SPRITES_181FE0) & 0x40u) == 0u;
				if (!L_0122E4)
				{
					d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
					t3 = io_read16(a5 + 0x3Cu);
					d4 = (uint16_t)(t3 - d0);
					if (t3 < d0)
						d4 = (uint16_t)(0u - d4);
					L_0122E4 = d6 < d4;
					if (!L_0122E4)
					{
						d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
						t4 = io_read16(a5 + 0x3Eu);
						d5 = (uint16_t)(t4 - d1);
						if (t4 < d1)
							d5 = (uint16_t)(0u - d5);
						L_0122E4 = d7 < d5;
						if (!L_0122E4)
							copy_sprite_angle_to_target(a4, a5);
					}
				}
				if (L_0122E4)
				{
					a5 = SPRITE_RAM + 0x2280u;
					if ((io_read8(SPRITES_1822E0) & 0x40u) == 0u)
					{
						a5 = SPRITE_RAM + 0x2580u;
						if ((io_read8(SPRITES_1825E0) & 0x40u) != 0u)
						{
							d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
							t5 = io_read16(a5 + 0x3Cu);
							d4 = (uint16_t)(t5 - d0);
							if (t5 < d0)
								d4 = (uint16_t)(0u - d4);
							if (d4 <= d6)
							{
								d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
								t6 = io_read16(a5 + 0x3Eu);
								d5 = (uint16_t)(t6 - d1);
								if (t6 < d1)
									d5 = (uint16_t)(0u - d5);
								if (d5 <= d7)
									copy_sprite_angle_to_target(a4, a5);
							}
						}
					}
					else
					{
						d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
						t7 = io_read16(a5 + 0x3Cu);
						d4 = (uint16_t)(t7 - d0);
						if (t7 < d0)
							d4 = (uint16_t)(0u - d4);
						if (d6 < d4)
						{
							a5 = SPRITE_RAM + 0x2580u;
							if ((io_read8(SPRITES_1825E0) & 0x40u) != 0u)
							{
								d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
								t5 = io_read16(a5 + 0x3Cu);
								d4 = (uint16_t)(t5 - d0);
								if (t5 < d0)
									d4 = (uint16_t)(0u - d4);
								if (d4 <= d6)
								{
									d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
									t6 = io_read16(a5 + 0x3Eu);
									d5 = (uint16_t)(t6 - d1);
									if (t6 < d1)
										d5 = (uint16_t)(0u - d5);
									if (d5 <= d7)
										copy_sprite_angle_to_target(a4, a5);
								}
							}
						}
						else
						{
							d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
							t8 = io_read16(a5 + 0x3Eu);
							d5 = (uint16_t)(t8 - d1);
							if (t8 < d1)
								d5 = (uint16_t)(0u - d5);
							if (d7 < d5)
							{
								a5 = SPRITE_RAM + 0x2580u;
								if ((io_read8(SPRITES_1825E0) & 0x40u) != 0u)
								{
									d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
									t5 = io_read16(a5 + 0x3Cu);
									d4 = (uint16_t)(t5 - d0);
									if (t5 < d0)
										d4 = (uint16_t)(0u - d4);
									if (d4 <= d6)
									{
										d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
										t6 = io_read16(a5 + 0x3Eu);
										d5 = (uint16_t)(t6 - d1);
										if (t6 < d1)
											d5 = (uint16_t)(0u - d5);
										if (d5 <= d7)
											copy_sprite_angle_to_target(a4, a5);
									}
								}
							}
							else
								copy_sprite_angle_to_target(a4, a5);
						}
					}
				}
			}
		}
		a4 += 0x80u;
	} while (a4 != SPRITE_RAM + 0x3F80u);
}

/* If the target sprite is not busy, copies the source's rotation byte (offset by 8) and colour nibble
   into the target's data word and enables it. */
void copy_sprite_angle_to_target(uint32_t source, uint32_t target)
{
	uint8_t t1 = 0;

	t1 = io_read8(target + 0x60u);
	io_write8(target + 0x60u, t1 | 1u);
	if ((t1 & 1u) == 0u)
	{
		io_write8(target + 0x6Fu, ((io_read8(source + 0x26u) + 8u) & 0xF0u) | (io_read8(source + 0x6Eu) & 0xFu));
		io_write8(source + 0x60u, io_read8(source + 0x60u) | 1u);
	}
}

/* Copies the facing direction from each active upper sprite to the lower sprites whose bounding boxes
   overlap it. */
void copy_direction_to_upper_sprites(void)
{
	uint16_t d0 = 0, d1 = 0, d2 = 0, d3 = 0, d4 = 0, d5 = 0, d6 = 0, d7 = 0;
	uint32_t a4 = 0, a5 = 0;
	uint16_t t1 = 0, t2 = 0;

	a4 = SPRITE_RAM;
	do
	{
		if ((io_read8(a4 + 0x60u) & 0x40u) != 0u)
		{
			d0 = io_read16(a4 + 0x3Cu);
			d1 = io_read16(a4 + 0x3Eu);
			d2 = io_read16(a4 + 0x64u);
			d3 = io_read16(a4 + 0x66u);
			a5 = SPRITE_RAM + 0x900u;
			do
			{
				if ((io_read8(a5 + 0x60u) & 0x80u) != 0u && (io_read8(a5 + 3u) & 0x30u & io_read8(a4 + 3u)) != 0u)
				{
					d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
					t1 = io_read16(a5 + 0x3Cu);
					d4 = (uint16_t)(t1 - d0);
					if (t1 < d0)
						d4 = (uint16_t)(0u - d4);
					if (d4 <= d6)
					{
						d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
						t2 = io_read16(a5 + 0x3Eu);
						d5 = (uint16_t)(t2 - d1);
						if (t2 < d1)
							d5 = (uint16_t)(0u - d5);
						if (d5 <= d7)
						{
							copy_sprite_direction_from_target(a4, a5);
							break;
						}
					}
				}
				a5 += 0x80u;
			} while (a5 != SPRITE_RAM + 0xC00u);
		}
		a4 += 0x80u;
	} while (a4 != SPRITE_RAM + 0x200u);
}

/* If the target sprite is not busy, clears its priority bits and copies the source's facing bit and
   colour nibble into the target's data word. */
void copy_sprite_direction_from_target(uint32_t target, uint32_t source)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	t1 = io_read8(source + 0x60u);
	io_write8(source + 0x60u, t1 | 1u);
	if ((t1 & 1u) == 0u)
	{
		io_write8(target + 0x60u, io_read8(target + 0x60u) | 1u);
		io_write8(target + 0x61u, io_read8(target + 0x61u) & ~0xFu);
		d7 = io_read16(target + 0x3Cu);
		t2 = io_read16(source + 0x3Cu);
		carry = d7 < t2;
		extend = carry;
		io_write8(target + 0x6Fu, (m68k_shift(M68K_ROXR, (uint8_t)(d7 - t2), 1u, extend, 8) & 0x80u) | (io_read8(source + 0x6Eu) & 0xFu));
	}
}

/* Synchronises layer flags from each active lower sprite to the upper sprites whose bounding boxes
   overlap it. */
void sync_flags_to_upper_sprites(void)
{
	uint16_t d0 = 0, d1 = 0, d2 = 0, d3 = 0, d4 = 0, d5 = 0, d6 = 0, d7 = 0;
	uint32_t a4 = 0, a5 = 0;
	uint16_t t1 = 0, t2 = 0;

	a4 = SPRITE_RAM + 0xC00u;
	do
	{
		if ((io_read8(a4 + 0x60u) & 0x40u) != 0u)
		{
			d0 = io_read16(a4 + 0x3Cu);
			d1 = io_read16(a4 + 0x3Eu);
			d2 = io_read16(a4 + 0x64u);
			d3 = io_read16(a4 + 0x66u);
			a5 = SPRITE_RAM + 0x200u;
			do
			{
				if ((io_read8(a5 + 0x60u) & 0x80u) != 0u && (io_read8(a5 + 3u) & 0x30u & io_read8(a4 + 3u)) != 0u)
				{
					d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
					t1 = io_read16(a5 + 0x3Cu);
					d4 = (uint16_t)(t1 - d0);
					if (t1 < d0)
						d4 = (uint16_t)(0u - d4);
					if (d4 <= d6)
					{
						d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
						t2 = io_read16(a5 + 0x3Eu);
						d5 = (uint16_t)(t2 - d1);
						if (t2 < d1)
							d5 = (uint16_t)(0u - d5);
						if (d5 <= d7)
						{
							sync_sprite_layer_flags(a4, a5);
							break;
						}
					}
				}
				a5 += 0x80u;
			} while (a5 != SPRITE_RAM + 0xC00u);
		}
		a4 += 0x80u;
	} while (a4 != SPRITE_RAM + 0x1C80u);
}

/* Copies the active flag and lower nibble of one sprite slot's control byte to a target slot, and writes
   the signed difference of their Y positions into the target's byte at offset 0x6F. */
void sync_sprite_layer_flags(uint32_t target_slot, uint32_t source_slot)
{
	uint32_t carry = 0, extend = 0;
	uint8_t d7 = 0;
	uint16_t d7_2 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	t1 = io_read8(source_slot + 0x60u);
	io_write8(source_slot + 0x60u, t1 | 1u);
	if ((t1 & 1u) == 0u)
	{
		io_write8(target_slot + 0x60u, io_read8(target_slot + 0x60u) | 1u);
		d7 = io_read8(source_slot + 0x61u) & 0xFu;
		io_write8(target_slot + 0x61u, io_read8(target_slot + 0x61u) & ~0xFu);
		io_write8(target_slot + 0x61u, io_read8(target_slot + 0x61u) | d7);
		d7_2 = io_read16(target_slot + 0x3Cu);
		t2 = io_read16(source_slot + 0x3Cu);
		carry = d7_2 < t2;
		extend = carry;
		io_write8(target_slot + 0x6Fu, (m68k_shift(M68K_ROXR, (uint8_t)(d7_2 - t2), 1u, extend, 8) & 0x80u) | (io_read8(source_slot + 0x6Eu) & 0xFu));
	}
}

/* Sets layer priority on each lower sprite based on which upper sprite's bounding box it overlaps,
   scanning in reverse. */
void set_priority_for_lower_sprites(void)
{
	uint16_t d0 = 0, d1 = 0, d2 = 0, d3 = 0, d4 = 0, d5 = 0, d6 = 0, d7 = 0;
	uint32_t a4 = 0, a5 = 0;
	uint16_t t1 = 0, t2 = 0;

	a4 = SPRITE_RAM + 0x1C00u;
	do
	{
		if ((io_read8(a4 + 0x60u) & 0x40u) != 0u)
		{
			d0 = io_read16(a4 + 0x3Cu);
			d1 = io_read16(a4 + 0x3Eu);
			d2 = io_read16(a4 + 0x64u);
			d3 = io_read16(a4 + 0x66u);
			a5 = SPRITE_RAM + 0x2880u;
			do
			{
				if ((io_read8(a5 + 0x60u) & 0x80u) != 0u)
				{
					d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
					t1 = io_read16(a5 + 0x50u);
					d4 = (uint16_t)(t1 - d0);
					if (t1 < d0)
						d4 = (uint16_t)(0u - d4);
					if (d4 <= d6)
					{
						d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
						t2 = io_read16(a5 + 0x54u);
						d5 = (uint16_t)(t2 - d1);
						if (t2 < d1)
							d5 = (uint16_t)(0u - d5);
						if (d5 <= d7)
						{
							set_copy_sprite_priority(a4, a5);
							break;
						}
					}
				}
				a5 += 0x80u;
			} while (a5 != SPRITE_RAM + 0x3880u);
		}
		a4 -= 0x80u;
	} while (a4 != 0x17FF80u);
}

/* Assigns a layer priority (1, 2, 4, or 8) to a target sprite slot based on which sprite RAM region the
   source slot belongs to, and copies the source's tile data into the target's byte at offset 0x6F. */
void set_copy_sprite_priority(uint32_t target_slot, uint32_t source_slot)
{
	uint8_t d6 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(source_slot + 0x60u);
	io_write8(source_slot + 0x60u, t1 | 1u);
	if ((t1 & 1u) != 0u)
		return;
	d6 = 1u;
	if (source_slot >= SPRITE_RAM + 0x2C80u)
	{
		d6 = 2u;
		if (source_slot >= SPRITE_RAM + 0x3080u)
		{
			d6 = 4u;
			if (source_slot >= SPRITE_RAM + 0x3480u)
				d6 = 8u;
		}
	}
	if (io_read16(target_slot + 0xAu) == 0xFFFFu || (io_read8(target_slot + 0x60u) & 1u) == 0u)
	{
		io_write8(target_slot + 0x61u, (io_read8(target_slot + 0x61u) & ~0xFu) | d6);
		io_write8(target_slot + 0x60u, io_read8(target_slot + 0x60u) | 1u);
		io_write8(target_slot + 0x6Fu, ((io_read8(source_slot + 0x26u) + 8u) & 0xF0u) | (io_read8(source_slot + 0x6Eu) & 0xFu));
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
	uint16_t d0 = 0, d1 = 0, d4 = 0;
	uint32_t found_slot = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	d0 = (uint16_t)(x_offset + io_read16(position_object + 0x50u));
	d1 = (uint16_t)(y_offset + io_read16(position_object + 0x54u));
	found_slot = SPRITE_RAM + 0x200u;
	for (;;)
	{
		if ((io_read8(found_slot + 0x60u) & 0x20u) != 0u)
		{
			y_distance = (uint16_t)d1;
			r79 = y_distance;
			t1 = io_read16(found_slot + 0x3Cu);
			t2 = d0;
			d4 = (uint16_t)(t2 - t1);
			r76 = d4;
			if (t2 < t1)
			{
				d4 = (uint16_t)(0u - d4);
				r76 = d4;
			}
			if (d4 <= io_read16(found_slot + 0x64u))
			{
				t3 = io_read16(found_slot + 0x3Eu);
				t4 = y_distance;
				y_distance = (uint16_t)(t4 - t3);
				r79 = y_distance;
				if (t4 < t3)
				{
					y_distance = (uint16_t)(0u - y_distance);
					r79 = y_distance;
				}
				if (y_distance <= io_read16(found_slot + 0x66u))
				{
					r74 = 0u;
					tile_number = io_read8(found_slot + 0x6Eu);
					tile_number = tile_number >> 4;
					if (io_read16(found_slot + 0x3Eu) <= d1)
					{
						y_distance = (uint16_t)(0u - (y_distance - io_read16(found_slot + 0x66u)));
						r79 = y_distance;
					}
					else
					{
						y_distance += io_read16(found_slot + 0x66u);
						r79 = y_distance;
					}
					extend = 1u;
					negative = 0u;
					zero = 0u;
					overflow = 0u;
					carry = 1u;
					r67 = d1;
					break;
				}
			}
		}
		found_slot += 0x80u;
		if (found_slot == SPRITE_RAM + 0xC00u)
		{
			extend = 0u;
			negative = 0u;
			zero = 0u;
			overflow = 0u;
			carry = 0u;
			r67 = d1;
			break;
		}
	}
	*p_tile_number = tile_number;
	*p_y_distance = (*p_y_distance & 0xFFFF0000u) | y_distance;
	*p_found_slot = found_slot;
	*p_zero = zero;
	*p_negative = negative;
	*p_overflow = overflow;
	*p_carry = carry;
	*p_extend = extend;
}

/* Searches backwards through sprite slots from the end of a block to find the closest active one within
   a threshold distance of a target point, returning its slot and distance. */
void find_closest_sprite_to_point(uint16_t target_x, uint16_t target_y, uint32_t offset_source, uint32_t *p_found_flags, uint32_t *p_distance, uint32_t *p_sprite_slot, uint32_t *p_carry)
{
	uint32_t found_flags = *p_found_flags;
	uint16_t distance = (uint16_t)*p_distance;
	uint32_t carry = *p_carry;
	uint16_t d0 = 0, d1 = 0, d4 = 0;
	uint32_t sprite_slot = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	d0 = (uint16_t)(target_x + io_read16(offset_source + 0x50u));
	d1 = (uint16_t)(target_y + io_read16(offset_source + 0x54u));
	sprite_slot = SPRITE_RAM + 0xB80u;
	for (;;)
	{
		if ((io_read8(sprite_slot + 0x60u) & 0x10u) != 0u)
		{
			distance = (uint16_t)d1;
			r79 = distance;
			t1 = io_read16(sprite_slot + 0x3Cu);
			t2 = d0;
			d4 = (uint16_t)(t2 - t1);
			r76 = d4;
			if (t2 < t1)
			{
				d4 = (uint16_t)(0u - d4);
				r76 = d4;
			}
			if (d4 <= io_read16(sprite_slot + 0x64u))
			{
				t3 = io_read16(sprite_slot + 0x3Eu);
				t4 = distance;
				distance = (uint16_t)(t4 - t3);
				r79 = distance;
				if (t4 < t3)
				{
					distance = (uint16_t)(0u - distance);
					r79 = distance;
				}
				if (distance <= io_read16(sprite_slot + 0x66u))
				{
					r74 = 0u;
					found_flags = io_read8(sprite_slot + 0x6Eu);
					found_flags = found_flags >> 4;
					if (io_read16(sprite_slot + 0x3Eu) <= d1)
					{
						distance = (uint16_t)(0u - (distance - io_read16(sprite_slot + 0x66u)));
						r79 = distance;
					}
					else
					{
						distance += io_read16(sprite_slot + 0x66u);
						r79 = distance;
					}
					carry = 1u;
					r67 = d1;
					break;
				}
			}
		}
		sprite_slot -= 0x80u;
		if (sprite_slot == SPRITE_RAM + 0x180u)
		{
			carry = 0u;
			r67 = d1;
			break;
		}
	}
	*p_found_flags = found_flags;
	*p_distance = (*p_distance & 0xFFFF0000u) | distance;
	*p_sprite_slot = sprite_slot;
	*p_carry = carry;
}

/* Scans sprite slots for one that is active, matches the window's type mask, and falls within the given
   distance range, copying its priority and flags into the window. */
void find_visible_sprite_in_window(uint32_t window, uint32_t *p_y_range, uint32_t *p_x_range, uint32_t *p_y_distance, uint32_t *p_sprite_slot)
{
	uint16_t x_range = (uint16_t)*p_x_range;
	uint16_t y_distance = (uint16_t)*p_y_distance;
	uint16_t d0 = 0, d1 = 0, d2 = 0, d4 = 0, d7 = 0, y_range = 0;
	uint32_t sprite_slot = 0;
	uint16_t t1 = 0, t2 = 0;

	d0 = io_read16(window + 0x3Cu);
	d1 = io_read16(window + 0x3Eu);
	d2 = io_read16(window + 0x64u);
	y_range = io_read16(window + 0x66u);
	sprite_slot = SPRITE_RAM + 0x900u;
	do
	{
		if ((io_read8(sprite_slot + 0x60u) & 0x80u) != 0u && (io_read8(sprite_slot + 3u) & 0x30u & io_read8(window + 3u)) != 0u)
		{
			y_distance = (uint16_t)(io_read16(sprite_slot + 0x64u) + d2);
			r82 = y_distance;
			t1 = io_read16(sprite_slot + 0x3Cu);
			d4 = (uint16_t)(t1 - d0);
			r76 = d4;
			if (t1 < d0)
			{
				d4 = (uint16_t)(0u - d4);
				r76 = d4;
			}
			if (d4 <= y_distance)
			{
				d7 = (uint16_t)(io_read16(sprite_slot + 0x66u) + y_range);
				t2 = io_read16(sprite_slot + 0x3Eu);
				x_range = (uint16_t)(t2 - d1);
				r79 = x_range;
				if (t2 < d1)
				{
					x_range = (uint16_t)(0u - x_range);
					r79 = x_range;
				}
				if (x_range <= d7)
				{
					copy_sprite_priority_and_flags(window, sprite_slot);
					break;
				}
			}
		}
		sprite_slot += 0x80u;
	} while (sprite_slot != SPRITE_RAM + 0xC00u);
	r67 = d1;
	r70 = d2;
	r74 = y_range;
	*p_y_range = (*p_y_range & 0xFFFF0000u) | y_range;
	*p_x_range = (*p_x_range & 0xFFFF0000u) | x_range;
	*p_y_distance = (*p_y_distance & 0xFFFF0000u) | y_distance;
	*p_sprite_slot = sprite_slot;
}

/* Copies the priority nibble and low-nibble flags from a source sprite slot to a destination, and sets
   the destination's enable bit. */
void copy_sprite_priority_and_flags(uint32_t destination, uint32_t source)
{
	uint32_t carry = 0, extend = 0;
	uint8_t d6 = 0, d7 = 0;
	uint16_t d7_2 = 0;
	uint16_t t1 = 0;

	io_write8(source + 0x33u, 0xFFu);
	io_write8(destination + 0x60u, io_read8(destination + 0x60u) | 1u);
	d7 = io_read8(source + 0x61u) & 0xFu;
	io_write8(destination + 0x61u, io_read8(destination + 0x61u) & ~0xFu);
	io_write8(destination + 0x61u, io_read8(destination + 0x61u) | d7);
	d7_2 = io_read16(destination + 0x3Cu);
	t1 = io_read16(source + 0x3Cu);
	carry = d7_2 < t1;
	extend = carry;
	d6 = io_read8(source + 0x6Eu) & 0xFu;
	io_write8(destination + 0x6Fu, (m68k_shift(M68K_ROXR, (uint8_t)(d7_2 - t1), 1u, extend, 8) & 0x80u) | d6);
	r82 = d6;
}

/* Advances a layer's horizontal scroll position by its speed, clamps it, and resets when it reaches the
   end. */
uint32_t advance_scroll_with_clamp(uint32_t scroll_value, uint32_t layer)
{
	uint32_t t1 = 0;

	if ((io_read8(layer + 0x182u) & 0x40u) != 0u || io_read16(layer + 0x1FEu) == 0u)
		return scroll_value;
	io_write16(layer + 0x1FCu, io_read16(layer + 0x1FCu) + io_read16(layer + 0x1FEu));
	if (io_read16(layer + 0x1FCu) < 0xF900u)
		io_write16(layer + 0x1FCu, 0xF900u);
	scroll_value = (uint32_t)(int16_t)io_read16(layer + 0x1FCu) << 8;
	t1 = io_read32(layer + 0x1D4u) + scroll_value;
	io_write16(layer + 0x1D6u, t1);
	io_write16(layer + 0x1D4u, t1 >> 16);
	io_write16(layer + 0x188u, io_read16(layer + 0x1D4u));
	scroll_value = (scroll_value & ~0xFFFFu) | io_read16(layer + 0x1C0u);
	r65 = scroll_value;
	if (io_read16(layer + 0x1D4u) <= (uint16_t)scroll_value)
	{
		io_write16(layer + 0x188u, scroll_value);
		io_write16(layer + 0x1FEu, 0u);
		io_write16(layer + 0x1FCu, 0u);
	}
	return scroll_value;
}

/* Clears the sprite table and fills it with the addresses of sprites whose animation matches a
   particular code. */
uint32_t collect_active_sprites(void)
{
	uint32_t a1 = 0, a3 = 0, count = 0;
	uint16_t t1 = 0;

	a1 = unk_1061C0_ADDRESS;
	count = 7u;
	do
	{
		mem_write16(a1 + 2u, 0u);
		mem_write16(a1, 0u);
		t1 = count - 1u;
		count = t1;
		a1 += 4u;
	} while (t1 != 0xFFFFu);
	a1 = unk_1061C0_ADDRESS;
	a3 = SPRITE_RAM + 0x200u;
	do
	{
		if (io_read8(a3 + 2u) != 0u && io_read8(a3 + 0x20u) == 0xEAu)
		{
			mem_write32(a1, a3);
			a1 += 4u;
		}
		a3 += 0x80u;
	} while (a3 < SPRITE_RAM + 0x900u);
	r49 = a1;
	r65 = count;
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
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x3BD4Cu);
	data_pointer = type_minus_22_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 0x10u);
	io_write8(object + 0x13u, 0xAu);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Resets the object's part counter to one and clears the sprite list table. */
void reset_object_and_clear_stage(uint32_t object)
{
	io_write8(object + 0x31u, 1u);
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
	uint32_t a1 = 0, d6 = 0, d7 = 0, table = 0;
	uint16_t t1 = 0, t2 = 0;

	for (;;)
	{
		a1 = unk_10610C;
		t1 = unk_106032;
		t2 = mem_read16(a1);
		x_offset = (uint16_t)(t2 - t1);
		a1 += 2u;
		if (t1 < t2)
			break;
		decode_sprite_pair_entry(x_offset, &d6, &d7, &a1, &carry);
		if (carry)
			break;
		unk_10610C = a1;
		*p_flags = 1u;
		table = r50;
		draw_sprite_batch((uint8_t)*p_flags, (uint16_t)d6, (uint16_t)d7, table, p_colour_a, p_colour_b, p_source_table);
	}
}

/* Iterates over the sprite pair table for the vertical scroll layer, decoding entries and drawing each
   sprite batch until the table is exhausted. */
void draw_sprites_scroll_y(uint32_t *p_colour_a, uint32_t *p_colour_b, uint32_t *p_flags, uint32_t *p_source_table)
{
	uint32_t carry = 0;
	uint16_t x_offset = 0;
	uint32_t a1 = 0, d6 = 0, d7 = 0, table = 0;
	uint16_t t1 = 0, t2 = 0;

	for (;;)
	{
		a1 = unk_106110;
		t1 = (uint16_t)(unk_106036 >> 16u);
		t2 = mem_read16(a1);
		x_offset = (uint16_t)(t2 - t1);
		a1 += 2u;
		if (t1 < t2)
			break;
		decode_sprite_pair_entry(x_offset, &d6, &d7, &a1, &carry);
		if (carry)
			break;
		unk_106110 = a1;
		*p_flags = 2u;
		table = r50;
		draw_sprite_batch((uint8_t)*p_flags, (uint16_t)d6, (uint16_t)d7, table, p_colour_a, p_colour_b, p_source_table);
	}
}

/* Decodes a sprite pair entry: reads the x and y values, applies scroll offsets, and searches the sprite
   table for a matching slot, leaving the screen coordinates and a found flag. */
void decode_sprite_pair_entry(uint16_t x_offset, uint32_t *p_x_screen, uint32_t *p_y_screen, uint32_t *p_entry_pointer, uint32_t *p_carry)
{
	uint32_t entry_pointer = *p_entry_pointer;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint16_t count = 0, d0 = 0, d1 = 0, x_screen = 0, y_screen = 0;
	uint32_t a2 = 0, a3 = 0;
	uint16_t t1 = 0, t2 = 0;

	x_screen = mem_read16(entry_pointer);
	d1 = (uint16_t)x_offset;
	entry_pointer += 2u;
	if ((uint16_t)(unk_1040F8 >> 16u) != 0u)
	{
		if ((int16_t)(uint16_t)(unk_1040F8 >> 16u) < 0)
			x_offset = (uint16_t)(0u - x_offset);
		x_screen += x_offset;
	}
	y_screen = mem_read16(entry_pointer);
	entry_pointer += 2u;
	if ((uint16_t)(unk_1040FC >> 16u) != 0u)
	{
		if ((int16_t)(uint16_t)(unk_1040FC >> 16u) < 0)
			d1 = (uint16_t)(0u - d1);
		y_screen += d1;
	}
	a2 = data_068996_ADDRESS + (int16_t)mem_read16(entry_pointer);
	d0 = DATA16(a2);
	d0 = (uint16_t)((d0 & ~0xFFu) | (uint8_t)(d0 + 1u));
	a3 = unk_1061D8_ADDRESS;
	d1 = 0x2Du;
	carry = 0u;
	entry_pointer += 2u;
	if (unk_1061D8 != 0u)
	{
		t1 = d1 - 1u;
		count = t1;
		a3 += 0xCu;
		if (t1 != 0xFFFFu)
		{
			for (;;)
			{
				carry = 0u;
				if (mem_read8(a3) == 0u)
					break;
				t2 = count - 1u;
				count = t2;
				a3 += 0xCu;
				if (t2 == 0xFFFFu)
				{
					carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
					break;
				}
			}
			r50 = a2;
		}
		else
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			r50 = a2;
		}
	}
	else
	{
		carry = d0 == 0u;
		if (d0 == 1u)
			r50 = a2;
		else
		{
			t1 = d1 - 1u;
			count = t1;
			a3 += 0xCu;
			if (t1 != 0xFFFFu)
			{
				for (;;)
				{
					carry = 0u;
					if (mem_read8(a3) == 0u)
						break;
					t2 = count - 1u;
					count = t2;
					a3 += 0xCu;
					if (t2 == 0xFFFFu)
					{
						carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
						break;
					}
				}
				r50 = a2;
			}
			else
			{
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				r50 = a2;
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
	uint32_t carry = 0;
	uint16_t count = 0;
	uint32_t a6 = 0, ignored = 0, layer_state = 0, slot_pointer = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, stack_10 = 0, stack_14 = 0, saved_r84 = 0;
	uint16_t t1 = 0;

	saved_r84 = r84;
	count = mem_read16(table);
	table += 2u;
	do
	{
		stack_10 = count;
		stack_C = flags;
		stack_8 = start_x;
		stack = start_y;
		find_next_sprite_slot(&slot_pointer, &carry);
		if (carry == 0u)
		{
			*p_source_table = clear_sprite_pair_slots(slot_pointer);
			mem_write8(slot_pointer, flags);
			start_x += mem_read16(table);
			table += 2u;
			start_y += mem_read16(table);
			mem_write16(slot_pointer + 2u, start_x);
			mem_write16(slot_pointer + 4u, start_y);
			table += 2u;
			a6 = data_068be4_ADDRESS + (int16_t)mem_read16(table);
			table += 2u;
			stack_14 = table;
			mem_write32(slot_pointer + 8u, a6);
			layer_state = slot_pointer;
			r50 = table;
			advance_text_layer_row(layer_state, p_colour_a, p_colour_b, &ignored, p_source_table);
			table = stack_14;
		}
		flags = (uint8_t)stack_C;
		start_x = (uint16_t)stack_8;
		start_y = (uint16_t)stack;
		t1 = stack_10 - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	r84 = saved_r84;
	r50 = table;
}

/* Scans the sprite table for the next free slot by checking each entry's byte for zero, up to the
   table's capacity. */
void find_next_sprite_slot(uint32_t *p_slot_pointer, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint16_t count = 0;
	uint32_t slot_pointer = 0;
	uint16_t t1 = 0;

	slot_pointer = unk_1061D8_ADDRESS;
	count = 0x2Du;
	for (;;)
	{
		carry = 0u;
		if (mem_read8(slot_pointer) == 0u)
			break;
		t1 = count - 1u;
		count = t1;
		slot_pointer += 0xCu;
		if (t1 == 0xFFFFu)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			break;
		}
	}
	*p_slot_pointer = slot_pointer;
	*p_carry = carry;
}

/* Clears two consecutive sprite pair slots by writing zeros to their x, y, and size fields. */
uint32_t clear_sprite_pair_slots(uint32_t sprite_table)
{
	uint16_t count = 0;
	uint32_t a5 = 0;
	uint16_t t1 = 0;

	a5 = sprite_table;
	count = 2u;
	do
	{
		mem_write16(a5 + 2u, 0u);
		mem_write16(a5, 0u);
		t1 = count - 1u;
		count = t1;
		a5 += 4u;
	} while (t1 != 0xFFFFu);
	return a5;
}

/* Decrements the delay frame counter and clears a state flag when it reaches one. */
void tick_delay_frame_counter_b(void)
{
	uint8_t t1 = 0;

	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 != 1u)
		return;
	unk_106157 = 0u;
}

/* Dispatches the current sprite window action by scrolling up, scrolling down, or clearing sprite RAM
   based on the action state. */
uint32_t dispatch_sprite_scroll_action(void)
{
	switch ((uint32_t)(int8_t)unk_10400D)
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
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint32_t a1 = 0;
	uint8_t t1 = 0;

	a1 = SPRITE_RAM;
	carry = 0u;
	if (io_read8(SPRITES_180017) == 0u)
	{
		io_write16(a1 + 0x78u, 0xFF58u);
		io_write16(a1 + 0x7Cu, 0xC0u);
		io_write16(a1 + 0x7Eu, 0xFFFAu);
		unk_10400C = 0x18u;
		t1 = unk_10400D;
		carry = (uint8_t)(t1 + 1u) < t1;
		unk_10400D = t1 + 1u;
	}
	carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	r49 = a1;
	return carry;
}

/* Writes sprite RAM values to scroll a sprite window downward and advances the frame counter when the
   sub-counter reaches one. */
uint32_t scroll_sprite_window_down(void)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint8_t t1 = 0, t2 = 0;

	t1 = unk_10400C;
	carry = t1 == 0u;
	unk_10400C = t1 - 1u;
	if (t1 == 1u)
	{
		r49 = 0x180000u;
		io_write16(SPRITES_180078, 0xFE80u);
		io_write16(SPRITES_18007C, 0u);
		io_write16(SPRITES_18007E, 0xFFF0u);
		unk_10400C = 8u;
		t2 = unk_10400D;
		carry = (uint8_t)(t2 + 1u) < t2;
		unk_10400D = t2 + 1u;
	}
	carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	return carry;
}

/* Clears the sprite RAM entries by writing zeros, using a countdown to spread the work across frames. */
uint32_t clear_sprite_ram_batch(void)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint16_t count = 0;
	uint32_t a1 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	t1 = unk_10400C;
	carry = t1 == 0u;
	unk_10400C = t1 - 1u;
	if (t1 != 1u)
	{
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		return carry;
	}
	a1 = SPRITE_RAM;
	count = 0x1Fu;
	do
	{
		io_write16(a1 + 2u, 0u);
		io_write16(a1, 0u);
		t2 = count - 1u;
		count = t2;
		a1 += 4u;
	} while (t2 != 0xFFFFu);
	carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	r49 = a1;
	return carry;
}
