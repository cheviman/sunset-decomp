# Sunset Riders — decompilation

A reconstruction of Konami's 1991 arcade game *Sunset Riders* (a 68000 main board with a Z80 sound board) into
platform-agnostic C, not an emulator, following the method of
[segasonic-decomp](https://github.com/cheviman/segasonic-decomp) and the sister projects on Konami's boards (TMNT,
The Simpsons): the game's programs decompiled one function at a time into readable C, and checked frame by frame
against MAME in state, picture and sound.

**This repository contains no game data.** As with [n64decomp/sm64](https://github.com/n64decomp/sm64), you bring
your own ROM set (MAME's `ssriders`, 4 Players ver EAC) into `rom/`; the tools verify it and read it from there.

## The board

Konami GX064, in MAME's `konami/tmnt2.cpp` (`ssriders_state`):

| Part | Chip | Shared with |
|---|---|---|
| Main CPU | 68000 at 16 MHz | TMNT (the 68000 frontend, its static analysis and the reference) |
| Tile layers | K052109 | TMNT, The Simpsons |
| Sprites | K053245 / K053244 | — |
| Priorities | K053251 | The Simpsons |
| Sound | Z80, YM2151, K053260 | The Simpsons |
| Settings | ER5911 EEPROM | The Simpsons |
| Protection | 053990 (collision and sprite priorities) | TMNT2 |

## Status

As of 29-11-2026:

- [x] ROM set verification by CRC32 and SHA-1 of every file (`tools/verify_rom.py`)
- [x] A first static analysis of the 68000 program, without traces: 705 functions (`tools/disassemble.py`)
- [x] The board model in C (`runtime/src/machine.c`): memory map, inputs, the EEPROM, the 053990 protection, the
      K052109's interrupt; checked against values worked out from MAME's driver
- [x] The reference, `kref`: the original program on MAME's 68000 core against the board model. It boots through
      its ROM, RAM and EEPROM checks and runs its frames on the VBLANK interrupt
- [x] The sound board in the reference (tools/core's ksound_053260: MAME's Z80 at 8 MHz, its K053260 and ymfm's
      YM2151 at 3.579545 MHz) on the board model's Z80 map (`runtime/src/sound.c`), with the game's own K053260 and
      YM2151 (`runtime/src/k053260.c`, `ym2151.c`, from The Simpsons) for `kref --sound-check`. The boot's sound
      check is the Z80's own answer; `kref --sound-wav` writes the stereo mix
- [x] The video reference: MAME's K052109, K053244/K053245 and K053251 drawing the board model's frames as
      tmnt2.cpp draws ssriders' (`tools/core/konami/reference/video/kvideo_053245.cpp`: 288 x 224, the
      K053251's priorities, the shadows or highlights and the palette's dimming), a picture hash per frame
      (`kref --video-hashes`) and the frames as BMP (`--video-dump`). The board model keeps the K053244's
      buffer, the sprites the chip draws, which the program fills through its register 6
- [ ] The assets, each extractor with its `--check` (extract, rebuild, the ROM's bytes again): the K053260's samples
      as WAV files (`py tools/sound_assets.py`, then `--check`: 92 WAVs and `samples.txt` in `assets/sounds`); the
      sound program's data as text (`py tools/sound_data_assets.py`, then `--check`: its 967 pieces by name in
      `assets/sound_data`, the effects' tracks a command a line, the records a field a line, and the music, the songs'
      headers and tracks, as 25 Standard MIDI Files in `assets/sound_data/music` (`tools/sound_music.py`: the driver's
      model plays each song to where it comes back, its notes as Note On/Off at the driver's ticks and its commands as
      FF 7F events; `--check` plays them back into every byte of the music)); the tiles and sprite cells as
      PNG sheets (`py tools/graphics_assets.py`, then `--check`: 32 sheets in `assets/tiles`, 64 in `assets/sprites`,
      grey and in the ROM's order until the video reference gives their palettes and subjects); the 68000 program's
      data as text (`py tools/data_assets.py`, then `--check`: its 11781 pieces by name in 15 files by theme in
      `assets/data`, every byte that is not code, addresses as refs, 23 kinds of records a field a line (their fields by
      the code that reads them: byte_N, word_N, long_N, ref_N by offset until they have names), 17 kinds of streams
      and lists a command a line (`tools/data_shapes.py`: the animations' streams, the poses, the objects', players',
      spawns' and children's scripts, the sprite and picture scripts, the colour cycles, the fades, the steps...), the
      texts as text and the palettes as rgb colours, the 35 tile maps uncompressed, their cells a row a line (`--check`
      packs them again by the game's packer's rule), the areas' maps and map chunks as rows along the scroll (stored
      in chunks of 8 by 8), the metatiles and the pictures' tiles 16 words a line, the fonts a character a line, the
      poses' arrays by their slot's size, the chunk lists a row of chunks a line)
- [x] Control scripts that play the game through (`tests/controls/`, `tools/make_scenarios.py`): the attract mode,
      the EEPROM's reset, the test mode's eight pages (the MASK ROM CHECK's five ROMs OK, the sound board's sum
      included), games of one and four players, a continue, a second player joining, and a four-player game in
      each of the eight stages to its boss's end (the stage poked at 104300, the lives kept up at 104200; stage 8's
      boss taken as fallen by pokes of what its code sets) and the ending; 22 scenarios, 284,102 frames on the
      reference (`py tools/check_scenarios.py --reference-only`)
