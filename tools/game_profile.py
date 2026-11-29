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
BINARY = "ssriders"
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
