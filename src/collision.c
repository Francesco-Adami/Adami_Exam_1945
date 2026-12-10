#include "collision.h"

#include <stddef.h>

#include "explosion.h"
#include "game_config.h"
#include "game_utils.h"
#include "player.h"
#include "pool.h"

static Rect make_rect(Vector2 pos, float w, float h)
{
    return (Rect){pos.x, pos.y, w, h}; // Costruisce un rettangolo AABB
}

static Vector2 rect_center(Vector2 pos, float w, float h)
{
    return (Vector2){pos.x + w * 0.5f, pos.y + h * 0.5f}; // Restituisce il centro del rettangolo
}

static void add_score(GameState *state, int points)
{
    state->score += points; // Aggiunge i punti ottenuti
    if (state->score > state->high_score)
    {
        state->high_score = state->score; // Aggiorna il record massimo
    }
}

static void resolve_bullet_vs_bullet(GameState *state)
{
    for (size_t i = 0; i < state->bullets.count; ++i)
    {
        Bullet *pb = (Bullet *)aiv_vector_at(&state->bullets, i);
        if (!pb->active || pb->owner != BULLET_PLAYER)
        {
            continue;
        }

        Rect pb_rect = make_rect(pb->pos, pb->w, pb->h);

        for (size_t j = 0; j < state->bullets.count; ++j)
        {
            Bullet *eb = (Bullet *)aiv_vector_at(&state->bullets, j);
            if (!eb->active || eb->owner != BULLET_ENEMY)
            {
                continue;
            }

            Rect eb_rect = make_rect(eb->pos, eb->w, eb->h);
            if (rect_overlaps(pb_rect, eb_rect))
            {
                // Calcola il punto medio dell'impatto tra i proiettili
                Vector2 pb_center = rect_center(pb->pos, pb->w, pb->h);
                Vector2 eb_center = rect_center(eb->pos, eb->w, eb->h);
                Vector2 impact = {(pb_center.x + eb_center.x) * 0.5f,
                                  (pb_center.y + eb_center.y) * 0.5f};

                explosion_spawn(&state->explosions, impact); // Genera esplosione sull'impatto
                state->audio_events |= AUDIO_EVENT_EXPLOSION; // Attiva suono esplosione
                POOL_RELEASE(pb, Bullet); // Distrugge il proiettile del player
                POOL_RELEASE(eb, Bullet); // Distrugge il proiettile nemico
                break;
            }
        }
    }
}

static void resolve_player_bullets_vs_enemies(GameState *state)
{
    for (size_t i = 0; i < state->bullets.count; ++i)
    {
        Bullet *b = (Bullet *)aiv_vector_at(&state->bullets, i);
        if (!b->active || b->owner != BULLET_PLAYER)
        {
            continue;
        }

        Rect b_rect = make_rect(b->pos, b->w, b->h);

        for (size_t j = 0; j < state->enemies.count; ++j)
        {
            Enemy *e = (Enemy *)aiv_vector_at(&state->enemies, j);
            if (!e->active)
            {
                continue;
            }

            Rect e_rect = make_rect(e->pos, e->w, e->h);
            if (rect_overlaps(b_rect, e_rect))
            {
                POOL_RELEASE(b, Bullet); // Consuma il proiettile all'impatto
                e->hp -= b->damage;      // Sottrae gli HP al nemico

                if (e->hp <= 0)
                {
                    explosion_spawn(&state->explosions, rect_center(e->pos, e->w, e->h)); // Esplosione sul nemico distrutto
                    state->audio_events |= AUDIO_EVENT_EXPLOSION; // Attiva suono esplosione
                    add_score(state, e->score_value);             // Assegna il punteggio
                    POOL_RELEASE(e, Enemy);                       // Rilascia il nemico nel pool
                }
                break; // Un proiettile colpisce un solo nemico
            }
        }
    }
}

static void resolve_enemy_bullets_vs_player(GameState *state)
{
    if (!state->player.active || state->player.invuln_timer > 0.0f)
    {
        return;
    }

    Rect p_rect = make_rect(state->player.pos, state->player.w, state->player.h);

    for (size_t i = 0; i < state->bullets.count; ++i)
    {
        Bullet *b = (Bullet *)aiv_vector_at(&state->bullets, i);
        if (!b->active || b->owner != BULLET_ENEMY)
        {
            continue;
        }

        Rect b_rect = make_rect(b->pos, b->w, b->h);
        if (rect_overlaps(b_rect, p_rect))
        {
            // Salva il centro prima dell'eventuale riposizionamento da respawn
            Vector2 player_center = rect_center(state->player.pos, state->player.w, state->player.h);
            bool lost_life = false;

            POOL_RELEASE(b, Bullet); // Rilascia il proiettile nemico
            bool damaged = player_take_damage(&state->player, b->damage, &lost_life);

            if (lost_life)
            {
                explosion_spawn(&state->explosions, player_center); // Esplosione nella posizione di morte
                state->audio_events |= AUDIO_EVENT_EXPLOSION;
            }
            else if (damaged)
            {
                state->audio_events |= AUDIO_EVENT_PLAYER_HURT; // Suono danno non letale
            }

            if (!state->player.active)
            {
                state->screen = SCREEN_GAME_OVER; // Passa al Game Over finite le vite
                return;
            }

            if (state->player.invuln_timer > 0.0f)
            {
                return;
            }
        }
    }
}

static void resolve_enemies_vs_player(GameState *state)
{
    if (!state->player.active || state->player.invuln_timer > 0.0f)
    {
        return;
    }

    Rect p_rect = make_rect(state->player.pos, state->player.w, state->player.h);

    for (size_t i = 0; i < state->enemies.count; ++i)
    {
        Enemy *e = (Enemy *)aiv_vector_at(&state->enemies, i);
        if (!e->active)
        {
            continue;
        }

        Rect e_rect = make_rect(e->pos, e->w, e->h);
        if (rect_overlaps(e_rect, p_rect))
        {
            Vector2 enemy_center = rect_center(e->pos, e->w, e->h);
            Vector2 player_center = rect_center(state->player.pos, state->player.w, state->player.h);

            explosion_spawn(&state->explosions, enemy_center);
            state->audio_events |= AUDIO_EVENT_EXPLOSION;
            add_score(state, e->score_value);
            POOL_RELEASE(e, Enemy);

            bool lost_life = false;
            bool damaged = player_take_damage(&state->player, ENEMY_COLLISION_DAMAGE, &lost_life);

            if (lost_life)
            {
                explosion_spawn(&state->explosions, player_center);
                state->audio_events |= AUDIO_EVENT_EXPLOSION;
            }
            else if (damaged)
            {
                state->audio_events |= AUDIO_EVENT_PLAYER_HURT;
            }

            if (!state->player.active)
            {
                state->screen = SCREEN_GAME_OVER; // Vite esaurite: passa al Game Over
                return;
            }

            if (state->player.invuln_timer > 0.0f)
            {
                return;
            }
        }
    }
}

void collisions_update(GameState *state)
{
    if (!state || state->screen != SCREEN_PLAYING)
    {
        return;
    }

    resolve_bullet_vs_bullet(state);          // Proiettili player contro proiettili nemici
    resolve_player_bullets_vs_enemies(state); // Proiettili player contro nemici
    resolve_enemy_bullets_vs_player(state);   // Proiettili nemici contro player
    resolve_enemies_vs_player(state);         // Scontro diretto nemici contro player
}
