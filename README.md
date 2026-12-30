# Free The Key for CHGame

Slide the blocks out of the way until the key can leave by the door on the right. There are 40 puzzles, all on a 6 × 6 grid.

This is Press Play On Tape's game for the Arduboy FX and Mini, ported to CHGame. The Arduboy project is kept, unchanged, in [original/](original/). The idea is from [Free the Key](https://poki.com/en/g/free-the-key) by Alex Harrison. The splash screen is Regicide's. Everything is in the program: there is no data file to copy to the SD card.

## Controls

| Button | Playing | Title | Levels |
|---|---|---|---|
| D-pad | Move the cursor. **With A held, slide the block it is on** | UP: colour. DOWN: grey | Choose |
| A | Take hold of a block | Go on | Play |
| B | The menu: undo, reset, levels, sound | | Back |
| START | The menu | Go on | Play |
| SELECT | The menu | | Clear the progress |

Hold START for 3 seconds to go back to the CHGame menu. Progress, best moves, the colours and the sound setting are saved.

## What is different from the Arduboy

The blocks and the cursor move by the original's rules: the host test holds them against its own code.

- **Two puzzles are put right**, each by changing one number. Puzzle 28 could not be solved, so nobody could get past it: a block is one row higher. Puzzle 37 had two blocks in the same place: one of them now lies on its side. They are `FIXES` in [scripts/make_puzzles.py](scripts/make_puzzles.py), if you had something else in mind.
- **The target** is new: the fewest moves the puzzle can be done in, worked out by `make_puzzles.py`. A move is one block moved one square, as it always was. Match it for a star, and gold figures on the levels screen.
- **The best score is kept.** Playing a level again used to replace it, even with a worse one.
- **The key is out** as soon as it reaches the door. The Arduboy sometimes wanted one more move, depending on which half of the key the cursor was on.
- **Undo** goes back 100 moves, not 30.
- **A direction held down repeats.**
- **All 40 levels are on one screen.** SELECT clears them, in place of holding A and B.
- **Colour, sliding, sparks and sound** are new. DOWN on the title brings back the greys, in place of the Arduboy's choice of greys or black and white. The Arduboy project had music files but never played them. These tunes were written for this version, and are in [src/sounds/Sounds.h](src/sounds/Sounds.h).

## Art

Every picture is a PNG in [art/](art/), at the size it is drawn. Edit them with any paint program, then rebuild the image data and the game:

```
python3 scripts/make_art.py
sh scripts/build.sh
```

`make_art.py` writes `src/images/Sprites.h` and `Sprites.cpp`, plus `art/sheet.png` (every picture, 4x) so you can check the result. Don't edit `sheet.png`: it is not read. It needs Pillow (`pip3 install pillow`).

- **Transparency:** magenta (#FF00FF) is see-through. Fully transparent pixels work too.
- **Colours:** 16, in [art/palette/](art/palette/) as `.clr` (the Mac colour picker), `.ase` and `.gpl`. Any other colour becomes the nearest of them. To change the colours themselves, change both `GAME` in [scripts/palette.py](scripts/palette.py) and `Palettes::Game` in [src/utils/Palettes.h](src/utils/Palettes.h), then run `python3 scripts/make_swatches.py`. The greys are `Palettes::Grey`, the same 16 in the same order.
- **The blocks** are 2 pixels smaller than the squares they cover, which are 18.
- **`Backdrop.png`** is a strip of the pattern behind the menus, in two colours. The top of `make_art.py` says how it repeats.
- **Positions** are in `Layout` in [src/utils/Constants.h](src/utils/Constants.h).

Nothing was scaled. The title's words, its big key, the pattern and the padlock are the Arduboy's, pixel for pixel, given colours. The board and the blocks are new, because the Arduboy's squares were 10 pixels.

`scripts/draw_art.py` made the first PNGs. It never overwrites one already in `art/` unless you name it or pass `--force`, so your edits are safe.

## Building

Open `FreeTheKey_CH.ino` in the Arduino IDE with the CHGame board package, then choose board Rev0 or Rev1. Or, without the IDE:

```
sh scripts/build.sh            # both boards; or rev0 / rev1
python3 scripts/make_chgame.py # packs both into build/FreeTheKey_CH.chgame, for the SD card menu
```

It uses about 28 KB of the 50.9 KB of flash and 13.6 KB of the 18.4 KB of RAM. The menu picture, `docs/cart.png`, is the title screen, made by `python3 scripts/make_cart.py` after a host test run.

## Testing on a computer

```
sh scripts/host_test/run.sh
```

An autopilot plays the game through its buttons, with no sound: every screen and menu, and all 40 levels in the fewest moves. It also compares the board with the Arduboy game's own code, on three million random buttons. Pictures of the screens go in `scripts/host_test/shots/`.
