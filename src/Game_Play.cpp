#include "Game.h"

#include <CHGame.h>
#include "entities/Particles.h"
#include "images/Sprites.h"
#include "sounds/Sound.h"
#include "utils/Cookie.h"
#include "utils/Palettes.h"

static const uint8_t *const Pictures[] = { nullptr, Images::Key, Images::Block_12, Images::Block_13, Images::Block_21, Images::Block_31 };

enum MenuLine : uint8_t { Menu_Undo, Menu_Reset, Menu_Levels, Menu_Sound, Menu_Count };

static constexpr int Door_X = Layout::Grid_X + Constants::Grid_Count * Layout::Square;
static constexpr int Door_Y = Layout::Grid_Y + 2 * Layout::Square;

void Game::start() {

    this->board.load(this->level);
    this->slideLeft = 0;
    this->blink = 0;
    this->menuOpen = 0;
    this->bestBefore = cookie.best[this->level];

}

// A block has just moved one square: show it on its way.
void Game::slid(uint8_t block, Dir dir) {

    this->sliding = block;
    this->slideDir = dir;
    this->slideLeft = Constants::Slide_Ticks;

}

// ----------------------------------------------------------------------------
//  The level, the moves, and the fewest there are.
//
void Game::drawHud() {

    gfx_fillRect(0, 0, GFX_W, Layout::Hud_H, Colour::Black);

    text35(2, 4, "LV", Colour::StoneLight);
    drawNumber(12, 2, this->level + 1, 2, Colour::Gold, 2);
    text35(33, 4, "MOVES", Colour::StoneLight);
    drawNumber(54, 2, this->board.moves, 3, Colour::White, 2);
    text35(84, 4, "TARGET", Colour::StoneLight);
    drawNumber(112, 2, Board::target(this->level), 2, Colour::Gold, 2);

}

void Game::drawBoard() {

    const Board &b = this->board;
    const uint8_t selected = this->state == GameState::Won ? Board::None : b.selected();
    const bool holding = this->state == GameState::Play && chgame.pressed(A_BUTTON);
    const bool lit = this->blink < Constants::Blink_Ticks;

    sprite4(Images::Board, 0, Layout::Hud_H);

    // The way out.

    const uint8_t step = this->ticks / 6 % 4;
    for (uint8_t i = 0; i < 2; i++) if (step == i + 1 || step == i + 2) sprite4(Images::Exit, Door_X + 1 + i * 6, Door_Y + 4);

    for (uint8_t i = 0; i < b.count; i++) {

        const Block &block = b.blocks[i];
        int x = Layout::Grid_X + block.x * Layout::Square + 1, y = Layout::Grid_Y + block.y * Layout::Square + 1;

        if (this->slideLeft && i == this->sliding) {
            const int back = this->slideLeft * Layout::Square / Constants::Slide_Ticks;
            if (this->slideDir == Dir::Left)    x += back;
            if (this->slideDir == Dir::Right)   x -= back;
            if (this->slideDir == Dir::Up)      y += back;
            if (this->slideDir == Dir::Down)    y -= back;
        }

        if (i == 0 && this->state == GameState::Won) x += this->ticks * 2;       // away

        const uint8_t *picture = Pictures[static_cast<uint8_t>(block.type)];
        sprite4(picture, x, y);

        // The one under the cursor: white, blinking, or gold all the while A has hold of it.

        if (i == selected && (holding || lit)) {
            const uint8_t colour = holding ? Colour::GoldLight : Colour::White;
            roundRect(x - 1, y - 1, picture[0] + 2, picture[1] + 2, 2, colour);
            roundRect(x, y, picture[0], picture[1], 2, colour);
        }

    }

    if (selected == Board::None && this->state != GameState::Won && lit) {
        sprite4(Images::Cursor, Layout::Grid_X + b.x * Layout::Square, Layout::Grid_Y + b.y * Layout::Square);
    }

}

// ----------------------------------------------------------------------------
//  Playing: the directions move the cursor, or, with A held, the block it is on.
//
void Game::play() {

    if (this->slideLeft) this->slideLeft--;
    if (++this->blink >= Constants::Blink_Ticks * 2) this->blink = 0;

    if (!this->wipe) {

        static const uint8_t Buttons[4] = { LEFT_BUTTON, RIGHT_BUTTON, UP_BUTTON, DOWN_BUTTON };        // in Dir's order

        if (pressedAny(B_BUTTON | START_BUTTON | SELECT_BUTTON)) {

            this->line = this->board.undos ? Menu_Undo : Menu_Reset;
            this->menuOpen = 0;
            Sound::play(Sound::Effect::Menu);
            this->setState(GameState::Menu);

        }
        else for (uint8_t i = 0; i < 4; i++) {

            if (!chgame.repeat(Buttons[i], Constants::Repeat_Delay, Constants::Repeat_Rate)) continue;

            const Dir dir = static_cast<Dir>(i);

            if (chgame.pressed(A_BUTTON)) {

                const uint8_t block = this->board.selected();
                if (this->board.slide(dir)) {
                    this->slid(block, dir);
                    Sound::play(Sound::Effect::Slide);
                }
                else if (block != Board::None && pressedAny(Buttons[i])) Sound::play(Sound::Effect::Bump);

            }
            else if (this->board.moveCursor(dir)) {
                this->blink = 0;                        // it shows where it is
                Sound::play(Sound::Effect::Move);
            }

            break;

        }

    }

    if (this->board.freed()) {

        cookie.status[this->level] = PuzzleStatus::Complete;
        if (!this->bestBefore || this->board.moves < this->bestBefore) cookie.best[this->level] = this->board.moves;
        if (this->level < Constants::Level_Count - 1 && cookie.status[this->level + 1] == PuzzleStatus::Locked) cookie.status[this->level + 1] = PuzzleStatus::InProgress;
        cookie.save();

        this->slideLeft = 0;
        Sound::complete(cookie.completed() == Constants::Level_Count);
        this->setState(GameState::Won);

    }

    this->drawHud();
    this->drawBoard();

}

