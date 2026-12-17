#pragma once

#include "Player.hpp"
#include "Stick.hpp"
#include "raylib.h"

#include <vector>

class Controls {
public:
    void poll(float viewWidth, float viewHeight, float scale, Vector2 offset);
    Input consume();
    bool takeConfirm();
    bool takePause();
    void draw(bool playing) const;
    void reset();

private:
    void pollTouches(float viewWidth, float viewHeight, float scale, Vector2 offset);

    struct Button {
        Vector2 center{0, 0};
        float radius = 0.0f;
        bool held = false;
    };

    Stick stick;
    Button jump;
    Button pause;
    Input state;
    int touchCount = 0;
    std::vector<int> knownTouches;
    bool touchVisible = false;
    bool jumpQueued = false;
    bool confirmQueued = false;
    bool pauseQueued = false;
};
