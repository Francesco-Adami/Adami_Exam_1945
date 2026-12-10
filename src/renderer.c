#include "renderer.h"

#include "raylib.h"
#include "game_config.h"
#include "sprites.h"
#include "background.h"

#include <stdio.h>
#include <string.h>

static void draw_main_menu(const Renderer *renderer, int main_menu_selected)
{
    // splash image
    float splash_image_x = SCREEN_WIDTH / 2.0f - ATLAS_RECTS[SPLASH_IMAGE].width / 2.0f;
    float splash_image_y = 40.0f;
    draw_sprite(renderer->atlas, SPLASH_IMAGE, (Vector2){splash_image_x, splash_image_y});

    // Centra il blocco delle voci di menu sullo schermo
    float buttons_x = SCREEN_WIDTH / 2.0f - ATLAS_RECTS[MAIN_MENU_BUTTONS].width / 2.0f;
    float buttons_y = SCREEN_HEIGHT / 2.0f - ATLAS_RECTS[MAIN_MENU_BUTTONS].height / 2.0f + splash_image_y;

    int cursor_selector = 18 * main_menu_selected; // 18 è il valore di pixel tra una scritta e l'altra nel menu

    draw_sprite(renderer->atlas, MAIN_MENU_BUTTONS, (Vector2){buttons_x, buttons_y});
    draw_sprite(renderer->atlas, MAIN_MENU_CURSOR, (Vector2){buttons_x - ATLAS_RECTS[MAIN_MENU_CURSOR].width - 4.0f, buttons_y + cursor_selector});
}

static void draw_play_background(const Renderer *renderer, const GameState *state)
{
    int offset_y = (int)state->scroll_y % 32; // Offset verticale allineato alla tile 32x32

    // Riempie l'area giocabile con le tile del mare
    for (int i = 0; i < SCREEN_WIDTH; i += 32)
    {
        for (int y = offset_y - 32; y < SCREEN_HEIGHT - (int)HUD_HEIGHT; y += 32)
        {
            draw_sprite(renderer->atlas, BACKGROUND_0, (Vector2){(float)i, (float)y});
        }
    }

    // Mappa l'indice variante agli sprite delle isole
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

        // Normalizza l'indice variante nell'intervallo valido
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
    float y = (float)SCREEN_HEIGHT - HUD_HEIGHT; // Coordinata superiore del pannello HUD

    // Sfondo grigio scuro a tutta larghezza
    DrawRectangle(0, (int)y, SCREEN_WIDTH, (int)HUD_HEIGHT, DARKGRAY);

    // Bordo chiaro sottile attorno al pannello
    DrawRectangleLines(0, (int)y, SCREEN_WIDTH, (int)HUD_HEIGHT, GRAY);

    // Icona aereo a destra dell'HUD
    float right_margin = 15.0f;
    float sprite_pos_x = (float)SCREEN_WIDTH - ATLAS_RECTS[PLANE_HUD_ICON].width - right_margin;
    float sprite_pos_y = y + (HUD_HEIGHT - ATLAS_RECTS[PLANE_HUD_ICON].height) / 2.0f;
    draw_sprite(renderer->atlas, PLANE_HUD_ICON, (Vector2){sprite_pos_x, sprite_pos_y});

    // Icone delle vite residue
    float left_margin = 5.0f;
    float icons_padding = 2.0f;
    sprite_pos_y = y + 4.0f;
    for (int i = 0; i < state->player.lives; ++i)
    {
        sprite_pos_x = ATLAS_RECTS[PLAYER_LIFE_ICON].width + left_margin + (icons_padding + ATLAS_RECTS[PLAYER_LIFE_ICON].width) * (float)i;
        draw_sprite(renderer->atlas, PLAYER_LIFE_ICON, (Vector2){sprite_pos_x, sprite_pos_y});
    }

    // Cornice barra energia del player
    sprite_pos_x = 24.0f;
    sprite_pos_y = y + 40.0f;
    draw_sprite(renderer->atlas, PLAYER_LIFE_BAR, (Vector2){sprite_pos_x, sprite_pos_y});

    sprite_pos_x += 2.0f; // Offset X per stare dentro la barra energia
    sprite_pos_y += 2.0f; // Offset Y per stare dentro la barra energia

    // Disegna una tacca per ogni HP residuo (max 18)
    for (int i = 0; i < state->player.hp && i < PLAYER_MAX_HP; ++i)
    {
        float new_sprite_pos_x = sprite_pos_x + ATLAS_RECTS[LIFE_BAR_FULL].width * (float)i;
        draw_sprite_tinted(renderer->atlas, LIFE_BAR_FULL, (Vector2){new_sprite_pos_x, sprite_pos_y}, BLUE);
    }

    // Etichetta e valore numerico del punteggio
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

    // Seleziona lo sprite dell'atlas in base al tipo nemico
    switch (enemy->type)
    {
    case ENEMY_FIGHTER:
        draw_sprite(renderer->atlas, SPRITE_PLANE_YELLOW_DOWN, pos);
        break;

    case ENEMY_ZIGZAG:
        draw_sprite_tinted(renderer->atlas, SPRITE_PLANE_YELLOW_DOWN, pos, ORANGE);
        break;

    case ENEMY_BOMBER:
    default:
        draw_sprite(renderer->atlas, SPRITE_BOMBER_BIG, pos);
        break;
    }
}

