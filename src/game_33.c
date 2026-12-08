/**
 *    Name:        game_33.c
 *    Description: the game's functions, part 33 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Resets the stage object tables, plays a sound and a wave cue, and advances the stage sequence counter. */
void play_stage_start_cue(void)
{
	uint8_t sound_byte = 0;
	uint16_t sound_number = 0;

	unk_106157 = 0x10u;
	unk_106185 = 0u;
	unk_10615C = object_frames_06afc0_ADDRESS;
	sound_byte = 0x94u;
	queue_or_play_sound(sound_byte, 0u);
	sound_number = 0u;
	play_wave_sound(sound_number);
	unk_10400B++;
}

/* Appends a wave command value to the sound buffer when the wave buffer is empty, and increments a
   related counter. */
void append_wave_stop_command(void)
{
	uint16_t value = 0;

	if (unk_1060AC == 0u)
	{
		unk_104136++;
		value = 6u;
		advance_wave_buffer(value);
		unk_10400B++;
	}
}

/* Clears the frame transition flag and increments the frame counter when no transition is active. */
void clear_frame_transition_flag(void)
{
	if (unk_104136 == 0u)
	{
		unk_105800 = 0u;
		unk_10400B++;
	}
}

/* Advances the palette wave index, copying the next palette record, and queues new wave data when the
   record wraps around. */
void advance_palette_wave(void)
{
	uint32_t carry = 0;
	uint16_t wave_value = 0;
	uint32_t palette_record_index = 0;

	palette_record_index = unk_106157;
	copy_next_palette_record(&palette_record_index, &carry);
	if (carry == 0u)
	{
		wave_value = unk_106157;
		queue_or_wave_data(wave_value);
		unk_10400B++;
	}
}

/* Plays a wave sound effect when the wave is not busy and advances the wave step counter. */
void play_wave_sound_command(void)
{
	uint16_t sound_number = 0;

	if (unk_1060AC == 0u)
	{
		sound_number = 0x81u;
		play_wave_sound(sound_number);
		unk_10400B++;
	}
}

/* Decodes palette entries from the fade table when the wave is not busy and advances the wave step
   counter. */
void apply_wave_fade_palette(void)
{
	uint32_t entry_list = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	if (unk_1060AC == 0u)
	{
		entry_list = fade_06f27e_ADDRESS;
		decode_palette_entries(entry_list, &ignored, &ignored_2, &ignored_3, &ignored_4);
		unk_10400B++;
	}
}

/* Copies sprite RAM words into video RAM and, when all are flushed, builds the palette lookup table and
   starts the colour cycle countdown. */
void flush_wave_sprite_ram(void)
{
	uint32_t carry = 0;
	uint32_t entry_list = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	update_sprite_ram_words(&ignored, &ignored_2, &ignored_3, &carry);
	if (carry)
	{
		entry_list = colour_cycles_010f7a_ADDRESS;
		build_palette_lookup_table(entry_list);
		unk_10400A = 0xB0u;
		unk_10400B++;
	}
}

/* Processes the display list, and when the colour cycle countdown expires, removes the palette lookup
   entry, plays a sound, and advances the wave step. */
void finish_wave_colour_cycle(void)
{
	uint16_t sound_number = 0;
	uint32_t entry_list = 0;
	uint8_t t1 = 0;

	process_display_list(0u);
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 != 1u)
		return;
	entry_list = colour_cycles_010f7a_ADDRESS;
	remove_palette_lookup_entry(entry_list);
	unk_106157++;
	sound_number = 0u;
	play_wave_sound(sound_number);
	unk_10400B++;
}

/* Builds the palette lookup table from the colour cycle table when the wave is not busy, then starts the
   command list countdown. */
void start_wave_colour_cycle(void)
{
	uint32_t entry_list = 0;

	if (unk_1060AC == 0u)
	{
		entry_list = colour_cycles_011074_ADDRESS;
		build_palette_lookup_table(entry_list);
		unk_10400C = 1u;
		unk_10400D = 0x42u;
		unk_10400B++;
	}
}

/* Processes the display list and decrements a 16-bit countdown, incrementing a line counter when it
   reaches one. */
void advance_display_list_countdown(void)
{
	uint16_t t1 = 0;
	uint32_t unk_10400C_halfword = 0;

	process_display_list(0u);
	t1 = (((uint32_t)unk_10400C << 8u) | unk_10400D);
	unk_10400C_halfword = t1 - 1u;
	unk_10400C = (uint8_t)(unk_10400C_halfword >> 8u);
	unk_10400D = (uint8_t)unk_10400C_halfword;
	if (t1 == 1u)
		unk_10400B++;
}

/* Processes the display list, advances scroll offsets, and starts a new text line from the appropriate
   table once the scroll reaches a threshold. */
void update_text_scroll_position(void)
{
	uint32_t text_command = 0;

	process_display_list(0u);
	unk_1040F8 += (uint32_t)(int16_t)unk_106114 << 8;
	unk_104100 += (uint32_t)(int16_t)unk_106116 << 8;
	unk_10612E += unk_1061A0;
	unk_106130 += unk_1061A0;
	if ((int16_t)(uint16_t)(unk_1040F8 >> 16u) < (int16_t)unk_10611A)
		return;
	io_write16(SPRITES_180078, 0xFFFCu);
	io_write16(SPRITES_1800F8, 0xFFFCu);
	io_write16(SPRITES_180178, 0xFFFCu);
	text_command = data_06ad78_ADDRESS;
	if (unk_104160 != 0u)
		text_command = data_06ad26_ADDRESS;
	start_text_display(text_command);
}

/* Processes the display list, decrements the wave display counter, and on the first tick copies the text
   string table and decodes the palette entries for the wave text. */
void advance_wave_text_display(void)
{
	uint32_t entry_list = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, source_table = 0;
	uint8_t t1 = 0;

	process_display_list(0u);
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		source_table = mem_read32(unk_106158);
		copy_text_string_table(source_table);
		entry_list = fade_06f294_ADDRESS;
		decode_palette_entries(entry_list, &ignored, &ignored_2, &ignored_3, &ignored_4);
		unk_10400B++;
	}
}

/* Processes the display list, flushes sprite RAM, and when a pending update completes, loads a new line
   offset and increments the line counter. */
