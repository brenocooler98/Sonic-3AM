#include "Hud.hpp"

#include <algorithm>
#include <array>
#include <map>

namespace {
using Glyph = std::array<const char*, 10>;

const Color LabelYellow{255, 236, 32, 255};
const Color LabelRed{255, 48, 48, 255};

const std::map<char, Glyph> Glyphs = {
    {'0', {".#####.", "#######", "##...##", "##...##", "##...##", "##...##", "##...##", "##...##", "#######", ".#####."}},
    {'1', {"..###..", ".####..", ".####..", "...##..", "...##..", "...##..", "...##..", "...##..", ".######", ".######"}},
    {'2', {".#####.", "#######", "##...##", ".....##", "...####", ".####..", "###....", "##.....", "#######", "#######"}},
    {'3', {".#####.", "#######", "##...##", ".....##", "..####.", "..####.", ".....##", "##...##", "#######", ".#####."}},
    {'4', {"....##.", "...###.", "..####.", ".##.##.", "##..##.", "#######", "#######", "....##.", "....##.", "....##."}},
    {'5', {"#######", "#######", "##.....", "######.", "#######", ".....##", ".....##", "##...##", "#######", ".#####."}},
    {'6', {".#####.", "#######", "##.....", "##.....", "######.", "#######", "##...##", "##...##", "#######", ".#####."}},
    {'7', {"#######", "#######", ".....##", "....##.", "....##.", "...##..", "...##..", "..##...", "..##...", "..##..."}},
    {'8', {".#####.", "#######", "##...##", "##...##", ".#####.", "#######", "##...##", "##...##", "#######", ".#####."}},
    {'9', {".#####.", "#######", "##...##", "##...##", "#######", ".######", ".....##", ".....##", "#######", ".#####."}},
    {':', {".......", ".......", "..##...", "..##...", ".......", ".......", "..##...", "..##...", ".......", "......."}},
    {'A', {"..###..", ".#####.", "##...##", "##...##", "##...##", "#######", "#######", "##...##", "##...##", "##...##"}},
    {'B', {"######.", "#######", "##...##", "##...##", "######.", "#######", "##...##", "##...##", "#######", "######."}},
    {'C', {".#####.", "#######", "##...##", "##.....", "##.....", "##.....", "##.....", "##...##", "#######", ".#####."}},
    {'D', {"#####..", "######.", "##..###", "##...##", "##...##", "##...##", "##...##", "##..###", "######.", "#####.."}},
    {'E', {"#######", "#######", "##.....", "##.....", "######.", "######.", "##.....", "##.....", "#######", "#######"}},
    {'G', {".#####.", "#######", "##...##", "##.....", "##.....", "##.####", "##.####", "##...##", "#######", ".#####."}},
    {'H', {"##...##", "##...##", "##...##", "##...##", "#######", "#######", "##...##", "##...##", "##...##", "##...##"}},
    {'I', {".######", ".######", "...##..", "...##..", "...##..", "...##..", "...##..", "...##..", ".######", ".######"}},
    {'L', {"##.....", "##.....", "##.....", "##.....", "##.....", "##.....", "##.....", "##.....", "#######", "#######"}},
    {'M', {"##...##", "###.###", "#######", "#######", "##.#.##", "##.#.##", "##...##", "##...##", "##...##", "##...##"}},
    {'N', {"##...##", "###..##", "###..##", "####.##", "####.##", "##.####", "##.####", "##..###", "##..###", "##...##"}},
    {'O', {".#####.", "#######", "##...##", "##...##", "##...##", "##...##", "##...##", "##...##", "#######", ".#####."}},
    {'P', {"######.", "#######", "##...##", "##...##", "##...##", "#######", "######.", "##.....", "##.....", "##....."}},
    {'R', {"######.", "#######", "##...##", "##...##", "#######", "######.", "##.##..", "##..##.", "##...##", "##...##"}},
    {'S', {".#####.", "#######", "##...##", "##.....", "######.", ".######", ".....##", "##...##", "#######", ".#####."}},
    {'T', {"#######", "#######", "..##...", "..##...", "..##...", "..##...", "..##...", "..##...", "..##...", "..##..."}},
    {'U', {"##...##", "##...##", "##...##", "##...##", "##...##", "##...##", "##...##", "##...##", "#######", ".#####."}},
    {'V', {"##...##", "##...##", "##...##", "##...##", "##...##", "##...##", "##...##", ".##.##.", ".#####.", "..###.."}}
};

constexpr float Advance = 8.0f;

void drawGlyphs(const std::string& text, float x, float y, Color color) {
    for (char letter : text) {
        auto found = Glyphs.find(letter);
        if (found != Glyphs.end()) {
            for (size_t row = 0; row < found->second.size(); ++row) {
                const char* line = found->second[row];
                for (int start = 0; line[start] != 0;) {
                    int end = start;
                    while (line[end] == '#') {
                        ++end;
                    }
                    if (end > start) {
                        DrawRectangleRec({x + start, y + row, static_cast<float>(end - start), 1.0f}, color);
                    }
                    start = std::max(end, start + 1);
                }
            }
        }
        x += Advance;
    }
}
}

