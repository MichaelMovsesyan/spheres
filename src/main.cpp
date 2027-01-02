#include <raylib.h>

#include <vector>

#include "camera.h"
#include "light_source.h"
#include "slider.h"
#include "sphere.h"
#include "window.h"

// One heavy ball with two light ones orbiting it.
std::vector<Sphere> MakeSolarSystem() {
  // Blue's velocity makes the total mass * velocity zero, so the group doesn't
  // drift.
  return {
      Sphere({1.0f, 0.0f, 2.0f}, 2.0f, 30.0f, BLUE,
             {0.0f, 0.0f, -0.185f / 30.0f}),
      Sphere({7.0f, 0.0f, 2.0f}, 0.5f, 0.5f, RED, {0.0f, 0.0f, -2.0f}),
      Sphere({-11.0f, 0.0f, 2.0f}, 0.75f, 0.75f, GREEN, {0.0f, 0.0f, 1.58f}),
  };
}

// Three equal balls chasing each other along one path shaped like an 8.
std::vector<Sphere> MakeFigureEight() {
  return {
      Sphere({5.82f, 0.0f, -1.46f}, 0.75f, 10.0f, BLUE, {0.60f, 0.0f, 0.56f}),
      Sphere({-5.82f, 0.0f, 1.46f}, 0.75f, 10.0f, RED, {0.60f, 0.0f, 0.56f}),
      Sphere({0.0f, 0.0f, 0.0f}, 0.75f, 10.0f, GREEN, {-1.20f, 0.0f, -1.12f}),
  };
}

int main() {
  constexpr int kScreenWidth = 800;
  constexpr int kScreenHeight = 600;

  SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
  const Window window(kScreenWidth, kScreenHeight, "sphere");
  SetTargetFPS(60);
  SetExitKey(KEY_NULL);  // Esc hides or shows the mouse instead of quitting

  SceneCamera camera({0.0f, 10.0f, 10.0f},  // position
                     {0.0f, -1.0f, -1.0f},  // direction
                     {0.0f, 1.0f, 0.0f},    // up
                     45.0f,                 // fovy
                     CAMERA_PERSPECTIVE     // projection
  );

  constexpr Vector3 kFixedLight = {0.0f, 10.0f, 0.0f};
  LightSource light(kFixedLight);

  std::vector<Sphere> balls = MakeSolarSystem();
  bool is_figure_eight = false;

  // 2 means twice as fast, 0 means paused.
  Slider speed_slider({20.0f, 50.0f, 200.0f, 6.0f}, 10.0f, 1.0f);

  constexpr float kTimeStep = 1.0f / 60.0f;  // seconds
  float unsimulated_time = 0.0f;

  while (!WindowShouldClose()) {
    if (IsKeyPressed(KEY_ESCAPE)) {
      if (IsCursorHidden()) {
        ShowCursor();
      } else {
        HideCursor();  // DisableCursor() reports broken mouse movement on WSL
      }
    }

    speed_slider.Update();

    // A click anywhere except on the slider switches setups.
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && !speed_slider.IsDragging()) {
      is_figure_eight = !is_figure_eight;
      balls = is_figure_eight ? MakeFigureEight() : MakeSolarSystem();
    }

    const float dt = GetFrameTime();
    camera.Update(dt);

    // Move the balls in steps of exactly the same size, because uneven steps
    // slowly push them off their paths. Leftover time waits for the next frame.
    unsimulated_time += dt * speed_slider.Value();
    while (unsimulated_time >= kTimeStep) {
      // Finish every pull before moving anything, so all pulls use the same
      // positions.
      for (size_t i = 0; i < balls.size(); ++i) {
        for (size_t j = 0; j < balls.size(); ++j) {
          if (i != j) {
            balls[i].Gravity(balls[j], kTimeStep);
          }
        }
      }

      for (Sphere& ball : balls) {
        ball.Update(kTimeStep);
      }

      // Starting j after i visits each pair once.
      for (size_t i = 0; i < balls.size(); ++i) {
        for (size_t j = i + 1; j < balls.size(); ++j) {
          balls[i].Bounce(balls[j]);
        }
      }

      unsimulated_time -= kTimeStep;
    }

    for (Sphere& ball : balls) {
      ball.UpdateTrail();
    }

    // In the solar system, blue (the first ball) is the sun.
    const bool blue_is_sun = !is_figure_eight;
    light.SetPosition(blue_is_sun ? balls[0].Center() : kFixedLight);

    BeginDrawing();
    ClearBackground(BLACK);
    BeginMode3D(camera);
    // DrawSphere((Vector3){-1.0f, 0.0f, -2.0f}, 1.0f, GREEN);

    light.Begin();
    for (size_t i = blue_is_sun ? 1 : 0; i < balls.size(); ++i) {
      balls[i].Draw();
    }
    light.End();

    // The sun makes its own light, so it's drawn at full color.
    if (blue_is_sun) {
      balls[0].Draw();
    }

    // Trails are drawn outside the light, so they keep their full color.
    for (const Sphere& ball : balls) {
      ball.DrawTrail();
    }

    EndMode3D();
    DrawFPS(10, 10);
    speed_slider.Draw();
    EndDrawing();
  }

  return 0;
}
