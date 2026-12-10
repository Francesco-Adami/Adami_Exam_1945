#ifndef SPRITES_H
#define SPRITES_H

#include "raylib.h"

typedef enum
{
    SPRITE_PLANE_YELLOW_DOWN,
    SPRITE_BOMBER_BIG,
    BACKGROUND,
    MAIN_MENU_BUTTONS,
    MAIN_MENU_CURSOR,
    PLAYER_SPRITE_0,
    PLAYER_SPRITE_1,
    PLAYER_SPRITE_2,
    PLANE_HUD_ICON,
    PLAYER_LIFE_ICON,
    PLAYER_LIFE_BAR,
    LIFE_BAR_FULL,
    SCORE_TEXT,
    PLAYER_BULLET_SPRITE,
    ENEMY_BULLET_SPRITE,
    ISLAND_0,
    ISLAND_1,
    ISLAND_2,
    EXPLOSION_0,
    EXPLOSION_1,
    EXPLOSION_2,
    EXPLOSION_3,
    EXPLOSION_4,
    EXPLOSION_5,
    SPLASH_IMAGE_1945,
    SPRITE_COUNT,
} SpriteID;

extern const Rectangle ATLAS_RECTS[SPRITE_COUNT];

void draw_sprite(Texture2D atlas, SpriteID id, Vector2 pos);
void draw_sprite_tinted(Texture2D atlas, SpriteID id, Vector2 pos, Color color);

#endif // SPRITES_H