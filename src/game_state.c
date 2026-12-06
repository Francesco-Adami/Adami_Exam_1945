#include <string.h>

#include "game_state.h"

#include "game_config.h"
#include "game_utils.h"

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

static void player_reset_defaults(Player *player)
{
    player->w = PLAYER_WIDTH;
    player->h = PLAYER_HEIGHT;
    player->pos.x = (SCREEN_WIDTH - player->w) * 0.5f;
    player->pos.y = SCREEN_HEIGHT - player->h - 32.0f;
    player->speed = PLAYER_SPEED;
    player->max_hp = PLAYER_MAX_HP;
    player->hp = PLAYER_MAX_HP;
    player->lives = PLAYER_START_LIVES;
    player->fire_cooldown = 0.0f;
    player->invuln_timer = 0.0f;
    player->weapon_level = 1;
    player->anim_frame = 0;
    player->anim_timer = 0.0f;
    player->active = true;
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

    player_reset_defaults(&state->player);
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

        if (state->player.active)
        {
            state->player.anim_timer += dt;
            while (state->player.anim_timer >= PLAYER_ANIM_FRAME_DURATION)
            {
                state->player.anim_timer -= PLAYER_ANIM_FRAME_DURATION;
                state->player.anim_frame = (state->player.anim_frame + 1) % PLAYER_ANIM_FRAME_COUNT;
            }
        }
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
