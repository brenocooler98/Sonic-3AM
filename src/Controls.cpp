#include "Controls.hpp"

#include <algorithm>

void Controls::poll(float viewWidth, float viewHeight, float scale, Vector2 offset) {
#if defined(PLATFORM_ANDROID)
    touchVisible = true;
#else
    touchVisible = touchVisible || GetTouchPointCount() > 0;
#endif
    int previousTouches = touchCount;
    bool pauseWasHeld = pause.held;
    pollTouches(viewWidth, viewHeight, scale, offset);

    bool pad = IsGamepadAvailable(0);
    float axisX = pad ? GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_X) : 0.0f;
    float axisY = pad ? GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_Y) : 0.0f;
    bool wasJumping = state.jump;
    state.left = stick.left() || IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A) || axisX < -0.4f ||
        (pad && IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_FACE_LEFT));
    state.right = stick.right() || IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D) || axisX > 0.4f ||
        (pad && IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_FACE_RIGHT));
    state.down = stick.down() || IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S) || axisY > 0.6f ||
        (pad && IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_FACE_DOWN));
    state.jump = jump.held || IsKeyDown(KEY_SPACE) || IsKeyDown(KEY_Z) || IsKeyDown(KEY_W) ||
        (pad && IsGamepadButtonDown(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN));
    jumpQueued = jumpQueued || (state.jump && !wasJumping);

    confirmQueued = confirmQueued || IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE) ||
        touchCount > previousTouches || (pad && IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN)) ||
        IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    pauseQueued = pauseQueued || (pause.held && !pauseWasHeld) || IsKeyPressed(KEY_ESCAPE) ||
        IsKeyPressed(KEY_P) || IsKeyPressed(KEY_BACK) ||
        (pad && IsGamepadButtonPressed(0, GAMEPAD_BUTTON_MIDDLE_RIGHT));
}

void Controls::pollTouches(float viewWidth, float viewHeight, float scale, Vector2 offset) {
    const StickPoint home{62.0f, viewHeight - 84.0f};
    jump.center = {viewWidth - 48.0f, viewHeight - 60.0f};
    jump.radius = 30.0f;
    jump.held = false;
    pause.center = {viewWidth - 18.0f, 18.0f};
    pause.radius = 12.0f;
    pause.held = false;
    touchCount = touchVisible ? GetTouchPointCount() : 0;

    std::vector<int> touches;
    bool stickHeld = false;
    for (int i = 0; i < touchCount; ++i) {
        int id = GetTouchPointId(i);
        Vector2 touch = GetTouchPosition(i);
        Vector2 point{(touch.x - offset.x) / scale, (touch.y - offset.y) / scale};
        bool fresh = std::find(knownTouches.begin(), knownTouches.end(), id) == knownTouches.end();
        touches.push_back(id);
        if (stick.active() && stick.touch() == id) {
            stick.move({point.x, point.y});
            stickHeld = true;
        } else if (!stick.active() && fresh && point.x < viewWidth * 0.45f && point.y > 64.0f) {
            float edge = Stick::Radius + 6.0f;
            stick.press(id, {point.x, point.y}, {edge, 64.0f + edge}, {viewWidth * 0.45f, viewHeight - edge});
            stickHeld = true;
        } else {
            for (Button* button : {&jump, &pause}) {
                button->held = button->held ||
                    CheckCollisionPointCircle(point, button->center, button->radius + 6.0f);
            }
        }
    }
    knownTouches = touches;
    if (!stickHeld) {
        stick.rest(home);
    }
}

void Controls::reset() {
    state = Input();
    jumpQueued = false;
}

Input Controls::consume() {
    Input input = state;
    input.jump = input.jump || jumpQueued;
    input.jumpPressed = jumpQueued;
    jumpQueued = false;
    return input;
}

bool Controls::takeConfirm() {
    bool value = confirmQueued;
    confirmQueued = false;
    jumpQueued = jumpQueued && !value;
    return value;
}

bool Controls::takePause() {
    bool value = pauseQueued;
    pauseQueued = false;
    return value;
}

void Controls::draw(bool playing) const {
    if (!touchVisible || !playing) {
        return;
    }
    Vector2 base{stick.base.x, stick.base.y};
    Vector2 knob{stick.knob.x, stick.knob.y};
    DrawCircleV(base, Stick::Radius, Fade(WHITE, 0.10f));
    DrawCircleLinesV(base, Stick::Radius, Fade(WHITE, 0.45f));
    DrawCircleV(knob, Stick::KnobRadius, Fade(WHITE, stick.active() ? 0.5f : 0.25f));
    DrawCircleLinesV(knob, Stick::KnobRadius, Fade(WHITE, 0.6f));
    for (const Button* button : {&jump, &pause}) {
        DrawCircleV(button->center, button->radius, Fade(WHITE, button->held ? 0.35f : 0.12f));
        DrawCircleLinesV(button->center, button->radius, Fade(WHITE, 0.45f));
    }
    Color icon = Fade(WHITE, 0.75f);
    DrawTriangle({jump.center.x, jump.center.y - 12}, {jump.center.x - 12, jump.center.y + 8},
        {jump.center.x + 12, jump.center.y + 8}, icon);
    DrawRectangleRec({pause.center.x - 4, pause.center.y - 5, 3, 10}, icon);
    DrawRectangleRec({pause.center.x + 1, pause.center.y - 5, 3, 10}, icon);
}
