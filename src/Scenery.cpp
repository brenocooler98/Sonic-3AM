#include "Scenery.hpp"

#include <algorithm>

namespace {
const Color WallDark{46, 52, 92, 255};
const Color WallLight{54, 61, 106, 255};
const Color WoodDark{92, 58, 44, 255};
const Color WoodLight{134, 86, 58, 255};
const Color Moonlight{206, 222, 255, 255};
const Color ClockRed{255, 74, 74, 255};

struct Fabric {
    Color first;
    Color second;
    Color edge;
};

struct Style {
    Color floor;
    Color floorEdge;
    Color floorLine;
    Fabric mound;
};

const Fabric BedFabric{{84, 110, 190, 255}, {70, 94, 170, 255}, {170, 192, 240, 255}};

const Style& styleFor(Theme theme) {
    static const Style Styles[] = {
        {WoodLight, {180, 122, 82, 255}, WoodDark,
            {{176, 92, 116, 255}, {156, 78, 104, 255}, {226, 154, 168, 255}}},
        {{110, 62, 52, 255}, {150, 92, 70, 255}, {74, 40, 38, 255},
            {{150, 42, 54, 255}, {132, 34, 48, 255}, {226, 178, 92, 255}}},
        {{176, 184, 190, 255}, {224, 230, 232, 255}, {112, 122, 134, 255},
            {{220, 222, 226, 255}, {196, 76, 78, 255}, {250, 250, 250, 255}}}
    };
    return Styles[static_cast<int>(theme)];
}

void drawBedroomWall(const Level&, const View& view) {
    float left = view.target.x - view.width * 0.5f;
    float top = view.target.y - view.height * 0.5f;
    DrawRectangleRec({left - 2, top - 2, view.width + 4, view.height + 4}, WallDark);
    float parallax = view.target.x * 0.5f;
    float stripeStart = std::floor((left - parallax) / 48.0f) * 48.0f;
    for (float stripe = stripeStart; stripe < left - parallax + view.width + 48.0f; stripe += 48.0f) {
        DrawRectangleRec({stripe + parallax, top - 2, 24, view.height + 4}, WallLight);
    }
    for (int i = 0; i < 18; ++i) {
        float x = 170.0f + i * 480.0f + parallax;
        if (!view.visible(x, 140.0f)) {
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
    DrawRectangleRec({left - 2, 384, view.width + 4, 20}, {70, 76, 122, 255});
}

void drawBedroomFurniture(const Level& level, const View& view) {
    if (view.visible(5000, 200)) {
        DrawRectangleRec({4820, 130, 150, 275}, WoodDark);
        DrawRectangleRec({4828, 138, 64, 259}, WoodLight);
        DrawRectangleRec({4894, 138, 70, 259}, {14, 12, 22, 255});
        if (view.tick % 260 > 20 && std::fabs(view.playerX - 4930) > 110.0f) {
            float look = std::clamp((view.playerX - 4930) * 0.01f, -2.0f, 2.0f);
            DrawCircleV({4918, 240}, 5, RAYWHITE);
            DrawCircleV({4938, 240}, 5, RAYWHITE);
            DrawCircleV({4918 + look, 240}, 2, ClockRed);
            DrawCircleV({4938 + look, 240}, 2, ClockRed);
        }
    }
}

void drawHallwayWall(const Level& level, const View& view) {
    float left = view.target.x - view.width * 0.5f;
    float top = view.target.y - view.height * 0.5f;
    float parallax = view.target.x * 0.4f;
    DrawRectangleRec({left - 2, top - 2, view.width + 4, view.height + 4}, {60, 78, 74, 255});
    float start = std::floor((left - parallax) / 28.0f) * 28.0f;
    for (float x = start; x < left - parallax + view.width + 28.0f; x += 28.0f) {
        DrawRectangleRec({x + parallax, top - 2, 3, view.height + 4}, {70, 92, 86, 255});
        for (float y = std::floor(top / 28.0f) * 28.0f; y < top + view.height + 28.0f; y += 28.0f) {
            DrawPoly({x + parallax + 15.0f, y}, 4, 4.0f, 0.0f, {74, 98, 90, 255});
        }
    }
    DrawRectangleRec({left - 2, 330, view.width + 4, 72}, {86, 56, 50, 255});
    DrawRectangleRec({left - 2, 328, view.width + 4, 5}, {126, 84, 66, 255});
    for (float x = start; x < left - parallax + view.width + 56.0f; x += 28.0f) {
        DrawRectangleRec({x + parallax, 340, 22, 50}, {74, 46, 44, 255});
    }
    for (int i = 0; i < 18; ++i) {
        float x = 220.0f + i * 260.0f + parallax;
        if (!view.visible(x, 70.0f)) {
            continue;
        }
        if (i % 3 == 2) {
            DrawRectangleRec({x - 34, 226, 68, 176}, {58, 34, 34, 255});
            DrawRectangleRec({x - 28, 232, 56, 170}, {112, 70, 56, 255});
            DrawRectangleRec({x - 20, 242, 40, 58}, {92, 56, 48, 255});
            DrawRectangleRec({x - 20, 312, 40, 74}, {92, 56, 48, 255});
            DrawCircleV({x + 21, 318}, 3, {230, 188, 92, 255});
            continue;
        }
        DrawRectangleRec({x - 26, 206, 52, 66}, {176, 134, 62, 255});
        DrawRectangleRec({x - 21, 211, 42, 56}, {36, 40, 48, 255});
        DrawCircleV({x, 234}, 10, {190, 160, 140, 255});
        DrawEllipse(static_cast<int>(x), 262, 17, 13, i % 2 == 0 ? Color{96, 52, 70, 255} : Color{52, 70, 96, 255});
        DrawRectangleRec({x - 21, 267, 42, 5}, {176, 134, 62, 255});
        DrawRectangleRec({x - 11, 222, 22, 5}, {70, 50, 44, 255});
        float look = std::clamp((view.playerX - x) * 0.02f, -2.0f, 2.0f);
        DrawCircleV({x - 4, 234}, 2.6f, RAYWHITE);
        DrawCircleV({x + 4, 234}, 2.6f, RAYWHITE);
        DrawCircleV({x - 4 + look, 234}, 1.2f, BLACK);
        DrawCircleV({x + 4 + look, 234}, 1.2f, BLACK);
    }
    for (float x : {1060.0f, 3240.0f, 4120.0f, 6560.0f}) {
        if (x < level.width && view.visible(x, 50.0f)) {
            DrawRectangleRec({x - 22, 250, 44, 152}, {72, 42, 38, 255});
            DrawRectangleRec({x - 26, 244, 52, 8}, {104, 64, 52, 255});
            DrawCircleV({x, 276}, 16, {232, 222, 190, 255});
            DrawLineEx({x, 276}, {x + 11, 276}, 2, BLACK);
            DrawLineEx({x, 276}, {x, 264}, 2, BLACK);
            DrawRectangleRec({x - 13, 300, 26, 84}, {32, 22, 26, 255});
            float swing = std::sin(view.tick * 0.05f) * 8.0f;
            DrawLineEx({x, 300}, {x + swing, 362}, 1.5f, {220, 180, 90, 255});
            DrawCircleV({x + swing, 364}, 5, {240, 200, 100, 255});
        }
    }
}

void drawKitchenWall(const Level&, const View& view) {
    float left = view.target.x - view.width * 0.5f;
    float top = view.target.y - view.height * 0.5f;
    float parallax = view.target.x * 0.4f;
    DrawRectangleRec({left - 2, top - 2, view.width + 4, view.height + 4}, {74, 100, 120, 255});
    float start = std::floor((left - parallax) / 24.0f) * 24.0f;
    for (float x = start; x < left - parallax + view.width + 24.0f; x += 24.0f) {
        DrawRectangleRec({x + parallax, top - 2, 1, view.height + 4}, {54, 76, 96, 255});
    }
    for (float y = std::floor(top / 24.0f) * 24.0f; y < top + view.height + 24.0f; y += 24.0f) {
        DrawRectangleRec({left - 2, y, view.width + 4, 1}, {54, 76, 96, 255});
    }
    for (int i = 0; i < 14; ++i) {
        float x = 240.0f + i * 400.0f + parallax;
        if (!view.visible(x, 130.0f)) {
            continue;
        }
        if (i % 3 == 0) {
            DrawRectangleRec({x - 44, 208, 88, 194}, {206, 214, 220, 255});
            DrawRectangleRec({x - 44, 268, 88, 3}, {130, 142, 154, 255});
            DrawRectangleRec({x + 28, 226, 5, 30}, {130, 142, 154, 255});
            DrawRectangleRec({x + 28, 284, 5, 46}, {130, 142, 154, 255});
            DrawRectangleRec({x - 28, 222, 14, 16}, {250, 220, 110, 255});
            DrawRectangleRec({x - 8, 230, 12, 14}, {236, 130, 120, 255});
        } else if (i % 3 == 1) {
            DrawRectangleRec({x - 84, 196, 168, 60}, {120, 78, 62, 255});
            for (int door = 0; door < 3; ++door) {
                DrawRectangleRec({x - 80 + door * 55, 200, 51, 52}, {146, 98, 74, 255});
                DrawCircleV({x - 38 + door * 55, 226}, 2, {230, 200, 120, 255});
            }
            DrawRectangleRec({x - 84, 270, 168, 3}, {60, 66, 78, 255});
            for (int tool = 0; tool < 4; ++tool) {
                float toolX = x - 60 + tool * 40;
                DrawRectangleRec({toolX - 1, 273, 3, 20}, {60, 66, 78, 255});
                DrawCircleV({toolX, 300}, 9, tool % 2 == 0 ? Color{176, 92, 60, 255} : Color{92, 100, 114, 255});
            }
        } else {
            DrawRectangleRec({x - 50, 190, 100, 92}, {226, 230, 232, 255});
            DrawRectangleRec({x - 44, 196, 88, 80}, {18, 24, 58, 255});
            DrawCircleV({x + 18, 220}, 12, Moonlight);
            DrawRectangleRec({x - 1, 196, 3, 80}, {226, 230, 232, 255});
            DrawRectangleRec({x - 44, 196, 88, 14}, {196, 76, 78, 255});
        }
    }
    DrawRectangleRec({left - 2, 388, view.width + 4, 16}, {48, 64, 82, 255});
}

void drawBoxes(const Level& level, const View& view) {
    const Color covers[] = {{176, 62, 74, 255}, {62, 126, 164, 255}, {198, 146, 58, 255}, {92, 146, 92, 255}};
    for (size_t i = 0; i < level.boxes.size(); ++i) {
        const Box& box = level.boxes[i];
        if (!view.visible(box.x + box.width * 0.5f, box.width)) {
            continue;
        }
        if (box.oneWay && level.theme == Theme::Kitchen) {
            DrawRectangleRec({box.x, box.y, box.width, box.height}, {84, 92, 108, 255});
            DrawRectangleRec({box.x, box.y, box.width, 3}, {190, 200, 210, 255});
            DrawRectangleRec({box.x + box.width, box.y + 2, 26, 4}, {60, 44, 44, 255});
            continue;
        }
        if (box.oneWay) {
            DrawRectangleRec({box.x + 12, box.y + box.height, 5, 12}, WoodDark);
            DrawRectangleRec({box.x + box.width - 17, box.y + box.height, 5, 12}, WoodDark);
            DrawRectangleRec({box.x, box.y, box.width, box.height}, WoodDark);
            DrawRectangleRec({box.x, box.y, box.width, 4}, WoodLight);
            continue;
        }
        if (level.theme == Theme::Hallway) {
            DrawRectangleRec({box.x, box.y, box.width, box.height}, {104, 62, 48, 255});
            DrawRectangleRec({box.x - 3, box.y, box.width + 6, 6}, {150, 96, 70, 255});
            for (float drawer = box.y + 12; drawer + 18 < box.y + box.height; drawer += 24.0f) {
                DrawRectangleRec({box.x + 8, drawer, box.width - 16, 18}, {128, 78, 58, 255});
                DrawCircleV({box.x + box.width * 0.5f, drawer + 9}, 2.5f, {230, 188, 92, 255});
            }
            continue;
        }
        if (level.theme == Theme::Kitchen) {
            DrawRectangleRec({box.x, box.y, box.width, box.height}, {208, 212, 214, 255});
            DrawRectangleRec({box.x - 3, box.y, box.width + 6, 7}, {70, 78, 92, 255});
            int doors = std::max(1, static_cast<int>(box.width / 56.0f));
            float doorWidth = box.width / doors;
            for (int door = 0; door < doors; ++door) {
                float doorX = box.x + door * doorWidth;
                DrawRectangleRec({doorX + 5, box.y + 13, doorWidth - 10, box.height - 18}, {178, 186, 192, 255});
                DrawRectangleRec({doorX + doorWidth - 14, box.y + 19, 3, 12}, {90, 98, 112, 255});
            }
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

void drawGround(const Level& level, const View& view) {
    const Style& style = styleFor(level.theme);
    float left = std::floor(view.target.x - view.width * 0.5f) - 2.0f;
    float bottom = view.target.y + view.height * 0.5f + 2.0f;
    for (float x = left; x < left + view.width + 6.0f; x += 2.0f) {
        float y = level.floorAt(x);
        bool bed = level.theme == Theme::Bedroom && x > 1560 && x < 2740;
        float base = 400.0f;
        if (y < base) {
            int pattern = static_cast<int>(std::floor(x / 24.0f));
            const Fabric& fabric = bed ? BedFabric : style.mound;
            DrawRectangleRec({x, y, 2, base - y}, pattern % 2 == 0 ? fabric.first : fabric.second);
            DrawRectangleRec({x, y, 2, 4}, fabric.edge);
        }
        if (bottom > base) {
            DrawRectangleRec({x, base, 2, bottom - base}, style.floor);
            DrawRectangleRec({x, base, 2, 3}, style.floorEdge);
        }
    }
    for (float y = 416.0f; y < bottom; y += 16.0f) {
        DrawRectangleRec({left, y, view.width + 6, 1}, style.floorLine);
    }
    for (float x = std::floor(left / 64.0f) * 64.0f; x < left + view.width + 64.0f; x += 64.0f) {
        DrawRectangleRec({x, 403, 1, 13}, style.floorLine);
        DrawRectangleRec({x + 32, 417, 1, 15}, style.floorLine);
    }
}
}

void Scenery::drawObjects(const Level& level, const View& view) {
    for (const Hazard& hazard : level.hazards) {
        if (!view.visible(hazard.x + hazard.width * 0.5f, hazard.width)) {
            continue;
        }
        if (hazard.type == HazardType::Burner) {
            Color coil = hazard.active() ? Color{255, 120, 40, 255} :
                hazard.warming() ? Color{200, 60, 40, 255} : Color{70, 70, 80, 255};
            DrawRectangleRec({hazard.x - 2, hazard.y - 2, hazard.width + 4, 4}, {40, 42, 52, 255});
            DrawRectangleRec({hazard.x, hazard.y - 2, hazard.width, 2}, coil);
            if (hazard.active()) {
                for (float x = hazard.x + 4; x < hazard.x + hazard.width - 2; x += 8.0f) {
                    float flame = 14.0f + std::sin(view.tick * 0.5f + x) * 6.0f;
                    DrawTriangle({x, hazard.y - 2 - flame}, {x - 5, hazard.y - 2}, {x + 5, hazard.y - 2},
                        {255, 120, 40, 255});
                    DrawTriangle({x, hazard.y - 2 - flame * 0.55f}, {x - 3, hazard.y - 2}, {x + 3, hazard.y - 2},
                        {255, 226, 110, 255});
                }
            }
            continue;
        }
        static const Color TackColors[] = {{232, 72, 84, 255}, {72, 150, 232, 255}, {250, 190, 60, 255}};
        int count = std::max(1, static_cast<int>(hazard.width / 8.0f));
        float step = hazard.width / count;
        for (int i = 0; i < count; ++i) {
            float x = hazard.x + step * (i + 0.5f);
            if (level.theme == Theme::Kitchen) {
                DrawRectangleRec({x - 3, hazard.y - 5, 6, 5}, {150, 160, 172, 255});
                for (float tine : {-3.0f, -0.5f, 2.0f}) {
                    DrawRectangleRec({x + tine, hazard.y - 14, 1, 10}, {222, 230, 238, 255});
                }
            } else {
                DrawTriangle({x, hazard.y - 14}, {x - 2.5f, hazard.y - 3}, {x + 2.5f, hazard.y - 3},
                    {222, 230, 238, 255});
                DrawRectangleRec({x - 3.5f, hazard.y - 4, 7, 4}, TackColors[i % 3]);
            }
        }
    }
    for (const Spring& spring : level.springs) {
        if (!view.visible(spring.x, 20.0f)) {
            continue;
        }
        float height = spring.pressed > 0 ? 20.0f : 11.0f;
        for (float coil = 3.0f; coil < height - 2.0f; coil += 4.0f) {
            DrawLineEx({spring.x - 8, spring.y - coil}, {spring.x + 8, spring.y - coil - 2}, 1.5f, {190, 200, 212, 255});
        }
        DrawRectangleRec({spring.x - 11, spring.y - 3, 22, 3}, {70, 78, 96, 255});
        DrawRectangleRounded({spring.x - 12, spring.y - height - 3, 24, 5}, 0.6f, 4, {236, 72, 84, 255});
    }
    for (const Checkpoint& lamp : level.checkpoints) {
        if (!view.visible(lamp.x, 30.0f)) {
            continue;
        }
        Color shade = lamp.lit ? Color{255, 226, 130, 255} : Color{104, 112, 150, 255};
        DrawRectangleRec({lamp.x - 8, lamp.y - 3, 16, 3}, {126, 84, 62, 255});
        DrawRectangleRec({lamp.x - 1, lamp.y - 40, 3, 38}, {170, 120, 82, 255});
        DrawTriangle({lamp.x, lamp.y - 66}, {lamp.x - 15, lamp.y - 38}, {lamp.x + 15, lamp.y - 38}, shade);
        DrawRectangleRec({lamp.x - 6, lamp.y - 58, 12, 4}, shade);
        DrawRectangleRec({lamp.x - 15, lamp.y - 40, 30, 2}, lamp.lit ? RAYWHITE : Color{80, 86, 120, 255});
    }
}

void Scenery::glow(const View& view, float x, float y, float radius, Color color) {
    if (view.visible(x, radius)) {
        DrawCircleGradient(static_cast<int>(x), static_cast<int>(y), radius, color, BLACK);
    }
}

Color Scenery::ambient(Theme theme) {
    if (theme == Theme::Hallway) {
        return {104, 96, 128, 255};
    }
    return theme == Theme::Kitchen ? Color{92, 108, 150, 255} : Color{100, 106, 164, 255};
}

void Scenery::drawBackground(const Level& level, const View& view) {
    if (level.theme == Theme::Hallway) {
        drawHallwayWall(level, view);
    } else if (level.theme == Theme::Kitchen) {
        drawKitchenWall(level, view);
    } else {
        drawBedroomWall(level, view);
        drawBedroomFurniture(level, view);
    }
    drawBoxes(level, view);
}

void Scenery::drawFloor(const Level& level, const View& view) {
    drawGround(level, view);
}

void Scenery::drawLights(const Level& level, const View& view) {
    for (const Checkpoint& lamp : level.checkpoints) {
        if (lamp.lit) {
            glow(view, lamp.x, lamp.y - 44, 110, {190, 150, 80, 255});
        }
    }
    for (const Hazard& hazard : level.hazards) {
        if (hazard.type == HazardType::Spikes) {
            glow(view, hazard.x + hazard.width * 0.5f, hazard.y - 6, 40, {80, 84, 100, 255});
        } else if (hazard.active()) {
            glow(view, hazard.x + hazard.width * 0.5f, hazard.y - 10, 70, {190, 100, 40, 255});
        }
    }
    if (level.theme == Theme::Bedroom) {
        for (int i = 0; i < 18; i += 2) {
            glow(view, 170.0f + i * 480.0f + view.target.x * 0.5f, 210, 170, {70, 88, 130, 255});
        }
        glow(view, 4928, 240, 40, {90, 20, 30, 255});
    } else if (level.theme == Theme::Hallway) {
        for (float x : {1060.0f, 3240.0f, 4120.0f, 6560.0f}) {
            glow(view, x, 290, 100, {120, 96, 50, 255});
        }
    } else {
        for (int i = 0; i < 14; ++i) {
            float x = 240.0f + i * 400.0f + view.target.x * 0.4f;
            if (i % 3 == 0) {
                glow(view, x, 290, 110, {90, 120, 130, 255});
            } else if (i % 3 == 2) {
                glow(view, x, 236, 130, {70, 90, 130, 255});
            }
        }
    }
}
