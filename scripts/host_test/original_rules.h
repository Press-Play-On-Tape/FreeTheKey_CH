#pragma once
// The Arduboy game's own movement code, taken from original/ as it is, to hold the
// port's Board against. Made once; the classes are included from original/src.
#include <stdint.h>
#include <CHGame.h>
#include "src/entities/Board.h"

namespace Arduboy {
#include "original/src/utils/Enums.h"
#include "arduboy_entities.h"
static Game game;
static const int Masks[4] = { LEFT_BUTTON, RIGHT_BUTTON, UP_BUTTON, DOWN_BUTTON };

static void slide(int justPressed) {
    Block &block = game.getBlock(game.getBlock_Idx(game.getPlayer().getX(), game.getPlayer().getY()));
    if (block.getBlockType() == BlockType::None) return;
                if (justPressed & LEFT_BUTTON) {

                    switch (block.getBlockType()) {

                        case BlockType::Block_12:
                        case BlockType::Block_13:
                            break;

                        case BlockType::Key:
                        case BlockType::Block_21:
                        case BlockType::Block_31:

                            if (block.getX() > 0 && game.getBlock_Idx(block.getX() - 1, block.getY()) == Constants::NoBlock) {

                                game.captureMove();
                                block.decX();
                                game.getPlayer().decX();

                            }
                            break;

                    }

                }
            
                else if (justPressed & RIGHT_BUTTON) {

                    switch (block.getBlockType()) {

                        case BlockType::Block_12:
                        case BlockType::Block_13:
                            break;

                        case BlockType::Key:

                            if (block.getY() == 2 && game.getBlock_Idx(block.getX() + 2, block.getY()) == Constants::NoBlock) {

                                game.captureMove();
                                block.incX();
                                game.getPlayer().incX();

                            }

                            else if (block.getX() < 4 && game.getBlock_Idx(block.getX() + 2, block.getY()) == Constants::NoBlock) {

                                game.captureMove();
                                block.incX();
                                game.getPlayer().incX();

                            }
                            break;

                        case BlockType::Block_21:

                            if (block.getX() < 4 && game.getBlock_Idx(block.getX() + 2, block.getY()) == Constants::NoBlock) {

                                game.captureMove();
                                block.incX();
                                game.getPlayer().incX();

                            }
                            break;

                        case BlockType::Block_31:

                            if (block.getX() < 3 && game.getBlock_Idx(block.getX() + 3, block.getY()) == Constants::NoBlock) {

                                game.captureMove();
                                block.incX();
                                game.getPlayer().incX();

                            }
                            break;

                    }

                }

                else if (justPressed & UP_BUTTON) {

                    switch (block.getBlockType()) {

                        case BlockType::Key:
                        case BlockType::Block_21:
                        case BlockType::Block_31:
                            break;

                        case BlockType::Block_12:
                        case BlockType::Block_13:

                            if (block.getY() > 0 && game.getBlock_Idx(block.getX(), block.getY() - 1) == Constants::NoBlock) {

                                game.captureMove();
                                block.decY();
                                game.getPlayer().decY();

                            }
                            break;

                    }

                }
            
                else if (justPressed & DOWN_BUTTON) {

                    switch (block.getBlockType()) {

                        case BlockType::Key:
                        case BlockType::Block_21:
                        case BlockType::Block_31:
                            break;

                        case BlockType::Block_12:

                            if (block.getY() < 4 && game.getBlock_Idx(block.getX(), block.getY() + 2) == Constants::NoBlock) {

                                game.captureMove();
                                block.incY();
                                game.getPlayer().incY();

                            }
                            break;

                        case BlockType::Block_13:

                            if (block.getY() < 3 && game.getBlock_Idx(block.getX(), block.getY() + 3) == Constants::NoBlock) {

                                game.captureMove();
                                block.incY();
                                game.getPlayer().incY();

                            }
                            break;

                    }

                }

}

static void moveCursor(int justPressed) {
    Block &block = game.getBlock(game.getBlock_Idx(game.getPlayer().getX(), game.getPlayer().getY()));
                if (justPressed & LEFT_BUTTON) {

                    switch (block.getBlockType()) {
                                
                        case BlockType::None:
                        case BlockType::Block_12:
                        case BlockType::Block_13:

                            if (game.getPlayer().getX() > 0) game.getPlayer().decX();
                            break;
                                
                        case BlockType::Key:
                        case BlockType::Block_21:
                        case BlockType::Block_31:

                            if (block.getX() > 0) {
                                game.getPlayer().setX(block.getX() - 1);
                            }
                            else {
                                game.getPlayer().setX(0);
                            }
                            break;

                    }
                    
                }

                else if (justPressed & RIGHT_BUTTON) {

                    switch (block.getBlockType()) {
                                
                        case BlockType::None:
                        case BlockType::Block_12:
                        case BlockType::Block_13:

                            if (game.getPlayer().getX() < 5) game.getPlayer().incX();
                            break;
                                
                        case BlockType::Key:
                        case BlockType::Block_21:

                            if (block.getX() < 4) {
                                game.getPlayer().setX(block.getX() + 2);
                            }
                            else {
                                game.getPlayer().setX(5);
                            }
                            break;
                                
                        case BlockType::Block_31:

                            if (block.getX() < 3) {
                                game.getPlayer().setX(block.getX() + 3);
                            }
                            else {
                                game.getPlayer().setX(5);
                            }
                            break;

                    }
                    
                }

                else if (justPressed & UP_BUTTON && game.getPlayer().getX() < 6) {

                    switch (block.getBlockType()) {
                                
                        case BlockType::None:
                        case BlockType::Key:
                        case BlockType::Block_21:
                        case BlockType::Block_31:

                            if (game.getPlayer().getY() > 0) game.getPlayer().decY();
                            break;
                                
                        case BlockType::Block_12:
                        case BlockType::Block_13:

                            if (block.getY() > 0) {
                                game.getPlayer().setY(block.getY() - 1);
                            }
                            else {
                                game.getPlayer().setY(0);
                            }
                            break;

                    }
                    
                }

                else if (justPressed & DOWN_BUTTON && game.getPlayer().getX() < 6) {

                    switch (block.getBlockType()) {
                                
                        case BlockType::None:
                        case BlockType::Key:
                        case BlockType::Block_21:
                        case BlockType::Block_31:

                            if (game.getPlayer().getY() < 5) game.getPlayer().incY();
                            break;
                                
                        case BlockType::Block_12:

                            if (block.getY() < 4) {
                                game.getPlayer().setY(block.getY() + 2);
                            }
                            else {
                                game.getPlayer().setY(5);
                            }
                            break;
                                
                        case BlockType::Block_13:

                            if (block.getY() < 3) {
                                game.getPlayer().setY(block.getY() + 3);
                            }
                            else {
                                game.getPlayer().setY(5);
                            }
                            break;

                    }
                    
                }

}
}

