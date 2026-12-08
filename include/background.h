#ifndef BACKGROUND_H
#define BACKGROUND_H

#include "aiv_vector.h"
#include "game_types.h"

void background_reset(aiv_vector_t *islands,
                      float *spawn_timer,
                      float *scroll_y,
                      unsigned int *rng_state);

Island *background_spawn_island(aiv_vector_t *islands,
                                unsigned int *rng_state,
                                float spawn_y);

void background_update(aiv_vector_t *islands,
                       float *spawn_timer,
                       float *scroll_y,
                       unsigned int *rng_state,
                       float dt);

#endif // BACKGROUND_H
