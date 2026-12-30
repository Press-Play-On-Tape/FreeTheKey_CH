#pragma once

// -----------------------------------------------------------------------------
//  Sound on CHGame's buzzer, which plays one note at a time. The Arduboy game
//  was silent: these are all new. An effect cuts off any other of the same
//  priority or lower.
// -----------------------------------------------------------------------------

#include <CHGame.h>

namespace Sounds {

    AUDIO_STEPS(MOVE)       = { AUDIO_STEP(1300, 0, 8) };
    AUDIO_STEPS(SLIDE)      = { AUDIO_STEP(180, 300, 45), AUDIO_STEP(420, 0, 12) };        // wood on stone
    AUDIO_STEPS(BUMP)       = { AUDIO_STEP(150, 90, 40) };
    AUDIO_STEPS(UNDO)       = { AUDIO_STEP(420, 0, 12), AUDIO_STEP(300, 180, 45) };
    AUDIO_STEPS(MENU)       = { AUDIO_STEP(500, 1000, 60) };
    AUDIO_STEPS(CHOOSE)     = { AUDIO_STEP(659, 0, 34), AUDIO_STEP(988, 0, 50) };
    AUDIO_STEPS(NO)         = { AUDIO_STEP(220, 0, 50), AUDIO_REST(20), AUDIO_STEP(180, 0, 80) };
    AUDIO_STEPS(CLEAR)      = { AUDIO_STEP(700, 260, 90), AUDIO_STEP(420, 160, 110) };

    // In the order of Sound::Effect.
    static const audio::Effect EFFECTS[] = {
        AUDIO_EFFECT(MOVE, 1 | audio::SOFT),
        AUDIO_EFFECT(SLIDE, 3 | audio::GLIDE),
        AUDIO_EFFECT(BUMP, 3 | audio::GLIDE),
        AUDIO_EFFECT(UNDO, 4 | audio::GLIDE),
        AUDIO_EFFECT(MENU, 5 | audio::GLIDE),
        AUDIO_EFFECT(CHOOSE, 5),
        AUDIO_EFFECT(NO, 5),
        AUDIO_EFFECT(CLEAR, 5 | audio::GLIDE),
    };

    // (MIDI note, length) pairs, 0 = a rest. Written for this game: a temple, in E with a flat second.

    static const uint8_t TITLE_NOTES[] = {
        64,2, 65,1, 68,1, 69,2, 71,2,  72,1, 71,1, 69,1, 68,1, 69,2, 0,1, 68,1,
        65,2, 68,1, 69,1, 71,2, 74,2,  72,1, 71,1, 68,1, 65,1, 64,3, 0,1,
        76,2, 77,1, 76,1, 74,1, 72,1, 71,2,  72,1, 71,1, 69,1, 68,1, 69,2, 71,2,
        68,1, 69,1, 71,1, 72,1, 71,1, 69,1, 68,1, 65,1,  64,2, 71,1, 68,1, 64,6,
    };

    static const uint8_t START_NOTES[] = { 64,1, 68,1, 71,1, 76,2 };
    static const uint8_t COMPLETE_NOTES[] = { 64,1, 68,1, 71,1, 76,2, 71,1, 76,1, 80,3, 77,1, 80,1, 83,5 };
    static const uint8_t ALL_NOTES[] = {
        64,1, 68,1, 71,1, 76,2, 71,1, 76,3,  65,1, 69,1, 72,1, 77,2, 72,1, 77,3,
        68,1, 71,1, 76,1, 80,2, 76,1, 83,2, 81,1, 80,1, 77,1, 80,1, 76,1, 88,8,
    };

    static const audio::Melody TITLE = { TITLE_NOTES, sizeof(TITLE_NOTES) / 2, 135, 16 };
    static const audio::Melody START = { START_NOTES, sizeof(START_NOTES) / 2, 60, 8 };
    static const audio::Melody COMPLETE = { COMPLETE_NOTES, sizeof(COMPLETE_NOTES) / 2, 85, 10 };
    static const audio::Melody ALL = { ALL_NOTES, sizeof(ALL_NOTES) / 2, 95, 12 };

}
