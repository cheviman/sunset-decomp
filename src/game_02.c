/**
 *    Name:        game_02.c
 *    Description: the game's functions, part 02 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Fills all four data blocks and a work RAM area with decrementing byte patterns for the test mode. */
void fill_all_test_patterns(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	fill_first_data_block(&ignored, &ignored_2);
	fill_second_data_block(&ignored, &ignored_2);
	fill_third_data_block(&ignored, &ignored_2);
	fill_fourth_data_block(&ignored, &ignored_2);
	fill_work_ram_pattern();
}

/* Fills a large block of work RAM with a decrementing byte pattern. */
void fill_work_ram_pattern(void)
{
	uint8_t count = 0;
	uint32_t target_address = 0;

	count = 0x7Fu;
	target_address = unk_104300_ADDRESS;
	r65 = 0x7Fu;
	fill_memory_pattern(count, target_address);
}

/* Fills a one-byte slot and then a fifty-two byte payload with a decrementing byte pattern, handing back
   the payload result. */
void fill_first_data_block(uint32_t *p_count, uint32_t *p_result)
{
	uint8_t count = 0;
	uint32_t target_address = 0;

	count = 1u;
	target_address = unk_104200_ADDRESS;
	r65 = 1u;
	fill_memory_pattern(count, target_address);
	*p_count = 0x34u;
	target_address = unk_10420B_ADDRESS;
	r65 = 0x34u;
	*p_result = fill_memory_pattern((uint16_t)*p_count, target_address);
}

/* Fills a one-byte slot and then a fifty-two byte payload with a decrementing byte pattern, handing back
   the payload result. */
void fill_second_data_block(uint32_t *p_count, uint32_t *p_result)
{
	uint8_t count = 0;
	uint32_t target_address = 0;

	count = 1u;
	target_address = unk_104240_ADDRESS;
	r65 = 1u;
	fill_memory_pattern(count, target_address);
	*p_count = 0x34u;
	target_address = unk_10424B_ADDRESS;
	r65 = 0x34u;
	*p_result = fill_memory_pattern((uint16_t)*p_count, target_address);
}

/* Fills a one-byte slot and then a fifty-two byte payload with a decrementing byte pattern, handing back
   the payload result. */
void fill_third_data_block(uint32_t *p_count, uint32_t *p_result)
{
	uint8_t count = 0;
	uint32_t target_address = 0;

	count = 1u;
	target_address = unk_104280_ADDRESS;
	r65 = 1u;
	fill_memory_pattern(count, target_address);
	*p_count = 0x34u;
	target_address = unk_10428B_ADDRESS;
	r65 = 0x34u;
	*p_result = fill_memory_pattern((uint16_t)*p_count, target_address);
}

/* Fills a one-byte slot and then a fifty-two byte payload with a decrementing byte pattern, handing back
   the payload result. */
void fill_fourth_data_block(uint32_t *p_count, uint32_t *p_result)
{
	uint8_t count = 0;
	uint32_t target_address = 0;

	count = 1u;
	target_address = unk_1042C0_ADDRESS;
	r65 = 1u;
	fill_memory_pattern(count, target_address);
	*p_count = 0x34u;
	target_address = unk_1042CB_ADDRESS;
	r65 = 0x34u;
	*p_result = fill_memory_pattern((uint16_t)*p_count, target_address);
}

/* Writes a decrementing byte pattern into memory starting at the given address, using the high byte of
   the counter from a global register. */
uint32_t fill_memory_pattern(uint16_t count, uint32_t target_address)
{
	uint32_t d1 = 0;
	uint16_t t1 = 0;

	d1 = 0u;
	do
	{
		mem_write8(target_address, d1);
		t1 = ((count & ~0xFF00u) | (r65 & 0xFF00u)) - 1u;
		count = t1;
		r65 = count;
		target_address++;
	} while (t1 != 0xFFFFu);
	r67 = d1;
	return d1;
}

/* Updates the scroll layer values from the active data set, either from the current set or by stepping
   through a timed sequence of sub-blocks. */
uint32_t update_scroll_layer_values(uint32_t palette_value)
{
	uint32_t a6 = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	if (unk_104161 != 0u)
	{
		palette_value = update_score_display(palette_value);
		unk_10406C = unk_104068;
		unk_10406D = unk_104069;
		unk_10406E = unk_10406A;
		unk_10406F = unk_10406B;
		unk_104068 = unk_104058;
		unk_104069 = unk_104059;
		unk_10406A = unk_10405A;
		unk_10406B = unk_10405B;
		return palette_value;
	}
	if (unk_10418C == 0u)
	{
		unk_10406C = unk_104068;
		unk_10406D = unk_104069;
		unk_10406E = unk_10406A;
		unk_10406F = unk_10406B;
		a6 = unk_10417C;
		t1 = unk_104178;
		unk_104178 = t1 - 1u;
		if (t1 == 1u)
		{
			palette_value = (palette_value & ~0xFFu) | mem_read8(a6);
			a6++;
			unk_104178 = mem_read8(a6);
			unk_1041E0 = palette_value;
			palette_value = palette_value & ~0xC0u;
			unk_104068 = palette_value;
			unk_10417C = a6 + 1u;
			palette_value = trigger_test_pattern_once(palette_value);
		}
		a6 = unk_104180;
		t2 = unk_104179;
		unk_104179 = t2 - 1u;
		if (t2 == 1u)
		{
			palette_value = (palette_value & ~0xFFu) | mem_read8(a6);
			a6++;
			unk_104179 = mem_read8(a6);
			unk_1041E0 = palette_value;
			palette_value = palette_value & ~0xC0u;
			unk_104069 = palette_value;
			unk_104180 = a6 + 1u;
			palette_value = setup_second_test_block(palette_value);
		}
		a6 = unk_104184;
		t3 = unk_10417A;
		unk_10417A = t3 - 1u;
		if (t3 == 1u)
		{
			palette_value = (palette_value & ~0xFFu) | mem_read8(a6);
			a6++;
			unk_10417A = mem_read8(a6);
			unk_1041E0 = palette_value;
			palette_value = palette_value & ~0xC0u;
			unk_10406A = palette_value;
			unk_104184 = a6 + 1u;
			palette_value = setup_third_test_block(palette_value);
		}
		a6 = unk_104188;
		t4 = unk_10417B;
		unk_10417B = t4 - 1u;
		if (t4 == 1u)
		{
			palette_value = (palette_value & ~0xFFu) | mem_read8(a6);
			a6++;
			unk_10417B = mem_read8(a6);
			unk_1041E0 = palette_value;
			palette_value = palette_value & ~0xC0u;
			unk_10406B = palette_value;
			unk_104188 = a6 + 1u;
			palette_value = setup_fourth_test_block(palette_value);
		}
		return palette_value;
	}
	unk_10406C = unk_104068;
	unk_10406D = unk_104069;
	unk_10406E = unk_10406A;
	unk_10406F = unk_10406B;
	unk_104068 = unk_104058;
	unk_104069 = unk_104059;
	unk_10406A = unk_10405A;
	unk_10406B = unk_10405B;
	return palette_value;
}

/* Tracks the palette entries and pushes a score digit into the wave buffer, then stores or increments
   the digit in a two-byte hash table and sets up the fourth test block when the digit changes. */
uint32_t update_score_display(uint32_t palette_value)
{
	uint8_t d1 = 0;
	uint32_t a6 = 0;
	uint8_t t1 = 0;

	palette_value = track_first_palette_entry(palette_value);
	palette_value = track_second_palette_entry(palette_value);
	palette_value = push_score_digit(palette_value);
	a6 = unk_107C00;
	palette_value = (palette_value & ~0xFFu) | unk_10405B;
	palette_value = palette_value & ~0xBFu;
	palette_value = palette_value | (unk_10405B & 0x3Fu);
	if ((uint8_t)palette_value == mem_read8(a6))
	{
		t1 = mem_read8(a6 + 1u) + 1u;
		d1 = t1;
		if (t1 == 0u)
		{
			a6 += 2u;
			mem_write8(a6, palette_value);
			mem_write8(a6 + 1u, 1u);
			unk_107C00 = a6;
			return palette_value;
		}
		mem_write8(a6 + 1u, d1);
		return palette_value;
	}
	a6 += 2u;
	mem_write8(a6, palette_value);
	unk_1041E0 = palette_value;
	mem_write8(a6 + 1u, 1u);
	unk_107C00 = a6;
	return setup_fourth_test_block(palette_value);
}

/* Tracks the first palette entry using a hash table, incrementing the count if the entry exists or
   adding it as new and triggering the first test pattern. */
uint32_t track_first_palette_entry(uint32_t palette_value)
{
	uint8_t d1 = 0;
	uint32_t a6 = 0;
	uint8_t t1 = 0;

	a6 = unk_107000;
	palette_value = (palette_value & ~0xFFu) | unk_104058;
	palette_value = palette_value & ~0xBFu;
	palette_value = palette_value | (unk_104058 & 0x3Fu);
	if ((uint8_t)palette_value == mem_read8(a6))
	{
		t1 = mem_read8(a6 + 1u) + 1u;
		d1 = t1;
		if (t1 == 0u)
		{
			a6 += 2u;
			mem_write8(a6, palette_value);
			mem_write8(a6 + 1u, 1u);
			unk_107000 = a6;
			return palette_value;
		}
		mem_write8(a6 + 1u, d1);
		return palette_value;
	}
	a6 += 2u;
	mem_write8(a6, palette_value);
	unk_1041E0 = palette_value;
	mem_write8(a6 + 1u, 1u);
	unk_107000 = a6;
	return trigger_test_pattern_once(palette_value);
}

/* Tracks the second palette entry using a hash table, incrementing the count if the entry exists or
   adding it as new and setting up the second test block. */
uint32_t track_second_palette_entry(uint32_t palette_value)
{
	uint8_t d1 = 0;
	uint32_t a6 = 0;
	uint8_t t1 = 0;

	a6 = unk_107400;
	palette_value = (palette_value & ~0xFFu) | unk_104059;
	palette_value = palette_value & ~0xBFu;
	palette_value = palette_value | (unk_104059 & 0x3Fu);
	if ((uint8_t)palette_value == mem_read8(a6))
	{
		t1 = mem_read8(a6 + 1u) + 1u;
		d1 = t1;
		if (t1 == 0u)
		{
			a6 += 2u;
			mem_write8(a6, palette_value);
			mem_write8(a6 + 1u, 1u);
			unk_107400 = a6;
			return palette_value;
		}
		mem_write8(a6 + 1u, d1);
		return palette_value;
	}
	a6 += 2u;
	mem_write8(a6, palette_value);
	unk_1041E0 = palette_value;
	mem_write8(a6 + 1u, 1u);
	unk_107400 = a6;
	return setup_second_test_block(palette_value);
}

/* Pushes a score digit into the wave buffer, updating the buffer pointer and triggering the next test
   block when the digit changes. */
uint32_t push_score_digit(uint32_t digit_value)
{
	uint8_t d1 = 0;
	uint32_t a6 = 0;
	uint8_t t1 = 0;

	a6 = unk_107800;
	digit_value = (digit_value & ~0xFFu) | unk_10405A;
	digit_value = digit_value & ~0xBFu;
	digit_value = digit_value | (unk_10405A & 0x3Fu);
	if ((uint8_t)digit_value == mem_read8(a6))
	{
		t1 = mem_read8(a6 + 1u) + 1u;
		d1 = t1;
		if (t1 == 0u)
		{
			a6 += 2u;
			mem_write8(a6, digit_value);
			mem_write8(a6 + 1u, 1u);
			unk_107800 = a6;
			return digit_value;
		}
		mem_write8(a6 + 1u, d1);
		return digit_value;
	}
	a6 += 2u;
	mem_write8(a6, digit_value);
	unk_1041E0 = digit_value;
	mem_write8(a6 + 1u, 1u);
	unk_107800 = a6;
	return setup_third_test_block(digit_value);
}

/* Triggers the test pattern fill once when the test flag is set, passing the count to the first data
   block filler. */
uint32_t trigger_test_pattern_once(uint32_t pattern_count)
{
	uint32_t ignored = 0;

	if ((unk_1041E0 & 0x40u) != 0u && (unk_104170 & 1u) == 0u)
	{
		unk_104170 |= 1u;
		unk_104172 |= 1u;
		fill_first_data_block(&pattern_count, &ignored);
		unk_104200 = 1u;
	}
	return pattern_count;
}

/* If the test flag is set and the second block is not yet done, marks it done, fills the second data
   block, and flags it active. */
uint32_t setup_second_test_block(uint32_t count)
{
	uint32_t ignored = 0;

	if ((unk_1041E0 & 0x40u) != 0u && (unk_104170 & 2u) == 0u)
	{
		unk_104170 |= 2u;
		unk_104172 |= 2u;
		fill_second_data_block(&count, &ignored);
		unk_104240 = 1u;
	}
	return count;
}

/* If the test flag is set and the third block is not yet done, marks it done, fills the third data
   block, and flags it active. */
uint32_t setup_third_test_block(uint32_t count)
{
	uint32_t ignored = 0;

	if ((unk_1041E0 & 0x40u) != 0u && (unk_104170 & 4u) == 0u)
	{
		unk_104170 |= 4u;
		unk_104172 |= 4u;
		fill_third_data_block(&count, &ignored);
		unk_104280 = 1u;
	}
	return count;
}

/* If the test flag is set and the fourth block is not yet done, marks it done, fills the fourth data
   block, and flags it active. */
uint32_t setup_fourth_test_block(uint32_t count)
{
	uint32_t ignored = 0;

	if ((unk_1041E0 & 0x40u) != 0u && (unk_104170 & 8u) == 0u)
	{
		unk_104170 |= 8u;
		unk_104172 |= 8u;
		fill_fourth_data_block(&count, &ignored);
		unk_1042C0 = 1u;
	}
	return count;
}

/* Calls the empty handler then dispatches to one of four wave display state handlers based on the
   current state counter, covering initialization, display steps, frame substates, and screen phases. */
