#pragma once

#include <raylib.h>

#include <deque>

class Sphere {
 public:
  Sphere(Vector3 center, float radius, float mass, Color color,
         Vector3 velocity = {0.0f, 0.0f, 0.0f});

  // Pulls this sphere toward the other one. Call before Update().
  void Gravity(const Sphere& other, float dt);

  void Update(float dt);

  // Bounces both spheres off each other if they touch. Call once per pair.
  void Bounce(Sphere& other);

  // Adds the current position to the trail. Call once per frame.
  void UpdateTrail();

  void Draw() const;

  void DrawTrail() const;

  Vector3 Center() const;

 private:
  static constexpr float kG = 1.0f;  // gravitational constant, in our own units
  static constexpr size_t kMaxTrailPoints = 300;  // about 5 seconds at 60 FPS

  Vector3 center_;
  float radius_;
  float mass_;
  Color color_;
  Vector3 velocity_;           // units per second
  std::deque<Vector3> trail_;  // past positions, oldest first
};
