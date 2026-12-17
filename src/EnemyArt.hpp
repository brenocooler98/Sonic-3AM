#pragma once

#include "Boss.hpp"
#include "Level.hpp"
#include "Scenery.hpp"
#include "SpriteSheet.hpp"

namespace EnemyArt {
void drawClock(Vector2 center, int tick, bool walking);
void draw(const Enemy& enemy, const SpriteSheet& sprites, int tick);
void drawBoss(const Boss& boss, int tick);
void drawProjectile(const Projectile& shot, const SpriteSheet& sprites, int tick);
}