void dispatch_wave_display_state(uint32_t extra_one, uint32_t extra_two, uint32_t extra_three, uint32_t extra_four)
{
	skip_score_screen_step();
	switch ((uint32_t)(int8_t)unk_10400B)
	{
	case 0:
		dispatch_wave_display(extra_one, extra_two, extra_three, extra_four);
		return;
	case 1:
		advance_wave_display_step(extra_one, extra_two, extra_three, extra_four);
		return;
	case 2:
		advance_wave_frame_substate(extra_one, extra_two, extra_three, extra_four);
		return;
	case 3:
		dispatch_screen_phase();
		return;
	}
}

/* Dispatches to the correct wave-display handler based on the current wave state, advancing blocks,
   setting up display, checking countdown, or starting and ticking the wave sequence. */
void dispatch_wave_display(uint32_t flags, uint32_t extra_one, uint32_t extra_two, uint32_t sound_number)
{
	switch ((uint32_t)(int8_t)unk_10400D)
	{
	case 0:
		advance_score_block();
		return;
	case 1:
		setup_fourth_display_block();
		return;
	case 2:
		check_wave_countdown();
		return;
	case 3:
		start_wave_display_sequence(flags, extra_one, extra_two, sound_number);
		return;
	case 4:
		tick_wave_display_timer(flags, extra_one, extra_two, sound_number);
		return;
	}
}

/* Marks the first block as done, pushes a wave-buffer marker, clears all display RAM, and increments two
   counters. */
void advance_score_block(void)
{
	uint16_t value = 0;

	unk_104136++;
	value = 7u;
	advance_wave_buffer(value);
	clear_all_display_ram();
	unk_10432C++;
	unk_10400D++;
}

/* When the first block is not yet done, sets the scroll mode, resets the scroll state, copies two
   palette records, builds the palette lookup table, and pushes a wave-buffer marker. */
void setup_fourth_display_block(void)
{
	uint8_t d7 = 0;
	uint16_t value = 0;
	uint32_t entry_list = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, record = 0;

	if (unk_104136 == 0u)
	{
		io_write8(PRIORITY_5C070B, 0x26u);
		d7 = (unk_1040A0 & 0xFu) | 0x70u;
		unk_1040A0 = d7;
		io_write8(IO_1C0301, d7);
		init_scroll_state(&ignored, &ignored_2);
		unk_10400D++;
		record = palette_record_00d1bc_ADDRESS;
		copy_palette_from_record(record, &ignored_3, &ignored_4, &ignored_5);
		record = palette_record_06cff2_ADDRESS;
		copy_palette_from_record(record, &ignored_3, &ignored_4, &ignored_5);
		entry_list = colour_cycles_010da4_ADDRESS;
		build_palette_lookup_table(entry_list);
		unk_10400C = 0x50u;
		value = 0xF5Fu;
		advance_wave_buffer(value);
	}
}

/* Decrements a wave countdown timer and, when it expires, loads a new sequence of wave buffer values and
   sets a wave-active flag. */
void check_wave_countdown(void)
{
	uint16_t value = 0;
	uint8_t t1 = 0;

	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 != 1u)
		return;
	unk_10400D++;
	value = 0xFDFu;
	advance_wave_buffer(value);
	value = 0x601u;
	advance_wave_buffer(value);
	value = 0x1A00u;
	advance_wave_buffer(value);
	unk_1060AC = 1u;
}

/* Starts the wave display by setting up sprite configurations, running sprite handlers, and playing a
   sound when the wave display is not already active. */
void start_wave_display_sequence(uint32_t flags, uint32_t extra_one, uint32_t extra_two, uint32_t sound_number)
{
	uint8_t sound_byte = 0;
	uint32_t a5 = 0, ignored = 0;

	draw_third_score_digit_row(&extra_two, &sound_number, &ignored, &a5);
	if (unk_1060AC == 0u)
	{
		unk_10400D++;
		unk_10400C = 0x20u;
		setup_four_sprites_high_priority();
		setup_two_sprites_link_one();
		setup_four_player_sprites();
		init_sprite_slots();
		run_sprite_ram_handlers(flags, extra_one, extra_two, sound_number, a5);
		sound_byte = 0x8Cu;
		queue_or_play_sound(sound_byte, 0u);
	}
}

/* Decrements the wave display countdown timer, resets a secondary counter when the timer expires, and
   runs sprite RAM handlers. */
void tick_wave_display_timer(uint32_t flags, uint32_t extra_one, uint32_t extra_two, uint32_t sound_number)
{
	uint32_t a5 = 0, ignored = 0;
	uint8_t t1 = 0;

	draw_third_score_digit_row(&extra_two, &sound_number, &ignored, &a5);
	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 == 1u)
	{
		unk_10400B++;
		unk_10400D = 0u;
	}
	run_sprite_ram_handlers(flags, extra_one, extra_two, sound_number, a5);
}

/* Dispatches to the appropriate wave display step handler based on the current step counter, advancing
   through sprite sequence setup, countdowns, explosions, buffer writes, and timers. */
void advance_wave_display_step(uint32_t flags, uint32_t extra_one, uint32_t extra_two, uint32_t sound_number)
{
	uint32_t a5 = 0, ignored = 0;

	draw_third_score_digit_row(&extra_two, &sound_number, &ignored, &a5);
	switch ((uint32_t)(int8_t)unk_10400D)
	{
	case 0:
		start_wave_sprite_sequence(flags, extra_one, extra_two, sound_number, a5);
		return;
	case 1:
		tick_wave_sprite_countdown(flags, extra_one, extra_two, sound_number, a5);
		return;
	case 2:
		tick_wave_explosion_delay(flags, extra_one, extra_two, sound_number, a5);
		return;
	case 3:
		tick_wave_buffer_advance(flags, extra_one, extra_two, sound_number, a5);
		return;
	case 4:
		tick_sprite_wave_timer(flags, extra_one, extra_two, sound_number, a5);
		return;
	}
}

/* Writes a wave buffer value, resets the wave countdown, and runs the sprite RAM handlers for a new wave
   sequence. */
void start_wave_sprite_sequence(uint32_t flags, uint32_t extra_one, uint32_t extra_two, uint32_t sound_number, uint32_t next_object)
{
	uint16_t value = 0;

	value = 0xF60u;
	advance_wave_buffer(value);
	unk_10400D++;
	unk_10400C = 0x80u;
	run_sprite_ram_handlers(flags, extra_one, extra_two, sound_number, next_object);
}

/* Decrements the wave countdown and, when it expires, configures sprite RAM pairs and runs the sprite
   RAM handlers. */
void tick_wave_sprite_countdown(uint32_t flags, uint32_t extra_one, uint32_t extra_two, uint32_t sound_number, uint32_t next_object)
{
	uint8_t t1 = 0;

	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 != 1u)
		return;
	io_write8(SPRITES_180031, 1u);
	io_write8(SPRITES_180027, 0u);
	io_write8(SPRITES_180131, 1u);
	io_write8(SPRITES_180127, 1u);
	io_write8(SPRITES_180231, 1u);
	io_write8(SPRITES_180227, 2u);
	io_write8(SPRITES_180331, 1u);
	io_write8(SPRITES_180327, 0u);
	io_write8(SPRITES_180431, 1u);
	io_write8(SPRITES_180427, 1u);
	io_write8(SPRITES_180531, 1u);
	io_write8(SPRITES_180527, 2u);
	io_write8(SPRITES_180631, 1u);
	io_write8(SPRITES_180627, 0u);
	io_write8(SPRITES_180731, 1u);
	io_write8(SPRITES_180727, 2u);
	unk_10400D++;
	unk_10400C = 1u;
	run_sprite_ram_handlers(flags, extra_one, extra_two, sound_number, next_object);
}

/* Decrements the wave countdown and, when it expires, sets up an explosion sprite pair and runs the
   sprite RAM handlers. */
void tick_wave_explosion_delay(uint32_t flags, uint32_t extra_one, uint32_t extra_two, uint32_t sound_number, uint32_t next_object)
{
	uint8_t t1 = 0;

	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 == 1u)
	{
		setup_explosion_sprite_pair();
		unk_10400D++;
		unk_10400C = 0xF8u;
	}
	run_sprite_ram_handlers(flags, extra_one, extra_two, sound_number, next_object);
}

/* Decrements the wave countdown and, when it expires, writes a wave buffer value, increments a sprite
   field, and runs the sprite RAM handlers. */
void tick_wave_buffer_advance(uint32_t flags, uint32_t extra_one, uint32_t extra_two, uint32_t sound_number, uint32_t next_object)
{
	uint16_t value = 0;
	uint8_t t1 = 0;

	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 == 1u)
	{
		value = 0xFE0u;
		advance_wave_buffer(value);
		increment_sprite_field();
		unk_10400D++;
	}
	run_sprite_ram_handlers(flags, extra_one, extra_two, sound_number, next_object);
}

/* Counts down a frame timer and, when it expires, loads the next sprite pointer or decrements the scroll
   counter, then runs the sprite handlers. */
void tick_sprite_wave_timer(uint32_t palette_value, uint32_t sprite_flags, uint32_t extra_one, uint32_t extra_two, uint32_t next_object)
{
	uint8_t t1 = 0;

	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 > 1u)
	{
		run_sprite_ram_handlers(palette_value, sprite_flags, extra_one, extra_two, next_object);
		return;
	}
	if (unk_1040A0 <= 0xFu)
	{
		load_sprite_pointer_from_table();
		unk_10400B++;
		unk_10400D = 0u;
	}
	else
	{
		unk_1040A0 -= 0x10u;
		io_write8(IO_1C0301, unk_1040A0);
		unk_10400C = 8u;
	}
	run_sprite_ram_handlers(palette_value, sprite_flags, extra_one, extra_two, next_object);
}

/* Dispatches to one of three wave frame substate handlers based on the substate counter, each running
   sprite handlers with different timer and scroll logic. */
void advance_wave_frame_substate(uint32_t flags, uint32_t extra_one, uint32_t extra_two, uint32_t sound_number)
{
	uint16_t d7 = 0;
	uint32_t a5 = 0, ignored = 0;

	draw_third_score_digit_row(&extra_two, &sound_number, &ignored, &a5);
	d7 = (uint16_t)((uint32_t)(int8_t)unk_10400D << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		run_normal_game_frame(flags, extra_one, extra_two, sound_number, d7, a5);
		return;
	case 4:
		run_game_frame_with_timer(flags, extra_one, extra_two, sound_number, d7, a5);
		return;
	case 8:
		run_frame_and_countdown(flags, extra_one, extra_two, sound_number, a5);
		return;
	}
}

/* Updates the scroll layers, loads sprite block data, advances the wave sequence, and runs the sprite
   handlers for a normal game frame. */
void run_normal_game_frame(uint32_t palette_value, uint32_t sprite_flags, uint32_t extra_one, uint32_t extra_two, uint16_t event_data, uint32_t next_object)
{
	palette_value = update_scroll_layer_values(palette_value);
	load_sprite_block_data();
	schedule_next_wave_event(event_data);
	run_sprite_ram_handlers(palette_value, sprite_flags, extra_one, extra_two, next_object);
}

/* Runs a normal game frame then counts down a timer, playing a sound and resetting the timer when it
   reaches one. */
void run_game_frame_with_timer(uint32_t palette_value, uint32_t sprite_flags, uint32_t extra_one, uint32_t extra_two, uint16_t event_data, uint32_t next_object)
{
	uint8_t sound_byte = 0;
	uint8_t t1 = 0;

	palette_value = update_scroll_layer_values(palette_value);
	load_sprite_block_data();
	schedule_next_wave_event(event_data);
	run_sprite_ram_handlers(palette_value, sprite_flags, extra_one, extra_two, next_object);
	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 == 1u)
	{
		unk_10400D++;
		unk_10400C = 0x40u;
		sound_byte = 0xFEu;
		queue_or_play_sound(sound_byte, 0u);
	}
}

/* Runs the sprite handlers then decrements a frame timer, advancing a counter and resetting the timer
   when it expires. */
void run_frame_and_countdown(uint32_t palette_value, uint32_t sprite_flags, uint32_t extra_one, uint32_t extra_two, uint32_t next_object)
{
	uint8_t t1 = 0;

	run_sprite_ram_handlers(palette_value, sprite_flags, extra_one, extra_two, next_object);
	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 == 1u)
	{
		unk_10400B++;
		unk_10400D = 0u;
	}
}

/* Calls the screen-phase routine selected by the current phase counter, covering volume, bonus drawing,
   wave timers, and stage sub-counter reset. */
void dispatch_screen_phase(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	draw_third_score_digit_row(&ignored, &ignored_2, &ignored_3, &ignored_4);
	switch ((uint32_t)(int8_t)unk_10400D)
	{
	case 0:
		update_volume_timer();
		return;
	case 1:
		draw_bonus_total_labels();
		return;
	case 2:
		draw_bonus_hit_results();
		return;
	case 3:
		draw_bonus_reward_scores();
		return;
	case 4:
		update_wave_timers();
		return;
	case 5:
		reset_stage_subcounters();
		return;
	}
}

/* Decrements a timer and when it expires either advances a stage counter or increments the volume level
   and writes it to the sound port. */
void update_volume_timer(void)
{
	uint8_t t1 = 0;

	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 > 1u)
		return;
	if (unk_1040A0 >= 0x70u)
	{
		unk_10400D++;
		unk_10400C = 8u;
		return;
	}
	unk_1040A0 += 0x10u;
	io_write8(IO_1C0301, unk_1040A0);
	unk_10400C = 4u;
}

/* On a timer expiry, draws the total score and one-up text labels for all four players, then increments
   the bonus sub-step and resets the timer. */
