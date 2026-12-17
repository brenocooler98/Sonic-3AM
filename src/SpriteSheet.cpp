#include "SpriteSheet.hpp"

#include <algorithm>
#include <sstream>

bool SpriteSheet::load(const std::string& name) {
    std::string base = "sprites/" + name;
    char* text = LoadFileText((base + ".txt").c_str());
    if (text == nullptr) {
        return false;
    }
    std::istringstream lines(text);
    UnloadFileText(text);
    std::string line;
    while (std::getline(lines, line)) {
        std::istringstream values(line);
        std::string key;
        Animation animation;
        if (values >> key >> animation.frame.x >> animation.frame.y >> animation.frame.width >>
            animation.frame.height >> animation.frames >> animation.ticks) {
            animation.frames = std::max(animation.frames, 1);
            animation.ticks = std::max(animation.ticks, 1);
            animations[key] = animation;
        }
    }
    texture = LoadTexture((base + ".png").c_str());
    return loaded();
}

void SpriteSheet::unload() {
    if (texture.id != 0) {
        UnloadTexture(texture);
        texture = Texture2D{};
    }
}

bool SpriteSheet::loaded() const {
    return texture.id != 0 && !animations.empty();
}

bool SpriteSheet::draw(const std::string& name, int tick, Vector2 center, bool flip, float rotation) const {
    auto found = animations.find(name);
    if (texture.id == 0 || found == animations.end()) {
        return false;
    }
    const Animation& animation = found->second;
    Rectangle source = animation.frame;
    source.x += source.width * ((tick / animation.ticks) % animation.frames);
    Rectangle target{center.x, center.y, source.width, source.height};
    Vector2 origin{source.width * 0.5f, source.height * 0.5f};
    if (flip) {
        source.width = -source.width;
    }
    DrawTexturePro(texture, source, target, origin, rotation, WHITE);
    return true;
}