float Hud::textWidth(const std::string& text) {
    return text.empty() ? 0.0f : text.size() * Advance - 1.0f;
}

void Hud::drawText(const std::string& text, float x, float y, Color color) {
    Color shadow = BLACK;
    shadow.a = color.a;
    drawGlyphs(text, x + 1.0f, y, shadow);
    drawGlyphs(text, x + 1.0f, y + 1.0f, shadow);
    drawGlyphs(text, x, y + 1.0f, shadow);
    drawGlyphs(text, x, y, color);
}

void Hud::drawTextRight(const std::string& text, float right, float y, Color color) {
    drawText(text, right - textWidth(text), y, color);
}

void Hud::drawTextCentered(const std::string& text, float centerX, float y, Color color) {
    drawText(text, static_cast<float>(static_cast<int>(centerX - textWidth(text) * 0.5f)), y, color);
}

void Hud::draw(const HudState& state, const SpriteSheet& playerSprites, float viewHeight) {
    constexpr float Left = 16.0f;
    constexpr float Top = 12.0f;
    constexpr float Line = 16.0f;
    bool flash = state.tick % 16 < 8;
    Color timeColor = state.seconds >= 540 && flash ? LabelRed : LabelYellow;
    Color ringColor = state.rings == 0 && flash ? LabelRed : LabelYellow;

    drawText("SCORE", Left, Top, LabelYellow);
    drawTextRight(std::to_string(state.score), Left + 95.0f, Top, WHITE);
    drawText("TIME", Left, Top + Line, timeColor);
    drawTextRight(TextFormat("%d:%02d", state.seconds / 60, state.seconds % 60), Left + 71.0f, Top + Line, WHITE);
    drawText("RINGS", Left, Top + Line * 2.0f, ringColor);
    drawTextRight(std::to_string(state.rings), Left + 71.0f, Top + Line * 2.0f, WHITE);

    float bottom = viewHeight - 12.0f;
    if (!playerSprites.draw("life", 0, {Left + 12.0f, bottom}, 0.0f, false, 0.0f)) {
        DrawCircleV({Left + 12.0f, bottom - 8.0f}, 8.0f, {64, 190, 150, 255});
    }
    float textLeft = Left + 30.0f;
    DrawText("SONIC", static_cast<int>(textLeft) + 1, static_cast<int>(bottom) - 20, 10, BLACK);
    DrawText("SONIC", static_cast<int>(textLeft), static_cast<int>(bottom) - 21, 10, LabelYellow);
    DrawText("x", static_cast<int>(textLeft) + 1, static_cast<int>(bottom) - 9, 10, BLACK);
    DrawText("x", static_cast<int>(textLeft), static_cast<int>(bottom) - 10, 10, WHITE);
    drawTextRight(std::to_string(state.lives), textLeft + 31.0f, bottom - 10.0f, WHITE);
}
