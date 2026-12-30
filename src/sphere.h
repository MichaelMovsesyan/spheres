#pragma once

#include <raylib.h>

class Sphere {
 public:
  Sphere(Vector3 center, float radius, Color color);

  void Update(float dt);

  void DrawWires(int rings, int slices) const;

 private:
  static constexpr float kGravity = -9.81f;  // units per second, every second

  Vector3 center_;
  float radius_;
  Color color_;
  float velocity_ = 0.0f;  // up and down only; positive is up
  float bounce_speed_;     // speed needed to get back to the starting height
};
