#include <raylib.h>

#include "camera.h"
#include "sphere.h"

int main()
{
    constexpr int screenWidth = 800;
    constexpr int screenHeight = 600;

    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
    InitWindow(screenWidth, screenHeight, "sphere");
    SetTargetFPS(60);

    SceneCamera camera(
        { 0.0f, 10.0f, 10.0f },  // position
        { 0.0f, 0.0f, 0.0f },    // target
        { 0.0f, 1.0f, 0.0f },    // up
        45.0f,                   // fovy
        CAMERA_PERSPECTIVE       // projection
    );
    Sphere sphere({ 1.0f, 0.0f, 2.0f }, 2.0f, LIME);

    while (!WindowShouldClose())
    {

        BeginDrawing();
            ClearBackground(BLACK);
            BeginMode3D(camera);
                //DrawSphere((Vector3){-1.0f, 0.0f, -2.0f}, 1.0f, GREEN);
                sphere.drawWires(16, 16);
            EndMode3D();
            DrawFPS(10, 10);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
