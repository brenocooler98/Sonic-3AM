#pragma once

#include "Level.hpp"

struct Input {
    bool left = false;
    bool right = false;
    bool down = false;
    bool jump = false;
    bool jumpPressed = false;
};

struct PlayerEvents {
    bool jumped = false;
    bool rolled = false;
    bool charged = false;
    bool released = false;
};

class Player {
public:
    static constexpr float HalfWidth = 9.0f;
    static constexpr float HalfHeight = 20.0f;
    static constexpr float PushRadius = 10.0f;

    float x = 0.0f;
    float y = 0.0f;
    float velocityX = 0.0f;
    float velocityY = 0.0f;
    float groundSpeed = 0.0f;
    float angle = 0.0f;
    float spinCharge = 0.0f;
    int layer = 0;
    int controlLock = 0;
    int invulnerable = 0;
    bool grounded = true;
    bool rolling = false;
    bool jumping = false;
    bool charging = false;
    bool hurt = false;
    bool skidding = false;
    bool crouching = false;
    bool sprung = false;
    bool facingRight = true;
    PlayerEvents events;

    void spawn(Point point);
    void update(const Input& input, const Level& level);
    void takeHit(float sourceX);
    void bounce();
    void launch(float power);
    void repel(float sourceX);
    void carry(const Level& level);
    void updateLayer(const Level& level, float previousX);
    bool attacking() const;
    int mode() const;

private:
    void updateGround(const Input& input, const Level& level);
    void updateAir(const Input& input, const Level& level);
    void moveOnGround(const Input& input);
    void rollOnGround(const Input& input);
    void pushFromWalls(const Level& level);
    void attachToGround(const Level& level);
    void land(const Level& level);
    void detach();
    Probe probe(int probeMode) const;
};
