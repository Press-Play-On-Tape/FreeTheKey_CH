#!/usr/bin/env python3
"""Drew the first PNGs in art/. It never overwrites one that is there, so your
edits are safe, unless you name it or pass --force:

    python3 scripts/draw_art.py                  (only what is missing)
    python3 scripts/draw_art.py Key Board        (these again)
    python3 scripts/draw_art.py --force          (all of them again)

The title's words, its big key, the keys behind the menus and the padlock are
from the Arduboy game's own pictures (original/images), pixel for pixel, given
colours. The board and the blocks are new, for 18-pixel squares: the Arduboy's
were 10. The splash (Splash_*) is Regicide's and is not drawn here.
"""
import random
import sys
from pathlib import Path

from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
from palette import CLEAR, PAL  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
ART = ROOT / "art"
OLD = ROOT / "original" / "images"

(BLACK, WHITE, NIGHT, DUSK, STONE, STONE_LIGHT, WOOD_DARK, WOOD_SHADE, WOOD, WOOD_LIGHT,
 GOLD_SHADE, GOLD, GOLD_LIGHT, RED, GREEN) = range(15)

CELL = 18


def blank(w, h, c=CLEAR):
    return [[c] * w for _ in range(h)]


def rect(px, x, y, w, h, c):
    for yy in range(y, y + h):
        for xx in range(x, x + w):
            px[yy][xx] = c


def corners(px):
    for y in (0, -1):
        for x in (0, -1):
            px[y][x] = CLEAR


def paste(px, rows, x, y, colours):
    for yy, row in enumerate(rows):
        for xx, ch in enumerate(row):
            if ch in colours:
                px[y + yy][x + xx] = colours[ch]


def slab(w, h, edge, light, fill, shade):
    px = blank(w, h, edge)
    rect(px, 1, 1, w - 2, h - 2, fill)
    rect(px, 1, h - 3, w - 2, 2, shade)
    rect(px, w - 2, 1, 1, h - 2, shade)
    rect(px, 1, 1, w - 2, 1, light)
    rect(px, 1, 1, 1, h - 3, light)
    corners(px)
    return px


def wood(cells, upright, seed):
    """A plank, its grain along its length, with a nail at each end."""
    rng = random.Random(seed)
    long, wide = cells * CELL - 2, CELL - 2
    w, h = (wide, long) if upright else (long, wide)
    px = slab(w, h, WOOD_DARK, WOOD_LIGHT, WOOD, WOOD_SHADE)
    for lane in (4, 7, 10):
        at = rng.randint(7, 10)
        while at < long - 9:
            n = min(rng.randint(5, 13), long - 9 - at)
            for i in range(at, at + n):
                x, y = (lane, i) if upright else (i, lane)
                px[y][x] = WOOD_SHADE
            at += n + rng.randint(2, 5)
    for end in (4, long - 6):
        x, y = (7, end) if upright else (end, 7)
        rect(px, x, y, 2, 2, WOOD_DARK)
        px[y][x] = WOOD_LIGHT
    return px


KEY = [
    "..####......................",
    ".######.....................",
    "###..###....................",
    "##....####################..",
    "##....#####################.",
    "###..###.........##..##.##..",
    ".######..........##..##.##..",
    "..####...........##.....##..",
]


def key_block():
    px = slab(2 * CELL - 2, CELL - 2, WOOD_DARK, STONE_LIGHT, RED, WOOD_SHADE)
    rect(px, 1, 1, 2 * CELL - 4, 1, GOLD)               # a gold rim
    rect(px, 1, 1, 1, CELL - 5, GOLD)
    paste(px, KEY, 3, 5, {"#": WOOD_DARK})
    paste(px, KEY, 3, 4, {"#": GOLD})
    for x in range(3, 31):                              # light along the tops
        for y in range(4, 12):
            if px[y][x] == GOLD and px[y - 1][x] in (RED, GOLD) and KEY[max(0, y - 5)][x - 3] != "#":
                px[y][x] = GOLD_LIGHT
    return px


