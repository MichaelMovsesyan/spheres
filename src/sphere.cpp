#include "sphere.h"

#include <cmath>

Sphere::Sphere(Vector3 center, float radius, Color color)
    : center_(center),
      radius_(radius),
      color_(color),
      bounce_speed_(std::sqrt(2.0f * -kGravity * (center.y - radius))) {}

void Sphere::Update(float dt) {
  velocity_ += kGravity * dt;
  center_.y += velocity_ * dt;

  // The plane is at height 0, so the ball touches it one radius above that.
  if (center_.y <= radius_) {
    center_.y = radius_;
    velocity_ = bounce_speed_;
  }
}

void Sphere::DrawWires(int rings, int slices) const {
  DrawSphereWires(center_, radius_, rings, slices, color_);
}
