#pragma once

#include <raylib.h>

class Sphere {
 public:
  Sphere(Vector3 center, float radius, float mass, Color color,
         Vector3 velocity = {0.0f, 0.0f, 0.0f});

  // Pulls this sphere toward the other one. Call before Update().
  void Gravity(const Sphere& other, float dt);

  void Update(float dt);

  void Draw() const;

 private:
  static constexpr float kG = 1.0f;  // gravitational constant, in our own units

  Vector3 center_;
  float radius_;
  float mass_;
  Color color_;
  Vector3 velocity_;  // units per second
};
