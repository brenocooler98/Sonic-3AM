#pragma once

#include "raylib.h"

#include <map>
#include <string>
#include <vector>

struct Frame {
    Rectangle area{0, 0, 0, 0};
    Vector2 origin{0, 0};
    bool grounded = false;
};

struct Animation {
    std::vector<Frame> frames;
    int ticks = 6;
};

class SpriteSheet {
public:
    bool load(const std::string& name);
    void unload();
    bool loaded() const;
    bool draw(const std::string& name, int tick, Vector2 center, float groundOffset, bool flip, float rotation) const;

private:
    Texture2D texture{};
    std::map<std::string, Animation> animations;

    void parse(const std::string& text, Image& image);
    void addStrip(Animation& animation, const Image& image, Rectangle area);
};
