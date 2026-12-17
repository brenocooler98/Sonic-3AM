#include "Intro.hpp"

#include "EnemyArt.hpp"
#include "Hud.hpp"

#include <algorithm>
#include <cmath>

namespace {
constexpr int AlarmTime = 200;
constexpr int WakeTime = 250;
constexpr int LandTime = 300;
constexpr int EscapeTime = 350;
constexpr int PointTime = 400;
constexpr int ChaseTime = 480;
constexpr int FadeTime = 540;
constexpr int EndTime = 580;
constexpr float FloorY = 196.0f;
constexpr float BedY = 158.0f;
const Color Red{255, 74, 74, 255};

float progress(int time, int start, int end) {
    return std::clamp(static_cast<float>(time - start) / (end - start), 0.0f, 1.0f);
}
}

void Intro::start(bool endingScene) {
    time = 0;
    ending = endingScene;
}

bool Intro::update(bool skip, const Audio& audio) {
    ++time;
    if (ending) {
        return skip && time > 90;
    }
    if (time >= AlarmTime && time < EscapeTime && (time - AlarmTime) % 24 < 12 && (time - AlarmTime) % 6 == 0) {
        audio.play(SoundId::Alarm);
    }
    if (time == WakeTime || time == EscapeTime || time == ChaseTime) {
        audio.play(SoundId::Jump);
    }
    if (time == ChaseTime + 24) {
        audio.play(SoundId::Release);
    }
    return time >= EndTime || (skip && time > 20);
}

