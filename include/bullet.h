#ifndef BULLET_H
#define BULLET_H

#include "aiv_vector.h"
#include "game_types.h"

void bullet_spawn(aiv_vector_t *bullets,
                  Vector2 pos,
                  Vector2 vel,
                  float w,
                  float h,
                  int damage,
                  BulletOwner owner);

void bullet_spawn_player(aiv_vector_t *bullets, const Player *player);
void bullet_spawn_enemy(aiv_vector_t *bullets, Vector2 pos, Vector2 vel);

void bullets_update(aiv_vector_t *bullets, float dt);

#endif // BULLET_H
