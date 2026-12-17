#include "Player.hpp"

#include <algorithm>
#include <cmath>

namespace {
constexpr float Pi = 3.14159265358979f;
constexpr float Acceleration = 0.046875f;
constexpr float Deceleration = 0.5f;
constexpr float Friction = 0.046875f;
constexpr float TopSpeed = 6.0f;
constexpr float MaxSpeed = 16.0f;
constexpr float AirAcceleration = 0.09375f;
constexpr float Gravity = 0.21875f;
constexpr float HurtGravity = 0.1875f;
constexpr float JumpForce = 6.5f;
constexpr float JumpRelease = 4.0f;
constexpr float SlopeRunning = 0.125f;
constexpr float SlopeRollingUp = 0.078125f;
constexpr float SlopeRollingDown = 0.3125f;
constexpr float RollFriction = 0.0234375f;
constexpr float RollDeceleration = 0.125f;
constexpr float SlipSpeed = 2.5f;
constexpr float StickDistance = 14.0f;

float sign(float value) {
    return value < 0.0f ? -1.0f : 1.0f;
}

float approachZero(float value, float amount) {
    return std::fabs(value) <= amount ? 0.0f : value - sign(value) * amount;
}

float wrapAngle(float value) {
    while (value > Pi) {
        value -= Pi * 2.0f;
    }
    while (value <= -Pi) {
        value += Pi * 2.0f;
    }
    return value;
}

struct Surface {
    float distance;
    float angle;
};

Surface findSurface(const Level& level, const Probe& probe, float angle) {
    const float limit = Player::HalfHeight + 16.0f;
    const float forwardX = std::cos(angle);
    const float forwardY = -std::sin(angle);
    const float downX = -forwardY;
    const float downY = forwardX;
    const float offsetX = forwardX * Player::HalfWidth;
    const float offsetY = forwardY * Player::HalfWidth;
    float back = level.cast(probe.centerX - offsetX, probe.centerY - offsetY, downX, downY, limit, probe);
    float front = level.cast(probe.centerX + offsetX, probe.centerY + offsetY, downX, downY, limit, probe);
    bool bothHit = back <= limit && front <= limit;
    bool continuous = std::fabs(back - front) < Player::HalfWidth * 2.0f;
    float slope = bothHit && continuous ? std::atan2(back - front, Player::HalfWidth * 2.0f) : 0.0f;
    return {std::min(back, front), wrapAngle(angle + slope)};
}
}

void Player::spawn(Point point) {
    *this = Player();
    x = point.x;
    y = point.y;
}

int Player::mode() const {
    int quadrant = static_cast<int>(std::lround(angle / (Pi * 0.5f)));
    return (quadrant % 4 + 4) % 4;
}

Probe Player::probe(int probeMode) const {
    return {x, y, layer, probeMode};
}

bool Player::attacking() const {
    return rolling || charging;
}

void Player::update(const Input& input, const Level& level) {
    events = PlayerEvents();
    skidding = false;
    crouching = false;
    if (invulnerable > 0 && !hurt) {
        --invulnerable;
    }
    if (grounded) {
        updateGround(input, level);
    } else {
        float previousX = x;
        updateAir(input, level);
        updateLayer(level, previousX);
    }
}

