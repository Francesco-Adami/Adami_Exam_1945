#ifndef PLAYER_H
#define PLAYER_H

#include <stdbool.h>

#include "aiv_vector.h"
#include "game_types.h"

void player_reset(Player *player);
void player_update(Player *player, const PlayerInput *input, float dt);
bool player_try_shoot(Player *player, const PlayerInput *input, aiv_vector_t *bullets);

#endif // PLAYER_H
