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
    aiv_vector_t powerups;
    int score;
    int high_score;
    int wave;
    float elapsed_time;
    float scroll_y;
    bool paused;
    int main_menu_selected;
    float menu_timer;
} GameState;

void game_state_init(GameState *state);
void game_state_reset(GameState *state);
void game_state_destroy(GameState *state);
void game_state_update(GameState *state, const PlayerInput *input, float dt);

#endif // GAME_STATE_H
