#include "Enemy.hpp"

#include "Level.hpp"

#include <algorithm>
#include <cmath>

namespace {
constexpr int HopDelay = 38;
constexpr int ToastDelay = 130;
constexpr float ToastRange = 210.0f;
}

float Enemy::halfWidth() const {
    switch (type) {
        case EnemyType::Moth: return 9.0f;
        case EnemyType::Slipper: return 13.0f;
        case EnemyType::Toaster: return 14.0f;
        default: return 10.0f;
    }
}

float Enemy::halfHeight() const {
    switch (type) {
        case EnemyType::Moth: return 7.0f;
        case EnemyType::Slipper: return 8.0f;
        case EnemyType::Toaster: return 12.0f;
        default: return 13.0f;
    }
}

float Enemy::standingY(const Level& level) const {
    return (onFloor ? level.floorAt(x) : baseY) - halfHeight();
}

void Enemy::patrol(float speed) {
    x += direction * speed;
    if (x <= minX || x >= maxX) {
        x = std::clamp(x, minX, maxX);
        direction = x <= minX ? 1.0f : -1.0f;
    }
}

void Enemy::update(const Level& level, float playerX, std::vector<Projectile>& projectiles) {
    ++timer;
    if (type == EnemyType::Clock) {
        patrol(0.6f);
        y = standingY(level);
    } else if (type == EnemyType::Moth) {
        patrol(1.0f);
        y = baseY + std::sin(timer * 0.05f) * 24.0f;
    } else if (type == EnemyType::Slipper) {
        if (!airborne) {
            y = standingY(level);
            if (timer < HopDelay) {
                return;
            }
            if (std::fabs(playerX - x) < 160.0f && x > minX && x < maxX) {
                direction = playerX < x ? -1.0f : 1.0f;
            }
            airborne = true;
            velocityY = -4.2f;
        }
        patrol(1.4f);
        y += velocityY;
        velocityY += 0.21875f;
        float standing = standingY(level);
        if (velocityY > 0.0f && y >= standing) {
            y = standing;
            airborne = false;
            timer = 0;
        }
    } else {
        y = standingY(level);
        direction = playerX < x ? -1.0f : 1.0f;
        if (std::fabs(playerX - x) > ToastRange) {
            timer = std::min(timer, ToastDelay - 40);
        } else if (timer >= ToastDelay) {
            timer = 0;
            projectiles.push_back({x, y - halfHeight(), direction * 1.7f, -4.0f});
        }
    }
}