def board():
    """The temple's floor and walls: 128 x 115, drawn from y 13. The squares start 4 in and 3 down."""
    px = blank(128, 115, NIGHT)
    W = 116
    rect(px, 0, 0, W, 115, STONE)
    # Bricks.
    for x in range(0, W):
        px[0][x] = STONE_LIGHT
        px[111][x] = NIGHT
        px[114][x] = NIGHT
    for y in range(115):
        px[y][0] = STONE_LIGHT
        px[y][W - 1] = NIGHT
    for i in range(0, W, 12):
        rect(px, i, 1, 1, 2, NIGHT)
        rect(px, min(W - 1, i + 6), 112, 1, 2, NIGHT)
    for i in range(3, 112, 12):
        rect(px, 1, i, 3, 1, NIGHT)
        rect(px, 112, i, 3, 1, NIGHT)

    def slabs(x, y):
        rect(px, x, y, CELL, CELL, DUSK)
        rect(px, x, y, CELL, 1, NIGHT)
        rect(px, x, y, 1, CELL, NIGHT)
        px[y + 1][x + 1] = px[y + 1][x + 2] = px[y + 2][x + 1] = STONE

    for y in range(6):
        for x in range(6):
            slabs(4 + x * CELL, 3 + y * CELL)
    # The way out, on the third row.
    top = 3 + 2 * CELL
    rect(px, 112, top, 16, CELL, DUSK)
    rect(px, 112, top, 16, 1, NIGHT)
    rect(px, 112, top - 4, 16, 4, STONE)
    rect(px, 112, top - 4, 16, 1, STONE_LIGHT)
    rect(px, 112, top + CELL, 16, 4, STONE)
    rect(px, 112, top + CELL, 16, 1, NIGHT)
    rect(px, 112, top + CELL + 3, 16, 1, NIGHT)
    for x, y in ((112, 20), (112, 90)):                 # a torch-lit gem in the wall
        rect(px, x, y, 3, 3, GOLD_SHADE)
        px[y + 1][x + 1] = GOLD_LIGHT
    return px


