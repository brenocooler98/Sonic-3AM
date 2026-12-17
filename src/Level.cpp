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
        {5320, 290}, {5560, 400}, {6420, 400}, {6560, 350}, {6700, 380},
        {6840, 330}, {7000, 400}, {7500, 400}, {7900, 240}, {8200, 240},
        {8620, 400}, {9700, 400}
    };
    level.boxes = {
        {1120, 360, 90, 40, false},
        {1210, 324, 90, 76, false},
        {1300, 360, 90, 40, false},
        {1990, 190, 130, 10, true},
        {2180, 130, 130, 10, true},
        {4340, 330, 110, 10, true},
        {4490, 270, 110, 10, true},
        {4640, 330, 110, 10, true},
        {7120, 352, 90, 48, false},
        {7210, 310, 90, 90, false},
        {7300, 352, 90, 48, false}
    };
    level.loops = {{3040, 290, 110}, {5800, 285, 115}, {8960, 278, 122}};
    level.width = 9700.0f;
    level.goalX = 9420.0f;

    level.addGroundRings(260, 5);
    level.addGroundRings(690, 7);
    level.addRings(1225, 296, 3);
    level.addRings(2005, 168, 5);
    level.addRings(2195, 108, 5);
    level.addGroundRings(2440, 8, 30.0f);
    level.addLoopRings();
    level.addGroundRings(3640, 4);
    level.addGroundRings(4000, 4);
    level.addRings(4372, 308, 3);
    level.addRings(4522, 248, 3);
    level.addRings(4672, 308, 3);
    level.addGroundRings(5180, 6);

    level.addEnemy(EnemyType::Clock, 480, 60);
    level.addEnemy(EnemyType::Clock, 1460, 60);
    level.addEnemy(EnemyType::Slipper, 2240, 80);
    level.addEnemy(EnemyType::Clock, 3400, 70);
    level.addEnemy(EnemyType::Moth, 4550, 130);
    level.addEnemy(EnemyType::Clock, 5240, 60);

    level.addPlatform(1580, 170, 110);
    level.addRings(1600, 148, 4);
    level.addPlatform(6060, 196, 130);
    level.addRings(6080, 174, 4);
    level.addPlatform(6260, 250, 100, 0, 46);
    level.addPlatform(6420, 210, 100, 50, 0);
    level.addRings(6420, 170, 4);
    level.addGroundRings(6790, 5);
    level.addRings(7230, 288, 3);
    level.addGroundRings(7600, 8, 32.0f);
    level.addPlatform(7990, 166, 110, 60, 0);
    level.addRings(8010, 144, 4);
    level.addGroundRings(8260, 8, 34.0f);
    level.addSpikes(1010, 32);
    level.addSpikes(2110, 32);
    level.addSpikes(3290, 40);
    level.addSpikes(4440, 48);
    level.addSpikes(6040, 48);
    level.addSpikes(6270, 48);
    level.addSpikes(8690, 48);
    level.addSpikes(8060, 40);
    level.addSpikes(9220, 56);
    level.addSpring(1480, 10.5f);
    level.addSpring(5990, 10.0f);
    level.addCheckpoint(3200);
    level.addCheckpoint(5955);
    level.addCheckpoint(7060);
    level.addEnemy(EnemyType::Moth, 6180, 100);
    level.addEnemy(EnemyType::Slipper, 6920, 60);
    level.addEnemyOn(EnemyType::Clock, 7255, 32, 310);
    level.addEnemy(EnemyType::Slipper, 8140, 40);
    level.addEnemy(EnemyType::Moth, 8700, 80);
    return level;
}

Level Level::create(int index) {
    if (index == 1) {
        return hallway();
    }
    return index == 2 ? kitchen() : bedroom();
}

