#ifndef PLAYER_H
#define PLAYER_H

#include "game_types.h"

void player_reset(Player *player);
void player_update(Player *player, const PlayerInput *input, float dt);

#endif // PLAYER_H
