#ifndef RENDERER_H
#define RENDERER_H

#include <stdbool.h>

#include "game_state.h"

typedef struct Renderer
{
    bool initialized;
    Texture2D atlas;
} Renderer;

/// @brief 
/// @param renderer 
void renderer_init(Renderer *renderer);

/// @brief 
/// @param renderer 
void renderer_destroy(Renderer *renderer);

/// @brief 
/// @param renderer 
/// @param state 
void renderer_draw(const Renderer *renderer, const GameState *state);

#endif // RENDERER_H
