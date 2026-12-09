"""
Name:        game_profile.py
Description: what the shared core (tools/core, arcade-decomp) needs to know about this game: Sunset Riders
             (Konami GX064, 68000 + Z80, MAME's tmnt.cpp family), its ROM set and its paths
Version:     0.5.0
Created:     21-11-2026
Modified:    08-12-2026
Author:      Sebastian Toyos

Starts with what the ROM check and the 68000 static analysis read. Every later stage (coverage, data walk,
decompiler, scenarios) adds its part here, following TMNT's profile.
"""
from pathlib import Path

import ssriders_rom as rom

ROOT = Path(__file__).resolve().parent.parent
GAME = "Sunset Riders (arcade, Konami 1991)"     # in the generated files' headers
ROM_SET_TITLE = "Sunset Riders (ssriders, 4 Players ver EAC)"
BINARY = "ssriders"
GUARD = "SSRIDERS"                              # the generated headers' include guards: SSRIDERS_GAME_H...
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
# the game's structures that lie one after another at a fixed address: the objects, 128 blocks of 0x80 bytes, the
# whole of the sprite RAM (the K053245 sees 8 words of each, the even words of its first 0x20 bytes; the game keeps
# the object in the rest). Every loop over them steps 0x80 and reads the same fields: tick_all_game_objects
# (183880-183F7F), run_sprite_ram_handlers (180000-1812FF), update_active_sprite_objects (180000-181C7F)
STRUCT_ARRAYS = {"object": (0x180000, 128)}
# the board's memories the game uses as plain memory: the sprite RAM, its objects (board(), game/support.h)
PLAIN_HARDWARE = ("SPRITES",)
# the board's memories, as game/support.h names them (addresses the code computes into them)
REGIONS = [(0x140000, 0x141000, "PALETTE_RAM"), (0x180000, 0x184000, "SPRITE_RAM"), (0x600000, 0x604000, "TILE_RAM")]
# the main loop finds no job here: the frame (001578 "movea.l $104014.l, A0", 00157E "move.w (A0), D1", 001580 "bmi
# $1578": the queue's next word, negative while it is empty)
FRAME_WAIT = 0x00157E
# the other wait for a frame: with the test switch held at power on, the boot waits for it to be let go (00170A-001724;
# 00170E "btst #7, $1c0103.l" reads it, ssriders/frame.h), which the controls do only at a frame
OTHER_FRAME_WAITS = {0x00170E: "SSRIDERS_SWITCH_WAIT"}
# TRAP #0 and #1 (001E90 "ori.w #$600, (A7)", 001E9A "andi.w #$f8ff, (A7)", each before RTE) change the interrupt mask
# of the code that takes them: their handlers keep the status register it had and write it back, changed
TRAP_STATUS = True
# the jumps through a state's handlers by a signed index (the byte at an object's +31, "ext.w"): the table symbols.txt
# describes has entries before the address the code loads, for the negative states
SIGNED_CODE_TABLES = True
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
    # the second table by the same signed byte (013BF4 "lea $15608.l, A6"): the analysis has the entries from its base
    # on, and the one before it, for -1, is described on its own
    0x013C0E: (("table", "object_handlers_015608_below", 0),),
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
    0x04F2D4: (("table", "handler_records_04f352", 0x14),),
    0x04F324: (("table", "handler_records_04f352", 0x18),),
    0x04F33A: (("table", "handler_records_04f352", 0x1C),),
    0x04F500: (("table", "handler_records_04f55e", 0x14),),
    0x04F530: (("table", "handler_records_04f55e", 0x18),),
    0x04F546: (("table", "handler_records_04f55e", 0x1C),),
    # the colour editor's handlers (code nothing calls), each picked from the table that follows the jump by a
    # routine that leaves it in A6 (00B230 "lea $b23c.l, A6", 00B236 "bsr $b59a", 00B23A "jmp (A6)"; 00B93E
    # "lea $b94a.l, A6", 00B944 "bsr $be20", 00B948 "jmp (A6)")
    0x00B23A: (("table", "colour_editor_keys_00b23c", 0),),
    0x00B2EA: (("table", "colour_editor_keys_00b2ec", 0),),
    0x00B394: (("table", "colour_editor_keys_00b396", 0),),
    0x00B418: (("table", "colour_editor_keys_00b41a", 0),),
    0x00B49C: (("table", "colour_editor_keys_00b49e", 0),),
    0x00B520: (("table", "colour_editor_keys_00b522", 0),),
    0x00B948: (("table", "colour_editor_keys_00b94a", 0),),
    0x00B9E2: (("table", "colour_editor_keys_00b9e4", 0),),
    0x00BA52: (("table", "colour_editor_keys_00ba54", 0),),
    0x00BACC: (("table", "colour_editor_keys_00bace", 0),),
    0x00BB48: (("table", "colour_editor_keys_00bb4a", 0),),
    0x00BBB0: (("table", "colour_editor_keys_00bbb2", 0),),
    0x00BC18: (("table", "colour_editor_keys_00bc1a", 0),),
    0x00BC80: (("table", "colour_editor_keys_00bc82", 0),),
    0x00BCE8: (("table", "colour_editor_keys_00bcea", 0),),
    0x00BD50: (("table", "colour_editor_keys_00bd52", 0),),
    0x00BDB8: (("table", "colour_editor_keys_00bdba", 0),),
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
# what the registers carry from one routine to a later one, as globals (decompiler/carried.py)
CARRIED_REGISTERS = True
# a function that puts back a register whose carried part is in a global keeps a copy of the global
CARRIED_PUT_BACK = True
# the VBLANK handler keeps the interrupted code's registers again past its first part (001F42 "movem.l D0-D7/A0-A6,
# $104700.l", taken back by 001FA4 before RTR): the runtime keeps the globals they carry, so both moves are left out
INTERRUPT_SAVES = (0x001F42,)
# what the VBLANK handler reads of the code it interrupts is carried to it: D5's low byte, the font's number (009042),
# which 05ABA4 leaves there as its rows' width
CARRIED_HANDLER_READS = True
# the parts of a register that the code carries (its low byte, the byte above, its high word) in globals of their own,
# shared as the code uses them: D6's low word, put in the global that holds its high word too ("r46 = (r46 & ~0xFFFFu)
# | d6", 451 times), keeps nothing of it where the high word has a global of its own; a register whose code reads and
# writes it whole stays one global. "auto" picks for each register the cut (whole, 0-15 / 16-31, 0-7 / 8-31, the three
# parts) that leaves the C the fewest writes keeping part of a global or putting one value in two, and reads joining
# two (tools/core's m68000/decompile.py; build/decompile/carried_parts.txt has each cut's counts). True, a global for
# each part, left 1,027 reads joining D0-D7's two bytes back into a word. A register in one global keeps its number
# (r40 + the register), parts in globals of their own are r64 and up
CARRIED_PART_GLOBALS = "auto"
# a "jmp (An)" with no target the analysis or REGISTER_CALLS knows, in code nothing calls (unreached_0199fe's 019A2C
# and unreached_019a50, "jmp (A6)" with whatever A6 their caller would leave): invalid_jump() of the register
UNKNOWN_JUMPS_STOP = True
# the handlers of TRAP #2 and #3 (001EA4, 001EBC: "lea $104e00.l, A7", "jmp $1150.l", the game started again from 05B024
# and 05B026) take or hand back, as 001150 and 001156 do, some registers nothing carries (A5, what 05B024 and 05B026
# hand back of it): table.c runs them with 0 for each (tools/core's m68000/decompile.py)
HANDLER_WRAPPERS = True
CARRIED_CUTS = True
UNREACHABLE_ENDS = True
CHOSEN_IN_ORDER = True
NAMED_CODE_CASES = True
MASK_FILLS = True
SIGNED_OFFSETS = True
JOIN_KEPT_PARTS = True
OWN_OBJECT_POINTERS = True
ADDRESS_REFERENCES = True
# the family of the assets' pieces whose addresses name no number in the C: the bytes of code the program reads as
# data (tools/data_assets.py's code_read), which the C reaches only through the pointers that lead there (the core's
# m68000/decompile.py, piece_names)
PIECE_GROUPS_UNNAMED = ("code_read",)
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
