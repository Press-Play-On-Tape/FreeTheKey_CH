#pragma once

#include <stdint.h>
#include "entities/Board.h"
#include "utils/Constants.h"

enum class GameState : uint8_t {
    Splash,
    Title,
    Levels,
    Clear,              // clear them? over the levels
    Play,
    Menu,               // over the puzzle
    Won
};

struct Game {

    GameState state;
    uint16_t ticks;                                     // in this state
    uint8_t level;

    // The puzzle being played.

    Board board;
    uint8_t sliding, slideLeft;                         // the block that is, and the ticks of it left
    Dir slideDir;                                       // the way it is going
    uint8_t blink;
    uint8_t line, menuOpen;                             // the menu's: chosen, and pixels of it showing
    uint16_t bestBefore;                                // 0: none

    void setup();
    void loop();                                        // one tick, and its picture

    void setState(GameState state)                      { this->state = state; this->ticks = 0; }
    void wipeTo(GameState state);                       // behind a curtain of diamonds. Nothing is pressed until it opens

    // Game_Title.cpp
    void splash();
    void title();
    void levels();
    void clear();

    // Game_Play.cpp
    void start();                                       // the puzzle of this level
    void play();
    void menu();
    void won();

    private:

        GameState wipeState;
        uint8_t wipe;

        void enter(GameState state);
        void drawWipe();
        void drawLevels();
        void drawBoard();
        void drawHud();
        void slid(uint8_t block, Dir dir);

};

bool pressedAny(uint8_t buttons);

// Words in the library's 3 x 5 letters, in the middle of the screen, with a shadow. `size` 1 or 2.
void drawCentred(int y, const char *words, uint8_t colour, uint8_t size = 1);
void drawNumber(int x, int y, uint16_t number, uint8_t figures, uint8_t colour, uint8_t size);     // with 0s in front
void drawPanel(int y, int w, int h, uint8_t edge);      // in the middle
void drawBackdrop(uint16_t ticks);                      // keys, drifting
