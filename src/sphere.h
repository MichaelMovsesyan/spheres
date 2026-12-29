#pragma once

#include <raylib.h>

struct Sphere
{
    Vector3 center{ 0.0f, 0.0f, 0.0f };
    float radius = 1.0f;
    Color color = WHITE;
};

// Call these between BeginMode3D() and EndMode3D().

inline void drawSphere(const Sphere& sphere)
{
    DrawSphere(sphere.center, sphere.radius, sphere.color);
}

// More rings and slices give a finer wireframe.
inline void drawSphereWires(const Sphere& sphere, int rings = 16, int slices = 16)
{
    DrawSphereWires(sphere.center, sphere.radius, rings, slices, sphere.color);
}