void draw_bonus_total_labels(void)
{
	uint32_t ignored = 0, ignored_2 = 0, record = 0;
	uint8_t t1 = 0;

	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 == 1u)
	{
		record = bonus_total_text_ADDRESS;
		draw_mixed_score_record(record, &ignored, &ignored_2);
		record = bonus_1up_text_ADDRESS;
		draw_mixed_score_record(record, &ignored, &ignored_2);
		record = bonus_2up_text_ADDRESS;
		draw_mixed_score_record(record, &ignored, &ignored_2);
		record = bonus_3up_text_ADDRESS;
		draw_mixed_score_record(record, &ignored, &ignored_2);
		record = bonus_4up_text_ADDRESS;
		draw_mixed_score_record(record, &ignored, &ignored_2);
		unk_10400D++;
		unk_10400C = 0xA0u;
	}
}

/* On a timer countdown, clears or draws per-player hit and perfect bonus results with score digits and
   text rows based on which players achieved hits. */
void draw_bonus_hit_results(void)
{
	uint8_t priority = 0, score_value = 0;
	uint32_t a4 = 0, command_data = 0, ignored = 0, ignored_2 = 0, record = 0;
	uint8_t t1 = 0;

	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 == 1u)
	{
		unk_10400D++;
		return;
	}
	if ((unk_10400C & 0xFu) < 4u)
	{
		if ((unk_104170 & 1u) != 0u)
		{
			command_data = bonus_hits_1up_text_ADDRESS;
			clear_score_display(command_data);
		}
		if ((unk_104170 & 2u) != 0u)
		{
			command_data = bonus_hits_2up_text_ADDRESS;
			clear_score_display(command_data);
		}
		if ((unk_104170 & 4u) != 0u)
		{
			command_data = bonus_hits_3up_text_ADDRESS;
			clear_score_display(command_data);
		}
		if ((unk_104170 & 8u) != 0u)
		{
			command_data = bonus_hits_4up_text_ADDRESS;
			clear_score_display(command_data);
		}
		return;
	}
	if ((unk_104170 & 1u) != 0u)
	{
		if (unk_105820 != 0x32u)
		{
			record = bonus_hits_1up_text_ADDRESS;
			draw_mixed_score_record(record, &ignored, &ignored_2);
			priority = rom_006DE0;
			score_value = unk_105820;
			a4 = bonus_hits_1up_text + 0x10u;
			r52 = a4;
			clear_text_tile_and_draw_row(priority, score_value, a4);
		}
		else
		{
			record = bonus_perfect_1up_text_ADDRESS;
			draw_mixed_score_record(record, &ignored, &ignored_2);
		}
	}
	if ((unk_104170 & 2u) != 0u)
	{
		if (unk_105821 != 0x32u)
		{
			record = bonus_hits_2up_text_ADDRESS;
			draw_mixed_score_record(record, &ignored, &ignored_2);
			priority = rom_006DEE;
			score_value = unk_105821;
			a4 = bonus_hits_2up_text + 0x10u;
			r52 = a4;
			clear_text_tile_and_draw_row(priority, score_value, a4);
		}
		else
		{
			record = bonus_perfect_2up_text_ADDRESS;
			draw_mixed_score_record(record, &ignored, &ignored_2);
		}
	}
	if ((unk_104170 & 4u) != 0u)
	{
		if (unk_105822 != 0x32u)
		{
			record = bonus_hits_3up_text_ADDRESS;
			draw_mixed_score_record(record, &ignored, &ignored_2);
			priority = rom_006DFC;
			score_value = unk_105822;
			a4 = bonus_hits_3up_text + 0x10u;
			r52 = a4;
			clear_text_tile_and_draw_row(priority, score_value, a4);
		}
		else
		{
			record = bonus_perfect_3up_text_ADDRESS;
			draw_mixed_score_record(record, &ignored, &ignored_2);
		}
	}
	if ((unk_104170 & 8u) == 0u)
		return;
	if (unk_105823 != 0x32u)
	{
		record = bonus_hits_4up_text_ADDRESS;
		draw_mixed_score_record(record, &ignored, &ignored_2);
		priority = rom_006E0A;
		score_value = unk_105823;
		a4 = bonus_hits_4up_text + 0x10u;
		r52 = a4;
		clear_text_tile_and_draw_row(priority, score_value, a4);
	}
	else
	{
		record = bonus_perfect_4up_text_ADDRESS;
		draw_mixed_score_record(record, &ignored, &ignored_2);
	}
}

/* Draws the bonus reward text and each player's bonus score digits based on which players are active. */
void draw_bonus_reward_scores(void)
{
	uint8_t priority = 0;
	uint16_t d7 = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, record = 0;

	record = bonus_reward_text_ADDRESS;
	draw_mixed_score_record(record, &ignored, &ignored_2);
	if ((unk_104170 & 1u) != 0u)
	{
		record = text_006fae_ADDRESS;
		draw_mixed_score_record(record, &a4, &ignored_2);
		d7 = unk_105820;
		if (d7 == 0x32u)
		{
			d7 = (uint8_t)((uint32_t)d7 << 1);
			unk_105820 = (uint8_t)d7;
		}
		d7 = (uint16_t)(d7 * 0x12Cu);
		priority = 3u;
		draw_bonus_score_row(priority, d7, a4);
		unk_105824 = unk_105820 * 3u;
	}
	if ((unk_104170 & 2u) != 0u)
	{
		record = text_006fb6_ADDRESS;
		draw_mixed_score_record(record, &a4, &ignored_2);
		d7 = unk_105821;
		if (d7 == 0x32u)
		{
			d7 = (uint8_t)((uint32_t)d7 << 1);
			unk_105821 = (uint8_t)d7;
		}
		d7 = (uint16_t)(d7 * 0x12Cu);
		priority = 3u;
		draw_bonus_score_row(priority, d7, a4);
		unk_105826 = unk_105821 * 3u;
	}
	if ((unk_104170 & 4u) != 0u)
	{
		record = text_006fbe_ADDRESS;
		draw_mixed_score_record(record, &a4, &ignored_2);
		d7 = unk_105822;
		if (d7 == 0x32u)
		{
			d7 = (uint8_t)((uint32_t)d7 << 1);
			unk_105822 = (uint8_t)d7;
		}
		d7 = (uint16_t)(d7 * 0x12Cu);
		priority = 3u;
		draw_bonus_score_row(priority, d7, a4);
		unk_105828 = unk_105822 * 3u;
	}
	if ((unk_104170 & 8u) == 0u)
	{
		unk_10400D++;
		unk_10400C = 0x20u;
		unk_10400E = 0u;
		return;
	}
	record = text_006fc6_ADDRESS;
	draw_mixed_score_record(record, &a4, &ignored_2);
	d7 = unk_105823;
	if (d7 == 0x32u)
	{
		d7 = (uint8_t)((uint32_t)d7 << 1);
		unk_105823 = (uint8_t)d7;
	}
	d7 = (uint16_t)(d7 * 0x12Cu);
	priority = 3u;
	draw_bonus_score_row(priority, d7, a4);
	unk_10582A = unk_105823 * 3u;
	unk_10400D++;
	unk_10400C = 0x20u;
	unk_10400E = 0u;
}

/* Decrements the wave timer and, when it expires, plays queued wave sound commands for each active
   channel before resetting the timer. */
void update_wave_timers(void)
{
	uint8_t sound_byte = 0;
	uint16_t value = 0;
	uint8_t t1 = 0;

	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 > 1u)
		return;
	if ((unk_104170 & 1u) != 0u && unk_105824 != 0u)
	{
		value = 0x412u;
		advance_wave_buffer(value);
		unk_105824--;
	}
	if ((unk_104170 & 2u) != 0u && unk_105826 != 0u)
	{
		value = 0x422u;
		advance_wave_buffer(value);
		unk_105826--;
	}
	if ((unk_104170 & 4u) != 0u && unk_105828 != 0u)
	{
		value = 0x442u;
		advance_wave_buffer(value);
		unk_105828--;
	}
	if ((unk_104170 & 8u) != 0u && unk_10582A != 0u)
	{
		value = 0x482u;
		advance_wave_buffer(value);
		unk_10582A--;
	}
	if ((unk_10400E & 1u) == 0u)
	{
		sound_byte = 0x25u;
		queue_or_play_sound(sound_byte, 0u);
	}
	unk_10400C = 2u;
	unk_10400E--;
	if ((uint16_t)(unk_105824 + unk_105826 + unk_105828 + unk_10582A) == 0u)
	{
		unk_10400D++;
		unk_10400C = 0x10u;
	}
}

/* Decrements a timer and when it reaches one, resets the stage sub-counters to zero. */
void reset_stage_subcounters(void)
{
	uint8_t t1 = 0;

	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 == 1u)
	{
		unk_104009++;
		unk_10400B = 0u;
		unk_10400D = 0u;
	}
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

/* Runs the animation phase action selected by the phase code on the object, then clears the object's
   word at offset 0x40. */
void run_animation_phase_action(uint16_t phase_action, uint32_t object, uint32_t *p_sound_number, uint32_t *p_next_object)
{
	switch ((uint32_t)(int16_t)phase_action)
	{
	case 0:
		apply_animation_phase(object);
		break;
	case 4:
		*p_sound_number = play_footstep_sound(*p_sound_number, object);
		break;
	case 8:
		*p_next_object = transition_object_animation(object);
		break;
	case 12:
		stop_object_animation(object);
		break;
	case 16:
		countdown_object_timer(object);
		break;
	}
	io_write16(object + 0x40u, 0u);
}

/* Sets the object's animation state and sprite offsets from lookup tables indexed by the object's state
   field, handling the idle and playing branches differently. */
void apply_animation_phase(uint32_t object)
{
	uint16_t d0 = 0, d2 = 0, d4 = 0, d6 = 0;
	uint32_t a6 = 0;
	uint8_t t1 = 0;

	d4 = io_read8(object + 0x40u) & 0xFu;
	io_write8(object + 0x26u, (uint8_t)d4);
	if (d4 == 0u)
	{
		io_write32(object + 0x4Cu, TABLE32(animation_bases_0078b6, (uint32_t)(int16_t)((uint32_t)io_read16(object + 0x22u) << 2)));
		io_write8(object + 0x13u, 3u);
		io_write8(object + 0x16u, 0u);
		r76 = d4;
		return;
	}
	if (unk_10582C != 0u)
	{
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
		io_write8(object + 0x30u, 4u);
		r76 = d4;
		return;
	}
	io_write8(object + 2u, io_read8(object + 2u) | 0x80u);
	io_write8(object + 0x82u, io_read8(object + 0x82u) | 0x80u);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0x86u, 0x40u);
	d0 = io_read16(object + 0x22u);
	a6 = TABLE32(data_0076f4, (uint32_t)(int16_t)((uint32_t)d0 << 2));
	d6 = (uint16_t)((uint32_t)data_0077ce[d4] << 2);
	io_write16(object + 0x50u, mem_read16(a6 + d6));
	io_write16(object + 0x54u, mem_read16(a6 + 2u + d6));
	io_write8(object + 0xFu, 0x20u);
	io_write8(object + 0x8Fu, 0x20u);
	d2 = io_read16(object + 0x76u);
	io_write8(object + 0x6Cu, TABLE8(data_00790c, (uint32_t)(int16_t)d2));
	io_write8(object + 0xECu, TABLE8(data_00790c, (uint32_t)(int16_t)d2));
	io_write32(object + 0x4Cu, TABLE32(animation_bases_0078b6, (uint32_t)(int16_t)((uint32_t)d0 << 2)));
	io_write8(object + 0x13u, 2u);
	io_write8(object + 0x16u, 0u);
	d4 = io_read8(object + 0x40u);
	d4 = d4 ^ io_read8(object + 0x41u);
	d4 = d4 & io_read8(object + 0x41u);
	t1 = d4 & 0x10u;
	r76 = t1;
	if (t1 != 0u)
	{
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
		io_write8(object + 0x30u, 1u);
	}
	r65 = d0;
	r70 = d2 & 0xFF00u;
}

/* Counts down the object's footstep timer and, when it reaches one, plays the appropriate footstep sound
   based on the surface type. */
