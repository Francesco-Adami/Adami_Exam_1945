#include "raylib.h"
#include "game_config.h"

int main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, GAME_TITLE);
    SetTargetFPS(TARGET_FPS);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground((Color){0, 82, 172, 255});
        DrawText("1945 - Project Setup Ready", 170, 225, 20, RAYWHITE);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
