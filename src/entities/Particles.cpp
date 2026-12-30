#include "Particles.h"

#include <CHGame.h>
#include "../utils/Palettes.h"

namespace Particles {

    enum class Kind : uint8_t { None, Spark, Confetti, Glint };

    struct Particle {
        int16_t x, y;           // 1/32 pixels
        int8_t across, down;
        uint8_t life, colour;
        Kind kind;
    };

    static constexpr uint8_t Count = 64;
    static Particle all[Count];
    static uint8_t oldest;

    static uint8_t anyColour() {

        static const uint8_t Colours[] = { Colour::White, Colour::WoodLight, Colour::Gold, Colour::GoldLight, Colour::Green, Colour::Orange };
        return Colours[fx::rndRange(0, 6)];

    }

    static void add(Kind kind, int x, int y, int8_t across, int8_t down, uint8_t life, uint8_t colour) {

        all[oldest] = { (int16_t)(x * 32), (int16_t)(y * 32), across, down, life, colour, kind };
        oldest = (oldest + 1) % Count;

    }

    void clear() { for (Particle &p : all) p.kind = Kind::None; }

    void burst(int x, int y, uint8_t count, uint8_t speed) {

        for (uint8_t i = 0; i < count; i++) {
            const uint8_t way = fx::rndRange(0, 256);
            const int fast = fx::rndRange(speed / 3, speed);
            add(Kind::Spark, x, y, (fx::icos(way) * fast) >> 8, ((fx::isin(way) * fast) >> 8) - speed / 4, fx::rndRange(14, 30), anyColour());
        }

    }

    void glint(int x, int y)        { add(Kind::Glint, x, y, 0, 0, 14, Colour::White); }
    void confetti()                 { add(Kind::Confetti, fx::rndRange(0, GFX_W), -3, fx::rndRange(-12, 13), fx::rndRange(20, 44), 200, anyColour()); }

    void update() {

        for (Particle &p : all) {

            if (p.kind == Kind::None) continue;

            p.x += p.across;
            p.y += p.down;

            if (p.kind == Kind::Spark && p.down < 100) p.down += 3;
            if (p.kind == Kind::Confetti) p.x += fx::isin(p.life * 6) / 16;         // it flutters

            if (!--p.life || p.y > (GFX_H + 6) * 32) p.kind = Kind::None;

        }

    }

    void draw() {

        for (const Particle &p : all) {

            const int x = p.x >> 5, y = p.y >> 5;

            switch (p.kind) {

                case Kind::None:
                    break;

                case Kind::Spark:
                    if (p.life > 8) gfx_fillRect(x - 1, y - 1, 3, 3, p.life > 22 ? Colour::White : p.colour);
                    else gfx_fillRect(x, y, 2, 2, p.colour);
                    break;

                case Kind::Confetti: {
                    static const uint8_t Width[] = { 4, 3, 1, 3 };          // as it turns over
                    const uint8_t w = Width[p.life >> 2 & 3];
                    gfx_fillRect(x - w / 2, y, w, 3, p.colour);
                    break;
                }

                case Kind::Glint: {
                    const uint8_t arm = p.life > 10 || p.life < 4 ? 1 : 3;
                    gfx_fillRect(x - arm, y, arm * 2 + 1, 1, p.colour);
                    gfx_fillRect(x, y - arm, 1, arm * 2 + 1, p.colour);
                    break;
                }

            }

        }

    }

}
