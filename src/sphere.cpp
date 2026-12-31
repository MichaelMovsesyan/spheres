#include "sphere.h"

#include <raymath.h>

Sphere::Sphere(Vector3 center, float radius, float mass, Color color,
               Vector3 velocity)
    : center_(center),
      radius_(radius),
      mass_(mass),
      color_(color),
      velocity_(velocity) {}

void Sphere::Gravity(const Sphere& other, float dt) {
  const Vector3 to_other = Vector3Subtract(other.center_, center_);
  const float distance = Vector3Length(to_other);
  const Vector3 direction = Vector3Normalize(to_other);

  const float acceleration = kG * other.mass_ / (distance * distance);
  velocity_ = Vector3Add(velocity_, Vector3Scale(direction, acceleration * dt));
}

void Sphere::Update(float dt) {
  center_ = Vector3Add(center_, Vector3Scale(velocity_, dt));
}

void Sphere::Draw() const {
  DrawSphere(center_, radius_, color_);
}
