/**
 *    Name:        game_04.c
 *    Description: the game's functions, part 04 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Decrements the scroll-layer index, wrapping it to thirty-one when it is zero, then redraws the result
   screen. */
void retreat_result_scroll_index(void)
{
	uint16_t d7 = 0;
	uint16_t t1 = 0;

	t1 = unk_105D0E;
	d7 = (uint16_t)(t1 - 1u);
	if (t1 == 0u)
		d7 = 0x1Fu;
	unk_105D0E = d7;
	unreached_00b6b0();
	unreached_00b720();
}

/* Increments a counter and then redraws the stage result screen. */
void advance_result_scroll_forward(void)
{
	unk_105D02++;
	unreached_00b720();
}

/* Decrements a counter and then redraws the stage result screen. */
void advance_result_scroll_backward(void)
{
	unk_105D02--;
	unreached_00b720();
}

/* Writes the scroll offset using the maximum value when a flag bit is set, then draws the score digits
   and hex data for the stage result screen. */
void update_scroll_and_result_screen(void)
{
	unreached_00b6d0();
	unreached_00b720();
}

/* Repacks three five-bit fields into a sixteen-bit scroll value, writes it to the computed video
   address, then draws the stage result screen. */
void repack_scroll_and_draw_result(void)
{
	unreached_00b6b0();
	unreached_00b720();
}

/* Looks up the current wave screen handler from the player's setting table and calls it to render,
   scroll, tick, or pack the result screen. */
void dispatch_wave_screen_handler(void)
{
	uint32_t a6 = 0;

	a6 = colour_editor_keys_00b522_ADDRESS;
	a6 = get_player_setting(a6);
	switch (a6)
	{
	case render_wave_screen_ADDRESS:
		render_wave_screen();
		return;
	case increment_scroll_field_ADDRESS:
		increment_scroll_field();
		return;
	case decrement_scroll_field_ADDRESS:
		decrement_scroll_field();
		return;
	case reset_result_screen_timer_ADDRESS:
		reset_result_screen_timer();
		return;
	case tick_result_screen_timer_ADDRESS:
		tick_result_screen_timer();
		return;
	case draw_scroll_and_score_text_ADDRESS:
		draw_scroll_and_score_text();
		return;
	case pack_scroll_and_score_text_ADDRESS:
		pack_scroll_and_score_text();
		return;
	}
}

/* Increments a scroll field counter wrapping at thirty-one, then updates the scroll layer and draws the
   stage result screen. */
void increment_scroll_field(void)
{
	uint16_t d7 = 0;

	d7 = (uint16_t)(unk_105D10 + 1u);
	if (d7 > 0x1Fu)
		d7 = 0u;
	unk_105D10 = d7;
	unreached_00b6b0();
	unreached_00b720();
}

/* Decrements a scroll field counter wrapping to thirty-one from zero, then updates the scroll layer and
   draws the stage result screen. */
void decrement_scroll_field(void)
{
	uint16_t d7 = 0;
	uint16_t t1 = 0;

	t1 = unk_105D10;
	d7 = (uint16_t)(t1 - 1u);
	if (t1 == 0u)
		d7 = 0x1Fu;
	unk_105D10 = d7;
	unreached_00b6b0();
	unreached_00b720();
}

/* Clears a timer variable to zero and then draws the stage result screen. */
void reset_result_screen_timer(void)
{
	unk_105D02 = 0u;
	unreached_00b720();
}

/* Decrements a timer variable by one and then draws the stage result screen. */
void tick_result_screen_timer(void)
{
	unk_105D02--;
	unreached_00b720();
}

/* Writes the scroll offset to the scroll layer, then writes score digits and hex data for a stage result
   screen into the display buffer. */
void draw_scroll_and_score_text(void)
{
	unreached_00b6d0();
	unreached_00b720();
}

/* Repacks three five-bit fields into a scroll value and writes it to video RAM, then writes score digits
   and hex data for a stage result screen into the display buffer. */
void pack_scroll_and_score_text(void)
{
	unreached_00b6b0();
	unreached_00b720();
}

/* Determines the active joystick port and reads a 32-bit setting value from the table at that port's
   index. */
uint32_t get_player_setting(uint32_t settings_table)
{
	uint32_t d4 = 0;

	d4 = 0u;
	d4 = get_joyboard_port(d4);
	settings_table = mem_read32(settings_table + (uint16_t)(d4 << 2));
	return settings_table;
}

/* Determines which joystick port (one through six) is active, with a countdown timer for multi-port
   selection, returning the port number. */
uint32_t get_joyboard_port(uint32_t default_port)
{
	uint16_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	if ((unk_104058 & 0x10u) != 0u)
	{
		default_port = 5u;
		return default_port;
	}
	if ((unk_10405C & 0x10u) != 0u)
	{
		default_port = 6u;
		return default_port;
	}
	if ((unk_104058 & 4u) != 0u)
	{
		if ((unk_10405C & 4u) != 0u)
		{
			t1 = unk_105D04;
			unk_105D04 = t1 - 1u;
			if (t1 != 1u)
				return default_port;
		}
		default_port = 1u;
		unk_105D04 = 0xAu;
		return default_port;
	}
	if ((unk_104058 & 8u) != 0u)
	{
		if ((unk_10405C & 8u) != 0u)
		{
			t2 = unk_105D04;
			unk_105D04 = t2 - 1u;
			if (t2 != 1u)
				return default_port;
		}
		default_port = 2u;
		unk_105D04 = 0xAu;
		return default_port;
	}
	if ((unk_104058 & 2u) != 0u)
	{
		if ((unk_10405C & 2u) != 0u)
		{
			t3 = unk_105D04;
			unk_105D04 = t3 - 1u;
			if (t3 != 1u)
				return default_port;
		}
		default_port = 3u;
		unk_105D04 = 0xCu;
		return default_port;
	}
	if ((unk_104058 & 1u) == 0u)
		return default_port;
	if ((unk_10405C & 1u) != 0u)
	{
		t4 = unk_105D04;
		unk_105D04 = t4 - 1u;
		if (t4 != 1u)
			return default_port;
	}
	default_port = 4u;
	unk_105D04 = 0xCu;
	return default_port;
}

/* Reads a 16-bit scroll value from the computed video address and unpacks it into three five-bit fields. */
void unreached_00b680(void)
{
	uint32_t extend = 0;
	uint16_t d0 = 0;
	uint32_t address = 0;

	compute_scroll_address(&address, &extend);
	d0 = mem_read16(address);
	unk_105D10 = m68k_shift(M68K_ROL, d0, 6u, extend, 16) & 0x1Fu;
	unk_105D0E = (d0 >> 5) & 0x1Fu;
	unk_105D0C = d0 & 0x1Fu;
}

/* Repacks three five-bit fields into a 16-bit scroll value and writes it to the computed video address. */
void unreached_00b6b0(void)
{
	uint32_t extend = 0;
	uint32_t address = 0;

	compute_scroll_address(&address, &extend);
	mem_write16(address, m68k_shift(M68K_ROR, unk_105D10, 6u, extend, 16) + ((uint32_t)unk_105D0E << 5) + unk_105D0C);
}

/* Writes the scroll offset to the scroll layer, using the maximum value when a flag bit is set. */
void unreached_00b6d0(void)
{
	uint32_t extend = 0;
	uint16_t d6 = 0;
	uint32_t address = 0;

	compute_scroll_address(&address, &extend);
	d6 = 0u;
	if ((unk_104176 & 8u) != 0u)
		d6 = 0x7FFFu;
	mem_write16(address, d6);
}

/* Computes a video memory address from the current scroll offsets and writes the carry-out flag to the
   extend output. */
void compute_scroll_address(uint32_t *p_address, uint32_t *p_extend)
{
	uint32_t extend = *p_extend;
	uint32_t carry = 0;
	uint16_t d7 = 0;

	d7 = unk_105D0A;
	carry = d7 >> 15;
	extend = carry;
	*p_address = TABLE32(data_00b710, (uint32_t)(int16_t)((uint32_t)unk_105D06 << 2)) + (int16_t)((uint32_t)unk_105D08 << 5) + (int16_t)((uint32_t)d7 << 1);
	*p_extend = extend;
}

/* Writes score digits and hex data for a stage result screen into the display buffer, selecting text and
   data tables based on a stage index. */
void unreached_00b720(void)
{
	uint32_t extend = 0;
	uint8_t digit = 0;
	uint16_t score_value = 0;
	uint32_t a4 = 0, buffer_pointer = 0, data_pointer = 0, ignored = 0;

	data_pointer = text_00b842_ADDRESS;
	read_hex_word_from_data(&ignored, &data_pointer, &extend);
	if (unk_105D02 != 0u || (unk_104176 & 7u) != 0u)
	{
		data_pointer = TABLE32(text_table_00b876, (uint32_t)(int16_t)((uint32_t)unk_105D06 << 2));
		read_hex_word_from_data(&ignored, &data_pointer, &extend);
	}
	if (unk_105D02 != 1u || (unk_104176 & 7u) != 0u)
	{
		score_value = unk_105D08;
		buffer_pointer = data_00b8b2;
		extend = write_score_digits(score_value, buffer_pointer);
	}
	if (unk_105D02 != 2u || (unk_104176 & 7u) != 0u)
	{
		digit = (uint8_t)unk_105D0A;
		buffer_pointer = data_00b8b6;
		extend = write_bcd_digit_to_buffer(digit, buffer_pointer, extend);
	}
	if (unk_105D02 != 3u || (unk_104176 & 7u) != 0u)
	{
		score_value = unk_105D0C;
		buffer_pointer = data_00b8ba;
		extend = write_score_digits(score_value, buffer_pointer);
	}
	if (unk_105D02 != 4u || (unk_104176 & 7u) != 0u)
	{
		score_value = unk_105D0E;
		buffer_pointer = data_00b8be;
		extend = write_score_digits(score_value, buffer_pointer);
	}
	if (unk_105D02 != 5u || (unk_104176 & 7u) != 0u)
	{
		score_value = unk_105D10;
		buffer_pointer = data_00b8c2;
		extend = write_score_digits(score_value, buffer_pointer);
	}
	if (unk_105D06 == 1u)
	{
		a4 = data_00b8c6;
		r52 = a4;
		r82 = (uint8_t)((uint32_t)unk_105D08 << 5);
		data_pointer = 0xB8CAu;
		read_hex_nibbles_from_data(&a4, &data_pointer, &extend);
	}
}

