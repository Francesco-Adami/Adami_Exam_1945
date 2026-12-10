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
    Image atlas_img = LoadImage("assets/1945_atlas.png"); // Carica l'atlas in RAM per ritagliare l'icona
    if (!IsImageValid(atlas_img))
    {
        return;
    }

    Image icon = ImageFromImage(atlas_img, ATLAS_RECTS[PLAYER_SPRITE_0]); // Ritaglia lo sprite del player
    if (IsImageValid(icon))
    {
        ImageFormat(&icon, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8); // Converte in RGBA 32bit richiesto da Raylib
        SetWindowIcon(icon);                                   // Applica l'icona alla finestra
        UnloadImage(icon);                                     // Libera l'immagine dell'icona
    }

    UnloadImage(atlas_img); // Libera l'immagine temporanea dell'atlas
}

int main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, GAME_TITLE);
    set_window_icon_from_atlas();                        // Imposta l'icona finestra dall'atlas

    SetTargetFPS(TARGET_FPS); // Blocca il frame rate a 60 FPS

    GameState state;
    Renderer renderer;
    AudioSystem audio;

    // Inizializza stato, PRNG, renderer e audio
    game_state_init(&state);
    game_state_set_seed(&state, (unsigned int)time(NULL));
    renderer_init(&renderer);
    audio_init(&audio);

    // Ciclo principale di gioco
    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();        // Tempo trascorso dall'ultimo frame
        PlayerInput input = input_poll(); // Campiona l'input da tastiera

        game_state_update(&state, &input, dt); // Aggiorna la logica di gioco
        audio_update(&audio, &state);          // Aggiorna musica e riproduce gli FX

        BeginDrawing();
        renderer_draw(&renderer, &state); // Disegna il frame corrente
        EndDrawing();
    }

    // Rilascia tutte le risorse in ordine inverso
    audio_destroy(&audio);
    renderer_destroy(&renderer);
    game_state_destroy(&state);
    CloseWindow();
    return 0;
}
