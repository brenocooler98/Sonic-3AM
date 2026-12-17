#include "SpriteSheet.hpp"

#include <algorithm>
#include <sstream>

namespace {
bool opaque(const Image& image, int x, int y) {
    return static_cast<const Color*>(image.data)[y * image.width + x].a > 0;
}

void removeColor(Image& image, Color color) {
    Color* pixels = static_cast<Color*>(image.data);
    for (int i = 0; i < image.width * image.height; ++i) {
        if (pixels[i].r == color.r && pixels[i].g == color.g && pixels[i].b == color.b) {
            pixels[i] = BLANK;
        }
    }
}

Color parseColor(const std::string& value, const Image& image) {
    if (value == "auto") {
        return static_cast<const Color*>(image.data)[0];
    }
    unsigned int hex = 0;
    std::istringstream stream(value);
    stream >> std::hex >> hex;
    return {static_cast<unsigned char>(hex >> 16), static_cast<unsigned char>(hex >> 8),
        static_cast<unsigned char>(hex), 255};
}
}

bool SpriteSheet::load(const std::string& name) {
    std::string base = "sprites/" + name;
    char* text = LoadFileText((base + ".txt").c_str());
    if (text == nullptr) {
        return false;
    }
    Image image = LoadImage((base + ".png").c_str());
    if (IsImageValid(image)) {
        ImageFormat(&image, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
        parse(text, image);
        texture = LoadTextureFromImage(image);
    }
    UnloadImage(image);
    UnloadFileText(text);
    return loaded();
}

void SpriteSheet::parse(const std::string& text, Image& image) {
    std::istringstream lines(text);
    std::string line;
    Frame cell;
    while (std::getline(lines, line)) {
        std::istringstream values(line);
        std::string key;
        std::string name;
        Rectangle area{0, 0, 0, 0};
        int ticks = 6;
        if (!(values >> key)) {
            continue;
        }
        if (key == "background") {
            if (values >> name) {
                removeColor(image, parseColor(name, image));
            }
        } else if (key == "strip") {
            if (values >> name >> area.x >> area.y >> area.width >> area.height) {
                Animation& animation = animations[name];
                animation.ticks = std::max(values >> ticks ? ticks : 6, 1);
                addStrip(animation, image, area);
            }
        } else if (key == "frame") {
            if (values >> name >> area.x >> area.y >> area.width >> area.height) {
                Frame frame{area, {area.width * 0.5f, area.height}, true};
                Vector2 origin{};
                if (values >> origin.x >> origin.y) {
                    frame.origin = origin;
                    frame.grounded = false;
                }
                animations[name].frames.push_back(frame);
            }
        } else if (key == "grid") {
            values >> cell.area.width >> cell.area.height >> cell.origin.x >> cell.origin.y;
        } else if (key == "cells") {
            if (values >> name >> ticks) {
                Animation& animation = animations[name];
                animation.ticks = std::max(ticks, 1);
                int row = 0;
                int column = 0;
                char separator = 0;
                while (values >> row >> separator >> column) {
                    Frame frame = cell;
                    frame.area.x = column * cell.area.width;
                    frame.area.y = row * cell.area.height;
                    int repeat = 1;
                    if (values.peek() == '*') {
                        values.get();
                        values >> repeat;
                    }
                    animation.frames.insert(animation.frames.end(), std::clamp(repeat, 1, 1000), frame);
                }
            }
        } else if (key == "ticks") {
            if (values >> name >> ticks) {
                animations[name].ticks = std::max(ticks, 1);
            }
        } else {
            int count = 1;
            if (values >> area.x >> area.y >> area.width >> area.height >> count >> ticks) {
                Animation& animation = animations[key];
                animation.ticks = std::max(ticks, 1);
                for (int i = 0; i < count; ++i) {
                    animation.frames.push_back({area, {area.width * 0.5f, area.height * 0.5f}, false});
                    area.x += area.width;
                }
            }
        }
    }
}

void SpriteSheet::addStrip(Animation& animation, const Image& image, Rectangle area) {
    int left = std::clamp(static_cast<int>(area.x), 0, image.width);
    int top = std::clamp(static_cast<int>(area.y), 0, image.height);
    int right = std::clamp(static_cast<int>(area.x + area.width), left, image.width);
    int bottom = std::clamp(static_cast<int>(area.y + area.height), top, image.height);
    int start = -1;
    int first = bottom;
    int last = top;
    for (int x = left; x <= right; ++x) {
        bool filled = false;
        for (int y = top; x < right && y < bottom; ++y) {
            if (opaque(image, x, y)) {
                filled = true;
                first = std::min(first, y);
                last = std::max(last, y);
            }
        }
        if (filled && start < 0) {
            start = x;
        } else if (!filled && start >= 0) {
            float width = static_cast<float>(x - start);
            float height = static_cast<float>(last - first + 1);
            if (width > 3.0f && height > 3.0f) {
                Rectangle found{static_cast<float>(start), static_cast<float>(first), width, height};
                animation.frames.push_back({found, {width * 0.5f, height}, true});
            }
            start = -1;
            first = bottom;
            last = top;
        }
    }
}

void SpriteSheet::unload() {
    if (texture.id != 0) {
        UnloadTexture(texture);
        texture = Texture2D{};
    }
    animations.clear();
}

bool SpriteSheet::loaded() const {
    return texture.id != 0 && !animations.empty();
}

bool SpriteSheet::draw(const std::string& name, int tick, Vector2 center, float groundOffset, bool flip,
    float rotation) const {
    auto found = animations.find(name);
    if (texture.id == 0 || found == animations.end() || found->second.frames.empty()) {
        return false;
    }
    const Animation& animation = found->second;
    const Frame& frame = animation.frames[(tick / animation.ticks) % animation.frames.size()];
    Rectangle source = frame.area;
    Rectangle target{center.x, center.y, source.width, source.height};
    Vector2 origin = frame.origin;
    if (frame.grounded) {
        origin.y -= groundOffset;
    }
    if (flip) {
        origin.x = source.width - origin.x;
        source.width = -source.width;
    }
    DrawTexturePro(texture, source, target, origin, rotation, WHITE);
    return true;
}
