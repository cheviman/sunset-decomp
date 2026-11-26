"""
Name:        sound_data_walk.py
Description: the music and effects the Z80's driver plays, walked from its song and effect tables as the driver
             reads them
Version:     0.1.0
Created:     26-11-2026
Modified:    26-11-2026
Author:      Sebastian Toyos

Usage: python tools/sound_data_walk.py [rom folder or .zip] [--reads FOLDER]
Writes build/listing/sound_data_walk.txt: what the walk reads, and the bytes the scenarios' track readers read
that no span holds.

The Z80's sound region is 0000-EFFF (64 KB, no banks). The walk starts from the driver's tables:
  - the song table at 5735 (25 u16), each pointing at a header with a layout byte and one u16 per track
  - the effect table at 594A (114 u16, entry 0 unused), each pointing at a record with a kind byte, a priority
    byte, and one u16 per channel it starts
Tracks are read one byte at a time in the format the driver uses for them (fm music, fm effect, pcm); a part is
walked until it ends (FF), goes on (F9), or runs into bytes another part already holds, code, or 0xF000.
"""
import sys
from collections import Counter, defaultdict
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path[:0] = [str(TOOLS / "core"), str(TOOLS)]
import game_profile  # noqa: E402  (the game's: its root, its ROM set)

ROOT = game_profile.ROOT
LISTING = ROOT / "build" / "listing"

SONG_TABLE = 0x5735
SONG_COUNT = 25
EFFECT_TABLE = 0x594A
EFFECT_COUNT = 114
PCM_SOUND = 14                  # a PCM sound record's bytes (4D42-4E18)
MAX_TRACK = 0x2000
LIMIT = 0xF000

# track formats: {command: length} for fixed-length commands
# FM music (reader 12B0/1C05)
FM_MUSIC = {}
for i in range(0xD0):
    FM_MUSIC[i] = 1
FM_MUSIC.update({
    0xD8: 2, 0xDA: 2, 0xDB: 2, 0xDC: 3, 0xDD: 1, 0xDE: 1, 0xDF: 1,
    0xE1: 2, 0xE2: 2, 0xE3: 2, 0xE4: 2, 0xE6: 2,
    0xEA: 2, 0xEB: 2, 0xEC: 2, 0xED: 2,
    0xEF: 3,
    0xF0: 1, 0xF1: 1, 0xF2: 1, 0xF3: 1, 0xF4: 1, 0xF5: 1, 0xF6: 1, 0xF7: 1,
    0xF8: 1,
    0xFE: 1,
})
FM_MUSIC_VAR = {
    0xE0: lambda x: 5 if x != 0 else 7,
    0xE5: lambda x: 2 if x == 0 else 3,
    0xE9: lambda x: 2 if x == 0 else 6,
}

# FM effect (reader 1C91/1C92)
FM_EFFECT = {}
for i in range(0x20):
    FM_EFFECT[i] = 2
for i in range(0x20, 0xD0):
    FM_EFFECT[i] = 1
FM_EFFECT.update({
    0xD0: 1, 0xD1: 1, 0xD2: 1, 0xD3: 1, 0xD4: 1, 0xD5: 1, 0xD6: 1, 0xD7: 1,
    0xD8: 2, 0xD9: 1, 0xDA: 2, 0xDB: 1, 0xDC: 1, 0xDD: 1, 0xDE: 1, 0xDF: 1,
    0xE0: 5, 0xE1: 2, 0xE2: 2, 0xE3: 2, 0xE4: 2, 0xE9: 6, 0xEA: 2, 0xEB: 2, 0xEC: 1,
    0xED: 2,
    0xF0: 1, 0xF1: 1, 0xF2: 1, 0xF3: 1, 0xF4: 1, 0xF5: 1, 0xF6: 1, 0xF7: 1,
    0xF8: 1,
    0xFE: 1,
})
FM_EFFECT_VAR = {
    0xE5: lambda x: 2 if x == 0 else 3,
    0xE6: lambda x: 2 if x == 0 else 6,
    0xE7: lambda x: 2 if x == 0 else 4,
    0xE8: lambda x: 2 if x == 0 else 3,
    0xEF: lambda x: 2 if x == 0 else 4,
}

# PCM (reader 40EB/40EC)
PCM = {}
for i in range(0xD0):
    PCM[i] = 1
