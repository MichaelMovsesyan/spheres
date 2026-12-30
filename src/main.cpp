#include <raylib.h>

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
  Sphere main_ball({1.0f, 0.0f, 2.0f}, 2.0f, BLUE);
  Sphere small_ball({7.0f, 0.0f, 2.0f}, 0.5f, RED, {0.0f, 0.0f, -2.0f});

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
    small_ball.Gravity(main_ball, dt);
    main_ball.Update(dt);
    small_ball.Update(dt);

    BeginDrawing();
    ClearBackground(BLACK);
    BeginMode3D(camera);
    // DrawSphere((Vector3){-1.0f, 0.0f, -2.0f}, 1.0f, GREEN);
    main_ball.Draw();
    small_ball.Draw();
    EndMode3D();
    DrawFPS(10, 10);
    EndDrawing();
  }

  CloseWindow();
  return 0;
}
