#include "game_utils.h"

#include <stdint.h>
#include <string.h>

void vec_clear(aiv_vector_t *vec)
{
    if (!vec)
    {
        return;
    }

    vec->count = 0;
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
        uint8_t *base = (uint8_t *)vec->items;
        memcpy(base + index * vec->item_size,
               base + last_index * vec->item_size,
               vec->item_size);
    }

    vec->count--;
}

bool rect_overlaps(Rect a, Rect b)
{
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
