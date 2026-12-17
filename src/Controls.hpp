#pragma once

#include "Player.hpp"
#include "raylib.h"

class Controls {
public:
    void poll(float viewWidth, float viewHeight, float scale, Vector2 offset);
    Input consume();
    bool takeConfirm();
    bool takePause();
    void draw(bool playing) const;

private:
    struct Button {
        Vector2 center{0, 0};
        float radius = 0.0f;
        bool held = false;
    };

    Button left;
    Button right;
    Button down;
    Button jump;
    Button pause;
    Input state;
    bool wasTouching = false;
    bool touchVisible = false;
    bool jumpQueued = false;
    bool confirmQueued = false;
    bool pauseQueued = false;
};
