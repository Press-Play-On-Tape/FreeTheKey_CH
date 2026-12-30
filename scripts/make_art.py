#!/usr/bin/env python3
"""Builds src/images/Sprites.h and Sprites.cpp, Free The Key' art on CHGame.

    python3 scripts/make_art.py            (from anywhere)

Every picture is a PNG in art/, named as the game names it (art/Title.png is
Images::Title), drawn at the size it appears on the screen. Edit them freely
and run this again.

- Colours: a PNG may be indexed in the game's palette (PAL in
  scripts/palette.py; index 15 = clear) or RGB(A). RGB(A) colours go to the
  nearest palette colour (after undoing the colour profile some Mac editors
  save with, which shifts them), and see-through pixels, or magenta
  (255, 0, 255), to clear.
- The splash (art/Splash_*.png) is in the splash's own palette (SPLASH_PAL).
- art/Backdrop.png drifts behind the menus. It is two colours, 288 x 24: 24 rows
  of a pattern whose next 24 rows are the same ones moved 24 pixels left, and so
  on down the screen. So pixels 24 to the right of each other, at the bottom of
  one row and the top of the next, must carry on from each other.

art/sheet.png is a preview of every picture, 4x. It is not read.

Each picture is in CHGame's span4 format (gfx_sprite4: w, h, then each row's
runs, colour 15 = clear). The backdrop is a bit to a pixel.
"""

import re
import sys
from pathlib import Path

from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
from palette import CLEAR, ORANGE, PAL, SPLASH_PAL  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
ART = ROOT / "art"
OUT = ROOT / "src" / "images"
SHEET = "sheet.png"
NIGHT, DUSK = 2, 3


def palette_of(name):
    return SPLASH_PAL if name.startswith("Splash_") else PAL


def to_srgb(im):
    """RGBA, in sRGB: some editors save a PNG in a colour profile of their own
    (Preview's "Generic RGB"), which shifts every colour a little."""
    icc = im.info.get("icc_profile")
    rgba = im.convert("RGBA")
    if not icc:
        return rgba
    import io
    from PIL import ImageCms
    try:
        src = ImageCms.ImageCmsProfile(io.BytesIO(icc))
        rgb = ImageCms.profileToProfile(rgba.convert("RGB"), src, ImageCms.createProfile("sRGB"), outputMode="RGB")
    except Exception:
        return rgba
    rgb.putalpha(rgba.getchannel("A"))
    return rgb


def nearest(p, pal, among=range(16)):
    return min(among, key=lambda i: sum((a - b) ** 2 for a, b in zip(p[:3], pal[i])))


def load_png(path, pal):
    im = Image.open(path)
    if im.mode == "P" and "transparency" not in im.info:
        p = im.getpalette() or []
        if len(p) >= 45 and [tuple(p[i * 3:i * 3 + 3]) for i in range(15)] == pal[:15]:
            return [[im.getpixel((x, y)) & 15 for x in range(im.width)] for y in range(im.height)]
    im = to_srgb(im)
    cache = {}

    def colour(p):
        if p not in cache:
            # The nearest of all 16, so a near-magenta (an editor's colour management
            # can turn #FF00FF into #FB00FF) is still clear.
            cache[p] = CLEAR if p[3] < 128 else nearest(p, pal)
        return cache[p]
    return [[colour(im.getpixel((x, y))) for x in range(im.width)] for y in range(im.height)]


def span4(pixels):
    """w, h, then per row: the number of runs, then each run as (length - 1) << 4 | colour."""
    h = len(pixels)
    w = len(pixels[0]) if h else 0
    out = [w, h]
    for row in pixels:
        row = list(row)
        while row and row[-1] == CLEAR:
            row.pop()
        runs = []
        i = 0
        while i < len(row):
            c = row[i]
            n = 1
            while i + n < len(row) and row[i + n] == c and n < 16:
                n += 1
            runs.append(((n - 1) << 4) | c)
            i += n
        out.append(len(runs))
        out += runs
    return out


def c_bytes(data, per_line=24):
    return "\n".join("    " + ", ".join(f"0x{b:02x}" for b in data[i:i + per_line]) + ","
                     for i in range(0, len(data), per_line))