PCM.update({
    0xD0: 1, 0xD1: 1, 0xD2: 1, 0xD3: 1, 0xD4: 1, 0xD5: 1, 0xD6: 1, 0xD7: 1,
    0xD8: 2, 0xD9: 1, 0xDA: 2, 0xDB: 2, 0xDC: 3, 0xDD: 1, 0xDE: 1, 0xDF: 1,
    0xE1: 2, 0xE2: 2, 0xE3: 2, 0xE4: 2, 0xE6: 1, 0xE7: 2, 0xE8: 1, 0xE9: 1, 0xEA: 1, 0xEB: 2, 0xEC: 2,
    0xED: 2, 0xEF: 3,
    0xF0: 1, 0xF1: 1, 0xF2: 1, 0xF3: 1, 0xF4: 1, 0xF5: 1, 0xF6: 1, 0xF7: 1,
    0xF8: 1,
    0xFE: 1,
})
PCM_VAR = {
    0xE0: lambda x: 5 if x & 0xF0 == 0 else 3,
    0xE5: lambda x: 2 if x == 0 else 3,
}

# effect kinds: K -> list of channel types in order
EFFECT_KINDS = {
    0x0: ["pcm"],
    0x1: ["pcm"],
    0x2: ["f600", "pcm"],
    0x3: ["fm"],
    0x4: ["fm", "pcm"],
    0x5: ["fm", "pcm_or_f600"],
    0x6: ["fm", "f600", "pcm"],
    0x7: ["fm", "fm"],
    0x8: ["fm", "fm", "pcm"],
    0x9: ["fm", "fm", "pcm_or_f600"],
    0xA: ["fm", "fm", "f600", "pcm"],
    0xB: ["pcm", "pcm", "pcm", "pcm"],
    0xC: ["fm", "fm", "fm", "fm", "fm", "fm", "fm", "fm"],
    0xD: ["fm", "fm", "fm", "fm", "fm", "fm", "fm", "fm", "pcm", "pcm", "pcm", "pcm"],
    0xE: ["fm", "fm", "fm", "fm", "fm", "fm", "fm", "fm", "pcm", "pcm", "pcm", "pcm"],
    0xF: ["pcm"],
}

# song layout: L -> (fm_count, pcm_count)
SONG_LAYOUT = {
    0: (6, 2),
    1: (7, 3),
    2: (8, 3),
    3: (8, 4),
}


