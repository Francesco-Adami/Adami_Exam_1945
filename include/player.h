#ifndef PLAYER_H
#define PLAYER_H

#include <stdbool.h>

#include "aiv_vector.h"
#include "game_types.h"

/// @brief Inizializza il player nella posizione e stato iniziali
/// @param player Puntatore allo stato del player
void player_reset(Player *player);

/// @brief Aggiorna movimento, timer e animazione del player
/// @param player Puntatore allo stato del player
/// @param input Input corrente del player
/// @param dt Tempo trascorso dal frame precedente
void player_update(Player *player, const PlayerInput *input, float dt);

/// @brief Prova a sparare un proiettile se cooldown e comandi lo consentono
/// @param player Puntatore allo stato del player
/// @param input Input corrente del player
/// @param bullets Pool dei proiettili
/// @return True se è stato generato un nuovo proiettile
bool player_try_shoot(Player *player, const PlayerInput *input, aiv_vector_t *bullets);

/// @brief Applica danno al player gestendo perdita vita e respawn
/// @param player Puntatore allo stato del player
/// @param damage Quantità di danno da sottrarre agli HP
/// @param lost_life Parametro opzionale impostato a true se perde una vita
/// @return True se il danno è stato applicato
bool player_take_damage(Player *player, int damage, bool *lost_life);

#endif // PLAYER_H
