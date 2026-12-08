#ifndef GAME_UTILS_H
#define GAME_UTILS_H

#include <stdbool.h>
#include <stddef.h>

#include "aiv_vector.h"
#include "game_types.h"

void vec_clear(aiv_vector_t *vec);
void vec_remove_swap(aiv_vector_t *vec, size_t index);

bool rect_overlaps(Rect a, Rect b);
float clampf(float value, float min_val, float max_val);

unsigned int rng_next(unsigned int *state);
int rng_range_int(unsigned int *state, int min_val, int max_val);
float rng_range_float(unsigned int *state, float min_val, float max_val);

#endif // GAME_UTILS_H
