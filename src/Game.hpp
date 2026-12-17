#pragma once

#include "Audio.hpp"
#include "Boss.hpp"
#include "Controls.hpp"
#include "Hud.hpp"
#include "Intro.hpp"
#include "Level.hpp"
#include "Player.hpp"
#include "Scenery.hpp"
#include "SpriteSheet.hpp"
#include "raylib.h"

#include <vector>

class Game {
public:
    void load();
    void unload();
    void frame(float delta);

private:
    enum class Screen { Title, Intro, Playing, Paused, Cleared, GameOver, Ending };

    static constexpr float ViewHeight = 240.0f;
    static constexpr float TickTime = 1.0f / 60.0f;

    Level level;
    Intro intro;
    Boss boss;
    std::vector<Projectile> projectiles;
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
    int score = 0;
    int lives = 3;
    int enemyChain = 0;
    int ringLifeGoal = 100;
    int ringBonus = 0;
    int timeBonus = 0;
    int levelIndex = 0;
    int checkpoint = -1;
    int checkpointTicks = 0;
    int cardTicks = 0;
    int respawnTimer = 0;
    int screenTicks = 0;
    float rollRotation = 0.0f;
    float animationTime = 0.0f;

    void newGame();
    void restart();
    void enterLevel(int index);
    void finishLevel();
    void loseLife();
    void addScore(int points);
    void resizeView();
    void update();
    void updatePlayer();
    void updateRings();
    void updateEnemies();
    void updateProjectiles();
    void updateObjects();
    void updateBoss();
    void advance();
    void updateCamera(bool snap);
    void damage(float sourceX);

    void drawScene();
    void drawLoops(bool front) const;
    void drawRings() const;
    void drawEnemies() const;
    void drawGoal() const;
    void drawPlayer() const;
    void drawLight();
    void drawHud() const;
    void drawTitleCard() const;
    View view() const;
    void drawCentered(const char* text, float y, int size, Color color) const;
    bool visible(float x, float margin) const;
};