void flush_sprite_text_and_advance(void)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	process_display_list(0u);
	update_sprite_ram_words(&ignored, &ignored_2, &ignored_3, &carry);
	if (carry)
	{
		unk_106185 = 1u;
		unk_10400A = (uint8_t)mem_read16(unk_106158 + 4u);
		unk_10400B++;
	}
}

/* Copies a text string table from source to destination, converting each pair of ASCII-encoded bytes
   into a single byte, stopping at the 0x3F terminator. */
void copy_text_string_table(uint32_t source_table)
{
	uint8_t d6 = 0, d7 = 0;
	uint32_t a4 = 0;

	for (;;)
	{
		a4 = mem_read32(source_table);
		source_table += 4u;
		d7 = mem_read8(source_table);
		source_table++;
		for (;;)
		{
			d6 = mem_read8(source_table);
			source_table++;
			if (d6 == 0x3Fu)
				return;
			if (d6 == 0x2Fu)
				break;
			mem_write8(a4, d7);
			a4++;
			mem_write8(a4, d6 - 0x30u);
			a4++;
		}
	}
}

/* Reads a source record and expands it into a destination buffer, writing each character followed by a
   spacing byte, stopping at a terminator. */
void build_text_line(uint32_t source_data)
{
	uint8_t d6 = 0, d7 = 0;
	uint32_t a4 = 0;

	for (;;)
	{
		a4 = mem_read32(source_data);
		source_data += 4u;
		d7 = mem_read8(source_data);
		source_data++;
		for (;;)
		{
			d6 = mem_read8(source_data);
			source_data++;
			if (d6 == 0x3Fu)
				return;
			if (d6 == 0x2Fu)
				break;
			mem_write8(a4, d7);
			a4++;
			mem_write8(a4, 0x10u);
			a4++;
		}
	}
}

/* Processes the display list, decrements the wave display counter, and on the first tick decodes the
   second wave's palette entries. */
void advance_wave_palette_display(void)
{
	uint32_t entry_list = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t t1 = 0;

	process_display_list(0u);
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		entry_list = fade_06f2aa_ADDRESS;
		decode_palette_entries(entry_list, &ignored, &ignored_2, &ignored_3, &ignored_4);
		unk_10400B++;
	}
}

/* Processes the display list, flushes sprite RAM, and when a pending update completes, builds the next
   text line from a source record and starts its display. */
void build_and_display_next_text_line(void)
{
	uint32_t carry = 0;
	uint32_t a1 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, source_data = 0;

	process_display_list(0u);
	update_sprite_ram_words(&ignored, &ignored_2, &ignored_3, &carry);
	if (carry == 0u)
		return;
	a1 = unk_106158;
	source_data = mem_read32(a1);
	a1 += 6u;
	build_text_line(source_data);
	start_text_display(a1);
}

/* Reads a text command word; if it is the end marker it signals completion, otherwise stores the
   character count and advances the data pointer. */
void start_text_display(uint32_t text_command)
{
	uint16_t d0 = 0;

	d0 = mem_read16(text_command);
	text_command += 2u;
	if (d0 == 0xFFFFu)
	{
		unk_10400B++;
		unk_10400A = 0x30u;
		return;
	}
	unk_10400A = (uint8_t)d0;
	unk_106158 = text_command;
	unk_10400B = 0xFu;
}

/* Processes the display list, decrements the wave display counter, and on the first tick removes palette
   lookup entries, increments the wave counter, and plays sound zero. */
void advance_wave_fade_display(void)
{
	uint16_t sound_number = 0;
	uint32_t entry_list = 0;
	uint8_t t1 = 0;

	process_display_list(0u);
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 != 1u)
		return;
	entry_list = colour_cycles_011074_ADDRESS;
	remove_palette_lookup_entry(entry_list);
	unk_106157++;
	sound_number = 0u;
	play_wave_sound(sound_number);
	unk_10400B++;
}

/* When the wave display is not yet active, clears the text rows, sets all scroll speeds, builds the
   palette lookup table, and initialises the wave display counter. */
void init_wave_display(void)
{
	uint32_t display_base = 0, entry_list = 0;

	if (unk_1060AC == 0u)
	{
		display_base = SPRITE_RAM + 0x180u;
		clear_text_rows(display_base);
		set_all_scroll_speeds();
		entry_list = colour_cycles_011086_ADDRESS;
		build_palette_lookup_table(entry_list);
		unk_10400A = 0x32u;
		unk_10400B++;
	}
}

/* Writes a fixed value to two consecutive sixteen-bit positions spaced apart, clearing two rows of the
   text display. */
void clear_text_rows(uint32_t display_base)
{
	uint16_t count = 0, d1 = 0;
	uint16_t t1 = 0;

	d1 = 0xD0u;
	count = 2u;
	do
	{
		io_write16(display_base + 0x7Cu, d1);
		display_base += 0x80u;
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
}

/* Processes the display list, sets scroll speeds and enemy facing, then loads the next stage object
   batch and resets the wave countdown when it expires. */
void run_stage_wave_handler(void)
{
	uint32_t display_base = 0, enemy = 0, ignored = 0, ignored_3 = 0, object_ram_base = 0, object_table = 0;
	uint8_t t1 = 0;

	process_display_list(0u);
	set_all_scroll_speeds();
	enemy = 0x180000u;
	set_enemy_facing_state(enemy);
	enemy = SPRITE_RAM + 0x180u;
	set_enemy_facing_state(enemy);
	enemy = SPRITE_RAM + 0x300u;
	set_enemy_facing_state(enemy);
	enemy = SPRITES_180480;
	set_enemy_facing_state(enemy);
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		object_table = object_list_069dc0_ADDRESS;
		object_ram_base = SPRITE_RAM + 0x300u;
		r52 = SPRITE_RAM + 0x300u;
		r82 = 7u;
		load_stage_object_batch(object_table, object_ram_base, &ignored, &ignored_3);
		display_base = SPRITE_RAM + 0x300u;
		clear_text_rows(display_base);
		set_all_scroll_speeds();
		unk_10400B++;
		unk_10400A = 0x1Fu;
	}
}

/* Processes the display list, sets scroll speeds and enemy facing for sprite rows, then when the
   countdown expires loads a new object batch and clears the text rows. */
