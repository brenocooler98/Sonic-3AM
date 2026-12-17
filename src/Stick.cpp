#include "Stick.hpp"

#include <algorithm>
#include <cmath>

void Stick::rest(StickPoint home) {
    touchId = -1;
    base = home;
    knob = home;
}

void Stick::press(int id, StickPoint point, StickPoint minimum, StickPoint maximum) {
    touchId = id;
    base = {std::clamp(point.x, minimum.x, maximum.x), std::clamp(point.y, minimum.y, maximum.y)};
    move(point);
}

void Stick::move(StickPoint point) {
    float dx = point.x - base.x;
    float dy = point.y - base.y;
    float distance = std::sqrt(dx * dx + dy * dy);
    float scale = distance > Radius ? Radius / distance : 1.0f;
    knob = {base.x + dx * scale, base.y + dy * scale};
}

bool Stick::active() const {
    return touchId >= 0;
}

int Stick::touch() const {
    return touchId;
}

float Stick::axisX() const {
    return (knob.x - base.x) / Radius;
}

float Stick::axisY() const {
    return (knob.y - base.y) / Radius;
}

bool Stick::down() const {
    return axisY() > 0.45f && axisY() > std::fabs(axisX());
}

bool Stick::left() const {
    return axisX() < -0.28f && !down();
}

bool Stick::right() const {
    return axisX() > 0.28f && !down();
}
