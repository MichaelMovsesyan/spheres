#pragma once

#include <raylib.h>

class Sphere
{
public:
    Sphere(Vector3 center, float radius, Color color);

    void drawWires(int rings, int slices) const;

private:
    Vector3 center;
    float radius;
    Color color;
};
