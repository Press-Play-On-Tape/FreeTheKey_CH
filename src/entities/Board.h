#pragma once

#include <stdint.h>
#include "../utils/Constants.h"

enum class BlockType : uint8_t { None, Key, Block_12, Block_13, Block_21, Block_31 };
enum class Dir : uint8_t { Left, Right, Up, Down };

struct Block {

    uint8_t x, y;                                       // its top left square
    BlockType type;

    bool upright() const    { return this->type == BlockType::Block_12 || this->type == BlockType::Block_13; }
    uint8_t length() const  { return this->type == BlockType::Block_13 || this->type == BlockType::Block_31 ? 3 : 2; }
    bool covers(uint8_t x, uint8_t y) const;

};

// The puzzle: its rules, and nothing of how it looks.
struct Board {

    static constexpr uint8_t None = 0xFF;

    Block blocks[Constants::Block_Max];                 // the key is the first
    uint8_t count;
    uint8_t x, y;                                       // the cursor
    uint16_t moves;
    uint8_t undos;                                      // moves that can be taken back

    void load(uint8_t level);
    uint8_t blockAt(int x, int y) const;                // or None
    uint8_t selected() const                            { return this->blockAt(this->x, this->y); }
    bool freed() const                                  { return this->blocks[0].x >= Constants::Grid_Count - 1; }

    bool moveCursor(Dir dir);                           // past the whole of the block it is on
    bool slide(Dir dir);                                // that block one square, and the cursor with it
    bool undo();

    static uint8_t target(uint8_t level);               // the fewest moves it can be done in

    private:

        struct Undo { uint8_t block, blockX, blockY, x, y; };
        Undo history[Constants::Undo_Max];

};
