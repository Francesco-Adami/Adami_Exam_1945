#include <time.h>

#include "raylib.h"
#include "game_config.h"
#include "game_state.h"
#include "input.h"
#include "renderer.h"

int main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, GAME_TITLE);
    // TODO
    // SetWindowIcon(icon);
    // UnloadImage(icon);

    
    SetTargetFPS(TARGET_FPS);

    GameState state;
    Renderer renderer;

    game_state_init(&state);
    game_state_set_seed(&state, (unsigned int)time(NULL));
    renderer_init(&renderer);

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();
        PlayerInput input = input_poll();

        game_state_update(&state, &input, dt);

        BeginDrawing();
        renderer_draw(&renderer, &state);
        EndDrawing();
    }

    renderer_destroy(&renderer);
    game_state_destroy(&state);
    CloseWindow();
    return 0;
}