void Player::updateGround(const Input& input, const Level& level) {
    if (charging) {
        spinCharge -= std::floor(spinCharge * 8.0f) / 256.0f;
        if (!input.down) {
            charging = false;
            rolling = true;
            groundSpeed = (8.0f + std::floor(spinCharge) * 0.5f) * (facingRight ? 1.0f : -1.0f);
            events.released = true;
        } else if (input.jumpPressed) {
            spinCharge = std::min(spinCharge + 2.0f, 8.0f);
            events.charged = true;
        }
    } else if (input.down && std::fabs(groundSpeed) < 0.5f && std::fabs(angle) < 0.4f && !rolling) {
        crouching = true;
        if (input.jumpPressed) {
            charging = true;
            spinCharge = 0.0f;
            groundSpeed = 0.0f;
            events.charged = true;
        }
    } else if (input.jumpPressed) {
        velocityX = groundSpeed * std::cos(angle) - JumpForce * std::sin(angle);
        velocityY = -groundSpeed * std::sin(angle) - JumpForce * std::cos(angle);
        detach();
        rolling = true;
        jumping = true;
        events.jumped = true;
        return;
    }

    if (!charging) {
        float slope = SlopeRunning;
        if (rolling) {
            bool uphill = groundSpeed * std::sin(angle) >= 0.0f;
            slope = uphill ? SlopeRollingUp : SlopeRollingDown;
        }
        float force = slope * std::sin(angle);
        if (rolling || groundSpeed != 0.0f || std::fabs(force) >= 0.05078125f) {
            groundSpeed -= force;
        }
        if (rolling) {
            rollOnGround(input);
        } else {
            moveOnGround(input);
        }
    }

    groundSpeed = std::clamp(groundSpeed, -MaxSpeed, MaxSpeed);
    int steps = std::max(1, static_cast<int>(std::ceil(std::fabs(groundSpeed) / 4.0f)));
    for (int i = 0; i < steps && grounded; ++i) {
        float stepX = x;
        velocityX = groundSpeed * std::cos(angle);
        velocityY = -groundSpeed * std::sin(angle);
        x += velocityX / steps;
        y += velocityY / steps;
        pushFromWalls(level);
        attachToGround(level);
        updateLayer(level, stepX);
    }

    if (!grounded) {
        return;
    }
    if (controlLock > 0) {
        --controlLock;
    } else if (std::fabs(groundSpeed) < SlipSpeed && std::fabs(angle) > Pi * 0.25f) {
        controlLock = 30;
        if (std::fabs(angle) >= Pi * 0.49f) {
            detach();
        }
    }
}

void Player::moveOnGround(const Input& input) {
    float direction = 0.0f;
    if (controlLock == 0 && !crouching && input.left != input.right) {
        direction = input.right ? 1.0f : -1.0f;
    }
    if (direction != 0.0f) {
        if (groundSpeed * direction < 0.0f) {
            skidding = std::fabs(groundSpeed) > 2.5f;
            groundSpeed += direction * Deceleration;
            if (groundSpeed * direction >= 0.0f) {
                groundSpeed = direction * Deceleration;
            }
        } else {
            facingRight = direction > 0.0f;
            if (std::fabs(groundSpeed) < TopSpeed) {
                groundSpeed = direction * std::min(std::fabs(groundSpeed) + Acceleration, TopSpeed);
            }
        }
    } else {
        groundSpeed = approachZero(groundSpeed, Friction);
    }
    if (input.down && std::fabs(groundSpeed) >= 0.5f) {
        rolling = true;
        events.rolled = true;
    }
}

void Player::rollOnGround(const Input& input) {
    groundSpeed = approachZero(groundSpeed, RollFriction);
    if (controlLock == 0 && input.left != input.right) {
        float direction = input.right ? 1.0f : -1.0f;
        if (groundSpeed * direction < 0.0f) {
            groundSpeed = approachZero(groundSpeed, RollDeceleration);
        }
    }
    if (std::fabs(groundSpeed) < 0.5f && std::fabs(angle) < 0.2f) {
        rolling = false;
    }
}

void Player::updateAir(const Input& input, const Level& level) {
    if (jumping && !input.jump && velocityY < -JumpRelease) {
        velocityY = -JumpRelease;
    }
    if (!hurt && input.left != input.right) {
        float direction = input.right ? 1.0f : -1.0f;
        facingRight = input.right;
        if (velocityX * direction < TopSpeed) {
            velocityX = direction * std::min(velocityX * direction + AirAcceleration, TopSpeed);
        }
    }
    if (!hurt && velocityY < 0.0f && velocityY > -4.0f) {
        velocityX -= velocityX / 32.0f;
    }
    x += velocityX;
    y += velocityY;
    velocityY = std::min(velocityY + (hurt ? HurtGravity : Gravity), MaxSpeed);
    angle = approachZero(angle, 0.05f);
    pushFromWalls(level);

    if (velocityY < 0.0f) {
        float ceiling = findSurface(level, probe(2), Pi).distance;
        if (ceiling < HalfHeight) {
            y += HalfHeight - ceiling;
            velocityY = 0.0f;
        }
    } else {
        land(level);
    }
}