class Walk:
    def __init__(self, image, code=()):
        self.image = image
        self.code = set(code)
        self.spans = {}
        self.owner = {}
        self.problems = []
        self.songs = 0
        self.effects = 0
        self.tracks = set()
        self.commands = Counter()
        self.pcm_sounds = {}       # a PCM sound record's address -> who names it first
        self.walked_parts = set()

    def claim(self, first, stop, kind):
        if first >= stop:
            return True
        if first in self.spans and self.spans[first] == (stop, kind):
            return True
        taken = {self.owner[byte] for byte in range(first, stop) if byte in self.owner}
        if taken:
            if all(self.spans[start][1] == kind for start in taken):
                first = min([first] + list(taken))
                stop = max([stop] + [self.spans[start][0] for start in taken])
                for start in taken:
                    del self.spans[start]
            else:
                start = min(taken)
                self.problems.append(
                    f"{kind} at {first:04X}-{stop - 1:04X} runs over a {self.spans[start][1]} at {start:04X}")
                return False
        self.spans[first] = (stop, kind)
        for byte in range(first, stop):
            self.owner[byte] = first
        return True

    def byte(self, address):
        return self.image[address]

    def word(self, address):
        return self.image[address] | self.image[address + 1] << 8

    def run(self):
        self.songs_run()
        self.effects_run()

    def songs_run(self):
        if not self.claim(SONG_TABLE, SONG_TABLE + SONG_COUNT * 2, "song table"):
            return
        for index in range(SONG_COUNT):
            header = self.word(SONG_TABLE + 2 * index)
            if header >= LIMIT:
                self.problems.append(f"song {index:02X}: header at {header:04X} out of range")
                continue
            layout = self.byte(header)
            if layout not in SONG_LAYOUT:
                self.problems.append(f"song {index:02X}: layout byte {layout:02X} invalid")
                continue
            fm_count, pcm_count = SONG_LAYOUT[layout]
            track_count = fm_count + pcm_count
            header_stop = header + 1 + 2 * track_count
            if header_stop > LIMIT:
                self.problems.append(f"song {index:02X}: header runs past {LIMIT:04X}")
                continue
            if not self.claim(header, header_stop, "song header"):
                continue
            self.songs += 1
            for track in range(track_count):
                address = self.word(header + 1 + 2 * track)
                if address >= LIMIT:
                    self.problems.append(f"song {index:02X} track {track}: address {address:04X} out of range")
                    continue
                if track < fm_count:
                    self.walk_track(address, "fm music", FM_MUSIC, FM_MUSIC_VAR)
                else:
                    self.walk_track(address, "pcm", PCM, PCM_VAR)

    def effects_run(self):
        if not self.claim(EFFECT_TABLE, EFFECT_TABLE + EFFECT_COUNT * 2, "effect table"):
            return
        for index in range(1, EFFECT_COUNT):
            record = self.word(EFFECT_TABLE + 2 * index)
            if record >= LIMIT:
                self.problems.append(f"effect {index:03X}: record at {record:04X} out of range")
                continue
            kind_byte = self.byte(record)
            k = kind_byte & 0x0F
            if k not in EFFECT_KINDS:
                self.problems.append(f"effect {index:03X}: kind {k:01X} invalid")
                continue
            channels = EFFECT_KINDS[k]
            record_stop = record + 2 + 2 * len(channels)
            if record_stop > LIMIT:
                self.problems.append(f"effect {index:03X}: record runs past {LIMIT:04X}")
                continue
            if not self.claim(record, record_stop, "effect record"):
                continue
            self.effects += 1
            for ch_index, channel_type in enumerate(channels):
                address = self.word(record + 2 + 2 * ch_index)
                if address >= LIMIT:
                    self.problems.append(f"effect {index:03X} ch {ch_index}: address {address:04X} out of range")
                    continue
                if channel_type == "fm":
                    self.walk_track(address, "fm effect", FM_EFFECT, FM_EFFECT_VAR)
                else:
                    # a PCM channel an effect starts (10CF) runs in its effect mode (+1 bit 0: 40BF -> 4D22), as F600
                    # does (4D1E): it plays a sound record of 14 bytes (4D42-4E18), not a track
                    self.pcm_sounds.setdefault(address, f"effect {index:02X} channel {ch_index}")
                    self.claim(address, address + PCM_SOUND, "pcm sound")

    def pcm_track_valid(self, address):
        at = address
        while at - address < MAX_TRACK:
            if at >= LIMIT:
                return False
            if at in self.code:
                return False
            command = self.byte(at)
            if command < 0xE0:
                at += 1
            elif command in PCM:
                at += PCM[command]
            elif command in PCM_VAR:
                arg = self.byte(at + 1)
                at += PCM_VAR[command](arg)
            elif command == 0xD9:
                while at < LIMIT and self.byte(at) == 0xD9:
                    at += 1
                at += 1
            elif command == 0xEE:
                at += 4
            elif command in (0xFA, 0xFB):
                at += 1
            elif command in (0xFC, 0xFD):
                at += 3
            elif command == 0xF9:
                return True
            elif command == 0xFF:
                return True
            else:
                return False
        return False

    def walk_track(self, start, kind, fixed, var):
        """Walk a track starting at 'start' in the given format, iteratively with a work stack"""
        work = [(start, 0, 0, 0, 0, 0, 0)]  # (address, ee, fa, fb, fc, fd, delta)
        while work:
            addr, ee_active, fa_open, fb_open, fc_active, fd_active, delta = work.pop()
            key = (addr, kind, ee_active, fa_open, fb_open, fc_active, fd_active, delta)
            if key in self.walked_parts:
                continue
            self.walked_parts.add(key)
            self.tracks.add((addr, kind))
            # walk this part
            at = addr
            first = addr
            while at - addr < MAX_TRACK:
                if at >= LIMIT:
                    self.problems.append(f"{kind} at {addr:04X}: ran into {LIMIT:04X}")
                    break
                if at in self.code:
                    self.problems.append(f"{kind} at {addr:04X}: ran into code at {at:04X}")
                    break
                if at in self.owner:
                    break
                command = self.byte(at)
                if kind == "fm effect" and delta:
                    self.commands[command] += 1
                    if command == 0xDF:
                        delta = 0
                    at += 1
                elif command == 0xD9 and kind != "fm effect":
                    self.commands[command] += 1
                    while at < LIMIT and self.byte(at) == 0xD9:
                        at += 1
                    at += 1
                elif command in fixed:
                    self.commands[command] += 1
                    at += fixed[command]
                    if kind == "fm effect" and command == 0xDF:
                        delta = 1
                elif command in var:
                    self.commands[command] += 1
                    arg = self.byte(at + 1)
                    at += var[command](arg)
                elif 0xD0 <= command <= 0xD7:
                    self.commands[command] += 1
                    at += 1
                elif command == 0xEE:
                    self.commands[command] += 1
                    if ee_active:
                        at += 1
                        ee_active = 0
                    else:
                        at += 4
                        ee_active = 1
                elif command == 0xFA:
                    self.commands[command] += 1
                    if fa_open:
                        at += 2
                        fa_open = 0
                    else:
                        at += 1
                        fa_open = 1
                elif command == 0xFB:
                    self.commands[command] += 1
                    if fb_open:
                        at += 2
                        fb_open = 0
                    else:
                        at += 1
                        fb_open = 1
                elif command == 0xFC:
                    self.commands[command] += 1
                    if fc_active:
                        at += 1
                        break
                    else:
                        target = self.word(at + 1)
                        at += 3
                        if target < LIMIT:
                            work.append((target, ee_active, fa_open, fb_open, 1, fd_active, delta))
                elif command == 0xFD:
                    self.commands[command] += 1
                    if fd_active:
                        at += 1
                        break
                    else:
                        target = self.word(at + 1)
                        at += 3
                        if target < LIMIT:
                            work.append((target, ee_active, fa_open, fb_open, fc_active, 1, delta))
                elif command == 0xF9:
                    self.commands[command] += 1
                    target = self.word(at + 1)
                    at += 3
                    if target < LIMIT:
                        work.append((target, ee_active, fa_open, fb_open, fc_active, fd_active, delta))
                    break
                elif command == 0xFF:
                    self.commands[command] += 1
                    at += 1
                    break
                else:
                    self.problems.append(f"{kind} at {addr:04X}: unknown command {command:02X} at {at:04X}")
                    break
            if at > first:
                self.claim(first, at, kind)