Level Level::hallway() {
    Level level;
    level.theme = Theme::Hallway;
    level.name = "HALLWAY";
    level.width = 7200.0f;
    level.goalX = 6920.0f;
    level.profile = {
        {0, 400}, {700, 400}, {850, 355}, {1000, 400}, {1500, 400},
        {1950, 250}, {2300, 250}, {2680, 400}, {3380, 400}, {3540, 330},
        {3700, 372}, {3860, 316}, {4040, 400}, {4960, 400}, {5360, 256},
        {5560, 256}, {5940, 400}, {7200, 400}
    };
    level.boxes = {
        {1120, 300, 120, 10, true},
        {1290, 236, 120, 10, true},
        {4220, 352, 110, 48, false},
        {4330, 316, 130, 84, false},
        {4540, 250, 110, 10, true},
        {4710, 316, 130, 84, false},
        {2060, 170, 150, 10, true},
        {5400, 176, 120, 10, true}
    };
    level.loops = {{2990, 282, 118}, {6280, 278, 122}};

    level.addGroundRings(300, 6);
    level.addGroundRings(790, 5);
    level.addRings(1144, 278, 4);
    level.addRings(1314, 214, 4);
    level.addGroundRings(1640, 8, 34.0f);
    level.addRings(2088, 148, 5);
    level.addGroundRings(2380, 7, 32.0f);
    level.addLoopRings();
    level.addGroundRings(3490, 4);
    level.addGroundRings(3810, 4);
    level.addRings(4564, 228, 4);
    level.addRings(5424, 154, 4);
    level.addGroundRings(5600, 8, 32.0f);

    level.addEnemy(EnemyType::Slipper, 620, 80);
    level.addEnemy(EnemyType::Moth, 1270, 110);
    level.addEnemy(EnemyType::Clock, 1420, 60);
    level.addEnemy(EnemyType::Slipper, 2140, 110);
    level.addEnemy(EnemyType::Moth, 3300, 90);
    level.addEnemy(EnemyType::Clock, 3700, 70);
    level.addEnemyOn(EnemyType::Clock, 4395, 44, 316);
    level.addEnemy(EnemyType::Slipper, 4580, 90);
    level.addEnemy(EnemyType::Moth, 4900, 120);
    level.addEnemy(EnemyType::Slipper, 5460, 80);
    level.addEnemy(EnemyType::Moth, 6640, 100);
    level.addEnemy(EnemyType::Clock, 6700, 80);

    level.addPlatform(1560, 140, 120);
    level.addRings(1580, 118, 4);
    level.addPlatform(3360, 190, 110, 50, 0);
    level.addRings(3370, 150, 4);
    level.addPlatform(4110, 200, 110, 0, 40);
    level.addRings(4125, 130, 4);
    level.addPlatform(5640, 190, 110, 70, 0);
    level.addSpikes(440, 40);
    level.addSpikes(1230, 32);
    level.addSpikes(2230, 32);
    level.addSpikes(3260, 40);
    level.addSpikes(4120, 48);
    level.addSpikes(5990, 40);
    level.addSpikes(6520, 48);
    level.addSpikes(6640, 40);
    level.addSpring(1490, 10.8f);
    level.addSpring(3330, 10.0f);
    level.addSpring(4060, 10.0f);
    level.addCheckpoint(3155);
    level.addCheckpoint(4900);
    return level;
}

Level Level::kitchen() {
    Level level;
    level.theme = Theme::Kitchen;
    level.name = "KITCHEN";
    level.width = 8150.0f;
    level.goalX = 8020.0f;
    level.arenaLeft = 7600.0f;
    level.arenaRight = 8000.0f;
    level.profile = {
        {0, 400}, {1780, 400}, {2180, 280}, {2420, 280}, {2820, 400},
        {3820, 400}, {3990, 336}, {4160, 400}, {4330, 326}, {4500, 400},
        {5480, 400}, {5900, 250}, {6120, 250}, {6500, 400}, {8150, 400}
    };
    level.boxes = {
        {880, 354, 150, 46, false},
        {1030, 316, 360, 84, false},
        {1390, 354, 150, 46, false},
        {1090, 224, 100, 10, true},
        {1260, 224, 100, 10, true},
        {2240, 200, 130, 10, true},
        {4680, 354, 120, 46, false},
        {4800, 316, 150, 84, false},
        {5010, 246, 110, 10, true},
        {5180, 316, 150, 84, false},
        {5940, 168, 140, 10, true}
    };
    level.loops = {{3120, 294, 106}, {3470, 294, 106}, {6800, 278, 122}};

    level.addGroundRings(260, 6);
    level.addRings(1104, 202, 4);
    level.addRings(1274, 202, 4);
    level.addGroundRings(1900, 7, 32.0f);
    level.addRings(2260, 178, 5);
    level.addGroundRings(2520, 6, 32.0f);
    level.addLoopRings();
    level.addGroundRings(3945, 4);
    level.addGroundRings(4285, 4);
    level.addRings(5030, 224, 4);
    level.addGroundRings(5560, 8, 34.0f);
    level.addRings(5964, 146, 5);
    level.addGroundRings(6190, 6, 32.0f);

    level.addEnemy(EnemyType::Slipper, 560, 90);
    level.addEnemy(EnemyType::Clock, 780, 50);
    level.addEnemyOn(EnemyType::Toaster, 1210, 0, 316);
    level.addEnemy(EnemyType::Moth, 1640, 90);
    level.addEnemy(EnemyType::Toaster, 2330, 0);
    level.addEnemy(EnemyType::Slipper, 3700, 80);
    level.addEnemy(EnemyType::Moth, 4160, 110);
    level.addEnemyOn(EnemyType::Toaster, 4880, 0, 316);
    level.addEnemy(EnemyType::Slipper, 5070, 50);
    level.addEnemyOn(EnemyType::Clock, 5255, 54, 316);
    level.addEnemy(EnemyType::Toaster, 6010, 0);
    level.addEnemy(EnemyType::Moth, 6080, 100);
    level.addEnemy(EnemyType::Slipper, 7160, 80);

    level.addPlatform(1730, 170, 120);
    level.addRings(1750, 148, 4);
    level.addPlatform(3720, 200, 110, 60, 0);
    level.addRings(3730, 160, 4);
    level.addPlatform(4620, 150, 120, 0, 36);
    level.addRings(4640, 90, 4);
    level.addSpikes(420, 40);
    level.addSpikes(1600, 40);
    level.addSpikes(3720, 40);
    level.addSpikes(4550, 40);
    level.addSpikes(5400, 40);
    level.addSpikes(7040, 48);
    level.addSpikes(7300, 48);
    level.addBurner(1080, 316, 40, 0);
    level.addBurner(1310, 316, 40, 90);
    level.addBurner(5285, 316, 36, 40);
    level.addSpring(1690, 10.5f);
    level.addSpring(4620, 11.0f);
    level.addCheckpoint(3608);
    level.addCheckpoint(4530);
    level.addCheckpoint(6960);
    level.addCheckpoint(7480);
    level.addGroundRings(7400, 3);
    return level;
}

