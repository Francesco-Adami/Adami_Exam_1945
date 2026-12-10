#ifndef BACKGROUND_H
#define BACKGROUND_H

#include "aiv_vector.h"
#include "game_types.h"

/// @brief Resetta lo scorrimento e rigenera le isole iniziali
/// @param islands Pool delle isole
/// @param spawn_timer Timer per il prossimo spawn
/// @param scroll_y Offset verticale dello sfondo marino
/// @param rng_state Stato del generatore casuale
void background_reset(aiv_vector_t *islands,
                      float *spawn_timer,
                      float *scroll_y,
                      unsigned int *rng_state);

/// @brief Genera una nuova isola casuale senza sovrapposizioni
/// @param islands Pool delle isole
/// @param rng_state Stato del generatore casuale
/// @param spawn_y Coordinata verticale di comparsa
/// @return Puntatore all'isola creata o NULL se non posizionabile
Island *background_spawn_island(aiv_vector_t *islands,
                                unsigned int *rng_state,
                                float spawn_y);

/// @brief Aggiorna scorrimento mare, movimento e spawn delle isole
/// @param islands Pool delle isole
/// @param spawn_timer Timer per il prossimo spawn
/// @param scroll_y Offset verticale dello sfondo marino
/// @param rng_state Stato del generatore casuale
/// @param dt Tempo trascorso dal frame precedente
void background_update(aiv_vector_t *islands,
                       float *spawn_timer,
                       float *scroll_y,
                       unsigned int *rng_state,
                       float dt);

#endif // BACKGROUND_H
