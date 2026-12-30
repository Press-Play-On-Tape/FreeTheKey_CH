"""Free The Key' colours: the one place they are defined for the scripts.

Every colour is exact in RGB444, the 12-bit colour the CHGame screen shows
(each channel a multiple of 17), so a colour picked from the swatches
(art/palette/FreeTheKey.clr) is the colour on the screen.

If you change GAME or SPLASH, change src/utils/Palettes.h to match,
then run:

    python3 scripts/make_art.py         (the pictures)
    python3 scripts/make_swatches.py    (the swatch files)
"""


def c(rgb444):
    return tuple((rgb444 >> s & 15) * 17 for s in (8, 4, 0))


# (name, colour), by palette index. The pictures are drawn in these.
GAME = [
    ("black",       c(0x000)),      #  0
    ("white",       c(0xFFF)),      #  1
    ("night",       c(0x123)),      #  2  the background
    ("dusk",        c(0x235)),      #  3  its keys, the floor
    ("stone",       c(0x457)),      #  4  the temple's walls
    ("stone light", c(0x8AB)),      #  5
    ("wood dark",   c(0x410)),      #  6  outlines
    ("wood shade",  c(0x940)),      #  7
    ("wood",        c(0xC73)),      #  8
    ("wood light",  c(0xFB6)),      #  9
    ("gold shade",  c(0xB60)),      # 10
    ("gold",        c(0xFB0)),      # 11
    ("gold light",  c(0xFE8)),      # 12
    ("red",         c(0xC23)),      # 13  the key's own block
    ("green",       c(0x3D7)),      # 14  the way out
    ("clear",       c(0xF0F)),      # 15  see-through in the pictures. The code draws with it too: see ORANGE
]

# On the screen colour 15 is an orange, which only the code uses (sparks).
ORANGE = c(0xF82)

# The splash screen's own colours (Press Play On Tape's splash, Regicide's),
# loaded while it shows: Palettes::Splash.
SPLASH = [
    ("black",       (0, 0, 0)),
    ("white",       (255, 255, 255)),
    ("blue",        (0, 0, 255)),
    ("light blue",  (37, 155, 255)),
    ("red",         (251, 0, 61)),
    ("orange",      (253, 146, 9)),
    ("yellow",      (255, 255, 10)),
    ("dark green",  (15, 119, 64)),
] + [("", (0, 0, 0))] * 7 + [("clear", (255, 0, 255))]

PAL = [rgb for _, rgb in GAME]
SPLASH_PAL = [rgb for _, rgb in SPLASH]

CLEAR = 15
