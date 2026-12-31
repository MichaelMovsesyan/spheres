#include <raylib.h>

#include <vector>

#include "camera.h"
#include "sphere.h"

int main() {
  constexpr int kScreenWidth = 800;
  constexpr int kScreenHeight = 600;

  SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
  InitWindow(kScreenWidth, kScreenHeight, "sphere");
  SetTargetFPS(60);
  SetExitKey(KEY_NULL);  // Esc hides or shows the mouse instead of quitting

  SceneCamera camera({0.0f, 10.0f, 10.0f},  // position
                     {0.0f, -1.0f, -1.0f},  // direction
                     {0.0f, 1.0f, 0.0f},    // up
                     45.0f,                 // fovy
                     CAMERA_PERSPECTIVE     // projection
  );

  // Blue's velocity makes the total mass * velocity zero, so the group doesn't
  // drift.
  std::vector<Sphere> balls = {
      Sphere({1.0f, 0.0f, 2.0f}, 2.0f, 30.0f, BLUE,
             {0.0f, 0.0f, -0.185f / 30.0f}),
      Sphere({7.0f, 0.0f, 2.0f}, 0.5f, 0.5f, RED, {0.0f, 0.0f, -2.0f}),
      Sphere({-11.0f, 0.0f, 2.0f}, 0.75f, 0.75f, GREEN, {0.0f, 0.0f, 1.58f}),
  };

  while (!WindowShouldClose()) {
    if (IsKeyPressed(KEY_ESCAPE)) {
      if (IsCursorHidden()) {
        ShowCursor();
      } else {
        HideCursor();  // DisableCursor() reports broken mouse movement on WSL
      }
    }

    const float dt = GetFrameTime();
    camera.Update(dt);

    // Finish every pull before moving anything, so all pulls use the same
    // positions.
    for (size_t i = 0; i < balls.size(); ++i) {
      for (size_t j = 0; j < balls.size(); ++j) {
        if (i != j) {
          balls[i].Gravity(balls[j], dt);
        }
      }
    }

    for (Sphere& ball : balls) {
      ball.Update(dt);
    }

    BeginDrawing();
    ClearBackground(BLACK);
    BeginMode3D(camera);
    // DrawSphere((Vector3){-1.0f, 0.0f, -2.0f}, 1.0f, GREEN);

    for (const Sphere& ball : balls) {
      ball.Draw();
    }

    EndMode3D();
    DrawFPS(10, 10);
    EndDrawing();
  }

  CloseWindow();
  return 0;
}
