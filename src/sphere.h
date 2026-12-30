#pragma once

#include <raylib.h>

class Sphere {
 public:
  Sphere(Vector3 center, float radius, Color color,
         Vector3 velocity = {0.0f, 0.0f, 0.0f});

  // Pulls this sphere toward the other one. Call before Update().
  void Gravity(const Sphere& other, float dt);

  void Update(float dt);

  void Draw() const;

 private:
  static constexpr float kStrength = 30.0f;  // stands in for G * M

  Vector3 center_;
  float radius_;
  Color color_;
  Vector3 velocity_;  // units per second
};
