/**
 *    Name:        stage/train.c
 *    Description: the train stage: its cars and parts
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Dispatches a train car object's state through its steps: init, scroll, clear flag, advance step, or
   clear state. */
void dispatch_train_car_state(uint16_t state_index, uint32_t object, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_scroll_offset, uint32_t *p_tile_data_table)
{
	uint32_t scroll_offset = *p_scroll_offset;

	switch ((uint32_t)(int16_t)state_index)
	{
	case 8:
	case 16:
		advance_counter_on_flag(object);
		break;
	case 0:
		*p_tile_offset = init_train_car_object(object);
		break;
	case 4:
		scroll_scenery_layer_line(object, p_map_base, p_tile_index, p_tile_offset, p_tile_line, &scroll_offset, p_tile_data_table);
		break;
	case 12:
		clear_flag_and_advance_step(object);
		break;
	case 20:
		clear_flag_and_advance_step_alt(object);
		break;
	case 24:
		handle_train_car_step(object);
		break;
	case 28:
		clear_train_car_state();
		break;
	}
	*p_scroll_offset = (*p_scroll_offset & 0xFFFF0000u) | (scroll_offset & 0xFFFFu);
}

/* Initializes a train car object with sprite type 4, sets its speed and position fields, and registers
   it as the active train car. */
uint32_t init_train_car_object(uint32_t object)
{
	uint32_t a1 = 0, d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x38F64u);
	data_pointer = part_records_0264ca_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 4u);
	io_write8(object + 0x86u, 4u);
	io_write8(object + 0x106u, 4u);
	io_write8(object + 0x13u, 0xDu);
	io_write16(object + 0x50u, 0x120u);
	io_write16(object + 0x54u, 0x70u);
	io_write16(object + 0xD4u, 0x70u);
	io_write16(object + 0x78u, 0xFF00u);
	io_write16(object + 0xFCu, 0xFE00u);
	io_write16(object + 0x17Cu, 0x500u);
	io_write16(object + 0x17Eu, 0xFFC0u);
	a1 = unk_10615C;
	mem_write8(a1 + 0x42u, 1u);
	unk_106158 = object;
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	r49 = a1;
	return d4;
}

/* Scrolls the scenery object's layer by its accumulated speed, fetches the map tile line, and on a carry
   wraps the layer, resets the object's state flags and queues a sound. */