struct Original {
    int count, undoCount;
    void load(const Board &b) {
        Arduboy::game.reset();
        for (count = 0; count < b.count; count++) Arduboy::game.setBlock(count, b.blocks[count].x, b.blocks[count].y, (Arduboy::BlockType)b.blocks[count].type);
        undoCount = 0;
    }
    void slide(int d)       { Arduboy::slide(Arduboy::Masks[d]); undoCount = Arduboy::game.getUndoCount(); }
    void moveCursor(int d)  { Arduboy::moveCursor(Arduboy::Masks[d]); }
    void undo()             { Arduboy::game.revertMove(); undoCount = Arduboy::game.getUndoCount(); }
    void put(int x, int y)  { Arduboy::game.getPlayer().setX(x); Arduboy::game.getPlayer().setY(y); }
    bool won()              { return Arduboy::game.getPlayer().getX() > 5; }
    bool same(const Board &b) {
        for (int i = 0; i < count; i++) if (Arduboy::game.getBlock(i).getX() != b.blocks[i].x || Arduboy::game.getBlock(i).getY() != b.blocks[i].y) return false;
        return Arduboy::game.getPlayer().getX() == b.x && Arduboy::game.getPlayer().getY() == b.y && Arduboy::game.getMoveCount() == b.moves;
    }
};