- [x] The 68000's static analysis against the scenarios: all the code they run (37,178 places, 76% of the 48,960
      instructions it finds) found without traces
- [x] Coverage: every byte of the 68000 program classified, none unknown (`py tools/coverage.py --reads
      build/scenarios`): 198,268 bytes of code (25.2 %), 412,830 of data described with its layout (52.5 %), 18,872
      of data the code points at that no table describes yet (2.4 %), 156,462 of fill (19.9 %); of the 108,431 bytes
      the reference read as data in the 22 scenarios, none outside a described table. The sound program's 61,440 the
      same (`py tools/sound_coverage.py --trace build/scenarios --reads build/scenarios`): 20.0 % code, 68.0 %
      described data, 12.0 % fill, none unknown, and the Z80 addresses the scenarios run all found without
      traces. Of the 48,960 instructions of the 68000 program, the scenarios run 37,178 (75.9 %); the 11,782 they do
      not, in 1,110 stretches, each in a group with its reason (`py tools/code_coverage.py`,
      `build/listing/code_coverage.txt`): stage 8's boss, Sir Richard Rose, whose fight the scenario skips by pokes
      (1,364); states of the enemies no scenario brings one to (1,972); kinds of object no scenario makes (502); jobs
      of the main loop's queue no scenario queues (522); the 053990's answers the scenarios never get (209); the
      boot's error pages for a bad board and its flipped screen (84); code nothing that runs reaches (1,654); the test
      mode's keys the scripts do not press (297); and the branches (2,587), the table entries (1,798) and the code of
      a single stage (716) or of every scenario (77) that the play never takes. Of the Z80 program's 6,213
      instructions, the scenarios run with the sound board (`py tools/check_scenarios.py --reference-only --sound`,
      which writes each one's `sound_executed.txt`) run 4,666 (75.1 %); the 1,547 they do not, in 103 stretches, each
      in a group with its reason (`py tools/sound_code_coverage.py`, `build/listing/sound_code_coverage.txt`): the
      track bytes D0-FF no song or effect has (622); the kinds of command no effect has (146); the NMI, which nothing
      arms (18: the main loop writes FC00 only when F69C is not 0, and nothing sets it); the samples' forms with a
      loop point no sample has (56); code nothing reaches (45); and the branches of the driver the scenarios' songs and
      effects never take (604 in the routines every scenario runs, 53 more, 3 in a single stage's)
- [ ] The data with names, then the decompiler's rounds
- [ ] The sound program's C (`py tools/decompile_sound.py`, `src/sound/`, the profile's `SOUND_` settings): a first
      round with 70 functions and no goto, which compiles with MSVC (the `ssriders_sound_program` object library;
      the board it runs on, as The Simpsons' `sound_cpu.c` and `sound_board.c`, comes next). It needs two changes
      in tools/core first: `sound_command` returns, for the command kinds 5 and 9 (which no effect has), to an address
      it pushed itself, a channel's record in the RAM (0EFF-0F0B, 0F85-0F8F: "push hl ... ret c"), which the stack
      pass refuses; and the structurer's liveness of its control variables takes exponential time on the deeply nested
      loops of the FM channels' routine (1730 instructions at 127D). The C in `src/sound/` was written with both
      made outside the repository, so `py tools/decompile_sound.py` does not run as it is until tools/core has them

## Building

Windows, Visual Studio 2026 (Build Tools) and CMake (the one in `C:\Program Files\CMake`, not MSYS's):

```
git submodule update --init
cmake -S . -B build/msvc -G "Visual Studio 18 2026" -A x64
cmake --build build/msvc --config Release --target kref
build/bin/kref --timing cycles --frames 3600 --rom rom --hashes build/reference/hashes.txt
build/bin/kref --timing cycles --frames 3600 --rom rom --video-hashes build/reference/video_hashes.txt --video-dump 900 3450 --video-dir build/reference
```

The Python tools need Python 3.10 or later: `py tools/verify_rom.py`, `py tools/disassemble.py`.

The scenarios: `py tools/make_scenarios.py` writes the control scripts of `tests/controls/` (a script is a frame
and an input a line: `press`, `hold`, `release`, `poke`, `end`, in `runtime/include/ssriders/script.h`; the
inputs are MAME's for this set, four coin slots and no start buttons, a player's shoot button starts the game),
`build/bin/kref --script tests/controls/stage1.txt` runs one, and `py tools/check_scenarios.py --reference-only`
runs them all on the reference and checks that the static analysis finds all the code they run (results in
`build/scenarios/`).

The coverage, after the scenarios: `py tools/coverage.py --reads build/scenarios` classifies every byte of the
68000 program (code, data described, data the code points at, fill) with the bytes the reference read as data,
`py tools/sound_coverage.py --trace build/scenarios --reads build/scenarios` the Z80's, and `py
tools/code_coverage.py` cuts the instructions no scenario runs in stretches, each with its ways in (the branch not
taken, the table entry never picked) and its group's reason (`build/listing/coverage.txt`, `sound_coverage.txt`,
`code_coverage.txt`; the analysis it reads is kept in `build/cache/`); `py tools/sound_code_coverage.py` does the
same for the Z80 program after `py tools/check_scenarios.py --reference-only --sound`
(`build/listing/sound_code_coverage.txt`).

The sound program's C: `py tools/decompile_sound.py` writes `src/sound/` (and `build/sound/timing.txt`), and the
object library `ssriders_sound_program` compiles it (`cmake --build build/msvc --config Release --target
ssriders_sound_program`).

## Layout

- `runtime/` — the board as the program sees it (`include/ssriders/`, `src/machine.c`), the control scripts and
  the ROM set's reader (the development tools are the only ones that open the ROM)
- `tools/` — this game's profile and ROM set (`game_profile.py`, `ssriders_rom.py`) and the shims that run the
  shared core's tools
- `tools/core/` — [arcade-decomp](https://github.com/cheviman/arcade-decomp), the core shared with the other
  games (a git submodule): the decompiler, the 68000 and Z80 frontends, and the reference on MAME's cores

## License

The code of this repository is BSD-3-Clause (`LICENSE`). The behavior of the board model follows MAME
(BSD-3-Clause; its terms are in `tools/core/konami/reference/mame/LICENSE`). *Sunset Riders* is © Konami; none of
its data is here.