void tick_wave_scroll_sequence(void)
{
	uint32_t display_base = 0, enemy = 0, ignored = 0, ignored_3 = 0, object_table = 0;
	uint8_t t1 = 0;

	process_display_list(0u);
	set_all_scroll_speeds();
	enemy = 0x180000u;
	set_enemy_facing_state(enemy);
	enemy = SPRITE_RAM + 0x180u;
	set_enemy_facing_state(enemy);
	enemy = SPRITE_RAM + 0x300u;
	set_enemy_facing_state(enemy);
	enemy = SPRITES_180480;
	set_enemy_facing_state(enemy);
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		object_table = object_list_069d8c_ADDRESS;
		load_stage_object_batch_setup(object_table, &ignored, &ignored_3);
		display_base = 0x180000u;
		clear_text_rows(display_base);
		set_all_scroll_speeds();
		unk_10400B++;
		unk_10400A = 0x23u;
	}
}

/* Processes the display list, sets scroll speeds and enemy facing, then loads the next stage object
   batch and resets the wave countdown when it expires. */
void run_stage_wave_handler_alt(void)
{
	uint32_t display_base = 0, enemy = 0, ignored = 0, ignored_3 = 0, object_ram_base = 0, object_table = 0;
	uint8_t t1 = 0;

	process_display_list(0u);
	set_all_scroll_speeds();
	enemy = 0x180000u;
	set_enemy_facing_state(enemy);
	enemy = SPRITE_RAM + 0x180u;
	set_enemy_facing_state(enemy);
	enemy = SPRITE_RAM + 0x300u;
	set_enemy_facing_state(enemy);
	enemy = SPRITES_180480;
	set_enemy_facing_state(enemy);
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
	{
		object_table = object_list_069dda_ADDRESS;
		object_ram_base = SPRITES_180480;
		r52 = SPRITES_180480;
		r82 = 0xAu;
		load_stage_object_batch(object_table, object_ram_base, &ignored, &ignored_3);
		display_base = SPRITES_180480;
		clear_text_rows(display_base);
		set_all_scroll_speeds();
		unk_10400B++;
		unk_10400A = 0x3Cu;
	}
}

/* Processes the display list and updates sprites, then when the countdown expires and a sprite slot is
   clear, clears sprite RAM and loads a new object batch. */
void tick_wave_wait_clear(void)
{
	uint32_t enemy = 0, ignored = 0, ignored_3 = 0, object_table = 0;
	uint8_t t1 = 0;

	process_display_list(0u);
	set_all_scroll_speeds();
	enemy = 0x180000u;
	set_enemy_facing_state(enemy);
	enemy = SPRITE_RAM + 0x180u;
	set_enemy_facing_state(enemy);
	enemy = SPRITE_RAM + 0x300u;
	set_enemy_facing_state(enemy);
	enemy = SPRITES_180480;
	set_enemy_facing_state(enemy);
	if (io_read8(SPRITES_180480) == 0u)
	{
		t1 = unk_10400A;
		unk_10400A = t1 - 1u;
		if (t1 == 1u)
		{
			clear_all_sprite_ram();
			object_table = object_list_069df4_ADDRESS;
			load_stage_object_batch_setup(object_table, &ignored, &ignored_3);
			io_write8(SPRITES_18000F, 4u);
			io_write16(SPRITES_180072, 0x400u);
			unk_10400A = 0xFFu;
			unk_10400B++;
		}
	}
}

/* Sets scroll speeds for all four scroll layers by computing speed from a table lookup and writing the
   result into each layer's scroll object. */
void set_all_scroll_speeds(void)
{
	uint32_t scroll_object = 0;

	scroll_object = 0x180000u;
	set_scroll_speed(scroll_object);
	scroll_object = SPRITE_RAM + 0x180u;
	set_scroll_speed(scroll_object);
	scroll_object = SPRITE_RAM + 0x300u;
	set_scroll_speed(scroll_object);
	r49 = SPRITES_180480;
	scroll_object = SPRITES_180480;
	set_scroll_speed(scroll_object);
}

/* Computes a scroll speed from a table lookup and a stored offset, then writes the resulting speed
   values into the scroll object's fields. */
void set_scroll_speed(uint32_t scroll_object)
{
	uint8_t d1 = 0;
	uint16_t d5 = 0;
	uint32_t d1_2 = 0, d4 = 0;
	uint16_t t1 = 0;

	if (io_read8(scroll_object) == 0u)
		return;
	t1 = io_read16(scroll_object + 0x54u);
	d5 = (uint16_t)(t1 - 0x58u);
	if (t1 >= 0x58u)
		d5 = 0u;
	d5 = (uint16_t)(0u - d5);
	r79 = d5;
	if (d5 >= 0x59u)
	{
		d5 = 0x58u;
		r79 = 0x58u;
	}
	r50 = data_05caea_ADDRESS;
	d1 = TABLE8(data_05caea, (uint32_t)(int16_t)d5);
	io_write8(scroll_object + 0xFu, d1);
	io_write8(scroll_object + 0x8Fu, d1);
	io_write8(scroll_object + 0x10Fu, d1);
	d1_2 = ((uint32_t)(int16_t)io_read16(scroll_object + 0x70u) * (int16_t)d5) << 8;
	r67 = d1_2;
	d4 = io_read16(scroll_object + 0x72u);
	d4 = ((d4 << 16) | (d4 >> 16)) + d1_2;
	r76 = d4;
	io_write32(scroll_object + 0x50u, d4);
	io_write32(scroll_object + 0xD0u, d4);
	io_write32(scroll_object + 0x150u, d4);
}

/* Sets the enemy's facing direction based on its state and timer, and clears its animation fields when
   the timer is high enough. */
