#include "Game.hpp"

#include <algorithm>
#include <cmath>

namespace {
const Color WallDark{46, 52, 92, 255};
const Color WallLight{54, 61, 106, 255};
const Color WoodDark{92, 58, 44, 255};
const Color WoodLight{134, 86, 58, 255};
const Color Moonlight{206, 222, 255, 255};
const Color ClockRed{255, 74, 74, 255};
const Color RingGold{255, 206, 64, 255};

bool overlaps(float ax, float ay, float aw, float ah, float bx, float by, float bw, float bh) {
    return std::fabs(ax - bx) < aw + bw && std::fabs(ay - by) < ah + bh;
}
}

void Game::load() {
    audio.load();
    playerSprites.load("player");
    ringSprites.load("ring");
    enemySprites.load("enemy");
    restart();
    resizeView();
    updateCamera(true);
}

void Game::unload() {
    UnloadRenderTexture(scene);
    UnloadRenderTexture(light);
    playerSprites.unload();
    ringSprites.unload();
    enemySprites.unload();
    audio.unload();
}

void Game::newGame() {
    score = 0;
    lives = 3;
    restart();
}

void Game::restart() {
    enemyChain = 0;
    ringLifeGoal = 100;
    level = Level::bedroom();
    player.spawn(level.spawn);
    ringCount = 0;
    levelTicks = 0;
    respawnTimer = 0;
    screenTicks = 0;
    updateCamera(true);
}

void Game::resizeView() {
    float aspect = static_cast<float>(GetScreenWidth()) / std::max(GetScreenHeight(), 1);
    float width = std::round(std::clamp(aspect * ViewHeight, 320.0f, 576.0f) * 0.5f) * 2.0f;
    if (scene.id != 0 && width == viewWidth) {
        return;
    }
    if (scene.id != 0) {
        UnloadRenderTexture(scene);
        UnloadRenderTexture(light);
    }
    viewWidth = width;
    scene = LoadRenderTexture(static_cast<int>(viewWidth), static_cast<int>(ViewHeight));
    light = LoadRenderTexture(static_cast<int>(viewWidth), static_cast<int>(ViewHeight));
    SetTextureFilter(scene.texture, TEXTURE_FILTER_POINT);
    updateCamera(true);
}

void Game::frame(float delta) {
    resizeView();
    float scale = std::min(GetScreenWidth() / viewWidth, GetScreenHeight() / ViewHeight);
    Vector2 offset{(GetScreenWidth() - viewWidth * scale) * 0.5f, (GetScreenHeight() - ViewHeight * scale) * 0.5f};
    controls.poll(viewWidth, ViewHeight, scale, offset);
    audio.update();
    accumulator = std::min(accumulator + delta, TickTime * 5.0f);
    while (accumulator >= TickTime) {
        accumulator -= TickTime;
        update();
    }

    drawLight();
    BeginTextureMode(scene);
    drawScene();
    EndTextureMode();

    BeginDrawing();
    ClearBackground(BLACK);
    DrawTexturePro(scene.texture, {0, 0, viewWidth, -ViewHeight},
        {offset.x, offset.y, viewWidth * scale, ViewHeight * scale}, {0, 0}, 0.0f, WHITE);
    EndDrawing();
}

void Game::update() {
    ++tick;
    bool confirm = controls.takeConfirm();
    bool pause = controls.takePause();
    if (screen == Screen::Title) {
        if (confirm) {
            newGame();
            controls.reset();
            screen = Screen::Playing;
        }
        return;
    }
    if (screen == Screen::Paused) {
        if (confirm || pause) {
            controls.reset();
            screen = Screen::Playing;
            audio.setPaused(false);
        }
        return;
    }
    if (screen == Screen::Cleared || screen == Screen::GameOver) {
        ++screenTicks;
        if (confirm && screenTicks > 60) {
            screen = Screen::Title;
            newGame();
        }
        return;
    }
    if (pause) {
        screen = Screen::Paused;
        audio.setPaused(true);
        return;
    }
    if (respawnTimer > 0) {
        if (--respawnTimer == 0) {
            loseLife();
        }
        return;
    }
    ++levelTicks;
    updatePlayer();
    updateRings();
    updateEnemies();
    updateCamera(false);
    if (player.x >= level.goalX) {
        finishLevel();
    } else if (levelTicks >= 600 * 60 - 1 && respawnTimer == 0) {
        audio.play(SoundId::Hurt);
        respawnTimer = 70;
    }
}

