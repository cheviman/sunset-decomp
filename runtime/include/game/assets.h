/**
 *    Name:        assets.h
 *    Description: the 68000 program's data from the game's assets (assets/data, tools/data_assets.py writes it
 *                 from the player's ROM set), by name and by address
 *    Version:     0.1.0
 *    Created:     30-11-2026
 *    Modified:    30-11-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    What the game reads instead of the program's ROM: the pieces of assets/data, each at the address its layout
 *    gives it (the places the data's own pointers hold). The other assets (the sound program's data, the samples,
 *    the tiles and the sprites) are not read here yet: their regions are the ROM set's (game/extract.h).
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

#ifdef __cplusplus
}
#endif

#endif
