/**
 *    Name:        video/screen_commands.c
 *    Description: the commands that draw and clear parts of the screen
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Looks up a screen command number in a table and dispatches to the matching routine for screen state,
   scrolling, text layers, flags, or palette cycling. */
void dispatch_screen_command(uint8_t command, uint32_t axis_value, uint32_t *p_palette_entry_count, uint32_t *p_palette_entry_pointer)
{
	uint8_t axis_and_sign = 0;
	uint16_t d0 = 0;
	uint32_t a2 = 0;
	uint16_t t1 = 0;

	t1 = command & 0xFFu;
	d0 = t1;
	if (t1 == 0u || d0 >= 0x18u)
		skip_camera_command();
	else
	{
		a2 = code_table_04e1fa[d0 & 0x3FFFu];
		r50 = a2;
		switch (a2)
		{
		case reset_screen_state_ADDRESS:
			reset_screen_state();
			break;
		case clear_screen_flag_ADDRESS:
			clear_screen_flag();
			break;
		case enable_screen_scroll_ADDRESS:
			enable_screen_scroll();
			break;
		case start_camera_axis_move_ADDRESS:
			start_camera_axis_move(axis_value);
			break;
		case set_camera_axis_table_ADDRESS:
			axis_and_sign = (uint8_t)(r67 & 0xFFu);
			set_camera_axis_table(axis_and_sign, axis_value);
			break;
		case skip_camera_command_ADDRESS:
			skip_camera_command();
			return;
		case set_screen_flags_ADDRESS:
			set_screen_flags();
			break;
		case set_screen_active_flag_ADDRESS:
			set_screen_active_flag();
			break;
		case set_scroll_update_pending_ADDRESS:
			set_scroll_update_pending();
			break;
		case update_scroll_layer_params_ADDRESS:
			update_scroll_layer_params();
			break;
		case set_scroll_update_flag_ADDRESS:
			set_scroll_update_flag();
			break;
		case set_text_update_pending_ADDRESS:
			set_text_update_pending();
			break;
		case enable_text_layer_display_ADDRESS:
			enable_text_layer_display();
			break;
		case disable_text_layer_display_ADDRESS:
			disable_text_layer_display();
			break;
		case set_game_state_flag_ADDRESS:
			set_game_state_flag();
			break;
		case clear_game_state_flags_ADDRESS:
			clear_game_state_flags();
			break;
		case load_palette_cycle_record_ADDRESS:
			load_palette_cycle_record(p_palette_entry_count, p_palette_entry_pointer);
			break;
		case set_video_flag_ADDRESS:
			set_video_flag();
			break;
		case clear_video_flag_ADDRESS:
			clear_video_flag();
			break;
		case set_display_flags_ADDRESS:
			set_display_flags();
			break;
		case clear_display_flags_ADDRESS:
			clear_display_flags();
			break;
		case enable_overlay_flag_ADDRESS:
			enable_overlay_flag();
			break;
		case disable_overlay_flag_ADDRESS:
			disable_overlay_flag();
			break;
		case enable_unused_flag_ADDRESS:
			enable_unused_flag();
			break;
		}
	}
}

/* Resets the screen state variables, clearing two values and setting a third to one. */
void reset_screen_state(void)
{
	unk_104100 = 0xFFFF8000u;
	unk_1060A6 = 0xFFFF8000u;
	unk_106104 = 1u;
}

/* Clears the screen state flag at the address set by reset_screen_state to zero. */
void clear_screen_flag(void)
{
	unk_106104 = 0u;
}

/* Enables the screen scroll by setting a mode value and OR-ing a bit into the screen flags. */
void enable_screen_scroll(void)
{
	unk_106104 = 0x81u;
	unk_106119 |= 2u;
}

/* Starts a camera axis move by setting the scroll state to active and calling set_camera_axis_table with
   axis 3. */
void start_camera_axis_move(uint32_t axis_config)
{
	uint8_t axis_and_sign = 0;

	if ((mem_read8(axis_config) & 1u) != 0u)
	{
		skip_camera_command();
		return;
	}
	unk_106104 = 1u;
	unk_106009 |= 4u;
	unk_106196 |= 4u;
	axis_and_sign = 3u;
	set_camera_axis_table(axis_and_sign, axis_config);
}

/* Selects a camera axis from the argument, loads scroll-rate and direction values from a lookup table,
   and calls the camera update routine. */
