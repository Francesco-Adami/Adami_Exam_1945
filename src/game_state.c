#include <string.h>

#include "game_state.h"

#include "bullet.h"
#include "game_config.h"
#include "game_utils.h"
#include "player.h"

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

    aiv_vector_init(&state->bullets, sizeof(Bullet));
    aiv_vector_init(&state->enemies, sizeof(Enemy));
    aiv_vector_init(&state->explosions, sizeof(Explosion));
    aiv_vector_init(&state->powerups, sizeof(PowerUp));

    state->high_score = 0;
    game_state_reset(state);
    state->screen = SCREEN_MENU;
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

    vec_clear(&state->bullets);
    vec_clear(&state->enemies);
    vec_clear(&state->explosions);
    vec_clear(&state->powerups);

    player_reset(&state->player);
    state->score = 0;
    state->wave = 1;
    state->elapsed_time = 0.0f;
    state->scroll_y = 0.0f;
    state->paused = false;
}

void game_state_destroy(GameState *state)
{
    if (!state)
    {
        return;
    }

    aiv_vector_destroy(&state->bullets);
    aiv_vector_destroy(&state->enemies);
    aiv_vector_destroy(&state->explosions);
    aiv_vector_destroy(&state->powerups);

    state->bullets.capacity = 0;
    state->enemies.capacity = 0;
    state->explosions.capacity = 0;
    state->powerups.capacity = 0;
}

void game_state_update(GameState *state, const PlayerInput *input, float dt)
{
    if (!state || !input || dt < 0.0f)
    {
        return;
    }

    switch (state->screen)
    {
    case SCREEN_MENU:
        if (input->confirm)
        {
            activate_menu_button(state);
        }

        if (input->move_y != 0)
        {
            state->menu_timer -= dt;

            if (state->menu_timer <= 0.0f)
            {
                state->main_menu_selected = (state->main_menu_selected + (int)input->move_y + MAIN_MENU_COUNT) % MAIN_MENU_COUNT;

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
        state->scroll_y += SCROLL_SPEED * dt;
        if (state->scroll_y >= (float)SCREEN_HEIGHT)
        {
            state->scroll_y -= (float)SCREEN_HEIGHT;
        }

        player_update(&state->player, input, dt);
        player_try_shoot(&state->player, input, &state->bullets);
        bullets_update(&state->bullets, dt);
        break;

    case SCREEN_GAME_OVER:
        if (input->confirm)
        {
            game_state_reset(state);
            state->screen = SCREEN_PLAYING;
        }
        break;
    }
}
