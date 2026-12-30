// Free The Key, for CHGame.
//
// Slide the blocks out of the way until the key can leave the temple. The
// original is Press Play On Tape's game for the Arduboy FX and Mini (its files
// are kept in original/).
//
// Every picture is in art/*.png, at the size it is drawn: edit those, then run
// python3 scripts/make_art.py to rebuild src/images/Sprites.*. How it feels is
// in src/utils/Constants.h.

// Arduino finds libraries from the sketch's own includes, so both are named here.
#include <CHGame.h>
#include <CHGfx.h>

#include "src/Game.h"
#include "src/utils/Constants.h"
#include "src/utils/Cookie.h"
#include "src/utils/Palettes.h"

static Game game;

void setup() {

    chgame.boot();
    dbg::begin("FREETHEKEY 1.0");
    gfx_begin(GFX_DIV2, GFX_12BPP);
    pal::init(Palettes::Splash);        // the splash's own colours; the game's come in after it
    pal::setCycling(false);             // 14 and 15 are the game's colours, not FX_A / FX_B
    chgame.setFrameRate(Constants::FrameRate);

    game.setup();

}

void loop() {

    dbg::poll();
    if (!chgame.nextFrame()) return;
    chgame.pollButtons();               // START held for 3 s leaves for the game menu, from here

    pal::tick();
    audio::update();
    cookie.flush();                     // a changed save is written here
    gfx_wait();                         // the last frame has gone: draw this one
    pal::commit();

    game.loop();

    gfx_flushAsync();

}
