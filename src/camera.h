#pragma once

#include <raylib.h>

// Named SceneCamera because raylib already uses the name Camera.
class SceneCamera : public Camera3D {
 public:
  SceneCamera(Vector3 position, Vector3 direction, Vector3 up, float fovy,
              int projection);

  void Update(float dt);

 private:
  static constexpr float kMoveSpeed = 5.0f;           // units per second
  static constexpr float kMouseSensitivity = 0.003f;  // radians per pixel
  static constexpr float kMaxPitch =
      89.0f * DEG2RAD;  // stop before straight up/down

  Vector3 direction_;  // where the camera faces, always length 1
};
