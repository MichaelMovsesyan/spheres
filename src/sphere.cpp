#include "sphere.h"

Sphere::Sphere(Vector3 center, float radius, Color color)
    : center(center), radius(radius), color(color)
{
}

void Sphere::drawWires(int rings, int slices) const
{
    DrawSphereWires(center, radius, rings, slices, color);
}
