#include "SpriteSheet.hpp"

#include <nlohmann/json.hpp>

#include <algorithm>
#include <cmath>
#include <cstdlib>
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

std::string readText(const std::string& path) {
    char* data = LoadFileText(path.c_str());
    std::string text = data != nullptr ? data : "";
    UnloadFileText(data);
    return text;
}

std::string attribute(const std::string& tag, const std::string& name) {
    size_t start = tag.find(" " + name + "=\"");
    if (start == std::string::npos) {
        return "";
    }
    start += name.size() + 3;
    size_t end = tag.find('"', start);
    return end == std::string::npos ? "" : tag.substr(start, end - start);
}

float number(const std::string& tag, const std::string& name) {
    return std::strtof(attribute(tag, name).c_str(), nullptr);
}

std::map<std::string, Frame> parseAtlas(const std::string& xml, Vector2 origin) {
    std::map<std::string, Frame> frames;
    size_t start = xml.find("<SubTexture");
    while (start != std::string::npos) {
        size_t end = xml.find('>', start);
        if (end == std::string::npos) {
            break;
        }
        std::string tag = xml.substr(start, end - start);
        Frame frame;
        frame.area = {number(tag, "x"), number(tag, "y"), number(tag, "width"), number(tag, "height")};
        frame.origin = {origin.x + number(tag, "frameX"), origin.y + number(tag, "frameY")};
        frames[attribute(tag, "name")] = frame;
        start = xml.find("<SubTexture", end);
    }
    return frames;
}
}

bool SpriteSheet::load(const std::string& name) {
    return loadAtlas(name) || loadText(name);
}

bool SpriteSheet::loadAtlas(const std::string& name) {
    using nlohmann::json;
    json data = json::parse(readText("sprites/" + name + ".json"), nullptr, false);
    if (!data.is_object()) {
        return false;
    }
    try {
        Vector2 origin{data.at("origin").at(0).get<float>(), data.at("origin").at(1).get<float>()};
        std::string xml = readText("sprites/" + data.value("atlas", name + ".xml"));
        std::map<std::string, Frame> frames = parseAtlas(xml, origin);
        for (const auto& [key, value] : data.at("animations").items()) {
            Animation animation;
            animation.ticks = std::max(value.value("ticks", 6), 1);
            for (const json& entry : value.at("frames")) {
                std::string frameName = entry.is_string() ? entry.get<std::string>() : entry.at("name").get<std::string>();
                int repeat = entry.is_object() ? std::clamp(entry.value("repeat", 1), 1, 1000) : 1;
                auto found = frames.find(frameName);
                if (found != frames.end()) {
                    animation.frames.insert(animation.frames.end(), repeat, found->second);
                }
            }
            animations[key] = animation;
        }
        Image image = LoadImage(("sprites/" + data.value("image", name + ".png")).c_str());
        if (IsImageValid(image)) {
            ImageFormat(&image, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
            for (const json& color : data.value("background", json::array())) {
                removeColor(image, parseColor(color.get<std::string>(), image));
            }
            texture = LoadTextureFromImage(image);
        }
        UnloadImage(image);
    } catch (const json::exception& error) {
        TraceLog(LOG_WARNING, "SPRITES: %s", error.what());
        animations.clear();
    }
    return loaded();
}

bool SpriteSheet::loadText(const std::string& name) {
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
    if (rotation == 0.0f) {
        center = {std::floor(center.x), std::floor(center.y)};
    }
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
