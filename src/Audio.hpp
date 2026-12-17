#pragma once

#include "raylib.h"

#include <array>
#include <cstddef>

enum class SoundId { Jump, Ring, Roll, Charge, Release, Hit, Hurt, Switch, Alarm, Toast, Spring, Checkpoint, Boom, Enemy, Count };

class Audio {
public:
    void load();
    void unload();
    void update();
    void play(SoundId id) const;
    void setPaused(bool paused) const;

private:
    std::array<Sound, static_cast<std::size_t>(SoundId::Count)> sounds{};
    Music music{};
    bool hasMusic = false;
};