bool Box::moving() const {
    return moveX != 0.0f || moveY != 0.0f;
}

bool Hazard::active() const {
    return type == HazardType::Spikes || timer % 180 >= 90;
}

bool Hazard::warming() const {
    return type == HazardType::Burner && timer % 180 >= 50 && timer % 180 < 90;
}

bool Hazard::touches(float playerX, float playerY) const {
    float height = type == HazardType::Burner ? 20.0f : 10.0f;
    return active() && playerX + 6.0f > x && playerX - 6.0f < x + width && playerY + 20.0f > y - height &&
        playerY - 12.0f < y;
}

bool Level::hasBoss() const {
    return arenaRight > arenaLeft;
}

void Level::update() {
    ++time;
    for (Box& box : boxes) {
        if (box.moving()) {
            float wave = std::sin(time * 0.022f);
            float nextX = box.baseX + wave * box.moveX;
            float nextY = box.baseY + wave * box.moveY;
            box.deltaX = nextX - box.x;
            box.deltaY = nextY - box.y;
            box.x = nextX;
            box.y = nextY;
        }
    }
    for (Hazard& hazard : hazards) {
        ++hazard.timer;
    }
    for (Spring& spring : springs) {
        spring.pressed = std::max(spring.pressed - 1, 0);
    }
}

void Level::addPlatform(float x, float y, float platformWidth, float moveX, float moveY) {
    boxes.push_back({x, y, platformWidth, 10.0f, true, moveX, moveY, x, y});
}

void Level::addSpikes(float x, float spikesWidth) {
    hazards.push_back({HazardType::Spikes, x, floorAt(x), spikesWidth});
}

void Level::addBurner(float x, float surfaceY, float burnerWidth, int offset) {
    hazards.push_back({HazardType::Burner, x, surfaceY, burnerWidth, offset});
}

void Level::addSpring(float x, float power) {
    springs.push_back({x, floorAt(x), power});
}

void Level::addCheckpoint(float x) {
    checkpoints.push_back({x, floorAt(x)});
}

void Level::addLoopRings() {
    for (const Loop& loop : loops) {
        for (int i = 0; i < 8; ++i) {
            float angle = Pi * 0.25f * i + Pi * 0.125f;
            float radius = loop.radius - 22.0f;
            rings.push_back({loop.x + std::cos(angle) * radius, loop.y + std::sin(angle) * radius});
        }
    }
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

void Level::addEnemy(EnemyType type, float x, float range) {
    float surface = floorAt(x);
    if (type == EnemyType::Moth) {
        for (float side = x - range; side <= x + range; side += 4.0f) {
            surface = std::min(surface, floorAt(side));
        }
        surface -= 56.0f;
    }
    enemies.push_back({type, x, surface, x - range, x + range, surface});
}

void Level::addEnemyOn(EnemyType type, float x, float range, float surfaceY) {
    Enemy enemy{type, x, surfaceY, x - range, x + range, surfaceY};
    enemy.onFloor = false;
    enemies.push_back(enemy);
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
