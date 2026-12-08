/**
 *    Name:        assets.h
 *    Description: the game's assets (assets/, the tools write them from the player's ROM set): the 68000 program's
 *                 data by name and by address, and the board's other regions
 *    Version:     0.2.0
 *    Created:     30-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    What the game reads instead of the ROM set: the pieces of assets/data, each at the address its layout gives it
 *    (the places the data's own pointers hold), and the tiles, the sprites, the samples, the sound program's data
 *    and music and the EEPROM's first contents, into game/data.h's regions. The code is the C, so the regions of
 *    the two programs hold their data only.
 */
#ifndef GAME_ASSETS_H
#define GAME_ASSETS_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Loads the pieces of 'folder'/data (assets/): NULL, or what is wrong */
const char *assets_load(const char *folder);

/* The program's data at an address (NULL outside every piece: the program's code) */
const uint8_t *assets_data_at(uint32_t address);

/* The pieces compared with 'image', the ROM set's program ('size' bytes from address 0), for the development
   tools: how many of their bytes differ, the first one's address in 'first' and its piece's name in 'name' (if
   there is any), and how many bytes the pieces give in 'given' */
size_t assets_compare(const uint8_t *image, size_t size, uint32_t *first, const char **name, size_t *given);

/* How many pieces there are */
size_t assets_count(void);

/* ---- the board's other regions (game/data.h's), from the rest of the assets ---- */

/* The tiles and the sprites (runtime/src/assets_graphics.c): 'folder'/tiles/tiles.txt and sprites/sprites.txt
   (a line a sheet: NAME CODE ..., the codes hex) and their sheets' PNGs (tools/graphics_assets.py) into 'tiles'
   (GAME_TILES_SIZE bytes) and 'sprites' (GAME_SPRITES_SIZE), cleared first: NULL, or what is wrong */
const char *assets_graphics_load(const char *folder, uint8_t *tiles, uint8_t *sprites);

/* The EEPROM as it leaves the factory (runtime/src/assets_graphics.c): 'folder'/eeprom.txt (tools/eeprom_assets.py)
   into 'eeprom' (GAME_EEPROM_SIZE bytes): NULL, or what is wrong */
const char *assets_eeprom_load(const char *folder, uint8_t *eeprom);

/* The K053260's samples (runtime/src/assets_sound.c): 'folder'/sounds (samples.txt and its WAVs,
   tools/sound_assets.py) into 'samples' (GAME_SAMPLES_SIZE bytes), cleared first: NULL, or what is wrong */
const char *assets_samples_load(const char *folder, uint8_t *samples);

/* The sound program's data (runtime/src/assets_sound.c): 'folder'/sound_data (layout.txt, its families' text and
   music/, the songs' MIDI files: tools/sound_data_assets.py) into 'sound' (GAME_SOUND_SIZE bytes, by the Z80's
   address), cleared first; 'given' (GAME_SOUND_SIZE, or NULL) 1 for each byte the assets give: every byte of the
   program that is not code. NULL, or what is wrong */
const char *assets_sound_load(const char *folder, uint8_t *sound, uint8_t *given);

#ifdef __cplusplus
}
#endif

#endif
