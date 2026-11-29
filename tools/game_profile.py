"""
Name:        game_profile.py
Description: what the shared core (tools/core, arcade-decomp) needs to know about this game: Sunset Riders
             (Konami GX064, 68000 + Z80, MAME's tmnt.cpp family), its ROM set and its paths
Version:     0.2.0
Created:     21-11-2026
Modified:    29-11-2026
Author:      Sebastian Toyos

Starts with what the ROM check and the 68000 static analysis read. Every later stage (coverage, data walk,
decompiler, scenarios) adds its part here, following TMNT's profile.
"""
from pathlib import Path

import ssriders_rom as rom

ROOT = Path(__file__).resolve().parent.parent
GAME = "Sunset Riders (arcade, Konami 1991)"     # in the generated files' headers
ROM_SET_TITLE = "Sunset Riders (ssriders, World 4 Players, version EAC)"
BINARY = "ssriders"
GUARD = "SSRIDERS"                              # the generated headers' include guards: SSRIDERS_SOUND_H...
CPU = "68000"
REFERENCE = "kref"                              # the reference (tools/core/konami/reference): check_scenarios.py runs
                                                # tests/controls on it
ANALYSIS = "m68000.analysis"                    # the static analysis and the disassembler of the 68000 (coverage.py
DISASSEMBLER = "m68000.disassembler"            # reads them; without them it takes the V60's)

# The 68000 exception vectors end at 0x400; the analysis takes nothing before this address as code
CODE_START = 0x400

# the data the engines read, walked from where the code hands it over (tools/data_walk.py; coverage.py counts it as
# described)
DATA_WALK = "data_walk"

# The Z80 sound program (064e01.e4, 64 KB: 0000-EFFF the program and its data, its RAM at F000): the reset (IM 1),
# the interrupt (0038, NOPs into 003F) and the NMI (0066, NOPs into 006D), and the jumps through registers followed by
# what the registers hold
SOUND_ENTRIES = {0x0000: "func", 0x0038: "func", 0x0066: "func"}
SOUND_CODE_END = 0xF000
SOUND_FOLLOW_VALUES = True
SOUND_DATA_WALK = "sound_data_walk"             # the music and effects the driver reads, walked (tools/sound_data_walk.py)
# The decompiled sound program (tools/decompile_sound.py): the Z80's own RAM (F000-F7FF) holds its 13 channel records
# and its variables, the program ROM (0000-EFFF) its tables, which the game loads by name from its assets; the board's
# chips are registers on the Z80's bus (runtime/src/sound.c, MAME's ssriders_audio_map): the YM2151 (F800-F801), the
# K053260 (FA00-FA2F, its first four the ports with the 68000: FA00-FA01 the 68000's command and argument, FA02-FA03
# the answers) and FC00 (a write arms the NMI)
SOUND_RAM_AREA = (0xF000, 0xF800)
SOUND_ROM_AREA = (0x0000, 0xF000)
SOUND_HARDWARE = [(0xF800, 0xF802, "FM"), (0xFA00, 0xFA30, "PCM"), (0xFC00, 0xFC01, "NMI_ARM")]
SOUND_NOTES = {
    "variables": ["/* the sound program's variables and channel records, in the Z80's RAM (F000-F7FF) */"],
    "scoped": ["/* RAM as one family of functions uses it */"],
    "tables": ["/* data in the program ROM the code reads, which the game loads from its assets */"],
    "hardware": ["/* the board's registers on the Z80's bus: the YM2151, the K053260 with the ports between the two",
                 "   CPUs, and FC00 (the NMI's arming) */"],
}
SOUND_CREATED = "29-11-2026"                    # when src/sound/ was first written (its files' headers)
SOUND_BLOCK_FETCHES = False                     # no LD A,R: the refresh register is never read
# the main loop lets the 68000's command in for two windows of NOPs only (07C7-07D0 and 07D1-07D7, EI ... DI)
SOUND_INTERRUPT_WINDOWS = True
# the registers the whole program keeps (global variables in C): the other bank of HL and DE holds the YM2151's ports
# (the interrupt's 0B51-0B57 "ld hl,$F801; ld de,$F800; exx"), which the FM routines reach by EXX; A' the self test's
# answer (0077-00C8, to FA02), then the command sound_command keeps (0B5E "ld c,a; ex af,af'")
SOUND_CONTEXT = ("a_alt", "bc_alt", "de_alt", "hl_alt")
SOUND_LOADED_TABLES = True                     # the tables the C reads by name, which the board sets (src/sound/tables.c)
SOUND_TABLES_USED_ONLY = True                   # only the ones the C reads: a count or a pitch names none
SOUND_COUNTED_FROM_ONE = True                   # tables read from an element before them: pcm_pitches from note 1
SOUND_NAMES_BEFORE_TABLES = 2                   # the base of a table indexed from past its start: 41F0 "ld hl,$460D"
SOUND_TABLE_REGISTERS = True                    # a table read through HL ("ld hl,TABLE; add hl,de; ld e,(hl)"), by its name
# The 13 channel records (sound_symbols.txt's array line) are structures at a fixed address too: an access by the
# address of a field of one reads that field, by the name of its chip's channel (sound_main_loop 0860-0920 runs each
# with its own: "ld ix,$F000 ... call $127D" up to "ld ix,$F380"; "ld ix,$F400 ... call $40BB" up to F580; F600 the
# PCM sound record, "call $4D1E")
SOUND_INSTANCES = True
SOUND_NAMED_BASES = {0xF000: "FM_0", 0xF080: "FM_1", 0xF100: "FM_2", 0xF180: "FM_3", 0xF200: "FM_4", 0xF280: "FM_5",
                     0xF300: "FM_6", 0xF380: "FM_7", 0xF400: "PCM_0", 0xF480: "PCM_1", 0xF500: "PCM_2",
                     0xF580: "PCM_3", 0xF600: "PCM_SOUND_CHANNEL"}
# every channel routine runs on its record in IX
SOUND_FAMILY_STRUCT = "channel"
SOUND_OBJECT_REGISTER = "ix"
# the Z80 writes a record's words a byte at a time: two constant bytes stored at a field and the next are the field's
# word, and a word moved in HL a byte at a time is the word (z80/pairs.py)
SOUND_JOIN_CONSTANT_STORES = True
SOUND_WORDS_IN_MEMORY = True
# the names of what the code does with a value (decompiler/emit.py): the record a routine runs on is its channel, a
# value stored into one field only is what that field holds, a loop's DJNZ counts its count
SOUND_PARAMS_BY_USE = True
SOUND_NAMES_BY_STORES = True
SOUND_PARAMS_FROM_CALLERS = True
SOUND_NAMES_BY_COMPARISONS = True
SOUND_LOOP_COUNTERS = True
SOUND_NAMES_PAST_STORES = True