void set_enemy_facing_state(uint32_t enemy)
{
	uint16_t count = 0;
	uint32_t a2 = 0;
	uint16_t t1 = 0;

	if (io_read8(enemy) == 0u)
		return;
	if (io_read16(enemy + 0x54u) < 0x10u)
	{
		if (io_read16(enemy + 0x54u) < 0x58u)
			return;
		a2 = enemy;
		count = 0x5Fu;
		do
		{
			io_write16(a2 + 2u, 0u);
			io_write16(a2, 0u);
			t1 = count - 1u;
			count = t1;
			a2 += 4u;
		} while (t1 != 0xFFFFu);
		return;
	}
	if (io_read16(enemy + 0x7Cu) < 0x31u)
	{
		io_write16(enemy + 0x7Eu, 0u);
		io_write16(enemy + 0xFEu, 0u);
		io_write16(enemy + 0x17Eu, 0u);
		if (io_read16(enemy + 0x54u) < 0x58u)
			return;
		a2 = enemy;
		count = 0x5Fu;
		do
		{
			io_write16(a2 + 2u, 0u);
			io_write16(a2, 0u);
			t1 = count - 1u;
			count = t1;
			a2 += 4u;
		} while (t1 != 0xFFFFu);
		return;
	}
	if (io_read16(enemy + 0x54u) >= 0x20u)
	{
		io_write16(enemy + 0x7Eu, 0xFFFFu);
		io_write16(enemy + 0xFEu, 0xFFFFu);
		io_write16(enemy + 0x17Eu, 0xFFFFu);
		if (io_read16(enemy + 0x54u) < 0x58u)
			return;
		a2 = enemy;
		count = 0x5Fu;
		do
		{
			io_write16(a2 + 2u, 0u);
			io_write16(a2, 0u);
			t1 = count - 1u;
			count = t1;
			a2 += 4u;
		} while (t1 != 0xFFFFu);
		return;
	}
	io_write16(enemy + 0x7Eu, 0xFFFEu);
	io_write16(enemy + 0xFEu, 0xFFFEu);
	io_write16(enemy + 0x17Eu, 0xFFFEu);
	if (io_read16(enemy + 0x54u) < 0x58u)
		return;
	a2 = enemy;
	count = 0x5Fu;
	do
	{
		io_write16(a2 + 2u, 0u);
		io_write16(a2, 0u);
		t1 = count - 1u;
		count = t1;
		a2 += 4u;
	} while (t1 != 0xFFFFu);
}

/* Processes the display list and updates the wave sprite scroll position each frame; on the final tick
   removes palette lookup entries and increments the wave stage counter. */
void update_wave_sprite_scroll(void)
{
	uint32_t a1 = 0, entry_list = 0;
	uint8_t t1 = 0;

	process_display_list(0u);
	a1 = SPRITE_RAM;
	if (io_read8(SPRITES_18000F) < 0x20u)
	{
		io_write16(a1 + 0x72u, io_read16(a1 + 0x72u) + 0x40u);
		io_write8(a1 + 0xFu, io_read8(a1 + 0x72u));
		return;
	}
	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 != 1u)
		return;
	entry_list = colour_cycles_011086_ADDRESS;
	remove_palette_lookup_entry(entry_list);
	unk_104009++;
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

/* Updates each active camera's position, and when the camera reaches a stage boundary it steps the row
   counter and advances the text layer row. */
void scroll_camera_layer_rows(uint32_t *p_colour_a, uint32_t *p_colour_b, uint32_t *p_row_offset, uint32_t *p_source_table)
{
	uint32_t carry = 0;
	uint16_t count = 0;
	uint32_t a1 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	a1 = unk_1061D8_ADDRESS;
	count = 0x2Du;
	do
	{
		if (mem_read8(a1) != 0u)
		{
			update_camera_position(a1);
			carry = check_camera_x_bounds(a1);
			if (carry == 0u)
				mem_write8(a1, 0u);
			else
			{
				carry = check_camera_y_bounds(a1);
				if (carry == 0u)
					mem_write8(a1, 0u);
				else if ((unk_106104 & 0x80u) == 0u)
				{
					t1 = mem_read8(a1 + 1u);
					mem_write8(a1 + 1u, t1 - 1u);
					if (t1 == 1u)
						advance_text_layer_row(a1, p_colour_a, p_colour_b, p_row_offset, p_source_table);
				}
			}
		}
		a1 += 0xCu;
		t2 = count - 1u;
		count = t2;
	} while (t2 != 0xFFFFu);
	r49 = a1;
}

/* Compares the camera's X position against the stage bounds to decide whether the camera can scroll
   further. */
uint32_t check_camera_x_bounds(uint32_t camera_record)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint16_t d2 = 0;

	d2 = (uint16_t)(mem_read16(camera_record + 2u) - 0x60u);
	if (mem_read8(camera_record) != 1u)
	{
		carry = 0u;
		if ((int16_t)(uint16_t)(unk_104100 >> 16u) < 0)
		{
			carry = 0u;
			if ((int16_t)d2 < 0)
			{
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				r70 = d2 & 0xFF00u;
				return carry;
			}
			carry = d2 < 0x160u;
			r70 = d2 & 0xFF00u;
			return carry;
		}
		if ((uint16_t)(unk_104100 >> 16u) == 0u)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			r70 = d2 & 0xFF00u;
			return carry;
		}
		carry = 0u;
		if ((int16_t)d2 < 0)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
			r70 = d2 & 0xFF00u;
			return carry;
		}
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		r70 = d2 & 0xFF00u;
		return carry;
	}
	carry = 0u;
	if ((int16_t)(uint16_t)(unk_1040F8 >> 16u) >= 0)
	{
		if ((uint16_t)(unk_1040F8 >> 16u) == 0u)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			r70 = d2 & 0xFF00u;
			return carry;
		}
		carry = 0u;
		if ((int16_t)d2 < 0)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
			r70 = d2 & 0xFF00u;
			return carry;
		}
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		r70 = d2 & 0xFF00u;
		return carry;
	}
	carry = 0u;
	if ((int16_t)d2 < 0)
	{
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		r70 = d2 & 0xFF00u;
		return carry;
	}
	carry = d2 < 0x160u;
	r70 = d2 & 0xFF00u;
	return carry;
}

/* Compares the camera's Y position against the stage bounds to decide whether the camera can scroll
   further. */
uint32_t check_camera_y_bounds(uint32_t camera_record)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint16_t d2 = 0;

	d2 = mem_read16(camera_record + 4u);
	if (mem_read8(camera_record) != 1u)
	{
		if ((int16_t)(uint16_t)(unk_104104 >> 16u) >= 0)
		{
			if ((int16_t)d2 >= 0)
			{
				carry = d2 < 0x10u;
				if (d2 >= 0x10u)
				{
					carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
					r70 = d2 & 0xFF00u;
					return carry;
				}
			}
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
			r70 = d2 & 0xFF00u;
			return carry;
		}
		carry = 0u;
		if ((int16_t)d2 < 0)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			r70 = d2 & 0xFF00u;
			return carry;
		}
		carry = d2 < 0xE0u;
		r70 = d2 & 0xFF00u;
		return carry;
	}
	if ((int16_t)(uint16_t)(unk_1040FC >> 16u) >= 0)
	{
		if ((int16_t)d2 < 0)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
			r70 = d2 & 0xFF00u;
			return carry;
		}
		carry = d2 < 0x10u;
		if (d2 < 0x10u)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
			r70 = d2 & 0xFF00u;
			return carry;
		}
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		r70 = d2 & 0xFF00u;
		return carry;
	}
	carry = 0u;
	if ((int16_t)d2 < 0)
	{
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		r70 = d2 & 0xFF00u;
		return carry;
	}
	carry = d2 < 0xE0u;
	r70 = d2 & 0xFF00u;
	return carry;
}

