/**
 *    Name:        sound_board.h
 *    Description: Sunset Riders' sound board as the game runs it: for now, what the reference needs of it (the
 *                 Z80's stack)
 *    Version:     0.1.0
 *    Created:     23-11-2026
 *    Modified:    23-11-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The game's own sound board (the decompiled Z80 program on runtime/src/ym2151.c and k053260.c) comes with
 *    the sound program's rounds; The Simpsons' simpsons/sound_board.h is the model.
 */
#ifndef SSRIDERS_SOUND_BOARD_H
#define SSRIDERS_SOUND_BOARD_H

#include "ssriders/k053260.h"
#include "ssriders/machine.h"
#include "ssriders/ym2151.h"

/* The Z80's stack: SP starts at F800 (LD SP,F800 at 026D). Its depth is not measured yet: 128 bytes, as The
   Simpsons' program needs, until the sound program's coverage says. The RAM's hash leaves these bytes out
   (tools/core/konami/reference/sound/ksound_053260.cpp: ks_state_hash) */
#define SSRIDERS_SOUND_STACK_START   0xF780u
#define SSRIDERS_SOUND_STACK_END     0xF800u

#endif
