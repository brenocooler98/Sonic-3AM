#include "Level.hpp"

#include <algorithm>
#include <cmath>

namespace {
constexpr float Pi = 3.14159265358979f;
}

Level Level::bedroom() {
    Level level;
    level.profile = {
        {0, 400}, {560, 400}, {760, 350}, {960, 400}, {1560, 400},
        {1900, 270}, {2380, 270}, {2740, 400}, {3500, 400}, {3680, 340},
        {3860, 400}, {4040, 330}, {4240, 400}, {4860, 400}, {5160, 290},
        {5320, 290}, {5560, 400}, {6400, 400}
    };
    level.boxes = {
        {1120, 360, 90, 40, false},
        {1210, 324, 90, 76, false},
        {1300, 360, 90, 40, false},
        {1990, 190, 130, 10, true},
        {2180, 130, 130, 10, true},
        {4340, 330, 110, 10, true},
        {4490, 270, 110, 10, true},
        {4640, 330, 110, 10, true}
    };
    level.loops = {{3040, 290, 110}, {5800, 285, 115}};

    level.addGroundRings(260, 5);
    level.addGroundRings(690, 7);
    level.addRings(1225, 296, 3);
    level.addRings(2005, 168, 5);
    level.addRings(2195, 108, 5);
    level.addGroundRings(2440, 8, 30.0f);
    for (const Loop& loop : level.loops) {
        for (int i = 0; i < 8; ++i) {
            float angle = Pi * 0.25f * i + Pi * 0.125f;
            float radius = loop.radius - 22.0f;
            level.rings.push_back({loop.x + std::cos(angle) * radius, loop.y + std::sin(angle) * radius});
        }
    }
    level.addGroundRings(3640, 4);
    level.addGroundRings(4000, 4);
    level.addRings(4372, 308, 3);
    level.addRings(4522, 248, 3);
    level.addRings(4672, 308, 3);
    level.addGroundRings(5180, 6);

    level.addEnemy(480, 60);
    level.addEnemy(1460, 60);
    level.addEnemy(2240, 80);
    level.addEnemy(3400, 70);
    level.addEnemy(4550, 130);
    level.addEnemy(5240, 60);
    return level;
}

void Level::addRings(float x, float y, int count, float spacing) {
    for (int i = 0; i < count; ++i) {
        rings.push_back({x + spacing * i, y});
    }
}

void Level::addGroundRings(float x, int count, float spacing) {
    for (int i = 0; i < count; ++i) {
        float ringX = x + spacing * i;
        rings.push_back({ringX, floorAt(ringX) - 20.0f});
    }
}

void Level::addEnemy(float x, float range) {
    enemies.push_back({x, floorAt(x) - 12.0f, x - range, x + range});
}

float Level::floorAt(float x) const {
    if (x <= profile.front().x) {
        return profile.front().y;
    }
    for (size_t i = 1; i < profile.size(); ++i) {
        const Point& a = profile[i - 1];
        const Point& b = profile[i];
        if (x <= b.x) {
            float t = (x - a.x) / (b.x - a.x);
            float eased = 0.5f - 0.5f * std::cos(t * Pi);
            return a.y + (b.y - a.y) * eased;
        }
    }
    return profile.back().y;
}

bool Level::solid(float x, float y, const Probe& probe) const {
    if (x < 0.0f || x > width || y >= floorAt(x)) {
        return true;
    }
    for (const Box& box : boxes) {
        bool inside = x >= box.x && x <= box.x + box.width && y >= box.y && y <= box.y + box.height;
        if (inside && (!box.oneWay || (probe.mode == 0 && probe.centerY < box.y))) {
            return true;
        }
    }
    for (const Loop& loop : loops) {
        float centerX = probe.centerX - loop.x;
        float centerY = probe.centerY - loop.y;
        if (centerX * centerX + centerY * centerY >= loop.radius * loop.radius) {
            continue;
        }
        bool active = probe.layer == 0 ? x >= loop.x : x <= loop.x;
        float dx = x - loop.x;
        float dy = y - loop.y;
        float outer = loop.radius + LoopThickness;
        float distance = dx * dx + dy * dy;
        bool insideTrack = distance >= loop.radius * loop.radius && distance <= outer * outer;
        bool top = y < loop.y - loop.radius * 0.7f;
        if (insideTrack && (active || top)) {
            return true;
        }
    }
    return false;
}

float Level::cast(float x, float y, float dirX, float dirY, float limit, const Probe& probe) const {
    if (solid(x, y, probe)) {
        return 0.0f;
    }
    for (float distance = 1.0f; distance <= limit; distance += 1.0f) {
        if (!solid(x + dirX * distance, y + dirY * distance, probe)) {
            continue;
        }
        float low = distance - 1.0f;
        float high = distance;
        for (int i = 0; i < 6; ++i) {
            float middle = (low + high) * 0.5f;
            if (solid(x + dirX * middle, y + dirY * middle, probe)) {
                high = middle;
            } else {
                low = middle;
            }
        }
        return high;
    }
    return limit + 1.0f;
}
