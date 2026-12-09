/**
 *    Name:        video/screen_commands.c
 *    Description: the commands that draw and clear parts of the screen
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    09-12-2026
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
	uint16_t command_index = 0;
	uint32_t command_handler_address = 0;
	uint16_t command_byte = 0;

	command_byte = command & 0xFFu;
	command_index = command_byte;
	if (command_byte == 0u || command_index >= 0x18u)
		skip_camera_command();
	else
	{
		command_handler_address = code_table_04e1fa[command_index & 0x3FFFu];
		script_arguments = command_handler_address;
		switch (command_handler_address)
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
			axis_and_sign = (uint8_t)(probe_y_0_15 & 0xFFu);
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
	layer_b_speed_x = -0x8000;
	layer_b_rate_x = 0xFFFF8000u;
	push_scroll_mode = 1u;
}

/* Clears the screen state flag at the address set by reset_screen_state to zero. */
void clear_screen_flag(void)
{
	push_scroll_mode = 0u;
}

/* Enables the screen scroll by setting a mode value and OR-ing a bit into the screen flags. */
void enable_screen_scroll(void)
{
	push_scroll_mode = 0x81u;
	layer_b_scroll_flags |= 2u;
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
	push_scroll_mode = 1u;
	scroll_direction_flags |= 4u;
	next_scroll_direction |= 4u;
	axis_and_sign = 3u;
	set_camera_axis_table(axis_and_sign, axis_config);
}

/* Selects a camera axis from the argument, loads scroll-rate and direction values from a lookup table,
   and calls the camera update routine. */
void set_camera_axis_table(uint8_t axis_and_sign, uint32_t register_address)
{
	uint16_t camera_rate_step = 0, camera_word_index = 0, d0 = 0;
	uint32_t camera_table_base = 0;
	uint8_t camera_layer_sign = 0;

	camera_word_index = (uint16_t)((axis_and_sign & 0xFEu) << 1);
	camera_table_base = data_04e430_ADDRESS;
	camera_rate_step = data_04e430[camera_word_index / 2u];
	d0 = rom_04E432[camera_word_index / 2u];
	camera_layer_sign = axis_and_sign & 1u;
	probe_y_0_15 = camera_layer_sign;
	if (camera_layer_sign != 0u)
	{
		layer_b_rate_step = camera_rate_step;
		layer_b_rate_target = d0;
	}
	else
	{
		layer_a_rate_step = camera_rate_step;
		layer_a_rate_target = d0;
	}
	mem_write8(register_address, mem_read8(register_address) | 1u);
	script_arguments = camera_table_base;
	probe_x_8_15 = d0;
	second_probe_x_0_15 = camera_rate_step;
	skip_camera_command();
}

/* Does nothing: the camera and screen commands' empty step. */
void skip_camera_command(void)
{
}

/* Sets two screen state variables to one, likely marking a screen transition or animation as active. */
void set_screen_flags(void)
{
	camera_stopped = 1u;
	camera_stop_pending = 1u;
}

/* Sets a single screen state variable to one, marking the screen as active. */
void set_screen_active_flag(void)
{
	boss_duel_request = 1u;
}

/* Sets a flag to request a scroll layer update. */
void set_scroll_update_pending(void)
{
	go_prompt_ready = 1u;
}

/* Writes scroll layer parameters and clears a bit in the scroll layer flags. */
void update_scroll_layer_params(void)
{
	io_write8(TILES_603402, layer_a_scroll_x_high);
	io_write8(TILES_603400, layer_a_scroll_x_low);
	io_write8(TILES_603900, io_read8(TILES_603900) & ~3u);
	layer_a_scroll_flags &= ~4u;
}

/* Sets a flag in the scroll layer state to request a scroll update. */
void set_scroll_update_flag(void)
{
	boss_duel_request |= 0x80u;
}

/* Sets a flag to request a text layer update. */
void set_text_update_pending(void)
{
	boss_active = 1u;
}

/* Sets the high bit of both text layer flags to enable text layer display. */
void enable_text_layer_display(void)
{
	layer_a_scroll_flags |= 0x80u;
	layer_b_scroll_flags |= 0x80u;
}

/* Clears the high bit of the first text layer flag and keeps the second text layer flag's high bit to
   disable text layer display. */
void disable_text_layer_display(void)
{
	layer_a_scroll_flags &= 0x7Fu;
	layer_b_scroll_flags &= 0x80u;
}

/* Sets bit 6 of the game state flags. */
void set_game_state_flag(void)
{
	layer_a_scroll_flags |= 0x40u;
}

/* Clears bits 1, 2 and 4 of the game state flags. */
void clear_game_state_flags(void)
{
	layer_control_flags &= 0xEEu;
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
	layer_a_scroll_flags |= 8u;
}

/* Clears bit 3 of the video flags. */
void clear_video_flag(void)
{
	layer_a_scroll_flags &= ~8u;
}

/* Sets bit 5 of the display flags and bits 0, 4 and 5 of the game state flags. */
void set_display_flags(void)
{
	layer_b_scroll_flags |= 0x20u;
	layer_control_flags |= 0x11u;
}

/* Clears bit 5 of the display flags and bits 1, 2 and 4 of the game state flags. */
void clear_display_flags(void)
{
	layer_b_scroll_flags &= 0xDFu;
	layer_control_flags &= 0xEEu;
}

/* Sets bit four of the overlay flag byte, turning on an overlay mode. */
void enable_overlay_flag(void)
{
	layer_b_scroll_flags |= 0x10u;
}

/* Clears bit four of the overlay flag byte, turning off the overlay mode. */
void disable_overlay_flag(void)
{
	layer_b_scroll_flags &= 0xEFu;
}

/* Sets the saloon scene flag and state, then queues the sound command for the saloon scene. */
void trigger_saloon_scene_sound(void)
{
	uint8_t sound_byte = 0;

	shake_timer = 0x80u;
	shake_phase = 1u;
	sound_byte = 0x54u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Resets the stage counters at offsets 0x619D and 0x6184 to zero. */
void reset_stage_counters(void)
{
	shake_timer = 0u;
	shake_phase = 0u;
}
