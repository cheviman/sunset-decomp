/**
 *    Name:        main.c
 *    Description: the game in a window: SDL 3 shows its screen, plays its sound, reads the controls and keeps the
 *                 pace, around the same game and board the headless runs check
 *    Version:     0.1.0
 *    Created:     08-12-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Usage: ssriders [--script FILE [--fast]] [--hashes FILE] [--video-hashes FILE] [--sound-hashes FILE] [--service]
 *                    [--assets FOLDER]
 *
 *    The game (runtime/src/game.c and the program) runs as it is: this file only wraps it. When each frame is done
 *    the port reads the keyboard and the game controllers into the board's inputs for the next one, closes the
 *    frame's sound and queues it, puts the frame in the window, and waits for the frame's time (the board's 59.185
 *    a second) to pass.
 *
 *    The game's data is its assets (game/assets.h), the files tools/extract_assets.py writes from the player's ROM
 *    set: --assets, or the folder 'assets' beside the executable or up to three folders above it, or in the current
 *    folder. The game starts with the factory settings every time (the EEPROM's, from the assets).
 *
 *    --script plays a control script (ssriders/script.h) instead of the keyboard, to its end; --fast runs it without
 *    waiting for the frames' time. --hashes, --video-hashes and --sound-hashes write for each frame the hashes kref
 *    writes, so a run in the window compares with the reference frame by frame. --service holds the test switch all
 *    along (from the start: the board then resets its EEPROM).
 *
 *    Controls (the cabinet has four players, each with a joystick, a shoot and a jump button, a coin slot and a
 *    service button, and no start buttons):
 *      arrows                         move (player 1)
 *      Z or left Ctrl                 shoot          X or left Alt     jump
 *      5, 6, 7, 8                     coins 1-4
 *      F2                             the test switch (held: the test mode's menu)
 *      Escape                         quit           F11 or Alt+Enter  full screen
 *      F3                             smooth or sharp pixels
 *    Game controllers, players 1 to 4 in the order they are plugged: the pad or the left stick moves, A shoots,
 *    B jumps, Back is the coin.
 */
#include "game/game.h"
#include "ssriders/frame.h"
#include "ssriders/machine.h"
#include "ssriders/program.h"
#include "ssriders/script.h"
#include "ssriders/sound_board.h"
#include "ssriders/video.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TITLE               "Sunset Riders"
#define PLAYERS             4
#define WINDOW_SCALE        3
#define STICK_DEAD_ZONE     8000
#define QUEUE_FRAMES_MAX    6          /* sound queued beyond this many frames is dropped */
/* the board's refresh: 6 MHz pixels, 384 a line, 264 lines */
#define FRAME_RATE_NUMERATOR    6000000u
#define FRAME_RATE_DENOMINATOR  (384u * 264u)

#define USAGE "Usage: ssriders [--script FILE [--fast]] [--hashes FILE] [--video-hashes FILE] [--sound-hashes FILE]" \
	" [--service] [--assets FOLDER]"

static SDL_Window *window;
static SDL_Renderer *renderer;
static SDL_Texture *texture;
static SDL_AudioStream *audio;
static SDL_Gamepad *controllers[PLAYERS];
static bool smooth;
static uint64_t next_frame;           /* performance counter value the next frame waits for */
static ssriders_script *script;
static uint64_t script_frames;
static bool fast;
static bool service_held;             /* --service: the test switch on all along */
static FILE *hashes;
static FILE *video_hashes;
static FILE *sound_hashes;
static ssriders_frame frame_drawn;    /* the frame the video drew when VBLANK started */

/* ---- the end ---- */

static void quit(void)
{
	if (hashes)
		fclose(hashes);
	if (video_hashes)
		fclose(video_hashes);
	if (sound_hashes)
		fclose(sound_hashes);
	ssriders_script_free(script);
	if (audio)
		SDL_DestroyAudioStream(audio);
	SDL_DestroyTexture(texture);
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
	exit(0);
}

/* ---- the picture ---- */

static void show_frame(void)
{
	SDL_UpdateTexture(texture, NULL, frame_drawn.pixels, SSRIDERS_VIDEO_WIDTH * (int)sizeof(uint32_t));
	SDL_RenderClear(renderer);
	SDL_RenderTexture(renderer, texture, NULL, NULL);
	SDL_RenderPresent(renderer);
}

static void toggle_full_screen(void)
{
	const bool full = (SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN) == 0;

	SDL_SetWindowFullscreen(window, full);
}