uint32_t play_footstep_sound(uint32_t fallback_sound, uint32_t object)
{
	uint8_t sound_byte = 0;
	uint32_t d4 = 0;
	uint8_t t1 = 0, t2 = 0;

	t1 = io_read8(object + 0x30u);
	io_write8(object + 0x30u, t1 - 1u);
	if (t1 != 1u)
		return fallback_sound;
	d4 = io_read8(object + 0x40u);
	d4 = d4 & io_read8(object + 0x41u);
	t2 = d4 & 0xFu;
	fallback_sound = t2;
	r76 = fallback_sound;
	if (t2 == 0u)
	{
		fallback_sound = io_read8(object + 0x26u);
		r76 = fallback_sound;
	}
	io_write8(object + 0x26u, fallback_sound);
	io_write8(object + 0x26u, data_0077ce[fallback_sound]);
	sound_byte = (uint8_t)TABLE16(data_0077de, (uint32_t)(int16_t)((uint32_t)io_read16(object + 0x76u) << 1));
	queue_or_play_sound(sound_byte, 0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return fallback_sound;
}

/* Transitions the object to its next animation state by selecting sprite offsets and animation bases
   from lookup tables, returning the related object address. */
uint32_t transition_object_animation(uint32_t object)
{
	uint16_t d0 = 0, d2 = 0, d6 = 0, d7 = 0;
	uint32_t a5 = 0, a6 = 0;

	a5 = 0x180000u + (int16_t)((uint32_t)io_read8(object + 0x26u) << 8);
	if (io_read8(a5 + 0x32u) == 0u)
	{
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
		io_write8(object + 2u, io_read8(object + 2u) | 0x80u);
		io_write8(object + 0x82u, io_read8(object + 0x82u) | 0x80u);
		io_write8(object + 6u, 0x20u);
		io_write8(object + 0x86u, 0x20u);
		d0 = io_read16(object + 0x22u);
		a6 = TABLE32(data_0079a8, (uint32_t)(int16_t)((uint32_t)d0 << 2));
		d6 = (uint16_t)((uint32_t)io_read8(object + 0x26u) << 2);
		io_write16(object + 0x50u, mem_read16(a6 + d6));
		io_write16(object + 0x54u, mem_read16(a6 + 2u + d6));
		d7 = data_007b56[io_read8(object + 0x26u)];
		io_write8(object + 0xFu, data_0078e6[d7]);
		io_write8(object + 0x8Fu, data_0078e6[d7]);
		d2 = io_read16(object + 0x76u);
		io_write8(object + 0x6Cu, TABLE8(data_00790c, (uint32_t)(int16_t)d2));
		io_write8(object + 0xECu, TABLE8(data_00790c, (uint32_t)(int16_t)d2));
		io_write32(object + 0x4Cu, TABLE32(animation_bases_0078b6, (uint32_t)(int16_t)((uint32_t)d0 << 2)));
		io_write8(object + 0x13u, 1u);
		io_write8(object + 0x16u, 0u);
		r65 = d0;
		r70 = d2 & 0xFF00u;
		return a5;
	}
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write8(object + 2u, io_read8(object + 2u) | 0x80u);
	io_write8(object + 0x82u, io_read8(object + 0x82u) & 0x7Fu);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0x86u, 0x40u);
	d6 = (uint16_t)((uint32_t)io_read8(object + 0x26u) << 2);
	io_write16(object + 0x50u, data_0078ec[d6 / 2u]);
	io_write16(object + 0x54u, rom_0078EE[d6 / 2u]);
	d7 = data_007b56[io_read8(object + 0x26u)];
	io_write8(object + 0xFu, data_0078e6[d7]);
	io_write8(object + 0x8Fu, data_0078e6[d7]);
	d2 = io_read16(object + 0x76u);
	io_write8(object + 0x6Cu, TABLE8(data_00790c, (uint32_t)(int16_t)d2));
	io_write8(object + 0xECu, TABLE8(data_00790c, (uint32_t)(int16_t)d2));
	d0 = io_read16(object + 0x22u);
	d7 = (uint16_t)((uint32_t)d0 << 2);
	io_write32(object + 0x4Cu, TABLE32(animation_bases_0078b6, (uint32_t)(int16_t)d7));
	io_write8(object + 0x13u, 0u);
	io_write8(object + 0x16u, 0u);
	a6 = TABLE32(data_0078c6, (uint32_t)(int16_t)d7);
	mem_write8(a6, mem_read8(a6) + 1u);
	mem_write8(TABLE32(data_0078d6, (uint32_t)(int16_t)d7) + 0x31u, 2u);
	io_write8(a5 + 0x31u, 0xFFu);
	io_write8(a5 + 0x32u, 0u);
	r65 = d0;
	r70 = d2 & 0xFF00u;
	return a5;
}

/* Stops the object's animation and clears its animation pointer and frame counter when the
   animation-stop flag is set. */
void stop_object_animation(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write8(object + 2u, io_read8(object + 2u) & 0x7Fu);
		io_write8(object + 0x82u, io_read8(object + 0x82u) & 0x7Fu);
		io_write16(object + 0x4Eu, 0u);
		io_write16(object + 0x4Cu, 0u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
		io_write8(object + 0x30u, 1u);
	}
}

/* Decrements the object's timer at offset 0x30 and resets the frame counter at offset 0x31 to zero when
   the timer reaches one. */
void countdown_object_timer(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x30u);
	io_write8(object + 0x30u, t1 - 1u);
	if (t1 == 1u)
		io_write8(object + 0x31u, 0u);
}

/* Dispatches the horse rider's state handler from the state table, passing through the sound number or
   returning the result of initialization or phase advance. */
uint32_t dispatch_horse_rider_state(uint32_t sound_number, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_007a72, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case empty_object_handler_ADDRESS:
		empty_object_handler();
		return sound_number;
	case init_horse_rider_object_ADDRESS:
		return init_horse_rider_object(object);
	case advance_horse_rider_phase_ADDRESS:
		return advance_horse_rider_phase(sound_number, object);
	case start_horse_rider_walk_ADDRESS:
		start_horse_rider_walk(object);
		return sound_number;
	case stop_horse_rider_walk_ADDRESS:
		stop_horse_rider_walk(object);
		return sound_number;
	case start_footstep_sequence_ADDRESS:
		start_footstep_sequence(object);
		return sound_number;
	case clear_horse_rider_motion_ADDRESS:
		clear_horse_rider_motion(object);
		return sound_number;
	}
	unreachable();
}

/* Empty handler that is called for this object but performs no action and leaves it unchanged. */
void empty_object_handler(void)
{
}

/* Initializes a horse rider object: sets its animation table, clears its flags, loads sprite and frame
   data from tables and enables the facing bit. */
uint32_t init_horse_rider_object(uint32_t object)
{
	uint8_t d7 = 0;
	uint16_t d7_2 = 0;
	uint32_t d4 = 0;

	io_write32(object + 0x4Cu, animation_table_008144_ADDRESS + 0x4u);
	io_write8(object + 0x13u, 0u);
	io_write8(object + 0x16u, 0u);
	d4 = io_read8(object + 0x27u);
	d7 = data_007b42[d4];
	io_write8(object + 0x6Cu, d7);
	io_write8(object + 0xECu, d7);
	d4 = io_read8(object + 0x26u);
	d7 = data_007b46[d4];
	io_write8(object + 0x6Cu, io_read8(object + 0x6Cu) | d7);
	io_write8(object + 0xECu, io_read8(object + 0xECu) | d7);
	io_write8(object + 6u, data_007b4e[d4]);
	io_write8(object + 0x86u, data_007b4e[d4]);
	d7_2 = data_007b56[d4];
	io_write16(object + 0x22u, d7_2);
	io_write8(object + 0xFu, data_007b5e[d7_2]);
	io_write8(object + 0x8Fu, data_007b5e[d7_2]);
	d4 = (uint16_t)(d4 << 1);
	io_write16(object + 0x7Cu, data_007b64[d4 / 2u]);
	io_write8(object + 0x30u, 0x10u);
	d4 = (uint16_t)(d4 << 1);
	io_write16(object + 0x50u, data_007b74[d4 / 2u]);
	io_write16(object + 0x54u, rom_007B76[d4 / 2u]);
	io_write8(object + 2u, io_read8(object + 2u) | 0x80u);
	io_write8(object + 0x82u, io_read8(object + 0x82u) | 0x80u);
	io_write8(object + 0x32u, 0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	r76 = d4;
	return d4;
}

/* Decrements the horse rider's phase timer; when it expires, increments the phase counter, selects the
   next phase duration from a table, and sets the animation trigger flag when the phase reaches 4. */
uint32_t advance_horse_rider_phase(uint32_t default_result, uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x30u);
	io_write8(object + 0x30u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write16(object + 0x7Cu, 0u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
		default_result = io_read8(object + 0x27u);
		if (unk_10400B == 1u)
			default_result = 3u;
		io_write8(object + 0x30u, data_007bd4[default_result]);
		r76 = default_result;
		return default_result;
	}
	if (io_read8(object + 0x30u) == 4u)
		io_write8(object + 0x32u, 1u);
	return default_result;
}

/* Decrements the horse rider's timer and when it expires, increments the phase counter, clears the
   facing bit, sets a negative horizontal speed from a table, and resets the phase timer. */
void start_horse_rider_walk(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x30u);
	io_write8(object + 0x30u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		io_write16(object + 0x7Cu, 0u - data_007b64[io_read8(object + 0x26u)]);
		io_write8(object + 0x30u, 0x10u);
	}
}

/* Decrements the horse rider's timer; when it expires, clears the facing direction bit, resets the phase
   counter and horizontal speed, and clears the animation trigger flag. */
void stop_horse_rider_walk(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x30u);
	io_write8(object + 0x30u, t1 - 1u);
	if (t1 != 1u)
	{
		if (io_read8(object + 0x30u) == 4u)
			io_write8(object + 0x32u, 0u);
		return;
	}
	io_write8(object + 2u, io_read8(object + 2u) & 0x7Fu);
	io_write8(object + 0x82u, io_read8(object + 0x82u) & 0x7Fu);
	io_write16(object + 0x7Cu, 0u);
	io_write8(object + 0x31u, 0u);
	io_write16(object + 0x4Eu, 0u);
	io_write16(object + 0x4Cu, 0u);
}

/* Resets the object's footstep timer, clears its animation frame, and plays the footstep start sound. */
void start_footstep_sequence(uint32_t object)
{
	uint8_t sound_byte = 0;

	io_write8(object + 0x13u, 1u);
	io_write8(object + 0x16u, 0x40u);
	io_write16(object + 0x7Cu, 0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
	io_write8(object + 0x30u, 0x10u);
	io_write8(object + 0x32u, 0u);
	sound_byte = 0x6Fu;
	queue_or_play_sound(sound_byte, 0u);
}

/* Decrements the horse rider's timer and when it expires, clears the facing direction bit, resets the
   phase counter and horizontal speed, without touching the animation trigger. */
void clear_horse_rider_motion(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x30u);
	io_write8(object + 0x30u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 2u, io_read8(object + 2u) & 0x7Fu);
		io_write8(object + 0x82u, io_read8(object + 0x82u) & 0x7Fu);
		io_write8(object + 0x31u, 0u);
		io_write16(object + 0x4Eu, 0u);
		io_write16(object + 0x4Cu, 0u);
	}
}

/* Runs the boss's state machine, dispatching to the correct handler for score display, flag clearing, or
   timer decrement based on the state. */
uint32_t run_boss_state(uint16_t state, uint32_t object, uint32_t return_value)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		return setup_boss_score_display(object);
	case 4:
		clear_object_flags();
		return return_value;
	case 8:
		return setup_boss_score_display_second(object);
	case 12:
		boss_rider_tick_timer(object);
		return return_value;
	}
	unreachable();
}

/* Sets up the boss's score display by reading animation and score data from the object, writing the
   score digit with priority, and incrementing the digit counter. */
uint32_t setup_boss_score_display(uint32_t object)
{
	uint8_t bcd_count = 0, digit_value = 0;
	uint32_t a3 = 0, a5 = 0, vram_base = 0;

	io_write32(object + 0x4Cu, TABLE32(animation_bases_007d22, (uint32_t)(int16_t)((uint32_t)io_read16(object + 0x76u) << 2)));
	a3 = TABLE32(data_007cea, (uint32_t)(int16_t)((uint32_t)io_read16(object + 0x22u) << 2));
	io_write8(object + 0x21u, 2u);
	io_write16(object + 0x50u, mem_read16(a3));
	a3 += 2u;
	io_write16(object + 0x54u, mem_read16(a3));
	io_write8(object + 6u, 0x80u);
	io_write8(object + 0x86u, 0x80u);
	a3 += 2u;
	vram_base = mem_read32(a3);
	r76 = mem_read16(a3 + 4u);
	bcd_count = 0u;
	digit_value = (uint8_t)(r76 & 0xFFu);
	a5 = write_single_digit_with_priority(digit_value, bcd_count, vram_base);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return a5;
}

/* Clears the object's flags or resets its state fields. */
void clear_object_flags(void)
{
}

/* Sets up a second boss score display, writing the score digit with priority, setting sprite attributes,
   and enabling a visibility flag. */
uint32_t setup_boss_score_display_second(uint32_t object)
{
	uint8_t bcd_count = 0, digit_value = 0;
	uint16_t d7 = 0;
	uint32_t a3 = 0, a5 = 0, vram_base = 0;

	d7 = (uint16_t)((uint32_t)io_read16(object + 0x22u) << 2);
	a3 = TABLE32(data_007cea, (uint32_t)(int16_t)d7) + 4u;
	vram_base = mem_read32(a3);
	r76 = mem_read16(a3 + 4u);
	bcd_count = mem_read8(TABLE32(data_0078c6, (uint32_t)(int16_t)d7));
	digit_value = (uint8_t)(r76 & 0xFFu);
	a5 = write_single_digit_with_priority(digit_value, bcd_count, vram_base);
	io_write8(object + 0x6Cu, 0x2Cu);
	io_write8(object + 0xECu, 0x2Cu);
	io_write8(object + 0x16u, io_read8(object + 0x16u) | 1u);
	io_write8(object + 0x96u, io_read8(object + 0x96u) | 1u);
	io_write8(object + 0x30u, 0xCu);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return a5;
}

/* Counts the object's timer down and, when it reaches one, clears two fields, sets a flag bit in two
   places and starts the object's next state. */
void boss_rider_tick_timer(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x30u);
	io_write8(object + 0x30u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x6Cu, 0u);
		io_write8(object + 0xECu, 0u);
		io_write8(object + 0x16u, io_read8(object + 0x16u) | 1u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) | 1u);
		io_write8(object + 0x31u, 1u);
	}
}

/* Dispatches an object command, loading the object's record or resetting its position depending on the
   command value. */
void dispatch_object_command(uint16_t command, uint32_t object)
{
	switch ((uint32_t)(int16_t)command)
	{
	case 0:
		load_object_record(object);
		return;
	case 4:
		reset_object_position();
		return;
	}
}

/* Loads the object's state from a record table indexed by the value at offset 0x22, copying speed,
   position and animation data into the object and incrementing its state counter. */
void load_object_record(uint32_t object)
{
	uint32_t a3 = 0;

	a3 = TABLE32(base_records_007dea, (uint32_t)(int16_t)((uint32_t)io_read16(object + 0x22u) << 2));
	io_write8(object + 0x21u, 1u);
	io_write8(object + 6u, (uint8_t)mem_read16(a3));
	a3 += 2u;
	io_write16(object + 0x50u, mem_read16(a3));
	a3 += 2u;
	io_write16(object + 0x54u, mem_read16(a3));
	io_write32(object + 0x4Cu, mem_read32(a3 + 2u));
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
}

/* Resets the object's position or movement state. */
void reset_object_position(void)
{
}

/* Dispatches an object event, initializing the object's default state, updating its state, or running a
   sub-action depending on the event value. */
