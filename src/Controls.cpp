#include "Controls.hpp"

void Controls::poll(float viewWidth, float viewHeight, float scale, Vector2 offset) {
#if defined(PLATFORM_ANDROID)
    touchVisible = true;
#else
    touchVisible = touchVisible || GetTouchPointCount() > 0;
#endif
    left.center = {38.0f, viewHeight - 42.0f};
    right.center = {118.0f, viewHeight - 42.0f};
    down.center = {78.0f, viewHeight - 26.0f};
    jump.center = {viewWidth - 48.0f, viewHeight - 44.0f};
    pause.center = {viewWidth - 18.0f, 18.0f};
    left.radius = right.radius = 22.0f;
    down.radius = 17.0f;
    jump.radius = 30.0f;
    pause.radius = 12.0f;

    bool pauseWasHeld = pause.held;
    Button* buttons[] = {&left, &right, &down, &jump, &pause};
    for (Button* button : buttons) {
        button->held = false;
    }
    bool touching = false;
    if (touchVisible) {
        for (int i = 0; i < GetTouchPointCount(); ++i) {
            Vector2 touch = GetTouchPosition(i);
            Vector2 point{(touch.x - offset.x) / scale, (touch.y - offset.y) / scale};
            touching = true;
            for (Button* button : buttons) {
                if (CheckCollisionPointCircle(point, button->center, button->radius + 5.0f)) {
                    button->held = true;
                }
            }
        }
    }

    bool pad = IsGamepadAvailable(0);
    float axisX = pad ? GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_X) : 0.0f;
    float axisY = pad ? GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_Y) : 0.0f;
    bool wasJumping = state.jump;
    state.left = left.held || IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A) || axisX < -0.4f ||
        (pad && IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_FACE_LEFT));
    state.right = right.held || IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D) || axisX > 0.4f ||
        (pad && IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_FACE_RIGHT));
    state.down = down.held || IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S) || axisY > 0.6f ||
        (pad && IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_FACE_DOWN));
    state.jump = jump.held || IsKeyDown(KEY_SPACE) || IsKeyDown(KEY_Z) || IsKeyDown(KEY_W) ||
        (pad && IsGamepadButtonDown(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN));
    jumpQueued = jumpQueued || (state.jump && !wasJumping);

    confirmQueued = confirmQueued || IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE) ||
        (touching && !wasTouching) || (pad && IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN)) ||
        IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    wasTouching = touching;
    pauseQueued = pauseQueued || (pause.held && !pauseWasHeld) || IsKeyPressed(KEY_ESCAPE) ||
        IsKeyPressed(KEY_P) || IsKeyPressed(KEY_BACK) ||
        (pad && IsGamepadButtonPressed(0, GAMEPAD_BUTTON_MIDDLE_RIGHT));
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
    for (const Button* button : {&left, &right, &down, &jump, &pause}) {
        DrawCircleV(button->center, button->radius, Fade(WHITE, button->held ? 0.35f : 0.12f));
        DrawCircleLinesV(button->center, button->radius, Fade(WHITE, 0.45f));
    }
    Color icon = Fade(WHITE, 0.75f);
    DrawTriangle({left.center.x - 9, left.center.y}, {left.center.x + 6, left.center.y + 9},
        {left.center.x + 6, left.center.y - 9}, icon);
    DrawTriangle({right.center.x + 9, right.center.y}, {right.center.x - 6, right.center.y - 9},
        {right.center.x - 6, right.center.y + 9}, icon);
    DrawTriangle({down.center.x, down.center.y + 7}, {down.center.x + 7, down.center.y - 4},
        {down.center.x - 7, down.center.y - 4}, icon);
    DrawTriangle({jump.center.x, jump.center.y - 12}, {jump.center.x - 12, jump.center.y + 8},
        {jump.center.x + 12, jump.center.y + 8}, icon);
    DrawRectangleRec({pause.center.x - 4, pause.center.y - 5, 3, 10}, icon);
    DrawRectangleRec({pause.center.x + 1, pause.center.y - 5, 3, 10}, icon);
}