static void toggle_smooth(void)
{
	smooth = !smooth;
	SDL_SetTextureScaleMode(texture, smooth ? SDL_SCALEMODE_LINEAR : SDL_SCALEMODE_NEAREST);
}

/* ---- the sound ---- */

static void open_audio(void)
{
	SDL_AudioSpec spec;

	if (!SDL_InitSubSystem(SDL_INIT_AUDIO))
	{
		fprintf(stderr, "The sound cannot be opened: %s\n", SDL_GetError());
		return;
	}
	SDL_zero(spec);
	spec.format = SDL_AUDIO_S16;
	spec.channels = 2;
	spec.freq = (int)ssriders_sound_mix_rate();
	audio = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, NULL, NULL);
	if (audio)
		SDL_ResumeAudioStreamDevice(audio);
	else
		fprintf(stderr, "The sound cannot be opened: %s\n", SDL_GetError());
}

/* the frame's samples, unless the queue is already many frames ahead (a slow start, a pause); a queue that ran
   dry gets two frames of silence first, so the next frame's late start does not starve the device again */
static void queue_sound(void)
{
	static const int16_t silence[2048];
	size_t count;
	const int16_t *samples = ssriders_sound_mix(&count);
	const size_t bytes = count * sizeof(int16_t);    /* (count: the left and right values together) */
	int queued;

	if (!audio || !count || fast)
		return;
	queued = SDL_GetAudioStreamQueued(audio);
	if (queued > (int)(QUEUE_FRAMES_MAX * bytes))
		return;
	if (queued == 0)
		for (int frames = 0; frames < 2; frames++)
			SDL_PutAudioStreamData(audio, silence, (int)(bytes < sizeof(silence) ? bytes : sizeof(silence)));
	SDL_PutAudioStreamData(audio, samples, (int)bytes);
}

/* ---- the controls ---- */

static void read_events(void)
{
	SDL_Event event;

	while (SDL_PollEvent(&event))
	{
		switch (event.type)
		{
			case SDL_EVENT_QUIT:
				quit();
				return;
			case SDL_EVENT_KEY_DOWN:
				if (event.key.repeat)
					break;
				if (event.key.scancode == SDL_SCANCODE_ESCAPE)
					quit();
				if (event.key.scancode == SDL_SCANCODE_F11
					|| (event.key.scancode == SDL_SCANCODE_RETURN && (event.key.mod & SDL_KMOD_ALT)))
					toggle_full_screen();
				if (event.key.scancode == SDL_SCANCODE_F3)
					toggle_smooth();
				break;
			case SDL_EVENT_GAMEPAD_ADDED:
				for (int player = 0; player < PLAYERS; player++)
					if (!controllers[player])
					{
						controllers[player] = SDL_OpenGamepad(event.gdevice.which);
						break;
					}
				break;
			case SDL_EVENT_GAMEPAD_REMOVED:
				for (int player = 0; player < PLAYERS; player++)
					if (controllers[player]
						&& SDL_GetJoystickID(SDL_GetGamepadJoystick(controllers[player])) == event.gdevice.which)
					{
						SDL_CloseGamepad(controllers[player]);
						controllers[player] = NULL;
					}
				break;
			default:
				break;
		}
	}
}

static bool button(SDL_Gamepad *pad, SDL_GamepadButton which)
{
	return pad && SDL_GetGamepadButton(pad, which);
}

static bool stick(SDL_Gamepad *pad, SDL_GamepadAxis axis, int sign)
{
	return pad && SDL_GetGamepadAxis(pad, axis) * sign > STICK_DEAD_ZONE;
}

/* the controls into the board's inputs, which it reads in the next frame (active low: a cleared bit is a pressed
   button) */
