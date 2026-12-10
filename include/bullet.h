#ifndef BULLET_H
#define BULLET_H

#include "aiv_vector.h"
#include "game_types.h"

/// @brief Acquisisce e inizializza un proiettile dal pool
/// @param bullets Pool dei proiettili
/// @param pos Posizione iniziale del proiettile
/// @param vel Velocità del proiettile
/// @param w Larghezza del proiettile
/// @param h Altezza del proiettile
/// @param damage Danno inflitto all'impatto
/// @param owner Proprietario del proiettile (player o nemico)
/// @return Puntatore al proiettile creato o NULL se pool pieno
Bullet *bullet_spawn(aiv_vector_t *bullets,
                     Vector2 pos,
                     Vector2 vel,
                     float w,
                     float h,
                     int damage,
                     BulletOwner owner);

/// @brief Genera un proiettile sparato dal player
/// @param bullets Pool dei proiettili
/// @param player Stato corrente del player
/// @return Puntatore al proiettile creato o NULL se pool pieno
Bullet *bullet_spawn_player(aiv_vector_t *bullets, const Player *player);

/// @brief Genera un proiettile sparato da un nemico
/// @param bullets Pool dei proiettili
/// @param pos Posizione di spawn del proiettile
/// @param vel Velocità del proiettile nemico
/// @return Puntatore al proiettile creato o NULL se pool pieno
Bullet *bullet_spawn_enemy(aiv_vector_t *bullets, Vector2 pos, Vector2 vel);

/// @brief Aggiorna la posizione dei proiettili e rilascia quelli fuori schermo
/// @param bullets Pool dei proiettili
/// @param dt Tempo trascorso dal frame precedente
void bullets_update(aiv_vector_t *bullets, float dt);

#endif // BULLET_H
