#include "background.h"

#include <stddef.h>

#include "game_config.h"
#include "game_utils.h"
#include "pool.h"

static bool island_overlaps_existing(const aiv_vector_t *islands, Rect candidate)
{
    // Espande il rettangolo per garantire margine minimo tra isole
    Rect padded = {
        candidate.x - ISLAND_MIN_PADDING,
        candidate.y - ISLAND_MIN_PADDING,
        candidate.w + ISLAND_MIN_PADDING * 2.0f,
        candidate.h + ISLAND_MIN_PADDING * 2.0f};

    for (size_t i = 0; i < islands->count; ++i)
    {
        const Island *other = (const Island *)aiv_vector_at((aiv_vector_t *)islands, i);
        if (!other->active)
        {
            continue;
        }

        Rect other_rect = {other->pos.x, other->pos.y, other->w, other->h};
        if (rect_overlaps(padded, other_rect))
        {
            return true;
        }
    }

    return false;
}

Island *background_spawn_island(aiv_vector_t *islands,
                                unsigned int *rng_state,
                                float spawn_y)
{
    if (!islands || !rng_state)
    {
        return NULL;
    }

    float max_x = (float)SCREEN_WIDTH - ISLAND_WIDTH; // Limite destro per restare in schermo
    float chosen_x = 0.0f;
    bool placed = false;

    // Tenta fino a 8 posizioni casuali senza sovrapposizioni
    for (int attempt = 0; attempt < 8; ++attempt)
    {
        float x = rng_range_float(rng_state, 0.0f, max_x);
        Rect candidate = {x, spawn_y, ISLAND_WIDTH, ISLAND_HEIGHT};
        if (!island_overlaps_existing(islands, candidate))
        {
            chosen_x = x;
            placed = true;
            break;
        }
    }

    if (!placed)
    {
        return NULL;
    }

    Island *island = POOL_ACQUIRE(islands, Island); // Acquisisce uno slot libero dal pool
    if (!island)
    {
        return NULL;
    }

    island->pos.x = chosen_x;
    island->pos.y = spawn_y;
    island->w = ISLAND_WIDTH;
    island->h = ISLAND_HEIGHT;
    island->variant = rng_range_int(rng_state, 0, ISLAND_VARIANT_COUNT - 1); // Sceglie una variante grafica casuale
    return island;
}

void background_reset(aiv_vector_t *islands,
                      float *spawn_timer,
                      float *scroll_y,
                      unsigned int *rng_state)
{
    if (scroll_y)
    {
        *scroll_y = 0.0f; // Azzera l'offset di scorrimento del mare
    }

    if (islands)
    {
        pool_reset(islands); // Disattiva tutte le isole esistenti
    }

    // Popola lo schermo con due isole iniziali distanziate
    if (islands && rng_state)
    {
        float playfield_h = (float)SCREEN_HEIGHT - HUD_HEIGHT;
        float first_y = rng_range_float(rng_state, 16.0f, playfield_h * 0.4f);
        float second_y = rng_range_float(rng_state, playfield_h * 0.55f, playfield_h - ISLAND_HEIGHT - 16.0f);

        background_spawn_island(islands, rng_state, first_y);
        background_spawn_island(islands, rng_state, second_y);
    }

    // Imposta il timer casuale per la prossima isola
    if (spawn_timer && rng_state)
    {
        *spawn_timer = rng_range_float(rng_state, ISLAND_SPAWN_MIN_INTERVAL, ISLAND_SPAWN_MAX_INTERVAL);
    }
}

void background_update(aiv_vector_t *islands,
                       float *spawn_timer,
                       float *scroll_y,
                       unsigned int *rng_state,
                       float dt)
{
    if (dt < 0.0f)
    {
        return;
    }

    // Avanza lo scorrimento verticale continuo del mare
    if (scroll_y)
    {
        *scroll_y += SCROLL_SPEED * dt;
        while (*scroll_y >= (float)SCREEN_HEIGHT)
        {
            *scroll_y -= (float)SCREEN_HEIGHT;
        }
    }

    if (!islands)
    {
        return;
    }

    float playfield_bottom = (float)SCREEN_HEIGHT - HUD_HEIGHT; // Limite inferiore sopra l'HUD

    // Muove ogni isola attiva e rilascia quelle uscite sotto
    for (size_t i = 0; i < islands->count; ++i)
    {
        Island *island = (Island *)aiv_vector_at(islands, i);
        if (!island->active)
        {
            continue;
        }

        island->pos.y += SCROLL_SPEED * dt;
        if (island->pos.y >= playfield_bottom)
        {
            POOL_RELEASE(island, Island); // Rilascia lo slot una volta coperta dall'HUD
        }
    }

    // Decrementa il timer e genera una nuova isola sopra lo schermo
    if (spawn_timer && rng_state)
    {
        *spawn_timer -= dt;
        if (*spawn_timer <= 0.0f)
        {
            background_spawn_island(islands, rng_state, -ISLAND_HEIGHT);
            *spawn_timer = rng_range_float(rng_state, ISLAND_SPAWN_MIN_INTERVAL, ISLAND_SPAWN_MAX_INTERVAL);
        }
    }
}
