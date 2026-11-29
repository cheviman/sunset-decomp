# Name:        CMakeLists.txt
# Description: build of the Sunset Riders runtime and its development tools
# Version:     0.3.0
# Created:     22-11-2026
# Modified:    29-11-2026
# Author:      Sebastian Toyos
cmake_minimum_required(VERSION 3.20)
project(ssriders C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Every executable lands in build/bin (SSRIDERS_BIN_DIR), whatever the generator or configuration
set(SSRIDERS_BIN_DIR ${CMAKE_SOURCE_DIR}/build/bin CACHE PATH "Where the executables go")
foreach(config IN ITEMS "" _DEBUG _RELEASE _RELWITHDEBINFO _MINSIZEREL)
	set(CMAKE_RUNTIME_OUTPUT_DIRECTORY${config} ${SSRIDERS_BIN_DIR})
endforeach()

if(MSVC)
	add_compile_options(/W3 /utf-8)
	add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
endif()

# The board as the program sees it, its sound chips and the control scripts. The video comes later
add_library(ssriders_runtime STATIC
	runtime/src/machine.c
	runtime/src/sound.c
	runtime/src/k053260.c
	runtime/src/ym2151.c
	runtime/src/script.c
	runtime/src/game_data.c
	runtime/src/inflate.c
)
target_include_directories(ssriders_runtime PUBLIC runtime/include PRIVATE runtime/src)

# The ROM set's reader: only the development tools open the ROM
add_library(ssriders_rom_set STATIC runtime/src/rom_set.c)
target_link_libraries(ssriders_rom_set PUBLIC ssriders_runtime)
target_include_directories(ssriders_rom_set PRIVATE runtime/src)

# The Z80 sound program decompiled to C (src/sound/, tools/decompile_sound.py), compiled on its own: the board it runs
# on (its timing model and the chips, as The Simpsons' runtime/src/sound_cpu.c and sound_board.c) is the next round's,
# so this is an object library, nothing links it yet
file(GLOB SSRIDERS_SOUND_PROGRAM CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/src/sound/*.c)
if(SSRIDERS_SOUND_PROGRAM)
	add_library(ssriders_sound_program OBJECT ${SSRIDERS_SOUND_PROGRAM})
	target_include_directories(ssriders_sound_program PRIVATE runtime/include ${CMAKE_SOURCE_DIR}/src/sound)
	if(MSVC)
		# (labels the structurer leaves unused, and the Z80's 8-bit values in narrower variables, as The Simpsons')
		target_compile_options(ssriders_sound_program PRIVATE /wd4102 /wd4244)
	endif()
endif()

# The game: the decompiled 68000 program (src/, tools/decompile.py; SSRIDERS_DECOMPILED_DIR picks another copy). Its
# runtime (the frame, the interrupts, the tables it reads by name from the assets: TMNT's runtime/src/game_program.c)
# is the next round's: for now the C builds as a library on the board's model and the support header
set(SSRIDERS_DECOMPILED_DIR ${CMAKE_SOURCE_DIR}/src CACHE PATH "The game's C (tools/decompile.py)")
file(GLOB SSRIDERS_DECOMPILED CONFIGURE_DEPENDS ${SSRIDERS_DECOMPILED_DIR}/*.c ${SSRIDERS_DECOMPILED_DIR}/*/*.c)
list(FILTER SSRIDERS_DECOMPILED EXCLUDE REGEX "/sound/[^/]*\.c$")    # (the sound program's, tools/decompile_sound.py)
if(SSRIDERS_DECOMPILED)
	add_library(ssriders_game STATIC ${SSRIDERS_DECOMPILED})
	target_include_directories(ssriders_game PUBLIC runtime/include ${SSRIDERS_DECOMPILED_DIR})
	target_link_libraries(ssriders_game PUBLIC ssriders_runtime)
	if(MSVC)
		target_compile_options(ssriders_game PRIVATE /bigobj /wd4244 /wd4146)
	else()
		target_compile_options(ssriders_game PRIVATE -fno-strict-aliasing)
	endif()
endif()

find_package(Python3 COMPONENTS Interpreter)

# The reference tools: the original program on MAME's cores (tools/core/konami/reference). The sound board is
# ksound_053260's (MAME's Z80 at 8 MHz, its K053260 and ymfm's YM2151 at 3.579545 MHz, routed as tmnt2.cpp's
# ssriders does), and its video is kvideo_053245's (MAME's K052109, K053244/K053245 and K053251, drawn as tmnt2.cpp
# draws ssriders'). The game has no video of its own yet, no assets, no frame-wait address and an EEPROM instead
# of DIP switches
option(SSRIDERS_REFERENCE_TOOLS "Build the MAME-based reference tools" ON)
if(SSRIDERS_REFERENCE_TOOLS)
	if(NOT Python3_FOUND)
		message(FATAL_ERROR "The reference tools need Python 3 (MAME's 68000 core is written by m68000gen.py)")
	endif()
	set(K_GAME_RUNTIME ssriders_rom_set)
	set(K_BOARD ssriders)
	set(K_VIDEO_CHIPS 053245)
	set(K_GAME_VIDEO OFF)
	# kref --graphics-uses: the reference's chips mark what they draw, with the work RAM's mode, the attract mode's
	# step, the game's scene and its step, and the stage at each use (tools/graphics_subjects.py)
	set(K_GRAPHICS_KEY 0x104001 0x104003 0x104005 0x104007 0x104300)
	set(K_SOUND_CHIPS 053260)
	set(K_SOUND_DEFINITIONS K_SOUND_CPU_CLOCK=SSRIDERS_SOUND_CPU_CLOCK
		K_MIX_FM0_LEFT=1.0f K_MIX_FM0_RIGHT=0.0f K_MIX_FM1_LEFT=0.0f K_MIX_FM1_RIGHT=1.0f K_MIX_PCM=0.7f)
	set(K_GAME_ASSETS OFF)
	set(K_GAME_FRAME_WAIT OFF)
	set(K_GAME_DIP OFF)
	include(${CMAKE_SOURCE_DIR}/tools/core/konami/reference/reference.cmake)
endif()
