#ifndef INPUT_H
#define INPUT_H

#include "game_types.h"

/// @brief Legge lo stato della tastiera per il frame corrente
/// @return Struct PlayerInput con i comandi rilevati
PlayerInput input_poll(void);

#endif // INPUT_H
