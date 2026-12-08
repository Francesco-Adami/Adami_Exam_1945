#ifndef POOL_H
#define POOL_H

#include <stdbool.h>
#include <stddef.h>

#include "aiv_vector.h"

bool pool_init(aiv_vector_t *pool, size_t item_size, size_t capacity);
void pool_reset(aiv_vector_t *pool);
void pool_destroy(aiv_vector_t *pool);

void *pool_acquire(aiv_vector_t *pool, size_t active_offset);
void pool_release(void *slot, size_t active_offset);
size_t pool_count_active(const aiv_vector_t *pool, size_t active_offset);

#define POOL_ACQUIRE(pool_ptr, Type) \
    ((Type *)pool_acquire((pool_ptr), offsetof(Type, active)))

#define POOL_RELEASE(slot_ptr, Type) \
    pool_release((slot_ptr), offsetof(Type, active))

#define POOL_COUNT_ACTIVE(pool_ptr, Type) \
    pool_count_active((pool_ptr), offsetof(Type, active))

#endif // POOL_H
