#pragma once

#include <stdint.h>

// What to change to make the game feel different. Times are in ticks, 40 a second.
namespace Constants {

    constexpr uint8_t FrameRate         = 40;

    constexpr uint8_t Level_Count       = 40;
    constexpr uint8_t Grid_Count        = 6;        // squares each way
    constexpr uint8_t Block_Max         = 14;       // in a puzzle
    constexpr uint8_t Undo_Max          = 100;      // moves it remembers (the Arduboy: 30)
    constexpr uint16_t Moves_Max        = 999;      // as many as are counted

    constexpr uint8_t Slide_Ticks       = 4;        // a block, from one square to the next. It holds nothing up
    constexpr uint8_t Repeat_Delay      = 11;       // a direction held this long repeats ..
    constexpr uint8_t Repeat_Rate       = 4;        // .. this often
    constexpr uint8_t Blink_Ticks       = 12;       // the cursor, on and then off
    constexpr uint8_t Won_Wait          = 40;       // the key is away before the message, and before a button leaves it

}

// Where things are on the screen.
namespace Layout {

    constexpr uint8_t Hud_H             = 13;       // art/Board.png starts under it
    constexpr uint8_t Grid_X = 4, Grid_Y = 16;      // the corner of the first square
    constexpr uint8_t Square            = 18;       // and their size. The blocks' pictures are drawn to it

    constexpr uint8_t Cells_Across      = 8;        // the levels
    constexpr uint8_t Cells_X = 5, Cells_Y = 19;
    constexpr uint8_t Cells_Step_X = 15, Cells_Step_Y = 16;

    constexpr uint8_t Menu_W = 78, Menu_Y = 36, Menu_H = 56;

}
