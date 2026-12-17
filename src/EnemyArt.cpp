#include "EnemyArt.hpp"

#include <algorithm>
#include <cmath>

namespace {
const Color BellGold{255, 206, 64, 255};

void drawMoth(const Enemy& enemy, int tick) {
    float flap = std::fabs(std::sin(tick * 0.35f)) * 9.0f + 3.0f;
    const Color wing{196, 178, 150, 255};
    const Color edge{140, 118, 104, 255};
    int x = static_cast<int>(enemy.x);
    int y = static_cast<int>(enemy.y);
    for (int side : {-1, 1}) {
        DrawEllipse(x + side * 7, y - 2, 8.0f, flap, edge);
        DrawEllipse(x + side * 7, y - 2, 6.0f, std::max(flap - 2.0f, 1.0f), wing);
        DrawCircle(x + side * 7, y - 2, 2.0f, {104, 70, 88, 255});
        DrawLineEx({enemy.x + side * 1.0f, enemy.y - 7}, {enemy.x + side * 5.0f, enemy.y - 13}, 1.0f, edge);
    }
    DrawEllipse(x, y, 3.5f, 8.0f, {118, 92, 84, 255});
    DrawCircle(x - 2, y - 5, 1.8f, {255, 70, 70, 255});
    DrawCircle(x + 2, y - 5, 1.8f, {255, 70, 70, 255});
}

void drawSlipper(const Enemy& enemy) {
    float side = enemy.direction;
    float x = enemy.x;
    float y = enemy.y + (enemy.airborne ? 0.0f : 1.0f);
    const Color fur{232, 138, 176, 255};
    const Color dark{176, 88, 130, 255};
    int ix = static_cast<int>(x);
    int iy = static_cast<int>(y);
    DrawRectangleRounded({x - 15, y + 4, 30, 5}, 0.8f, 4, {110, 72, 92, 255});
    DrawEllipse(ix - static_cast<int>(side * 3), iy + 1, 13.0f, 5.0f, dark);
    DrawEllipse(ix + static_cast<int>(side * 5), iy - 1, 10.0f, 8.0f, fur);
    float ear = enemy.airborne ? 5.0f : 0.0f;
    DrawLineEx({x + side * 1, y - 6}, {x - side * (3 + ear), y - 18 + ear}, 4.0f, fur);
    DrawLineEx({x + side * 6, y - 7}, {x + side * (4 - ear), y - 19 + ear}, 4.0f, fur);
    DrawCircleV({x + side * 8, y - 3}, 2.6f, RAYWHITE);
    DrawCircleV({x + side * 9, y - 3}, 1.3f, BLACK);
    DrawRectangleRec({x + side * 10 - 2, y + 2, 4, 3}, RAYWHITE);
}

void drawToaster(const Enemy& enemy) {
    bool ready = enemy.timer > 90;
    float shake = ready ? std::sin(enemy.timer * 1.4f) * 1.0f : 0.0f;
    float x = enemy.x + shake;
    float y = enemy.y;
    if (ready) {
        float rise = std::min((enemy.timer - 90) * 0.2f, 6.0f);
        DrawRectangleRounded({x - 8, y - 11 - rise, 16, 10}, 0.5f, 4, {214, 150, 84, 255});
    }
    DrawRectangleRounded({x - 15, y - 10, 30, 21}, 0.4f, 4, {122, 134, 150, 255});
    DrawRectangleRounded({x - 13, y - 8, 26, 6}, 0.5f, 4, {186, 198, 210, 255});
    DrawRectangleRec({x - 10, y - 11, 20, 2}, {44, 48, 58, 255});
    DrawRectangleRec({x - 13, y + 10, 5, 3}, {44, 48, 58, 255});
    DrawRectangleRec({x + 8, y + 10, 5, 3}, {44, 48, 58, 255});
    float look = enemy.direction * 1.5f;
    for (float eye : {-5.0f, 5.0f}) {
        DrawCircleV({x + eye, y + 2}, 3.6f, ready ? Color{255, 150, 90, 255} : RAYWHITE);
        DrawCircleV({x + eye + look, y + 2}, 1.6f, BLACK);
        DrawLineEx({x + eye * 1.7f, y - 4}, {x + eye * 0.4f, y - 1}, 1.5f, BLACK);
    }
}
}

