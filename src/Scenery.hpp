#pragma once

#include "Level.hpp"
#include "raylib.h"

#include <cmath>

struct View {
    Vector2 target{0, 0};
    float width = 0.0f;
    float height = 0.0f;
    float playerX = 0.0f;
    int tick = 0;

    bool visible(float x, float margin) const {
        return std::fabs(x - target.x) < width * 0.5f + margin;
    }
};

namespace Scenery {
void drawBackground(const Level& level, const View& view);
void drawObjects(const Level& level, const View& view);
void drawFloor(const Level& level, const View& view);
Color ambient(Theme theme);
void drawLights(const Level& level, const View& view);
void glow(const View& view, float x, float y, float radius, Color color);
}
