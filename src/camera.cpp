#include "camera.h"

#include <raymath.h>

#include <cmath>

SceneCamera::SceneCamera(Vector3 position, Vector3 direction, Vector3 up,
                         float fovy, int projection)
    : Camera3D{position, Vector3Add(position, Vector3Normalize(direction)), up,
               fovy, projection},
      direction_(Vector3Normalize(direction)) {}

void SceneCamera::Update(float dt) {
  const float distance = kMoveSpeed * dt;  // how far to move this frame
  const Vector3 right = Vector3Normalize(Vector3CrossProduct(direction_, up));

  // Look around while the right mouse button is held.
  if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
    const Vector2 mouse_delta = GetMouseDelta();
    const float pitch = std::asin(Clamp(direction_.y, -1.0f, 1.0f));

    // Past straight up or down, the view would flip over.
    const float new_pitch =
        Clamp(pitch - mouse_delta.y * kMouseSensitivity, -kMaxPitch, kMaxPitch);
    direction_ = Vector3Normalize(
        Vector3RotateByAxisAngle(direction_, right, new_pitch - pitch));

    // A positive angle turns left, so negate it to follow the mouse.
    const float yaw = -mouse_delta.x * kMouseSensitivity;
    direction_ = Vector3RotateByAxisAngle(direction_, up, yaw);
  }

  if (IsKeyDown(KEY_W)) {
    position = Vector3Add(position, Vector3Scale(direction_, distance));
  }

  if (IsKeyDown(KEY_A)) {
    position = Vector3Subtract(position, Vector3Scale(right, distance));
  }

  if (IsKeyDown(KEY_S)) {
    position = Vector3Subtract(position, Vector3Scale(direction_, distance));
  }

  if (IsKeyDown(KEY_D)) {
    position = Vector3Add(position, Vector3Scale(right, distance));
  }

  if (IsKeyDown(KEY_SPACE)) {
    position = Vector3Add(position, Vector3Scale(up, distance));
  }

  if (IsKeyDown(KEY_LEFT_SHIFT)) {
    position = Vector3Subtract(position, Vector3Scale(up, distance));
  }

  // raylib needs a point to look at, so keep it one step ahead of the camera.
  target = Vector3Add(position, direction_);
}