// ----------------------------------------------------------------------------
//  Undo, reset, the levels, the sound.
//
void Game::menu() {

    using namespace Layout;

    if (this->slideLeft) this->slideLeft--;
    this->drawHud();
    this->drawBoard();

    if (this->menuOpen < Menu_H / 2) this->menuOpen += 7;
    drawPanel(Menu_Y + Menu_H / 2 - this->menuOpen, Menu_W, this->menuOpen * 2, Colour::Gold);

    if (this->menuOpen >= Menu_H / 2) {

        const char *const Words[Menu_Count] = { "UNDO MOVE", "RESET LEVEL", "LEVELS", cookie.sound ? "SOUND: ON" : "SOUND: OFF" };
        const int left = (GFX_W - Menu_W) / 2;

        for (uint8_t i = 0; i < Menu_Count; i++) {
            const int y = Menu_Y + 7 + i * 12;
            const bool chosen = i == this->line, dead = i == Menu_Undo && !this->board.undos;
            if (chosen) {
                fillRound(left + 5, y - 3, Menu_W - 10, 11, 2, Colour::Red);
                sprite4(Images::Arrow, left + 9 + ((fx::isin(this->ticks * 10) * 2 + 128) >> 8), y - 2);
            }
            text35s(left + 19, y, Words[i], dead ? Colour::Stone : chosen ? Colour::White : Colour::StoneLight);
        }

    }

    if (this->wipe) return;

    const uint8_t first = this->board.undos ? Menu_Undo : Menu_Reset;

    if (pressedAny(UP_BUTTON) && this->line > first)                { this->line--; Sound::play(Sound::Effect::Move); }
    else if (pressedAny(DOWN_BUTTON) && this->line < Menu_Count - 1) { this->line++; Sound::play(Sound::Effect::Move); }
    else if (pressedAny(B_BUTTON | START_BUTTON | SELECT_BUTTON)) {

        Sound::play(Sound::Effect::Menu);
        this->blink = 0;
        this->setState(GameState::Play);

    }
    else if (pressedAny(A_BUTTON)) {

        switch (this->line) {

            case Menu_Undo:                                         // it stays open, until there is nothing left to undo
                this->board.undo();
                this->slideLeft = 0;
                Sound::play(Sound::Effect::Undo);
                if (!this->board.undos) this->setState(GameState::Play);
                break;

            case Menu_Reset:
                this->start();
                Sound::play(Sound::Effect::Clear);
                this->setState(GameState::Play);
                break;

            case Menu_Levels:
                Sound::play(Sound::Effect::Choose);
                this->wipeTo(GameState::Levels);
                break;

            default:
                cookie.sound = !cookie.sound;
                cookie.save();
                Sound::setOn(cookie.sound);
                Sound::play(Sound::Effect::Choose);
                break;

        }

    }

}

// ----------------------------------------------------------------------------
//  The key goes out of the door, and how well that was done.
//
void Game::won() {

    using Constants::Won_Wait;

    const bool all = cookie.completed() == Constants::Level_Count;
    const uint16_t moves = this->board.moves;
    const bool perfect = moves <= Board::target(this->level);

    this->drawHud();
    this->drawBoard();

    if (this->ticks == 6) Particles::burst(Door_X + 6, Door_Y + 9, 24, 70);
    if (this->ticks == 18) Particles::burst(Door_X + 6, Door_Y + 9, 16, 60);
    if (this->ticks > Won_Wait && this->ticks < 400 && this->ticks % (perfect || all ? 6 : 14) == 0) Particles::confetti();

    if (this->ticks > Won_Wait / 2) {

        const int open = min((this->ticks - Won_Wait / 2) * 3, 30);
        drawPanel(70 - open, 100, open * 2, Colour::Gold);

        if (open == 30) {

            drawCentred(47, all ? "ESCAPED!" : "KEY FREED!", Colour::GoldLight, 2);

            text35s(24, 63, "MOVES", Colour::StoneLight);
            drawNumber(52, 61, moves, 3, Colour::White, 2);
            if (perfect) sprite4(Images::Star, 84, 60 + ((fx::isin(this->ticks * 6) * 2) >> 8));

            if (perfect) drawCentred(77, "THE FEWEST THERE ARE!", Colour::Green);
            else if (this->bestBefore && moves < this->bestBefore) drawCentred(77, "YOUR BEST YET!", Colour::Green);
            else {
                text35s(24, 77, "TARGET", Colour::StoneLight);
                drawNumber(52, 77, Board::target(this->level), 2, Colour::Gold, 1);
                if (this->bestBefore) {
                    text35s(68, 77, "BEST", Colour::StoneLight);
                    drawNumber(88, 77, this->bestBefore, 3, Colour::White, 1);
                }
            }

            const bool last = this->level == Constants::Level_Count - 1;
            if (this->ticks % 40 < 28) drawCentred(89, last ? "A: LEVELS" : "A: NEXT   B: LEVELS", Colour::White);

        }

    }

    Particles::draw();

    if (this->wipe || this->ticks < Won_Wait || !pressedAny(A_BUTTON | B_BUTTON | START_BUTTON)) return;

    const bool next = !pressedAny(B_BUTTON) && this->level < Constants::Level_Count - 1;
    if (this->level < Constants::Level_Count - 1) this->level++;
    Sound::stop();
    if (next) Sound::start(); else Sound::play(Sound::Effect::Choose);
    this->wipeTo(next ? GameState::Play : GameState::Levels);

}
