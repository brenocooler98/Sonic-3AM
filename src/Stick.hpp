#pragma once

struct StickPoint {
    float x = 0.0f;
    float y = 0.0f;
};

class Stick {
public:
    static constexpr float Radius = 32.0f;
    static constexpr float KnobRadius = 15.0f;

    StickPoint base;
    StickPoint knob;

    void rest(StickPoint home);
    void press(int id, StickPoint point, StickPoint minimum, StickPoint maximum);
    void move(StickPoint point);
    bool active() const;
    int touch() const;
    bool left() const;
    bool right() const;
    bool down() const;

private:
    int touchId = -1;

    float axisX() const;
    float axisY() const;
};