static void read_controls(void)
{
	const bool *keys = SDL_GetKeyboardState(NULL);
	uint8_t coins = 0xFF;

	for (int player = 0; player < PLAYERS; player++)
	{
		SDL_Gamepad *pad = controllers[player];
		const bool keyboard = player == 0;
		bool left = button(pad, SDL_GAMEPAD_BUTTON_DPAD_LEFT) || stick(pad, SDL_GAMEPAD_AXIS_LEFTX, -1);
		bool right = button(pad, SDL_GAMEPAD_BUTTON_DPAD_RIGHT) || stick(pad, SDL_GAMEPAD_AXIS_LEFTX, 1);
		bool up = button(pad, SDL_GAMEPAD_BUTTON_DPAD_UP) || stick(pad, SDL_GAMEPAD_AXIS_LEFTY, -1);
		bool down = button(pad, SDL_GAMEPAD_BUTTON_DPAD_DOWN) || stick(pad, SDL_GAMEPAD_AXIS_LEFTY, 1);
		bool shoot = button(pad, SDL_GAMEPAD_BUTTON_SOUTH);
		bool jump = button(pad, SDL_GAMEPAD_BUTTON_EAST);
		uint8_t pressed = 0;

		if (keyboard)
		{
			left |= keys[SDL_SCANCODE_LEFT] != 0;
			right |= keys[SDL_SCANCODE_RIGHT] != 0;
			up |= keys[SDL_SCANCODE_UP] != 0;
			down |= keys[SDL_SCANCODE_DOWN] != 0;
			shoot |= keys[SDL_SCANCODE_Z] || keys[SDL_SCANCODE_LCTRL];
			jump |= keys[SDL_SCANCODE_X] || keys[SDL_SCANCODE_LALT];
		}
		pressed |= left ? SSRIDERS_LEFT : 0;
		pressed |= right ? SSRIDERS_RIGHT : 0;
		pressed |= up ? SSRIDERS_UP : 0;
		pressed |= down ? SSRIDERS_DOWN : 0;
		pressed |= shoot ? SSRIDERS_BUTTON1 : 0;
		pressed |= jump ? SSRIDERS_BUTTON2 : 0;
		ssriders_board.players[player] = (uint8_t)~pressed;
		if (keys[SDL_SCANCODE_5 + player] || button(pad, SDL_GAMEPAD_BUTTON_BACK))
			coins &= (uint8_t)~(SSRIDERS_COIN1 << player);
	}
	ssriders_board.coins = coins;
	if (keys[SDL_SCANCODE_F2] || service_held)
		ssriders_board.test_switch = 0;
	else
		ssriders_board.test_switch = 1;    /* (active low: idle) */
}

/* ---- the frames ---- */

/* the video takes the scroll when VBLANK ends and draws the frame when it starts, before the board's events, as
   the headless game does */
static void on_vblank_end(void)
{
	ssriders_video_vblank_end();
}

static void on_vblank_start(void)
{
	ssriders_video_vblank_start(&frame_drawn);
}

static void wait_for_frame(void)
{
	const uint64_t frequency = SDL_GetPerformanceFrequency();
	const uint64_t period = frequency * FRAME_RATE_DENOMINATOR / FRAME_RATE_NUMERATOR;
	uint64_t now = SDL_GetPerformanceCounter();

	if (next_frame == 0 || now > next_frame + 4 * period)
		next_frame = now;    /* (behind by more than a few frames: the pace starts again from here) */
	next_frame += period;
	while ((now = SDL_GetPerformanceCounter()) < next_frame)
	{
		const uint64_t left_ns = (next_frame - now) * 1000000000ull / frequency;

		if (left_ns > 1000000ull)
			SDL_DelayNS(left_ns - 1000000ull);
	}
}

static void on_frame_done(void)
{
	read_events();
	if (script)
		ssriders_script_apply(script, ssriders_board.frame);
	else
		read_controls();
	game_end_frame();
	queue_sound();
	if (hashes)
		fprintf(hashes, "%" PRIu64 " %016" PRIx64 "\n", ssriders_board.frame, ssriders_state_hash());
	if (video_hashes)
		fprintf(video_hashes, "%" PRIu64 " %016" PRIx64 "\n", ssriders_board.frame, ssriders_video_hash(&frame_drawn));
	if (sound_hashes)
		fprintf(sound_hashes, "%" PRIu64 " %016" PRIx64 " %016" PRIx64 "\n", ssriders_board.frame,
			ssriders_sound_samples_hash(), ssriders_sound_state_hash());
	show_frame();
	if (script && script_frames && ssriders_board.frame >= script_frames)
		quit();
	else if (!fast)
		wait_for_frame();
}

/* ---- the start ---- */

/* 'assets' beside the executable or in a folder above it (build/bin's executable finds the repository's), else in
   the current folder */
