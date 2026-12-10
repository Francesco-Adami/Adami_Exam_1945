#include "game_utils.h"

#include <stdint.h>
#include <string.h>

void vec_clear(aiv_vector_t *vec)
{
    if (!vec)
    {
        return;
    }

    vec->count = 0; // Azzera logicamente il numero di elementi
}

void vec_remove_swap(aiv_vector_t *vec, size_t index)
{
    if (!vec || index >= vec->count)
    {
        return;
    }

    size_t last_index = vec->count - 1;
    if (index != last_index)
    {
        // Sovrascrive l'elemento rimosso copiando l'ultimo in coda
        uint8_t *base = (uint8_t *)vec->items;
        memcpy(base + index * vec->item_size,
               base + last_index * vec->item_size,
               vec->item_size);
    }

    vec->count--;
}

bool rect_overlaps(Rect a, Rect b)
{
    // Controllo intersezione AABB sui quattro lati
    return a.x < (b.x + b.w) &&
           (a.x + a.w) > b.x &&
           a.y < (b.y + b.h) &&
           (a.y + a.h) > b.y;
}

float clampf(float value, float min_val, float max_val)
{
    if (value < min_val)
    {
        return min_val;
    }
    if (value > max_val)
    {
        return max_val;
    }
    return value;
}

unsigned int rng_next(unsigned int *state)
{
    if (!state)
    {
        return 0u;
    }

    if (*state == 0u)
    {
        *state = 0x1945u; // Impedisce lo stato bloccante zero di Xorshift
    }

    // Xorshift32: veloce, portabile e deterministico per i test
    uint32_t x = (uint32_t)(*state);
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *state = (unsigned int)x;
    return *state;
}

int rng_range_int(unsigned int *state, int min_val, int max_val)
{
    if (max_val <= min_val)
    {
        return min_val;
    }

    unsigned int span = (unsigned int)(max_val - min_val + 1); // Ampiezza inclusiva
    return min_val + (int)(rng_next(state) % span);
}

float rng_range_float(unsigned int *state, float min_val, float max_val)
{
    if (max_val <= min_val)
    {
        return min_val;
    }

    // Normalizza 24 bit casuali nell'intervallo [0, 1]
    float t = (float)(rng_next(state) & 0x00FFFFFFu) / (float)0x00FFFFFFu;
    return min_val + t * (max_val - min_val);
}
