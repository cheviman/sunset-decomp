/**
 *    Name:        system/inputs.c
 *    Description: the joysticks, buttons, coins and service switches read into the players' inputs
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    09-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Determines the active joystick port and reads a 32-bit setting value from the table at that port's
   index. */
uint32_t get_player_setting(uint32_t settings_table)
{
	uint32_t player_port = 0;

	player_port = 0u;
	player_port = get_joyboard_port(player_port);
	settings_table = mem_read32(settings_table + (uint16_t)(player_port << 2));
	return settings_table;
}

/* Determines which joystick port (one through six) is active, with a countdown timer for multi-port
   selection, returning the port number. */
uint32_t get_joyboard_port(uint32_t default_port)
{
	uint16_t port_selection_timer = 0, port_selection_timer_2 = 0, port_selection_timer_3 = 0, port_selection_timer_4 = 0;

	if ((p1_controls & 0x10u) != 0u)
	{
		default_port = 5u;
		return default_port;
	}
	if ((p1_controls_last & 0x10u) != 0u)
	{
		default_port = 6u;
		return default_port;
	}
	if ((p1_controls & 4u) != 0u)
	{
		if ((p1_controls_last & 4u) != 0u)
		{
			port_selection_timer = colour_editor_repeat;
			colour_editor_repeat = port_selection_timer - 1u;
			if (port_selection_timer != 1u)
				return default_port;
		}
		default_port = 1u;
		colour_editor_repeat = 0xAu;
		return default_port;
	}
	if ((p1_controls & 8u) != 0u)
	{
		if ((p1_controls_last & 8u) != 0u)
		{
			port_selection_timer_2 = colour_editor_repeat;
			colour_editor_repeat = port_selection_timer_2 - 1u;
			if (port_selection_timer_2 != 1u)
				return default_port;
		}
		default_port = 2u;
		colour_editor_repeat = 0xAu;
		return default_port;
	}
	if ((p1_controls & 2u) != 0u)
	{
		if ((p1_controls_last & 2u) != 0u)
		{
			port_selection_timer_3 = colour_editor_repeat;
			colour_editor_repeat = port_selection_timer_3 - 1u;
			if (port_selection_timer_3 != 1u)
				return default_port;
		}
		default_port = 3u;
		colour_editor_repeat = 0xCu;
		return default_port;
	}
	if ((p1_controls & 1u) == 0u)
		return default_port;
	if ((p1_controls_last & 1u) != 0u)
	{
		port_selection_timer_4 = colour_editor_repeat;
		colour_editor_repeat = port_selection_timer_4 - 1u;
		if (port_selection_timer_4 != 1u)
			return default_port;
	}
	default_port = 4u;
	colour_editor_repeat = 0xCu;
	return default_port;
}