static const char *find_assets(char *path, size_t size)
{
	const char *base = SDL_GetBasePath();    /* (SDL's own: not freed) */
	char folder[1024];

	if (!base)
		return "assets";
	snprintf(folder, sizeof(folder), "%s", base);
	for (int up = 0; up <= 3; up++)
	{
		/* (the files every extraction writes now: an older, incomplete one is passed over) */
		static const char *const k_needed[] = { "data/layout.txt", "tiles/tiles.txt", "sprites/sprites.txt",
			"sound_data/layout.txt", "eeprom.txt" };
		size_t length = strlen(folder);
		bool complete = true;

		for (size_t file = 0; file < sizeof(k_needed) / sizeof(k_needed[0]) && complete; file++)
		{
			FILE *probe;

			snprintf(path, size, "%sassets/%s", folder, k_needed[file]);
			probe = fopen(path, "rb");
			complete = probe != NULL;
			if (probe)
				fclose(probe);
		}
		if (complete)
		{
			snprintf(path, size, "%sassets", folder);
			return path;
		}
		/* the folder above: drop the last name and its separator */
		if (length && (folder[length - 1] == '/' || folder[length - 1] == '\\'))
			folder[--length] = 0;
		while (length && folder[length - 1] != '/' && folder[length - 1] != '\\')
			folder[--length] = 0;
		if (!length)
			break;
	}
	return "assets";
}

static FILE *open_output(const char *path)
{
	FILE *file = fopen(path, "w");

	if (!file)
	{
		fprintf(stderr, "%s: cannot be written\n", path);
		exit(1);
	}
	return file;
}

static void fail(const char *message)
{
	fprintf(stderr, "%s\n", message);
	SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, TITLE, message, NULL);
	exit(1);
}

int main(int argc, char **argv)
{
	char assets_path[1024];
	const char *assets = NULL;
	const char *script_path = NULL;
	bool service = false;
	char message[1200];

	for (int index = 1; index < argc; index++)
	{
		if (strcmp(argv[index], "--script") == 0 && index + 1 < argc)
			script_path = argv[++index];
		else if (strcmp(argv[index], "--fast") == 0)
			fast = true;
		else if (strcmp(argv[index], "--hashes") == 0 && index + 1 < argc)
			hashes = open_output(argv[++index]);
		else if (strcmp(argv[index], "--video-hashes") == 0 && index + 1 < argc)
			video_hashes = open_output(argv[++index]);
		else if (strcmp(argv[index], "--sound-hashes") == 0 && index + 1 < argc)
			sound_hashes = open_output(argv[++index]);
		else if (strcmp(argv[index], "--service") == 0)
			service = true;
		else if (strcmp(argv[index], "--assets") == 0 && index + 1 < argc)
			assets = argv[++index];
		else
			fail(USAGE);
	}
	if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD | SDL_INIT_EVENTS))
	{
		snprintf(message, sizeof(message), "The window cannot be opened: %s", SDL_GetError());
		fail(message);
	}
	if (!assets)
		assets = find_assets(assets_path, sizeof(assets_path));
	{
		const char *problem = game_load(assets);

		if (problem)
		{
			snprintf(message, sizeof(message), "The game's assets in %s cannot be read: %s", assets, problem);
			fail(message);
		}
	}
	if (script_path)
	{
		char error[256];

		script = ssriders_script_load(script_path, error, sizeof(error));
		if (!script)
			fail(error);
		script_frames = ssriders_script_frames(script);
	}

	window = SDL_CreateWindow(TITLE, SSRIDERS_VIDEO_WIDTH * WINDOW_SCALE, SSRIDERS_VIDEO_HEIGHT * WINDOW_SCALE,
		SDL_WINDOW_RESIZABLE);
	renderer = window ? SDL_CreateRenderer(window, NULL) : NULL;
	texture = renderer ? SDL_CreateTexture(renderer, SDL_PIXELFORMAT_XRGB8888, SDL_TEXTUREACCESS_STREAMING,
		SSRIDERS_VIDEO_WIDTH, SSRIDERS_VIDEO_HEIGHT) : NULL;
	if (!texture)
	{
		snprintf(message, sizeof(message), "The window cannot be opened: %s", SDL_GetError());
		fail(message);
	}
	SDL_SetRenderLogicalPresentation(renderer, SSRIDERS_VIDEO_WIDTH, SSRIDERS_VIDEO_HEIGHT,
		SDL_LOGICAL_PRESENTATION_LETTERBOX);
	SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);

	{
		const char *problem = game_reset(service, true);

		if (problem)
		{
			snprintf(message, sizeof(message), "The game does not start: %s", problem);
			fail(message);
		}
	}
	service_held = service;
	/* the window always draws, so the video is always on, as the headless game with --video-hashes */
	ssriders_video_reset();
	program_vblank_end = on_vblank_end;
	program_vblank_start = on_vblank_start;
	open_audio();
	if (script)
		ssriders_script_apply(script, 0);
	program_frame_done = on_frame_done;
	program_run();
	quit();
	return 0;
}
