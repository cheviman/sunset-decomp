"""
Name:        game_profile.py
Description: what the shared core (tools/core, arcade-decomp) needs to know about this game: Sunset Riders
             (Konami GX064, 68000 + Z80, MAME's tmnt.cpp family), its ROM set and its paths
Version:     0.3.0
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

# ======== the 68000 program's decompiler ========
# (tools/decompile.py: the core's m68000/decompile.py) and the board as the program's C sees it
# (runtime/include/ssriders/machine.h, runtime/src/machine.c: ssriders_read16 and ssriders_write16)
GAME = "Sunset Riders (arcade, Konami 1991)"    # in the generated files' headers
ROM_SET_TITLE = "Sunset Riders (ssriders, 4 Players ver EAC)"
GUARD = "SSRIDERS"                              # the generated headers' include guards: SSRIDERS_GAME_H...
DECOMPILER = "m68000.decompile"
DECOMPILED = "29-11-2026"                       # when src/ was first written (its files' headers)
TRANSLATOR = "m68000.translate"                 # the translation scaffold (tools/recompile.py) for the 68000
OBJECT_REGISTER = "A0"                          # the object a handler runs on (012E86-012EA4: the handlers by the
                                                # signed byte at ($20,A0))
WORK_RAM_AREA = (0x104000, 0x108000)            # SSRIDERS_WORK_RAM, 16 KB; the stack's top, the reset's SSP, is 104E00
PROGRAM_AREA = (0x000000, 0x0C0000)             # SSRIDERS_PROGRAM_SIZE: the program and its data, no mirrors
# the board's devices, reached through the bus (their registers by the area's name and address): the palette, the
# K053245's sprite RAM, the inputs (1C0000-1C0006 the players, 1C0100 the coins, 1C0102 the EEPROM's lines and the
# test switch), 1C0200 and 1C0300 the board's control bytes, 1C0400 the watchdog, the 053990's RAM and its answer
# (1C0800; 1C0802 its sprites' priorities), the K053244's registers, the K053260's ports to the Z80 (5C0600-5C0603,
# 5C0604 its IRQ), the K053251's and the K052109's tile RAM
HARDWARE = [(0x140000, 0x141000, "PALETTE"), (0x180000, 0x184000, "SPRITES"), (0x1C0000, 0x1C0500, "IO"),
            (0x1C0500, 0x1C0580, "PROTECTION_RAM"), (0x1C0800, 0x1C0804, "PROTECTION"),
            (0x5A0000, 0x5A0020, "SPRITE_CONTROL"), (0x5C0600, 0x5C0606, "SOUND"), (0x5C0700, 0x5C0720, "PRIORITY"),
            (0x600000, 0x604000, "TILES")]
# a pointer the code works out into one of the board's devices is the device's, reached through the bus by name
DEVICE_AREAS = [(start, end) for start, end, _ in HARDWARE]
# reading these does something: the K053244's register 6 copies the sprite RAM into the buffer it draws, registers
# C-F read the sprite ROM (and move on); a read of 1C0400 resets the watchdog. A read there stays where its value goes
# unused
EFFECT_READ_AREAS = [(0x5A0000, 0x5A0020), (0x1C0400, 0x1C0402)]
# the game's structures that lie one after another at a fixed address: none yet (symbols.txt declares no struct; the
# objects the handlers run on are the next round's)
STRUCT_ARRAYS = {}
# the board's memories, as game/support.h names them (addresses the code computes into them)
REGIONS = [(0x140000, 0x141000, "PALETTE_RAM"), (0x180000, 0x184000, "SPRITE_RAM"), (0x600000, 0x604000, "TILE_RAM")]
# the main loop finds no job here: the frame (001578 "movea.l $104014.l, A0", 00157E "move.w (A0), D1", 001580 "bmi
# $1578": the queue's next word, negative while it is empty)
FRAME_WAIT = 0x00157E
# the VBLANK handler (001EF2, IRQ4's autovector) moves its return frame from the supervisor's stack to the user's
# (001F50 "move USP, A6" ... 001F5C "move A6, USP") and goes on in user mode (001F5E "move #$0, SR"): the C has no
# stack, so that stretch is left out
INTERRUPT_STACK_SWITCH = (0x001F50, 0x001F5E)
# the code that runs in supervisor mode only: the reset (up to 001536's move to SR, which leaves it), the four TRAP
# handlers (001E90-001ED7: the interrupt mask, and the two that restart the boot), the VBLANK handler's start (up to its
# move to SR); a privileged instruction there needs no check of the mode
SUPERVISOR_CODE = ((0x001000, 0x00153A), (0x001E90, 0x001ED8), (0x001EF2, 0x001F62))
# the calls through a register the static analysis cannot follow (the handler comes from a record whose address the
# code keeps in memory, or from a table indexed below its base): where their handlers are, for tools/register_calls.py,
# which tools/decompile.py hands the analysis where it finds none. ("table", NAME, OFFSET): the
# long at OFFSET of each record of symbols.txt's table; ("refs", KIND, FIELD): the FIELD refs of the assets' pieces of
# that kind; ("names", PREFIX): the refs the assets name so
REGISTER_CALLS = {
    # the sequencer's handlers through $105906 (00C826 "move.l (A6)+, D7", 00C82C "movea.l D7, A6"), as 05C17E's
    0x00C82E: (("table", "sequence_steps_05b928", 2), ("table", "sequence_steps_05ba62", 2),
               ("table", "sequence_steps_05ba94", 2)),
    # an object's handler by the signed byte at its +20 (012E86 "lea $14f98.l, A6", 012E94 "movea.l (A6,D7.w), A6")
    0x012EA4: (("table", "object_handlers_below", 0), ("table", "object_handlers", 0)),
    # a step's handler (013022 "movea.l (A2)+, A6"): the steps the step lists lead to
    0x013024: (("refs", "step", "handler"), ("refs", "unused step", "handler")),
    # a stream's handler, the long before its arguments (013142 "movea.l (-$4,A6), A5")
    0x013146: (("names", "stream_handler_"),),
    # the handler before an object's part record (01386C "movea.l ($48,A4), A5", 013870 "movea.l (-$4,A5), A6")
    0x013874: (("table", "part_records_015620", 0), ("table", "part_records_0152a8", 0)),
    # the screen items' code (017D56, 0182AC "movea.l (A3), A3": the record's +6)
    0x017D58: (("table", "screen_items_019094", 6),),
    0x0182AE: (("table", "screen_items_019094", 6),),
    # the two pairs of handler records' $14, $18 and $1C (04F31C "movea.l ($18,A1), A2" ...)
    0x04F324: (("table", "handler_records_04f352", 0x18),),
    0x04F33A: (("table", "handler_records_04f352", 0x1C),),
    0x04F500: (("table", "handler_records_04f55e", 0x14),),
    0x04F530: (("table", "handler_records_04f55e", 0x18),),
    0x04F546: (("table", "handler_records_04f55e", 0x1C),),
    # the protection's records' handler at +20 (05A634 "movea.l (A6), A6" with A6 at the record's +20)
    0x05A636: (("table", "protection_records", 20),),
}
# the stacks the program keeps as hand-written code does, which the core's slots do not follow: the whole function's stack
# in RAM, at the global memory_sp (decompiler/stack.py, ASSEMBLY_STACKS). The number to digits routine 008B5A leaves
# its digits below its LINK frame, pops its own return address and goes on through "jmp (A6)"; the routines that draw
# them (008C2E, 00955E, 0095EE, 009622, 00AE96) read them through a register and move SP past them ("lea (A7), A3" ...
# "lea (A3), A7; rts"); stream_handler_01382e drops its return address and its caller's saved registers and goes on in
# the stream loop (01383E-01384E); func_0553F6 returns without the registers it pushed when the index is past its table
# of 11 handlers (055404 "bcc $55416", the original's bug on a way its callers never take)
ASSEMBLY_STACKS = True
# the routines that work on memory by its address, whatever is there (none named yet)
MEMORY_ROUTINES = {}
# a table of states holds FFFFFFFF, as it holds zero, for a state with no handler
TABLE_UNUSED_ENTRIES = (0, 0xFFFFFFFF)
# a family of objects whose name starts with another's reads the fields that one names too
NESTED_FAMILIES = True
# the decompiler's passes, as TMNT's (tools/core: decompiler/ and m68000/; each explained in TMNT's profile)
NUMBERS_BY_FIELD = True
CONSTANT_TABLE_BASES = True
NAMED_TABLE_OFFSETS = True
RECORD_TABLES = True
ELEMENT_READS = True
PARAMS_BY_USE = True
NAMES_BY_STORES = True
PARAMS_FROM_CALLERS = True
NAMES_BY_COMPARISONS = True
LOOP_COUNTERS = True
PASSES_BY_PART = True
UNCHANGED_PARTS = True
NARROW_OUTPUTS = True
# what the registers carry from one routine to a later one, as globals (decompiler/carried.py): off this round. With it,
# carry() stops at 00498C, which saves A5 around 0093B8 while the text drawing it runs carries part of A5 (the routine
# it keeps there, 0093FC "lea $9522.l, A5"): symbols.txt's register lines for those, the next round's. Until then what
# they carry is the functions' parameters and results
CARRIED_REGISTERS = False
CARRIED_CUTS = True
UNREACHABLE_ENDS = True
CHOSEN_IN_ORDER = True
NAMED_CODE_CASES = True
MASK_FILLS = True
SIGNED_OFFSETS = True
JOIN_KEPT_PARTS = True
OWN_OBJECT_POINTERS = True
ADDRESS_REFERENCES = True
# the noise meter (core/noise_report.py): a switch on code counts by its cases written as addresses; names the tools
# made of an address are a kind of their own; what counts as named after a register
CODE_SWITCH_CASES = True
ADDRESS_NAMES = True
NOISE_REGISTERS = r"(?:[da][0-7]|r\d+)"
NOTES = {
    "variables": ["/* the game's variables in work RAM (104000-107FFF) */"],
    "scoped": ["/* work RAM as one family of functions uses it */"],
    "tables": ["/* the program's data the code reads by name, which the game loads from its assets */"],
    "hardware": ["/* the board's registers (read and written through the bus) */"],
}

# The Z80 sound program (064e01.e4, 64 KB: 0000-EFFF the program and its data, its RAM at F000): the reset (IM 1),
# the interrupt (0038, NOPs into 003F) and the NMI (0066, NOPs into 006D), and the jumps through registers followed by
# what the registers hold
SOUND_ENTRIES = {0x0000: "func", 0x0038: "func", 0x0066: "func"}
SOUND_CODE_END = 0xF000
SOUND_FOLLOW_VALUES = True
SOUND_DATA_WALK = "sound_data_walk"             # the music and effects the driver reads, walked (tools/sound_data_walk.py)
