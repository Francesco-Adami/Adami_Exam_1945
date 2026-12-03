#ifndef AIV_VECTOR_H
#define AIV_VECTOR_H

#include <stdbool.h>
#include <stddef.h>

typedef struct aiv_vector
{
    void *items;
    size_t count;
    size_t capacity;
    size_t item_size;
} aiv_vector_t;

/// @brief Create a new vector (prefer `aiv_vector_init`)
/// @return aiv_vector_t
aiv_vector_t aiv_vector_new();

/// @brief Initialize a vector struct
/// @param v the vector struct to initialize
/// @param item_size size of an element collected in the vector
void aiv_vector_init(aiv_vector_t *v, size_t item_size);

/// @brief Append an item to a vector
/// @param vec
/// @param item
void aiv_vector_add(aiv_vector_t *vec, void *item);

void *aiv_vector_at(aiv_vector_t *vec, size_t index);

/// @brief Destroy the vector and free memory
/// @param vec
void aiv_vector_destroy(aiv_vector_t *vec);

void aiv_vector_sort_bubble(aiv_vector_t *vec, int (*comparator)(void *, void *));

// -- COMPITO --

/// @brief Insert an item at a specific index in the vector
/// @param vec
/// @param index
/// @param item
void aiv_vector_insert(aiv_vector_t *vec, size_t index, void *item);

/// @brief Get the current number of items in the vector
/// @param vec
/// @return size_t
size_t aiv_vector_size(aiv_vector_t *vec);

/// @brief Check if the vector is empty
/// @param vec
/// @return bool
bool aiv_vector_is_empty(aiv_vector_t *vec);

#endif // AIV_VECTOR_H