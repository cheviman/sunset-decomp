"""
Name:        graphics_assets.py
Description: Sunset Riders' tiles and sprite cells as PNG sheets, by the region the K052109 and K053245 play them from,
             and back byte for byte
Version:     0.1.0
Created:     27-11-2026
Modified:    27-11-2026
Author:      Sebastian Toyos

Usage: python tools/graphics_assets.py [rom folder or .zip] [--out FOLDER] [--check]
Writes assets/tiles and assets/sprites (the PNG sheets: tools/core/konami/graphics.py says how); --check gives the
regions back from them and compares them with the ROM set's (the tiles' 064e12.16k and 064e11.12k, 1 MB, and the
sprites' 064e09.7l and 064e07.3l, 2 MB, each a word of each chip in turn: tools/ssriders_rom.py).

A sheet is 256 x 256 pixels: 1024 tiles (32 across, 8 pixels each) or 256 cells (16 across, 16 pixels each), in the
region's order. The files are tiles_00.png ... tiles_31.png and sprites_00.png ... sprites_63.png. They are 4-bit
indexed PNGs with a grey palette of 16: the palettes and what each tile and cell is for (the subjects) come when the
game's video reference exists; until then the sheets are the ROM's order.
"""
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path[:0] = [str(TOOLS / "core"), str(TOOLS)]
import game_profile  # noqa: E402  (the game's: its root, its ROM set)
import asset_formats  # noqa: E402  (the core's: the PNG sheets as bytes and back)
from konami import graphics  # noqa: E402  (the core's: the tiles and cells as bytes and back)

ROOT = game_profile.ROOT
OUT = ROOT / "assets"
PALETTE = [(17 * pen,) * 3 for pen in range(16)]
TILE_SIZE = 8
TILE_COLUMNS = 32
CELL_SIZE = 16
CELL_COLUMNS = 16


def write_sheets(region, folder, prefix, size, columns, count, pens_fn):
    """The sheets of 'region' of 'count' entries of 'size' pixels, written to 'folder' as 'prefix'_NN.png"""
    folder.mkdir(parents=True, exist_ok=True)
    cells_per_sheet = (256 // size) ** 2
    for sheet in range(count):
        cells = [pens_fn(region, sheet * cells_per_sheet + i) for i in range(cells_per_sheet)]
        rows = graphics.sheet_rows(cells, size, columns)
        asset_formats.write_png_indexed(folder / f"{prefix}_{sheet:02d}.png", rows, PALETTE, 4)


def read_sheets(folder, prefix, size, columns, count, bytes_fn):
    """The bytes of 'count' entries of 'size' pixels, read back from 'folder' as 'prefix'_NN.png"""
    cells_per_sheet = (256 // size) ** 2
    out = bytearray()
    for sheet in range(count):
        path = folder / f"{prefix}_{sheet:02d}.png"
        if not path.exists():
            raise SystemExit(f"{path}: missing")
        rows, _ = asset_formats.read_png_indexed(path)
        cells = graphics.sheet_cells(rows, size, columns, cells_per_sheet)
        for cell in cells:
            out += bytes_fn(cell)
    return bytes(out)


def main():
    arguments = sys.argv[1:]
    check = "--check" in arguments
    if check:
        arguments.remove("--check")
    out = OUT
    if "--out" in arguments:
        position = arguments.index("--out")
        out = Path(arguments[position + 1])
        del arguments[position:position + 2]
    source = Path(arguments[0]) if arguments else ROOT / "rom"
    sets = game_profile.rom.load_set(source)
    tiles = game_profile.rom.build_tiles(sets)
    sprites = game_profile.rom.build_sprites(sets)
    tile_sheets = len(tiles) // (graphics.TILE_BYTES * (256 // TILE_SIZE) ** 2)
    sprite_sheets = len(sprites) // (graphics.CELL_BYTES * (256 // CELL_SIZE) ** 2)
    if check:
        rebuilt_tiles = read_sheets(out / "tiles", "tiles", TILE_SIZE, TILE_COLUMNS, tile_sheets, graphics.tile_bytes)
        rebuilt_sprites = read_sheets(out / "sprites", "sprites", CELL_SIZE, CELL_COLUMNS, sprite_sheets,
                                      graphics.cell_bytes)
        differ = []
        for what, original, rebuilt in (("tiles", tiles, rebuilt_tiles), ("sprites", sprites, rebuilt_sprites)):
            if rebuilt != original:
                differ.append((what, [place for place in range(len(original)) if rebuilt[place] != original[place]]))
        for what, places in differ:
            print(f"the {what}: {len(places)} bytes differ from the ROM set's, the first at {places[0]:06X}")
        if differ:
            return 1
        print(f"the tiles and the sprites ({out}): the same as the ROM set's, byte for byte")
        return 0
    write_sheets(tiles, out / "tiles", "tiles", TILE_SIZE, TILE_COLUMNS, tile_sheets, graphics.tile_pens)
    write_sheets(sprites, out / "sprites", "sprites", CELL_SIZE, CELL_COLUMNS, sprite_sheets, graphics.cell_pens)
    print(f"{out}: {tile_sheets} tile sheets, {sprite_sheets} sprite sheets")
    return 0


if __name__ == "__main__":
    sys.exit(main())