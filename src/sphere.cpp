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
  trail_.push_back(center_);

  if (trail_.size() > kMaxTrailPoints) {
    trail_.pop_front();
  }
}

void Sphere::Draw() const {
  DrawSphere(center_, radius_, color_);
}

void Sphere::DrawTrail() const {
  // Start at 1, so each line joins a point to the one before it.
  for (size_t i = 1; i < trail_.size(); ++i) {
    // Close to 0 at the oldest point, close to 1 next to the ball.
    const float alpha = static_cast<float>(i) / trail_.size();
    DrawLine3D(trail_[i - 1], trail_[i], Fade(color_, alpha));
  }
}

Vector3 Sphere::Center() const {
  return center_;
}
