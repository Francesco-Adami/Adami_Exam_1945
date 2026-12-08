#ifndef ENEMY_H
#define ENEMY_H

#include "aiv_vector.h"
#include "game_types.h"

void enemies_reset(aiv_vector_t *enemies,
                   float *spawn_timer,
                   unsigned int *rng_state);

Enemy *enemy_spawn(aiv_vector_t *enemies, EnemyType type, Vector2 pos);

Enemy *enemy_spawn_random(aiv_vector_t *enemies,
                          int wave,
                          unsigned int *rng_state);

void enemies_update(aiv_vector_t *enemies,
                    aiv_vector_t *bullets,
                    const Player *player,
                    int wave,
                    float *spawn_timer,
                    unsigned int *rng_state,
                    float dt);

#endif // ENEMY_H