def spans(program, starts):
    """For the sound coverage (the profile's SOUND_DATA_WALK): {first: (stop, kind)} of what the walk reads, and the
    problems it met. 'starts' ({elements name: {address: where from}}, sound_symbols.txt's tables) gives the shapes,
    each read a byte at a time up to its FF (the modulation's end)"""
    image = game_profile.rom.build_sound(game_profile.rom.load_set(game_profile.ROOT / "rom"))
    code = {byte for address, instruction in program.analysis.instructions.items()
            for byte in range(address, address + instruction.length)}
    walk = Walk(image, code)
    walk.run()
    for address in sorted(starts.get("shape", {})):
        end = address
        while end < LIMIT and image[end] != 0xFF and end not in code:
            end += 1
        if end >= LIMIT or end in code:
            walk.problems.append(f"shape at {address:04X}: no FF before {end:04X}")
            continue
        walk.claim(address, end + 1, "shape")
    return walk.spans, walk.problems


def load_reads(folder):
    reads = defaultdict(set)
    for path in sorted(Path(folder).rglob("sound_rom_reads.txt")):
        for line in path.read_text(encoding="ascii").splitlines():
            if not line.strip() or line.startswith("#"):
                continue
            pc, span = line.split()
            first, last = (int(value, 16) for value in span.split("-"))
            reads[int(pc, 16)].update(range(first, last + 1))
    return reads


def report(walk, image, reads=None):
    kinds = Counter()
    for first, (stop, kind) in walk.spans.items():
        kinds[kind] += stop - first
    lines = ["Sound data walk", "===============", "",
             f"songs: {walk.songs}, effects: {walk.effects}, tracks: {len(walk.tracks)}, "
             f"PCM sound records the effects name: {len(walk.pcm_sounds)}"]
    lines += [f"  {kind:<16} {count:7d} bytes" for kind, count in sorted(kinds.items())]
    lines.append("  commands: " + ", ".join(
        f"{command:02X} {count}" if isinstance(command, int) else f"{command} {count}"
        for command, count in sorted(walk.commands.items(), key=str)))
    if reads is not None:
        walked = set(walk.owner)
        missed = defaultdict(set)
        for pc, places in reads.items():
            missed[pc] |= places - walked
        lines += ["", "bytes the track readers read in the scenarios that no span holds, by reader:"]
        lines += [f"  {pc:04X} {len(places):6d}" + (f"  {min(places):04X}-{max(places):04X}" if places else "")
                  for pc, places in sorted(missed.items())]
    lines += ["", f"problems: {len(walk.problems)}"] + [f"  {problem}" for problem in walk.problems[:40]]
    return lines


def main():
    arguments = sys.argv[1:]
    reads = None
    if "--reads" in arguments:
        position = arguments.index("--reads")
        reads = load_reads(arguments[position + 1])
        del arguments[position:position + 2]
    source = Path(arguments[0]) if arguments else game_profile.ROOT / "rom"
    image = game_profile.rom.build_sound(game_profile.rom.load_set(source))
    from z80 import analysis as z80_analysis
    program = z80_analysis.load_program(image, game_profile.ROOT / "sound_symbols.txt")
    code = {byte for address, instruction in program.analysis.instructions.items()
            for byte in range(address, address + instruction.length)}
    walk = Walk(image, code)
    walk.run()
    lines = report(walk, image, reads)
    out = LISTING
    out.mkdir(parents=True, exist_ok=True)
    (out / "sound_data_walk.txt").write_text("\n".join(lines) + "\n", encoding="ascii")
    print("\n".join(lines[:70]))


if __name__ == "__main__":
    main()