void EnemyArt::drawClock(Vector2 center, int tick, bool walking) {
    float step = walking ? std::sin(tick * 0.3f) * 3.0f : 0.0f;
    DrawRectangleRec({center.x - 7, center.y + 8 - std::max(step, 0.0f), 4, 5}, DARKGRAY);
    DrawRectangleRec({center.x + 3, center.y + 8 - std::max(-step, 0.0f), 4, 5}, DARKGRAY);
    DrawCircleV({center.x - 7, center.y - 9}, 4.5f, BellGold);
    DrawCircleV({center.x + 7, center.y - 9}, 4.5f, BellGold);
    DrawCircleV(center, 11, {190, 54, 70, 255});
    DrawCircleV(center, 8, RAYWHITE);
    DrawLineEx(center, {center.x + 5, center.y}, 1.5f, BLACK);
    DrawLineEx(center, {center.x, center.y - 6}, 1.5f, BLACK);
    if (walking) {
        DrawLineEx({center.x - 7, center.y - 5}, {center.x - 2, center.y - 3}, 1.5f, BLACK);
        DrawLineEx({center.x + 7, center.y - 5}, {center.x + 2, center.y - 3}, 1.5f, BLACK);
    }
}

void EnemyArt::draw(const Enemy& enemy, const SpriteSheet& sprites, int tick) {
    static constexpr const char* Names[] = {"clock", "moth", "slipper", "toaster"};
    Vector2 center{enemy.x, enemy.y};
    const char* name = Names[static_cast<int>(enemy.type)];
    if (sprites.draw(name, tick, center, enemy.halfHeight(), enemy.direction < 0.0f, 0.0f)) {
        return;
    }
    if (enemy.type == EnemyType::Moth) {
        drawMoth(enemy, tick);
    } else if (enemy.type == EnemyType::Slipper) {
        drawSlipper(enemy);
    } else if (enemy.type == EnemyType::Toaster) {
        drawToaster(enemy);
    } else {
        drawClock({enemy.x + std::sin(tick * 0.9f) * 1.2f, enemy.y}, tick, true);
    }
}

void EnemyArt::drawProjectile(const Projectile& shot, const SpriteSheet& sprites, int tick) {
    static constexpr const char* Names[] = {"toast", "gear", "shockwave"};
    float rotation = shot.type == ProjectileType::Shockwave ? 0.0f : tick * 8.0f;
    if (sprites.draw(Names[static_cast<int>(shot.type)], tick, {shot.x, shot.y}, 5.0f, shot.velocityX < 0.0f, rotation)) {
        return;
    }
    if (shot.type == ProjectileType::Gear) {
        for (int tooth = 0; tooth < 3; ++tooth) {
            DrawRectanglePro({shot.x, shot.y, 15, 4}, {7.5f, 2}, rotation + tooth * 60.0f, {196, 142, 52, 255});
        }
        DrawCircleV({shot.x, shot.y}, 5.5f, BellGold);
        DrawCircleV({shot.x, shot.y}, 2, {92, 62, 40, 255});
    } else if (shot.type == ProjectileType::Shockwave) {
        float rise = 9.0f + std::sin(tick * 0.7f) * 4.0f;
        DrawTriangle({shot.x, shot.y + 7 - rise * 1.5f}, {shot.x - 9, shot.y + 7}, {shot.x + 9, shot.y + 7},
            {255, 130, 70, 255});
        DrawTriangle({shot.x, shot.y + 7 - rise}, {shot.x - 5, shot.y + 7}, {shot.x + 5, shot.y + 7},
            {255, 236, 150, 255});
    } else {
        DrawRectanglePro({shot.x, shot.y, 13, 12}, {6.5f, 6.0f}, rotation, {150, 92, 50, 255});
        DrawRectanglePro({shot.x, shot.y, 9, 8}, {4.5f, 4.0f}, rotation, {232, 180, 108, 255});
    }
}

