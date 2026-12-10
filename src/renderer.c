#include "renderer.h"

#include "raylib.h"
#include "game_config.h"
#include "sprites.h"
#include "background.h"

#include <stdio.h>
#include <string.h>

static void draw_main_menu(const Renderer *renderer, int main_menu_selected)
{
    // 1945 splash image
    float splash_image_x = SCREEN_WIDTH / 2.0f - ATLAS_RECTS[SPLASH_IMAGE_1945].width / 2.0f;
    float splash_image_y = 40.0f;
    draw_sprite(renderer->atlas, SPLASH_IMAGE_1945, (Vector2){splash_image_x, splash_image_y});

    // menu buttons
    float buttons_x = SCREEN_WIDTH / 2.0f - ATLAS_RECTS[MAIN_MENU_BUTTONS].width / 2.0f;
    float buttons_y = SCREEN_HEIGHT / 2.0f - ATLAS_RECTS[MAIN_MENU_BUTTONS].height / 2.0f + splash_image_y;

    int cursor_selector = 18 * main_menu_selected; // 18 è il valore di pixel tra una scritta e l'altra nel menu

    draw_sprite(renderer->atlas, MAIN_MENU_BUTTONS, (Vector2){buttons_x, buttons_y});
    draw_sprite(renderer->atlas, MAIN_MENU_CURSOR, (Vector2){buttons_x - ATLAS_RECTS[MAIN_MENU_CURSOR].width - 4.0f, buttons_y + cursor_selector});
}

static void draw_play_background(const Renderer *renderer, const GameState *state)
{
    int offset_y = (int)state->scroll_y % 32;

    for (int i = 0; i < SCREEN_WIDTH; i += 32)
    {
        for (int y = offset_y - 32; y < SCREEN_HEIGHT - (int)HUD_HEIGHT; y += 32)
        {
            draw_sprite(renderer->atlas, BACKGROUND, (Vector2){(float)i, (float)y});
        }
    }

    static const SpriteID ISLAND_SPRITES[ISLAND_VARIANT_COUNT] = {
        ISLAND_0,
        ISLAND_1,
        ISLAND_2};

    for (size_t i = 0; i < state->islands.count; ++i)
    {
        const Island *island = (const Island *)aiv_vector_at((aiv_vector_t *)&state->islands, i);
        if (!island->active)
        {
            continue;
        }

        int variant = island->variant % ISLAND_VARIANT_COUNT;
        if (variant < 0)
        {
            variant += ISLAND_VARIANT_COUNT;
        }

        Vector2 pos = (Vector2){(float)(int)island->pos.x, (float)(int)island->pos.y};
        draw_sprite(renderer->atlas, ISLAND_SPRITES[variant], pos);
    }
}

static void draw_player_hud(const Renderer *renderer, const GameState *state)
{
    float y = (float)SCREEN_HEIGHT - HUD_HEIGHT;

    // Sfondo grigio scuro a tutta larghezza
    DrawRectangle(0, (int)y, SCREEN_WIDTH, (int)HUD_HEIGHT, DARKGRAY);

    // bordo chiaro sottile attorno al pannello
    DrawRectangleLines(0, (int)y, SCREEN_WIDTH, (int)HUD_HEIGHT, GRAY);

    // PLAYER ICON
    float right_margin = 15.0f;
    float sprite_pos_x = (float)SCREEN_WIDTH - ATLAS_RECTS[PLANE_HUD_ICON].width - right_margin;
    float sprite_pos_y = y + (HUD_HEIGHT - ATLAS_RECTS[PLANE_HUD_ICON].height) / 2.0f;
    draw_sprite(renderer->atlas, PLANE_HUD_ICON, (Vector2){sprite_pos_x, sprite_pos_y});

    // LIVES
    float left_margin = 5.0f;
    float icons_padding = 2.0f;
    sprite_pos_y = y + 4.0f;
    for (int i = 0; i < state->player.lives; ++i)
    {
        sprite_pos_x = ATLAS_RECTS[PLAYER_LIFE_ICON].width + left_margin + (icons_padding + ATLAS_RECTS[PLAYER_LIFE_ICON].width) * (float)i;
        draw_sprite(renderer->atlas, PLAYER_LIFE_ICON, (Vector2){sprite_pos_x, sprite_pos_y});
    }

    // BAR
    sprite_pos_x = 24.0f;
    sprite_pos_y = y + 40.0f;
    draw_sprite(renderer->atlas, PLAYER_LIFE_BAR, (Vector2){sprite_pos_x, sprite_pos_y});

    sprite_pos_x += 2.0f; // offset X per stare dentro la health bar
    sprite_pos_y += 2.0f; // offset Y per stare dentro la health bar

    for (int i = 0; i < state->player.hp && i < PLAYER_MAX_HP; ++i)
    {
        float new_sprite_pos_x = sprite_pos_x + ATLAS_RECTS[LIFE_BAR_FULL].width * (float)i;
        draw_sprite_tinted(renderer->atlas, LIFE_BAR_FULL, (Vector2){new_sprite_pos_x, sprite_pos_y}, BLUE);
    }

    // SCORE
    sprite_pos_x = 180.0f;
    sprite_pos_y = y + 4.0f;
    draw_sprite(renderer->atlas, SCORE_TEXT, (Vector2){sprite_pos_x, sprite_pos_y});

    sprite_pos_x = 220.0f;
    sprite_pos_y = y + ATLAS_RECTS[SCORE_TEXT].height + 10.0f;
    DrawText(TextFormat("%d", state->score), (int)sprite_pos_x, (int)sprite_pos_y, 18, YELLOW);
}

