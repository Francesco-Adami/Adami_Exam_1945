#ifndef GAME_STATE_H
#define GAME_STATE_H

#include <stdbool.h>

#include "aiv_vector.h"
#include "game_types.h"

typedef struct GameState
{
    GameScreen screen;
    Player player;
    aiv_vector_t bullets;
    aiv_vector_t enemies;
    aiv_vector_t explosions;
    aiv_vector_t islands;
    int score;
    int high_score;
    int wave;
    float elapsed_time;
    float scroll_y;
    float island_spawn_timer;
    float enemy_spawn_timer;
    unsigned int rng_state;
    unsigned int audio_events;
    bool paused;
    int main_menu_selected;
    float menu_timer;
    bool should_quit;
} GameState;

/// @brief Inizializza lo stato di gioco e alloca tutti i pool
/// @param state Puntatore allo stato di gioco
void game_state_init(GameState *state);

/// @brief Imposta il seed del generatore casuale e rigenera sfondo e nemici
/// @param state Puntatore allo stato di gioco
/// @param seed Valore iniziale del generatore casuale
void game_state_set_seed(GameState *state, unsigned int seed);

/// @brief Ripristina la partita senza riallocare i pool
/// @param state Puntatore allo stato di gioco
void game_state_reset(GameState *state);

/// @brief Libera tutta la memoria allocata dallo stato di gioco
/// @param state Puntatore allo stato di gioco
void game_state_destroy(GameState *state);

/// @brief Aggiorna la logica di gioco per il frame corrente
/// @param state Puntatore allo stato di gioco
/// @param input Input campionato del player
/// @param dt Tempo trascorso dal frame precedente
void game_state_update(GameState *state, const PlayerInput *input, float dt);

#endif // GAME_STATE_H
