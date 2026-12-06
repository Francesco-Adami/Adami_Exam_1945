#ifndef SPRITES_H
#define SPRITES_H

#include "raylib.h"

typedef enum
{
    SPRITE_PLANE_YELLOW_DOWN,
    SPRITE_BOMBER_BIG,
    BACKGROUND_0,
    MAIN_MENU_BUTTONS,
    MAIN_MENU_CURSOR,
    PLAYER_SPRITE_0,
    PLAYER_SPRITE_1,
    PLAYER_SPRITE_2,
    SPRITE_COUNT,
} SpriteID;

extern const Rectangle ATLAS_RECTS[SPRITE_COUNT];

void draw_sprite(Texture2D atlas, SpriteID id, Vector2 pos);

#endif // SPRITES_H