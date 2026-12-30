#include "Sound.h"
#include "Sounds.h"

namespace Sound {

    static_assert(sizeof(Sounds::EFFECTS) / sizeof(Sounds::EFFECTS[0]) == static_cast<uint8_t>(Effect::COUNT), "one for each Effect");

    void begin(bool on)                             { audio::begin(Sounds::EFFECTS, static_cast<uint8_t>(Effect::COUNT), on); }
    void setOn(bool on)                             { audio::setOn(on); }
    void play(Effect effect)                        { audio::sfx(static_cast<uint8_t>(effect)); }
    void title()                                    { audio::melody(Sounds::TITLE, false); }
    void start()                                    { audio::melody(Sounds::START, false); }
    void complete(bool all)                         { audio::melody(all ? Sounds::ALL : Sounds::COMPLETE, false); }
    void stop()                                     { audio::stopMusic(); }

}