void scroll_scenery_layer_line(uint32_t object, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_scroll_offset, uint32_t *p_tile_data_table)
{
	uint32_t carry = 0;
	uint8_t scroll_flags = 0, sound_byte = 0;
	uint32_t d7 = 0, scroll_offset = 0;
	uint32_t t1 = 0;

	io_write16(object + 0x17Cu, io_read16(object + 0x17Cu) + io_read16(object + 0x17Eu));
	io_write16(object + 0x154u, io_read16(object + 0x154u) + io_read16(object + 0x17Cu));
	if ((int16_t)io_read16(object + 0x154u) < 0)
		io_write16(object + 0x154u, 0u);
	t1 = io_read32(object + 0xD4u) + ((uint32_t)(int16_t)io_read16(object + 0xFCu) << 8);
	io_write16(object + 0xD6u, t1);
	io_write16(object + 0xD4u, t1 >> 16);
	io_write32(object + 0x54u, ((uint32_t)(int16_t)io_read16(object + 0x154u) << 8) + io_read32(object + 0xD4u));
	scroll_offset = 0u;
	d7 = 0xFFE7u;
	scroll_flags = 0u;
	fetch_scroll_line_map_layer(scroll_flags, object, p_map_base, p_tile_index, p_tile_offset, p_tile_line, &scroll_offset, &d7, p_tile_data_table, &carry);
	if (carry)
	{
		io_write16(object + 0x54u, io_read16(object + 0x54u) + d7);
		io_write16(object + 0x54u, io_read16(object + 0x54u) - 8u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Cu, 0u);
		io_write8(object + 6u, 0x40u);
		io_write8(object + 0x86u, 0x40u);
		io_write8(object + 0x106u, 0x40u);
		io_write8(object + 0x13u, 0xEu);
		io_write8(object + 0x16u, 0u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
		sound_byte = 0x4Eu;
		queue_or_play_sound(sound_byte, 0u);
	}
	*p_scroll_offset = (*p_scroll_offset & 0xFFFF0000u) | (scroll_offset & 0xFFFFu);
}

/* When the object's flag at offset 0x42 is set, clears bit 2 of the state flags at offsets 0x16 and
   0x96, resets the flag, and increments the step counter. */
void clear_flag_and_advance_step(uint32_t object)
{
	if (io_read8(object + 0x42u) != 0u)
	{
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		io_write8(object + 0x42u, 0u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	}
}

/* Unused: Empty function body with no operations. */
void unreached_026584(void)
{
}

/* When the object's flag at offset 0x42 is set, clears bit 2 of the state flags at offsets 0x16 and
   0x96, resets the flag, and increments the step counter. */
void clear_flag_and_advance_step_alt(uint32_t object)
{
	if (io_read8(object + 0x42u) != 0u)
	{
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		io_write8(object + 0x42u, 0u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	}
}

/* Increments the object's step counter and clears its state if the train car is active, otherwise just
   clears the state. */
void handle_train_car_step(uint32_t object)
{
	if (io_read8(object + 0x42u) == 0u)
	{
		clear_train_car_state();
		return;
	}
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	clear_train_car_state();
}

/* Clears the object's state by writing zeros to the state flags and step counter fields. */
void clear_train_car_state(void)
{
}

/* Dispatches the train stage handler by index, initializing the wave, updating sprite RAM, flashing
   palettes, and loading palette data. */
void dispatch_train_stage_handler(uint16_t state_index, uint32_t train_object, uint32_t *p_wave_state, uint32_t *p_object_count, uint32_t *p_palette_offset, uint32_t *p_palette_result, uint32_t *p_palette_address)
{
	uint32_t wave_state = *p_wave_state;

	switch ((uint32_t)(int16_t)state_index)
	{
	case 0:
		init_train_stage_wave(train_object, &wave_state, p_object_count, p_palette_offset, p_palette_result, p_palette_address);
		break;
	case 4:
		update_object_and_sprite_ram(train_object, &wave_state, p_palette_result, p_palette_address);
		break;
	case 8:
		*p_palette_result = flash_object_palette_on_timeout(*p_palette_result, train_object);
		break;
	case 12:
		update_train_flash_wave(train_object, &wave_state, p_object_count, p_palette_offset, p_palette_result, p_palette_address);
		break;
	case 16:
		load_train_palette_data(train_object, &wave_state, p_palette_offset, p_palette_result, p_palette_address);
		break;
	case 20:
		flush_sprites_and_clear_enemies(train_object, &wave_state, p_palette_result, p_palette_address);
		break;
	}
	*p_wave_state = (*p_wave_state & 0xFFFF0000u) | (wave_state & 0xFFFFu);
}

/* Initialises a train stage object with sprite and animation data, loads its palette, then spawns the
   enemy wave entries for the stage. */
void init_train_stage_wave(uint32_t train_object, uint32_t *p_wave_state, uint32_t *p_object_count, uint32_t *p_palette_offset, uint32_t *p_result, uint32_t *p_palette_address)
{
	uint32_t wave_state = *p_wave_state;
	uint32_t extend = 0;
	uint32_t data_pointer = 0, entity = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, source = 0, table_address = 0;

	unk_106158 = train_object;
	io_write8(train_object + 0xFu, 0x28u);
	io_write8(train_object + 0x72u, 2u);
	data_pointer = type_minus_98_parts_ADDRESS;
	load_object_data_from_table(train_object, p_object_count, &ignored, &data_pointer);
	io_write32(train_object + 0x4Cu, 0x37416u);
	io_write8(train_object + 6u, 0x40u);
	io_write8(train_object + 0x13u, 0x12u);
	io_write16(train_object + 0x50u, 0xB0u);
	io_write16(train_object + 0x54u, 0x60u);
	io_write16(train_object + 0x78u, 0x6Au);
	io_write16(train_object + 0x7Cu, 0x2Du);
	io_write16(train_object + 0x32u, 0x10Eu);
	source = fade_06f1a6_ADDRESS;
	decompress_palette_records(source, &wave_state, p_palette_offset, p_result, p_palette_address);
	entity = train_object;
	table_address = child_script_026fe2_ADDRESS;
	spawn_wave_from_entity(entity, &ignored_2, &wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address, &extend);
	entity = train_object;
	table_address = 0x26FEAu;
	spawn_wave_from_entity(entity, &ignored_2, &wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address, &extend);
	entity = train_object;
	table_address = 0x26FF2u;
	spawn_wave_from_entity(entity, &ignored_2, &wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address, &extend);
	entity = train_object;
	table_address = 0x26FFAu;
	spawn_wave_from_entity(entity, &ignored_2, &wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address, &extend);
	entity = train_object;
	table_address = 0x27002u;
	spawn_wave_from_entity(entity, &ignored_2, &wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address, &extend);
	entity = train_object;
	table_address = 0x2700Au;
	spawn_wave_from_entity(entity, &ignored_2, &wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address, &extend);
	entity = train_object;
	table_address = 0x27012u;
	spawn_wave_from_entity(entity, &ignored_2, &wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address, &extend);
	entity = train_object;
	table_address = 0x2701Au;
	spawn_wave_from_entity(entity, &ignored_2, &wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address, &extend);
	entity = train_object;
	table_address = 0x27022u;
	spawn_wave_from_entity(entity, &ignored_2, &wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address, &extend);
	entity = train_object;
	table_address = 0x2702Au;
	spawn_wave_from_entity(entity, &ignored_2, &wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address, &extend);
	entity = train_object;
	table_address = 0x27032u;
	spawn_wave_from_entity(entity, &ignored_2, &wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address, &extend);
	entity = train_object;
	table_address = 0x2703Au;
	spawn_wave_from_entity(entity, &ignored_2, &wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address, &extend);
	entity = train_object;
	table_address = 0x27042u;
	spawn_wave_from_entity(entity, &ignored_2, &wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address, &extend);
	entity = train_object;
	table_address = 0x2704Au;
	spawn_wave_from_entity(entity, &ignored_2, &wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address, &extend);
	entity = train_object;
	table_address = 0x27052u;
	spawn_wave_from_entity(entity, &ignored_2, &wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, p_palette_address, &table_address, &extend);
	io_write8(train_object + 0x31u, io_read8(train_object + 0x31u) + 1u);
	*p_wave_state = (*p_wave_state & 0xFFFF0000u) | (wave_state & 0xFFFFu);
}

/* Counts down the object's timer and Y position, then flushes pending sprite RAM words; if the buffer is
   done it increments the object's layer priority. */
void update_object_and_sprite_ram(uint32_t object, uint32_t *p_count, uint32_t *p_packed_nybbles, uint32_t *p_next_write_ptr)
{
	uint32_t count = *p_count;
	uint32_t packed_nybbles = *p_packed_nybbles;
	uint32_t carry = 0;

	flash_object_palette_frames(object);
	io_write16(object + 0x32u, io_read16(object + 0x32u) - 1u);
	update_sprite_ram_words(&count, &packed_nybbles, p_next_write_ptr, &carry);
	if (carry)
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
	*p_packed_nybbles = (*p_packed_nybbles & 0xFFFF0000u) | (packed_nybbles & 0xFFFFu);
}

/* Counts down the object's timer and Y position; when the timer expires it triggers the palette flash,
   increments the layer priority, and sets layer priorities. */
uint32_t flash_object_palette_on_timeout(uint32_t colour, uint32_t object)
{
	uint32_t carry = 0;
	uint16_t t1 = 0;

	flash_object_palette_frames(object);
	t1 = io_read16(object + 0x32u);
	io_write16(object + 0x32u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x40u, 1u);
		io_write8(object + 0x33u, 0u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
		io_write8(PRIORITY_5C0713, 0x3Cu);
		io_write8(PRIORITY_5C0715, 0x36u);
		flash_palette_colour(object, &colour, &carry);
	}
	return colour;
}

/* Counts down the object's timer byte; when it reaches one it decrements the state counter, sets the
   animation flip flag, and resets the timer to two. */
void flash_object_palette_frames(uint32_t object)
{
	uint8_t t1 = 0;

	if (io_read8(object + 0xFu) != 0x20u)
	{
		t1 = io_read8(object + 0x72u);
		io_write8(object + 0x72u, t1 - 1u);
		if (t1 == 1u)
		{
			io_write8(object + 0xFu, io_read8(object + 0xFu) - 1u);
			io_write8(object + 0x16u, io_read8(object + 0x16u) | 1u);
			io_write8(object + 0x72u, 2u);
		}
	}
}

/* Counts down the object's byte timer; when it reaches zero it triggers the palette flash, otherwise
   keeps the carry flag set for the next call. */
void flash_object_byte_timer(uint32_t object, uint32_t *p_colour, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x32u);
	carry = t1 == 0u;
	io_write8(object + 0x32u, t1 - 1u);
	if (t1 != 1u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	else
		flash_palette_colour(object, p_colour, &carry);
	*p_carry = carry;
}

/* Fills 32 palette entries at a fixed offset with the colour from a lookup table, cycling through four
   colours per frame, and sets the layer priority and background colour on the last one. */
void flash_palette_colour(uint32_t object, uint32_t *p_colour, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint16_t count = 0;
	uint32_t a1 = 0, a4 = 0, colour = 0;
	uint16_t t1 = 0;

	a1 = data_02711c_ADDRESS;
	colour = data_02711c[io_read8(object + 0x33u)];
	a4 = PALETTE_RAM + 0xC00u;
	count = 0x1Fu;
	do
	{
		io_write32(a4, colour);
		a4 += 4u;
		io_write32(a4, colour);
		a4 += 4u;
		io_write32(a4, colour);
		a4 += 4u;
		io_write32(a4, colour);
		a4 += 4u;
		io_write32(a4, colour);
		a4 += 4u;
		io_write32(a4, colour);
		a4 += 4u;
		io_write32(a4, colour);
		a4 += 4u;
		io_write32(a4, colour);
		t1 = count - 1u;
		count = t1;
		a4 += 4u;
	} while (t1 != 0xFFFFu);
	io_write8(object + 0x33u, io_read8(object + 0x33u) + 1u);
	if (io_read8(object + 0x33u) == 4u)
	{
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x3Fu);
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
		r49 = a1;
		r82 = colour;
		r84 = colour;
	}
	else
	{
		carry = 0u;
		io_write8(object + 0x32u, 2u);
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		r49 = a1;
		r82 = colour;
		r84 = colour;
	}
	*p_colour = colour;
	*p_carry = carry;
}

/* Counts down the train object's flash timer and, when it expires, clears the flash bit, spawns the next
   batch of wave entries, and advances the stage counter. */
void update_train_flash_wave(uint32_t train_object, uint32_t *p_wave_state, uint32_t *p_object_count, uint32_t *p_palette_offset, uint32_t *p_result, uint32_t *p_palette_address)
{
	uint32_t wave_state = *p_wave_state;
	uint32_t carry = 0, extend = 0;
	uint32_t entity = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, table_address = 0;

	flash_object_byte_timer(train_object, p_result, &carry);
	if (carry == 0u)
	{
		io_write8(train_object + 0x16u, io_read8(train_object + 0x16u) & ~4u);
		entity = train_object;
		table_address = child_script_02724c_ADDRESS;
		spawn_wave_from_entity(entity, &ignored, &wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
		entity = train_object;
		table_address = 0x27254u;
		spawn_wave_from_entity(entity, &ignored, &wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
		entity = train_object;
		table_address = 0x2725Cu;
		spawn_wave_from_entity(entity, &ignored, &wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
		entity = train_object;
		table_address = 0x27264u;
		spawn_wave_from_entity(entity, &ignored, &wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
		entity = train_object;
		table_address = 0x2726Cu;
		spawn_wave_from_entity(entity, &ignored, &wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
		entity = train_object;
		table_address = 0x27274u;
		spawn_wave_from_entity(entity, &ignored, &wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
		entity = train_object;
		table_address = 0x2727Cu;
		spawn_wave_from_entity(entity, &ignored, &wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
		entity = train_object;
		table_address = 0x27284u;
		spawn_wave_from_entity(entity, &ignored, &wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
		entity = train_object;
		table_address = 0x2728Cu;
		spawn_wave_from_entity(entity, &ignored, &wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
		entity = train_object;
		table_address = 0x27294u;
		spawn_wave_from_entity(entity, &ignored, &wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
		entity = train_object;
		table_address = 0x2729Cu;
		spawn_wave_from_entity(entity, &ignored, &wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
		entity = train_object;
		table_address = 0x272A4u;
		spawn_wave_from_entity(entity, &ignored, &wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
		entity = train_object;
		table_address = 0x272ACu;
		spawn_wave_from_entity(entity, &ignored, &wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
		entity = train_object;
		table_address = 0x272B4u;
		spawn_wave_from_entity(entity, &ignored, &wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
		entity = train_object;
		table_address = 0x272BCu;
		spawn_wave_from_entity(entity, &ignored, &wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
		entity = train_object;
		table_address = 0x272C4u;
		spawn_wave_from_entity(entity, &ignored, &wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
		entity = train_object;
		table_address = 0x272CCu;
		spawn_wave_from_entity(entity, &ignored, &wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
		entity = train_object;
		table_address = 0x272D4u;
		spawn_wave_from_entity(entity, &ignored, &wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
		entity = train_object;
		table_address = 0x272DCu;
		spawn_wave_from_entity(entity, &ignored, &wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, p_palette_address, &table_address, &extend);
		io_write16(train_object + 0x32u, 0x90u);
		io_write8(train_object + 0x31u, io_read8(train_object + 0x31u) + 1u);
	}
	*p_wave_state = (*p_wave_state & 0xFFFF0000u) | (wave_state & 0xFFFFu);
}

/* Decrements the train car's countdown and when it reaches one, decompresses palette records and
   increments the timer. */
void load_train_palette_data(uint32_t train_car, uint32_t *p_count, uint32_t *p_palette_offset, uint32_t *p_result, uint32_t *p_palette_ram_address)
{
	uint32_t count = *p_count;
	uint32_t palette_offset = *p_palette_offset;
	uint16_t result = (uint16_t)*p_result;
	uint32_t d6 = 0, source = 0;
	uint16_t t1 = 0;

	t1 = io_read16(train_car + 0x32u);
	io_write16(train_car + 0x32u, t1 - 1u);
	if (t1 != 1u)
		return;
	source = fade_06f1c2_ADDRESS;
	decompress_palette_records(source, &count, &palette_offset, &d6, p_palette_ram_address);
	io_write8(train_car + 0x31u, io_read8(train_car + 0x31u) + 1u);
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
	*p_palette_offset = (*p_palette_offset & 0xFFFF0000u) | (palette_offset & 0xFFFFu);
	*p_result = (*p_result & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Flushes pending sprite RAM words; when the buffer is fully written it clears the enemy slot table at
   the given base address. */
void flush_sprites_and_clear_enemies(uint32_t table_base, uint32_t *p_packed_count, uint32_t *p_packed_nybbles, uint32_t *p_next_write_ptr)
{
	uint32_t packed_count = *p_packed_count;
	uint32_t packed_nybbles = *p_packed_nybbles;
	uint32_t carry = 0;

	update_sprite_ram_words(&packed_count, &packed_nybbles, p_next_write_ptr, &carry);
	if (carry)
		clear_enemy_slot_table(table_base);
	*p_packed_count = (*p_packed_count & 0xFFFF0000u) | (packed_count & 0xFFFFu);
	*p_packed_nybbles = (*p_packed_nybbles & 0xFFFF0000u) | (packed_nybbles & 0xFFFFu);
}

/* Runs the train part's state machine, dispatching to init, tick, or group setup based on the state. */
void run_train_part_state(uint16_t state, uint32_t train_object, uint32_t *p_object_count, uint32_t *p_spacing, uint32_t *p_offset)
{
	uint32_t spacing = *p_spacing;
	uint32_t offset = *p_offset;

	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		init_train_part_object(train_object, p_object_count, &spacing, &offset);
		break;
	case 4:
		tick_object_and_clear_if_flagged(train_object);
		break;
	case 8:
		setup_train_car_group(train_object, &spacing, &offset);
		break;
	}
	*p_spacing = (*p_spacing & 0xFFFF0000u) | (spacing & 0xFFFFu);
	*p_offset = (*p_offset & 0xFFFF0000u) | (offset & 0xFFFFu);
}

/* Loads part record data into a train object, sets its sprite and animation properties, advances the
   stage counter, and randomises the spacing between train car groups. */
void init_train_part_object(uint32_t train_object, uint32_t *p_object_count, uint32_t *p_spacing, uint32_t *p_offset)
{
	uint32_t d5 = 0, d6 = 0, data_pointer = 0, ignored = 0;

	data_pointer = part_records_027360_ADDRESS;
	load_object_data_from_table(train_object, p_object_count, &ignored, &data_pointer);
	io_write32(train_object + 0x4Cu, 0x37416u);
	io_write8(train_object + 6u, 0x40u);
	io_write8(train_object + 0x13u, 0x13u);
	io_write16(train_object + 0x78u, 0xFFC0u);
	io_write8(train_object + 0x31u, io_read8(train_object + 0x31u) + 1u);
	randomise_train_group_spacing(train_object, &d5, &d6);
	*p_spacing = (*p_spacing & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_offset = (*p_offset & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Randomises the spacing between train car groups and stores the result on the train car. */
void randomise_train_group_spacing(uint32_t train_car, uint32_t *p_spacing, uint32_t *p_offset)
{
	uint16_t d6 = 0;
	uint32_t d7 = 0, spacing = 0;

	r82 = 0x30u;
	d7 = 0x58u;
	d6 = 0x30u;
	randomise_group_spacing(d6, &spacing, &d7);
	io_write8(train_car + 0x74u, d7);
	*p_spacing = (*p_spacing & 0xFFFF0000u) | (spacing & 0xFFFFu);
	*p_offset = (*p_offset & 0xFFFF0000u) | d6;
}

/* Counts down the object's timer byte, clears a flag bit and increments the layer priority on expiry,
   then clears the enemy slot table if a global flag is set. */
void tick_object_and_clear_if_flagged(uint32_t object)
{
	uint32_t a1 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x74u);
	io_write8(object + 0x74u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	}
	a1 = unk_106158;
	r49 = a1;
	if (mem_read8(a1 + 0x40u) != 0u)
		clear_enemy_slot_table(object);
}

/* Decrements the car's timer and randomises the group spacing when its flag is set, then clears the
   enemy slot table if the boss is not yet active. */
void setup_train_car_group(uint32_t train_car, uint32_t *p_spacing, uint32_t *p_offset)
{
	uint32_t spacing = *p_spacing;
	uint32_t offset = *p_offset;
	uint32_t a1 = 0;

	if ((io_read8(train_car + 0x16u) & 4u) != 0u)
	{
		io_write8(train_car + 0x31u, io_read8(train_car + 0x31u) - 1u);
		randomise_train_group_spacing(train_car, &spacing, &offset);
	}
	a1 = unk_106158;
	r49 = a1;
	if (mem_read8(a1 + 0x40u) != 0u)
		clear_enemy_slot_table(train_car);
	*p_spacing = (*p_spacing & 0xFFFF0000u) | (spacing & 0xFFFFu);
	*p_offset = (*p_offset & 0xFFFF0000u) | (offset & 0xFFFFu);
}

/* Runs the train car's state machine, dispatching to setup, tick, or respawn based on the state. */
void run_train_car_state(uint16_t state, uint32_t train_car, uint32_t *p_object, uint32_t *p_spacing, uint32_t *p_offset)
{
	uint32_t spacing = *p_spacing;
	uint32_t offset = *p_offset;

	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		setup_train_car_object(train_car, p_object, &spacing, &offset);
		break;
	case 4:
		tick_boss_part_timer(train_car);
		break;
	case 8:
		respawn_train_car(train_car, &spacing, &offset);
		break;
	}
	*p_spacing = (*p_spacing & 0xFFFF0000u) | (spacing & 0xFFFFu);
	*p_offset = (*p_offset & 0xFFFF0000u) | (offset & 0xFFFFu);
}

/* Spawns a train object for type zero or initialises the boss for type four. */
uint32_t spawn_train_dispatch_object(uint32_t result, uint16_t type, uint32_t object)
{
	switch ((uint32_t)(int16_t)type)
	{
	case 0:
		return spawn_train_object(object);
	case 4:
		init_boss_object(object);
		return result;
	}
	unreachable();
}

/* Spawns an explosion effect for type zero or initialises the boss for type four. */
uint32_t spawn_explosion_dispatch_object(uint32_t result, uint16_t type, uint32_t object)
{
	switch ((uint32_t)(int16_t)type)
	{
	case 0:
		return spawn_explosion_effect(object);
	case 4:
		init_boss_object(object);
		return result;
	}
	unreachable();
}

/* Spawns a dust puff effect for type zero or initialises the boss for type four. */
uint32_t spawn_dust_dispatch_object(uint32_t result, uint16_t type, uint32_t object)
{
	switch ((uint32_t)(int16_t)type)
	{
	case 0:
		return spawn_dust_puff_effect(object);
	case 4:
		init_boss_object(object);
		return result;
	}
	unreachable();
}

/* Spawns a smoke puff effect for type zero or initialises the boss for type four. */
uint32_t spawn_smoke_dispatch_object(uint32_t result, uint16_t type, uint32_t object)
{
	switch ((uint32_t)(int16_t)type)
	{
	case 0:
		return spawn_smoke_puff_effect(object);
	case 4:
		init_boss_object(object);
		return result;
	}
	unreachable();
}

/* Spawns a small spark effect for type zero or initialises the boss for type four. */
uint32_t spawn_spark_dispatch_object(uint32_t result, uint16_t type, uint32_t object)
{
	switch ((uint32_t)(int16_t)type)
	{
	case 0:
		return spawn_small_spark_effect(object);
	case 4:
		init_boss_object(object);
		return result;
	}
	unreachable();
}

/* Spawns an alternate explosion effect or initialises the boss object depending on the phase. */
uint32_t boss_part_spawn_or_init(uint32_t saved_value, uint16_t state, uint32_t object)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		return spawn_explosion_effect_alt(object);
	case 4:
		init_boss_object(object);
		return saved_value;
	}
	unreachable();
}

/* Spawns a small smoke effect or initialises the boss object depending on the phase. */
uint32_t boss_part_smoke_or_init(uint32_t saved_value, uint16_t state, uint32_t object)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		return spawn_small_smoke_effect(object);
	case 4:
		init_boss_object(object);
		return saved_value;
	}
	unreachable();
}

/* Spawns a boss part at the screen origin or initialises the boss object depending on the phase. */
uint32_t boss_part_origin_or_init(uint32_t saved_value, uint16_t state, uint32_t object)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		return spawn_boss_at_origin(object);
	case 4:
		init_boss_object(object);
		return saved_value;
	}
	unreachable();
}

/* Randomises train group spacing, loads the train car object from the table facing left, and stores the
   spacing and offset. */
void setup_train_car_object(uint32_t train_car, uint32_t *p_object, uint32_t *p_spacing, uint32_t *p_offset)
{
	uint8_t direction = 0;
	uint16_t x_position = 0, y_position = 0;
	uint32_t d5 = 0, d6 = 0;

	randomise_train_group_spacing(train_car, &d5, &d6);
	direction = 0x19u;
	r67 = 0xFFC0u;
	r70 = 0u;
	x_position = 0xFFC0u;
	y_position = 0u;
	*p_object = load_object_from_table(direction, x_position, y_position, train_car);
	*p_spacing = (*p_spacing & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_offset = (*p_offset & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Sets the train car's direction, speed, and position, then loads its object data from the ROM table. */
uint32_t spawn_train_object(uint32_t train_car)
{
	uint8_t direction = 0;
	uint16_t x_position = 0, y_position = 0;

	direction = 0x14u;
	r67 = 0xFF80u;
	r70 = 0x20u;
	io_write8(train_car + 0xFu, 0x20u);
	x_position = 0xFF80u;
	y_position = 0x20u;
	return load_object_from_table(direction, x_position, y_position, train_car);
}

/* Sets the object's layer priority and loads the explosion effect from the object table. */
uint32_t spawn_explosion_effect(uint32_t object)
{
	uint8_t direction = 0;
	uint16_t x_position = 0, y_position = 0;

	direction = 0x15u;
	r67 = 0xFF80u;
	io_write8(object + 0xFu, 0x20u);
	r70 = palettes_00ffd0_ADDRESS;
	x_position = 0xFF80u;
	y_position = 0xFFD0u;
	return load_object_from_table(direction, x_position, y_position, object);
}

/* Sets the object's layer priority and loads a dust puff effect from the object table. */
uint32_t spawn_dust_puff_effect(uint32_t object)
{
	uint8_t direction = 0;
	uint16_t x_position = 0, y_position = 0;

	direction = 0x16u;
	r67 = 0xFF80u;
	r70 = 0u;
	io_write8(object + 0xFu, 0x20u);
	x_position = 0xFF80u;
	y_position = 0u;
	return load_object_from_table(direction, x_position, y_position, object);
}

/* Sets the object's layer priority and loads a smoke puff effect from the object table. */
uint32_t spawn_smoke_puff_effect(uint32_t object)
{
	uint8_t direction = 0;
	uint16_t x_position = 0, y_position = 0;

	direction = 0x17u;
	r67 = 0xFF80u;
	r70 = 0xFF80u;
	io_write8(object + 0xFu, 0x20u);
	x_position = 0xFF80u;
	y_position = 0xFF80u;
	return load_object_from_table(direction, x_position, y_position, object);
}

/* Sets the object's layer priority and loads a small spark effect from the object table. */
uint32_t spawn_small_spark_effect(uint32_t object)
{
	uint8_t direction = 0;
	uint16_t x_position = 0, y_position = 0;

	direction = 0x18u;
	r67 = 0xFF80u;
	r70 = 0x80u;
	io_write8(object + 0xFu, 0x20u);
	x_position = 0xFF80u;
	y_position = 0x80u;
	return load_object_from_table(direction, x_position, y_position, object);
}

/* Sets the object's layer priority and loads an alternate explosion effect from the object table. */
uint32_t spawn_explosion_effect_alt(uint32_t object)
{
	uint8_t direction = 0;
	uint16_t x_position = 0, y_position = 0;

	direction = 0x15u;
	r67 = 0xFF80u;
	r70 = 0u;
	io_write8(object + 0xFu, 0x28u);
	x_position = 0xFF80u;
	y_position = 0u;
	return load_object_from_table(direction, x_position, y_position, object);
}

/* Sets the object's layer priority and loads a small smoke effect from the object table. */
uint32_t spawn_small_smoke_effect(uint32_t object)
{
	uint8_t direction = 0;
	uint16_t x_position = 0, y_position = 0;

	direction = 0x17u;
	r67 = 0xFF80u;
	r70 = 0x20u;
	io_write8(object + 0xFu, 0x10u);
	x_position = 0xFF80u;
	y_position = 0x20u;
	return load_object_from_table(direction, x_position, y_position, object);
}

/* Sets the object's byte at 0xF to 0x18 and loads its data from the table at the far left of the screen
   to spawn a boss part. */
uint32_t spawn_boss_at_origin(uint32_t object)
{
	uint8_t direction = 0;
	uint16_t x_position = 0, y_position = 0;

	direction = 0x14u;
	r67 = 0xFF80u;
	r70 = 0u;
	io_write8(object + 0xFu, 0x18u);
	x_position = 0xFF80u;
	y_position = 0u;
	return load_object_from_table(direction, x_position, y_position, object);
}

/* Loads object data from the ROM table into the object's work RAM, then sets its direction, position,
   and layer priority. */
uint32_t load_object_from_table(uint8_t direction, uint16_t x_position, uint16_t y_position, uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	data_pointer = part_records_027360_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write32(object + 0x4Cu, 0x37416u);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0x13u, direction);
	io_write16(object + 0x78u, x_position);
	io_write16(object + 0x7Cu, y_position);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Decrements the boss part's countdown timer, and when it expires clears a flag bit and advances the
   sub-state before reinitialising the boss. */
void tick_boss_part_timer(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x74u);
	io_write8(object + 0x74u, t1 - 1u);
	if (t1 != 1u)
	{
		init_boss_object(object);
		return;
	}
	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	init_boss_object(object);
}

/* Decrements the respawn timer when the train car is already active, randomises spacing, and
   reinitialises the boss object. */
void respawn_train_car(uint32_t train_car, uint32_t *p_spacing, uint32_t *p_offset)
{
	uint32_t spacing = *p_spacing;
	uint32_t offset = *p_offset;

	if ((io_read8(train_car + 0x16u) & 4u) == 0u)
		init_boss_object(train_car);
	else
	{
		io_write8(train_car + 0x31u, io_read8(train_car + 0x31u) - 1u);
		randomise_train_group_spacing(train_car, &spacing, &offset);
		init_boss_object(train_car);
	}
	*p_spacing = (*p_spacing & 0xFFFF0000u) | (spacing & 0xFFFFu);
	*p_offset = (*p_offset & 0xFFFF0000u) | (offset & 0xFFFFu);
}

/* Checks the boss slot flag and clears the enemy slot table if the boss is not yet active. */
void init_boss_object(uint32_t table_base)
{
	uint32_t a1 = 0;

	a1 = unk_106158;
	r49 = a1;
	if (mem_read8(a1 + 2u) == 0u)
		clear_enemy_slot_table(table_base);
}

/* Runs the upward-moving boss part's state machine, spawning it, ticking its timer, or updating its
   phase. */
void run_boss_part_up_state(uint16_t state, uint32_t boss_part, uint32_t *p_result, uint32_t *p_x_position, uint32_t *p_x_speed)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		*p_result = spawn_boss_part_upward(boss_part);
		return;
	case 4:
		update_boss_part_timer(boss_part);
		return;
	case 8:
		update_boss_part_phase(boss_part, p_result, p_x_position, p_x_speed);
		return;
	}
}

/* Runs the downward-moving boss part's state machine, spawning it, ticking its timer, or updating its
   phase. */
void run_boss_part_down_state(uint16_t state, uint32_t boss_part, uint32_t *p_result, uint32_t *p_x_position, uint32_t *p_x_speed)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		*p_result = spawn_boss_part_downward(boss_part);
		return;
	case 4:
		update_boss_part_timer(boss_part);
		return;
	case 8:
		update_boss_part_phase(boss_part, p_result, p_x_position, p_x_speed);
		return;
	}
}

/* Sets the boss part's speed and behaviour fields for upward movement and spawns it. */
uint32_t spawn_boss_part_upward(uint32_t object)
{
	io_write16(object + 0x50u, 0x120u);
	io_write8(object + 0x34u, 0x1Au);
	io_write8(object + 0x33u, 1u);
	return spawn_boss_part(object);
}

/* Sets the boss part's speed and behaviour fields for downward movement and spawns it. */
uint32_t spawn_boss_part_downward(uint32_t object)
{
	io_write16(object + 0x50u, 0x120u);
	io_write8(object + 0x34u, 6u);
	io_write8(object + 0x33u, 0u);
	return spawn_boss_part(object);
}