void dispatch_object_event(uint16_t event, uint32_t object)
{
	switch ((uint32_t)(int16_t)event)
	{
	case 0:
		init_object_default_state(object);
		return;
	case 4:
		update_object_state();
		return;
	case 8:
		clear_object_offset_two(object);
		return;
	}
}

/* Sets the object to a default state with fixed speed values at offsets 0x50 and 0x54, assigns an
   animation table, sets the byte at offset 0x18 to one, and increments the state counter. */
void init_object_default_state(uint32_t object)
{
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0x86u, 0x40u);
	io_write16(object + 0x50u, 0x100u);
	io_write16(object + 0x54u, 0x68u);
	io_write32(object + 0x4Cu, animation_table_00801c_ADDRESS + 0x4u);
	io_write8(object + 0x18u, 1u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
}

/* Updates the object's current state or advances its logic. */
void update_object_state(void)
{
}

/* Writes zero to the word at offset two of the object, clearing it. */
void clear_object_offset_two(uint32_t object)
{
	io_write16(object + 2u, 0u);
}

/* Fills test-pattern layers of tile and sprite RAM based on the flag bits, then decrements the remaining
   test count. */
uint32_t fill_test_screen_layers(uint8_t flags, uint32_t destination)
{
	uint32_t d1 = 0, d2 = 0;

	clear_sprite_position_registers(&d1, &d2);
	if ((flags & 1u) != 0u)
	{
		destination = TILE_RAM + 0x1000u;
		destination = fill_screen_with_sprite_pattern(d1, d2, destination);
	}
	clear_sprite_position_registers(&d1, &d2);
	if ((flags & 2u) != 0u)
	{
		destination = TILE_RAM + 0x2000u;
		destination = fill_sprite_ram_pair(d1, d2, destination);
	}
	if ((flags & 4u) != 0u)
	{
		destination = TILE_RAM + 0x3000u;
		destination = fill_sprite_ram_pair(d1, d2, destination);
	}
	unk_104136--;
	return destination;
}

/* Zeros the sprite position register and sets the sprite offset register to a fixed pattern. */
void clear_sprite_position_registers(uint32_t *p_sprite_position, uint32_t *p_sprite_offset)
{
	*p_sprite_position = 0u;
	r67 = 0u;
	*p_sprite_offset = 0x10101010u;
	r70 = 0x10101010u;
}

/* Fills sprite RAM with a repeating colour pair, then clears a block of tile RAM by writing a fixed
   pattern at regular offsets. */
uint32_t fill_screen_with_sprite_pattern(uint32_t destination, uint32_t colour, uint32_t tile_ram_base)
{
	uint16_t count = 0;
	uint32_t d1 = 0, d2 = 0, word_one = 0;
	uint16_t t1 = 0;

	word_one = r67 & 0xFFFFu;
	colour = (colour & ~0xFFFFu) | (r70 & 0xFFFFu);
	r64 = 0xFu;
	r65 = 0xFu;
	fill_sprite_ram_words(word_one, colour, tile_ram_base);
	tile_ram_base = TILE_RAM;
	d1 = 0u;
	d2 = 0x90909090u;
	count = 0x1Fu;
	do
	{
		io_write8(tile_ram_base, d1 >> 24);
		io_write8(tile_ram_base + 2u, d1 >> 16);
		io_write8(tile_ram_base + 4u, d1 >> 8);
		io_write8(tile_ram_base + 6u, d1);
		io_write8(tile_ram_base + 1u, d2 >> 24);
		io_write8(tile_ram_base + 3u, d2 >> 16);
		io_write8(tile_ram_base + 5u, d2 >> 8);
		io_write8(tile_ram_base + 7u, d2);
		io_write8(tile_ram_base + 8u, d1 >> 24);
		io_write8(tile_ram_base + 0xAu, d1 >> 16);
		io_write8(tile_ram_base + 0xCu, d1 >> 8);
		io_write8(tile_ram_base + 0xEu, d1);
		io_write8(tile_ram_base + 9u, d2 >> 24);
		io_write8(tile_ram_base + 0xBu, d2 >> 16);
		io_write8(tile_ram_base + 0xDu, d2 >> 8);
		io_write8(tile_ram_base + 0xFu, d2);
		io_write8(tile_ram_base + 0x10u, d1 >> 24);
		io_write8(tile_ram_base + 0x12u, d1 >> 16);
		io_write8(tile_ram_base + 0x14u, d1 >> 8);
		io_write8(tile_ram_base + 0x16u, d1);
		io_write8(tile_ram_base + 0x11u, d2 >> 24);
		io_write8(tile_ram_base + 0x13u, d2 >> 16);
		io_write8(tile_ram_base + 0x15u, d2 >> 8);
		io_write8(tile_ram_base + 0x17u, d2);
		io_write8(tile_ram_base + 0x18u, d1 >> 8);
		io_write8(tile_ram_base + 0x1Au, d1);
		io_write8(tile_ram_base + 0x19u, d2 >> 8);
		io_write8(tile_ram_base + 0x1Bu, d2);
		io_write8(tile_ram_base + 0x64u, d1 >> 24);
		io_write8(tile_ram_base + 0x66u, d1 >> 16);
		io_write8(tile_ram_base + 0x68u, d1 >> 8);
		io_write8(tile_ram_base + 0x6Au, d1);
		io_write8(tile_ram_base + 0x65u, d2 >> 24);
		io_write8(tile_ram_base + 0x67u, d2 >> 16);
		io_write8(tile_ram_base + 0x69u, d2 >> 8);
		io_write8(tile_ram_base + 0x6Bu, d2);
		io_write8(tile_ram_base + 0x6Cu, d1 >> 24);
		io_write8(tile_ram_base + 0x6Eu, d1 >> 16);
		io_write8(tile_ram_base + 0x70u, d1 >> 8);
		io_write8(tile_ram_base + 0x72u, d1);
		io_write8(tile_ram_base + 0x6Du, d2 >> 24);
		io_write8(tile_ram_base + 0x6Fu, d2 >> 16);
		io_write8(tile_ram_base + 0x71u, d2 >> 8);
		io_write8(tile_ram_base + 0x73u, d2);
		io_write8(tile_ram_base + 0x74u, d1 >> 24);
		io_write8(tile_ram_base + 0x76u, d1 >> 16);
		io_write8(tile_ram_base + 0x78u, d1 >> 8);
		io_write8(tile_ram_base + 0x7Au, d1);
		io_write8(tile_ram_base + 0x75u, d2 >> 24);
		io_write8(tile_ram_base + 0x77u, d2 >> 16);
		io_write8(tile_ram_base + 0x79u, d2 >> 8);
		io_write8(tile_ram_base + 0x7Bu, d2);
		io_write8(tile_ram_base + 0x7Cu, d1 >> 8);
		io_write8(tile_ram_base + 0x7Eu, d1);
		io_write8(tile_ram_base + 0x7Du, d2 >> 8);
		io_write8(tile_ram_base + 0x7Fu, d2);
		t1 = count - 1u;
		count = t1;
		tile_ram_base += 0x80u;
	} while (t1 != 0xFFFFu);
	r74 = count;
	return tile_ram_base;
}

/* Fills a block of sprite RAM with a repeating pair of 32-bit words at the given destination and colour. */
uint32_t fill_sprite_ram_pair(uint32_t destination, uint32_t colour, uint32_t table)
{
	uint32_t word_one = 0;

	word_one = r67 & 0xFFFFu;
	colour = (colour & ~0xFFFFu) | (r70 & 0xFFFFu);
	r64 = 0xFu;
	r65 = 0xFu;
	return fill_sprite_ram_words(word_one, colour, table);
}

