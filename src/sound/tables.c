/**
 *    Name:        tables.c
 *    Description: the tables the sound program reads by name, which the board sets, and the registers it keeps
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    09-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the Z80 sound program decompiled into C by
 *    tools/decompile_sound.py, with the names of sound_symbols.txt.
 */
#include "sound.h"

/* registers the whole program keeps */
uint16_t bc_alt;
uint16_t de_alt;
uint16_t hl_alt;
uint8_t a_alt;

const void *rom_161C_data;
const void *key_codes_data;
const void *carrier_masks_data;
const void *effect_carrier_masks_data;

/* the tables the game loads from its assets: their names, addresses and pointers */
const sound_table sound_tables[] =
{
	{ "rom_161C", 0x161Cu, &rom_161C_data },
	{ "key_codes", 0x161Eu, &key_codes_data },
	{ "carrier_masks", 0x1B5Fu, &carrier_masks_data },
	{ "effect_carrier_masks", 0x251Bu, &effect_carrier_masks_data },
};

const size_t sound_table_count = 4;
