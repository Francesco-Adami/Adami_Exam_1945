#include "pool.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

bool pool_init(aiv_vector_t *pool, size_t item_size, size_t capacity)
{
    if (!pool || item_size == 0)
    {
        return false;
    }

    aiv_vector_init(pool, item_size);
    if (capacity == 0)
    {
        return true;
    }

    pool->items = calloc(capacity, item_size);
    if (!pool->items)
    {
        return false;
    }

    pool->count = capacity;
    pool->capacity = capacity;
    return true;
}

void pool_reset(aiv_vector_t *pool)
{
    if (!pool || !pool->items || pool->count == 0 || pool->item_size == 0)
    {
        return;
    }

    memset(pool->items, 0, pool->count * pool->item_size);
}

void pool_destroy(aiv_vector_t *pool)
{
    if (!pool)
    {
        return;
    }

    aiv_vector_destroy(pool);
    pool->capacity = 0;
}

void *pool_acquire(aiv_vector_t *pool, size_t active_offset)
{
    if (!pool || !pool->items || active_offset + sizeof(bool) > pool->item_size)
    {
        return NULL;
    }

    uint8_t *base = (uint8_t *)pool->items;
    for (size_t i = 0; i < pool->count; ++i)
    {
        uint8_t *slot = base + i * pool->item_size;
        bool *active = (bool *)(slot + active_offset);
        if (!(*active))
        {
            memset(slot, 0, pool->item_size);
            *active = true;
            return slot;
        }
    }

    return NULL;
}

void pool_release(void *slot, size_t active_offset)
{
    if (!slot)
    {
        return;
    }

    bool *active = (bool *)((uint8_t *)slot + active_offset);
    *active = false;
}

size_t pool_count_active(const aiv_vector_t *pool, size_t active_offset)
{
    if (!pool || !pool->items || active_offset + sizeof(bool) > pool->item_size)
    {
        return 0;
    }

    size_t active_count = 0;
    const uint8_t *base = (const uint8_t *)pool->items;
    for (size_t i = 0; i < pool->count; ++i)
    {
        const bool *active = (const bool *)(base + i * pool->item_size + active_offset);
        if (*active)
        {
            ++active_count;
        }
    }

    return active_count;
}
