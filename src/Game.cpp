#include "Game.hpp"

#include "EnemyArt.hpp"

#include <algorithm>
#include <cmath>

namespace {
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
    enterLevel(0);
}

void Game::enterLevel(int index) {
    levelIndex = index;
    checkpoint = -1;
    checkpointTicks = 0;
    restart();
}

void Game::restart() {
    boss = Boss();
    enemyChain = 0;
    ringLifeGoal = 100;
    level = Level::create(levelIndex);
    projectiles.clear();
    Point start = level.spawn;
    for (int i = 0; i <= checkpoint && i < static_cast<int>(level.checkpoints.size()); ++i) {
        level.checkpoints[i].lit = true;
        start = {level.checkpoints[i].x, level.checkpoints[i].y - Player::HalfHeight};
    }
    player.spawn(start);
    if (checkpoint >= 0) {
        player.updateLayer(level, start.x);
    }
    ringCount = 0;
    levelTicks = checkpointTicks;
    cardTicks = 0;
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
            intro.start(false);
            screen = Screen::Intro;
        }
        return;
    }
    if (screen == Screen::Intro || screen == Screen::Ending) {
        if (intro.update(confirm || pause, audio)) {
            controls.reset();
            bool finished = screen == Screen::Ending;
            newGame();
            screen = finished ? Screen::Title : Screen::Playing;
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
            controls.reset();
            advance();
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
    ++cardTicks;
    level.update();
    player.carry(level);
    updatePlayer();
    updateObjects();
    updateRings();
    updateEnemies();
    updateBoss();
    updateProjectiles();
    updateCamera(false);
    if (player.x >= level.goalX && respawnTimer == 0 && (!level.hasBoss() || boss.state == BossState::Dead)) {
        finishLevel();
    } else if (levelTicks >= 600 * 60 - 1 && respawnTimer == 0) {
        audio.play(SoundId::Hurt);
        checkpointTicks = 0;
        respawnTimer = 70;
    }
}

void Game::advance() {
    if (screen == Screen::GameOver) {
        newGame();
        screen = Screen::Title;
    } else if (levelIndex + 1 < Level::Count) {
        enterLevel(levelIndex + 1);
        screen = Screen::Playing;
    } else {
        intro.start(true);
        screen = Screen::Ending;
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
        size_t shots = projectiles.size();
        enemy.update(level, player.x, projectiles);
        if (projectiles.size() > shots) {
            audio.play(SoundId::Toast);
        }
        if (!overlaps(player.x, player.y, 8, 16, enemy.x, enemy.y, enemy.halfWidth() * 0.85f,
            enemy.halfHeight() * 0.85f)) {
            continue;
        }
        if (player.attacking()) {
            static constexpr int ChainPoints[] = {100, 200, 500, 1000};
            enemy.alive = false;
            addScore(ChainPoints[std::min(enemyChain++, 3)]);
            player.bounce();
            audio.play(SoundId::Enemy);
        } else if (player.invulnerable == 0 && !player.hurt) {
            damage(enemy.x);
            return;
        }
    }
}

void Game::updateObjects() {
    for (Spring& spring : level.springs) {
        bool above = std::fabs(player.x - spring.x) < 18.0f && player.y + Player::HalfHeight >= spring.y - 14.0f &&
            player.y < spring.y;
        if (above && !player.hurt && player.velocityY >= -0.5f) {
            player.y = spring.y - 14.0f - Player::HalfHeight;
            player.launch(spring.power);
            spring.pressed = 14;
            audio.play(SoundId::Spring);
        }
    }
    for (int i = checkpoint + 1; i < static_cast<int>(level.checkpoints.size()); ++i) {
        if (player.x >= level.checkpoints[i].x) {
            checkpoint = i;
            checkpointTicks = levelTicks;
            level.checkpoints[i].lit = true;
            audio.play(SoundId::Checkpoint);
        }
    }
    if (player.hurt || player.invulnerable > 0) {
        return;
    }
    for (const Hazard& hazard : level.hazards) {
        if (hazard.touches(player.x, player.y)) {
            damage(player.x + (player.velocityX >= 0.0f ? 1.0f : -1.0f));
            return;
        }
    }
}

void Game::updateBoss() {
    if (!level.hasBoss() || boss.state == BossState::Dead) {
        return;
    }
    if (boss.state == BossState::Waiting) {
        if (player.x < level.arenaLeft + 60.0f) {
            return;
        }
        boss.start(level);
        audio.play(SoundId::Alarm);
    }
    float limited = std::clamp(player.x, level.arenaLeft + 12.0f, level.arenaRight - 12.0f);
    if (limited != player.x) {
        player.x = limited;
        player.groundSpeed = 0.0f;
        player.velocityX = 0.0f;
    }
    boss.update(level, player.x, projectiles);
    if (boss.events.landed || boss.events.exploded) {
        audio.play(SoundId::Boom);
    }
    if (boss.events.fired) {
        audio.play(SoundId::Alarm);
    }
    if (respawnTimer > 0 || player.hurt || !boss.touches(player.x, player.y)) {
        return;
    }
    if (player.attacking()) {
        if (boss.hit()) {
            audio.play(SoundId::Hit);
            if (boss.state == BossState::Dying) {
                addScore(1000);
                projectiles.clear();
            }
        }
        player.repel(boss.x);
    } else if (player.invulnerable == 0) {
        damage(boss.x);
    }
}

void Game::updateProjectiles() {
    for (Projectile& toast : projectiles) {
        toast.x += toast.velocityX;
        toast.y += toast.velocityY;
        toast.velocityY += toast.gravity;
        --toast.life;
        if (toast.y > level.floorAt(toast.x)) {
            toast.life = 0;
        } else if (respawnTimer == 0 && player.invulnerable == 0 && !player.hurt &&
            overlaps(player.x, player.y, 8, 15, toast.x, toast.y, 5, 5)) {
            toast.life = 0;
            damage(toast.x);
        }
    }
    projectiles.erase(std::remove_if(projectiles.begin(), projectiles.end(),
        [](const Projectile& toast) { return toast.life <= 0; }), projectiles.end());
}

View Game::view() const {
    return {{std::floor(camera.target.x), std::floor(camera.target.y)}, viewWidth, ViewHeight, player.x, tick};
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
    if (screen == Screen::Intro || screen == Screen::Ending) {
        intro.draw(playerSprites, viewWidth, ViewHeight);
        if (screen == Screen::Ending) {
            Hud::drawTextCentered("SCORE " + std::to_string(score), viewWidth * 0.5f, 3, WHITE);
        }
        return;
    }
    View current = view();
    Camera2D world = camera;
    world.target = current.target;
    BeginMode2D(world);
    Scenery::drawBackground(level, current);
    drawLoops(false);
    Scenery::drawFloor(level, current);
    drawGoal();
    Scenery::drawObjects(level, current);
    drawRings();
    EnemyArt::drawBoss(boss, tick);
    for (const Enemy& enemy : level.enemies) {
        if (enemy.alive && visible(enemy.x, 30.0f)) {
            EnemyArt::draw(enemy, enemySprites, tick);
        }
    }
    for (const Projectile& toast : projectiles) {
        EnemyArt::drawProjectile(toast, enemySprites, tick);
    }
    drawPlayer();
    drawLoops(true);
    EndMode2D();
    if (screen != Screen::Cleared) {
        BeginBlendMode(BLEND_MULTIPLIED);
        DrawTextureRec(light.texture, {0, 0, viewWidth, -ViewHeight}, {0, 0}, WHITE);
        EndBlendMode();
    }
    drawHud();
    drawTitleCard();
    controls.draw(screen == Screen::Playing);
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
    } else if (player.sprung && player.velocityY < 0.0f) {
        animation = "spring";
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
    View current = view();
    Camera2D world = camera;
    world.target = current.target;
    BeginTextureMode(light);
    ClearBackground(Scenery::ambient(level.theme));
    BeginMode2D(world);
    BeginBlendMode(BLEND_ADDITIVE);
    Scenery::glow(current, player.x, player.y, 120, {170, 160, 120, 255});
    Scenery::drawLights(level, current);
    for (const Enemy& enemy : level.enemies) {
        if (enemy.alive) {
            Scenery::glow(current, enemy.x, enemy.y, 46, {130, 70, 60, 255});
        }
    }
    for (const Projectile& toast : projectiles) {
        Scenery::glow(current, toast.x, toast.y, 34, {140, 100, 50, 255});
    }
    for (const Ring& ring : level.rings) {
        Scenery::glow(current, ring.x, ring.y, 20, {150, 140, 90, 255});
    }
    if (boss.fighting()) {
        Scenery::glow(current, boss.x, boss.y, 130, {190, 80, 70, 255});
    }
    Scenery::glow(current, level.goalX + 20, 320, 90, {150, 130, 80, 255});
    EndBlendMode();
    EndMode2D();
    EndTextureMode();
}

void Game::drawTitleCard() const {
    if (screen != Screen::Playing || cardTicks > 150 || respawnTimer > 0) {
        return;
    }
    float enter = std::min(cardTicks / 20.0f, 1.0f);
    float leave = std::max((cardTicks - 120) / 30.0f, 0.0f);
    float slide = (1.0f - enter + leave) * viewWidth;
    float middle = viewWidth * 0.5f;
    DrawRectangleRec({-slide, 88, viewWidth, 44}, Fade(BLACK, 0.7f));
    DrawRectangleRec({slide, 88, viewWidth, 2}, RingGold);
    DrawRectangleRec({slide, 130, viewWidth, 2}, RingGold);
    Hud::drawTextCentered(level.name, middle - slide, 96, WHITE);
    Hud::drawTextCentered("ROOM " + std::to_string(levelIndex + 1), middle + slide, 113, RingGold);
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
        drawCentered("Turn on every light in the house", 138, 10, Moonlight);
        if (tick % 60 < 40) {
            drawCentered("PRESS START", 172, 20, RingGold);
        }
        drawCentered("Unofficial fan game. Not affiliated with SEGA.", 222, 10, Fade(WHITE, 0.6f));
        return;
    }
    Hud::draw({score, levelTicks / 60, ringCount, lives, tick}, playerSprites, ViewHeight);
    float middle = viewWidth * 0.5f;
    if (boss.fighting()) {
        for (int i = 0; i < Boss::MaxHealth; ++i) {
            Rectangle pip{middle - 47.0f + i * 12.0f, ViewHeight - 18.0f, 10.0f, 8.0f};
            DrawRectangleRec({pip.x - 1, pip.y - 1, 12, 10}, BLACK);
            DrawRectangleRec(pip, i < boss.health ? ClockRed : Color{70, 40, 50, 255});
        }
    }
    if (screen == Screen::Paused) {
        DrawRectangleRec({0, 0, viewWidth, ViewHeight}, Fade(BLACK, 0.6f));
        Hud::drawTextCentered("PAUSED", middle, 112, WHITE);
    }
    if (screen == Screen::GameOver) {
        DrawRectangleRec({0, 0, viewWidth, ViewHeight}, Fade(BLACK, 0.75f));
        Hud::drawTextCentered("GAME  OVER", middle, 112, ClockRed);
    }
    if (screen == Screen::Cleared) {
        Hud::drawTextCentered("LIGHTS ON!", middle, 72, RingGold);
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
