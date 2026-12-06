#ifndef RENDERER_H
#define RENDERER_H

#include <stdbool.h>

#include "game_state.h"

typedef struct Renderer
{
    bool initialized;
    Texture2D atlas;
} Renderer;

void renderer_init(Renderer *renderer);
void renderer_destroy(Renderer *renderer);
void renderer_draw(const Renderer *renderer, const GameState *state);

#endif // RENDERER_H
