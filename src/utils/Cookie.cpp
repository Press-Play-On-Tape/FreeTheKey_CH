#include "Cookie.h"

#include <CHGame.h>

Cookie cookie;

static constexpr uint32_t Magic = save::magic("FKey");
static constexpr uint8_t Version = 1;
static bool dirty = false;

void Cookie::load() {

    if (save::load(Magic, Version, *this)) return;

    this->clear();
    this->sound = 1;
    this->grey = 0;

}

void Cookie::save() { dirty = true; }

void Cookie::flush() {

    if (!dirty) return;

    gfx_wait();                 // no DMA while flash is written
    save::store(Magic, Version, *this);
    dirty = false;

}

void Cookie::clear() {

    for (uint8_t i = 0; i < Constants::Level_Count; i++) {
        this->status[i] = i == 0 ? PuzzleStatus::InProgress : PuzzleStatus::Locked;
        this->best[i] = 0;
    }

}

uint8_t Cookie::completed() const {

    uint8_t count = 0;
    for (PuzzleStatus s : this->status) count += s == PuzzleStatus::Complete;
    return count;

}

uint8_t Cookie::nextLevel() const {

    for (uint8_t i = 0; i < Constants::Level_Count; i++) if (this->status[i] != PuzzleStatus::Complete) return i;
    return 0;

}