/* Reads the next text-layer row from the source pointer, then copies its metatile block into tile RAM
   and saves the new offsets and colours. */
void advance_text_layer_row(uint32_t layer_state, uint32_t *p_colour_a, uint32_t *p_colour_b, uint32_t *p_row_offset, uint32_t *p_source_table)
{
	uint32_t colour_a = *p_colour_a;
	uint32_t colour_b = *p_colour_b;
	uint32_t row_offset = *p_row_offset;
	uint32_t source_table = *p_source_table;
	uint8_t index = 0;
	uint16_t base_offset = 0;
	uint32_t a4 = 0, a6 = 0, d0 = 0, destination = 0, ignored = 0, ignored_2 = 0, table = 0;
	uint32_t stack_C = 0;

	a6 = mem_read32(layer_state + 8u);
	for (;;)
	{
		colour_a = (colour_a & ~0xFFu) | mem_read8(a6);
		a6++;
		colour_b = (colour_b & ~0xFFu) | mem_read8(a6);
		a6++;
		if ((colour_a & 0x80u) != 0u)
			break;
		if ((colour_a & 0x40u) != 0u)
		{
			a6 = mem_read32(a6);
			continue;
		}
		mem_write8(layer_state + 1u, colour_b);
		if (mem_read8(layer_state) != 1u)
		{
			d0 = TILE_RAM + 0x3000u;
			source_table = unk_10603E;
		}
		else
		{
			d0 = TILE_RAM + 0x2000u;
			source_table = unk_10603A;
		}
		colour_a = (colour_a & ~0xFFFFu) | mem_read16(layer_state + 2u);
		if ((uint16_t)colour_a >= 0x200u)
		{
			mem_write32(layer_state + 8u, a6 + 2u);
			r70 = colour_a & 0xFF00u;
			break;
		}
		colour_b = (colour_b & ~0xFFFFu) | mem_read16(layer_state + 4u);
		colour_b = (colour_b & ~0xFFFFu) | (uint16_t)(colour_b - 0x20u);
		r74 = colour_b;
		if ((uint16_t)colour_b >= 0xE0u)
		{
			mem_write32(layer_state + 8u, a6 + 2u);
			r70 = colour_a & 0xFF00u;
			break;
		}
		if (mem_read16(layer_state + 6u) == 0u)
		{
			stack_C = layer_state;
			base_offset = mem_read16(layer_state + 2u);
			index = (uint8_t)mem_read16(layer_state + 4u);
			row_offset = mem_read8(layer_state);
			row_offset = (uint8_t)(row_offset - 1u) * 0x14u;
			a4 = data_00c3aa_ADDRESS + row_offset;
			destination = DATA32(a4);
			a4 += 4u;
			r50 = DATA32(a4);
			a4 = DATA32(a4 + 4u);
			table = r50;
			calculate_tile_offset(base_offset, index, table, &d0, &destination, &a4);
			layer_state = stack_C;
			mem_write16(layer_state + 6u, a4 - 0x600000u);
		}
		a4 = mem_read16(layer_state + 6u) + 0x600000u;
		stack_C = layer_state;
		colour_b = 2u;
		r74 = 2u;
		r70 = 0u;
		colour_a = 0u;
		r49 = layer_state;
		r52 = a4;
		r67 = 0u;
		copy_metatile_block(d0, (uint16_t)colour_a, (uint8_t)colour_b, a4, source_table, &row_offset, &ignored, &ignored_2, &a6);
		mem_write32(stack_C + 8u, a6);
		break;
	}
	*p_colour_a = colour_a;
	*p_colour_b = colour_b;
	*p_row_offset = row_offset;
	*p_source_table = source_table;
}

/* Moves the camera's X and Y position by the per-frame scroll speed stored in the camera record. */
void update_camera_position(uint32_t camera_record)
{
	if (mem_read8(camera_record) != 1u)
	{
		mem_write16(camera_record + 4u, mem_read16(camera_record + 4u) + unk_104116);
		mem_write16(camera_record + 2u, mem_read16(camera_record + 2u) + (0u - unk_104114));
		return;
	}
	mem_write16(camera_record + 4u, mem_read16(camera_record + 4u) + unk_104112);
	mem_write16(camera_record + 2u, mem_read16(camera_record + 2u) + (0u - unk_104110));
}

/* Unused: Dispatches to the current bonus stage sub-state handler: scene init, map cursor update, or
   delay frame countdown. */
void unreached_05ce9e(void)
{
	switch ((uint32_t)(int8_t)unk_10400B)
	{
	case 0:
		init_bonus_stage_scene();
		return;
	case 1:
		update_map_cursors();
		return;
	case 2:
		tick_delay_frame_counter();
		return;
	}
}

/* Sets up the bonus stage scene: plays a sound, fills the sprite rows, copies the palette, sets the
   layer priorities, clears sprite RAM and initialises the text layers. */
void init_bonus_stage_scene(void)
{
	uint8_t d0 = 0, sound_byte = 0;
	uint16_t count = 0, d1 = 0, x_position = 0;
	uint32_t a1 = 0, a6 = 0, ignored = 0, ignored_3 = 0, ignored_4 = 0, record = 0, source_data = 0, table_pointer = 0;
	uint16_t t1 = 0;

	sound_byte = 0x98u;
	queue_or_play_sound(sound_byte, 0u);
	table_pointer = data_05df9a_ADDRESS;
	fill_sprite_row_normal(table_pointer);
	unk_1061AC = 0x4B0u;
	unk_1041A4 = 0u;
	unk_1041A5 = 1u;
	unk_1041A6 = 2u;
	unk_1041A7 = 3u;
	record = palette_record_00dcce_ADDRESS;
	copy_palette_from_record(record, &ignored, &ignored_3, &ignored_4);
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x25u);
	unk_10400D = 1u;
	unk_10400A = 0u;
	unk_10400C = 0u;
	unk_10400B++;
	d0 = 0u;
	a1 = SPRITE_RAM;
	do
	{
		io_write8(a1 + 1u, d0);
		a1 += 0x80u;
		d0++;
	} while (d0 < 0x80u);
	a6 = 0x180000u;
	source_data = data_05d24c_ADDRESS;
	d1 = 0x94u;
	x_position = 0x68u;
	count = 3u;
	do
	{
		source_data = write_sprite_entry(d1, x_position, source_data, a6);
		d1 += 0x48u;
		a6 += 0x100u;
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	init_text_layer_sprites();
}

