#ifndef EXPLOSION_H
#define EXPLOSION_H

#include "aiv_vector.h"
#include "game_types.h"

Explosion *explosion_spawn(aiv_vector_t *explosions, Vector2 center);
void explosions_update(aiv_vector_t *explosions, float dt);

#endif // EXPLOSION_H