static void draw_enemy(const Renderer *renderer, const Enemy *enemy)
{
    Vector2 pos = (Vector2){(float)(int)enemy->pos.x, (float)(int)enemy->pos.y};

    switch (enemy->type)
    {
    case ENEMY_FIGHTER:
        draw_sprite(renderer->atlas, SPRITE_PLANE_YELLOW_DOWN, pos);
        break;

    case ENEMY_ZIGZAG:
        draw_sprite_tinted(renderer->atlas, SPRITE_PLANE_YELLOW_DOWN, pos, ORANGE);
        break;

    case ENEMY_BOMBER:
        draw_sprite(renderer->atlas, SPRITE_BOMBER_BIG, pos);
        break;

    case ENEMY_BOSS:
    default:
        draw_sprite_tinted(renderer->atlas, SPRITE_BOMBER_BIG, pos, RED);
        break;
    }
}

static void draw_playing(const Renderer *renderer, const GameState *state)
{
    for (size_t i = 0; i < state->powerups.count; ++i)
    {
        const PowerUp *p = (const PowerUp *)aiv_vector_at((aiv_vector_t *)&state->powerups, i);
        if (!p->active)
        {
            continue;
        }
        DrawRectangle((int)p->pos.x, (int)p->pos.y, (int)p->w, (int)p->h, LIME);
    }

    for (size_t i = 0; i < state->enemies.count; ++i)
    {
        const Enemy *e = (const Enemy *)aiv_vector_at((aiv_vector_t *)&state->enemies, i);
        if (!e->active)
        {
            continue;
        }
        draw_enemy(renderer, e);
    }

    if (state->player.active)
    {
        bool visible = true;
        if (state->player.invuln_timer > 0.0f)
        {
            int blink_phase = (int)(state->player.invuln_timer / PLAYER_BLINK_INTERVAL);
            visible = (blink_phase % 2) == 0;
        }

        if (visible)
        {
            static const SpriteID PLAYER_ANIM_SPRITES[PLAYER_ANIM_FRAME_COUNT] = {
                PLAYER_SPRITE_0,
                PLAYER_SPRITE_1,
                PLAYER_SPRITE_2};

            Vector2 pos = (Vector2){(float)(int)state->player.pos.x,
                                    (float)(int)state->player.pos.y};
            int frame = state->player.anim_frame % PLAYER_ANIM_FRAME_COUNT;

            draw_sprite(renderer->atlas, PLAYER_ANIM_SPRITES[frame], pos);
        }
    }

    for (size_t i = 0; i < state->bullets.count; ++i)
    {
        const Bullet *b = (const Bullet *)aiv_vector_at((aiv_vector_t *)&state->bullets, i);
        if (!b->active)
        {
            continue;
        }
        SpriteID sprite = (b->owner == BULLET_PLAYER) ? PLAYER_BULLET_SPRITE : ENEMY_BULLET_SPRITE;
        Vector2 pos = (Vector2){(float)(int)b->pos.x, (float)(int)b->pos.y};
        draw_sprite(renderer->atlas, sprite, pos);
    }

    static const SpriteID EXPLOSION_SPRITES[EXPLOSION_FRAME_COUNT] = {
        EXPLOSION_0,
        EXPLOSION_1,
        EXPLOSION_2,
        EXPLOSION_3,
        EXPLOSION_4,
        EXPLOSION_5};

    for (size_t i = 0; i < state->explosions.count; ++i)
    {
        const Explosion *exp = (const Explosion *)aiv_vector_at((aiv_vector_t *)&state->explosions, i);
        if (!exp->active)
        {
            continue;
        }

        int frame = exp->frame;
        if (frame < 0)
        {
            frame = 0;
        }
        else if (frame >= EXPLOSION_FRAME_COUNT)
        {
            frame = EXPLOSION_FRAME_COUNT - 1;
        }

        Vector2 pos = (Vector2){(float)(int)exp->pos.x, (float)(int)exp->pos.y};
        draw_sprite(renderer->atlas, EXPLOSION_SPRITES[frame], pos);
    }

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

    memset(renderer, 0, sizeof(*renderer));
    renderer->atlas = LoadTexture("assets/1945_atlas.png");
    renderer->initialized = IsTextureValid(renderer->atlas);
}

void renderer_destroy(Renderer *renderer)
{
    if (!renderer)
    {
        return;
    }

    if (IsTextureValid(renderer->atlas))
    {
        UnloadTexture(renderer->atlas);
    }

    memset(renderer, 0, sizeof(*renderer));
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
        draw_play_background(renderer, state);
        draw_playing(renderer, state);
        draw_player_hud(renderer, state);
        break;

    case SCREEN_GAME_OVER:
        DrawText("GAME OVER", SCREEN_WIDTH / 2 - 110, 170, 36, RED);
        DrawText(TextFormat("SCORE: %d  HIGH: %d", state->score, state->high_score), 190, 230, 20, RAYWHITE);
        DrawText("PRESS ENTER OR SPACE TO RESTART", 130, 280, 20, RAYWHITE);
        break;
    }
}
