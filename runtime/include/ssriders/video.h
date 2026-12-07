/**
 *    Name:        video.h
 *    Description: Sunset Riders' video: the K052109's three tile layers, the K053244/K053245's sprites, the
 *                 K053251's priorities and colour bases, the shadows, highlights and dimming of the palette, drawn
 *                 from the board's memories as the board shows them
 *    Version:     0.1.0
 *    Created:     07-12-2026
 *    Modified:    07-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The calls are the ones kref takes from a game's own video (its KB(video_...) and KB(frame)), so that a kref
 *    built with K_GAME_VIDEO can compare it with the reference's (tools/core/konami/reference/video/
 *    kvideo_053245.cpp) frame by frame; ports/headless writes its picture hashes as kref --video-hashes does.
 */
#ifndef SSRIDERS_VIDEO_H
#define SSRIDERS_VIDEO_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* tmnt2.cpp's screen: 288 x 224 of the raw 384 x 264, from column 16 and line 16 */
#define SSRIDERS_VIDEO_WIDTH    288
#define SSRIDERS_VIDEO_HEIGHT   224

typedef struct ssriders_frame
{
	uint32_t pixels[SSRIDERS_VIDEO_WIDTH * SSRIDERS_VIDEO_HEIGHT];  /* 0x00RRGGBB */
} ssriders_frame;

/* the chips as their reset leaves them */
void ssriders_video_reset(void);

/* VBLANK ends (line 16): the chips take the board's memories, and the K052109 its scroll */
void ssriders_video_vblank_end(void);

/* VBLANK begins (line 240), before the board's events: the chips take the board's memories and the frame is drawn
   into 'frame' (none when NULL), as MAME draws Sunset Riders' when its VBLANK starts */
void ssriders_video_vblank_start(ssriders_frame *frame);

/* FNV-1a over the frame's pixels, red, green and blue (kref's video hashes) */
uint64_t ssriders_video_hash(const ssriders_frame *frame);

#ifdef __cplusplus
}
#endif

#endif