/* Fills a block of sprite RAM with a repeating pair of 32-bit words, writing each byte individually. */
uint32_t fill_sprite_ram_words(uint32_t word_one, uint32_t word_two, uint32_t destination)
{
	uint16_t t1 = 0;

	do
	{
		io_write8(destination - 8u, word_one >> 24);
		io_write8(destination - 6u, word_one >> 16);
		io_write8(destination - 4u, word_one >> 8);
		io_write8(destination - 2u, word_one);
		io_write8(destination - 7u, word_two >> 24);
		io_write8(destination - 5u, word_two >> 16);
		io_write8(destination - 3u, word_two >> 8);
		io_write8(destination - 1u, word_two);
		io_write8(destination - 0x10u, word_one >> 24);
		io_write8(destination - 0xEu, word_one >> 16);
		io_write8(destination - 0xCu, word_one >> 8);
		io_write8(destination - 0xAu, word_one);
		io_write8(destination - 0xFu, word_two >> 24);
		io_write8(destination - 0xDu, word_two >> 16);
		io_write8(destination - 0xBu, word_two >> 8);
		io_write8(destination - 9u, word_two);
		io_write8(destination - 0x18u, word_one >> 24);
		io_write8(destination - 0x16u, word_one >> 16);
		io_write8(destination - 0x14u, word_one >> 8);
		io_write8(destination - 0x12u, word_one);
		io_write8(destination - 0x17u, word_two >> 24);
		io_write8(destination - 0x15u, word_two >> 16);
		io_write8(destination - 0x13u, word_two >> 8);
		io_write8(destination - 0x11u, word_two);
		io_write8(destination - 0x20u, word_one >> 24);
		io_write8(destination - 0x1Eu, word_one >> 16);
		io_write8(destination - 0x1Cu, word_one >> 8);
		io_write8(destination - 0x1Au, word_one);
		io_write8(destination - 0x1Fu, word_two >> 24);
		io_write8(destination - 0x1Du, word_two >> 16);
		io_write8(destination - 0x1Bu, word_two >> 8);
		io_write8(destination - 0x19u, word_two);
		io_write8(destination - 0x28u, word_one >> 24);
		io_write8(destination - 0x26u, word_one >> 16);
		io_write8(destination - 0x24u, word_one >> 8);
		io_write8(destination - 0x22u, word_one);
		io_write8(destination - 0x27u, word_two >> 24);
		io_write8(destination - 0x25u, word_two >> 16);
		io_write8(destination - 0x23u, word_two >> 8);
		io_write8(destination - 0x21u, word_two);
		io_write8(destination - 0x30u, word_one >> 24);
		io_write8(destination - 0x2Eu, word_one >> 16);
		io_write8(destination - 0x2Cu, word_one >> 8);
		io_write8(destination - 0x2Au, word_one);
		io_write8(destination - 0x2Fu, word_two >> 24);
		io_write8(destination - 0x2Du, word_two >> 16);
		io_write8(destination - 0x2Bu, word_two >> 8);
		io_write8(destination - 0x29u, word_two);
		io_write8(destination - 0x38u, word_one >> 24);
		io_write8(destination - 0x36u, word_one >> 16);
		io_write8(destination - 0x34u, word_one >> 8);
		io_write8(destination - 0x32u, word_one);
		io_write8(destination - 0x37u, word_two >> 24);
		io_write8(destination - 0x35u, word_two >> 16);
		io_write8(destination - 0x33u, word_two >> 8);
		io_write8(destination - 0x31u, word_two);
		io_write8(destination - 0x40u, word_one >> 24);
		io_write8(destination - 0x3Eu, word_one >> 16);
		io_write8(destination - 0x3Cu, word_one >> 8);
		io_write8(destination - 0x3Au, word_one);
		io_write8(destination - 0x3Fu, word_two >> 24);
		io_write8(destination - 0x3Du, word_two >> 16);
		io_write8(destination - 0x3Bu, word_two >> 8);
		io_write8(destination - 0x39u, word_two);
		io_write8(destination - 0x48u, word_one >> 24);
		io_write8(destination - 0x46u, word_one >> 16);
		io_write8(destination - 0x44u, word_one >> 8);
		io_write8(destination - 0x42u, word_one);
		io_write8(destination - 0x47u, word_two >> 24);
		io_write8(destination - 0x45u, word_two >> 16);
		io_write8(destination - 0x43u, word_two >> 8);
		io_write8(destination - 0x41u, word_two);
		io_write8(destination - 0x50u, word_one >> 24);
		io_write8(destination - 0x4Eu, word_one >> 16);
		io_write8(destination - 0x4Cu, word_one >> 8);
		io_write8(destination - 0x4Au, word_one);
		io_write8(destination - 0x4Fu, word_two >> 24);
		io_write8(destination - 0x4Du, word_two >> 16);
		io_write8(destination - 0x4Bu, word_two >> 8);
		io_write8(destination - 0x49u, word_two);
		io_write8(destination - 0x58u, word_one >> 24);
		io_write8(destination - 0x56u, word_one >> 16);
		io_write8(destination - 0x54u, word_one >> 8);
		io_write8(destination - 0x52u, word_one);
		io_write8(destination - 0x57u, word_two >> 24);
		io_write8(destination - 0x55u, word_two >> 16);
		io_write8(destination - 0x53u, word_two >> 8);
		io_write8(destination - 0x51u, word_two);
		io_write8(destination - 0x60u, word_one >> 24);
		io_write8(destination - 0x5Eu, word_one >> 16);
		io_write8(destination - 0x5Cu, word_one >> 8);
		io_write8(destination - 0x5Au, word_one);
		io_write8(destination - 0x5Fu, word_two >> 24);
		io_write8(destination - 0x5Du, word_two >> 16);
		io_write8(destination - 0x5Bu, word_two >> 8);
		io_write8(destination - 0x59u, word_two);
		io_write8(destination - 0x68u, word_one >> 24);
		io_write8(destination - 0x66u, word_one >> 16);
		io_write8(destination - 0x64u, word_one >> 8);
		io_write8(destination - 0x62u, word_one);
		io_write8(destination - 0x67u, word_two >> 24);
		io_write8(destination - 0x65u, word_two >> 16);
		io_write8(destination - 0x63u, word_two >> 8);
		io_write8(destination - 0x61u, word_two);
		io_write8(destination - 0x70u, word_one >> 24);
		io_write8(destination - 0x6Eu, word_one >> 16);
		io_write8(destination - 0x6Cu, word_one >> 8);
		io_write8(destination - 0x6Au, word_one);
		io_write8(destination - 0x6Fu, word_two >> 24);
		io_write8(destination - 0x6Du, word_two >> 16);
		io_write8(destination - 0x6Bu, word_two >> 8);
		io_write8(destination - 0x69u, word_two);
		io_write8(destination - 0x78u, word_one >> 24);
		io_write8(destination - 0x76u, word_one >> 16);
		io_write8(destination - 0x74u, word_one >> 8);
		io_write8(destination - 0x72u, word_one);
		io_write8(destination - 0x77u, word_two >> 24);
		io_write8(destination - 0x75u, word_two >> 16);
		io_write8(destination - 0x73u, word_two >> 8);
		io_write8(destination - 0x71u, word_two);
		io_write8(destination - 0x80u, word_one >> 24);
		io_write8(destination - 0x7Eu, word_one >> 16);
		io_write8(destination - 0x7Cu, word_one >> 8);
		io_write8(destination - 0x7Au, word_one);
		io_write8(destination - 0x7Fu, word_two >> 24);
		io_write8(destination - 0x7Du, word_two >> 16);
		io_write8(destination - 0x7Bu, word_two >> 8);
		io_write8(destination - 0x79u, word_two);
		io_write8(destination - 0x88u, word_one >> 24);
		io_write8(destination - 0x86u, word_one >> 16);
		io_write8(destination - 0x84u, word_one >> 8);
		io_write8(destination - 0x82u, word_one);
		io_write8(destination - 0x87u, word_two >> 24);
		io_write8(destination - 0x85u, word_two >> 16);
		io_write8(destination - 0x83u, word_two >> 8);
		io_write8(destination - 0x81u, word_two);
		io_write8(destination - 0x90u, word_one >> 24);
		io_write8(destination - 0x8Eu, word_one >> 16);
		io_write8(destination - 0x8Cu, word_one >> 8);
		io_write8(destination - 0x8Au, word_one);
		io_write8(destination - 0x8Fu, word_two >> 24);
		io_write8(destination - 0x8Du, word_two >> 16);
		io_write8(destination - 0x8Bu, word_two >> 8);
		io_write8(destination - 0x89u, word_two);
		io_write8(destination - 0x98u, word_one >> 24);
		io_write8(destination - 0x96u, word_one >> 16);
		io_write8(destination - 0x94u, word_one >> 8);
		io_write8(destination - 0x92u, word_one);
		io_write8(destination - 0x97u, word_two >> 24);
		io_write8(destination - 0x95u, word_two >> 16);
		io_write8(destination - 0x93u, word_two >> 8);
		io_write8(destination - 0x91u, word_two);
		io_write8(destination - 0xA0u, word_one >> 24);
		io_write8(destination - 0x9Eu, word_one >> 16);
		io_write8(destination - 0x9Cu, word_one >> 8);
		io_write8(destination - 0x9Au, word_one);
		io_write8(destination - 0x9Fu, word_two >> 24);
		io_write8(destination - 0x9Du, word_two >> 16);
		io_write8(destination - 0x9Bu, word_two >> 8);
		io_write8(destination - 0x99u, word_two);
		io_write8(destination - 0xA8u, word_one >> 24);
		io_write8(destination - 0xA6u, word_one >> 16);
		io_write8(destination - 0xA4u, word_one >> 8);
		io_write8(destination - 0xA2u, word_one);
		io_write8(destination - 0xA7u, word_two >> 24);
		io_write8(destination - 0xA5u, word_two >> 16);
		io_write8(destination - 0xA3u, word_two >> 8);
		io_write8(destination - 0xA1u, word_two);
		io_write8(destination - 0xB0u, word_one >> 24);
		io_write8(destination - 0xAEu, word_one >> 16);
		io_write8(destination - 0xACu, word_one >> 8);
		io_write8(destination - 0xAAu, word_one);
		io_write8(destination - 0xAFu, word_two >> 24);
		io_write8(destination - 0xADu, word_two >> 16);
		io_write8(destination - 0xABu, word_two >> 8);
		io_write8(destination - 0xA9u, word_two);
		io_write8(destination - 0xB8u, word_one >> 24);
		io_write8(destination - 0xB6u, word_one >> 16);
		io_write8(destination - 0xB4u, word_one >> 8);
		io_write8(destination - 0xB2u, word_one);
		io_write8(destination - 0xB7u, word_two >> 24);
		io_write8(destination - 0xB5u, word_two >> 16);
		io_write8(destination - 0xB3u, word_two >> 8);
		io_write8(destination - 0xB1u, word_two);
		io_write8(destination - 0xC0u, word_one >> 24);
		io_write8(destination - 0xBEu, word_one >> 16);
		io_write8(destination - 0xBCu, word_one >> 8);
		io_write8(destination - 0xBAu, word_one);
		io_write8(destination - 0xBFu, word_two >> 24);
		io_write8(destination - 0xBDu, word_two >> 16);
		io_write8(destination - 0xBBu, word_two >> 8);
		io_write8(destination - 0xB9u, word_two);
		io_write8(destination - 0xC8u, word_one >> 24);
		io_write8(destination - 0xC6u, word_one >> 16);
		io_write8(destination - 0xC4u, word_one >> 8);
		io_write8(destination - 0xC2u, word_one);
		io_write8(destination - 0xC7u, word_two >> 24);
		io_write8(destination - 0xC5u, word_two >> 16);
		io_write8(destination - 0xC3u, word_two >> 8);
		io_write8(destination - 0xC1u, word_two);
		io_write8(destination - 0xD0u, word_one >> 24);
		io_write8(destination - 0xCEu, word_one >> 16);
		io_write8(destination - 0xCCu, word_one >> 8);
		io_write8(destination - 0xCAu, word_one);
		io_write8(destination - 0xCFu, word_two >> 24);
		io_write8(destination - 0xCDu, word_two >> 16);
		io_write8(destination - 0xCBu, word_two >> 8);
		io_write8(destination - 0xC9u, word_two);
		io_write8(destination - 0xD8u, word_one >> 24);
		io_write8(destination - 0xD6u, word_one >> 16);
		io_write8(destination - 0xD4u, word_one >> 8);
		io_write8(destination - 0xD2u, word_one);
		io_write8(destination - 0xD7u, word_two >> 24);
		io_write8(destination - 0xD5u, word_two >> 16);
		io_write8(destination - 0xD3u, word_two >> 8);
		io_write8(destination - 0xD1u, word_two);
		io_write8(destination - 0xE0u, word_one >> 24);
		io_write8(destination - 0xDEu, word_one >> 16);
		io_write8(destination - 0xDCu, word_one >> 8);
		io_write8(destination - 0xDAu, word_one);
		io_write8(destination - 0xDFu, word_two >> 24);
		io_write8(destination - 0xDDu, word_two >> 16);
		io_write8(destination - 0xDBu, word_two >> 8);
		io_write8(destination - 0xD9u, word_two);
		io_write8(destination - 0xE8u, word_one >> 24);
		io_write8(destination - 0xE6u, word_one >> 16);
		io_write8(destination - 0xE4u, word_one >> 8);
		io_write8(destination - 0xE2u, word_one);
		io_write8(destination - 0xE7u, word_two >> 24);
		io_write8(destination - 0xE5u, word_two >> 16);
		io_write8(destination - 0xE3u, word_two >> 8);
		io_write8(destination - 0xE1u, word_two);
		io_write8(destination - 0xF0u, word_one >> 24);
		io_write8(destination - 0xEEu, word_one >> 16);
		io_write8(destination - 0xECu, word_one >> 8);
		io_write8(destination - 0xEAu, word_one);
		io_write8(destination - 0xEFu, word_two >> 24);
		io_write8(destination - 0xEDu, word_two >> 16);
		io_write8(destination - 0xEBu, word_two >> 8);
		io_write8(destination - 0xE9u, word_two);
		io_write8(destination - 0xF8u, word_one >> 24);
		io_write8(destination - 0xF6u, word_one >> 16);
		io_write8(destination - 0xF4u, word_one >> 8);
		io_write8(destination - 0xF2u, word_one);
		io_write8(destination - 0xF7u, word_two >> 24);
		io_write8(destination - 0xF5u, word_two >> 16);
		io_write8(destination - 0xF3u, word_two >> 8);
		io_write8(destination - 0xF1u, word_two);
		io_write8(destination - 0x100u, word_one >> 24);
		io_write8(destination - 0xFEu, word_one >> 16);
		io_write8(destination - 0xFCu, word_one >> 8);
		io_write8(destination - 0xFAu, word_one);
		io_write8(destination - 0xFFu, word_two >> 24);
		io_write8(destination - 0xFDu, word_two >> 16);
		io_write8(destination - 0xFBu, word_two >> 8);
		io_write8(destination - 0xF9u, word_two);
		destination -= 0x100u;
		t1 = ((r64 & 0xFFu) | (r65 & 0xFF00u)) - 1u;
		r64 = t1;
		r65 = r64;
	} while (t1 != 0xFFFFu);
	return destination;
}

/* Writes score digits from a text table into the destination buffer, converting digit characters and
   handling special control codes. */
uint32_t render_score_digits(uint16_t text_number)
{
	uint8_t d6 = 0, d7 = 0;
	uint32_t a4 = 0, a6 = 0;

	text_number = (uint16_t)((uint32_t)text_number << 2);
	if ((text_number & 0x200u) != 0u)
	{
		a6 = TABLE32(game_texts, text_number & 0x1FFu);
		d7 = unk_104130;
		for (;;)
		{
			a4 = mem_read32(a6);
			a6 += 4u;
			for (;;)
			{
				d6 = mem_read8(a6);
				a6++;
				if (d6 == 0x3Fu)
				{
					r52 = a4;
					r82 = d6;
					return a6;
				}
				if (d6 == 0x2Fu)
					break;
				mem_write8(a4, d7);
				a4++;
				mem_write8(a4, 0x10u);
				a4++;
			}
		}
	}
	a6 = TABLE32(game_texts, text_number);
	d7 = unk_104130;
	for (;;)
	{
		a4 = mem_read32(a6);
		a6 += 4u;
		for (;;)
		{
			d6 = mem_read8(a6);
			a6++;
			if (d6 == 0x3Fu)
			{
				r52 = a4;
				r82 = d6;
				return a6;
			}
			if (d6 == 0x2Fu)
				break;
			if (d6 == 0x5Bu)
			{
				mem_write8(a4, d7 | 1u);
				a4++;
				mem_write8(a4, 0xEDu);
				a4++;
				continue;
			}
			mem_write8(a4, d7);
			a4++;
			mem_write8(a4, d6 - 0x30u);
			a4++;
		}
	}
	unreachable();
}

/* Sets the palette value used when rendering score digits. */
void set_score_digit_palette(uint8_t palette_value)
{
	unk_104130 = palette_value;
}

/* Sets a secondary value stored alongside the score digit palette. */
void set_score_extra_value(uint8_t value)
{
	unk_104131 = value;
}

/* For each active score slot set by the flags in score_flags, selects the slot index and calls the
   score-adding routine to update the display. */
void update_bonus_score_display(uint8_t score_flags, uint32_t *p_slot_count, uint32_t *p_next_slot, uint32_t *p_font_table, uint32_t *p_tile_output, uint32_t *p_record_table)
{
	uint8_t slot_count = (uint8_t)*p_slot_count;
	uint16_t d4 = 0;
	uint32_t ignored = 0;

	if (unk_10418C != 0u)
	{
		slot_count = (uint8_t)score_flags;
		d4 = 0u;
		if ((slot_count & 0x10u) != 0u)
		{
			r76 = d4;
			add_score_to_display(slot_count, &ignored, p_font_table, p_tile_output, p_record_table);
		}
		d4 = 1u;
		if ((slot_count & 0x20u) != 0u)
		{
			r76 = d4;
			add_score_to_display(slot_count, &ignored, p_font_table, p_tile_output, p_record_table);
		}
		d4 = 2u;
		if ((slot_count & 0x40u) != 0u)
		{
			r76 = d4;
			add_score_to_display(slot_count, &ignored, p_font_table, p_tile_output, p_record_table);
		}
		*p_next_slot = 3u;
		r76 = 3u;
		if ((slot_count & 0x80u) != 0u)
			add_score_to_display(slot_count, p_next_slot, p_font_table, p_tile_output, p_record_table);
	}
	*p_slot_count = (*p_slot_count & 0xFFFFFF00u) | slot_count;
}

/* Adds the BCD score digits from the data table into the display buffer using BCD addition, then redraws
   the score entry if the running total changed. */
void add_score_to_display(uint8_t score_flags, uint32_t *p_slot_index, uint32_t *p_font_table, uint32_t *p_tile_output, uint32_t *p_record_table)
{
	uint32_t tile_output = *p_tile_output;
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0;
	uint32_t a4 = 0, a5 = 0, d7_2 = 0;
	uint8_t t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0;
	uint16_t t1 = 0;

	t1 = score_flags & 0xFu;
	d7 = t1;
	if (t1 == 0u)
		return;
	extend = 0u;
	a5 = data_009b8e[d7 & 0x3FFFu] - 1u;
	t2 = mem_read8(a5);
	a4 = TABLE32(data_0087b6, (uint32_t)(int16_t)(r76 << 2)) + 3u;
	t3 = mem_read8(a4);
	t4 = m68k_abcd(t3, t2, extend);
	carry = m68k_abcd_cy(t3, t2, extend);
	extend = carry;
	mem_write8(a4, t4);
	a5--;
	t5 = mem_read8(a5);
	a4--;
	t6 = mem_read8(a4);
	t7 = m68k_abcd(t6, t5, extend);
	carry = m68k_abcd_cy(t6, t5, extend);
	extend = carry;
	mem_write8(a4, t7);
	a5--;
	t8 = mem_read8(a5);
	a4--;
	t9 = mem_read8(a4);
	t10 = m68k_abcd(t9, t8, extend);
	carry = m68k_abcd_cy(t9, t8, extend);
	extend = carry;
	mem_write8(a4, t10);
	a4--;
	mem_write8(a4, m68k_abcd(mem_read8(a4), mem_read8(a5 - 1u), extend));
	if (mem_read8(a4) >= 0x10u)
		mem_write32(a4, 0x9999990u);
	d7_2 = mem_read32(a4);
	*p_record_table = unk_104120_ADDRESS;
	if (d7_2 <= unk_104120)
	{
		*p_slot_index = r76 & 0xFFu;
		*p_tile_output = a5;
		draw_score_entry(p_slot_index, p_font_table, p_tile_output, p_record_table);
		return;
	}
	unk_104120 = d7_2;
	*p_slot_index = r76 & 0xFFu;
	*p_tile_output = a5;
	draw_score_entry(p_slot_index, p_font_table, p_tile_output, p_record_table);
}

