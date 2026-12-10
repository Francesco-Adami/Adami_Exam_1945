#ifndef COLLISION_H
#define COLLISION_H

#include "game_state.h"

/// @brief Risolve tutte le collisioni tra player, nemici e proiettili
/// @param state Stato corrente del gioco
void collisions_update(GameState *state);

#endif // COLLISION_H
