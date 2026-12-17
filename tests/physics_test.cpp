#include "../src/Boss.hpp"
#include "../src/Player.hpp"
#include "../src/Stick.hpp"

#include <cmath>
#include <cstdio>

namespace {
int failures = 0;

void check(bool condition, const char* name) {
    std::printf("%s %s\n", condition ? "PASS" : "FAIL", name);
    failures += condition ? 0 : 1;
}

Player settle(const Level& level, float x) {
    Player player;
    player.spawn({x, level.floorAt(x) - Player::HalfHeight});
    player.update(Input(), level);
    return player;
}

bool clearsLoop(const Level& level, const Loop& loop, float speed, bool rolling, float direction) {
    Player player = settle(level, loop.x - direction * 200.0f);
    player.layer = direction > 0.0f ? 0 : 1;
    player.groundSpeed = speed * direction;
    player.rolling = rolling;
    Input input;
    input.right = direction > 0.0f;
    input.left = !input.right;
    bool upsideDown = false;
    for (int i = 0; i < 400; ++i) {
        player.update(input, level);
        upsideDown = upsideDown || (player.grounded && player.mode() == 2);
        if ((player.x - loop.x) * direction > loop.radius + 30.0f) {
            return upsideDown && player.grounded;
        }
    }
    return false;
}
}