/* Dispatches to the correct score-entry drawing routine based on the slot index to render a single
   player's score on screen. */
void draw_score_entry(uint32_t *p_slot_index, uint32_t *p_font_table, uint32_t *p_tile_output, uint32_t *p_record_table)
{
	r84 = 0u;
	switch ((uint8_t)*p_slot_index)
	{
	case 0:
		draw_first_score_entry(p_slot_index, p_font_table, p_tile_output, p_record_table);
		return;
	case 1:
		draw_second_score_entry(p_slot_index, p_font_table, p_tile_output, p_record_table);
		return;
	case 2:
		draw_third_player_score(p_slot_index, p_font_table, p_tile_output, p_record_table);
		return;
	case 3:
		draw_fourth_player_score(p_slot_index, p_font_table, p_tile_output, p_record_table);
		return;
	}
}

/* Draws the first high-score entry at tile RAM offset 0x19E using the first score record table. */
void draw_first_score_entry(uint32_t *p_glyph_count, uint32_t *p_font_table, uint32_t *p_output_slot, uint32_t *p_record)
{
	uint32_t vram_position = 0;

	*p_record = unk_104206_ADDRESS;
	vram_position = TILE_RAM + 0x19Eu;
	r52 = TILE_RAM + 0x19Eu;
	draw_score_digits_with_glyphs(vram_position, *p_record, p_glyph_count, p_font_table, p_output_slot);
}

/* Draws the second high-score entry at tile RAM offset 0x1B0 using the second score record table. */
void draw_second_score_entry(uint32_t *p_glyph_count, uint32_t *p_font_table, uint32_t *p_output_slot, uint32_t *p_record)
{
	uint32_t vram_position = 0;

	*p_record = unk_104246_ADDRESS;
	vram_position = TILE_RAM + 0x1B0u;
	r52 = TILE_RAM + 0x1B0u;
	draw_score_digits_with_glyphs(vram_position, *p_record, p_glyph_count, p_font_table, p_output_slot);
}

/* Draws the third player's score entry using the third player's record at the third player's tile
   position. */
void draw_third_player_score(uint32_t *p_glyph_count, uint32_t *p_font_table, uint32_t *p_output_slot, uint32_t *p_score_record)
{
	uint32_t vram_position = 0;

	*p_score_record = unk_104286_ADDRESS;
	vram_position = TILE_RAM + 0x1C2u;
	r52 = TILE_RAM + 0x1C2u;
	draw_score_digits_with_glyphs(vram_position, *p_score_record, p_glyph_count, p_font_table, p_output_slot);
}

/* Draws the fourth player's score entry using the fourth player's record at the fourth player's tile
   position. */
void draw_fourth_player_score(uint32_t *p_glyph_count, uint32_t *p_font_table, uint32_t *p_output_slot, uint32_t *p_score_record)
{
	uint32_t vram_position = 0;

	*p_score_record = unk_1042C6_ADDRESS;
	vram_position = TILE_RAM + 0x1D4u;
	r52 = TILE_RAM + 0x1D4u;
	draw_score_digits_with_glyphs(vram_position, *p_score_record, p_glyph_count, p_font_table, p_output_slot);
}

/* Unused: Draws a score entry for the first player's record at the first player's tile position. */
void unreached_008796(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, record = 0, vram_position = 0;

	record = unk_104120_ADDRESS;
	vram_position = TILE_RAM + 0x1B8u;
	r52 = TILE_RAM + 0x1B8u;
	draw_score_digits_with_glyphs(vram_position, record, &ignored, &ignored_2, &ignored_3);
}

/* Writes each digit of the record into the buffer, substituting a blank digit pair for any zero nibble,
   then appends a terminator. */
void draw_record_digits_with_blanks(uint32_t buffer, uint32_t record)
{
	uint8_t digit = 0;

	buffer += 2u;
	if ((mem_read8(record) & 0xFu) != 0u)
	{
		draw_boss_score_record(buffer, record);
		return;
	}
	buffer = write_blank_digit_pair(buffer);
	if (mem_read8(record + 1u) >> 4 != 0u)
	{
		draw_boss_score_digits(buffer, record);
		return;
	}
	buffer = write_blank_digit_pair(buffer);
	if ((mem_read8(record + 1u) & 0xFu) != 0u)
	{
		write_score_digit(buffer, record);
		return;
	}
	buffer = write_blank_digit_pair(buffer);
	if (mem_read8(record + 2u) >> 4 != 0u)
	{
		draw_score_digit_pair(buffer, record);
		return;
	}
	buffer = write_blank_digit_pair(buffer);
	if ((mem_read8(record + 2u) & 0xFu) != 0u)
	{
		digit = mem_read8(record + 2u) & 0xFu;
		buffer = write_score_digit_pair(digit, buffer);
	}
	else
		buffer = write_blank_digit_pair(buffer);
	mem_write8(buffer, 1u);
	mem_write8(buffer + 1u, 0x7Fu);
}

/* Unused: Writes the high nibble of the record as a digit pair into the buffer, then draws the full boss
   score record. */
void unreached_00880c(uint32_t buffer, uint32_t record)
{
	uint8_t digit = 0;

	digit = mem_read8(record) >> 4;
	buffer = write_score_digit_pair(digit, buffer);
	draw_boss_score_record(buffer, record);
}

/* Writes the low nibble of the record as a score digit pair, then draws the full two-digit boss score
   from the record. */
void draw_boss_score_record(uint32_t buffer, uint32_t record)
{
	uint8_t digit = 0;

	digit = mem_read8(record) & 0xFu;
	buffer = write_score_digit_pair(digit, buffer);
	draw_boss_score_digits(buffer, record);
}

/* Writes the high nibble of the source byte as a score digit pair into the buffer, then draws the full
   two-digit score from the source. */
void draw_boss_score_digits(uint32_t buffer, uint32_t source)
{
	uint8_t digit = 0;

	digit = mem_read8(source + 1u) >> 4;
	buffer = write_score_digit_pair(digit, buffer);
	write_score_digit(buffer, source);
}

/* Writes a single score digit from the source into the buffer, then draws a two-digit score pair from
   the same source. */
void write_score_digit(uint32_t buffer, uint32_t source)
{
	uint8_t digit = 0;

	digit = mem_read8(source + 1u) & 0xFu;
	buffer = write_score_digit_pair(digit, buffer);
	draw_score_digit_pair(buffer, source);
}

/* Reads two nibbles from the source byte and writes them as a two-digit score pair into the buffer, then
   appends a terminator. */
void draw_score_digit_pair(uint32_t buffer, uint32_t source)
{
	uint8_t digit = 0;

	digit = mem_read8(source + 2u) >> 4;
	buffer = write_score_digit_pair(digit, buffer);
	digit = mem_read8(source + 2u) & 0xFu;
	buffer = write_score_digit_pair(digit, buffer);
	mem_write8(buffer, 1u);
	mem_write8(buffer + 1u, 0x7Fu);
}

/* Writes a single blank digit pair (value sixteen) into the buffer and returns the advanced buffer
   pointer. */
uint32_t write_blank_digit_pair(uint32_t buffer)
{
	uint8_t digit = 0;

	digit = 0x10u;
	return write_score_digit_pair(digit, buffer);
}

/* Writes a two-byte score digit pair into the buffer and advances the buffer pointer. */
uint32_t write_score_digit_pair(uint8_t digit, uint32_t buffer)
{
	mem_write8(buffer, 0u);
	buffer++;
	mem_write8(buffer, digit);
	buffer++;
	return buffer;
}

/* Draws a score entry by placing priority glyphs and individual glyph digits from the record at
   successive VRAM positions until all nibbles are consumed. */
void draw_score_digits_with_glyphs(uint32_t vram_position, uint32_t record, uint32_t *p_glyph_count, uint32_t *p_font_table, uint32_t *p_output_slot)
{
	uint8_t index = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	if ((mem_read8(record) & 0xFu) != 0u)
	{
		vram_position = draw_single_glyph(vram_position);
		draw_score_entry_line(vram_position, record, p_font_table, p_output_slot);
		return;
	}
	if (mem_read8(record + 1u) >> 4 != 0u)
	{
		vram_position = draw_single_glyph(vram_position);
		draw_glyph_and_score_digits(vram_position, record, p_font_table, p_output_slot);
		return;
	}
	draw_priority_glyph(p_glyph_count, &vram_position);
	if ((mem_read8(record + 1u) & 0xFu) != 0u)
	{
		vram_position = draw_single_glyph(vram_position);
		draw_glyph_and_score(vram_position, record, p_font_table, p_output_slot);
		return;
	}
	draw_priority_glyph(p_glyph_count, &vram_position);
	if (mem_read8(record + 2u) >> 4 != 0u)
	{
		vram_position = draw_single_glyph(vram_position);
		draw_score_with_glyph(vram_position, record, p_font_table, p_output_slot);
		return;
	}
	draw_priority_glyph(p_glyph_count, &vram_position);
	if ((mem_read8(record + 2u) & 0xFu) != 0u)
	{
		vram_position = draw_single_glyph(vram_position);
		draw_glyph_digits(vram_position, record, p_font_table, p_output_slot);
		return;
	}
	draw_priority_glyph(p_glyph_count, &vram_position);
	if (mem_read8(record + 3u) >> 4 != 0u)
	{
		vram_position = draw_single_glyph(vram_position);
		index = mem_read8(record + 3u) >> 4;
		draw_glyph_with_slot(index, &ignored, &vram_position, &ignored_2);
	}
	else
	{
		draw_priority_glyph(p_glyph_count, &vram_position);
		vram_position = draw_single_glyph(vram_position);
	}
	index = mem_read8(record + 3u) & 0xFu;
	draw_glyph_with_slot(index, p_font_table, &vram_position, p_output_slot);
}

/* Unused: Draws a single glyph from the record's high nibble followed by the score entry line at the
   given VRAM position. */
void unreached_0088b0(uint32_t vram_position, uint32_t record)
{
	uint8_t index = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	vram_position = draw_single_glyph(vram_position);
	index = mem_read8(record) >> 4;
	draw_glyph_with_slot(index, &ignored, &vram_position, &ignored_2);
	draw_score_entry_line(vram_position, record, &ignored, &ignored_2);
}

/* Draws a single glyph from the record's low nibble followed by the score digits at the given VRAM
   position. */
void draw_score_entry_line(uint32_t vram_position, uint32_t record, uint32_t *p_font_table, uint32_t *p_output_slot)
{
	uint8_t index = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	index = mem_read8(record) & 0xFu;
	draw_glyph_with_slot(index, &ignored, &vram_position, &ignored_2);
	draw_glyph_and_score_digits(vram_position, record, p_font_table, p_output_slot);
}

/* Draws a glyph from the record's high nibble followed by the score digits at the given VRAM position. */
void draw_glyph_and_score_digits(uint32_t vram_position, uint32_t record, uint32_t *p_font_table, uint32_t *p_output_slot)
{
	uint8_t index = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	index = mem_read8(record + 1u) >> 4;
	draw_glyph_with_slot(index, &ignored, &vram_position, &ignored_2);
	draw_glyph_and_score(vram_position, record, p_font_table, p_output_slot);
}

/* Draws a glyph from the record's low nibble at the VRAM position, then draws the score glyphs using the
   font table and output slot. */
void draw_glyph_and_score(uint32_t vram_position, uint32_t record, uint32_t *p_font_table, uint32_t *p_output_slot)
{
	uint8_t index = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	index = mem_read8(record + 1u) & 0xFu;
	draw_glyph_with_slot(index, &ignored, &vram_position, &ignored_2);
	draw_score_with_glyph(vram_position, record, p_font_table, p_output_slot);
}

/* Draws a glyph from the record's high nibble, then draws three glyph digits from the record using the
   passed font table and output slot. */
void draw_score_with_glyph(uint32_t vram_position, uint32_t record, uint32_t *p_font_table, uint32_t *p_output_slot)
{
	uint8_t index = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	index = mem_read8(record + 2u) >> 4;
	draw_glyph_with_slot(index, &ignored, &vram_position, &ignored_2);
	draw_glyph_digits(vram_position, record, p_font_table, p_output_slot);
}

/* Draws three glyph digits from a packed data record at the tile RAM base, passing the slot and font
   table through to the last glyph. */
void draw_glyph_digits(uint32_t vram_base, uint32_t digit_data, uint32_t *p_output_slot, uint32_t *p_font_table)
{
	uint8_t index = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	index = mem_read8(digit_data + 2u) & 0xFu;
	draw_glyph_with_slot(index, &ignored, &vram_base, &ignored_2);
	index = mem_read8(digit_data + 3u) >> 4;
	draw_glyph_with_slot(index, &ignored, &vram_base, &ignored_2);
	index = mem_read8(digit_data + 3u) & 0xFu;
	draw_glyph_with_slot(index, p_output_slot, &vram_base, p_font_table);
}

/* Draws a single text glyph at the given VRAM base using the first entry of the font table. */
uint32_t draw_single_glyph(uint32_t vram_base)
{
	uint8_t d4 = 0, d5 = 0, d6 = 0;
	uint16_t d5_2 = 0;
	uint32_t data_table = 0;

	d6 = 0x2Eu;
	d4 = 0u;
	d5 = 0u;
	d5_2 = 0u;
	data_table = font_table_0090e4[d5_2 / 4u];
	r76 = (uint8_t)((uint32_t)d4 << 5);
	d6 = (uint8_t)d6;
	return draw_sprite_or_glyph((uint8_t)d5_2, d6, vram_base, data_table);
}

