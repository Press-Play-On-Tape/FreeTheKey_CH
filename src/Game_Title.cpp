#include "Game.h"

#include <CHGame.h>
#include "entities/Particles.h"
#include "images/Sprites.h"
#include "sounds/Sound.h"
#include "utils/Cookie.h"
#include "utils/Palettes.h"

static void loadPalette() {

    pal::init(cookie.grey ? Palettes::Grey : Palettes::Game);
    pal::setCycling(false);

}

// ----------------------------------------------------------------------------
//  The Press Play On Tape splash: Regicide's pictures (art/Splash_*.png),
//  animation and palette (Palettes::Splash, loaded in setup()). The game's
//  palette comes in when it is left.
//
void Game::splash() {

    constexpr int16_t CentreY = 32;
    constexpr uint8_t Step = 16;                            // ticks of each of its four steps: 0.4 seconds, as in Regicide

    gfx_clear(0);
    sprite4(Images::Splash_PPOT, 32, CentreY + 17);

    const uint8_t step = (this->ticks / Step) % 4;

    if (step < 2) sprite4(Images::Splash_Arrow, 91, CentreY + 25);

    // The tape's reels turn: the dot goes round, the spindle comes and goes.

    if (step > 0) gfx_pixel(52, CentreY + 29 + step, Palettes::SplashColour::White);
    if (step == 1 || step == 3) sprite4(Images::Splash_Spindle, 45, CentreY + 28);

    if (this->ticks > 20 && pressedAny(A_BUTTON | B_BUTTON | START_BUTTON | SELECT_BUTTON)) {

        for (uint16_t n = micros() & 0x0FFF; n; n--) fx::rnd();         // so that no two games are alike
        gfx_clear(0);                                       // nothing of it is seen in the game's colours
        loadPalette();
        this->wipeTo(GameState::Title);
        this->wipe = 13;                                    // the curtain is already closed: just open it

    }

}

// ----------------------------------------------------------------------------
//  The three words slide in from the sides, as on the Arduboy, and out again.
//
void Game::title() {

    // How far a word is from its place: the Arduboy's own steps.

    static const uint8_t Away[] = { 150, 137, 126, 115, 105, 95, 86, 77, 69, 61, 54, 47, 41, 35, 30, 25, 21, 17, 13, 10, 7, 5, 3, 2, 1, 1, 0 };
    constexpr uint8_t Steps = sizeof(Away), From = 10;

    int away = this->ticks < From ? Away[0] : this->ticks < From + Steps ? Away[this->ticks - From] : 0;
    if (this->wipe > 12) away = Away[max(0, Steps - 1 - (24 - this->wipe) * 2)];        // leaving
    const bool still = this->ticks > From + Steps;

    drawBackdrop(this->ticks);

    sprite4(Images::Title_Free, 26 - away, 9);
    sprite4(Images::Title_The, 36 + away, 30);
    sprite4(Images::Title_Key, 36 - away, 51);

    const int bob = still ? (fx::isin(this->ticks * 3) * 2) >> 8 : 0;
    sprite4(Images::Title_BigKey, (GFX_W - Images::Title_BigKey_Width) / 2 + away, 78 + bob);

    if (still && this->ticks % 23 == 0) Particles::glint(30 + fx::rndRange(0, 64), 84 + bob + fx::rndRange(0, 8));
    Particles::draw();

    if (still && this->ticks % 40 < 28) drawCentred(118, this->ticks / 200 % 2 ? (cookie.grey ? "UP: COLOUR" : "DOWN: GREY") : "PRESS A", Colour::White);

    if (this->wipe) return;

    const bool grey = pressedAny(DOWN_BUTTON) ? true : pressedAny(UP_BUTTON) ? false : cookie.grey;

    if (grey != cookie.grey) {
        cookie.grey = grey;
        cookie.save();
        loadPalette();
        Sound::play(Sound::Effect::Menu);
    }

    if (pressedAny(A_BUTTON | START_BUTTON)) {
        Sound::stop();
        Sound::play(Sound::Effect::Choose);
        this->wipeTo(GameState::Levels);
    }

}