/* Decrements a countdown and, when it reaches one, clears the camera scroll flag; otherwise updates the
   two map cursor sprites. */
void update_map_cursors(void)
{
	uint8_t check_match = 0, enabled = 0;
	uint16_t map_index = 0;
	uint32_t compare_byte = 0, current_direction = 0, direction_byte = 0, mask_byte = 0, sprite_ram = 0, transition_flag = 0;
	uint16_t t1 = 0;

	t1 = unk_1061AC;
	unk_1061AC = t1 - 1u;
	if (t1 == 1u)
	{
		clear_camera_scroll_flag();
		return;
	}
	direction_byte = unk_1041A4_ADDRESS;
	current_direction = unk_1041A5_ADDRESS;
	mask_byte = unk_104058_ADDRESS;
	compare_byte = unk_10405C_ADDRESS;
	transition_flag = unk_10400A_ADDRESS;
	sprite_ram = SPRITE_RAM + 0x80u;
	map_index = 0u;
	enabled = unk_104200;
	check_match = unk_104240;
	update_map_cursor_sprite(map_index, check_match, enabled, direction_byte, current_direction, mask_byte, compare_byte, transition_flag, sprite_ram);
	direction_byte = unk_1041A5_ADDRESS;
	current_direction = unk_1041A4_ADDRESS;
	mask_byte = unk_104059_ADDRESS;
	compare_byte = unk_10405D_ADDRESS;
	transition_flag = unk_10400C_ADDRESS;
	sprite_ram = SPRITE_RAM + 0x180u;
	map_index = 1u;
	enabled = unk_104240;
	check_match = unk_104200;
	update_map_cursor_sprite(map_index, check_match, enabled, direction_byte, current_direction, mask_byte, compare_byte, transition_flag, sprite_ram);
}

/* Updates the map cursor sprite, cycling its direction when the joystick input matches, and triggers a
   transition sound and scroll clear when the cursor reaches a new edge. */
void update_map_cursor_sprite(uint16_t map_index, uint8_t check_match, uint8_t enabled, uint32_t direction_byte, uint32_t current_direction, uint32_t mask_byte, uint32_t compare_byte, uint32_t transition_flag, uint32_t sprite_ram)
{
	uint8_t d6 = 0, d7 = 0, sound_byte = 0;
	uint16_t d5 = 0, x_position = 0, y_position = 0;
	uint32_t a2 = 0, source_data = 0;

	if (enabled == 0u)
	{
		noop_camera_placeholder();
		return;
	}
	if (mem_read8(transition_flag) != 0u)
	{
		d5 = mem_read8(direction_byte) & 3u;
		y_position = (uint16_t)(d5 * 0x48u + 0x94u);
		x_position = 0xB4u;
		source_data = data_05d25c_ADDRESS + (uint16_t)((uint32_t)map_index << 4) + (uint16_t)((uint32_t)d5 << 2);
		write_sprite_entry(y_position, x_position, source_data, sprite_ram);
		init_text_layer_sprites();
		return;
	}
	d6 = mem_read8(mask_byte);
	d7 = (mem_read8(compare_byte) ^ d6) & d6;
	if ((d7 & 0x30u) == 0u)
	{
		switch ((uint16_t)((d7 & 3u) << 2))
		{
		case 0:
		case 12:
			noop_camera_placeholder();
			break;
		case 4:
			cycle_direction_backwards(check_match, direction_byte, current_direction);
			break;
		case 8:
			cycle_direction_forwards(check_match, direction_byte, current_direction);
			break;
		}
		d5 = mem_read8(direction_byte) & 3u;
		y_position = (uint16_t)(d5 * 0x48u + 0x94u);
		x_position = 0xB4u;
		source_data = data_05d25c_ADDRESS + (uint16_t)((uint32_t)map_index << 4) + (uint16_t)((uint32_t)d5 << 2);
		write_sprite_entry(y_position, x_position, source_data, sprite_ram);
		init_text_layer_sprites();
		return;
	}
	sound_byte = (uint8_t)data_05d1ec[mem_read8(direction_byte)];
	queue_or_play_sound(sound_byte, sprite_ram);
	a2 = 0x180000u + (int16_t)((uint32_t)mem_read8(direction_byte) << 8);
	io_write8(a2 + 3u, io_read8(a2 + 3u) | 0x80u);
	mem_write8(transition_flag, 1u);
	if (check_match != 0u)
	{
		if ((uint8_t)(unk_10400A + unk_10400C) < 2u)
			return;
		clear_camera_scroll_flag();
		return;
	}
	clear_camera_scroll_flag();
	if (map_index != 0u)
	{
		if (unk_104200 != 0u)
			return;
		unk_1041A4 = (unk_1041A5 + 2u) & 3u;
		return;
	}
	if (unk_104240 != 0u)
		return;
	unk_1041A5 = (unk_1041A4 + 2u) & 3u;
}

/* Sets up the four sprite text layers for scrolling and loads the digit font pattern data from a lookup
   table. */
