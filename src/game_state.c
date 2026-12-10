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

#include <stdio.h>

void activate_menu_button(GameState *state)
{
    switch (state->main_menu_selected)
    {
    case MENU_PLAY:
        game_state_reset(state);
        state->screen = SCREEN_PLAYING;
        break;
    case MENU_OPTIONS:
        printf("STILL WIP 1");
        break;
    case MENU_CREDITS:
        printf("STILL WIP 2");
        break;
    case MENU_SCORING:
        printf("STILL WIP 3");
        break;
    case MENU_QUIT:
        printf("STILL WIP 4");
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

    memset(state, 0, sizeof(*state));

    pool_init(&state->bullets, sizeof(Bullet), BULLET_POOL_CAPACITY);
    pool_init(&state->enemies, sizeof(Enemy), ENEMY_POOL_CAPACITY);
    pool_init(&state->explosions, sizeof(Explosion), EXPLOSION_POOL_CAPACITY);
    pool_init(&state->powerups, sizeof(PowerUp), POWERUP_POOL_CAPACITY);
    pool_init(&state->islands, sizeof(Island), ISLAND_POOL_CAPACITY);

    state->rng_state = 0x1945u;
    state->high_score = 0;
    game_state_reset(state);
    state->screen = SCREEN_MENU;
}

void game_state_set_seed(GameState *state, unsigned int seed)
{
    if (!state)
    {
        return;
    }

    state->rng_state = (seed != 0u) ? seed : 0x1945u;
    background_reset(&state->islands, &state->island_spawn_timer, &state->scroll_y, &state->rng_state);
    enemies_reset(&state->enemies, &state->enemy_spawn_timer, &state->rng_state);
}

void game_state_reset(GameState *state)
{
    if (!state)
    {
        return;
    }

    if (state->score > state->high_score)
    {
        state->high_score = state->score;
    }

    pool_reset(&state->bullets);
    enemies_reset(&state->enemies, &state->enemy_spawn_timer, &state->rng_state);
    pool_reset(&state->explosions);
    pool_reset(&state->powerups);
    background_reset(&state->islands, &state->island_spawn_timer, &state->scroll_y, &state->rng_state);

    player_reset(&state->player);
    state->score = 0;
    state->wave = 1;
    state->elapsed_time = 0.0f;
    state->audio_events = AUDIO_EVENT_NONE;
    state->paused = false;
}

void game_state_destroy(GameState *state)
{
    if (!state)
    {
        return;
    }

    pool_destroy(&state->bullets);
    pool_destroy(&state->enemies);
    pool_destroy(&state->explosions);
    pool_destroy(&state->powerups);
    pool_destroy(&state->islands);
}

void game_state_update(GameState *state, const PlayerInput *input, float dt)
{
    if (!state || !input || dt < 0.0f)
    {
        return;
    }

    state->audio_events = AUDIO_EVENT_NONE;

    switch (state->screen)
    {
    case SCREEN_MENU:
        if (input->confirm)
        {
            activate_menu_button(state);
            state->audio_events |= AUDIO_EVENT_UI_CONFIRM;
        }

        if (input->move_y != 0)
        {
            state->menu_timer -= dt;

            if (state->menu_timer <= 0.0f)
            {
                state->main_menu_selected = (state->main_menu_selected + (int)input->move_y + MAIN_MENU_COUNT) % MAIN_MENU_COUNT;
                state->audio_events |= AUDIO_EVENT_UI_SELECT;

                printf("index: %d\n", state->main_menu_selected);
                state->menu_timer = 0.5f; // un'azione al secondo
            }
        }
        else
        {
            state->menu_timer = 0.0f;
        }

        break;

    case SCREEN_PLAYING:
        if (input->pause)
        {
            state->paused = !state->paused;
        }
        if (state->paused)
        {
            break;
        }

        state->elapsed_time += dt;
        background_update(&state->islands,
                          &state->island_spawn_timer,
                          &state->scroll_y,
                          &state->rng_state,
                          dt);

        player_update(&state->player, input, dt);
        if (player_try_shoot(&state->player, input, &state->bullets))
        {
            state->audio_events |= AUDIO_EVENT_PLAYER_SHOOT;
        }
        enemies_update(&state->enemies,
                       &state->bullets,
                       &state->player,
                       state->wave,
                       &state->enemy_spawn_timer,
                       &state->rng_state,
                       dt);
        bullets_update(&state->bullets, dt);
        explosions_update(&state->explosions, dt);
        collisions_update(state);
        break;

    case SCREEN_GAME_OVER:
        if (input->confirm)
        {
            game_state_reset(state);
            state->audio_events |= AUDIO_EVENT_UI_CONFIRM;
            state->screen = SCREEN_PLAYING;
        }
        break;
    }
}