// ----------------------------------------------------------------------------
//  The levels: a tile each.
//
void Game::drawLevels() {

    drawBackdrop(this->ticks);

    fillRound(2, 2, 124, 14, 3, Colour::Black);
    text35x2s(8, 4, "LEVELS", Colour::Gold);
    drawNumber(98, 7, cookie.completed(), 2, Colour::White, 1);
    text35s(106, 7, "/40", Colour::StoneLight);

    for (uint8_t i = 0; i < Constants::Level_Count; i++) {

        const uint8_t across = i % Layout::Cells_Across, down = i / Layout::Cells_Across;
        const int x = Layout::Cells_X + across * Layout::Cells_Step_X;

        // They pop up in turn.

        const int since = this->ticks - 6 - (across + down) * 2;
        if (since <= 0 && this->state == GameState::Levels) continue;
        const int y = Layout::Cells_Y + down * Layout::Cells_Step_Y + (this->state == GameState::Levels && since < 8 ? 8 - since : 0);

        const PuzzleStatus status = cookie.status[i];
        sprite4(status == PuzzleStatus::Complete ? Images::Cell_Done : status == PuzzleStatus::InProgress ? Images::Cell_Open : Images::Cell_Locked, x, y);

        // In gold, if it was done in the fewest moves there are.

        if (status != PuzzleStatus::Locked) {
            const bool perfect = status == PuzzleStatus::Complete && cookie.best[i] <= Board::target(i);
            drawNumber(x + 3, y + 4, i + 1, 2, perfect ? Colour::GoldLight : Colour::White, 1);
        }

    }

    const uint8_t across = this->level % Layout::Cells_Across, down = this->level / Layout::Cells_Across;
    const uint8_t edge = this->ticks & 8 ? Colour::White : Colour::Gold;
    roundRect(Layout::Cells_X + across * Layout::Cells_Step_X - 1, Layout::Cells_Y + down * Layout::Cells_Step_Y - 1, 16, 16, 2, edge);

    // The chosen one.

    drawPanel(100, 124, 27, Colour::Stone);
    text35s(8, 105, "LEVEL", Colour::StoneLight);
    drawNumber(8, 113, this->level + 1, 2, Colour::White, 2);
    text35s(94, 105, "TARGET", Colour::StoneLight);
    drawNumber(98, 113, Board::target(this->level), 2, Colour::Gold, 2);

    if (cookie.status[this->level] == PuzzleStatus::Complete) {
        text35s(44, 105, "BEST", Colour::StoneLight);
        drawNumber(40, 113, cookie.best[this->level], 3, Colour::White, 2);
        if (cookie.best[this->level] <= Board::target(this->level)) sprite4(Images::Star, 70, 109 + ((fx::isin(this->ticks * 6) * 2) >> 8));
    }
    else text35x2s(38, 110, "READY!", Colour::Gold);

}


void Game::levels() {

    this->drawLevels();

    if (this->wipe) return;

    const uint8_t across = this->level % Layout::Cells_Across;
    int to = this->level;

    if (chgame.repeat(LEFT_BUTTON, 12) && across > 0)                                   to--;
    else if (chgame.repeat(RIGHT_BUTTON, 12) && across < Layout::Cells_Across - 1)      to++;
    else if (chgame.repeat(UP_BUTTON, 12))                                              to -= Layout::Cells_Across;
    else if (chgame.repeat(DOWN_BUTTON, 12))                                            to += Layout::Cells_Across;

    if (to != this->level && to >= 0 && to < Constants::Level_Count) {

        if (cookie.status[to] == PuzzleStatus::Locked) Sound::play(Sound::Effect::No);
        else {
            this->level = to;
            Sound::play(Sound::Effect::Move);
        }

    }

    if (pressedAny(A_BUTTON | START_BUTTON)) {

        Sound::start();
        this->wipeTo(GameState::Play);

    }
    else if (pressedAny(B_BUTTON)) {

        Sound::play(Sound::Effect::Menu);
        this->wipeTo(GameState::Title);

    }
    else if (pressedAny(SELECT_BUTTON)) {

        Sound::play(Sound::Effect::Menu);
        this->setState(GameState::Clear);

    }

}

// ----------------------------------------------------------------------------
//  Clear the progress?
//
void Game::clear() {

    this->drawLevels();

    const int open = min((int)this->ticks * 4, 23);
    drawPanel(60 - open, 108, open * 2, Colour::Red);
    if (open < 23) return;

    drawCentred(43, "CLEAR", Colour::White, 2);
    drawCentred(56, "PROGRESS?", Colour::White, 2);
    text35s(28, 73, "A: YES", Colour::Gold);
    text35s(78, 73, "B: NO", Colour::Green);

    if (pressedAny(A_BUTTON)) {

        cookie.clear();
        cookie.save();
        this->level = 0;
        Sound::play(Sound::Effect::Clear);
        this->setState(GameState::Levels);

    }
    else if (pressedAny(B_BUTTON | SELECT_BUTTON)) {

        Sound::play(Sound::Effect::Menu);
        this->setState(GameState::Levels);
        this->ticks = 60;                               // they are there already

    }

}
