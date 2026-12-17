#include "Boss.hpp"

#include <algorithm>
#include <cmath>

namespace {
constexpr float Gravity = 0.21875f;
constexpr float LeapForce = 7.0f;
constexpr int CrouchTime = 28;
constexpr int AlarmTime = 90;
constexpr int DyingTime = 150;
}

void Boss::start(const Level& level) {
    *this = Boss();
    x = level.arenaRight - 90.0f;
    y = 40.0f;
    enter(BossState::Drop);
}

void Boss::enter(BossState next) {
    state = next;
    timer = 0;
}

bool Boss::fighting() const {
    return state != BossState::Waiting && state != BossState::Dying && state != BossState::Dead;
}

bool Boss::angry() const {
    return health <= MaxHealth / 2;
}

bool Boss::touches(float playerX, float playerY) const {
    float dx = playerX - x;
    float dy = playerY - y;
    float reach = Radius + 12.0f;
    return fighting() && dx * dx + dy * dy < reach * reach;
}

bool Boss::hit() {
    if (!fighting() || flash > 0) {
        return false;
    }
    flash = 40;
    if (--health <= 0) {
        enter(BossState::Dying);
    }
    return true;
}

bool Boss::fall(const Level& level) {
    x = std::clamp(x + velocityX, level.arenaLeft + Radius, level.arenaRight - Radius);
    y += velocityY;
    velocityY += Gravity;
    float standing = level.floorAt(x) - StandHeight;
    if (velocityY > 0.0f && y >= standing) {
        y = standing;
        velocityY = 0.0f;
        velocityX = 0.0f;
        return true;
    }
    return false;
}

void Boss::update(const Level& level, float playerX, std::vector<Projectile>& projectiles) {
    events = BossEvents();
    ++timer;
    flash = std::max(flash - 1, 0);
    switch (state) {
        case BossState::Drop:
            if (fall(level)) {
                events.landed = true;
                enter(BossState::Walk);
            }
            break;
        case BossState::Walk:
            if (std::fabs(playerX - x) > 8.0f) {
                direction = playerX < x ? -1.0f : 1.0f;
            }
            x = std::clamp(x + direction * (angry() ? 1.3f : 0.8f), level.arenaLeft + Radius, level.arenaRight - Radius);
            if (timer >= (angry() ? 70 : 110)) {
                enter(leapNext ? BossState::Crouch : BossState::Alarm);
                leapNext = !leapNext;
            }
            break;
        case BossState::Crouch:
            if (timer >= CrouchTime) {
                velocityX = std::clamp((playerX - x) / 64.0f, -3.4f, 3.4f);
                velocityY = -LeapForce;
                enter(BossState::Leap);
            }
            break;
        case BossState::Leap:
            if (fall(level)) {
                float ground = level.floorAt(x) - 7.0f;
                for (float side : {-1.0f, 1.0f}) {
                    projectiles.push_back({x + side * 24.0f, ground, side * (angry() ? 3.2f : 2.5f), 0.0f, 130, 0.0f,
                        ProjectileType::Shockwave});
                }
                events.landed = true;
                enter(BossState::Walk);
            }
            break;
        case BossState::Alarm:
            if (timer == 40 || (angry() && timer == 70)) {
                for (float side : {-1.0f, 0.0f, 1.0f}) {
                    projectiles.push_back({x, y - Radius, side * 1.5f + direction * 0.6f, -4.6f, 200, 0.12f,
                        ProjectileType::Gear});
                }
                events.fired = true;
            }
            if (timer >= AlarmTime) {
                enter(BossState::Walk);
            }
            break;
        case BossState::Dying:
            fall(level);
            events.exploded = timer % 12 == 1;
            if (timer >= DyingTime) {
                enter(BossState::Dead);
            }
            break;
        default:
            break;
    }
}