void init_text_layer_sprites(void)
{
	uint8_t d5 = 0;
	uint16_t d6 = 0;
	uint32_t a1 = 0, a5 = 0, a6 = 0, d0 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0;

	a1 = SPRITE_RAM;
	d5 = 0u;
	do
	{
		if ((io_read8(a1 + 3u) & 0x80u) == 0u || (unk_104176 & 4u) != 0u)
			io_write8(a1, io_read8(a1) | 0x80u);
		else
			io_write8(a1, io_read8(a1) & 0x7Fu);
		if ((unk_104200 == 0u || d5 != unk_1041A4) && (unk_104240 == 0u || d5 != unk_1041A5))
		{
			io_write8(a1 + 0x19u, io_read8(a1 + 0x19u) & 0xE0u);
			io_write8(a1 + 0x19u, io_read8(a1 + 0x19u) | (d5 + 0xCu));
			d6 = 0x80u;
		}
		else
		{
			io_write8(a1 + 0x19u, io_read8(a1 + 0x19u) & 0xE0u);
			io_write8(a1 + 0x19u, io_read8(a1 + 0x19u) | (d5 + 4u));
			d6 = 0x40u;
		}
		io_write16(a1 + 0x10u, d6);
		io_write16(a1 + 0x14u, d6);
		d5++;
		a1 += 0x100u;
	} while (d5 < 4u);
	d0 = (int16_t)unk_1061AC;
	d0 = 0x3Cu == 0u ? d0 : d0 / 0x3Cu;
	if (0x3Cu == 0u)
		halt_forever();
	a6 = TABLE32(data_05dfe2, (uint32_t)(int16_t)(d0 << 2));
	a5 = mem_read32(a6);
	t1 = a5;
	a5++;
	a6 += 4u;
	mem_write8(t1, mem_read8(a6));
	t2 = a5;
	a5++;
	a6++;
	mem_write8(t2, mem_read8(a6));
	t3 = a5;
	a5++;
	a6++;
	mem_write8(t3, mem_read8(a6));
	t4 = a5;
	a5++;
	a6++;
	mem_write8(t4, mem_read8(a6));
	t5 = a5;
	a5++;
	a6++;
	mem_write8(t5, mem_read8(a6));
	t6 = a5;
	a5++;
	a6++;
	mem_write8(t6, mem_read8(a6));
	t7 = a5;
	a5++;
	a6++;
	mem_write8(t7, mem_read8(a6));
	t8 = a5;
	a6++;
	mem_write8(t8, mem_read8(a6));
	a6++;
	a5 += 0x79u;
	mem_write8(a5, mem_read8(a6));
	a6++;
	a5++;
	mem_write8(a5, mem_read8(a6));
	a6++;
	a5++;
	mem_write8(a5, mem_read8(a6));
	a6++;
	a5++;
	mem_write8(a5, mem_read8(a6));
	a6++;
	a5++;
	mem_write8(a5, mem_read8(a6));
	a6++;
	a5++;
	mem_write8(a5, mem_read8(a6));
	a6++;
	a5++;
	mem_write8(a5, mem_read8(a6));
	mem_write8(a5 + 1u, mem_read8(a6 + 1u));
}

/* Writes a single sprite entry into sprite RAM from source data at the given position, setting
   coordinates and colour attributes. */
uint32_t write_sprite_entry(uint16_t y_position, uint16_t x_position, uint32_t source_data, uint32_t sprite_ram)
{
	io_write8(sprite_ram, mem_read8(source_data));
	source_data++;
	io_write8(sprite_ram + 0x19u, mem_read8(source_data));
	source_data++;
	io_write16(sprite_ram + 4u, mem_read16(source_data));
	io_write16(sprite_ram + 0xCu, y_position);
	io_write16(sprite_ram + 8u, x_position);
	io_write16(sprite_ram + 0x10u, 0x40u);
	io_write16(sprite_ram + 0x14u, 0x40u);
	source_data += 2u;
	noop_camera_placeholder();
	return source_data;
}

/* An empty function that does nothing, likely a stub or placeholder for camera behaviour. */
void noop_camera_placeholder(void)
{
}

/* Plays a sound and decrements the direction byte, wrapping from zero to three, then writes a mapped
   direction to the current-direction byte, repeating until it differs or the match check is off. */
void cycle_direction_backwards(uint8_t check_match, uint32_t direction_byte, uint32_t current_direction)
{
	uint8_t sound_byte = 0;
	uint8_t t1 = 0;

	sound_byte = 0x70u;
	queue_or_play_sound(sound_byte, 0u);
	do
	{
		t1 = mem_read8(direction_byte);
		mem_write8(direction_byte, t1 - 1u);
		if (t1 == 0u)
			mem_write8(direction_byte, 3u);
		if (check_match == 0u)
		{
			mem_write8(current_direction, (mem_read8(direction_byte) + 2u) & 3u);
			return;
		}
	} while (mem_read8(current_direction) == mem_read8(direction_byte));
}

/* Plays a sound and increments the direction byte, wrapping from four to zero, then writes a mapped
   direction to the current-direction byte, repeating until it differs or the match check is off. */
void cycle_direction_forwards(uint8_t check_match, uint32_t direction_byte, uint32_t current_direction)
{
	uint8_t sound_byte = 0;

	sound_byte = 0x70u;
	queue_or_play_sound(sound_byte, 0u);
	do
	{
		mem_write8(direction_byte, mem_read8(direction_byte) + 1u);
		if (mem_read8(direction_byte) >= 4u)
			mem_write8(direction_byte, 0u);
		if (check_match == 0u)
		{
			mem_write8(current_direction, (mem_read8(direction_byte) + 2u) & 3u);
			return;
		}
	} while (mem_read8(current_direction) == mem_read8(direction_byte));
}

/* Resets the camera scroll direction flag to zero. */
void clear_camera_scroll_flag(void)
{
	unk_10400D = 0u;
}

/* Unused: Increments a camera scroll timer and resets a related counter to a fixed value. */
void unreached_05d22c(void)
{
	unk_10400B++;
	unk_10400A = 0x28u;
}

/* Decrements the delay frame counter and clears the companion counter when it reaches one. */
void tick_delay_frame_counter(void)
{
	uint8_t t1 = 0;

	t1 = unk_10400A;
	unk_10400A = t1 - 1u;
	if (t1 == 1u)
		unk_10400D = 0u;
}

/* Fills sprite RAM from a data table in normal mode by calling fill_sprite_row_from_table with fill mode
   zero. */
void fill_sprite_row_normal(uint32_t table_pointer)
{
	uint8_t fill_mode = 0;

	fill_mode = 0u;
	fill_sprite_row_from_table(fill_mode, table_pointer);
}

/* Unused: Fills sprite RAM from a data table in inverted mode by calling fill_sprite_row_from_table with
   fill mode one. */
void unreached_05d2a0(uint32_t table_pointer)
{
	uint8_t fill_mode = 0;

	fill_mode = 0xFFu;
	fill_sprite_row_from_table(fill_mode, table_pointer);
}

/* Reads sprite row definitions from a data table and fills sprite RAM using fill_sprite_row_pair until a
   terminator is reached. */