void Game::finishLevel() {
    int seconds = levelTicks / 60;
    ringBonus = ringCount * 100;
    timeBonus = seconds < 30 ? 50000 : seconds < 45 ? 10000 : seconds < 60 ? 5000 : seconds < 120 ? 2000 :
        seconds < 180 ? 1000 : seconds < 300 ? 500 : 0;
    addScore(ringBonus + timeBonus);
    screen = Screen::Cleared;
    screenTicks = 0;
    audio.play(SoundId::Switch);
}

void Game::loseLife() {
    if (--lives > 0) {
        restart();
        return;
    }
    screen = Screen::GameOver;
    screenTicks = 0;
}

void Game::addScore(int points) {
    score = std::min(score + points, 9999990);
}

void Game::updatePlayer() {
    player.update(controls.consume(), level);
    float spin = player.charging ? 24.0f * (player.facingRight ? 1.0f : -1.0f) :
        (player.grounded ? player.groundSpeed : player.velocityX) * 4.0f;
    float pace = std::fabs(player.grounded ? player.groundSpeed : player.velocityX);
    animationTime = std::fmod(animationTime + 8.0f / std::max(8.0f - pace, 1.0f), 100000.0f);
    rollRotation = std::fmod(rollRotation + spin, 360.0f);
    if (player.events.jumped) {
        audio.play(SoundId::Jump);
    }
    if (player.events.rolled) {
        audio.play(SoundId::Roll);
    }
    if (player.events.charged) {
        audio.play(SoundId::Charge);
    }
    if (player.events.released) {
        audio.play(SoundId::Release);
    }
}

void Game::updateRings() {
    for (Ring& ring : level.rings) {
        if (ring.collected) {
            continue;
        }
        if (ring.life >= 0) {
            ring.velocityY += 0.09375f;
            ring.x += ring.velocityX;
            ring.y += ring.velocityY;
            float floor = level.floorAt(ring.x) - 7.0f;
            if (ring.y > floor && ring.velocityY > 0.0f) {
                ring.y = floor;
                ring.velocityY *= -0.75f;
            }
            if (--ring.life <= 0) {
                ring.collected = true;
                continue;
            }
        }
        bool available = !player.hurt && (ring.life < 0 || ring.life < 190);
        if (available && overlaps(player.x, player.y, 9, 17, ring.x, ring.y, 7, 7)) {
            ring.collected = true;
            ++ringCount;
            if (ringCount >= ringLifeGoal && ringLifeGoal <= 200) {
                ringLifeGoal += 100;
                lives = std::min(lives + 1, 99);
            }
            audio.play(SoundId::Ring);
        }
    }
    level.rings.erase(std::remove_if(level.rings.begin(), level.rings.end(),
        [](const Ring& ring) { return ring.collected; }), level.rings.end());
}

void Game::updateEnemies() {
    if (player.grounded && !player.rolling) {
        enemyChain = 0;
    }
    for (Enemy& enemy : level.enemies) {
        if (!enemy.alive) {
            continue;
        }
        enemy.x += enemy.direction * 0.6f;
        if (enemy.x <= enemy.minX || enemy.x >= enemy.maxX) {
            enemy.x = std::clamp(enemy.x, enemy.minX, enemy.maxX);
            enemy.direction = -enemy.direction;
        }
        enemy.y = level.floorAt(enemy.x) - 13.0f;
        if (!overlaps(player.x, player.y, 8, 16, enemy.x, enemy.y, 10, 11)) {
            continue;
        }
        if (player.attacking()) {
            static constexpr int ChainPoints[] = {100, 200, 500, 1000};
            enemy.alive = false;
            addScore(ChainPoints[std::min(enemyChain++, 3)]);
            player.bounce();
            audio.play(SoundId::Hit);
        } else if (player.invulnerable == 0 && !player.hurt) {
            damage(enemy.x);
            return;
        }
    }
}

