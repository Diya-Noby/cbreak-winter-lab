#include "raylib.h"

int main(void)
{
    InitWindow(800, 450, "My first window");
    SetTargetFPS(60);
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("Hello Raylib!!!", 230, 200, 50, DARKBLUE);
        DrawLine(0, 0, 800, 450, BLACK);
        EndDrawing();
        }
    CloseWindow();
    return 0;
}