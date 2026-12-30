#pragma once

#include <stdint.h>
#include "Constants.h"

enum class PuzzleStatus : uint8_t { Locked, Complete, InProgress };

// What is remembered: a save:: record in flash. save() only marks it changed:
// flush() writes it, clear of the screen's DMA.
struct Cookie {

    uint16_t best[Constants::Level_Count];              // the fewest moves; 0: none
    PuzzleStatus status[Constants::Level_Count];
    uint8_t sound;                                      // 1: on
    uint8_t grey;                                       // 1: the Arduboy's greys

    void load();
    void save();
    void flush();
    void clear();                                       // back to only the first level open

    uint8_t completed() const;
    uint8_t nextLevel() const;                          // the first not complete, or the first of all

};

extern Cookie cookie;