void Game::damage(float sourceX) {
    audio.play(SoundId::Hurt);
    player.takeHit(sourceX);
    if (ringCount == 0) {
        respawnTimer = 70;
        return;
    }
    int dropped = std::min(ringCount, 24);
    for (int i = 0; i < dropped; ++i) {
        float angle = PI + PI * (i + 0.5f) / dropped;
        float speed = i % 2 == 0 ? 4.0f : 2.5f;
        Ring ring{player.x, player.y, std::cos(angle) * speed, std::sin(angle) * speed, 240};
        level.rings.push_back(ring);
    }
    ringCount = 0;
}

void Game::updateCamera(bool snap) {
    float targetX = std::clamp(player.x, viewWidth * 0.5f, level.width - viewWidth * 0.5f);
    float targetY = std::min(player.y - 20.0f, 336.0f);
    camera.offset = {viewWidth * 0.5f, ViewHeight * 0.5f};
    camera.zoom = 1.0f;
    if (snap) {
        camera.target = {targetX, targetY};
        return;
    }
    camera.target.x += std::clamp(targetX - camera.target.x, -16.0f, 16.0f);
    float gapY = targetY - camera.target.y;
    float deadZone = player.grounded ? 0.0f : 28.0f;
    if (std::fabs(gapY) > deadZone) {
        float move = gapY - std::copysign(deadZone, gapY);
        camera.target.y += std::clamp(move * 0.3f, -16.0f, 16.0f);
    }
}

bool Game::visible(float x, float margin) const {
    return std::fabs(x - camera.target.x) < viewWidth * 0.5f + margin;
}

void Game::drawScene() {
    ClearBackground(BLACK);
    Camera2D view = camera;
    view.target = {std::floor(camera.target.x), std::floor(camera.target.y)};
    BeginMode2D(view);
    drawRoom();
    drawFurniture();
    drawLoops(false);
    drawFloor();
    drawGoal();
    drawRings();
    drawEnemies();
    drawPlayer();
    drawLoops(true);
    EndMode2D();
    if (screen != Screen::Cleared) {
        BeginBlendMode(BLEND_MULTIPLIED);
        DrawTextureRec(light.texture, {0, 0, viewWidth, -ViewHeight}, {0, 0}, WHITE);
        EndBlendMode();
    }
    drawHud();
    controls.draw(screen == Screen::Playing);
}

void Game::drawRoom() const {
    float left = camera.target.x - viewWidth * 0.5f;
    float top = camera.target.y - ViewHeight * 0.5f;
    DrawRectangleRec({left - 2, top - 2, viewWidth + 4, ViewHeight + 4}, WallDark);
    float parallax = camera.target.x * 0.5f;
    float stripeStart = std::floor((left - parallax) / 48.0f) * 48.0f;
    for (float stripe = stripeStart; stripe < left - parallax + viewWidth + 48.0f; stripe += 48.0f) {
        DrawRectangleRec({stripe + parallax, top - 2, 24, ViewHeight + 4}, WallLight);
    }
    for (int i = 0; i < 8; ++i) {
        float x = 170.0f + i * 480.0f + parallax;
        if (!visible(x, 140.0f)) {
            continue;
        }
        if (i % 2 == 0) {
            DrawRectangleRec({x - 62, 132, 124, 144}, WoodLight);
            DrawRectangleRec({x - 54, 140, 108, 128}, {18, 24, 58, 255});
            DrawCircleV({x + 22, 172}, 17, Moonlight);
            DrawCircleV({x + 29, 167}, 14, {18, 24, 58, 255});
            for (int star = 0; star < 9; ++star) {
                float starX = x - 46 + (star * 37) % 94;
                float starY = 148 + (star * 53) % 108;
                DrawRectangleRec({starX, starY, 1, 1}, Moonlight);
            }
            DrawRectangleRec({x - 2, 140, 4, 128}, WoodLight);
            DrawRectangleRec({x - 54, 202, 108, 4}, WoodLight);
        } else {
            DrawRectangleRec({x - 34, 170, 68, 50}, WoodDark);
            DrawRectangleRec({x - 30, 174, 60, 42}, {88, 104, 160, 255});
            DrawTriangle({x - 8, 184}, {x - 30, 216}, {x + 12, 216}, {62, 120, 116, 255});
            DrawTriangle({x + 14, 192}, {x - 6, 216}, {x + 30, 216}, {48, 94, 98, 255});
        }
    }
    DrawRectangleRec({left - 2, 384, viewWidth + 4, 20}, {70, 76, 122, 255});
}