void set_camera_axis_table(uint8_t axis_and_sign, uint32_t register_address)
{
	uint16_t d0 = 0, d2 = 0;
	uint32_t a2 = 0;
	uint8_t t1 = 0;

	d0 = (uint16_t)((axis_and_sign & 0xFEu) << 1);
	a2 = data_04e430_ADDRESS;
	d2 = data_04e430[d0 / 2u];
	d0 = rom_04E432[d0 / 2u];
	t1 = axis_and_sign & 1u;
	r67 = t1;
	if (t1 != 0u)
	{
		unk_106116 = d2;
		unk_10611C = d0;
	}
	else
	{
		unk_106114 = d2;
		unk_10611A = d0;
	}
	mem_write8(register_address, mem_read8(register_address) | 1u);
	r50 = a2;
	r65 = d0;
	r70 = d2;
	skip_camera_command();
}

/* Does nothing: the camera and screen commands' empty step. */
void skip_camera_command(void)
{
}

/* Sets two screen state variables to one, likely marking a screen transition or animation as active. */
void set_screen_flags(void)
{
	unk_1060AD = 1u;
	unk_10619C = 1u;
}

/* Sets a single screen state variable to one, marking the screen as active. */
void set_screen_active_flag(void)
{
	unk_10611E = 1u;
}

/* Sets a flag to request a scroll layer update. */
void set_scroll_update_pending(void)
{
	unk_106120 = 1u;
}

/* Writes scroll layer parameters and clears a bit in the scroll layer flags. */
void update_scroll_layer_params(void)
{
	io_write8(TILES_603402, unk_1040C8);
	io_write8(TILES_603400, unk_1040C9);
	io_write8(TILES_603900, io_read8(TILES_603900) & ~3u);
	unk_106118 &= ~4u;
}

/* Sets a flag in the scroll layer state to request a scroll update. */
void set_scroll_update_flag(void)
{
	unk_10611E |= 0x80u;
}

/* Sets a flag to request a text layer update. */
void set_text_update_pending(void)
{
	unk_104318 = 1u;
}

/* Sets the high bit of both text layer flags to enable text layer display. */
void enable_text_layer_display(void)
{
	unk_106118 |= 0x80u;
	unk_106119 |= 0x80u;
}

/* Clears the high bit of the first text layer flag and keeps the second text layer flag's high bit to
   disable text layer display. */
void disable_text_layer_display(void)
{
	unk_106118 &= 0x7Fu;
	unk_106119 &= 0x80u;
}

/* Sets bit 6 of the game state flags. */
void set_game_state_flag(void)
{
	unk_106118 |= 0x40u;
}

/* Clears bits 1, 2 and 4 of the game state flags. */
void clear_game_state_flags(void)
{
	unk_106008 &= 0xEEu;
}

/* Removes the old palette lookup entries and copies the palette cycle record into the palette RAM banks. */
void load_palette_cycle_record(uint32_t *p_entry_count, uint32_t *p_first_entry)
{
	uint32_t entry_list = 0, ignored = 0, record = 0;

	entry_list = colour_cycles_011c56_ADDRESS;
	*p_first_entry = remove_palette_lookup_entry(entry_list);
	record = palette_record_0107b8_ADDRESS;
	copy_palette_from_record(record, p_entry_count, &ignored, p_first_entry);
}

/* Sets bit 3 of the video flags. */
void set_video_flag(void)
{
	unk_106118 |= 8u;
}

/* Clears bit 3 of the video flags. */
void clear_video_flag(void)
{
	unk_106118 &= ~8u;
}

/* Sets bit 5 of the display flags and bits 0, 4 and 5 of the game state flags. */
void set_display_flags(void)
{
	unk_106119 |= 0x20u;
	unk_106008 |= 0x11u;
}

/* Clears bit 5 of the display flags and bits 1, 2 and 4 of the game state flags. */
void clear_display_flags(void)
{
	unk_106119 &= 0xDFu;
	unk_106008 &= 0xEEu;
}

/* Sets bit four of the overlay flag byte, turning on an overlay mode. */
void enable_overlay_flag(void)
{
	unk_106119 |= 0x10u;
}

/* Clears bit four of the overlay flag byte, turning off the overlay mode. */
void disable_overlay_flag(void)
{
	unk_106119 &= 0xEFu;
}

/* Sets the saloon scene flag and state, then queues the sound command for the saloon scene. */
void trigger_saloon_scene_sound(void)
{
	uint8_t sound_byte = 0;

	unk_10619D = 0x80u;
	unk_106184 = 1u;
	sound_byte = 0x54u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Resets the stage counters at offsets 0x619D and 0x6184 to zero. */
void reset_stage_counters(void)
{
	unk_10619D = 0u;
	unk_106184 = 0u;
}