def words(file, tops):
    """The title's words: white letters, black round them. Each letter's rows go from light to dark."""
    im = Image.open(OLD / "Titles" / file).convert("RGBA")
    px = blank(im.width, im.height)
    for y in range(im.height):
        for x in range(im.width):
            r, g, b, a = im.getpixel((x, y))
            if a < 128 or (r, g, b) == (252, 111, 207):
                continue
            px[y][x] = BLACK if r < 128 else tops[min(len(tops) - 1, max(0, y - 2) * len(tops) // 14)]
    return px


def big_key():
    im = Image.open(OLD / "Titles" / "FreeTheKey.png").convert("L").crop((58, 31, 128, 64))
    px = blank(im.width + 2, im.height + 2)
    solid = [[im.getpixel((x, y)) > 100 for x in range(im.width)] for y in range(im.height)]
    solid[0] = [False] * im.width                       # the foot of the row above

    def at(x, y):
        return 0 <= x < im.width and 0 <= y < im.height and solid[y][x]

    for y in range(-1, im.height + 1):
        for x in range(-1, im.width + 1):
            if at(x, y):
                c = GOLD
                if im.getpixel((x, y)) > 200 or not at(x, y - 1):
                    c = GOLD_LIGHT
                elif not at(x, y + 1) or not at(x, y + 2) or not at(x + 1, y):
                    c = GOLD_SHADE
            elif any(at(x + i, y + j) for i in (-1, 0, 1) for j in (-1, 0, 1)):
                c = BLACK
            else:
                continue
            px[y + 1][x + 1] = c
    return px


def backdrop():
    """24 rows of the title's pattern, wide enough to go down the whole screen: see make_art.py."""
    im = Image.open(OLD / "Titles" / "Background.png").convert("RGBA")

    # The original is a slanting band: the pattern starts 92 along (x + y). It is
    # the same again 24 left and 24 down, so any point of it can be found from
    # another; and very nearly the same 112 right and 34 down, for the last few.

    def lit(x, y):
        while True:
            for k in range(-12, 13):
                xx, yy = x + 24 * k, y - 24 * k
                if 0 <= xx < im.width and 0 <= yy < im.height:
                    r, _, _, a = im.getpixel((xx, yy))
                    return a >= 128 and r >= 128
            x, y = x - 112, y - 34

    return [[DUSK if lit(x + 92, y) else NIGHT for x in range(288)] for y in range(24)]


def cell(kind):
    if kind == "Done":
        px = slab(14, 14, WOOD_DARK, WOOD_LIGHT, WOOD, WOOD_SHADE)
    elif kind == "Open":
        px = slab(14, 14, WOOD_DARK, GOLD_LIGHT, RED, WOOD_SHADE)
    else:
        px = slab(14, 14, BLACK, STONE, DUSK, NIGHT)
        im = Image.open(OLD / "Levels.png").convert("L")        # the padlock: the last tile of the first set
        for y in range(2, 11):
            for x in range(3, 10):
                if im.getpixel((16 + x, 64 + y)) > 128:
                    px[y][x] = STONE
    return px


SMALL = {
    "Star": (["....#....", "...###...", "...###...", "#########", ".#######.", "..#####..", "..#####..", ".###.###.", ".#.....#."], GOLD),
    "Arrow": (["#...", "##..", "###.", "####", "###.", "##..", "#..."], WHITE),
    "Exit": (["#....", ".#...", "..#..", "...#.", "....#", "...#.", "..#..", ".#...", "#...."], GREEN),
}


def small(name):
    rows, c = SMALL[name]
    inner = {"#": c}
    px = blank(len(rows[0]) + 2, len(rows) + 2)
    for j in (0, 1, 2):
        for i in (0, 1, 2):
            paste(px, rows, i, j, {"#": BLACK})
    paste(px, rows, 1, 1, inner)
    return px


def cursor():
    """The corners of an empty square. The game changes white to other colours."""
    px = blank(CELL, CELL)
    for y in range(1, 17):
        for x in range(1, 17):
            if (x in (1, 2, 15, 16) or y in (1, 2, 15, 16)) and not (6 <= x <= 11 or 6 <= y <= 11):
                px[y][x] = WHITE
    return px


PICTURES = {
    "Title_Free": lambda: words("Free.png", [WHITE, WOOD_LIGHT, WOOD_LIGHT, WOOD]),
    "Title_The": lambda: words("The.png", [WHITE, WOOD_LIGHT, WOOD_LIGHT, WOOD]),
    "Title_Key": lambda: words("Key.png", [GOLD_LIGHT, GOLD, GOLD, GOLD_SHADE]),
    "Title_BigKey": big_key,
    "Backdrop": backdrop,
    "Board": board,
    "Key": key_block,
    "Block_12": lambda: wood(2, True, 3),
    "Block_13": lambda: wood(3, True, 5),
    "Block_21": lambda: wood(2, False, 7),
    "Block_31": lambda: wood(3, False, 9),
    "Cursor": cursor,
    "Cell_Done": lambda: cell("Done"),
    "Cell_Open": lambda: cell("Open"),
    "Cell_Locked": lambda: cell("Locked"),
    "Star": lambda: small("Star"),
    "Arrow": lambda: small("Arrow"),
    "Exit": lambda: small("Exit"),
}


def main():
    names = [a for a in sys.argv[1:] if not a.startswith("-")]
    wrong = [n for n in names if n not in PICTURES]
    if wrong:
        sys.exit("not drawn here: " + ", ".join(wrong))
    ART.mkdir(exist_ok=True)
    for name, draw in PICTURES.items():
        path = ART / f"{name}.png"
        if path.exists() and name not in names and "--force" not in sys.argv:
            continue
        px = draw()
        im = Image.new("P", (len(px[0]), len(px)))
        im.putpalette([v for rgb in PAL for v in rgb])
        im.putdata([c for row in px for c in row])
        im.save(path)
        print(f"art/{name}.png  {im.width} x {im.height}")


if __name__ == "__main__":
    main()