/* Unused: Delays briefly, sets a flag, then dispatches one of the wave score display or step commands
   based on a control value. */
void unreached_00b8d0(void)
{
	uint16_t count = 0;
	uint16_t t1 = 0;

	count = 0xFFu;
	do
	{
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	if (unk_105D3C == 0u)
		unk_105D3C = 1u;
	switch ((uint32_t)(int16_t)((uint32_t)unk_105D22 << 2))
	{
	case 0:
		dispatch_wave_score_display_command();
		return;
	case 4:
		dispatch_wave_score_adjust_command();
		return;
	case 8:
		dispatch_wave_score_addsubtract_command();
		return;
	case 12:
		dispatch_wave_score_word_command();
		return;
	case 16:
		dispatch_wave_score_byte_command();
		return;
	case 20:
		dispatch_wave_score_slot_command();
		return;
	case 24:
		dispatch_scroll_wave_score_step();
		return;
	case 28:
		dispatch_wave_score_display_step();
		return;
	case 32:
		dispatch_extra_score_display_step();
		return;
	case 36:
		dispatch_scroll_layer_display_step();
		return;
	case 40:
		dispatch_wave_display_countdown_step();
		return;
	}
}

/* Reads the scroll layer byte on first call, then dispatches the wave score display command: refresh,
   scroll forward or backward, increment counter, or reset counter to ten. */
void dispatch_wave_score_display_command(void)
{
	uint32_t extend = 0;
	uint32_t a6 = 0, d3 = 0;

	if (unk_105D26 == 0u)
	{
		extend = read_scroll_layer_byte();
		unk_105D26++;
	}
	a6 = colour_editor_keys_00b94a_ADDRESS;
	update_scroll_state(&d3, &a6, &extend);
	switch (a6)
	{
	case render_wave_score_screen_ADDRESS:
		render_wave_score_screen();
		return;
	case advance_scroll_position_forward_ADDRESS:
		advance_scroll_position_forward((uint8_t)d3);
		return;
	case advance_scroll_position_backward_ADDRESS:
		advance_scroll_position_backward((uint8_t)d3);
		return;
	case increment_scroll_with_refresh_ADDRESS:
		increment_scroll_with_refresh();
		return;
	case reset_scroll_counter_to_ten_ADDRESS:
		reset_scroll_counter_to_ten();
		return;
	}
}

/* Reads the scroll layer data, updates its position, and draws the wave score display onto the screen. */
void render_wave_score_screen(void)
{
	uint32_t extend = 0;

	extend = read_scroll_layer_data();
	extend = update_scroll_layer(extend);
	draw_wave_score_display(extend);
}

/* Advances the scroll position by the given amount and refreshes the display. */
void advance_scroll_position_forward(uint8_t amount)
{
	uint32_t extend = 0;

	extend = write_scroll_layer_byte();
	unk_105D28 = (unk_105D28 + amount) & 0x7Fu;
	extend = read_scroll_layer_data();
	extend = read_scroll_layer_byte();
	draw_wave_score_display(extend);
}

/* Moves the scroll position backward by the given amount and refreshes the display. */
void advance_scroll_position_backward(uint8_t amount)
{
	uint32_t extend = 0;

	extend = write_scroll_layer_byte();
	unk_105D28 = (unk_105D28 - amount) & 0x7Fu;
	extend = read_scroll_layer_data();
	extend = read_scroll_layer_byte();
	draw_wave_score_display(extend);
}

/* Increments a scroll counter by one with wraparound and refreshes the display. */
void increment_scroll_with_refresh(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	extend = write_scroll_layer_byte();
	t1 = unk_105D22;
	carry = (uint16_t)(t1 + 1u) < t1;
	extend = carry;
	unk_105D22 = t1 + 1u;
	unk_105D26 = 0u;
	draw_wave_score_display(extend);
}

/* Resets the scroll counter to ten and refreshes the display. */
void reset_scroll_counter_to_ten(void)
{
	uint32_t extend = 0;

	extend = write_scroll_layer_byte();
	unk_105D22 = 0xAu;
	unk_105D26 = 0u;
	draw_wave_score_display(extend);
}

/* Dispatches the wave score adjust command: refresh display, adjust offset, set position, increment
   counter, or decrement counter. */
void dispatch_wave_score_adjust_command(void)
{
	uint32_t extend = 0;
	uint32_t a6 = 0, d3 = 0;

	a6 = colour_editor_keys_00b9e4_ADDRESS;
	update_scroll_state(&d3, &a6, &extend);
	switch (a6)
	{
	case refresh_scroll_display_ADDRESS:
		refresh_scroll_display();
		return;
	case adjust_scroll_offset_ADDRESS:
		adjust_scroll_offset((uint8_t)d3);
		return;
	case set_scroll_position_ADDRESS:
		set_scroll_position((uint8_t)d3);
		return;
	case increment_scroll_adjust_ADDRESS:
		increment_scroll_adjust();
		return;
	case decrement_wave_scroll_counter_ADDRESS:
		decrement_wave_scroll_counter();
		return;
	}
}

/* Reads the scroll layer data and redraws the score display. */
void refresh_scroll_display(void)
{
	uint32_t extend = 0;

	extend = read_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Adjusts a scroll offset variable by the given amount and writes the updated scroll layer data. */
void adjust_scroll_offset(uint8_t amount)
{
	uint32_t extend = 0;

	unk_105D2A = (unk_105D2A + amount) & 0x7Fu;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Subtracts an amount from the scroll position, writes the scroll layer data, then draws the wave score
   display. */
void set_scroll_position(uint8_t amount)
{
	uint32_t extend = 0;

	unk_105D2A = (unk_105D2A - amount) & 0x7Fu;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Increments the scroll counter by one, passing the carry as the extend flag to the wave score display. */
void increment_scroll_adjust(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = (uint16_t)(t1 + 1u) < t1;
	extend = carry;
	unk_105D22 = t1 + 1u;
	draw_wave_score_display(extend);
}

/* Decrements the scroll counter by one, passing the borrow as the extend flag to the wave score display. */
void decrement_wave_scroll_counter(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = t1 == 0u;
	extend = carry;
	unk_105D22 = t1 - 1u;
	draw_wave_score_display(extend);
}

/* Dispatches the wave score add or subtract command: refresh display, add offset, subtract offset,
   increment counter with wrap, or decrement counter. */
void dispatch_wave_score_addsubtract_command(void)
{
	uint32_t extend = 0;
	uint32_t a6 = 0, d3 = 0;

	a6 = colour_editor_keys_00ba54_ADDRESS;
	update_scroll_state(&d3, &a6, &extend);
	switch (a6)
	{
	case refresh_scroll_display_ADDRESS:
		refresh_scroll_display();
		return;
	case apply_wave_score_byte_offset_ADDRESS:
		apply_wave_score_byte_offset((uint8_t)d3);
		return;
	case subtract_byte_scroll_offset_ADDRESS:
		subtract_byte_scroll_offset((uint8_t)d3);
		return;
	case increment_scroll_counter_wrap_ADDRESS:
		increment_scroll_counter_wrap();
		return;
	case decrement_wave_score_counter_ADDRESS:
		decrement_wave_score_counter();
		return;
	}
}

/* Adds an amount to the scroll offset, writes the scroll layer data, then draws the wave score display. */
void apply_wave_score_byte_offset(uint8_t amount)
{
	uint32_t extend = 0;

	unk_105D2C = (unk_105D2C + amount) & 0xFFu;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Subtracts an amount from the scroll offset, writes the scroll layer data, then draws the wave score
   display. */
void subtract_byte_scroll_offset(uint8_t amount)
{
	uint32_t extend = 0;

	unk_105D2C = (unk_105D2C - amount) & 0xFFu;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Increments the scroll counter by one with a 16-bit wrap, passing the carry as the extend flag to the
   wave score display. */
void increment_scroll_counter_wrap(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = (uint16_t)(t1 + 1u) < t1;
	extend = carry;
	unk_105D22 = t1 + 1u;
	draw_wave_score_display(extend);
}

/* Decrements the scroll counter and redraws the wave score display. */
void decrement_wave_score_counter(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = t1 == 0u;
	extend = carry;
	unk_105D22 = t1 - 1u;
	draw_wave_score_display(extend);
}

/* Dispatches the wave score word command: refresh layer, add or subtract a word-sized offset (from a
   variable or a fixed amount), increment counter, or decrement counter with wrap. */
void dispatch_wave_score_word_command(void)
{
	uint32_t extend = 0;
	uint16_t offset = 0;
	uint32_t a6 = 0, scroll_state = 0;

	a6 = colour_editor_keys_00bace_ADDRESS;
	update_scroll_state(&scroll_state, &a6, &extend);
	if ((uint16_t)scroll_state == 1u)
		offset = unk_105D3C;
	else
		offset = 0x100u;
	switch (a6)
	{
	case refresh_scroll_layer_ADDRESS:
		refresh_scroll_layer();
		return;
	case apply_wave_score_word_offset_ADDRESS:
		apply_wave_score_word_offset(offset);
		return;
	case subtract_masked_scroll_offset_ADDRESS:
		subtract_masked_scroll_offset(offset);
		return;
	case increment_scroll_word_ADDRESS:
		increment_scroll_word();
		return;
	case decrement_scroll_counter_wrap_ADDRESS:
		decrement_scroll_counter_wrap();
		return;
	}
}

/* Reads the scroll layer data and redraws the wave score display. */
void refresh_scroll_layer(void)
{
	uint32_t extend = 0;

	extend = read_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Adds an offset to the scroll position with the current mask, then writes the scroll layer and redraws
   the wave score display. */
void apply_wave_score_word_offset(uint16_t offset)
{
	uint32_t extend = 0;

	unk_105D2E = (unk_105D2E & (0u - unk_105D3C)) + offset;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Subtracts an offset from the scroll position with the current mask, then writes the scroll layer and
   redraws the wave score display. */
void subtract_masked_scroll_offset(uint16_t offset)
{
	uint32_t extend = 0;

	unk_105D2E = (unk_105D2E & (0u - unk_105D3C)) - offset;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Increments the scroll counter and redraws the wave score display. */
void increment_scroll_word(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = (uint16_t)(t1 + 1u) < t1;
	extend = carry;
	unk_105D22 = t1 + 1u;
	draw_wave_score_display(extend);
}

/* Decrements the scroll counter and redraws the wave score display. */
void decrement_scroll_counter_wrap(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = t1 == 0u;
	extend = carry;
	unk_105D22 = t1 - 1u;
	draw_wave_score_display(extend);
}

/* Dispatches the wave score byte command: refresh display, adjust byte up or down, increment wave
   counter, or decrement wave counter. */
void dispatch_wave_score_byte_command(void)
{
	uint32_t extend = 0;
	uint32_t a6 = 0, d3 = 0;

	a6 = colour_editor_keys_00bb4a_ADDRESS;
	update_scroll_state(&d3, &a6, &extend);
	switch (a6)
	{
	case refresh_scroll_display_ADDRESS:
		refresh_scroll_display();
		return;
	case adjust_scroll_byte_up_ADDRESS:
		adjust_scroll_byte_up((uint8_t)d3);
		return;
	case adjust_scroll_byte_down_ADDRESS:
		adjust_scroll_byte_down((uint8_t)d3);
		return;
	case increment_wave_counter_ADDRESS:
		increment_wave_counter();
		return;
	case decrement_wave_counter_ADDRESS:
		decrement_wave_counter();
		return;
	}
}

/* Adds the amount to a byte scroll value, flushes the scroll layer to video memory, then redraws the
   wave score display. */
void adjust_scroll_byte_up(uint8_t amount)
{
	uint32_t extend = 0;

	unk_105D30 = (unk_105D30 + amount) & 0xFFu;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Subtracts the amount from a byte scroll value, flushes the scroll layer to video memory, then redraws
   the wave score display. */
void adjust_scroll_byte_down(uint8_t amount)
{
	uint32_t extend = 0;

	unk_105D30 = (unk_105D30 - amount) & 0xFFu;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Increments a 16-bit wave counter with carry and redraws the wave score display. */
void increment_wave_counter(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = (uint16_t)(t1 + 1u) < t1;
	extend = carry;
	unk_105D22 = t1 + 1u;
	draw_wave_score_display(extend);
}

/* Decrements a 16-bit wave counter with borrow and redraws the wave score display. */
void decrement_wave_counter(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = t1 == 0u;
	extend = carry;
	unk_105D22 = t1 - 1u;
	draw_wave_score_display(extend);
}

/* Dispatches the wave score slot command: refresh display, adjust word up or down, increase score slot,
   or decrease score slot. */
void dispatch_wave_score_slot_command(void)
{
	uint32_t extend = 0;
	uint32_t a6 = 0, d3 = 0;

	a6 = colour_editor_keys_00bbb2_ADDRESS;
	update_scroll_state(&d3, &a6, &extend);
	switch (a6)
	{
	case refresh_scroll_display_ADDRESS:
		refresh_scroll_display();
		return;
	case adjust_scroll_word_up_ADDRESS:
		adjust_scroll_word_up((uint16_t)d3);
		return;
	case adjust_scroll_word_down_ADDRESS:
		adjust_scroll_word_down((uint16_t)d3);
		return;
	case increase_wave_score_slot_ADDRESS:
		increase_wave_score_slot();
		return;
	case decrease_wave_score_slot_ADDRESS:
		decrease_wave_score_slot();
		return;
	}
}

/* Adds the amount to a 10-bit scroll word value, flushes the scroll layer to video memory, then redraws
   the wave score display. */
void adjust_scroll_word_up(uint16_t amount)
{
	uint32_t extend = 0;

	unk_105D32 = (unk_105D32 + amount) & 0x3FFu;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Subtracts the amount from a 10-bit scroll word value, flushes the scroll layer to video memory, then
   redraws the wave score display. */
void adjust_scroll_word_down(uint16_t amount)
{
	uint32_t extend = 0;

	unk_105D32 = (unk_105D32 - amount) & 0x3FFu;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Increments the wave score slot counter with wraparound and draws the score digits for the new slot. */
void increase_wave_score_slot(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = (uint16_t)(t1 + 1u) < t1;
	extend = carry;
	unk_105D22 = t1 + 1u;
	draw_wave_score_display(extend);
}

/* Decrements the wave score slot counter with wraparound and draws the score digits for the new slot. */
void decrease_wave_score_slot(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = t1 == 0u;
	extend = carry;
	unk_105D22 = t1 - 1u;
	draw_wave_score_display(extend);
}

/* Dispatches a scroll and wave score step command from the control table, advancing, retreating, or
   adjusting the wave score slot without redrawing. */
void dispatch_scroll_wave_score_step(void)
{
	uint32_t extend = 0;
	uint32_t a6 = 0, d3 = 0;

	a6 = colour_editor_keys_00bc1a_ADDRESS;
	update_scroll_state(&d3, &a6, &extend);
	switch (a6)
	{
	case refresh_scroll_display_ADDRESS:
		refresh_scroll_display();
		return;
	case advance_scroll_and_wave_score_ADDRESS:
		advance_scroll_and_wave_score((uint16_t)d3);
		return;
	case retreat_scroll_and_wave_score_ADDRESS:
		retreat_scroll_and_wave_score((uint16_t)d3);
		return;
	case increase_wave_score_slot_no_draw_ADDRESS:
		increase_wave_score_slot_no_draw();
		return;
	case decrease_wave_score_slot_and_draw_ADDRESS:
		decrease_wave_score_slot_and_draw();
		return;
	}
}

/* Advances the scroll position by the given amount, writes the scroll layer data, and draws the wave
   score display. */
void advance_scroll_and_wave_score(uint16_t amount)
{
	uint32_t extend = 0;

	unk_105D34 = (unk_105D34 + amount) & 0x3FFu;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Moves the scroll position back by the given amount, writes the scroll layer data, and draws the wave
   score display. */
void retreat_scroll_and_wave_score(uint16_t amount)
{
	uint32_t extend = 0;

	unk_105D34 = (unk_105D34 - amount) & 0x3FFu;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Increments the wave score slot counter with wraparound and draws the score digits, same as the other
   slot-increase routine. */
void increase_wave_score_slot_no_draw(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = (uint16_t)(t1 + 1u) < t1;
	extend = carry;
	unk_105D22 = t1 + 1u;
	draw_wave_score_display(extend);
}

/* Decrements the wave score slot counter with wraparound and draws the wave score display. */
void decrease_wave_score_slot_and_draw(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = t1 == 0u;
	extend = carry;
	unk_105D22 = t1 - 1u;
	draw_wave_score_display(extend);
}

/* Dispatches a wave score display command from the control table, scrolling the wave score up or down
   and incrementing or decrementing the wave score counter. */
void dispatch_wave_score_display_step(void)
{
	uint32_t extend = 0;
	uint32_t a6 = 0, d3 = 0;

	a6 = colour_editor_keys_00bc82_ADDRESS;
	update_scroll_state(&d3, &a6, &extend);
	switch (a6)
	{
	case refresh_scroll_display_ADDRESS:
		refresh_scroll_display();
		return;
	case scroll_wave_score_up_ADDRESS:
		scroll_wave_score_up((uint16_t)d3);
		return;
	case scroll_wave_score_down_ADDRESS:
		scroll_wave_score_down((uint16_t)d3);
		return;
	case increment_wave_score_ADDRESS:
		increment_wave_score();
		return;
	case decrement_wave_score_ADDRESS:
		decrement_wave_score();
		return;
	}
}

/* Scrolls the wave score display forward by the given amount and redraws the digits. */
void scroll_wave_score_up(uint16_t amount)
{
	uint32_t extend = 0;

	unk_105D36 = (unk_105D36 + amount) & 0x1FFu;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Scrolls the wave score display backward by the given amount and redraws the digits. */
void scroll_wave_score_down(uint16_t amount)
{
	uint32_t extend = 0;

	unk_105D36 = (unk_105D36 - amount) & 0x1FFu;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Increments the wave score counter and redraws the score digits. */
void increment_wave_score(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = (uint16_t)(t1 + 1u) < t1;
	extend = carry;
	unk_105D22 = t1 + 1u;
	draw_wave_score_display(extend);
}

/* Decrements the wave score counter and redraws the score digits. */
void decrement_wave_score(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = t1 == 0u;
	extend = carry;
	unk_105D22 = t1 - 1u;
	draw_wave_score_display(extend);
}

/* Dispatches an extra score display command from the control table, scrolling the extra score up or down
   and advancing or retreating the wave score slot with redraw. */
void dispatch_extra_score_display_step(void)
{
	uint32_t extend = 0;
	uint32_t a6 = 0, d3 = 0;

	a6 = colour_editor_keys_00bcea_ADDRESS;
	update_scroll_state(&d3, &a6, &extend);
	switch (a6)
	{
	case refresh_scroll_display_ADDRESS:
		refresh_scroll_display();
		return;
	case scroll_extra_score_up_ADDRESS:
		scroll_extra_score_up((uint16_t)d3);
		return;
	case scroll_extra_score_down_ADDRESS:
		scroll_extra_score_down((uint16_t)d3);
		return;
	case advance_wave_score_slot_ADDRESS:
		advance_wave_score_slot();
		return;
	case retreat_wave_score_slot_ADDRESS:
		retreat_wave_score_slot();
		return;
	}
}

/* Scrolls the extra score display forward by the given amount and redraws the digits. */
void scroll_extra_score_up(uint16_t amount)
{
	uint32_t extend = 0;

	unk_105D38 = (unk_105D38 + amount) & 0x1FFu;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Scrolls the extra score display backward by the given amount and redraws the digits. */
void scroll_extra_score_down(uint16_t amount)
{
	uint32_t extend = 0;

	unk_105D38 = (unk_105D38 - amount) & 0x1FFu;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Increments the wave score slot counter with carry and redraws the score display. */
void advance_wave_score_slot(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = (uint16_t)(t1 + 1u) < t1;
	extend = carry;
	unk_105D22 = t1 + 1u;
	draw_wave_score_display(extend);
}

/* Decrements the wave score slot counter with borrow and redraws the score display. */
void retreat_wave_score_slot(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = t1 == 0u;
	extend = carry;
	unk_105D22 = t1 - 1u;
	draw_wave_score_display(extend);
}

/* Dispatches a scroll layer display command from the control table, advancing or retreating the scroll
   layer index and adjusting the wave score slot with carry or zero checks. */
void dispatch_scroll_layer_display_step(void)
{
	uint32_t extend = 0;
	uint32_t a6 = 0, d3 = 0;

	a6 = colour_editor_keys_00bd52_ADDRESS;
	update_scroll_state(&d3, &a6, &extend);
	switch (a6)
	{
	case refresh_scroll_display_ADDRESS:
		refresh_scroll_display();
		return;
	case advance_scroll_layer_ADDRESS:
		advance_scroll_layer((uint8_t)d3);
		return;
	case retreat_scroll_layer_ADDRESS:
		retreat_scroll_layer((uint8_t)d3);
		return;
	case advance_wave_score_slot_with_carry_ADDRESS:
		advance_wave_score_slot_with_carry();
		return;
	case retreat_wave_score_slot_with_zero_ADDRESS:
		retreat_wave_score_slot_with_zero();
		return;
	}
}

/* Advances the scroll layer index by a count, flushes the scroll layer data, and redraws the score
   display. */
void advance_scroll_layer(uint8_t count)
{
	uint32_t extend = 0;

	unk_105D3A = (unk_105D3A + count) & 3u;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Retreats the scroll layer index by a count, flushes the scroll layer data, and redraws the score
   display. */
void retreat_scroll_layer(uint8_t count)
{
	uint32_t extend = 0;

	unk_105D3A = (unk_105D3A - count) & 3u;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Increments the wave score slot counter and redraws the score display when the value wraps around. */
void advance_wave_score_slot_with_carry(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = (uint16_t)(t1 + 1u) < t1;
	extend = carry;
	unk_105D22 = t1 + 1u;
	draw_wave_score_display(extend);
}

/* Decrements the wave score slot counter and redraws the score display when the value reaches zero. */
void retreat_wave_score_slot_with_zero(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = t1 == 0u;
	extend = carry;
	unk_105D22 = t1 - 1u;
	draw_wave_score_display(extend);
}

/* Dispatches a wave display countdown command from the control table, stepping the wave display index
   forward or backward, clearing the countdown, or ticking it down. */
void dispatch_wave_display_countdown_step(void)
{
	uint32_t extend = 0;
	uint32_t a6 = 0, d3 = 0;

	a6 = colour_editor_keys_00bdba_ADDRESS;
	update_scroll_state(&d3, &a6, &extend);
	switch (a6)
	{
	case refresh_scroll_display_ADDRESS:
		refresh_scroll_display();
		return;
	case advance_wave_display_index_ADDRESS:
		advance_wave_display_index((uint8_t)d3);
		return;
	case step_wave_display_back_ADDRESS:
		step_wave_display_back((uint8_t)d3);
		return;
	case clear_wave_display_countdown_ADDRESS:
		clear_wave_display_countdown(extend);
		return;
	case tick_wave_display_countdown_ADDRESS:
		tick_wave_display_countdown();
		return;
	}
}

/* Steps the wave display index forward by the given amount, wrapping at zero, then redraws the scroll
   layer and score display. */
void advance_wave_display_index(uint8_t step)
{
	uint32_t extend = 0;
	uint16_t d7 = 0;
	uint16_t t1 = 0;

	t1 = (unk_105D3C + step) & 0xFFu;
	d7 = t1;
	if (t1 == 0u)
		d7 = 1u;
	unk_105D3C = d7;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Steps the wave display index backward by the given amount, wrapping at 255, then redraws the scroll
   layer and score display. */
void step_wave_display_back(uint8_t step)
{
	uint32_t extend = 0;
	uint16_t d7 = 0;
	uint16_t t1 = 0;

	t1 = (unk_105D3C - step) & 0xFFu;
	d7 = t1;
	if (t1 == 0u)
		d7 = 0xFFu;
	unk_105D3C = d7;
	extend = write_scroll_layer_data();
	draw_wave_score_display(extend);
}

/* Clears the wave display countdown to zero and redraws the score display. */
void clear_wave_display_countdown(uint32_t extend)
{
	unk_105D22 = 0u;
	draw_wave_score_display(extend);
}

/* Decrements the wave display countdown and redraws the score display, passing one when the countdown
   was already zero. */
void tick_wave_display_countdown(void)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	t1 = unk_105D22;
	carry = t1 == 0u;
	extend = carry;
	unk_105D22 = t1 - 1u;
	draw_wave_score_display(extend);
}

/* Updates the scrolling layer's state from the control flags and fetches a value from the table. */
void update_scroll_state(uint32_t *p_scroll_state, uint32_t *p_table, uint32_t *p_extend)
{
	uint32_t extend = *p_extend;
	uint32_t carry = 0;
	uint16_t d7 = 0;
	uint32_t d4 = 0;

	unk_105D40 = 0u;
	*p_scroll_state = 1u;
	d4 = 0u;
	update_layer_scroll_state(p_scroll_state, &d4);
	d7 = (uint16_t)d4;
	carry = d7 >> 14;
	extend = carry;
	*p_table = mem_read32(*p_table + (uint16_t)((uint32_t)d7 << 2));
	*p_extend = extend;
}

/* Updates the scrolling layer's horizontal and vertical step from the control flags, cycling through
   different speeds when a direction bit is held. */
void update_layer_scroll_state(uint32_t *p_scroll_state, uint32_t *p_scroll_step)
{
	uint16_t scroll_state = (uint16_t)*p_scroll_state;
	uint16_t scroll_step = (uint16_t)*p_scroll_step;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	if ((unk_104058 & 0x10u) != 0u)
		scroll_state = 0x10u;
	if ((unk_104058 & 0x20u) != 0u)
		unk_105D40 = 1u;
	if ((unk_104058 & 4u) != 0u)
	{
		if ((unk_10405C & 4u) == 0u)
		{
			scroll_step = 1u;
			unk_105D24 = 0xAu;
		}
		else
		{
			t1 = unk_105D24;
			unk_105D24 = t1 - 1u;
			if (t1 == 1u)
			{
				scroll_step = 1u;
				unk_105D24 = 0xAu;
			}
		}
	}
	else if ((unk_104058 & 8u) != 0u)
	{
		if ((unk_10405C & 8u) == 0u)
		{
			scroll_step = 2u;
			unk_105D24 = 0xAu;
		}
		else
		{
			t2 = unk_105D24;
			unk_105D24 = t2 - 1u;
			if (t2 == 1u)
			{
				scroll_step = 2u;
				unk_105D24 = 0xAu;
			}
		}
	}
	else if ((unk_104058 & 2u) != 0u)
	{
		if ((unk_10405C & 2u) == 0u)
		{
			scroll_step = 3u;
			unk_105D24 = 0xCu;
		}
		else
		{
			t3 = unk_105D24;
			unk_105D24 = t3 - 1u;
			if (t3 == 1u)
			{
				scroll_step = 3u;
				unk_105D24 = 0xCu;
			}
		}
	}
	else if ((unk_104058 & 1u) != 0u)
	{
		if ((unk_10405C & 1u) == 0u)
		{
			scroll_step = 4u;
			unk_105D24 = 0xCu;
		}
		else
		{
			t4 = unk_105D24;
			unk_105D24 = t4 - 1u;
			if (t4 == 1u)
			{
				scroll_step = 4u;
				unk_105D24 = 0xCu;
			}
		}
	}
	*p_scroll_state = (*p_scroll_state & 0xFFFF0000u) | scroll_state;
	*p_scroll_step = (*p_scroll_step & 0xFFFF0000u) | scroll_step;
}

/* Reads the scroll layer data from video memory into the shadow variables. */
uint32_t read_scroll_layer_data(void)
{
	uint32_t extend = 0;
	uint32_t scroll_address = 0;

	get_scroll_position(&scroll_address, &extend);
	unk_105D2A = (unk_105D2A & 0xFF00u) | (io_read8(scroll_address + 1u) & 0xFFu);
	unk_105D2C = (unk_105D2C & 0xFF00u) | (io_read8(scroll_address) & 0xFFu);
	unk_105D2E = io_read16(scroll_address + 4u);
	unk_105D30 = (unk_105D30 & 0xFF00u) | (io_read8(scroll_address + 0x19u) & 0xFFu);
	unk_105D32 = io_read16(scroll_address + 0xCu);
	unk_105D34 = io_read16(scroll_address + 8u);
	unk_105D36 = io_read16(scroll_address + 0x10u);
	unk_105D38 = io_read16(scroll_address + 0x14u);
	unk_105D3A = (unk_105D3A & 0xFF00u) | (io_read8(scroll_address + 0x18u) & 0xFFu);
	return extend;
}

/* Writes the scroll layer data from the shadow variables to video memory. */
uint32_t write_scroll_layer_data(void)
{
	uint32_t extend = 0;
	uint32_t scroll_address = 0;

	get_scroll_position(&scroll_address, &extend);
	io_write8(scroll_address + 1u, (uint8_t)unk_105D2A);
	io_write8(scroll_address, (uint8_t)unk_105D2C);
	io_write16(scroll_address + 4u, unk_105D2E);
	io_write8(scroll_address + 0x19u, (uint8_t)unk_105D30);
	io_write16(scroll_address + 0xCu, unk_105D32);
	io_write16(scroll_address + 8u, unk_105D34);
	io_write16(scroll_address + 0x10u, unk_105D36);
	io_write16(scroll_address + 0x14u, unk_105D38);
	io_write8(scroll_address + 0x18u, (uint8_t)unk_105D3A);
	return extend;
}

/* Reads a single byte from the scroll layer's video memory into the shadow variable. */
uint32_t read_scroll_layer_byte(void)
{
	uint32_t extend = 0;
	uint32_t scroll_address = 0;

	get_scroll_position(&scroll_address, &extend);
	unk_105D3E = io_read8(scroll_address);
	return extend;
}

/* Writes the shadow byte to the scroll layer, or reads back the scroll position and toggles its high bit
   when the corresponding flag is set. */
uint32_t update_scroll_layer(uint32_t extend)
{
	uint32_t scroll_address = 0;

	if ((unk_105D3E & 0x80u) == 0u)
		return extend;
	if (unk_105D40 == 0u)
		return write_scroll_layer_byte();
	get_scroll_position(&scroll_address, &extend);
	io_write8(scroll_address, io_read8(scroll_address) & 0x7Fu);
	if ((unk_104176 & 1u) != 0u)
		io_write8(scroll_address, io_read8(scroll_address) | 0x80u);
	return extend;
}

/* Writes the shadow byte value to the scroll layer's video memory. */
uint32_t write_scroll_layer_byte(void)
{
	uint32_t extend = 0;
	uint32_t scroll_address = 0;

	get_scroll_position(&scroll_address, &extend);
	io_write8(scroll_address, unk_105D3E);
	return extend;
}

/* Calculates the scroll offset from the position counter and returns the corresponding tile address. */
void get_scroll_position(uint32_t *p_scroll_address, uint32_t *p_extend)
{
	uint32_t extend = *p_extend;
	uint32_t carry = 0;
	uint32_t d7 = 0;

	d7 = unk_105D28;
	carry = (d7 >> 9) & 1u;
	extend = carry;
	d7 = (uint16_t)(d7 << 7);
	*p_scroll_address = 0x180000u + d7;
	*p_extend = extend;
}

/* Reads a hex format word from the data stream, then writes the score digits for the current wave into
   the display buffer at each slot position. */
void draw_wave_score_display(uint32_t extend)
{
	uint8_t digit = 0;
	uint16_t score_value = 0;
	uint32_t buffer_pointer = 0, data_pointer = 0, ignored = 0;

	data_pointer = text_00c1c8_ADDRESS;
	read_hex_word_from_data(&ignored, &data_pointer, &extend);
	if (unk_105D22 != 0u || (unk_104176 & 7u) != 0u)
	{
		score_value = unk_105D28;
		buffer_pointer = data_00c2b8;
		extend = write_score_digits(score_value, buffer_pointer);
	}
	if (unk_105D22 != 1u || (unk_104176 & 7u) != 0u)
	{
		score_value = unk_105D2A;
		buffer_pointer = data_00c2bc;
		extend = write_score_digits(score_value, buffer_pointer);
	}
	if (unk_105D22 != 2u || (unk_104176 & 7u) != 0u)
	{
		score_value = unk_105D2C;
		buffer_pointer = data_00c2c0;
		extend = write_score_digits(score_value, buffer_pointer);
	}
	if (unk_105D22 != 3u || (unk_104176 & 7u) != 0u)
	{
		score_value = unk_105D2E;
		buffer_pointer = data_00c2c4;
		write_wave_score_digits(score_value, buffer_pointer, extend);
	}
	if (unk_105D22 != 4u || (unk_104176 & 7u) != 0u)
	{
		score_value = unk_105D30;
		buffer_pointer = data_00c2c8;
		extend = write_score_digits(score_value, buffer_pointer);
	}
	if (unk_105D22 != 5u || (unk_104176 & 7u) != 0u)
	{
		score_value = unk_105D32;
		buffer_pointer = data_00c2cc;
		write_score_high_byte(score_value, buffer_pointer);
	}
	if (unk_105D22 != 6u || (unk_104176 & 7u) != 0u)
	{
		score_value = unk_105D34;
		buffer_pointer = data_00c2d0;
		write_score_high_byte(score_value, buffer_pointer);
	}
	if (unk_105D22 != 7u || (unk_104176 & 7u) != 0u)
	{
		score_value = unk_105D36;
		buffer_pointer = data_00c2d4;
		write_score_high_byte(score_value, buffer_pointer);
	}
	if (unk_105D22 != 8u || (unk_104176 & 7u) != 0u)
	{
		score_value = unk_105D38;
		buffer_pointer = data_00c2d8;
		write_score_high_byte(score_value, buffer_pointer);
	}
	if (unk_105D22 != 9u || (unk_104176 & 7u) != 0u)
	{
		digit = (uint8_t)unk_105D3A;
		buffer_pointer = data_00c2dc;
		extend = write_bcd_digit_to_buffer(digit, buffer_pointer, extend);
	}
	if (unk_105D22 != 0xAu || (unk_104176 & 7u) != 0u)
	{
		score_value = unk_105D3C;
		buffer_pointer = data_00c2e0;
		extend = write_score_digits(score_value, buffer_pointer);
	}
}

/* Sets up tile RAM as the destination and copies a block of metatile data from a source table into it
   using the shared copy routine. */
uint32_t copy_text_tile_block(uint32_t source_data, uint32_t source_table, uint32_t source_pointer)
{
	uint8_t copy_flags = 0;
	uint16_t row_count = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	a4 = TILE_RAM + 0x118u;
	copy_flags = 0u;
	r74 = 0u;
	r70 = 9u;
	source_data = (((source_data & ~0xFFu) | (r64 & 0xFFu)) & ~0xFF00u) | (r65 & 0xFF00u);
	row_count = 9u;
	r52 = a4;
	r67 = 7u;
	copy_metatile_block(source_data, row_count, copy_flags, a4, source_table, &ignored, &ignored_2, &ignored_3, &source_pointer);
	return source_pointer;
}

/* Copies a nine-row section of upper small-map metatile data into tile RAM at the upper map area. */
void load_upper_small_map_section(uint32_t map_base_address, uint32_t *p_source_data_pointer, uint32_t *p_source_pointer)
{
	uint8_t copy_flags = 0;
	uint16_t row_count = 0;
	uint32_t a1 = 0, a4 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	a4 = TILE_RAM + 0x1118u;
	a1 = 0x10688Cu;
	copy_flags = unk_106008 & 2u;
	*p_source_data_pointer = unk_10603A;
	r70 = 9u;
	map_base_address = (((map_base_address & ~0xFFu) | (r64 & 0xFFu)) & ~0xFF00u) | (r65 & 0xFF00u);
	row_count = 9u;
	r49 = a1;
	r52 = a4;
	r67 = 7u;
	copy_metatile_block(map_base_address, row_count, copy_flags, a4, *p_source_data_pointer, &ignored, &ignored_2, &ignored_3, p_source_pointer);
}

/* Copies a nine-row section of lower small-map metatile data into tile RAM at the lower map area. */
void load_lower_small_map_section(uint32_t map_base_address, uint32_t *p_source_data_pointer, uint32_t *p_source_pointer)
{
	uint8_t copy_flags = 0;
	uint16_t row_count = 0;
	uint32_t a1 = 0, a4 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	a4 = TILE_RAM + 0x2118u;
	a1 = 0x10688Cu;
	copy_flags = unk_106008 & 0x20u;
	*p_source_data_pointer = unk_10603E;
	r70 = 9u;
	map_base_address = (((map_base_address & ~0xFFu) | (r64 & 0xFFu)) & ~0xFF00u) | (r65 & 0xFF00u);
	row_count = 9u;
	r49 = a1;
	r52 = a4;
	r67 = 7u;
	copy_metatile_block(map_base_address, row_count, copy_flags, a4, *p_source_data_pointer, &ignored, &ignored_2, &ignored_3, p_source_pointer);
}

/* Copies a fifteen-row section of upper large-map metatile data into tile RAM at the upper map area. */
void load_upper_large_map_section(uint32_t map_base_address, uint32_t *p_source_data_pointer, uint32_t *p_source_pointer)
{
	uint8_t copy_flags = 0;
	uint16_t row_count = 0;
	uint32_t a1 = 0, a4 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	a4 = TILE_RAM + 0x1000u;
	a1 = 0x106800u;
	copy_flags = unk_106008 & 2u;
	*p_source_data_pointer = unk_10603A;
	r70 = 0xFu;
	map_base_address = (((map_base_address & ~0xFFu) | (r64 & 0xFFu)) & ~0xFF00u) | (r65 & 0xFF00u);
	row_count = 0xFu;
	r49 = a1;
	r52 = a4;
	r67 = 7u;
	copy_metatile_block(map_base_address, row_count, copy_flags, a4, *p_source_data_pointer, &ignored, &ignored_2, &ignored_3, p_source_pointer);
}

/* Copies a fifteen-row section of lower large-map metatile data into tile RAM at the lower map area. */
void load_lower_large_map_section(uint32_t map_base_address, uint32_t *p_source_data_pointer, uint32_t *p_source_pointer)
{
	uint8_t copy_flags = 0;
	uint16_t row_count = 0;
	uint32_t a1 = 0, a4 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	a4 = TILE_RAM + 0x2000u;
	a1 = 0x106800u;
	copy_flags = unk_106008 & 0x20u;
	*p_source_data_pointer = unk_10603E;
	r70 = 0xFu;
	map_base_address = (((map_base_address & ~0xFFu) | (r64 & 0xFFu)) & ~0xFF00u) | (r65 & 0xFF00u);
	row_count = 0xFu;
	r49 = a1;
	r52 = a4;
	r67 = 7u;
	copy_metatile_block(map_base_address, row_count, copy_flags, a4, *p_source_data_pointer, &ignored, &ignored_2, &ignored_3, p_source_pointer);
}

/* Reads a map block record to set the tile RAM destination, source data, row count, and column count,
   then copies the metatile block. */
uint32_t load_map_block_from_record(uint32_t record_pointer)
{
	uint8_t copy_flags = 0, d2 = 0;
	uint16_t d1 = 0, row_count = 0;
	uint32_t a4 = 0, d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, source_data = 0;

	a4 = mem_read32(record_pointer);
	record_pointer += 4u;
	d0 = mem_read32(record_pointer);
	r64 = d0;
	r65 = d0;
	record_pointer += 4u;
	source_data = mem_read32(record_pointer);
	copy_flags = 0u;
	r74 = 0u;
	record_pointer += 4u;
	d2 = mem_read8(record_pointer);
	record_pointer++;
	d1 = mem_read8(record_pointer);
	d1 = (uint8_t)(d1 - 1u);
	r70 = (uint8_t)(d2 - 1u);
	d0 = (((d0 & ~0xFFu) | (r64 & 0xFFu)) & ~0xFF00u) | (r65 & 0xFF00u);
	row_count = (uint16_t)r70;
	r52 = a4;
	r67 = d1;
	record_pointer++;
	copy_metatile_block(d0, row_count, copy_flags, a4, source_data, &ignored, &ignored_2, &ignored_3, &record_pointer);
	return d0;
}

/* Loads a map block with copy flags set to two, preserving the table index, and copies the metatile
   block from the source table. */
void load_map_block_copy(uint32_t tile_offset, uint32_t *p_base_address, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_table_index, uint32_t *p_tile_index, uint32_t *p_source_data_pointer, uint32_t *p_source_pointer)
{
	*p_copy_flags = 2u;
	r74 = 2u;
	*p_table_index = *p_table_index & 1u;
	load_map_block_from_table((uint8_t)*p_copy_flags, p_base_address, p_column_count, p_row_count, p_table_index, p_tile_index, &tile_offset, p_source_data_pointer, p_source_pointer);
}

/* Loads a map block with copy flags set to a negative value, zeroing the table index, and writes back
   the tile offset from the loaded record. */
void load_map_block_with_source(uint32_t source_pointer, uint32_t *p_base_address, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_table_index, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_source_data_pointer)
{
	uint32_t tile_offset = *p_tile_offset;

	*p_copy_flags = 0xFFFFFF81u;
	r74 = 0xFFFFFF81u;
	*p_table_index = 0u;
	load_map_block_from_table((uint8_t)*p_copy_flags, p_base_address, p_column_count, p_row_count, p_table_index, p_tile_index, &tile_offset, p_source_data_pointer, &source_pointer);
	*p_tile_offset = (*p_tile_offset & 0xFFFF0000u) | (tile_offset & 0xFFFFu);
}

/* Loads a map block with copy flags set to one and a zero table index, using a null base address and
   reading the tile offset from the provided value. */
void load_map_block_no_base(uint32_t tile_offset, uint32_t source_pointer, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_table_index, uint32_t *p_tile_index, uint32_t *p_source_data_pointer)
{
	uint32_t ignored = 0;

	*p_copy_flags = 1u;
	r74 = 1u;
	*p_table_index = 0u;
	load_map_block_from_table((uint8_t)*p_copy_flags, &ignored, p_column_count, p_row_count, p_table_index, p_tile_index, &tile_offset, p_source_data_pointer, &source_pointer);
}

/* Looks up a map block in a table by index, calculates the tile map offset, reads the record fields, and
   copies the metatile block. */
void load_map_block_from_table(uint8_t copy_flags, uint32_t *p_base_address, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_table_index, uint32_t *p_tile_offset, uint32_t *p_tile_index, uint32_t *p_source_data_pointer, uint32_t *p_source_pointer)
{
	uint32_t table_index = *p_table_index;
	uint16_t tile_offset = (uint16_t)*p_tile_offset;
	uint8_t tile_index = (uint8_t)*p_tile_index;
	uint32_t source_pointer = *p_source_pointer;
	uint32_t a1 = 0, a4 = 0, a5 = 0, d0 = 0, d1 = 0, d2 = 0, d6 = 0, d7 = 0, ignored = 0, table = 0;

	table_index = table_index * 0x14u;
	a5 = data_00c3aa_ADDRESS + table_index;
	a1 = DATA32(a5);
	a5 += 4u;
	r50 = DATA32(a5);
	a5 += 4u;
	a4 = DATA32(a5);
	table = r50;
	a5 += 4u;
	calculate_tile_offset(tile_offset, tile_index, table, &ignored, &a1, &a4);
	d0 = DATA32(a5);
	r65 = d0;
	*p_source_data_pointer = mem_read32(DATA32(a5 + 4u));
	d2 = mem_read8(source_pointer);
	source_pointer++;
	d1 = mem_read8(source_pointer);
	d1 = (uint8_t)(d1 - 1u);
	r70 = (uint8_t)(d2 - 1u);
	d0 = (d0 & ~0xFF00u) | (r65 & 0xFF00u);
	*p_row_count = r70;
	r49 = a1;
	r52 = a4;
	r67 = d1;
	source_pointer++;
	copy_metatile_block(d0, (uint16_t)*p_row_count, copy_flags, a4, *p_source_data_pointer, &table_index, &d6, &d7, &source_pointer);
	*p_base_address = d0;
	*p_column_count = d1;
	*p_table_index = table_index;
	*p_tile_offset = d6;
	*p_tile_index = (*p_tile_index & 0xFFFF0000u) | (d7 & 0xFFFFu);
	*p_source_pointer = source_pointer;
}

/* Reads a metatile block header from the command stream and copies its rows into tile RAM through
   copy_metatile_block. */
void load_metatile_block(uint32_t *p_result, uint32_t *p_source_data, uint32_t *p_command_stream)
{
	uint32_t command_stream = *p_command_stream;
	uint8_t d2 = 0;
	uint16_t d1 = 0, d3 = 0, row_count = 0;
	uint32_t a1 = 0, a4 = 0, d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	a4 = mem_read32(command_stream);
	command_stream += 4u;
	d0 = mem_read32(command_stream);
	r64 = d0;
	r65 = d0;
	command_stream += 4u;
	a1 = mem_read32(command_stream);
	command_stream += 4u;
	*p_source_data = mem_read32(command_stream);
	command_stream += 4u;
	d3 = mem_read16(command_stream);
	r74 = d3;
	command_stream += 2u;
	d2 = mem_read8(command_stream);
	command_stream++;
	d1 = mem_read8(command_stream);
	d1 = (uint8_t)(d1 - 1u);
	r70 = (uint8_t)(d2 - 1u);
	d0 = (((d0 & ~0xFFu) | (r64 & 0xFFu)) & ~0xFF00u) | (r65 & 0xFF00u);
	row_count = (uint16_t)r70;
	r49 = a1;
	r52 = a4;
	r67 = d1;
	command_stream++;
	*p_command_stream = command_stream;
	copy_metatile_block(d0, row_count, (uint8_t)d3, a4, *p_source_data, &ignored, &ignored_2, &ignored_3, p_command_stream);
	*p_result = d0;
}

/* Copies rows of metatile data from a source table into tile RAM and a work buffer, advancing the source
   pointer and returning the new offsets. */
void copy_metatile_block(uint32_t source_limit, uint16_t row_count, uint8_t copy_flags, uint32_t tile_ram_base, uint32_t source_data, uint32_t *p_count, uint32_t *p_tile_ram_offset, uint32_t *p_source_offset, uint32_t *p_source_pointer)
{
	uint8_t d7 = 0;
	uint16_t count = 0, count_2 = 0, source_offset = 0;
	uint32_t a1 = 0, a2 = 0, d6 = 0, tile_ram_offset = 0, value = 0;
	uint32_t stack = 0, saved_r49 = 0, stack_C = 0;
	uint16_t t11 = 0, t12 = 0, t13 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0;

	do
	{
		count = (uint16_t)row_count;
		saved_r49 = r49;
		stack = (tile_ram_base & ~0xFFFFu) | (r52 & 0xFFFFu);
		do
		{
			read_metatile_data(copy_flags, &value, p_source_pointer);
			stack_C = source_data;
			source_data += (int16_t)(value << 5);
			count_2 = 3u;
			do
			{
				if ((copy_flags & 0x80u) == 0u)
				{
					t1 = (tile_ram_base & ~0xFFFFu) | (r52 & 0xFFFFu);
					tile_ram_base = ((tile_ram_base & ~0xFFFFu) | (r52 & 0xFFFFu)) + 1u;
					mem_write8(t1, mem_read8(source_data));
					source_data++;
					t2 = tile_ram_base;
					tile_ram_base++;
					mem_write8(t2, mem_read8(source_data));
					source_data++;
					t3 = tile_ram_base;
					tile_ram_base++;
					mem_write8(t3, mem_read8(source_data));
					source_data++;
					t4 = tile_ram_base;
					tile_ram_base++;
					mem_write8(t4, mem_read8(source_data));
					source_data++;
					t5 = tile_ram_base;
					tile_ram_base++;
					mem_write8(t5, mem_read8(source_data));
					source_data++;
					t6 = tile_ram_base;
					tile_ram_base++;
					mem_write8(t6, mem_read8(source_data));
					source_data++;
					t7 = tile_ram_base;
					tile_ram_base++;
					mem_write8(t7, mem_read8(source_data));
					source_data++;
					t8 = tile_ram_base;
					mem_write8(t8, mem_read8(source_data));
					tile_ram_base += 0x79u;
					r52 = tile_ram_base;
					source_data++;
				}
				if ((copy_flags & 1u) != 0u)
				{
					a2 = r50 + 1u;
					a1 = r49 + 1u;
					mem_write8(r49, mem_read8(r50));
					t9 = a1;
					a1++;
					mem_write8(t9, mem_read8(a2));
					a2++;
					t10 = a1;
					a1++;
					mem_write8(t10, mem_read8(a2));
					a2++;
					r50 = a2 + 1u;
					mem_write8(a1, mem_read8(a2));
					r49 = a1 + 0x3Du;
				}
				t11 = count_2 - 1u;
				count_2 = t11;
			} while (t11 != 0xFFFFu);
			source_data = stack_C;
			d6 = ((tile_ram_base & ~0xFFFFu) | (r52 & 0xFFFFu)) - 0x200u;
			d7 = (uint8_t)(uint16_t)d6;
			d6 &= ~0x7Fu;
			d6 = (d6 & ~0xFFFFu) | (uint16_t)(d6 + ((d7 + 8u) & 0x7Fu));
			tile_ram_base = d6;
			r52 = tile_ram_base;
			tile_ram_offset = r49 - 0x100u;
			source_offset = (uint16_t)tile_ram_offset;
			tile_ram_offset &= ~0x3Fu;
			source_offset = (source_offset + 4u) & 0x3Fu;
			tile_ram_offset = (tile_ram_offset & ~0xFFFFu) | (uint16_t)(tile_ram_offset + source_offset);
			r49 = tile_ram_offset;
			t12 = count - 1u;
			count = t12;
		} while (t12 != 0xFFFFu);
		a1 = saved_r49;
		tile_ram_base = stack + 0x200u;
		r52 = tile_ram_base;
		if (source_limit <= tile_ram_base)
		{
			tile_ram_base -= 0x1000u;
			r52 = tile_ram_base;
		}
		a1 += 0x100u;
		r49 = a1;
		if (a1 >= unk_107000_ADDRESS)
			r49 = a1 - 0x800u;
		t13 = r67 - 1u;
		r67 = t13;
	} while (t13 != 0xFFFFu);
	r79 = count;
	r82 = tile_ram_offset;
	r84 = tile_ram_offset;
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_tile_ram_offset = tile_ram_offset;
	*p_source_offset = (*p_source_offset & 0xFFFF0000u) | source_offset;
}

/* Reads a byte or word from the source table based on the read type, updating the source pointer and
   returning the value. */
void read_metatile_data(uint8_t read_type, uint32_t *p_value, uint32_t *p_source)
{
	uint32_t d6 = 0;

	d6 = (uint8_t)read_type;
	d6 = d6 & 3u;
	if (d6 == 0u)
	{
		*p_value = mem_read8(*p_source);
		(*p_source)++;
		return;
	}
	if (d6 == 1u)
	{
		*p_value = mem_read16(*p_source);
		r50 = metatile_attributes_05e1da_ADDRESS + (uint16_t)(((*p_value >> 8) & 0xFEu) << 3);
		*p_value = *p_value & 0x1FFu;
		*p_source += 2u;
		return;
	}
	*p_value = mem_read16(*p_source);
	*p_source += 2u;
}

/* Computes the tile map offset and address from the base offset and index, storing the result in the
   destination and buffer pointers. */
void calculate_tile_offset(uint16_t base_offset, uint16_t index, uint32_t table, uint32_t *p_value, uint32_t *p_destination, uint32_t *p_buffer)
{
	uint16_t value = 0;

	value = (uint16_t)(mem_read16(table) - 0xF8u);
	index = (uint16_t)((((((uint8_t)~index - value) & 0xFFu) << 3) & 0xFF00u) + 0x80u + ((((base_offset + (mem_read16(*p_destination) - 0x160u)) & 0x1FFu) >> 3) & ~3u));
	*p_destination = 0x106800u + index;
	*p_buffer += (uint16_t)((uint32_t)index << 1);
	*p_value = (*p_value & 0xFFFF0000u) | value;
}

/* Reads a display command header from the stream and dispatches to the matching sub-handler for rows,
   scripts, or display lists. */
uint32_t dispatch_display_command(uint32_t command_stream)
{
	uint8_t count = 0;
	uint16_t d2 = 0;
	uint32_t a1 = 0, a4 = 0;

	a4 = mem_read32(command_stream);
	r52 = a4;
	count = 0xFFu;
	r74 = 0xFFFFFFFFu;
	command_stream += 4u;
	d2 = mem_read8(command_stream);
	command_stream++;
	r64 = (uint16_t)(0u - (((uint32_t)d2 << 1) - 0x80u));
	r65 = r64;
	r67 = (uint8_t)(mem_read8(command_stream) - 1u);
	r70 = (uint8_t)(d2 - 1u);
	command_stream++;
	a1 = TABLE32(code_table_00c532, (uint32_t)(int16_t)((uint32_t)(int8_t)mem_read8(command_stream) << 2));
	command_stream++;
	switch (a1)
	{
	case fill_display_rows_ADDRESS:
		r49 = a1;
		return fill_display_rows(count, a4, command_stream);
	case skip_display_command_ADDRESS:
		r49 = a1;
		skip_display_command();
		return command_stream;
	case execute_script_commands_ADDRESS:
		r49 = a1;
		return execute_script_commands(count, a4, command_stream);
	case decode_display_list_ADDRESS:
		r49 = a1;
		return decode_display_list(count, a4, command_stream);
	case decode_display_list_loop_ADDRESS:
		return decode_display_list_loop(count, a4, command_stream);
	case execute_display_list_ADDRESS:
		r49 = a1;
		return execute_display_list(count, a4, command_stream);
	}
	unreachable();
}

/* Fills display rows from a command stream, writing colour bytes to video RAM row by row and dispatching
   sub-commands for jumps, calls, and returns. */
uint32_t fill_display_rows(uint16_t count, uint32_t destination, uint32_t command_stream)
{
	uint8_t d4 = 0, d5 = 0, d6 = 0;
	uint32_t a1 = 0;
	uint8_t t3 = 0;
	uint16_t t4 = 0, t5 = 0, t6 = 0, t7 = 0;
	uint32_t t1 = 0, t2 = 0;

	for (;;)
	{
		d6 = mem_read8(command_stream);
		command_stream++;
		d4 = mem_read8(command_stream);
		command_stream++;
		d5 = mem_read8(command_stream);
		command_stream++;
		if ((int16_t)((count & ~0xFF00u) | (r74 & 0xFF00u)) < 0)
		{
			count = (uint16_t)r70;
			r74 = count;
		}
		for (;;)
		{
			t1 = (destination & ~0xFFFFu) | (r52 & 0xFFFFu);
			destination = ((destination & ~0xFFFFu) | (r52 & 0xFFFFu)) + 1u;
			mem_write8(t1, d4);
			t2 = destination;
			destination++;
			r52 = destination;
			mem_write8(t2, d5);
			t3 = d6;
			d6 = (uint8_t)(t3 - 1u);
			if (t3 == 1u)
				break;
			t4 = ((count & ~0xFF00u) | (r74 & 0xFF00u)) - 1u;
			count = t4;
			r74 = count;
			if (t4 != 0xFFFFu)
				continue;
			destination += (int16_t)((r64 & 0xFFu) | (r65 & 0xFF00u));
			r52 = destination;
			t5 = r67 - 1u;
			r67 = t5;
			if (t5 == 0xFFFFu)
			{
				r76 = d4;
				r79 = d5;
				r82 = d6;
				skip_display_command();
				return command_stream;
			}
			count = (uint16_t)r70;
			r74 = count;
		}
		t6 = (count & ~0xFF00u) | (r74 & 0xFF00u);
		count = (uint16_t)(t6 - 1u);
		r74 = count;
		if (t6 == 0u)
		{
			destination += (int16_t)((r64 & 0xFFu) | (r65 & 0xFF00u));
			r52 = destination;
			t7 = r67 - 1u;
			r67 = t7;
			if (t7 == 0xFFFFu)
			{
				r76 = d4;
				r79 = d5;
				r82 = d6;
				return command_stream;
			}
		}
		a1 = TABLE32(code_table_00c532, (uint32_t)(int16_t)((uint32_t)(int8_t)mem_read8(command_stream) << 2));
		r49 = a1;
		command_stream++;
		switch (a1)
		{
		case fill_display_rows_ADDRESS:
			continue;
		case skip_display_command_ADDRESS:
			break;
		case execute_script_commands_ADDRESS:
			r76 = (r76 & ~0xFFu) | d4;
			r79 = d5;
			return execute_script_commands(count, destination, command_stream);
		case decode_display_list_ADDRESS:
			r76 = (r76 & ~0xFFu) | d4;
			r79 = d5;
			return decode_display_list(count, destination, command_stream);
		case decode_display_list_loop_ADDRESS:
			r79 = d5;
			r82 = d6;
			return decode_display_list_loop((uint8_t)count, destination, command_stream);
		case execute_display_list_ADDRESS:
			r76 = (r76 & ~0xFFu) | d4;
			return execute_display_list(count, destination, command_stream);
		}
		break;
	}
	r76 = d4;
	r79 = d5;
	r82 = d6;
	skip_display_command();
	return command_stream;
}

/* This routine does nothing and returns immediately without changing any data. */
void skip_display_command(void)
{
}

/* Executes a sequence of script commands that write bytes to a destination buffer, handling row and
   column counters and dispatching to sub-handlers. */
uint32_t execute_script_commands(uint16_t count, uint32_t destination, uint32_t script)
{
	uint8_t d6 = 0;
	uint32_t a1 = 0;
	uint8_t t3 = 0;
	uint16_t t4 = 0, t5 = 0, t6 = 0, t7 = 0;
	uint32_t t1 = 0, t2 = 0;

	for (;;)
	{
		d6 = mem_read8(script);
		script++;
		if ((int16_t)((count & ~0xFF00u) | (r74 & 0xFF00u)) < 0)
		{
			count = (uint16_t)r70;
			r74 = count;
		}
		for (;;)
		{
			t1 = (destination & ~0xFFFFu) | (r52 & 0xFFFFu);
			destination = ((destination & ~0xFFFFu) | (r52 & 0xFFFFu)) + 1u;
			mem_write8(t1, r76);
			t2 = destination;
			destination++;
			r52 = destination;
			mem_write8(t2, mem_read8(script));
			t3 = d6;
			d6 = (uint8_t)(t3 - 1u);
			script++;
			if (t3 == 1u)
				break;
			t4 = ((count & ~0xFF00u) | (r74 & 0xFF00u)) - 1u;
			count = t4;
			r74 = count;
			if (t4 != 0xFFFFu)
				continue;
			destination += (int16_t)((r64 & 0xFFu) | (r65 & 0xFF00u));
			r52 = destination;
			t5 = r67 - 1u;
			r67 = t5;
			if (t5 == 0xFFFFu)
			{
				r82 = d6;
				return script;
			}
			count = (uint16_t)r70;
			r74 = count;
		}
		t6 = (count & ~0xFF00u) | (r74 & 0xFF00u);
		count = (uint16_t)(t6 - 1u);
		r74 = count;
		if (t6 == 0u)
		{
			destination += (int16_t)((r64 & 0xFFu) | (r65 & 0xFF00u));
			r52 = destination;
			t7 = r67 - 1u;
			r67 = t7;
			if (t7 == 0xFFFFu)
			{
				r82 = d6;
				return script;
			}
		}
		a1 = TABLE32(code_table_00c532, (uint32_t)(int16_t)((uint32_t)(int8_t)mem_read8(script) << 2));
		r49 = a1;
		script++;
		switch (a1)
		{
		case fill_display_rows_ADDRESS:
			return fill_display_rows(count, destination, script);
		case skip_display_command_ADDRESS:
			r82 = d6;
			skip_display_command();
			return script;
		case execute_script_commands_ADDRESS:
			continue;
		case decode_display_list_ADDRESS:
			return decode_display_list(count, destination, script);
		case decode_display_list_loop_ADDRESS:
			r82 = d6;
			return decode_display_list_loop((uint8_t)count, destination, script);
		case execute_display_list_ADDRESS:
			return execute_display_list(count, destination, script);
		}
	}
	unreachable();
}

/* Decodes a display list from the source buffer, writing bytes to video RAM and dispatching opcodes
   through the code table. */
uint32_t decode_display_list(uint16_t count, uint32_t destination, uint32_t source)
{
	uint8_t d6 = 0;
	uint32_t a1 = 0;
	uint8_t t3 = 0;
	uint16_t t4 = 0, t5 = 0, t6 = 0, t7 = 0;
	uint32_t t1 = 0, t2 = 0;

	for (;;)
	{
		d6 = mem_read8(source);
		source++;
		if ((int16_t)((count & ~0xFF00u) | (r74 & 0xFF00u)) < 0)
		{
			count = (uint16_t)r70;
			r74 = count;
		}
		for (;;)
		{
			t1 = (destination & ~0xFFFFu) | (r52 & 0xFFFFu);
			destination = ((destination & ~0xFFFFu) | (r52 & 0xFFFFu)) + 1u;
			mem_write8(t1, mem_read8(source));
			t2 = destination;
			destination++;
			r52 = destination;
			source++;
			mem_write8(t2, mem_read8(source));
			t3 = d6;
			d6 = (uint8_t)(t3 - 1u);
			source++;
			if (t3 == 1u)
				break;
			t4 = ((count & ~0xFF00u) | (r74 & 0xFF00u)) - 1u;
			count = t4;
			r74 = count;
			if (t4 != 0xFFFFu)
				continue;
			destination += (int16_t)((r64 & 0xFFu) | (r65 & 0xFF00u));
			r52 = destination;
			t5 = r67 - 1u;
			r67 = t5;
			if (t5 == 0xFFFFu)
			{
				r82 = d6;
				return source;
			}
			count = (uint16_t)r70;
			r74 = count;
		}
		t6 = (count & ~0xFF00u) | (r74 & 0xFF00u);
		count = (uint16_t)(t6 - 1u);
		r74 = count;
		if (t6 == 0u)
		{
			destination += (int16_t)((r64 & 0xFFu) | (r65 & 0xFF00u));
			r52 = destination;
			t7 = r67 - 1u;
			r67 = t7;
			if (t7 == 0xFFFFu)
			{
				r82 = d6;
				return source;
			}
		}
		a1 = TABLE32(code_table_00c532, (uint32_t)(int16_t)((uint32_t)(int8_t)mem_read8(source) << 2));
		r49 = a1;
		source++;
		switch (a1)
		{
		case fill_display_rows_ADDRESS:
			return fill_display_rows(count, destination, source);
		case skip_display_command_ADDRESS:
			r82 = d6;
			skip_display_command();
			return source;
		case execute_script_commands_ADDRESS:
			return execute_script_commands(count, destination, source);
		case decode_display_list_ADDRESS:
			continue;
		case decode_display_list_loop_ADDRESS:
			r82 = d6;
			return decode_display_list_loop((uint8_t)count, destination, source);
		case execute_display_list_ADDRESS:
			return execute_display_list(count, destination, source);
		}
	}
	unreachable();
}

/* Reads an opcode byte then dispatches it through the code table, looping on the loop opcode and falling
   through to the final case otherwise. */
uint32_t decode_display_list_loop(uint8_t count, uint32_t destination, uint32_t source)
{
	uint32_t a1 = 0;

	for (;;)
	{
		r76 = (r76 & ~0xFFu) | mem_read8(source);
		source++;
		a1 = TABLE32(code_table_00c532, (uint32_t)(int16_t)((uint32_t)(int8_t)mem_read8(source) << 2));
		source++;
		switch (a1)
		{
		case fill_display_rows_ADDRESS:
			r49 = a1;
			return fill_display_rows(count, destination, source);
		case skip_display_command_ADDRESS:
			r49 = a1;
			skip_display_command();
			return source;
		case execute_script_commands_ADDRESS:
			r49 = a1;
			return execute_script_commands(count, destination, source);
		case decode_display_list_ADDRESS:
			r49 = a1;
			return decode_display_list(count, destination, source);
		case decode_display_list_loop_ADDRESS:
			continue;
		case execute_display_list_ADDRESS:
			break;
		}
		break;
	}
	r49 = a1;
	return execute_display_list(count, destination, source);
}

/* Executes a display command list, writing bytes to video memory and branching to sub-commands until the
   list ends. */
uint32_t execute_display_list(uint16_t count, uint32_t destination, uint32_t command_stream)
{
	uint8_t d5 = 0, d6 = 0;
	uint32_t a1 = 0;
	uint8_t t3 = 0;
	uint16_t t4 = 0, t5 = 0, t6 = 0, t7 = 0;
	uint32_t t1 = 0, t2 = 0;

	for (;;)
	{
		d5 = mem_read8(command_stream);
		command_stream++;
		d6 = mem_read8(command_stream);
		command_stream++;
		if ((int16_t)((count & ~0xFF00u) | (r74 & 0xFF00u)) < 0)
		{
			count = (uint16_t)r70;
			r74 = count;
		}
		for (;;)
		{
			t1 = (destination & ~0xFFFFu) | (r52 & 0xFFFFu);
			destination = ((destination & ~0xFFFFu) | (r52 & 0xFFFFu)) + 1u;
			mem_write8(t1, r76);
			t2 = destination;
			destination++;
			r52 = destination;
			mem_write8(t2, d5);
			d5++;
			t3 = d6;
			d6 = (uint8_t)(t3 - 1u);
			if (t3 == 1u)
				break;
			t4 = ((count & ~0xFF00u) | (r74 & 0xFF00u)) - 1u;
			count = t4;
			r74 = count;
			if (t4 != 0xFFFFu)
				continue;
			destination += (int16_t)((r64 & 0xFFu) | (r65 & 0xFF00u));
			r52 = destination;
			t5 = r67 - 1u;
			r67 = t5;
			if (t5 == 0xFFFFu)
			{
				r79 = d5;
				r82 = d6;
				return command_stream;
			}
			count = (uint16_t)r70;
			r74 = count;
		}
		t6 = (count & ~0xFF00u) | (r74 & 0xFF00u);
		count = (uint16_t)(t6 - 1u);
		r74 = count;
		if (t6 == 0u)
		{
			destination += (int16_t)((r64 & 0xFFu) | (r65 & 0xFF00u));
			r52 = destination;
			t7 = r67 - 1u;
			r67 = t7;
			if (t7 == 0xFFFFu)
			{
				r79 = d5;
				r82 = d6;
				return command_stream;
			}
		}
		a1 = TABLE32(code_table_00c532, (uint32_t)(int16_t)((uint32_t)(int8_t)mem_read8(command_stream) << 2));
		r49 = a1;
		command_stream++;
		switch (a1)
		{
		case fill_display_rows_ADDRESS:
			return fill_display_rows(count, destination, command_stream);
		case skip_display_command_ADDRESS:
			r79 = d5;
			r82 = d6;
			skip_display_command();
			return command_stream;
		case execute_script_commands_ADDRESS:
			r79 = d5;
			return execute_script_commands(count, destination, command_stream);
		case decode_display_list_ADDRESS:
			r79 = d5;
			return decode_display_list(count, destination, command_stream);
		case decode_display_list_loop_ADDRESS:
			r79 = d5;
			r82 = d6;
			return decode_display_list_loop((uint8_t)count, destination, command_stream);
		case execute_display_list_ADDRESS:
			continue;
		}
	}
	unreachable();
}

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

/* Unused: Walks a table of word-length and 32-bit address pairs and writes each length byte to its
   address, stopping at a sentinel. */
void unreached_00c862(uint32_t source_table)
{
	uint8_t d7 = 0;

	while (mem_read8(source_table) != 0xFFu)
	{
		d7 = (uint8_t)mem_read16(source_table);
		source_table += 2u;
		mem_write8(mem_read32(source_table), d7);
		source_table += 4u;
	}
}

/* Unused: Empty function with no body. */
void unreached_00c872(void)
{
}

/* Switches on the wave mode byte and calls the matching handler to start a wave, initialise or update
   the test display, set up the wave sequence, or tick the coin-clear timer. */
void dispatch_wave_mode_handler(void)
{
	switch ((uint32_t)(int8_t)unk_104007)
	{
	case 0:
		start_wave_with_display_clear();
		return;
	case 1:
		init_test_mode_display();
		return;
	case 2:
		init_wave_sequence();
		return;
	case 3:
		update_test_mode_display();
		return;
	case 4:
		tick_coin_clear_timer();
		return;
	}
}

/* Clears all display RAM, increments the wave counter, queues a wave buffer entry, and increments the
   global frame or stage counter. */
void start_wave_with_display_clear(void)
{
	uint16_t value = 0;

	clear_all_display_ram();
	unk_104136++;
	value = 7u;
	advance_wave_buffer(value);
	unk_104007++;
}

/* Resets the scroll state, loads a palette record, loads a test text entry, and queues a sound command
   when the wave counter is zero. */
void init_test_mode_display(void)
{
	uint8_t value = 0;
	uint16_t text_index = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, record = 0;

	if (unk_104136 != 0u)
		return;
	unk_104007++;
	unk_1040A4 = 0u;
	io_write8(TILES_603E00, 0u);
	io_write8(TILES_603B00, 0u);
	init_scroll_state(&ignored, &ignored_2);
	record = palette_record_00e19a_ADDRESS;
	copy_palette_from_record(record, &ignored_3, &ignored_4, &ignored_5);
	text_index = 8u;
	load_test_text_entry(text_index);
	value = 0xFCu;
	enqueue_sound_byte(value);
}

/* Resets the wave sequence state, sets up the initial wave timer values, and sends a command to the
   sound CPU. */
void init_wave_sequence(void)
{
	uint16_t value = 0;

	unk_104007++;
	unk_104006 = 7u;
	unk_104008 = 0x3Bu;
	unk_105E09 = 0u;
	unk_105E08 = 1u;
	value = 0x1200u;
	advance_wave_buffer(value);
}

/* Draws the credit display, checks the coin interrupt, and in test mode shows a status bitmask and the
   relevant test text entries. */
void update_test_mode_display(void)
{
	uint8_t value = 0;
	uint16_t count = 0, d1 = 0, d7 = 0, text_index = 0;
	uint32_t a0 = 0, a6 = 0, d0 = 0;
	uint16_t t2 = 0, t3 = 0;
	uint32_t t1 = 0;

	draw_credit_display();
	check_coin_interrupt();
	if (unk_105E09 != 0u)
	{
		unk_1040AC &= 0xEFu;
		io_write8(SPRITE_CONTROL_5A0009, unk_1040AC);
		value = 0xFFu;
		enqueue_sound_byte(value);
		unk_104005 = 0u;
		unk_104006 = 0u;
		unk_104007 = 0u;
		unk_104008 = 0u;
		unk_104009 = 0u;
		return;
	}
	if (unk_105E08 != 0u || (int8_t)io_read8(SOUND_5C0603) >= 0)
		return;
	unk_104007++;
	a0 = unk_105E00_ADDRESS;
	a6 = data_00cc98_ADDRESS;
	d0 = 0u;
	count = 3u;
	do
	{
		d0 = d0 << 1;
		d7 = mem_read16(a0);
		t1 = a6;
		a6 += 2u;
		a0 += 2u;
		if (d7 != DATA16(t1))
			d0 |= 1u;
		t2 = count - 1u;
		count = t2;
	} while (t2 != 0xFFFFu);
	d0 = d0 << 1;
	if ((io_read8(SOUND_5C0603) & 0xFu) != 0u)
		d0 |= 1u;
	if (d0 != 0u)
		unk_104006 = 0u;
	else
		unk_104006 = 0u;
	text_index = 0xAu;
	load_test_text_entry(text_index);
	count = 4u;
	d1 = 0xBu;
	do
	{
		if ((d0 & shl32(1u, (int)(count & 0x1Fu))) != 0u)
		{
			text_index = (uint16_t)d1;
			load_test_text_entry(text_index);
		}
		d1++;
		t3 = count - 1u;
		count = t3;
	} while (t3 != 0xFFFFu);
}