void EnemyArt::drawBoss(const Boss& boss, int tick) {
    if (boss.state == BossState::Waiting || boss.state == BossState::Dead) {
        return;
    }
    bool alarm = boss.state == BossState::Alarm;
    bool dying = boss.state == BossState::Dying;
    float squash = boss.state == BossState::Crouch ? 7.0f : 0.0f;
    float shake = alarm || dying ? std::sin(tick * 1.7f) * 3.0f : 0.0f;
    Vector2 center{boss.x + shake, boss.y + squash};
    float step = boss.state == BossState::Walk ? std::sin(tick * 0.22f) * 5.0f : 0.0f;
    bool blink = boss.flash > 0 && tick % 6 < 3;
    Color body = blink ? RAYWHITE : boss.angry() ? Color{206, 34, 44, 255} : Color{166, 44, 66, 255};
    const Color metal{70, 64, 84, 255};

    DrawRectangleRec({center.x - 20, center.y + 26 - std::max(step, 0.0f), 11, 14 - squash}, metal);
    DrawRectangleRec({center.x + 9, center.y + 26 - std::max(-step, 0.0f), 11, 14 - squash}, metal);
    DrawLineEx({center.x, center.y - 30}, {center.x, center.y - 42}, 3, metal);
    for (float side : {-1.0f, 1.0f}) {
        DrawCircleV({center.x + side * 20, center.y - 27}, 12, {196, 142, 52, 255});
        DrawCircleV({center.x + side * 20, center.y - 28}, 9.5f, BellGold);
    }
    DrawCircleV({center.x + (alarm ? std::sin(tick * 1.2f) * 9.0f : 0.0f), center.y - 42}, 4.5f, metal);
    DrawCircleV(center, 30, body);
    DrawCircleV(center, 24, {244, 238, 218, 255});
    for (int hour = 0; hour < 12; ++hour) {
        float angle = hour * PI / 6.0f;
        DrawCircleV({center.x + std::cos(angle) * 20.5f, center.y + std::sin(angle) * 20.5f}, 1.4f, metal);
    }
    for (float side : {-1.0f, 1.0f}) {
        Vector2 eye{center.x + side * 8.5f, center.y - 4};
        DrawCircleV(eye, 6, RAYWHITE);
        DrawCircleLinesV(eye, 6, metal);
        DrawCircleV({eye.x + boss.direction * 2.0f, eye.y + 1}, 2.5f, {200, 30, 40, 255});
        DrawLineEx({center.x + side * 16, center.y - 14}, {center.x + side * 3, center.y - 8}, 3, metal);
    }
    DrawRectangleRounded({center.x - 10, center.y + 6, 20, alarm ? 12.0f : 6.0f}, 0.5f, 4, {70, 20, 30, 255});
    for (float tooth : {-8.0f, -2.0f, 4.0f}) {
        DrawRectangleRec({center.x + tooth, center.y + 6, 4, 3}, RAYWHITE);
    }
    if (dying) {
        for (int i = 0; i < 5; ++i) {
            float phase = std::fmod(tick * 1.0f + i * 11.0f, 30.0f) / 30.0f;
            Vector2 blast{boss.x + std::sin(i * 2.4f + tick / 30) * 30.0f, boss.y + std::cos(i * 3.1f + tick / 30) * 28.0f};
            DrawCircleV(blast, 4.0f + phase * 14.0f, Fade({255, 170, 60, 255}, 1.0f - phase));
            DrawCircleV(blast, 2.0f + phase * 7.0f, Fade({255, 246, 200, 255}, 1.0f - phase));
        }
    }
}
