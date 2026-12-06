#include "renderer.h"

#include "raylib.h"
#include "game_config.h"
#include "sprites.h"
#include "background.h"

#include <stdio.h>

static void draw_main_menu(const Renderer *renderer, int main_menu_selected)
{
    float buttons_x = SCREEN_WIDTH / 2.0f - ATLAS_RECTS[MAIN_MENU_BUTTONS].width / 2.0f;
    float buttons_y = SCREEN_HEIGHT / 2.0f - ATLAS_RECTS[MAIN_MENU_BUTTONS].height / 2.0f;

    int cursor_selector = 18 * main_menu_selected; // 18 è il valore di pixel tra una scritta e l'altra nel menu

    draw_sprite(renderer->atlas, MAIN_MENU_BUTTONS, (Vector2){buttons_x, buttons_y});
    draw_sprite(renderer->atlas, MAIN_MENU_CURSOR, (Vector2){buttons_x - ATLAS_RECTS[MAIN_MENU_CURSOR].width - 4.0f, buttons_y + cursor_selector});
}

static void draw_play_background(const Renderer *renderer, float scroll_y)
{
    int offset_y = (int)scroll_y % 32;

    for (int i = 0; i < SCREEN_WIDTH; i += 32)
    {
        for (int y = offset_y - 32; y < SCREEN_HEIGHT; y += 32)
        {
            draw_sprite(renderer->atlas, BACKGROUND_0, (Vector2){i, y});
        }
    }
}

static void draw_playing(const Renderer *renderer, const GameState *state)
{
    if (state->player.active)
    {
        static const SpriteID PLAYER_ANIM_SPRITES[PLAYER_ANIM_FRAME_COUNT] = {
            PLAYER_SPRITE_0,
            PLAYER_SPRITE_1,
            PLAYER_SPRITE_2
        };

        Vector2 pos = (Vector2){(float)(int)state->player.pos.x,
                                (float)(int)state->player.pos.y};
        int frame = state->player.anim_frame % PLAYER_ANIM_FRAME_COUNT;

        draw_sprite(renderer->atlas, PLAYER_ANIM_SPRITES[frame], pos);
    }

    for (size_t i = 0; i < state->bullets.count; ++i)
    {
        const Bullet *b = (const Bullet *)aiv_vector_at((aiv_vector_t *)&state->bullets, i);
        if (!b->active)
        {
            continue;
        }
        Color color = (b->owner == BULLET_PLAYER) ? RAYWHITE : RED;
        DrawRectangle((int)b->pos.x, (int)b->pos.y, (int)b->w, (int)b->h, color);
    }

    for (size_t i = 0; i < state->enemies.count; ++i)
    {
        const Enemy *e = (const Enemy *)aiv_vector_at((aiv_vector_t *)&state->enemies, i);
        if (!e->active)
        {
            continue;
        }
        DrawRectangle((int)e->pos.x, (int)e->pos.y, (int)e->w, (int)e->h, MAROON);
    }

    for (size_t i = 0; i < state->powerups.count; ++i)
    {
        const PowerUp *p = (const PowerUp *)aiv_vector_at((aiv_vector_t *)&state->powerups, i);
        if (!p->active)
        {
            continue;
        }
        DrawRectangle((int)p->pos.x, (int)p->pos.y, (int)p->w, (int)p->h, LIME);
    }

    DrawText(TextFormat("SCORE: %d", state->score), 12, 10, 18, RAYWHITE);
    DrawText(TextFormat("WAVE: %d", state->wave), 260, 10, 18, RAYWHITE);
    DrawText(TextFormat("LIVES: %d", state->player.lives), SCREEN_WIDTH - 110, 10, 18, RAYWHITE);

    if (state->paused)
    {
        DrawText("PAUSED", SCREEN_WIDTH / 2 - 48, SCREEN_HEIGHT / 2 - 12, 24, RAYWHITE);
    }
}

void renderer_init(Renderer *renderer)
{
    if (!renderer)
    {
        return;
    }

    renderer->initialized = true;

    renderer->atlas = LoadTexture("assets/1945_atlas.png");
}

void renderer_destroy(Renderer *renderer)
{
    if (!renderer)
    {
        return;
    }

    renderer->initialized = false;

    UnloadTexture(renderer->atlas);
}

void renderer_draw(const Renderer *renderer, const GameState *state)
{
    if (!renderer || !renderer->initialized || !state)
    {
        return;
    }

    ClearBackground(BLACK);

    switch (state->screen)
    {
    case SCREEN_MENU:
        draw_main_menu(renderer, state->main_menu_selected);
        break;

    case SCREEN_PLAYING:
        draw_play_background(renderer, state->scroll_y);
        draw_playing(renderer, state);
        break;

    case SCREEN_GAME_OVER:
        DrawText("GAME OVER", SCREEN_WIDTH / 2 - 110, 170, 36, RED);
        DrawText(TextFormat("SCORE: %d  HIGH: %d", state->score, state->high_score), 190, 230, 20, RAYWHITE);
        DrawText("PRESS ENTER OR SPACE TO RESTART", 130, 280, 20, RAYWHITE);
        break;
    }
}