def check_palettes():
    """palette.py's colours must be the game's own, Palettes:: in src/utils/Palettes.h."""
    src = (ROOT / "src" / "utils" / "Palettes.h").read_text()

    def body(name):
        found = re.search(r"\b" + name + r"\[[^=]*=\s*\{(.*?)\};", src, re.S).group(1)
        return [int(v, 16) for v in re.findall(r"0x([0-9A-Fa-f]{3})\b", re.sub(r"//[^\n]*", "", found))]

    def rgb444(pal):
        return [((r * 15 + 127) // 255) << 8 | ((g * 15 + 127) // 255) << 4 | ((b * 15 + 127) // 255) for r, g, b in pal]

    for name, want in (("Game", rgb444(PAL[:15] + [ORANGE])), ("Splash", rgb444(SPLASH_PAL))):
        game = body(name)
        if game != want:
            sys.exit(f"Palettes::{name} in src/utils/Palettes.h is not scripts/palette.py's: change them together\n"
                     f"  Palettes.h: {' '.join(f'{v:03X}' for v in game)}\n  palette.py: {' '.join(f'{v:03X}' for v in want)}")


def main():
    check_palettes()
    pngs = sorted(p for p in ART.glob("*.png") if p.name != SHEET)
    skipped = [p.name for p in pngs if not p.stem.isidentifier()]
    if skipped:
        print("skipped (not a C name): " + ", ".join(skipped))
    pngs = [p for p in pngs if p.stem.isidentifier()]

    note = "// Generated by scripts/make_art.py from art/*.png: do not edit."
    h = [note, "", "#pragma once", "", "#include <stdint.h>", "", "namespace Images {", ""]
    cpp = [note, "", '#include "Sprites.h"', "", "namespace Images {", ""]
    total = 0
    shown = []
    for p in pngs:
        name, pal = p.stem, palette_of(p.stem)
        px = load_png(p, pal)
        w, hh = len(px[0]), len(px)
        shown.append((px, pal))
        if name == "Backdrop":
            if (w, hh) != (288, 24) or any(c not in (NIGHT, DUSK) for row in px for c in row):
                sys.exit(f"art/{p.name} must stay 288 x 24, in only the night and dusk colours")
            data = [sum((row[x + i] == DUSK) << i for i in range(8)) for row in px for x in range(0, w, 8)]
            h.append(f"    extern const uint8_t Backdrop[{len(data)}];          // 24 rows of 36 bytes: a bit to a pixel, the left one lowest")
            cpp.append(f"const uint8_t Backdrop[{len(data)}] = {{\n{c_bytes(data, 36)}\n}};\n")
        else:
            data = span4(px)
            h.append(f"    extern const uint8_t {name}[];")
            h.append(f"    constexpr uint8_t {name}_Width = {w}, {name}_Height = {hh};")
            cpp.append(f"const uint8_t {name}[] = {{\n{c_bytes(data)}\n}};\n")
        total += len(data)
    h += ["", "}", ""]
    cpp += ["}", ""]

    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / "Sprites.h").write_text("\n".join(h))
    (OUT / "Sprites.cpp").write_text("\n".join(cpp))

    # A sheet of every picture, 4x, on navy, to look at.
    x = y = rowh = 0
    W = 300
    place = []
    for px, pal in shown:
        w, hh = len(px[0]), len(px)
        if x + w > W:
            x, y, rowh = 0, y + rowh + 3, 0
        place.append((px, pal, x, y))
        x += w + 3
        rowh = max(rowh, hh)
    sheet = Image.new("RGB", (W, y + rowh), (40, 40, 90))
    for px, pal, ox, oy in place:
        for yy, row in enumerate(px):
            for xx, c in enumerate(row):
                if c != CLEAR:
                    sheet.putpixel((ox + xx, oy + yy), pal[c])
    sheet.resize((sheet.width * 4, sheet.height * 4), Image.NEAREST).save(ART / SHEET)
    print(f"{len(pngs)} pictures, {total} bytes. Preview: {(ART / SHEET).relative_to(ROOT)}")


if __name__ == "__main__":
    main()
