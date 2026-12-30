#pragma once

#include <stdint.h>

namespace Palettes {

    // The game's colours, in RGB444: GAME in scripts/palette.py (make_art.py
    // checks that they agree). Colour 15 is see-through in the pictures, so on
    // the screen it is free for what the code draws: an orange.
    static const uint16_t Game[16] = {
        0x000,      //  0 black
        0xFFF,      //  1 white
        0x123,      //  2 night
        0x235,      //  3 dusk
        0x457,      //  4 stone
        0x8AB,      //  5 stone light
        0x410,      //  6 wood dark
        0x940,      //  7 wood shade
        0xC73,      //  8 wood
        0xFB6,      //  9 wood light
        0xB60,      // 10 gold shade
        0xFB0,      // 11 gold
        0xFE8,      // 12 gold light
        0xC23,      // 13 red
        0x3D7,      // 14 green
        0xF82,      // 15 orange
    };

    // The same pictures in greys, as on the Arduboy: UP and DOWN on the title.
    static const uint16_t Grey[16] = {
        0x000, 0xFFF, 0x111, 0x333, 0x444, 0x777, 0x000, 0x666,
        0x999, 0xCCC, 0x888, 0xEEE, 0xFFF, 0x444, 0xBBB, 0xAAA,
    };

    // The splash screen's own colours, Regicide's: SPLASH in scripts/palette.py.
    static const uint16_t Splash[16] = {
        0x000,      //  0 black
        0xFFF,      //  1 white
        0x00F,      //  2 blue
        0x29F,      //  3 light blue
        0xF04,      //  4 red
        0xF91,      //  5 orange
        0xFF1,      //  6 yellow
        0x174,      //  7 dark green
        0x000, 0x000, 0x000, 0x000, 0x000, 0x000, 0x000,
        0xF0F,      // 15 clear: never drawn
    };

    namespace SplashColour {
        constexpr uint8_t White = 1;
    }

}

// The game's colours by name (Palettes::Game).
namespace Colour {

    constexpr uint8_t Black = 0;
    constexpr uint8_t White = 1;
    constexpr uint8_t Night = 2;
    constexpr uint8_t Dusk = 3;
    constexpr uint8_t Stone = 4;
    constexpr uint8_t StoneLight = 5;
    constexpr uint8_t WoodDark = 6;
    constexpr uint8_t WoodShade = 7;
    constexpr uint8_t Wood = 8;
    constexpr uint8_t WoodLight = 9;
    constexpr uint8_t GoldShade = 10;
    constexpr uint8_t Gold = 11;
    constexpr uint8_t GoldLight = 12;
    constexpr uint8_t Red = 13;
    constexpr uint8_t Green = 14;
    constexpr uint8_t Orange = 15;

}
