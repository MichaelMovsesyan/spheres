#pragma once

#include <algorithm>
#include <cmath>

#include <raylib.h>
#include <raymath.h>

// Perspective camera at `position` looking at `target`, with +Y up.
inline Camera3D createCamera(Vector3 position, Vector3 target = { 0.0f, 0.0f, 0.0f }, float fovy = 45.0f)
{
    Camera3D camera{};
    camera.position = position;
    camera.target = target;
    camera.up = { 0.0f, 1.0f, 0.0f };
    camera.fovy = fovy;
    camera.projection = CAMERA_PERSPECTIVE;
    return camera;
}

// Rotate the camera around its target. Angles are in radians; positive pitch moves up.
// Pitch stops just short of the poles, where the view would flip.
inline void orbitCamera(Camera3D& camera, float yaw, float pitch)
{
    constexpr float maxPitch = 89.0f * DEG2RAD;

    const Vector3 offset = Vector3Subtract(camera.position, camera.target);
    const float distance = Vector3Length(offset);
    if (distance == 0.0f) return;

    const float newYaw = std::atan2(offset.x, offset.z) + yaw;
    const float currentPitch = std::asin(std::clamp(offset.y / distance, -1.0f, 1.0f));
    const float newPitch = std::clamp(currentPitch + pitch, -maxPitch, maxPitch);

    camera.position = Vector3Add(camera.target, {
        distance * std::cos(newPitch) * std::sin(newYaw),
        distance * std::sin(newPitch),
        distance * std::cos(newPitch) * std::cos(newYaw),
    });
}

// Move the camera toward its target (positive amount) or away from it (negative).
inline void zoomCamera(Camera3D& camera, float amount, float minDistance = 1.0f)
{
    const Vector3 offset = Vector3Subtract(camera.position, camera.target);
    const float distance = std::max(Vector3Length(offset) - amount, minDistance);
    camera.position = Vector3Add(camera.target, Vector3Scale(Vector3Normalize(offset), distance));
}
