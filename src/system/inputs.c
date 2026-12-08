/**
 *    Name:        system/inputs.c
 *    Description: the joysticks, buttons, coins and service switches read into the players' inputs
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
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
