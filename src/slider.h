#pragma once

#include <raylib.h>

// A horizontal bar with a round handle, for choosing a value from 0 to a
// maximum.
class Slider {
 public:
  Slider(Rectangle bar, float max_value, float value);

  // Follows the mouse from a click on the slider until the button is released.
  void Update();

  // Uses screen positions, so call it after EndMode3D().
  void Draw() const;

  float Value() const;
  bool IsDragging() const;

 private:
  static constexpr float kHandleRadius = 8.0f;  // pixels

  Rectangle bar_;  // position and size on the screen, in pixels
  float max_value_;
  float value_;
  bool is_dragging_ = false;
};
