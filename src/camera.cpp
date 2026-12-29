#include "camera.h"

SceneCamera::SceneCamera(Vector3 position, Vector3 target, Vector3 up, float fovy, int projection)
    : Camera3D{ position, target, up, fovy, projection }
{
}