void Intro::draw(const SpriteSheet& player, float width, float height) const {
    float middle = std::floor(width * 0.5f);
    float bedLeft = middle - 130.0f;
    float tableX = middle + 84.0f;
    bool alarm = !ending && time >= AlarmTime;

    DrawRectangleRec({0, 0, width, height}, {26, 30, 62, 255});
    for (float x = 0; x < width; x += 48.0f) {
        DrawRectangleRec({x, 0, 24, FloorY}, {31, 36, 73, 255});
    }
    DrawRectangleRec({0, FloorY - 12, width, 12}, {40, 46, 84, 255});
    DrawRectangleRec({0, FloorY, width, height - FloorY}, {66, 42, 40, 255});
    DrawRectangleRec({0, FloorY, width, 2}, {96, 64, 52, 255});

    DrawRectangleRec({middle - 62, 26, 108, 84}, {80, 54, 48, 255});
    DrawRectangleRec({middle - 56, 32, 96, 72}, {14, 18, 46, 255});
    DrawCircleV({middle + 12, 56}, 15, {206, 222, 255, 255});
    DrawCircleV({middle + 18, 52}, 12, {14, 18, 46, 255});
    for (int star = 0; star < 8; ++star) {
        bool bright = (time / 20 + star) % 5 != 0;
        DrawRectangleRec({middle - 50 + (star * 37) % 84, 38.0f + (star * 23) % 60, 1, 1},
            bright ? RAYWHITE : Color{90, 100, 150, 255});
    }
    DrawRectangleRec({middle - 10, 32, 3, 72}, {80, 54, 48, 255});

    DrawRectangleRec({tableX - 24, 152, 48, 5}, {126, 82, 60, 255});
    DrawRectangleRec({tableX - 20, 157, 40, FloorY - 157}, {92, 58, 46, 255});
    DrawRectangleRec({tableX - 15, 164, 30, 12}, {110, 70, 54, 255});
    DrawCircleV({tableX, 170}, 2, {230, 188, 92, 255});

    DrawRectangleRec({bedLeft - 8, 118, 10, FloorY - 118}, {110, 68, 50, 255});
    DrawRectangleRec({bedLeft + 160, 140, 8, FloorY - 140}, {110, 68, 50, 255});
    DrawRectangleRec({bedLeft, 178, 162, 10}, {92, 58, 46, 255});
    DrawRectangleRec({bedLeft + 2, BedY, 158, 22}, {168, 176, 206, 255});
    DrawRectangleRounded({bedLeft + 5, BedY - 9, 38, 14}, 0.7f, 6, {214, 220, 240, 255});

    float sonicX = bedLeft + 44.0f;
    float breath = std::sin(time * 0.05f) * 1.5f;
    if (ending || time < WakeTime) {
        if (!player.draw("sleep", time, {sonicX, BedY - 5}, 20.0f, false, -90.0f)) {
            DrawCircleV({sonicX - 12, BedY - 10}, 9, {64, 190, 150, 255});
        }
        DrawRectangleRounded({sonicX + 1, BedY - 23 - breath, 108, 45 + breath}, 0.35f, 6, {62, 84, 156, 255});
        DrawRectangleRounded({sonicX + 1, BedY - 23 - breath, 14, 45 + breath}, 0.5f, 6, {176, 194, 238, 255});
        for (int i = 0; i < 3 && !alarm; ++i) {
            float phase = std::fmod(time + i * 30.0f, 90.0f) / 90.0f;
            float letterX = sonicX - 4 + phase * 26 + std::sin(phase * 9.0f) * 3.0f;
            int size = phase > 0.5f ? 20 : 10;
            DrawText("z", static_cast<int>(letterX), static_cast<int>(BedY - 32 - phase * 44), size,
                Fade(WHITE, (1.0f - phase) * 0.9f));
        }
    } else {
        DrawRectangleRounded({sonicX + 30, BedY - 8, 82, 30}, 0.4f, 6, {62, 84, 156, 255});
        DrawRectangleRounded({sonicX + 30, BedY - 8, 12, 30}, 0.5f, 6, {176, 194, 238, 255});
        float x = sonicX + 10.0f;
        float y = BedY - 20.0f;
        const char* pose = "idle";
        int pace = time;
        if (time < LandTime) {
            y -= std::sin(progress(time, WakeTime, LandTime) * PI) * 46.0f;
            pose = "scream";
        } else if (time >= PointTime && time < ChaseTime) {
            pose = "point";
        } else if (time >= ChaseTime) {
            float jump = progress(time, ChaseTime, ChaseTime + 24);
            x += jump * 118.0f;
            y += jump * (FloorY - BedY) - std::sin(jump * PI) * 34.0f;
            pose = jump < 1.0f ? "roll" : "run";
            x += std::max(time - ChaseTime - 24, 0) * 7.0f;
            pace = time * 4;
        }
        if (!player.draw(pose, pace, {x, y}, 20.0f, false, 0.0f)) {
            DrawCircleV({x, y + 8}, 12, {64, 190, 150, 255});
        }
    }

    Vector2 clock{tableX, 139};
    bool walking = !ending && time >= EscapeTime;
    if (walking) {
        float jump = progress(time, EscapeTime, EscapeTime + 26);
        clock.x += jump * 40.0f + std::max(time - EscapeTime - 26, 0) * 3.4f;
        clock.y += jump * (FloorY - 152.0f) - std::sin(jump * PI) * 30.0f;
    } else if (alarm) {
        clock.x += std::sin(time * 1.9f) * 2.5f;
        clock.y -= std::fabs(std::sin(time * 0.8f)) * 2.0f;
        for (int i = 0; i < 3; ++i) {
            float radius = 16.0f + std::fmod(time + i * 8.0f, 24.0f);
            DrawCircleLinesV(clock, radius, Fade(Red, 1.0f - (radius - 16.0f) / 24.0f));
        }
    }
    EnemyArt::drawClock(clock, time, walking);

    if (alarm && time < EscapeTime) {
        BeginBlendMode(BLEND_ADDITIVE);
        float pulse = 0.5f + 0.5f * std::sin(time * 0.26f);
        DrawCircleGradient(static_cast<int>(tableX), 139, 190,
            {static_cast<unsigned char>(40 + pulse * 70), 12, 14, 255}, BLACK);
        EndBlendMode();
    }

    DrawRectangleRec({0, 0, width, 16}, BLACK);
    DrawRectangleRec({0, height - 28, width, 28}, BLACK);
    if (ending) {
        Hud::drawTextCentered("GOOD NIGHT!", middle, height - 19, {255, 236, 32, 255});
    } else if (time < PointTime) {
        bool show = !alarm || time % 24 < 16;
        if (show) {
            Hud::drawTextCentered(alarm ? "3:00 AM" : "2:59 AM", middle, height - 19, alarm ? Red : WHITE);
        }
    } else {
        Hud::drawTextCentered("CATCH THAT CLOCK!", middle, height - 19, {255, 236, 32, 255});
    }
    float fade = std::max(1.0f - progress(time, 0, 40), ending ? 0.0f : progress(time, FadeTime, EndTime - 4));
    DrawRectangleRec({0, 0, width, height}, Fade(BLACK, fade));
}
