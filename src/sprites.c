
#include "sprites.h"

const Rectangle ATLAS_RECTS[SPRITE_COUNT] = {
    [SPRITE_PLANE_YELLOW_DOWN] = {4, 4, 32, 32},
    [SPRITE_BOMBER_BIG] = {302, 4, 98, 98},
    [BACKGROUND_0] = {268, 367, 32, 32},
    [MAIN_MENU_BUTTONS] = {578, 384, 98, 98},
    [MAIN_MENU_CURSOR] = {568, 383, 8, 24},
};

void draw_sprite(Texture2D atlas, SpriteID id, Vector2 pos)
{
    DrawTextureRec(atlas, ATLAS_RECTS[id], pos, WHITE);
}