#include "sprites.h"

// Coordinate (x, y, larghezza, altezza) di ogni sprite nell'atlas
const Rectangle ATLAS_RECTS[SPRITE_COUNT] = {
    [SPRITE_PLANE_YELLOW_DOWN] = {4, 4, 32, 32},
    [SPRITE_BOMBER_BIG] = {302, 4, 98, 98},
    [BACKGROUND_0] = {268, 367, 32, 32},
    [MAIN_MENU_BUTTONS] = {578, 384, 98, 98},
    [MAIN_MENU_CURSOR] = {568, 383, 8, 24},
    [PLAYER_SPRITE_0] = {301, 103, 64, 64},
    [PLAYER_SPRITE_1] = {301, 169, 64, 64},
    [PLAYER_SPRITE_2] = {301, 235, 64, 64},
    [PLANE_HUD_ICON] = {703, 404, 115, 58},
    [PLAYER_LIFE_ICON] = {202, 268, 32, 32},
    [PLAYER_LIFE_BAR] = {372, 211, 130, 14},
    [LIFE_BAR_FULL] = {505, 213, 7, 10},
    [SCORE_TEXT] = {574, 161, 60, 14},
    [PLAYER_BULLET_SPRITE] = {47, 175, 11, 21},
    [ENEMY_BULLET_SPRITE] = {279, 147, 10, 11},
    [ISLAND_0] = {103, 499, 64, 64},
    [ISLAND_1] = {168, 499, 64, 64},
    [ISLAND_2] = {233, 499, 64, 64},
    [EXPLOSION_0] = {70, 169, 32, 32},
    [EXPLOSION_1] = {103, 169, 32, 32},
    [EXPLOSION_2] = {136, 169, 32, 32},
    [EXPLOSION_3] = {169, 169, 32, 32},
    [EXPLOSION_4] = {202, 169, 32, 32},
    [EXPLOSION_5] = {235, 169, 32, 32},
    [SPLASH_IMAGE] = {102, 576, 278, 141},
};

void draw_sprite(Texture2D atlas, SpriteID id, Vector2 pos)
{
    DrawTextureRec(atlas, ATLAS_RECTS[id], pos, WHITE); // Disegna lo sprite senza tintura
}

void draw_sprite_tinted(Texture2D atlas, SpriteID id, Vector2 pos, Color color)
{
    DrawTextureRec(atlas, ATLAS_RECTS[id], pos, color); // Disegna lo sprite con il colore indicato
}
