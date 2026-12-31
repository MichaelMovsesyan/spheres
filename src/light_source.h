#pragma once

#include <raylib.h>

// A light that shines from one point. Loads its shader when created and unloads
// it when destroyed, so the window must be open for its whole lifetime.
class LightSource {
 public:
  explicit LightSource(Vector3 position);
  ~LightSource();

  LightSource(const LightSource&) = delete;
  LightSource& operator=(const LightSource&) = delete;

  // Everything drawn between Begin() and End() is lit. Call both every frame,
  // inside BeginMode3D() and EndMode3D().
  void Begin() const;
  void End() const;

  void SetPosition(Vector3 position);

 private:
  Shader shader_;
  Vector3 position_;
};