void Player::land(const Level& level) {
    Surface surface = findSurface(level, probe(0), 0.0f);
    if (surface.distance > HalfHeight) {
        return;
    }
    y += surface.distance - HalfHeight;
    angle = surface.angle;
    float steepness = std::fabs(angle);
    if (steepness < Pi * 0.125f || std::fabs(velocityX) > std::fabs(velocityY)) {
        groundSpeed = velocityX;
    } else {
        float factor = steepness < Pi * 0.25f ? 0.5f : 1.0f;
        groundSpeed = -velocityY * factor * sign(angle);
    }
    if (hurt) {
        groundSpeed = 0.0f;
        hurt = false;
    }
    grounded = true;
    sprung = false;
    jumping = false;
    rolling = false;
    controlLock = 0;
}

void Player::pushFromWalls(const Level& level) {
    if (grounded && mode() != 0) {
        return;
    }
    Probe sides = probe(1);
    float right = level.cast(x, y, 1.0f, 0.0f, PushRadius, sides);
    float left = level.cast(x, y, -1.0f, 0.0f, PushRadius, sides);
    if (right < PushRadius) {
        x -= PushRadius - right;
        velocityX = std::min(velocityX, 0.0f);
        groundSpeed = grounded ? std::min(groundSpeed, 0.0f) : groundSpeed;
    } else if (left < PushRadius) {
        x += PushRadius - left;
        velocityX = std::max(velocityX, 0.0f);
        groundSpeed = grounded ? std::max(groundSpeed, 0.0f) : groundSpeed;
    }
}

void Player::attachToGround(const Level& level) {
    Surface surface = findSurface(level, probe(mode()), angle);
    if (surface.distance > HalfHeight + StickDistance) {
        detach();
        return;
    }
    float offset = surface.distance - HalfHeight;
    x += std::sin(angle) * offset;
    y += std::cos(angle) * offset;
    angle = surface.angle;
}

void Player::updateLayer(const Level& level, float previousX) {
    const Loop* nearest = nullptr;
    for (const Loop& loop : level.loops) {
        if (nearest == nullptr || std::fabs(x - loop.x) < std::fabs(x - nearest->x)) {
            nearest = &loop;
        }
    }
    if (nearest == nullptr) {
        return;
    }
    float reach = nearest->radius + 24.0f;
    if (x < nearest->x - reach) {
        layer = 0;
    } else if (x > nearest->x + reach) {
        layer = 1;
    } else if (grounded && y < nearest->y && (previousX - nearest->x) * (x - nearest->x) <= 0.0f && previousX != x) {
        layer = x < previousX ? 1 : 0;
    }
}

void Player::detach() {
    grounded = false;
    charging = false;
    groundSpeed = 0.0f;
}

void Player::takeHit(float sourceX) {
    detach();
    hurt = true;
    rolling = false;
    jumping = false;
    sprung = false;
    invulnerable = 120;
    velocityX = x < sourceX ? -2.0f : 2.0f;
    velocityY = -4.0f;
}

void Player::bounce() {
    if (!grounded) {
        velocityY = velocityY > 0.0f ? -velocityY : velocityY + 1.0f;
    }
}

void Player::launch(float power) {
    velocityX = grounded ? groundSpeed * std::cos(angle) : velocityX;
    detach();
    rolling = false;
    jumping = false;
    sprung = true;
    velocityY = -power;
}

void Player::repel(float sourceX) {
    detach();
    rolling = true;
    jumping = false;
    velocityX = x < sourceX ? -3.0f : 3.0f;
    velocityY = -4.5f;
}

void Player::carry(const Level& level) {
    if (!grounded || mode() != 0) {
        return;
    }
    for (const Box& box : level.boxes) {
        float previousTop = box.y - box.deltaY;
        float previousLeft = box.x - box.deltaX;
        if (box.moving() && std::fabs(y + HalfHeight - previousTop) < 4.0f && x + HalfWidth >= previousLeft &&
            x - HalfWidth <= previousLeft + box.width) {
            x += box.deltaX;
            y += box.deltaY;
            return;
        }
    }
}
