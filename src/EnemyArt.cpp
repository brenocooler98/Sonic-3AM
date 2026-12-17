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

void EnemyArt::drawToast(const Projectile& toast, const SpriteSheet& sprites, int tick) {
    if (sprites.draw("toast", tick, {toast.x, toast.y}, 5.0f, false, tick * 8.0f)) {
        return;
    }
    DrawRectanglePro({toast.x, toast.y, 13, 12}, {6.5f, 6.0f}, tick * 8.0f, {150, 92, 50, 255});
    DrawRectanglePro({toast.x, toast.y, 9, 8}, {4.5f, 4.0f}, tick * 8.0f, {232, 180, 108, 255});
}
