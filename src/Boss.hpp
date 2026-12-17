#pragma once

#include "Level.hpp"

#include <vector>

enum class BossState { Waiting, Drop, Walk, Crouch, Leap, Alarm, Dying, Dead };

struct BossEvents {
    bool landed = false;
    bool fired = false;
    bool exploded = false;
};

class Boss {
public:
    static constexpr float Radius = 30.0f;
    static constexpr float StandHeight = 40.0f;
    static constexpr int MaxHealth = 8;

    float x = 0.0f;
    float y = -200.0f;
    float direction = -1.0f;
    int health = MaxHealth;
    int flash = 0;
    int timer = 0;
    BossState state = BossState::Waiting;
    BossEvents events;

    void start(const Level& level);
    void update(const Level& level, float playerX, std::vector<Projectile>& projectiles);
    bool hit();
    bool fighting() const;
    bool angry() const;
    bool touches(float playerX, float playerY) const;

private:
    float velocityX = 0.0f;
    float velocityY = 0.0f;
    bool leapNext = true;

    void enter(BossState next);
    bool fall(const Level& level);
};