void Game::drawFurniture() const {
    if (visible(5000, 200)) {
        DrawRectangleRec({4820, 130, 150, 275}, WoodDark);
        DrawRectangleRec({4828, 138, 64, 259}, WoodLight);
        DrawRectangleRec({4894, 138, 70, 259}, {14, 12, 22, 255});
        if (tick % 260 > 20 && std::fabs(player.x - 4930) > 110.0f) {
            float look = std::clamp((player.x - 4930) * 0.01f, -2.0f, 2.0f);
            DrawCircleV({4918, 240}, 5, RAYWHITE);
            DrawCircleV({4938, 240}, 5, RAYWHITE);
            DrawCircleV({4918 + look, 240}, 2, ClockRed);
            DrawCircleV({4938 + look, 240}, 2, ClockRed);
        }
    }
    const Color covers[] = {{176, 62, 74, 255}, {62, 126, 164, 255}, {198, 146, 58, 255}, {92, 146, 92, 255}};
    for (size_t i = 0; i < level.boxes.size(); ++i) {
        const Box& box = level.boxes[i];
        if (!visible(box.x + box.width * 0.5f, box.width)) {
            continue;
        }
        if (box.oneWay) {
            DrawRectangleRec({box.x + 12, box.y + box.height, 5, 12}, WoodDark);
            DrawRectangleRec({box.x + box.width - 17, box.y + box.height, 5, 12}, WoodDark);
            DrawRectangleRec({box.x, box.y, box.width, box.height}, WoodDark);
            DrawRectangleRec({box.x, box.y, box.width, 4}, WoodLight);
            continue;
        }
        int books = std::max(1, static_cast<int>(box.height / 19.0f));
        float height = box.height / books;
        for (int book = 0; book < books; ++book) {
            float y = box.y + book * height;
            DrawRectangleRec({box.x, y, box.width, height}, covers[(i + book) % 4]);
            DrawRectangleRec({box.x + 12, y + 3, 4, height - 6}, Fade(WHITE, 0.4f));
            DrawRectangleRec({box.x + box.width - 5, y + 3, 5, height - 6}, {222, 214, 190, 255});
            DrawRectangleRec({box.x, y + height - 1, box.width, 1}, Fade(BLACK, 0.5f));
        }
    }
}

