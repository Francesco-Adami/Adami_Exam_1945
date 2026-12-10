#ifndef ENEMY_H
#define ENEMY_H

#include "aiv_vector.h"
#include "game_types.h"

/// @brief Resetta il pool dei nemici e il timer di spawn
/// @param enemies Pool dei nemici
/// @param spawn_timer Timer per il prossimo nemico
/// @param rng_state Stato del generatore casuale
void enemies_reset(aiv_vector_t *enemies,
                   float *spawn_timer,
                   unsigned int *rng_state);

/// @brief Genera un nemico del tipo specificato nella posizione data
/// @param enemies Pool dei nemici
/// @param type Tipologia di nemico da creare
/// @param pos Posizione iniziale sullo schermo
/// @return Puntatore al nemico creato o NULL se pool pieno
Enemy *enemy_spawn(aiv_vector_t *enemies, EnemyType type, Vector2 pos);

/// @brief Genera un nemico casuale sopra il bordo superiore
/// @param enemies Pool dei nemici
/// @param wave Ondata corrente per bilanciare le probabilità
/// @param rng_state Stato del generatore casuale
/// @return Puntatore al nemico creato o NULL se pool pieno
Enemy *enemy_spawn_random(aiv_vector_t *enemies,
                          int wave,
                          unsigned int *rng_state);

/// @brief Aggiorna movimento, sparo e spawn periodico dei nemici
/// @param enemies Pool dei nemici
/// @param bullets Pool dei proiettili per il fuoco nemico
/// @param player Stato del player usato per la mira
/// @param wave Ondata corrente
/// @param spawn_timer Timer per il prossimo spawn
/// @param rng_state Stato del generatore casuale
/// @param dt Tempo trascorso dal frame precedente
void enemies_update(aiv_vector_t *enemies,
                    aiv_vector_t *bullets,
                    const Player *player,
                    int wave,
                    float *spawn_timer,
                    unsigned int *rng_state,
                    float dt);

#endif // ENEMY_H
