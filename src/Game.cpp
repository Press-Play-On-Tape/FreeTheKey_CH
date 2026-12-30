#include "Game.h"

#include <CHGame.h>
#include "entities/Particles.h"
#include "images/Sprites.h"
#include "sounds/Sound.h"
#include "utils/Cookie.h"
#include "utils/Palettes.h"

static constexpr uint8_t Wipe_Ticks = 12;       // each way

void Game::setup() {

    cookie.load();
    Sound::begin(cookie.sound);
    this->level = cookie.nextLevel();
    this->wipe = 0;
    this->setState(GameState::Splash);

}


void Game::loop() {

    if (this->ticks < 0xFFFF) this->ticks++;

    if (this->state != GameState::Splash) Particles::update();

    gfx_resetClip();

    switch (this->state) {

        case GameState::Splash:             this->splash();         break;
        case GameState::Title:              this->title();          break;
        case GameState::Levels:             this->levels();         break;
        case GameState::Clear:              this->clear();          break;
        case GameState::Play:               this->play();           break;
        case GameState::Menu:               this->menu();           break;
        case GameState::Won:                this->won();            break;

    }

    if (this->wipe) {
        this->drawWipe();
        if (--this->wipe == Wipe_Ticks) this->enter(this->wipeState);
    }

}


void Game::wipeTo(GameState state) {

    if (this->wipe > Wipe_Ticks) return;
    this->wipeState = state;
    this->wipe = Wipe_Ticks * 2;

}

// The curtain is closed: what is behind it changes.
void Game::enter(GameState state) {

    Particles::clear();
    this->setState(state);

    if (state == GameState::Title) Sound::title();
    if (state == GameState::Play) this->start();

}

// Diamonds that grow until they meet, from the top left corner down, and then shrink the same way.
void Game::drawWipe() {

    constexpr int Cell = 16;
    const bool closing = this->wipe > Wipe_Ticks;
    const int at = closing ? Wipe_Ticks * 2 - this->wipe : Wipe_Ticks - this->wipe;         // 0 .. Wipe_Ticks - 1

    for (int cy = 0; cy < GFX_H / Cell; cy++) {
        for (int cx = 0; cx < GFX_W / Cell; cx++) {

            int reach = (at + 1) * 30 / Wipe_Ticks - (cx + cy);
            reach = reach < 0 ? 0 : reach > Cell ? Cell : reach;
            if (!closing) reach = Cell - reach;
            if (!reach) continue;

            for (int y = 0; y < Cell; y++) {
                const int off = y < Cell / 2 ? Cell / 2 - 1 - y : y - Cell / 2;
                const int half = min(reach - off, Cell / 2);
                if (half > 0) gfx_hline(cx * Cell + Cell / 2 - half, cy * Cell + y, half * 2, Colour::Black);
            }

        }
    }

}


bool pressedAny(uint8_t buttons) { return chgame.justPressed(buttons); }


void drawCentred(int y, const char *words, uint8_t colour, uint8_t size) {

    if (size == 1) text35s((GFX_W - text35Width(words)) / 2, y, words, colour);
    else text35x2s((GFX_W - text35x2Width(words)) / 2, y, words, colour);

}

void drawNumber(int x, int y, uint16_t number, uint8_t figures, uint8_t colour, uint8_t size) {

    char words[4] = {};
    for (uint8_t i = figures; i--; number /= 10) words[i] = '0' + number % 10;
    if (size == 1) text35s(x, y, words, colour);
    else text35x2s(x, y, words, colour);

}

void drawPanel(int y, int w, int h, uint8_t edge) {

    const int x = (GFX_W - w) / 2;
    fillRound(x, y, w, h, 4, Colour::Black);
    fillRound(x + 1, y + 1, w - 2, h - 2, 4, Colour::Night);
    roundRect(x + 1, y + 1, w - 2, h - 2, 4, edge);

}


// The title's pattern of keys. It is the same again 24 pixels down and 24 to the
// left, so 24 rows of it are enough to fill the screen, and to drift for ever
// (up and to the right). The picture's column 24 is the screen's first.
void drawBackdrop(uint16_t ticks) {

    // Four pixels of the pattern, as four of the screen's.

    static uint16_t four[16];
    if (!four[0]) for (uint8_t i = 0; i < 16; i++) for (uint8_t bit = 0; bit < 4; bit++) four[i] |= (i >> bit & 1 ? Colour::Dusk : Colour::Night) << (bit * 4);

    const uint8_t drift = ticks / 4 % 24;
    uint16_t *to = reinterpret_cast<uint16_t *>(gfx_fb);

    for (uint8_t y = 0; y < GFX_H; y++) {

        const uint8_t down = y + drift;
        const uint16_t left = 24 + down / 24 * 24 - drift;
        const uint8_t *from = Images::Backdrop + down % 24 * 36 + left / 8;
        const uint8_t shift = left % 8;

        for (uint8_t i = 0; i < GFX_W / 8; i++, from++) {
            const uint8_t bits = shift ? from[0] >> shift | from[1] << (8 - shift) : from[0];
            *to++ = four[bits & 15];
            *to++ = four[bits >> 4];
        }

    }

}
