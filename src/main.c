#include <time.h>

#include "raylib.h"
#include "audio.h"
#include "game_config.h"
#include "game_state.h"
#include "input.h"
#include "renderer.h"
#include "sprites.h"

static void set_window_icon_from_atlas(void)
{
    Image atlas_img = LoadImage("assets/1945_atlas.png");
    if (!IsImageValid(atlas_img))
    {
        return;
    }

    Image icon = ImageFromImage(atlas_img, ATLAS_RECTS[PLAYER_SPRITE_0]);
    if (IsImageValid(icon))
    {
        ImageFormat(&icon, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
        SetWindowIcon(icon);
        UnloadImage(icon);
    }

    UnloadImage(atlas_img);
}

int main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, GAME_TITLE);
    set_window_icon_from_atlas();

    SetTargetFPS(TARGET_FPS);

    GameState state;
    Renderer renderer;
    AudioSystem audio;

    game_state_init(&state);
    game_state_set_seed(&state, (unsigned int)time(NULL));
    renderer_init(&renderer);
    audio_init(&audio);

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();
        PlayerInput input = input_poll();

        game_state_update(&state, &input, dt);
        audio_update(&audio, &state);

        BeginDrawing();
        renderer_draw(&renderer, &state);
        EndDrawing();
    }

    audio_destroy(&audio);
    renderer_destroy(&renderer);
    game_state_destroy(&state);
    CloseWindow();
    return 0;
}
