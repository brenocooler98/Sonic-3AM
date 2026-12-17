#pragma once

#include "Audio.hpp"
#include "SpriteSheet.hpp"

class Intro {
public:
    void start(bool endingScene);
    bool update(bool skip, const Audio& audio);
    void draw(const SpriteSheet& player, float width, float height) const;

private:
    int time = 0;
    bool ending = false;
};
