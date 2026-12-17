#pragma once

#include <vector>

struct Probe {
    float centerX = 0.0f;
    float centerY = 0.0f;
    int layer = 0;
    int mode = 0;
};

struct Point {
    float x;
    float y;
};

struct Box {
    float x;
    float y;
    float width;
    float height;
    bool oneWay;
};

struct Loop {
    float x;
    float y;
    float radius;
};

struct Ring {
    float x;
    float y;
    float velocityX = 0.0f;
    float velocityY = 0.0f;
    int life = -1;
    bool collected = false;
};

struct Enemy {
    float x;
    float y;
    float minX;
    float maxX;
    float direction = -1.0f;
    bool alive = true;
};

class Level {
public:
    static constexpr float LoopThickness = 14.0f;

    float width = 6400.0f;
    float goalX = 6120.0f;
    Point spawn{80.0f, 380.0f};
    std::vector<Point> profile;
    std::vector<Box> boxes;
    std::vector<Loop> loops;
    std::vector<Ring> rings;
    std::vector<Enemy> enemies;

    static Level bedroom();

    float floorAt(float x) const;
    bool solid(float x, float y, const Probe& probe) const;
    float cast(float x, float y, float dirX, float dirY, float limit, const Probe& probe) const;

private:
    void addRings(float x, float y, int count, float spacing = 24.0f);
    void addGroundRings(float x, int count, float spacing = 24.0f);
    void addEnemy(float x, float range);
};
