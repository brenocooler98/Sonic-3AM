#pragma once

#include <vector>

class Level;

enum class EnemyType { Clock, Moth, Slipper, Toaster };

struct Projectile {
    float x;
    float y;
    float velocityX;
    float velocityY;
    int life = 180;
};

struct Enemy {
    EnemyType type;
    float x;
    float y;
    float minX;
    float maxX;
    float baseY;
    bool onFloor = true;
    float direction = -1.0f;
    float velocityY = 0.0f;
    int timer = 0;
    bool airborne = false;
    bool alive = true;

    float halfWidth() const;
    float halfHeight() const;
    void update(const Level& level, float playerX, std::vector<Projectile>& projectiles);

private:
    float standingY(const Level& level) const;
    void patrol(float speed);
};
