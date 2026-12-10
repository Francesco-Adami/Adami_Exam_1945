#ifndef RENDERER_H
#define RENDERER_H

#include <stdbool.h>

#include "game_state.h"

typedef struct Renderer
{
    bool initialized;
    Texture2D atlas;
} Renderer;

/// @brief Inizializza il renderer e carica la texture atlas
/// @param renderer Puntatore al renderer
void renderer_init(Renderer *renderer);

/// @brief Scarica la texture atlas e azzera il renderer
/// @param renderer Puntatore al renderer
void renderer_destroy(Renderer *renderer);

/// @brief Disegna la schermata corrente in base allo stato di gioco
/// @param renderer Puntatore al renderer
/// @param state Stato corrente del gioco
void renderer_draw(const Renderer *renderer, const GameState *state);

#endif // RENDERER_H
