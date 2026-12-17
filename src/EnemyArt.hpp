#pragma once

#include "Level.hpp"
#include "Scenery.hpp"
#include "SpriteSheet.hpp"

namespace EnemyArt {
void drawClock(Vector2 center, int tick, bool walking);
void draw(const Enemy& enemy, const SpriteSheet& sprites, int tick);
void drawToast(const Projectile& toast, const SpriteSheet& sprites, int tick);
}
