#pragma once

#include "SpriteSheet.hpp"
#include "raylib.h"

#include <string>

struct HudState {
    int score = 0;
    int seconds = 0;
    int rings = 0;
    int lives = 0;
    int tick = 0;
};

namespace Hud {
constexpr float GlyphHeight = 10.0f;

float textWidth(const std::string& text);
void drawText(const std::string& text, float x, float y, Color color);
void drawTextRight(const std::string& text, float right, float y, Color color);
void drawTextCentered(const std::string& text, float centerX, float y, Color color);
void draw(const HudState& state, const SpriteSheet& playerSprites, float viewHeight);
}
