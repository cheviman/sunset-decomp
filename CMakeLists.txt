# Name:        CMakeLists.txt
# Description: build of the Sunset Riders runtime and its development tools
# Version:     0.1.0
# Created:     22-11-2026
# Modified:    22-11-2026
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

# The board as the program sees it and the control scripts. The video and the sound board come later
add_library(ssriders_runtime STATIC
	runtime/src/machine.c
	runtime/src/script.c
	runtime/src/game_data.c
	runtime/src/inflate.c
)
target_include_directories(ssriders_runtime PUBLIC runtime/include PRIVATE runtime/src)

# The ROM set's reader: only the development tools open the ROM
add_library(ssriders_rom_set STATIC runtime/src/rom_set.c)
target_link_libraries(ssriders_rom_set PUBLIC ssriders_runtime)
target_include_directories(ssriders_rom_set PRIVATE runtime/src)

find_package(Python3 COMPONENTS Interpreter)

# The reference tools: the original program on MAME's cores (tools/core/konami/reference). This board's video
# (K053245, K053251) and sound (K053260) are not in kvideo and ksound yet, and it has no assets, no frame-wait
# address and an EEPROM instead of DIP switches: kref runs the 68000 and the board model alone
option(SSRIDERS_REFERENCE_TOOLS "Build the MAME-based reference tools" ON)
if(SSRIDERS_REFERENCE_TOOLS)
	if(NOT Python3_FOUND)
		message(FATAL_ERROR "The reference tools need Python 3 (MAME's 68000 core is written by m68000gen.py)")
	endif()
	set(K_GAME_RUNTIME ssriders_rom_set)
	set(K_BOARD ssriders)
	set(K_REFERENCE_VIDEO OFF)
	set(K_REFERENCE_SOUND OFF)
	set(K_GAME_ASSETS OFF)
	set(K_GAME_FRAME_WAIT OFF)
	set(K_GAME_DIP OFF)
	include(${CMAKE_SOURCE_DIR}/tools/core/konami/reference/reference.cmake)
endif()
