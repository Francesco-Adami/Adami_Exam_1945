#ifndef EXPLOSION_H
#define EXPLOSION_H

#include "aiv_vector.h"
#include "game_types.h"

/// @brief Genera un'esplosione centrata nel punto specificato
/// @param explosions Pool delle esplosioni
/// @param center Coordinate del centro dell'esplosione
/// @return Puntatore all'esplosione creata o NULL se pool pieno
Explosion *explosion_spawn(aiv_vector_t *explosions, Vector2 center);

/// @brief Avanza l'animazione delle esplosioni e rilascia quelle terminate
/// @param explosions Pool delle esplosioni
/// @param dt Tempo trascorso dal frame precedente
void explosions_update(aiv_vector_t *explosions, float dt);

#endif // EXPLOSION_H
