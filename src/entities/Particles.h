#pragma once

#include <stdint.h>

// Sparks, glints and confetti: a few pixels each, over everything else.
namespace Particles {

    void clear();
    void burst(int x, int y, uint8_t count, uint8_t speed);     // sparks, every way. The speed is in 1/32 pixels a tick
    void glint(int x, int y);                                   // light catching on gold
    void confetti();                                            // one more, from above the screen
    void update();
    void draw();

}