void Game::drawFloor() const {
    float left = std::floor(camera.target.x - viewWidth * 0.5f) - 2.0f;
    float bottom = camera.target.y + ViewHeight * 0.5f + 2.0f;
    for (float x = left; x < left + viewWidth + 6.0f; x += 2.0f) {
        float y = level.floorAt(x);
        bool bed = x > 1560 && x < 2740;
        bool cushion = y < 399.0f && !bed;
        float base = 400.0f;
        if (y < base) {
            int pattern = static_cast<int>(std::floor(x / 24.0f));
            Color fabric = bed ? (pattern % 2 == 0 ? Color{84, 110, 190, 255} : Color{70, 94, 170, 255})
                               : (pattern % 2 == 0 ? Color{176, 92, 116, 255} : Color{156, 78, 104, 255});
            DrawRectangleRec({x, y, 2, base - y}, fabric);
            DrawRectangleRec({x, y, 2, 4}, cushion ? Color{226, 154, 168, 255} : Color{170, 192, 240, 255});
        }
        if (bottom > base) {
            DrawRectangleRec({x, base, 2, bottom - base}, WoodLight);
            DrawRectangleRec({x, base, 2, 3}, {180, 122, 82, 255});
        }
    }
    for (float y = 416.0f; y < bottom; y += 16.0f) {
        DrawRectangleRec({left, y, viewWidth + 6, 1}, WoodDark);
    }
    for (float x = std::floor(left / 64.0f) * 64.0f; x < left + viewWidth + 64.0f; x += 64.0f) {
        DrawRectangleRec({x, 403, 1, 13}, WoodDark);
        DrawRectangleRec({x + 32, 417, 1, 15}, WoodDark);
    }
}

void Game::drawLoops(bool front) const {
    for (const Loop& loop : level.loops) {
        if (!visible(loop.x, loop.radius + 40.0f)) {
            continue;
        }
        float start = front ? -90.0f : 90.0f;
        for (int i = 0; i < 18; ++i) {
            float from = start + i * 10.0f;
            Color color = i % 2 == 0 ? Color{236, 120, 48, 255} : Color{250, 196, 72, 255};
            if (!front) {
                color = ColorBrightness(color, -0.3f);
            }
            DrawRing({loop.x, loop.y}, loop.radius, loop.radius + Level::LoopThickness, from, from + 10.5f, 4, color);
        }
        DrawRing({loop.x, loop.y}, loop.radius, loop.radius + 3.0f, start, start + 180.0f, 48, Fade(WHITE, 0.55f));
    }
}

void Game::drawRings() const {
    for (const Ring& ring : level.rings) {
        if (!visible(ring.x, 12.0f) || (ring.life >= 0 && ring.life < 60 && tick % 4 < 2)) {
            continue;
        }
        Vector2 center{ring.x, ring.y};
        if (ringSprites.draw("spin", tick, center, 8.0f, false, 0.0f)) {
            continue;
        }
        float width = std::fabs(std::cos(tick * 0.08f)) * 6.0f + 1.5f;
        DrawEllipse(static_cast<int>(ring.x), static_cast<int>(ring.y), width, 7.5f, RingGold);
        if (width > 3.5f) {
            DrawEllipse(static_cast<int>(ring.x), static_cast<int>(ring.y), width - 2.5f, 5.0f, {92, 66, 60, 255});
        }
    }
}

void Game::drawEnemies() const {
    for (const Enemy& enemy : level.enemies) {
        if (!enemy.alive || !visible(enemy.x, 24.0f)) {
            continue;
        }
        float shake = std::sin(tick * 0.9f) * 1.2f;
        Vector2 center{enemy.x + shake, enemy.y};
        if (enemySprites.draw("walk", tick, {enemy.x, enemy.y}, 13.0f, enemy.direction < 0.0f, 0.0f)) {
            continue;
        }
        float step = std::sin(tick * 0.3f) * 3.0f;
        DrawRectangleRec({center.x - 7, center.y + 8 - std::max(step, 0.0f), 4, 5}, DARKGRAY);
        DrawRectangleRec({center.x + 3, center.y + 8 - std::max(-step, 0.0f), 4, 5}, DARKGRAY);
        DrawCircleV({center.x - 7, center.y - 9}, 4.5f, RingGold);
        DrawCircleV({center.x + 7, center.y - 9}, 4.5f, RingGold);
        DrawCircleV(center, 11, {190, 54, 70, 255});
        DrawCircleV(center, 8, RAYWHITE);
        DrawLineEx(center, {center.x + 5, center.y}, 1.5f, BLACK);
        DrawLineEx(center, {center.x, center.y - 6}, 1.5f, BLACK);
        DrawLineEx({center.x - 7, center.y - 5}, {center.x - 2, center.y - 3}, 1.5f, BLACK);
        DrawLineEx({center.x + 7, center.y - 5}, {center.x + 2, center.y - 3}, 1.5f, BLACK);
    }
}

