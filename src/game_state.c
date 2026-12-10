#include <stdio.h>
#include <string.h>

#include "game_state.h"

#include "background.h"
#include "bullet.h"
#include "collision.h"
#include "enemy.h"
#include "explosion.h"
#include "game_config.h"
#include "game_utils.h"
#include "player.h"
#include "pool.h"

static void activate_menu_button(GameState *state)
{
    // Esegue l'azione corrispondente alla voce di menu selezionata
    switch (state->main_menu_selected)
    {
    case MENU_PLAY:
        game_state_reset(state); // Prepara una nuova partita
        state->screen = SCREEN_PLAYING;
        break;
    case MENU_OPTIONS:
        printf("STILL WIP 1"); // Voce opzioni ancora da implementare
        state->screen = SCREEN_WIP;
        break;
    case MENU_CREDITS:
        printf("STILL WIP 2"); // Voce crediti ancora da implementare
        state->screen = SCREEN_WIP;
        break;
    case MENU_SCORING:
        printf("STILL WIP 3"); // Voce classifica ancora da implementare
        state->screen = SCREEN_WIP;
        break;
    case MENU_QUIT:
        printf("STILL WIP 4"); // Voce uscita ancora da implementare
        state->screen = SCREEN_WIP;
        break;

    default:
        break;
    }
}

void game_state_init(GameState *state)
{
    if (!state)
    {
        return;
    }

    memset(state, 0, sizeof(*state)); // Azzera completamente lo stato

    // Pre-alloca tutti i pool delle entità di gioco
    pool_init(&state->bullets, sizeof(Bullet), BULLET_POOL_CAPACITY);
    pool_init(&state->enemies, sizeof(Enemy), ENEMY_POOL_CAPACITY);
    pool_init(&state->explosions, sizeof(Explosion), EXPLOSION_POOL_CAPACITY);
    pool_init(&state->islands, sizeof(Island), ISLAND_POOL_CAPACITY);

    state->rng_state = 0x1945u;  // Seed predefinito per test deterministici
    state->high_score = 0;       // Inizializza il record
    game_state_reset(state);     // Imposta i valori di partenza
    state->screen = SCREEN_MENU; // Parte dalla schermata del menu
}

void game_state_set_seed(GameState *state, unsigned int seed)
{
    if (!state)
    {
        return;
    }

    state->rng_state = (seed != 0u) ? seed : 0x1945u; // Xorshift richiede un seed diverso da zero
    background_reset(&state->islands, &state->island_spawn_timer, &state->scroll_y, &state->rng_state);
    enemies_reset(&state->enemies, &state->enemy_spawn_timer, &state->rng_state);
}

void game_state_reset(GameState *state)
{
    if (!state)
    {
        return;
    }

    // Conserva il punteggio massimo prima di azzerare la partita
    if (state->score > state->high_score)
    {
        state->high_score = state->score;
    }

    // Svuota tutti i pool senza liberare i buffer allocati
    pool_reset(&state->bullets);
    enemies_reset(&state->enemies, &state->enemy_spawn_timer, &state->rng_state);
    pool_reset(&state->explosions);
    background_reset(&state->islands, &state->island_spawn_timer, &state->scroll_y, &state->rng_state);

    player_reset(&state->player);           // Ripristina posizione, vite e HP del player
    state->score = 0;                       // Azzera il punteggio corrente
    state->wave = 1;                        // Riparte dalla prima ondata
    state->elapsed_time = 0.0f;             // Azzera il cronometro
    state->audio_events = AUDIO_EVENT_NONE; // Pulisce gli eventi audio
    state->paused = false;                  // Disattiva eventuale pausa
}

void game_state_destroy(GameState *state)
{
    if (!state)
    {
        return;
    }

    // Libera la memoria di tutti i pool allocati
    pool_destroy(&state->bullets);
    pool_destroy(&state->enemies);
    pool_destroy(&state->explosions);
    pool_destroy(&state->islands);
}

void game_state_update(GameState *state, const PlayerInput *input, float dt)
{
    if (!state || !input || dt < 0.0f)
    {
        return;
    }

    state->audio_events = AUDIO_EVENT_NONE; // Azzera gli eventi audio all'inizio del frame

    switch (state->screen)
    {
    case SCREEN_MENU:
        if (input->confirm)
        {
            activate_menu_button(state);
            state->audio_events |= AUDIO_EVENT_UI_CONFIRM; // Suono conferma voce menu
        }

        if (input->move_y != 0)
        {
            state->menu_timer -= dt; // Attende prima di ripetere lo spostamento

            if (state->menu_timer <= 0.0f)
            {
                // Sposta la selezione con wrap circolare
                state->main_menu_selected = (state->main_menu_selected + (int)input->move_y + MAIN_MENU_COUNT) % MAIN_MENU_COUNT;
                state->audio_events |= AUDIO_EVENT_UI_SELECT; // Suono cambio selezione

                printf("index: %d\n", state->main_menu_selected);
                state->menu_timer = 0.5f; // Intervallo tra due spostamenti continui
            }
        }
        else
        {
            state->menu_timer = 0.0f; // Rende immediata la prossima pressione
        }

        break;

    case SCREEN_PLAYING:
        if (input->pause)
        {
            state->paused = !state->paused; // Alterna lo stato di pausa
        }
        if (state->paused)
        {
            break; // Congela la simulazione in pausa
        }

        state->elapsed_time += dt; // Aggiorna il tempo di gioco
        background_update(&state->islands,
                          &state->island_spawn_timer,
                          &state->scroll_y,
                          &state->rng_state,
                          dt);

        player_update(&state->player, input, dt); // Muove e anima il player
        if (player_try_shoot(&state->player, input, &state->bullets))
        {
            state->audio_events |= AUDIO_EVENT_PLAYER_SHOOT; // Suono sparo player
        }
        enemies_update(&state->enemies,
                       &state->bullets,
                       &state->player,
                       state->wave,
                       &state->enemy_spawn_timer,
                       &state->rng_state,
                       dt);
        bullets_update(&state->bullets, dt);       // Muove e rilascia i proiettili
        explosions_update(&state->explosions, dt); // Avanza le esplosioni attive
        collisions_update(state);                  // Risolve le collisioni del frame
        break;

    case SCREEN_GAME_OVER:
        if (input->confirm)
        {
            game_state_reset(state);                       // Riparte da una nuova partita
            state->audio_events |= AUDIO_EVENT_UI_CONFIRM; // Suono conferma riavvio
            state->screen = SCREEN_PLAYING;
        }
        break;

    case SCREEN_WIP:
        if (input->confirm || input->shoot)
        {
            state->screen = SCREEN_MENU;
        }
        break;
    }
}