/* Draws a single glyph at the VRAM base using the font table, and returns the slot index through the
   slot pointer. */
void draw_glyph_with_slot(uint8_t index, uint32_t *p_slot, uint32_t *p_vram_base, uint32_t *p_font_table)
{
	uint8_t d4 = 0, d5 = 0;
	uint32_t d5_2 = 0;

	d4 = 0u;
	d5 = 0u;
	d5_2 = 0u;
	d5_2 = (uint16_t)(d5_2 << 2);
	*p_font_table = font_table_0090e4[d5_2 / 4u];
	r76 = (uint8_t)((uint32_t)d4 << 5);
	index = (uint8_t)index;
	r79 = d5_2;
	*p_vram_base = draw_sprite_or_glyph((uint8_t)d5_2, index, *p_vram_base, *p_font_table);
	*p_slot = d5_2;
}

/* Draws a single glyph with priority 0x10 at the VRAM base, using the first font table entry and the
   given count. */
void draw_priority_glyph(uint32_t *p_count, uint32_t *p_vram_base)
{
	uint8_t d5 = 0, d6 = 0;
	uint16_t d5_2 = 0;
	uint32_t data_table = 0;

	d5 = 0u;
	d6 = 0x10u;
	*p_count = 0u;
	d5_2 = 0u;
	data_table = font_table_0090e4[d5_2 / 4u];
	r76 = (uint8_t)(*p_count << 5);
	d6 = (uint8_t)d6;
	*p_vram_base = draw_sprite_or_glyph((uint8_t)d5_2, d6, *p_vram_base, data_table);
}

/* Clears cached score or display state for players selected by the flag bits. */
void reset_score_caches(uint8_t flags)
{
	if ((flags & 1u) != 0u)
		unk_104206 = 0u;
	if ((flags & 2u) != 0u)
		unk_104246 = 0u;
	if ((flags & 4u) != 0u)
		unk_104286 = 0u;
	if ((flags & 8u) != 0u)
		unk_1042C6 = 0u;
	if ((flags & 0x10u) != 0u)
		unk_104120 = 0u;
}

/* Writes four word-map rows into tile RAM for the scoreboard, then draws the active players' score
   entries using the font table. */
void draw_scoreboard_entries(uint8_t player_flags, uint32_t *p_output_slot, uint32_t *p_score_record)
{
	uint8_t d4 = 0;
	uint32_t buffer = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, source_ptr = 0;

	if ((player_flags & 1u) == 0u)
	{
		d4 = unk_104170;
		r76 = (r76 & ~0xFFu) | d4;
	}
	else
	{
		d4 = 0xFu;
		r76 = (r76 & ~0xFFu) | 0xFu;
	}
	source_ptr = word_map_008a28_ADDRESS;
	buffer = TILE_RAM + 0x11Cu;
	r52 = TILE_RAM + 0x11Cu;
	write_score_display_pairs(buffer, &source_ptr, &ignored);
	source_ptr = word_map_008a64_ADDRESS;
	buffer = TILE_RAM + 0x12Eu;
	r52 = TILE_RAM + 0x12Eu;
	write_score_display_pairs(buffer, &source_ptr, &ignored);
	source_ptr = word_map_008aa0_ADDRESS;
	buffer = TILE_RAM + 0x140u;
	r52 = TILE_RAM + 0x140u;
	write_score_display_pairs(buffer, &source_ptr, &ignored);
	*p_output_slot = word_map_008adc_ADDRESS;
	buffer = TILE_RAM + 0x152u;
	r52 = TILE_RAM + 0x152u;
	write_score_display_pairs(buffer, p_output_slot, p_score_record);
	if ((d4 & 1u) != 0u)
		draw_first_score_entry(&ignored_2, &ignored_3, p_output_slot, p_score_record);
	if ((r76 & 2u) != 0u)
		draw_second_score_entry(&ignored_2, &ignored_3, p_output_slot, p_score_record);
	if ((r76 & 4u) != 0u)
		draw_third_player_score(&ignored_2, &ignored_3, p_output_slot, p_score_record);
	if ((r76 & 8u) != 0u)
		draw_fourth_player_score(&ignored_2, &ignored_3, p_output_slot, p_score_record);
}

/* Reads source byte pairs and writes them into the display buffer, advancing to the next row when a
   marker byte is found. */
void write_score_display_pairs(uint32_t buffer, uint32_t *p_source_ptr, uint32_t *p_dest_ptr)
{
	uint32_t source_ptr = *p_source_ptr;
	uint8_t d6 = 0, d7 = 0;
	uint32_t dest_ptr = 0;
	uint32_t t1 = 0, t2 = 0;

	dest_ptr = (buffer & ~0xFFFFu) | (r52 & 0xFFFFu);
	for (;;)
	{
		d6 = mem_read8(source_ptr);
		source_ptr++;
		d7 = mem_read8(source_ptr);
		source_ptr++;
		if (d7 != 0xFEu)
		{
			if (d7 == 0xFFu)
				break;
			t1 = (buffer & ~0xFFFFu) | (r52 & 0xFFFFu);
			buffer = ((buffer & ~0xFFFFu) | (r52 & 0xFFFFu)) + 1u;
			mem_write8(t1, d6);
			t2 = buffer;
			buffer++;
			r52 = buffer;
			mem_write8(t2, d7);
			continue;
		}
		dest_ptr += 0x80u;
		buffer = dest_ptr;
		r52 = buffer;
	}
	r82 = d6;
	*p_source_ptr = source_ptr;
	*p_dest_ptr = dest_ptr;
}

/* Converts a 16-bit BCD value to a 4-digit hex number by repeated addition of the value to itself, then
   writes the BCD result and hex result through the output pointers. */
void convert_bcd_to_hex(uint16_t value, uint32_t *p_bcd_result, uint32_t *p_hex_result)
{
	uint32_t carry = 0, extend = 0;
	uint8_t d7 = 0;
	uint16_t count = 0, d6 = 0;
	uint32_t a3 = 0, a5 = 0, a6 = 0, bcd_result = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0;
	uint16_t t4 = 0, t5 = 0;

	a3 = memory_sp - 8u;
	mem_write16(a3 - 8u, 0u);
	mem_write16(a3 - 0xAu, 0u);
	d6 = 0u;
	r84 = 0u;
	do
	{
		carry = value & 1u;
		value = (uint16_t)value >> 1;
		if (carry)
		{
			a6 = a3 - 7u;
			a5 = 0x8BC1u + (int16_t)(((uint32_t)d6 << 1) + d6);
			count = 2u;
			extend = 0u;
			do
			{
				a5--;
				t1 = DATA8(a5);
				a6--;
				t2 = mem_read8(a6);
				t3 = m68k_abcd(t2, t1, extend);
				carry = m68k_abcd_cy(t2, t1, extend);
				extend = carry;
				mem_write8(a6, t3);
				t4 = count - 1u;
				count = t4;
			} while (t4 != 0xFFFFu);
		}
		d6++;
	} while (d6 <= 0xFu);
	a6 = a3 - 6u;
	bcd_result = a3 - 0xAu;
	count = 2u;
	do
	{
		d7 = mem_read8(bcd_result);
		mem_write8(a6, d7 >> 4);
		a6++;
		mem_write8(a6, d7 & 0xFu);
		t5 = count - 1u;
		count = t5;
		bcd_result++;
		a6++;
	} while (t5 != 0xFFFFu);
	d6 = mem_read16(a3 - 6u);
	memory_sp = a3 + 4u;
	*p_hex_result = mem_read32(memory_sp);
	mem_write32(memory_sp, mem_read32(a3 - 4u));
	memory_sp = memory_sp - 2u;
	mem_write16(memory_sp, d6);
	*p_bcd_result = bcd_result;
}

/* Converts a BCD score to hex, fills a six-digit buffer with the score digits using a fill character,
   and writes them to video RAM. */
void draw_six_digit_score(uint16_t score_value, uint32_t buffer, uint32_t *p_bcd_result, uint32_t *p_hex_result)
{
	uint8_t d6 = 0;
	uint16_t count = 0;

	memory_sp = memory_sp - 4u;
	convert_bcd_to_hex(score_value, p_bcd_result, p_hex_result);
	mem_write8(buffer + 1u, 0x10u);
	mem_write8(buffer + 3u, 0x10u);
	mem_write8(buffer + 5u, 0x10u);
	mem_write8(buffer + 7u, 0x10u);
	mem_write8(buffer + 9u, 0x10u);
	mem_write8(buffer + 0xBu, 0x10u);
	d6 = unk_104131;
	mem_write8(buffer, d6);
	mem_write8(buffer + 2u, d6);
	mem_write8(buffer + 4u, d6);
	mem_write8(buffer + 6u, d6);
	mem_write8(buffer + 8u, d6);
	mem_write8(buffer + 0xAu, d6);
	count = 5u;
	r52 = buffer;
	r79 = 5u;
	r82 = d6;
	memory_sp = memory_sp + 4u;
	write_digits_to_vram(count, d6, buffer);
}

/* Writes a sequence of BCD-encoded digit pairs from a stack buffer into video RAM at the given base
   address, substituting digit_value for zero entries. */
uint32_t write_digits_to_vram(uint16_t count, uint8_t digit_value, uint32_t vram_base)
{
	uint8_t d7 = 0;
	uint32_t a3 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0, t3 = 0;

	a3 = memory_sp - 4u;
	for (;;)
	{
		t1 = mem_read8(a3);
		d7 = t1;
		if (t1 != 0u)
		{
			do
			{
				mem_write8((vram_base & ~0xFFFFu) | (r52 & 0xFFFFu), digit_value);
				mem_write8(((vram_base & ~0xFFFFu) | (r52 & 0xFFFFu)) + 1u, mem_read8(a3));
				vram_base = ((vram_base & ~0xFFFFu) | (r52 & 0xFFFFu)) + 2u;
				r52 = vram_base;
				t2 = ((count & ~0xFFu) | (r79 & 0xFFu)) - 1u;
				count = t2;
				r79 = count;
				a3++;
			} while (t2 != 0xFFFFu);
			break;
		}
		a3++;
		t3 = ((count & ~0xFFu) | (r79 & 0xFFu)) - 1u;
		count = t3;
		r79 = count;
		if (t3 == 0xFFFFu)
		{
			mem_write8((vram_base & ~0xFFFFu) | (r52 & 0xFFFFu), digit_value);
			mem_write8(((vram_base & ~0xFFFFu) | (r52 & 0xFFFFu)) + 1u, d7);
			vram_base = ((vram_base & ~0xFFFFu) | (r52 & 0xFFFFu)) + 2u;
			r52 = vram_base;
			break;
		}
	}
	r51 = a3;
	memory_sp = a3 + 4u;
	return vram_base;
}

/* Unused: Converts a BCD score and fills a two-digit buffer with the score digits, then writes them to
   video RAM. */
void unreached_008c5e(uint16_t score_value, uint32_t buffer)
{
	uint8_t d6 = 0;
	uint16_t count = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	score_value &= 0xFFu;
	memory_sp = memory_sp - 4u;
	convert_bcd_to_hex(score_value, &ignored, &ignored_2);
	mem_write8(buffer + 1u, 0x10u);
	mem_write8(buffer + 3u, 0x10u);
	d6 = unk_104131;
	mem_write8(buffer, d6);
	mem_write8(buffer + 2u, d6);
	count = 1u;
	r52 = buffer;
	r79 = 1u;
	memory_sp = memory_sp + 8u;
	write_digits_to_vram(count, d6, buffer);
}

/* Converts a BCD count to hex, writes priority 0x10 and the digit value to alternating bytes in VRAM,
   and calls write_digits_to_vram to fill the row. */
void draw_digit_row_with_priority(uint8_t digit_value, uint16_t bcd_count, uint32_t vram_base, uint32_t *p_output_count, uint32_t *p_bcd_result, uint32_t *p_hex_result)
{
	uint8_t d6 = 0;

	bcd_count = (uint16_t)bcd_count;
	memory_sp = memory_sp - 4u;
	convert_bcd_to_hex(bcd_count, p_bcd_result, p_hex_result);
	io_write8(vram_base + 1u, 0x10u);
	io_write8(vram_base + 3u, 0x10u);
	io_write8(vram_base + 5u, 0x10u);
	d6 = (uint8_t)((uint32_t)digit_value << 5);
	io_write8(vram_base, d6);
	io_write8(vram_base + 2u, d6);
	io_write8(vram_base + 4u, d6);
	*p_output_count = 2u;
	r52 = vram_base;
	r79 = 2u;
	r82 = d6;
	memory_sp = memory_sp + 7u;
	write_digits_to_vram((uint16_t)*p_output_count, d6, vram_base);
}

/* Converts a BCD count to hex and writes digit rows to VRAM via write_digits_to_vram, updating the vram
   pointer in place. */
void write_digit_row_bcd_only(uint8_t digit_value, uint16_t bcd_count, uint32_t *p_output_count, uint32_t *p_vram_base, uint32_t *p_bcd_result)
{
	uint32_t vram_base = *p_vram_base;
	uint8_t digit_value_2 = 0;
	uint32_t ignored = 0;

	bcd_count = (uint16_t)bcd_count;
	memory_sp = memory_sp - 4u;
	convert_bcd_to_hex(bcd_count, p_bcd_result, &ignored);
	digit_value_2 = (uint8_t)((uint32_t)digit_value << 5);
	*p_output_count = 2u;
	r52 = vram_base;
	r79 = 2u;
	memory_sp = memory_sp + 7u;
	vram_base = write_digits_to_vram((uint16_t)*p_output_count, digit_value_2, vram_base);
	*p_vram_base = vram_base;
}