void Game::drawGoal() const {
    float x = level.goalX + 20.0f;
    if (!visible(x, 120.0f)) {
        return;
    }
    bool on = screen == Screen::Cleared;
    DrawRectangleRec({x - 2, 342, 4, 58}, GRAY);
    DrawRectangleRounded({x - 17, 296, 34, 50}, 0.2f, 4, {236, 232, 216, 255});
    DrawRectangleRec({x - 6, 308, 12, 26}, {176, 172, 160, 255});
    DrawRectangleRec({x - 5, on ? 309.0f : 321.0f, 10, 12}, WHITE);
    DrawCircleV({x, 302}, 2, on ? GREEN : ClockRed);
}

void Game::drawPlayer() const {
    if (player.invulnerable > 0 && !player.hurt && tick % 8 < 4) {
        return;
    }
    Vector2 center{player.x, player.y};
    float speed = std::fabs(player.groundSpeed);
    float rotation = player.grounded && !player.attacking() ? -player.angle * RAD2DEG : 0.0f;
    const char* animation = "idle";
    int frameTick = tick;
    if (respawnTimer > 0) {
        animation = "death";
    } else if (player.hurt) {
        animation = "hurt";
    } else if (player.charging) {
        animation = "charge";
    } else if (player.rolling) {
        animation = "roll";
    } else if (player.crouching) {
        animation = "crouch";
    } else if (player.skidding) {
        animation = "skid";
    } else if (speed >= 6.0f) {
        animation = "run";
    } else if (speed > 0.1f || !player.grounded) {
        animation = "walk";
    }
    if (player.rolling || speed > 0.1f) {
        frameTick = static_cast<int>(animationTime);
    }
    if (playerSprites.draw(animation, frameTick, center, Player::HalfHeight, !player.facingRight, rotation) ||
        playerSprites.draw("idle", tick, center, Player::HalfHeight, !player.facingRight, rotation)) {
        return;
    }

    const Color body{64, 190, 150, 255};
    const Color shade{38, 132, 112, 255};
    const Color cap{244, 222, 132, 255};
    float side = player.facingRight ? 1.0f : -1.0f;
    if (player.attacking()) {
        Vector2 ball{center.x, center.y + 6};
        DrawCircleV(ball, 14, shade);
        DrawCircleSector(ball, 13, rollRotation, rollRotation + 130, 12, body);
        DrawCircleSector(ball, 13, rollRotation + 180, rollRotation + 260, 12, cap);
        return;
    }
    float cosine = std::cos(player.grounded ? player.angle : 0.0f);
    float sine = std::sin(player.grounded ? player.angle : 0.0f);
    auto place = [&](float localX, float localY) {
        localX *= side;
        return Vector2{center.x + localX * cosine + localY * sine, center.y - localX * sine + localY * cosine};
    };
    float stride = speed > 0.1f ? std::sin(tick * (0.2f + speed * 0.06f)) * 7.0f : 0.0f;
    float squash = player.crouching ? 7.0f : 0.0f;
    DrawLineEx(place(-2, 8), place(-2 + stride, 18), 4, shade);
    DrawLineEx(place(2, 8), place(2 - stride, 18), 4, shade);
    DrawCircleV(place(-2 + stride + 2, 18), 3, RAYWHITE);
    DrawCircleV(place(2 - stride + 2, 18), 3, RAYWHITE);
    DrawCircleV(place(0, 5 + squash * 0.4f), 8, body);
    DrawCircleV(place(1, -8 + squash), 10, body);
    DrawLineEx(place(-9, -12 + squash), place(9, -14 + squash), 5, cap);
    DrawLineEx(place(-5, -16 + squash), place(-15, -14 + squash), 5, cap);
    DrawCircleV(place(-16, -12 + squash), 3, RAYWHITE);
    DrawCircleV(place(6, -8 + squash), 3.5f, RAYWHITE);
    DrawCircleV(place(7, -8 + squash), 1.6f, BLACK);
}

