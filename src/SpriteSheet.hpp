#pragma once

#include "raylib.h"

#include <map>
#include <string>

struct Animation {
    Rectangle frame{0, 0, 0, 0};
    int frames = 1;
    int ticks = 6;
};

class SpriteSheet {
public:
    bool load(const std::string& name);
    void unload();
    bool loaded() const;
    bool draw(const std::string& animation, int tick, Vector2 center, bool flip, float rotation) const;

private:
    Texture2D texture{};
    std::map<std::string, Animation> animations;
};