int main() {
    Level level = Level::bedroom();

    Player idle = settle(level, 100.0f);
    for (int i = 0; i < 120; ++i) {
        idle.update(Input(), level);
    }
    check(idle.grounded && std::fabs(idle.x - 100.0f) < 0.01f, "stands still on flat floor");

    Player runner = settle(level, 100.0f);
    Input right;
    right.right = true;
    for (int i = 0; i < 110; ++i) {
        runner.update(right, level);
    }
    check(std::fabs(runner.groundSpeed) <= 6.0f && runner.groundSpeed > 4.5f, "accelerates toward top speed");

    Player jumper = settle(level, 200.0f);
    float start = jumper.y;
    float highest = start;
    Input jump;
    jump.jump = true;
    jump.jumpPressed = true;
    for (int i = 0; i < 120; ++i) {
        jumper.update(jump, level);
        jump.jumpPressed = false;
        highest = std::fmin(highest, jumper.y);
    }
    check(start - highest > 90.0f && start - highest < 105.0f, "full jump height");
    check(jumper.grounded && std::fabs(jumper.y - start) < 0.1f, "lands after jump");

    Player wall = settle(level, 1080.0f);
    for (int i = 0; i < 120; ++i) {
        wall.update(right, level);
    }
    check(wall.x <= 1110.1f && wall.grounded, "stops at book stack");

    for (int index = 0; index < Level::Count; ++index) {
        Level level = Level::create(index);
        std::printf("%s\n", level.name);
        for (const Loop& loop : level.loops) {
            for (float direction : {1.0f, -1.0f}) {
                bool fast = true;
                for (float speed = 7.0f; speed <= 16.0f; speed += 0.5f) {
                    bool ran = clearsLoop(level, loop, speed, false, direction);
                    bool rolled = speed < 9.0f || clearsLoop(level, loop, speed, true, direction);
                    if (!ran || !rolled) {
                        std::printf("loop %.0f speed %.1f run %d roll %d\n", loop.x, speed, ran, rolled);
                    }
                    fast = fast && ran && rolled;
                }
                check(fast, "clears loop from 7 to 16");
                check(!clearsLoop(level, loop, 2.0f, true, direction), "slow roll does not clear loop");
            }
        }

        Player bot = settle(level, 80.0f);
        Input botInput;
        int frames = 0;
        int airFrames = 0;
        int spikesHit = 0;
        for (; frames < 60 * 180 && bot.x < level.goalX; ++frames) {
            botInput.right = true;
            level.update();
            bot.carry(level);
            bool blocked = bot.grounded && std::fabs(bot.groundSpeed) < 0.2f && bot.controlLock == 0;
            for (const Hazard& hazard : level.hazards) {
                float ahead = hazard.x - bot.x;
                bool sameHeight = std::fabs(bot.y + Player::HalfHeight - hazard.y) < 8.0f;
                blocked = blocked || (bot.grounded && sameHeight && ahead > 0.0f && ahead < 34.0f + bot.groundSpeed * 4.0f);
                bool struck = hazard.type == HazardType::Spikes && hazard.touches(bot.x, bot.y);
                if (struck) {
                    std::printf("spikes %.0f touched at %.1f %.1f\n", hazard.x, bot.x, bot.y);
                }
                spikesHit += struck ? 1 : 0;
            }
            botInput.jumpPressed = blocked && frames > 20;
            botInput.jump = !bot.grounded || botInput.jumpPressed;
            bot.update(botInput, level);
            airFrames += bot.grounded ? 0 : 1;
            if (!std::isfinite(bot.x) || !std::isfinite(bot.y) || bot.y > 420.0f) {
                break;
            }
        }
        std::printf("bot x %.1f y %.1f frames %d air %d\n", bot.x, bot.y, frames, airFrames);
        check(bot.x >= level.goalX, "bot reaches the light switch");
        check(spikesHit == 0, "bot can jump every spike");

        unsigned seed = 7;
        bool stable = true;
        for (int run = 0; run < 60; ++run) {
            Player player = settle(level, 100.0f + run * 100.0f);
            Input input;
            for (int i = 0; i < 3600; ++i) {
                seed = seed * 1664525u + 1013904223u;
                unsigned value = seed >> 16;
                if (value % 12 == 0) {
                    input.left = (value >> 5) % 3 == 0;
                    input.right = !input.left;
                    input.down = (value >> 7) % 4 == 0;
                }
                input.jumpPressed = (value >> 3) % 40 == 0;
                input.jump = input.jumpPressed || (input.jump && value % 20 != 0);
                level.update();
                player.carry(level);
                player.update(input, level);
                bool valid = std::isfinite(player.x) && std::isfinite(player.y) && player.x >= 9.0f &&
                    player.x <= level.width - 9.0f && player.y < level.floorAt(player.x) && player.y > -600.0f;
                if (!valid && stable) {
                    std::printf("unstable run %d frame %d x %.1f y %.1f\n", run, i, player.x, player.y);
                    stable = false;
                }
            }
        }
        check(stable, "random input stays inside the room");

        bool enemiesValid = true;
        std::vector<Projectile> projectiles;
        for (Enemy& enemy : level.enemies) {
            for (int i = 0; i < 1200; ++i) {
                enemy.update(level, enemy.x + (i < 600 ? 80.0f : -80.0f), projectiles);
                bool inRange = enemy.x >= enemy.minX && enemy.x <= enemy.maxX;
                bool above = enemy.y + enemy.halfHeight() <= level.floorAt(enemy.x) + 0.5f;
                enemiesValid = enemiesValid && inRange && above;
            }
        }
        check(enemiesValid, "enemies stay in their area");
    }
    Level kitchen = Level::kitchen();
    Boss boss;
    std::vector<Projectile> shots;
    boss.start(kitchen);
    bool inArena = true;
    for (int i = 0; i < 3600; ++i) {
        boss.update(kitchen, 7700.0f + (i / 300 % 2) * 200.0f, shots);
        inArena = inArena && boss.x >= kitchen.arenaLeft && boss.x <= kitchen.arenaRight && boss.y <= 360.1f;
    }
    check(inArena && !shots.empty(), "boss attacks inside the arena");
    int hits = 0;
    for (int i = 0; i < 2000 && boss.state != BossState::Dead; ++i) {
        hits += boss.hit() ? 1 : 0;
        boss.update(kitchen, 7700.0f, shots);
    }
    check(hits == Boss::MaxHealth && boss.state == BossState::Dead, "boss falls after eight hits");

    Player rider;
    Box lift{100.0f, 300.0f, 120.0f, 10.0f, true, 50.0f, 30.0f, 100.0f, 300.0f};
    Level room = Level::bedroom();
    room.boxes = {lift};
    room.springs.clear();
    rider.spawn({160.0f, 280.0f});
    bool riding = true;
    for (int i = 0; i < 600; ++i) {
        room.update();
        rider.carry(room);
        rider.update(Input(), room);
        riding = riding && rider.grounded && std::fabs(rider.x - room.boxes[0].x - 60.0f) < 2.0f;
    }
    check(riding, "player rides moving platform");
    rider.launch(10.0f);
    check(!rider.grounded && rider.velocityY == -10.0f, "spring launches player");

    Stick stick;
    StickPoint low{38.0f, 102.0f};
    StickPoint high{190.0f, 202.0f};
    stick.rest({62.0f, 156.0f});
    check(!stick.left() && !stick.right() && !stick.down(), "resting stick is neutral");
    stick.press(3, {100.0f, 150.0f}, low, high);
    check(stick.active() && stick.touch() == 3 && !stick.right(), "stick starts under the finger");
    stick.move({300.0f, 150.0f});
    check(stick.right() && !stick.left() && std::fabs(stick.knob.x - 132.0f) < 0.01f, "stick goes right and clamps");
    stick.move({70.0f, 160.0f});
    check(stick.left() && !stick.right(), "stick goes left");
    stick.move({110.0f, 190.0f});
    check(stick.down() && !stick.left() && !stick.right(), "stick goes down");
    stick.move({104.0f, 152.0f});
    check(!stick.left() && !stick.right() && !stick.down(), "dead zone ignores small moves");
    return failures == 0 ? 0 : 1;
}