void fill_sprite_row_from_table(uint8_t fill_mode, uint32_t table_pointer)
{
	uint8_t colour = 0, d4 = 0, y_position = 0;
	uint16_t d6 = 0;
	uint32_t sprite_ram = 0;

	for (;;)
	{
		sprite_ram = mem_read32(table_pointer);
		table_pointer += 4u;
		d4 = (uint8_t)((uint32_t)mem_read16(table_pointer) << 5);
		table_pointer += 2u;
		for (;;)
		{
			d6 = mem_read16(table_pointer);
			table_pointer += 2u;
			if (d6 == 0xFFFFu)
				return;
			if (d6 == 0u)
				break;
			colour = mem_read8(table_pointer - 2u) | d4;
			y_position = mem_read8(table_pointer - 1u);
			sprite_ram = fill_sprite_row_pair(fill_mode, colour, y_position, sprite_ram);
		}
	}
}

/* Writes sprite entries into sprite RAM, either a fixed blank pattern or a coloured pair of cells, and
   advances the pointer by four. */
uint32_t fill_sprite_row_pair(uint8_t fill_mode, uint8_t colour, uint8_t y_position, uint32_t sprite_ram)
{
	if ((uint8_t)fill_mode != 0u)
	{
		mem_write8(sprite_ram, 0u);
		mem_write8(sprite_ram + 1u, 0x10u);
		mem_write8(sprite_ram + 2u, 0u);
		mem_write8(sprite_ram + 3u, 0x10u);
		mem_write8(sprite_ram + 0x80u, 0u);
		mem_write8(sprite_ram + 0x81u, 0x10u);
		mem_write8(sprite_ram + 0x82u, 0u);
		mem_write8(sprite_ram + 0x83u, 0x10u);
		sprite_ram += 4u;
		return sprite_ram;
	}
	mem_write8(sprite_ram, colour);
	mem_write8(sprite_ram + 1u, y_position);
	y_position++;
	mem_write8(sprite_ram + 2u, colour);
	mem_write8(sprite_ram + 3u, y_position);
	y_position += 0xFu;
	mem_write8(sprite_ram + 0x80u, colour);
	mem_write8(sprite_ram + 0x81u, y_position);
	mem_write8(sprite_ram + 0x82u, colour);
	mem_write8(sprite_ram + 0x83u, y_position + 1u);
	sprite_ram += 4u;
	return sprite_ram;
}

/* Runs the current stage setup step chosen by the phase counter, then updates all active sprite objects. */
void run_stage_setup_step(void)
{
	switch ((uint32_t)(int8_t)unk_10400B)
	{
	case 0:
		setup_bonus_stage();
		break;
	case 1:
		load_stage_palette_on_ready();
		break;
	case 2:
		setup_stage_objects();
		break;
	case 3:
		advance_map_script_step();
		break;
	case 4:
		execute_final_map_command();
		break;
	case 5:
		tick_delay_frame_counter_b();
		break;
	}
	update_active_sprite_objects();
}

/* Resets scroll state, clears sprite RAM, sets tile layer priorities, and advances the wave buffer to
   begin the bonus stage. */
void setup_bonus_stage(void)
{
	uint16_t value = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	unk_106157 = 1u;
	io_write8(TILES_603B00, 0x70u);
	io_write8(TILES_603E00, 0x98u);
	init_scroll_state(&ignored, &ignored_2);
	clear_all_sprite_ram();
	unk_10615C = object_frames_06fc08_ADDRESS;
	unk_104136++;
	value = 7u;
	advance_wave_buffer(value);
	unk_10400B++;
}

/* Loads the stage palette and clears the palette bank when the stage-ready flag is set, then flags the
   display for update. */
void load_stage_palette_on_ready(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	if (unk_104136 == 0u)
	{
		unk_105800 = 0u;
		load_stage_palette();
		clear_palette_bank(&ignored, &ignored_2);
		unk_10400B++;
	}
}

/* Fills a block of tile RAM and loads a batch of stage objects from a list, then increments a stage
   counter. */
void setup_stage_objects(void)
{
	uint32_t ignored = 0, ignored_2 = 0, object_table = 0;

	fill_tile_ram_block();
	object_table = object_list_06fbe0_ADDRESS;
	load_stage_object_batch_setup(object_table, &ignored, &ignored_2);
	unk_10400B++;
	unk_10400D = 0u;
}

/* Fills a block of tile RAM starting at offset 0x1118 with alternating colour bytes in a nested loop. */
void fill_tile_ram_block(void)
{
	uint8_t d0 = 0, d1 = 0;
	uint16_t count = 0, count_2 = 0;
	uint32_t a3 = 0;
	uint16_t t1 = 0, t2 = 0;

	a3 = TILE_RAM + 0x1118u;
	d0 = 0u;
	d1 = 0x31u;
	count = 0x1Bu;
	do
	{
		count_2 = 0x27u;
		do
		{
			io_write8(a3, d0);
			a3++;
			io_write8(a3, d1);
			t1 = count_2 - 1u;
			count_2 = t1;
			a3++;
		} while (t1 != 0xFFFFu);
		a3 += 0x30u;
		t2 = count - 1u;
		count = t2;
	} while (t2 != 0xFFFFu);
}

/* Dispatches sprite scroll actions and, if none are pending, parses the next map block command from the
   picture script to continue the stage sequence. */
void advance_map_script_step(void)
{
	uint32_t carry = 0;
	uint32_t command_stream = 0, ignored = 0, ignored_2 = 0;

	carry = dispatch_sprite_scroll_action();
	if (carry == 0u)
	{
		command_stream = picture_script_0710a6_ADDRESS;
		parse_map_block_command(&ignored, &ignored_2, &command_stream);
		unk_10400B++;
	}
}

/* Executes the next map command and plays a sound effect to signal the end of the stage sequence when no
   further commands remain. */
void execute_final_map_command(void)
{
	uint8_t sound_byte = 0;

	execute_next_map_command();
	if ((uint8_t)unk_105900 == 0u)
	{
		sound_byte = 0x6Au;
		queue_or_play_sound(sound_byte, 0u);
		unk_10400A = 0x96u;
		unk_10400B++;
	}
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

/* Loads the colour palette for the current stage from the predefined palette record into the palette
   RAM. */
void load_stage_palette(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, record = 0;

	record = palette_record_00dea4_ADDRESS;
	copy_palette_from_record(record, &ignored, &ignored_2, &ignored_3);
}
