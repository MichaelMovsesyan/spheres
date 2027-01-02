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

void Sphere::Bounce(Sphere& other) {
  const Vector3 to_other = Vector3Subtract(other.center_, center_);
  const float distance = Vector3Length(to_other);

  if (distance > radius_ + other.radius_) {
    return;  // not touching
  }

  const Vector3 direction = Vector3Normalize(to_other);
  const float total_mass = mass_ + other.mass_;

  // Move them apart until they only just touch. The heavier ball moves less.
  const float overlap = radius_ + other.radius_ - distance;
  center_ = Vector3Subtract(
      center_, Vector3Scale(direction, overlap * other.mass_ / total_mass));
  other.center_ = Vector3Add(
      other.center_, Vector3Scale(direction, overlap * mass_ / total_mass));

  // How fast the gap between the two is closing.
  const float approach =
      Vector3DotProduct(Vector3Subtract(velocity_, other.velocity_), direction);

  if (approach <= 0.0f) {
    return;  // already moving apart
  }

  // The heavier ball changes less.
  const float change = approach * 2.0f * other.mass_ / total_mass;
  const float other_change = approach * 2.0f * mass_ / total_mass;

  velocity_ = Vector3Subtract(velocity_, Vector3Scale(direction, change));
  other.velocity_ =
      Vector3Add(other.velocity_, Vector3Scale(direction, other_change));
}

void Sphere::UpdateTrail() {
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