static void draw_playing(const Renderer *renderer, const GameState *state)
{
    // Disegna tutti i nemici attivi
    for (size_t i = 0; i < state->enemies.count; ++i)
    {
        const Enemy *e = (const Enemy *)aiv_vector_at((aiv_vector_t *)&state->enemies, i);
        if (!e->active)
        {
            continue;
        }
        draw_enemy(renderer, e);
    }

    // Disegna il player con effetto blink durante l'invulnerabilità
    if (state->player.active)
    {
        bool visible = true;
        if (state->player.invuln_timer > 0.0f)
        {
            int blink_phase = (int)(state->player.invuln_timer / PLAYER_BLINK_INTERVAL);
            visible = (blink_phase % 2) == 0; // Alterna visibilità a intervalli regolari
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

    // Disegna tutti i proiettili attivi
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

    // Disegna le esplosioni animate sopra aerei e proiettili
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

        // Limita l'indice frame entro l'intervallo valido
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
        // Sovraimpressione pausa
        DrawText("PAUSED", SCREEN_WIDTH / 2 - 48, SCREEN_HEIGHT / 2 - 12, 24, RAYWHITE);
    }
}

void renderer_init(Renderer *renderer)
{
    if (!renderer)
    {
        return;
    }

    memset(renderer, 0, sizeof(*renderer));                  // Azzera i campi del renderer
    renderer->atlas = LoadTexture("assets/1945_atlas.png");  // Carica la texture atlas in VRAM
    renderer->initialized = IsTextureValid(renderer->atlas); // Conferma il caricamento riuscito
}

void renderer_destroy(Renderer *renderer)
{
    if (!renderer)
    {
        return;
    }

    if (IsTextureValid(renderer->atlas))
    {
        UnloadTexture(renderer->atlas); // Libera la texture atlas dalla VRAM
    }

    memset(renderer, 0, sizeof(*renderer)); // Azzera stato per rendere sicuro il doppio destroy
}

void renderer_draw(const Renderer *renderer, const GameState *state)
{
    if (!renderer || !renderer->initialized || !state)
    {
        return;
    }

    ClearBackground(BLACK); // Pulisce il framebuffer prima del disegno

    // Seleziona la routine di disegno in base alla schermata
    switch (state->screen)
    {
    case SCREEN_MENU:
        draw_main_menu(renderer, state->main_menu_selected);
        break;

    case SCREEN_PLAYING:
        draw_play_background(renderer, state); // Sfondo mare e isole
        draw_playing(renderer, state);         // Entità di gioco ed esplosioni
        draw_player_hud(renderer, state);      // Pannello HUD in primo piano
        break;

    case SCREEN_GAME_OVER:
        DrawText("GAME OVER", SCREEN_WIDTH / 2 - 110, 170, 36, RED);
        DrawText(TextFormat("SCORE: %d  HIGH: %d", state->score, state->high_score), 190, 230, 20, RAYWHITE);
        DrawText("PRESS ENTER OR SPACE TO RESTART", 130, 280, 20, RAYWHITE);
        break;

    case SCREEN_WIP:
        DrawText("THIS PAGE IS CURRENTLY UNAVAILABLE", SCREEN_WIDTH / 2 - 220, 170, 20, RED);
        DrawText("PRESS ENTER OR SPACE TO GO BACK TO MAIN MENU", 130, 280, 14, RAYWHITE);
        break;
    }
}
