#include <raylib.h>

int main()
{
    constexpr int screenWidth = 800;
    constexpr int screenHeight = 600;

    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
    InitWindow(screenWidth, screenHeight, "sphere");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(BLACK);
        DrawText("Hello, raylib!", 20, 20, 20, RAYWHITE);
        DrawFPS(GetScreenWidth() - 90, 10);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
