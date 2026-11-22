"""
Name:        game_profile.py
Description: what the shared core (tools/core, arcade-decomp) needs to know about this game: Sunset Riders
             (Konami GX064, 68000 + Z80, MAME's tmnt.cpp family), its ROM set and its paths
Version:     0.1.0
Created:     21-11-2026
Modified:    21-11-2026
Author:      Sebastian Toyos

Starts with what the ROM check and the 68000 static analysis read. Every later stage (coverage, data walk,
decompiler, scenarios) adds its part here, following TMNT's profile.
"""
from pathlib import Path

import ssriders_rom as rom

ROOT = Path(__file__).resolve().parent.parent
BINARY = "ssriders"

# The 68000 exception vectors end at 0x400; the analysis takes nothing before this address as code
CODE_START = 0x400