void Game::drawLight() {
    BeginTextureMode(light);
    ClearBackground({100, 106, 164, 255});
    BeginMode2D(camera);
    BeginBlendMode(BLEND_ADDITIVE);
    auto glow = [&](float x, float y, float radius, Color color) {
        if (visible(x, radius)) {
            DrawCircleGradient(static_cast<int>(x), static_cast<int>(y), radius, color, BLACK);
        }
    };
    glow(player.x, player.y, 120, {170, 160, 120, 255});
    float parallax = camera.target.x * 0.5f;
    for (int i = 0; i < 8; i += 2) {
        glow(170.0f + i * 480.0f + parallax, 210, 170, {70, 88, 130, 255});
    }
    for (const Enemy& enemy : level.enemies) {
        if (enemy.alive) {
            glow(enemy.x, enemy.y, 46, {130, 50, 50, 255});
        }
    }
    glow(level.goalX + 20, 320, 90, {150, 130, 80, 255});
    glow(4928, 240, 40, {90, 20, 30, 255});
    EndBlendMode();
    EndMode2D();
    EndTextureMode();
}

void Game::drawCentered(const char* text, float y, int size, Color color) const {
    int width = MeasureText(text, size);
    int x = static_cast<int>((viewWidth - width) * 0.5f);
    DrawText(text, x + 1, static_cast<int>(y) + 1, size, BLACK);
    DrawText(text, x, static_cast<int>(y), size, color);
}

void Game::drawHud() const {
    if (screen == Screen::Title) {
        DrawRectangleRec({0, 0, viewWidth, ViewHeight}, Fade(BLACK, 0.45f));
        drawCentered("SONIC", 48, 40, RAYWHITE);
        drawCentered("3:00 AM", 92, 30, tick % 60 < 45 ? ClockRed : Color{120, 30, 36, 255});
        drawCentered("Reach the light switch before dawn", 138, 10, Moonlight);
        if (tick % 60 < 40) {
            drawCentered("PRESS START", 172, 20, RingGold);
        }
        drawCentered("Unofficial fan game. Not affiliated with SEGA.", 222, 10, Fade(WHITE, 0.6f));
        return;
    }
    Hud::draw({score, levelTicks / 60, ringCount, lives, tick}, playerSprites, ViewHeight);
    float middle = viewWidth * 0.5f;
    if (screen == Screen::Paused) {
        DrawRectangleRec({0, 0, viewWidth, ViewHeight}, Fade(BLACK, 0.6f));
        Hud::drawTextCentered("PAUSED", middle, 112, WHITE);
    }
    if (screen == Screen::GameOver) {
        DrawRectangleRec({0, 0, viewWidth, ViewHeight}, Fade(BLACK, 0.75f));
        Hud::drawTextCentered("GAME  OVER", middle, 112, ClockRed);
    }
    if (screen == Screen::Cleared) {
        Hud::drawTextCentered("LIGHTS ON", middle, 72, RingGold);
        Hud::drawText("TIME BONUS", middle - 80, 100, RingGold);
        Hud::drawTextRight(std::to_string(timeBonus), middle + 79, 100, WHITE);
        Hud::drawText("RING BONUS", middle - 80, 116, RingGold);
        Hud::drawTextRight(std::to_string(ringBonus), middle + 79, 116, WHITE);
    }
    if ((screen == Screen::Cleared || screen == Screen::GameOver) && screenTicks > 60 && tick % 60 < 40) {
        Hud::drawTextCentered("PRESS START", middle, 148, WHITE);
    }
    if (respawnTimer > 0) {
        float fade = 1.0f - respawnTimer / 70.0f;
        DrawRectangleRec({0, 0, viewWidth, ViewHeight}, Fade(BLACK, fade));
    }
}
