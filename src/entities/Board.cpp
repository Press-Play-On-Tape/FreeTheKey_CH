#include "Board.h"

#include <string.h>
#include "Puzzles.h"

static_assert(sizeof(Puzzles::All) / sizeof(Puzzles::All[0]) == Constants::Level_Count, "a puzzle for each level");

bool Block::covers(uint8_t x, uint8_t y) const {

    return this->upright() ? x == this->x && y >= this->y && y < this->y + this->length()
                           : y == this->y && x >= this->x && x < this->x + this->length();

}

void Board::load(uint8_t level) {

    const Puzzles::Puzzle &puzzle = Puzzles::All[level];

    this->count = puzzle.count;
    for (uint8_t i = 0; i < this->count; i++) this->blocks[i] = puzzle.blocks[i];

    this->x = this->y = 0;
    this->moves = 0;
    this->undos = 0;

}

uint8_t Board::target(uint8_t level) { return Puzzles::All[level].target; }

uint8_t Board::blockAt(int x, int y) const {

    for (uint8_t i = 0; i < this->count; i++) if (this->blocks[i].covers(x, y)) return i;
    return None;

}

bool Board::moveCursor(Dir dir) {

    constexpr int Last = Constants::Grid_Count - 1;

    const uint8_t on = this->selected();
    const bool sideways = dir == Dir::Left || dir == Dir::Right;
    int from = sideways ? this->x : this->y, length = 1;

    if (on != None && this->blocks[on].upright() != sideways) {         // along the block: past the end of it
        from = sideways ? this->blocks[on].x : this->blocks[on].y;
        length = this->blocks[on].length();
    }

    int to = dir == Dir::Left || dir == Dir::Up ? from - 1 : from + length;
    to = to < 0 ? 0 : to > Last ? Last : to;

    uint8_t &at = sideways ? this->x : this->y;
    const bool moved = at != to;
    at = to;
    return moved;

}

bool Board::slide(Dir dir) {

    const uint8_t on = this->selected();
    if (on == None) return false;

    Block &b = this->blocks[on];
    const bool sideways = dir == Dir::Left || dir == Dir::Right;
    if (b.upright() == sideways) return false;                          // only along its length

    const int step = dir == Dir::Left || dir == Dir::Up ? -1 : 1;
    const int end = (sideways ? b.x : b.y) + (step < 0 ? -1 : b.length());

    // The square it would move on to. Only the key can leave the grid, by the door.

    if (end < 0) return false;
    if (end >= Constants::Grid_Count && b.type != BlockType::Key) return false;
    if (this->blockAt(sideways ? end : b.x, sideways ? b.y : end) != None) return false;

    if (this->undos == Constants::Undo_Max) memmove(this->history, this->history + 1, sizeof(Undo) * --this->undos);
    this->history[this->undos++] = { on, b.x, b.y, this->x, this->y };

    if (sideways) { b.x += step; this->x += step; }
    else          { b.y += step; this->y += step; }
    if (this->moves < Constants::Moves_Max) this->moves++;

    return true;

}

bool Board::undo() {

    if (!this->undos) return false;

    const Undo &u = this->history[--this->undos];
    this->blocks[u.block].x = u.blockX;
    this->blocks[u.block].y = u.blockY;
    this->x = u.x;
    this->y = u.y;
    this->moves--;
    return true;

}
