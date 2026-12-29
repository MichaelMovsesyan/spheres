#pragma once

#include <raylib.h>

// Named SceneCamera because raylib already uses the name Camera.
class SceneCamera : public Camera3D
{
public:
    SceneCamera(Vector3 position, Vector3 target, Vector3 up, float fovy, int projection);
};
