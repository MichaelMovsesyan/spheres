#include "slider.h"

#include <raymath.h>

Slider::Slider(Rectangle bar, float max_value, float value)
    : bar_(bar), max_value_(max_value), value_(value) {}

void Slider::Update() {
  const Vector2 mouse = GetMousePosition();

  // The handle is bigger than the bar, so make the clickable area bigger too.
  const Rectangle clickable = {bar_.x - kHandleRadius, bar_.y - kHandleRadius,
                               bar_.width + 2.0f * kHandleRadius,
                               bar_.height + 2.0f * kHandleRadius};

  if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
      CheckCollisionPointRec(mouse, clickable)) {
    is_dragging_ = true;
  }

  if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
    is_dragging_ = false;
  }

  if (is_dragging_) {
    const float fraction = (mouse.x - bar_.x) / bar_.width;
    value_ = Clamp(fraction, 0.0f, 1.0f) * max_value_;
  }
}

void Slider::Draw() const {
  const float fraction = value_ / max_value_;  // 0 is the left end, 1 the right
  const Vector2 handle = {bar_.x + bar_.width * fraction,
                          bar_.y + bar_.height / 2.0f};
  const bool is_hovered =
      CheckCollisionPointCircle(GetMousePosition(), handle, kHandleRadius);

  DrawRectangleRec(bar_, GRAY);
  DrawCircleV(handle, kHandleRadius, is_hovered ? LIGHTGRAY : WHITE);
}

float Slider::Value() const {
  return value_;
}

bool Slider::IsDragging() const {
  return is_dragging_;
}
