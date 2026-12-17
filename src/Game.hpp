#pragma once

#include "Audio.hpp"
#include "Controls.hpp"
#include "Level.hpp"
#include "Player.hpp"
#include "SpriteSheet.hpp"
#include "raylib.h"

class Game {
public:
    void load();
    void unload();
    void frame(float delta);

private:
    enum class Screen { Title, Playing, Paused, Cleared };

    static constexpr float ViewHeight = 240.0f;
    static constexpr float TickTime = 1.0f / 60.0f;

    Level level;
    Player player;
    Controls controls;
    Audio audio;
    SpriteSheet playerSprites;
    SpriteSheet ringSprites;
    SpriteSheet enemySprites;
    RenderTexture2D scene{};
    RenderTexture2D light{};
    Camera2D camera{};
    Screen screen = Screen::Title;
    float viewWidth = 426.0f;
    float accumulator = 0.0f;
    int tick = 0;
    int levelTicks = 0;
    int ringCount = 0;
    int respawnTimer = 0;
    int clearedTicks = 0;
    float rollRotation = 0.0f;
    float animationTime = 0.0f;

    void restart();
    void resizeView();
    void update();
    void updatePlayer();
    void updateRings();
    void updateEnemies();
    void updateCamera(bool snap);
    void damage(float sourceX);

    void drawScene();
    void drawRoom() const;
    void drawFurniture() const;
    void drawFloor() const;
    void drawLoops(bool front) const;
    void drawRings() const;
    void drawEnemies() const;
    void drawGoal() const;
    void drawPlayer() const;
    void drawLight();
    void drawHud() const;
    void drawCentered(const char* text, float y, int size, Color color) const;
    bool visible(float x, float margin) const;
};
