#include "sphere.h"

Sphere::Sphere(Vector3 center, float radius, Color color)
    : center_(center), radius_(radius), color_(color) {}

void Sphere::DrawWires(int rings, int slices) const {
  DrawSphereWires(center_, radius_, rings, slices, color_);
}
